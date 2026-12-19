/* SPDX-License-Identifier: MPL-2.0
 * Hexagon-78 ENCYCLOPEDIA — Boards of Canada Polysynth Firmware for M-VAVE FM-1
 * Built directly on felucca-bsp (JieLi AC791N / pi32v2 r3, 360 MHz w/ FPU, 432 KiB SRAM).
 *
 * Features on real FM-1 hardware:
 *   - Pure 100% Synth + Tape/VHS/FX (no beat engine): 6-voice Dual-Layer 10x10 BoC Synth
 *   - 4 filters, 6 field beds, 5 Mod FX, 6 Delays (incl. Reverse & Freeze), 5 Media EQs
 *   - Live Reel-to-Reel Tape Motor Brake (hold PLAY button!)
 *   - 128 authentic Boards of Canada presets across 8 Banks (stored in XIP Flash = 0 bytes RAM)
 *   - Full 240x240 ST7789V retro NFB color LCD (old & new FM-1 panel init included)
 *   - 24-bit stereo ALNK0 I2S audio (44,117.6 Hz, 128-frame blocks, real-time CPU meter)
 *   - 5 kHz scan: 27 touch keys + 14 buttons + 7 encoders + 41 LEDs + MASTER pot
 *   - USB MIDI IN (128 Program Changes!) + TRS MIDI IN (UART1/PH8)
 *   - Safe USB-MIDI OTA Updater (identity FM-1_780) + 5s OCT-/OCT+ UBOOT + Boot-loop guard
 */

#include <stdint.h>

#define BOC_FREESTANDING 1
#define FM1_INPUT_HZ     5000u   /* 5 kHz scan: halves GPIO ISR load, still 2.2 ms press latency! */
#define FELUCCA_CDC      1
#define FELUCCA_OTA      1
#define FELUCCA_ID       "FM-1_780"
#define RING_PUBLISH()   __asm__ volatile("" ::: "memory")

/* ---- felucca-bsp chip & FM-1 board drivers ---- */
#include "fm1_time.h"
#include "fm1_sys.h"
#include "fm1_irq.h"
#include "fm1_guard.h"
#include "fm1_timer.h"
#include "fm1_input.h"
#include "fm1_adc.h"
#include "fm1_audio.h"
#include "fm1_lcd_hw.h"
#include "fm1_flash.h"
#include "fm1_uart.h"

#include "libc.c"
#include "usb.c"
#include "ota.c"

/* ---- Hexagon-78 Freestanding DSP & 240x240 RGB565 UI (single unity build) ---- */
#include "../src/dsp/boc_math.c"
#include "../src/dsp/boc_voice.c"
#include "../src/dsp/boc_texture.c"
#include "../src/dsp/boc_fx.c"
#include "../src/dsp/boc_presets.c"
#include "../src/dsp/boc_synth.c"
#include "../src/ui/fm1_lcd.c"

extern uint32_t _data_start[], _data_end[], _data_load[];
extern uint32_t _bss_start[],  _bss_end[];
extern uint32_t _pool_start[], _pool_end[];
extern uint32_t _rt_start[],   _rt_end[],   _rt_load[];

extern void isr_alnk0(void);
extern void isr_timer5(void);
void fm1_spi1_irq(void) { } /* Unused SD IRQ symbol required by vector table */

/* ---- Static .pool allocations (~304 KiB of 360 KiB available -> ~56 KiB free!) ---- */
static boc_synth_t g_synth __attribute__((section(".pool")));
static fm1_lcd_t   g_lcd   __attribute__((section(".pool")));

/* ---- Audio I2S DMA double buffer (128 stereo frames per half = 2.9 ms, matches Felucca!) ---- */
#define HALF_FRAMES  128u
#define HALF_WORDS   (HALF_FRAMES * 2u)
static int32_t g_abuf[2u * HALF_WORDS] __attribute__((aligned(4)));
static float   g_tmp_l[HALF_FRAMES];
static float   g_tmp_r[HALF_FRAMES];

/* ---- Lock-free event ring from main loop -> audio ISR (keys, knobs, presets) ---- */
#define EV_Q_LEN 64u
enum { EV_NOTE_ON = 1, EV_NOTE_OFF, EV_ENC, EV_PAGE, EV_PRESET, EV_BANK, EV_RANDOM, EV_PARAM_SET, EV_TAPE_BRAKE, EV_TOGGLE_POST, EV_PANIC };
typedef struct {
    uint8_t type;
    int8_t  a;
    int8_t  b;
    uint8_t pad;
    float   fval;
} ev_t;
static ev_t              g_ev_q[EV_Q_LEN];
static volatile uint32_t g_ev_w, g_ev_r;

static void ev_push(uint8_t type, int8_t a, int8_t b, float fval) {
    if (g_ev_w - g_ev_r >= EV_Q_LEN) return;
    ev_t *e = &g_ev_q[g_ev_w & (EV_Q_LEN - 1u)];
    e->type = type; e->a = a; e->b = b; e->fval = fval;
    RING_PUBLISH();
    g_ev_w++;
}

/* ---- TRS MIDI IN (UART1 on PH8, 31250 baud DMA ring) ---- */
#define UM_RING 128u
static volatile uint8_t g_um_ring[UM_RING] __attribute__((aligned(16)));
static struct {
    uint32_t rd, pend;
    uint8_t  st, need, got, d0, sysex;
} g_um;

static void trs_midi_byte(uint32_t b) {
    if (b >= 0xF8u) return;
    if (b & 0x80u) {
        g_um.sysex = (b == 0xF0u);
        g_um.st    = (b < 0xF0u) ? (uint8_t)b : 0;
        g_um.need  = ((b & 0xE0u) == 0xC0u) ? 1u : 2u;
        g_um.got   = 0;
        return;
    }
    if (g_um.sysex || !g_um.st) return;
    if (g_um.need == 2u && !g_um.got) {
        g_um.d0 = (uint8_t)b;
        g_um.got = 1;
        return;
    }
    uint32_t d1 = (g_um.need == 2u) ? g_um.d0 : b;
    uint32_t d2 = (g_um.need == 2u) ? b : 0u;
    uint32_t pkt = (g_um.st >> 4) | ((uint32_t)g_um.st << 8) | (d1 << 16) | (d2 << 24);
    g_um.got = 0;
    midi_enqueue(pkt, 2u);
}

static void trs_midi_poll(void) {
    uint32_t n = fm1_uart1_rx_take();
    g_um.pend += n;
    if (g_um.pend > UM_RING) {
        g_um.rd = (g_um.rd + g_um.pend - UM_RING) & (UM_RING - 1u);
        g_um.pend = UM_RING;
        g_um.st = g_um.got = g_um.sysex = 0;
    }
    while (g_um.pend) {
        trs_midi_byte(g_um_ring[g_um.rd]);
        g_um.rd = (g_um.rd + 1u) & (UM_RING - 1u);
        g_um.pend--;
    }
}

/* ---- Boot-loop guard (2 consecutive crashes -> safe UBOOT) ---- */
static volatile struct { uint32_t magic, pending, failed; } g_guard __attribute__((section(".noinit")));
static volatile uint32_t g_in_audio;
static volatile uint32_t g_t5_nested;
static volatile uint32_t g_cpu_us_avg;
static volatile float    g_master_gain = 0.80f;
static uint8_t           g_flash_ok;
static uint8_t           g_audio_running;

/* ---- Full ST7789V LCD Driver (compatible with ALL old & new FM-1 panel revisions) ---- */
static uint8_t g_lcd_row[FM1_LCD_W * 2u];
static uint8_t g_lcd_arg[16];

static void lcd_spin(uint32_t n) {
    for (volatile uint32_t i = 0; i < n; i++) ;
}

static void lcd_cmd_data(uint8_t cmd, const uint8_t *data, uint32_t n) {
    fm1_lcd_send_cmd(cmd);
    fm1_lcd_wait();
    fm1_lcd_deselect();
    if (n) {
        for (uint32_t i = 0; i < n; i++) g_lcd_arg[i] = data[i];
        fm1_lcd_send_data(g_lcd_arg, n);
        fm1_lcd_wait();
        fm1_lcd_deselect();
    }
}

static const uint8_t k_st7789_init[] = {
    0x01, 0,
    0x00, 1, 150,
    0x28, 0,
    0x00, 1, 100,
    0x11, 0,
    0x00, 1, 120,
    0xB2, 5, 0x0C, 0x0C, 0x0C, 0x00, 0x33,
    0xB7, 1, 0x56,
    0xBB, 1, 0x18,
    0xC0, 1, 0x2C,
    0xC2, 1, 0x01,
    0xC3, 1, 0x1F,
    0xC4, 1, 0x20,
    0xC6, 1, 0x0F,
    0xD0, 2, 0xA6, 0xA1,
    0xE0, 14, 0xD0, 0x0D, 0x14, 0x0B, 0x0B, 0x07, 0x3A, 0x44, 0x50, 0x08, 0x13, 0x13, 0x2D, 0x32,
    0xE1, 14, 0xD0, 0x0D, 0x14, 0x0B, 0x0B, 0x07, 0x3A, 0x44, 0x50, 0x08, 0x13, 0x13, 0x2D, 0x32,
    0x36, 1, 0x00,
    0x3A, 1, 0x55,
    0xE7, 1, 0x00,
    0x51, 1, 0xFF,
    0x21, 0,
    0x13, 0,
    0x29, 0
};

static void hw_lcd_init(void) {
    fm1_lcd_hw_init();
    lcd_spin(2000000u);
    for (uint32_t r = 0; r < sizeof(k_st7789_init); r += 2u + k_st7789_init[r + 1u]) {
        if (k_st7789_init[r] == 0x00u) {
            lcd_spin((uint32_t)k_st7789_init[r + 2u] * 25000u);
            continue;
        }
        lcd_cmd_data(k_st7789_init[r], &k_st7789_init[r + 2u], k_st7789_init[r + 1u]);
    }
    fm1_lcd_baud(4u); /* 12 MHz SPI clock (safe on all FM-1 revisions) */
    fm1_lcd_backlight(1);
}

static void hw_lcd_flush_fb(const uint16_t *fb) {
    static const uint8_t win[4] = {0, 0, 0, 239};
    lcd_cmd_data(0x2A, win, 4);
    lcd_cmd_data(0x2B, win, 4);
    lcd_cmd_data(0x2C, 0, 0);

    for (uint32_t y = 0; y < 240u; ++y) {
        const uint16_t *src = fb + y * 240u;
        for (uint32_t x = 0; x < 240u; ++x) {
            uint16_t c = src[x];
            g_lcd_row[2u * x]     = (uint8_t)(c >> 8);
            g_lcd_row[2u * x + 1] = (uint8_t)(c & 0xFFu);
        }
        fm1_lcd_send_data(g_lcd_row, 480u);
        fm1_lcd_wait();
        fm1_lcd_deselect();
    }
}

static void hw_lcd_solid(uint16_t rgb) {
    for (uint32_t i = 0; i < FM1_LCD_W * FM1_LCD_H; ++i) g_lcd.fb[i] = rgb;
    hw_lcd_flush_fb(g_lcd.fb);
}

/* ---- Safe USB-MIDI OTA Hooks (ota.c) ---- */
static uint32_t ota_now_ms(void) { return fm1_ms; }
static void ota_idle(void) { fm1_wdt_feed(); }
static int ota_in_area(uint32_t off, uint32_t n) { return FL_IN(off, n, OTA_AREA, OTA_AREA + OTA_AREA_LEN); }
static int ota_erase(uint32_t off) {
    uint32_t took;
    if (!ota_in_area(off, 0x1000u) || (off & 0xFFFu)) return -8;
    if (g_audio_running) { fm1_audio_stop(); g_audio_running = 0; }
    return fl_erase4k(off, &took);
}
static int ota_prog(uint32_t off, const void *p, uint32_t n) {
    if (!ota_in_area(off, n)) return -8;
    return fl_write(off, p, n);
}
static int ota_fread(uint32_t off, void *p, uint32_t n) { return fl_read(off, p, n); }
static void ota_show(uint32_t step, int32_t code) {
    uint16_t col = (step < 9u) ? 0x4D33u : (code == 1 ? 0x07E0u : 0xF800u);
    hw_lcd_solid(col);
}
static void ota_commit(const uint8_t *parm) {
    g_guard.pending = 0;
    g_guard.failed  = 0;
    usb_detach();
    fm1_delay_ms(30);
    fm1_enter_update(parm);
}

static void fm1_fault(const fm1_crash_t *c) {
    (void)c;
    fm1_audio_stop();
    hw_lcd_solid(0xA1C5u); /* Rust red crash screen */
    fm1_delay_ms(1500);
    fm1_reboot();
}

/* ---- Process pending UI + USB/TRS MIDI events inside audio ISR ---- */
static void drain_events_and_midi(void) {
    while (g_ev_r != g_ev_w) {
        const ev_t *e = &g_ev_q[g_ev_r & (EV_Q_LEN - 1u)];
        switch (e->type) {
            case EV_NOTE_ON:  boc_synth_note_on(&g_synth, e->a, e->fval); break;
            case EV_NOTE_OFF: boc_synth_note_off(&g_synth, e->a); break;
            case EV_ENC:      boc_synth_encoder_turn(&g_synth, e->a, e->b); break;
            case EV_PAGE:     boc_synth_set_page(&g_synth, e->a); break;
            case EV_PRESET:   boc_synth_load_preset(&g_synth, g_synth.current_preset + e->a); break;
            case EV_BANK:     boc_synth_select_bank(&g_synth, e->a); break;
            case EV_RANDOM:   (void)boc_synth_randomize_musical(&g_synth, fm1_ticks()); break;
            case EV_PARAM_SET:boc_synth_set_param(&g_synth, (boc_param_id_t)e->a, e->fval); break;
            case EV_TAPE_BRAKE: {
                g_synth.tape_brake_held = (e->a != 0) ? 1 : 0;
                break;
            }
            case EV_TOGGLE_POST: {
                float nv = (g_synth.params[P_TAPE_POST_REV] >= 0.5f) ? 0.0f : 1.0f;
                boc_synth_set_param(&g_synth, P_TAPE_POST_REV, nv);
                break;
            }
            case EV_PANIC:    boc_synth_all_notes_off(&g_synth); break;
            default: break;
        }
        g_ev_r++;
    }

    if (midi_in_overflow) {
        mi_r = mi_w;
        midi_in_overflow = 0;
        boc_synth_all_notes_off(&g_synth);
    }

    while (mi_r != mi_w) {
        uint32_t pkt = midi_in_q[mi_r % MQ];
        mi_r++;
        uint8_t st = (uint8_t)((pkt >> 8) & 0xF0u);
        uint8_t d1 = (uint8_t)((pkt >> 16) & 0x7Fu);
        uint8_t d2 = (uint8_t)((pkt >> 24) & 0x7Fu);
        if (st == 0x90u && d2 > 0u) {
            boc_synth_note_on(&g_synth, (int)d1, (float)d2 * (1.0f / 127.0f));
        } else if (st == 0x80u || (st == 0x90u && d2 == 0u)) {
            boc_synth_note_off(&g_synth, (int)d1);
        } else if (st == 0xB0u) {
            boc_synth_cc(&g_synth, (int)d1, (int)d2);
        } else if (st == 0xE0u) {
            int bend14 = ((int)d2 << 7) | (int)d1;
            boc_synth_pitch_bend(&g_synth, ((float)bend14 - 8192.0f) * (1.0f / 8192.0f));
        } else if (st == 0xC0u) {
            boc_synth_load_preset(&g_synth, (int)(d1 % BOC_NUM_PRESETS));
        }
    }
}

/* ---- Real-Time 24-bit Stereo I2S Audio ISR (ALNK0, ~44,117.6 Hz, 64 frames/half) ---- */
void fm1_alnk0_irq(void) {
    g_in_audio = 1;
    uint8_t p = fm1_audio_pending();
    uint32_t t0 = fm1_ticks();
    g_t5_nested = 0;
    fm1_audio_ack_aux(p);

    if (p & FM1_AUDIO_HALF) {
        int32_t *out = &g_abuf[fm1_audio_free_half() ? HALF_WORDS : 0u];
        drain_events_and_midi();

        boc_synth_process(&g_synth, g_tmp_l, g_tmp_r, (int)HALF_FRAMES);

        /* Convert stereo float [-1..1] -> signed Q23 in int32_t (-8388608..8388607) */
        float mg = g_master_gain * 4200000.0f; /* Clean -6 dBFS ceiling on FM-1 DAC/speaker */
        for (uint32_t i = 0; i < HALF_FRAMES; ++i) {
            int32_t l = (int32_t)(boc_clampf(g_tmp_l[i], -1.0f, 1.0f) * mg);
            int32_t r = (int32_t)(boc_clampf(g_tmp_r[i], -1.0f, 1.0f) * mg);
            out[2u * i]     = l;
            out[2u * i + 1] = r;
        }
        fm1_audio_ack_half();

        uint32_t elapsed = (fm1_ticks() - t0) - g_t5_nested;
        uint32_t us = elapsed / FM1_TICKS_PER_US;
        g_cpu_us_avg = (g_cpu_us_avg * 15u + us) >> 4;

        /* Proactive voice-shedding safety if ISR ever exceeds 78% of 2901 us half-buffer */
        if (us > 2260u && g_synth.active_voice_count > 2) {
            int victim = -1;
            for (int v = BOC_MAX_VOICES - 1; v >= 0; --v) {
                if (g_synth.voices[v].active && !g_synth.voices[v].gate) { victim = v; break; }
            }
            if (victim < 0) {
                uint32_t oldest = 0xFFFFFFFFu;
                for (int v = 0; v < BOC_MAX_VOICES; ++v) {
                    if (g_synth.voices[v].active && g_synth.voices[v].age < oldest) {
                        oldest = g_synth.voices[v].age;
                        victim = v;
                    }
                }
            }
            if (victim >= 0) g_synth.voices[victim].active = 0;
        }
    }
    g_in_audio = 0;
}

/* ---- 10 kHz Hardware Input, Clock, USB & TRS MIDI Scan ISR (nested above ALNK0) ---- */
void fm1_timer5_irq(void) {
    static uint32_t sub, last_t, acc, usb_owed;
    uint32_t t0 = fm1_ticks();
    fm1_timer5_ack();
    /* 5 kHz key/encoder scan (every 2nd 10 kHz tick -> matches FM1_INPUT_HZ 5000u!) */
    if ((sub & 1u) == 0u) fm1_input_tick();

    acc += t0 - last_t;
    last_t = t0;
    while (acc >= 1000u * FM1_TICKS_PER_US) {
        acc -= 1000u * FM1_TICKS_PER_US;
        fm1_ms++;
    }

    if ((sub % 5u) == 0u) usb_owed = 1u;   /* 2 kHz USB poll */
    if ((sub % 5u) == 2u) trs_midi_poll(); /* 2 kHz TRS MIDI IN */
    if (++sub >= 10u) sub = 0;

    if (g_in_audio) {
        g_t5_nested += fm1_ticks() - t0;
        return;
    }
    if (usb_owed) {
        usb_poll();
        usb_owed = 0;
    }
}

/* ---- FM-1 Physical Matrix Mapping (matches Felucca PANEL_DEFAULT measured on hardware) ---- */
/* Buttons: 0=OCT-, 1=OCT+, 2=FX, 3=SCL, 4=ENV, 5=LFO, 6=EDIT, 7=GLO, 8=HOME, 9=SAVE, 10=ARP, 11=SEQ, 12=PLAY, 13=REC */
/* Encoders: 0=SELECT (Page), 1=ALGO (Bank A..H), 2=KNOB1 (K1), 3=KNOB2 (K2), 4=KNOB3 (K3), 5=KNOB4 (K4), 6=PRESETS (Patch 1..128) */

static void show_bank_toast(int bank_idx) {
    if (bank_idx < 0) bank_idx = 0;
    if (bank_idx >= BOC_NUM_BANKS) bank_idx = BOC_NUM_BANKS - 1;
    char msg[32];
    const char *pfx = "BANK ";
    const char *bn  = g_boc_bank_names[bank_idx];
    int p = 0;
    while (pfx[p]) { msg[p] = pfx[p]; p++; }
    while (*bn && p < 30) msg[p++] = *bn++;
    msg[p] = '\0';
    fm1_lcd_toast(&g_lcd, msg);
}

static void show_oct_toast(int oct) {
    char msg[24];
    const char *pfx = "OCTAVE ";
    int p = 0;
    while (pfx[p]) { msg[p] = pfx[p]; p++; }
    boc_fmt_int(msg + p, (int)sizeof(msg) - p, oct, 1);
    fm1_lcd_toast(&g_lcd, msg);
}

static int cycle_page_range(int cur, int first, int last) {
    return (cur >= first && cur < last) ? (cur + 1) : first;
}

static void app_main(void) {
    uint32_t prev_btn = 0, prev_keys = 0;
    uint32_t last_lcd = 0, last_adc = 0, uboot_hold_ms = 0;
    int32_t  master_pot_q4 = 800 * 16;
    int boots_ok = 0;
    int key_midi[27];
    for (int i = 0; i < 27; ++i) key_midi[i] = -1;

    /* Check supported 1 MiB SPI Flash chips (Puya P25Q80 & UC25HQ80) */
    uint32_t jedec = fl_jedec();
    g_flash_ok = (jedec == 0x856014u || jedec == 0xB36014u);
    if (g_flash_ok) ota_boot_cleanup();

    boc_synth_init(&g_synth);
    fm1_lcd_init(&g_lcd);
    hw_lcd_init();

    fm1_input_init();
    fm1_adc_init();

    /* Boot-read MASTER pot before starting audio (prevents startup pop / wrong initial volume!) */
    (void)fm1_adc_read(FM1_ADC_MASTER);
    for (int r = 0; r < 3; ++r) {
        int32_t p0 = fm1_adc_read(FM1_ADC_MASTER);
        if (p0 >= 0) {
            master_pot_q4 = p0 * 16;
            float mg = (float)p0 * (1.0f / 1023.0f);
            g_master_gain = mg * mg;
        }
    }

    /* Initial NFB Retro Splash Frame */
    fm1_lcd_render(&g_lcd, &g_synth, 0.033f);
    hw_lcd_flush_fb(g_lcd.fb);

    fm1_uart1_midi_init(g_um_ring, UM_RING);
    usb_start();

    int arc = fm1_audio_init_checked(g_abuf, 2u * HALF_WORDS, HALF_WORDS,
                                     FM1_AUDIO_RATE, isr_alnk0, 3u);
    g_audio_running = (arc == FM1_AUDIO_OK) ? 1u : 0u;

    fm1_timer5_start(isr_timer5, 4u);
    fm1_guard_lock_top();
    fm1_irq_enable_all();

    for (;;) {
        uint32_t now = fm1_ms;
        fm1_wdt_feed();
        usb_retry(now);

        if (usb.uboot_req) {
            usb_detach();
            fm1_delay_ms(30);
            fm1_enter_uboot();
        }
        ota_service();
        if (usb.ota_req) {
            usb.ota_req = 0;
            if (g_flash_ok) ota_session();
            fm1_lcd_render(&g_lcd, &g_synth, 0.033f);
            hw_lcd_flush_fb(g_lcd.fb);
        }

        /* Mark boot healthy after 3 seconds of clean runtime */
        if (!boots_ok && now > 3000u) {
            boots_ok = 1;
            g_guard.pending = 0;
            g_guard.failed  = 0;
        }

        /* Poll smoothed MASTER pot & battery at ~25 Hz */
        if (now - last_adc >= 40u) {
            last_adc = now;
            int32_t pot = fm1_adc_read(FM1_ADC_MASTER);
            if (pot >= 0) {
                master_pot_q4 += (pot * 16 - master_pot_q4) >> 2;
                float mg = (float)(master_pot_q4 >> 4) * (1.0f / 1023.0f);
                g_master_gain = mg * mg; /* Smooth natural audio taper */
            }
            int32_t batt = fm1_adc_read(FM1_ADC_BATT);
            if (batt > 0) {
                int pct = (int)((batt - 680) * 100 / 260);
                g_lcd.batt_pct = pct < 0 ? 0 : (pct > 100 ? 100 : pct);
            }
            /* Update audio ISR CPU load % (2901 us per 128-frame half buffer) */
            g_lcd.cpu_pct = (int)((g_cpu_us_avg * 100u) / 2901u);
        }

        /* Poll 7 Rotary Encoders — 100% consistent, intuitive roles on EVERY page! */
        for (uint32_t e = 0; e < FM1_NENC; ++e) {
            int32_t delta = fm1_enc_take(e);
            if (!delta) continue;
            int step = (delta > 0) ? 1 : -1;
            if (e == 6u) {
                /* PRESETS knob: ALWAYS browses all 128 BoC presets on EVERY page! */
                ev_push(EV_PRESET, (int8_t)step, 0, 0.0f);
            } else if (e == 1u) {
                /* ALGORITHM knob: ALWAYS jumps Banks A..H (8 BoC eras/categories)! */
                int nb = ((g_synth.current_preset / BOC_PRESETS_BANK) + step + BOC_NUM_BANKS) % BOC_NUM_BANKS;
                ev_push(EV_BANK, (int8_t)nb, 0, 0.0f);
                show_bank_toast(nb);
            } else if (e == 0u) {
                /* SELECT knob: ALWAYS scrolls smoothly through all 20 4-knob pages! */
                int np = (g_synth.current_page + step + BOC_NUM_PAGES) % BOC_NUM_PAGES;
                ev_push(EV_PAGE, (int8_t)np, 0, 0.0f);
            } else if (e >= 2u && e <= 5u) {
                /* KNOB 1..4: ALWAYS edits the 4 big K1..K4 cards on screen! */
                int slot = (int)(e - 2u);
                ev_push(EV_ENC, (int8_t)slot, (int8_t)delta, 0.0f);
                fm1_lcd_notify_encoder(&g_lcd, slot);
            }
        }

        /* Poll 14 Physical Panel Buttons — every button matches its printed FM-1 label! */
        uint32_t btn = fm1_in.buttons;
        /* Hold OCT- (0) + OCT+ (1) for 5 seconds -> safe UBOOT recovery! */
        if ((btn & 3u) == 3u) {
            if (!uboot_hold_ms) uboot_hold_ms = now;
            if (now - uboot_hold_ms >= 5000u) {
                usb_detach();
                fm1_delay_ms(30);
                fm1_enter_uboot();
            }
        } else {
            uboot_hold_ms = 0;
        }

        uint32_t b_rise = btn & ~prev_btn;
        uint32_t b_fall = ~btn & prev_btn;
        prev_btn = btn;
        if (b_rise) {
            int cp = g_synth.current_page;
            if (b_rise & (1u << 0u)) {
                if (g_synth.octave_shift > -2) g_synth.octave_shift--;
                show_oct_toast(g_synth.octave_shift);
            }
            if (b_rise & (1u << 1u)) {
                if (g_synth.octave_shift <  2) g_synth.octave_shift++;
                show_oct_toast(g_synth.octave_shift);
            }
            if (b_rise & (1u << 8u)) { ev_push(EV_PAGE, (int8_t)cycle_page_range(cp, 0, 1), 0, 0.0f); }   /* HOME: PERF <-> MIX */
            if (b_rise & (1u << 6u)) { ev_push(EV_PAGE, (int8_t)cycle_page_range(cp, 2, 6), 0, 0.0f); }   /* EDIT: OSCA/OSCB/OSC+/FILT/FILT+ */
            if (b_rise & (1u << 4u)) { ev_push(EV_PAGE, (int8_t)cycle_page_range(cp, 7, 8), 0, 0.0f); }   /* ENV:  AMP <-> FILT ENV */
            if (b_rise & (1u << 5u)) { ev_push(EV_PAGE, (int8_t)cycle_page_range(cp, 9, 10), 0, 0.0f); }  /* LFO:  MOD <-> PITCH */
            if (b_rise & (1u << 2u)) { ev_push(EV_PAGE, (int8_t)cycle_page_range(cp, 11, 15), 0, 0.0f); } /* FX:   TAPE/TONE/MOD+DL/SPACE/MEDIA */
            if (b_rise & (1u << 3u)) { ev_push(EV_PAGE, 16, 0, 0.0f); }                                   /* SCL:  SCALE & CHORD */
            if (b_rise & (1u << 10u)){ ev_push(EV_PAGE, 17, 0, 0.0f); }                                   /* ARP:  ARPEGGIO */
            if (b_rise & (1u << 7u)) { ev_push(EV_PAGE, (int8_t)cycle_page_range(cp, 18, 19), 0, 0.0f); } /* GLO:  ATMO <-> GLOBAL */
            if (b_rise & (1u << 11u)){ /* SEQ -> Musical BoC Patch Randomizer! */
                ev_push(EV_RANDOM, 0, 0, 0.0f);
                fm1_lcd_toast(&g_lcd, "MUSICAL RANDOM PATCH!");
            }
            if (b_rise & (1u << 9u)) { /* SAVE -> Reset / Reload current preset (undo knob tweaks!) */
                ev_push(EV_PRESET, 0, 0, 0.0f);
                fm1_lcd_toast(&g_lcd, "PRESET RELOADED");
            }
            if (b_rise & (1u << 12u)){
                ev_push(EV_TAPE_BRAKE, 1, 0, 0.0f); /* PLAY (Hold) -> Tape Motor Brake! */
                fm1_lcd_toast(&g_lcd, "TAPE MOTOR BRAKE!");
            }
            if (b_rise & (1u << 13u)){
                ev_push(EV_TOGGLE_POST, 0, 0, 0.0f); /* REC -> Tape Post/Pre Reverb */
                fm1_lcd_toast(&g_lcd, g_synth.params[P_TAPE_POST_REV] >= 0.5f ? "TAPE: PRE-REVERB" : "TAPE: POST-REVERB");
            }
        }
        if (b_fall & (1u << 12u)) {
            ev_push(EV_TAPE_BRAKE, 0, 0, 0.0f); /* Release PLAY -> Tape spool back up! */
        }

        /* Poll 27 Touch Keys */
        uint32_t keys = fm1_in.notes;
        uint32_t k_diff = keys ^ prev_keys;
        if (k_diff) {
            for (int k = 0; k < 27; ++k) {
                if (k_diff & (1u << (uint32_t)k)) {
                    if (keys & (1u << (uint32_t)k)) {
                        int m = boc_synth_map_key_to_midi(&g_synth, k);
                        key_midi[k] = m;
                        ev_push(EV_NOTE_ON, (int8_t)m, 0, 0.86f);
                    } else if (key_midi[k] >= 0) {
                        ev_push(EV_NOTE_OFF, (int8_t)key_midi[k], 0, 0.0f);
                        key_midi[k] = -1;
                    }
                }
            }
            prev_keys = keys;
        }

        /* Drive 41 Panel LEDs (active button section + held keys + Tape Brake!) */
        int cp = g_synth.current_page;
        for (uint32_t i = 0; i < 14u; ++i) {
            int lit = ((btn >> i) & 1u) != 0u;
            if (i == 8u  && cp >= 0  && cp <= 1)  lit = 1; /* HOME */
            if (i == 6u  && cp >= 2  && cp <= 6)  lit = 1; /* EDIT */
            if (i == 4u  && cp >= 7  && cp <= 8)  lit = 1; /* ENV  */
            if (i == 5u  && cp >= 9  && cp <= 10) lit = 1; /* LFO  */
            if (i == 2u  && cp >= 11 && cp <= 15) lit = 1; /* FX   */
            if (i == 3u  && cp == 16)             lit = 1; /* SCL  */
            if (i == 10u && cp == 17)             lit = 1; /* ARP  */
            if (i == 7u  && cp >= 18 && cp <= 19) lit = 1; /* GLO  */
            if (i == 11u && g_synth.is_random_patch) lit = 1; /* SEQ = Random active */
            if (i == 12u && g_synth.tape_brake_held) lit = 1;
            fm1_led_key(i, lit);
        }
        for (uint32_t k = 0; k < 27u; ++k) {
            fm1_led_key(14u + k, (keys >> k) & 1u);
        }

        /* Refresh 240x240 retro NFB LCD at ~10 FPS (plenty smooth, half the SPI bus traffic!) */
        if (now - last_lcd >= 100u) {
            last_lcd = now;
            fm1_lcd_render(&g_lcd, &g_synth, 0.100f);
            hw_lcd_flush_fb(g_lcd.fb);
        }
    }
}

void fm1_cstart(void) {
    uint32_t *s, *d;
    fm1_time_init();
    fm1_wdt_arm(0x0Du);
    /* Raise core rails to M-VAVE V15 spec for rock-solid SRAM/Flash at 360 MHz */
    fm1_vdc14_raise(7u);
    fm1_sysvdd_raise(15u);

    if (g_guard.magic != 0x48583738u || g_guard.pending > 1u || g_guard.failed > 1u) {
        g_guard.magic   = 0x48583738u; /* "HX78" */
        g_guard.failed  = 0;
        g_guard.pending = 0;
    }
    if (g_guard.pending) g_guard.failed++;
    g_guard.pending = 1;
    if (g_guard.failed >= 2u) {
        g_guard.failed  = 0;
        g_guard.pending = 0;
        fm1_enter_uboot();
    }

    fm1_irq_init();
    for (d = _bss_start;  d < _bss_end;  d++) *d = 0;
    for (d = _pool_start; d < _pool_end; d++) *d = 0;
    for (s = _data_load, d = _data_start; d < _data_end; s++, d++) *d = *s;
    for (s = _rt_load,   d = _rt_start;   d < _rt_end;   s++, d++) *d = *s;

    fm1_guard_enable(FM1_GUARD_STACK | FM1_GUARD_WRITE | FM1_GUARD_BUS | FM1_GUARD_PC);
    app_main();
    for (;;) ;
}

#include "fm1_lcd.h"
#ifndef BOC_FREESTANDING
#include <string.h>
#endif

#define RGB565(r, g, b) ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

/* 1970s National Film Board of Canada / Boards of Canada Warm Retro Palette */
#define COL_BG        RGB565(20,  18,  15)
#define COL_PANEL     RGB565(36,  32,  27)
#define COL_PANEL_HI  RGB565(58,  46,  32)
#define COL_BORDER    RGB565(78,  70,  58)
#define COL_CREAM     RGB565(242, 232, 208)
#define COL_DIM       RGB565(142, 132, 112)
#define COL_TURQ      RGB565(82,  180, 172)
#define COL_TURQ_DK   RGB565(28,  68,  66)
#define COL_ORANGE    RGB565(238, 116, 44)
#define COL_OCHRE     RGB565(228, 174, 68)
#define COL_RUST      RGB565(196, 62,  46)

static const uint8_t k_font5x7[64][5] = {
    {0x00,0x00,0x00,0x00,0x00},{0x00,0x00,0x5F,0x00,0x00},{0x00,0x07,0x00,0x07,0x00},{0x14,0x7F,0x14,0x7F,0x14},
    {0x24,0x2A,0x7F,0x2A,0x12},{0x23,0x13,0x08,0x64,0x62},{0x36,0x49,0x55,0x22,0x50},{0x00,0x05,0x03,0x00,0x00},
    {0x00,0x1C,0x22,0x41,0x00},{0x00,0x41,0x22,0x1C,0x00},{0x14,0x08,0x3E,0x08,0x14},{0x08,0x08,0x3E,0x08,0x08},
    {0x00,0x50,0x30,0x00,0x00},{0x08,0x08,0x08,0x08,0x08},{0x00,0x60,0x60,0x00,0x00},{0x20,0x10,0x08,0x04,0x02},
    {0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4B,0x31},
    {0x18,0x14,0x12,0x7F,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3C,0x4A,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1E},{0x00,0x36,0x36,0x00,0x00},{0x00,0x56,0x36,0x00,0x00},
    {0x08,0x14,0x22,0x41,0x00},{0x14,0x14,0x14,0x14,0x14},{0x00,0x41,0x22,0x14,0x08},{0x02,0x01,0x51,0x09,0x06},
    {0x32,0x49,0x79,0x41,0x3E},{0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},
    {0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},{0x3E,0x41,0x49,0x49,0x7A},
    {0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},{0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},
    {0x7F,0x40,0x40,0x40,0x40},{0x7F,0x02,0x0C,0x02,0x7F},{0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},
    {0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},
    {0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},{0x1F,0x20,0x40,0x20,0x1F},{0x3F,0x40,0x38,0x40,0x3F},
    {0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},{0x00,0x7F,0x41,0x41,0x00},
    {0x02,0x04,0x08,0x10,0x20},{0x00,0x41,0x41,0x7F,0x00},{0x04,0x02,0x01,0x02,0x04},{0x40,0x40,0x40,0x40,0x40}
};

static inline int iabs(int v) { return v < 0 ? -v : v; }

static inline void put_px(fm1_lcd_t *lcd, int x, int y, uint16_t col) {
    if (x >= 0 && x < FM1_LCD_W && y >= 0 && y < FM1_LCD_H) {
        lcd->fb[y * FM1_LCD_W + x] = col;
    }
}

static void fill_rect(fm1_lcd_t *lcd, int x, int y, int w, int h, uint16_t col) {
    for (int j = y; j < y + h; ++j) {
        if (j < 0 || j >= FM1_LCD_H) continue;
        for (int i = x; i < x + w; ++i) {
            if (i < 0 || i >= FM1_LCD_W) continue;
            lcd->fb[j * FM1_LCD_W + i] = col;
        }
    }
}

static void draw_rect(fm1_lcd_t *lcd, int x, int y, int w, int h, uint16_t col) {
    for (int i = x; i < x + w; ++i) { put_px(lcd, i, y, col); put_px(lcd, i, y + h - 1, col); }
    for (int j = y; j < y + h; ++j) { put_px(lcd, x, j, col); put_px(lcd, x + w - 1, j, col); }
}

static void draw_line(fm1_lcd_t *lcd, int x0, int y0, int x1, int y1, uint16_t col) {
    int dx = iabs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -iabs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        put_px(lcd, x0, y0, col);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

static void draw_circle(fm1_lcd_t *lcd, int cx, int cy, int r, uint16_t col) {
    int x = r, y = 0, err = 1 - r;
    while (x >= y) {
        put_px(lcd, cx + x, cy + y, col); put_px(lcd, cx + y, cy + x, col);
        put_px(lcd, cx - y, cy + x, col); put_px(lcd, cx - x, cy + y, col);
        put_px(lcd, cx - x, cy - y, col); put_px(lcd, cx - y, cy - x, col);
        put_px(lcd, cx + y, cy - x, col); put_px(lcd, cx + x, cy - y, col);
        y++;
        if (err < 0) err += 2 * y + 1;
        else { x--; err += 2 * (y - x + 1); }
    }
}

static void draw_char_s(fm1_lcd_t *lcd, int x, int y, char c, uint16_t col, int scale) {
    if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    if (c < 32 || c > 95) c = '?';
    const uint8_t *glyph = k_font5x7[c - 32];
    for (int ci = 0; ci < 5; ++ci) {
        uint8_t bits = glyph[ci];
        for (int row = 0; row < 7; ++row) {
            if (bits & (1 << row)) {
                if (scale == 1) put_px(lcd, x + ci, y + row, col);
                else fill_rect(lcd, x + ci * scale, y + row * scale, scale, scale, col);
            }
        }
    }
}

static int lcd_strlen(const char *s) {
    int n = 0;
    while (s[n]) n++;
    return n;
}

static void draw_text_s(fm1_lcd_t *lcd, int x, int y, const char *str, uint16_t col, int scale) {
    while (*str) {
        draw_char_s(lcd, x, y, *str++, col, scale);
        x += 6 * scale;
    }
}

static void draw_text(fm1_lcd_t *lcd, int x, int y, const char *str, uint16_t col) {
    draw_text_s(lcd, x, y, str, col, 1);
}

static void draw_text_centered(fm1_lcd_t *lcd, int x, int w, int y, const char *str, uint16_t col, int scale) {
    int tw = lcd_strlen(str) * 6 * scale - scale;
    int tx = x + (w - tw) / 2;
    draw_text_s(lcd, tx, y, str, col, scale);
}

static void draw_reel(fm1_lcd_t *lcd, int cx, int cy, int r, float turn, uint16_t col) {
    draw_circle(lcd, cx, cy, r, col);
    draw_circle(lcd, cx, cy, 4, COL_CREAM);
    for (int s = 0; s < 3; ++s) {
        float t = turn + (float)s * 0.333333f;
        int x1 = cx + (int)(boc_fast_cos_turn(t) * 4.5f);
        int y1 = cy + (int)(boc_fast_sin_turn(t) * 4.5f);
        int x2 = cx + (int)(boc_fast_cos_turn(t) * (float)(r - 2));
        int y2 = cy + (int)(boc_fast_sin_turn(t) * (float)(r - 2));
        draw_line(lcd, x1, y1, x2, y2, COL_OCHRE);
    }
}

void fm1_lcd_init(fm1_lcd_t *lcd) {
    memset(lcd, 0, sizeof(*lcd));
    lcd->selected_enc = -1;
    lcd->batt_pct = 100;
}

void fm1_lcd_notify_encoder(fm1_lcd_t *lcd, int enc_idx) {
    lcd->selected_enc = enc_idx;
    lcd->highlight_frames = 22;
}

void fm1_lcd_toast(fm1_lcd_t *lcd, const char *msg) {
    int i = 0;
    while (msg[i] && i < (int)sizeof(lcd->toast) - 1) {
        lcd->toast[i] = msg[i];
        i++;
    }
    lcd->toast[i] = '\0';
    lcd->toast_frames = 18;
}

void fm1_lcd_render(fm1_lcd_t *lcd, const boc_synth_t *s, float dt_sec) {
    fill_rect(lcd, 0, 0, FM1_LCD_W, FM1_LCD_H, COL_BG);

    /* Advance cassette reel angle modulated by live tape speed (wow, flutter & motor brake!) */
    lcd->reel_angle += dt_sec * 0.38f * s->fx.current_tape_speed;
    if (lcd->reel_angle >= 1.0f) lcd->reel_angle -= 1.0f;
    if (lcd->highlight_frames > 0) lcd->highlight_frames--;
    if (lcd->toast_frames > 0) lcd->toast_frames--;

    /* ===== TOP NFB RETRO TITLE HEADER (y=0..28) ===== */
    fill_rect(lcd, 0, 0, FM1_LCD_W, 24, COL_PANEL);
    fill_rect(lcd, 0, 24, FM1_LCD_W, 2, COL_ORANGE);
    fill_rect(lcd, 0, 26, FM1_LCD_W, 2, COL_TURQ);

    const boc_preset_t *pr = &g_boc_presets[s->current_preset];
    if (s->is_random_patch) {
        fill_rect(lcd, 4, 4, 24, 16, COL_TURQ);
        draw_text(lcd, 7, 9, "RND", COL_BG);
        draw_text(lcd, 32, 9, s->random_label, COL_CREAM);
        fill_rect(lcd, 114, 6, 52, 12, COL_PANEL_HI);
        draw_text(lcd, 117, 9, "RANDOM", COL_ORANGE);
    } else {
        /* Preset Code badge (e.g. "A01") in high-contrast orange + preset name in cream */
        char code[4] = { pr->name[0], pr->name[1], pr->name[2], '\0' };
        fill_rect(lcd, 4, 4, 24, 16, COL_ORANGE);
        draw_text(lcd, 7, 9, code, COL_BG);
        draw_text(lcd, 32, 9, pr->name + 4, COL_CREAM);
        /* Era badge */
        fill_rect(lcd, 114, 6, 52, 12, COL_TURQ_DK);
        draw_text(lcd, 117, 9, pr->era, COL_TURQ);
    }

    /* Voice Activity LEDs (fits cleanly for both 6-voice FM-1 and 8-voice Mac/WASM!) */
    int vstep = (BOC_MAX_VOICES > 6) ? 5 : 6;
    int vw    = (BOC_MAX_VOICES > 6) ? 3 : 4;
    for (int v = 0; v < BOC_MAX_VOICES; ++v) {
        uint16_t vc = s->voices[v].active ? COL_ORANGE : COL_BORDER;
        fill_rect(lcd, 170 + v * vstep, 7, vw, 10, vc);
    }

    /* Stereo peak mini VU */
    int vl = (int)(boc_clampf(s->peak_l, 0.0f, 1.0f) * 20.0f);
    int vr = (int)(boc_clampf(s->peak_r, 0.0f, 1.0f) * 20.0f);
    fill_rect(lcd, 216, 6, 20, 5, COL_BG);
    fill_rect(lcd, 216, 13, 20, 5, COL_BG);
    fill_rect(lcd, 216, 6, vl, 5, vl > 17 ? COL_RUST : COL_OCHRE);
    fill_rect(lcd, 216, 13, vr, 5, vr > 17 ? COL_RUST : COL_OCHRE);

    /* ===== SUB-HEADER BAR: ACTIVE PAGE + STATUS + CPU (y=30..44) ===== */
    const boc_ui_page_t *pg = &g_boc_ui_pages[s->current_page];
    draw_text(lcd, 6, 33, pg->title, COL_OCHRE);

    char buf[24];
    int arp_on   = (int)(s->params[P_ARP_MODE] + 0.5f);
    int media_eq = (int)(s->params[P_MEDIA_EQ] + 0.5f);
    if (s->tape_brake_held) {
        fill_rect(lcd, 154, 31, 50, 11, COL_RUST);
        draw_text(lcd, 158, 33, "BRAKE!", COL_CREAM);
    } else if (arp_on) {
        draw_text(lcd, 158, 33, "AP", COL_ORANGE);
        boc_fmt_int(buf, sizeof(buf), (int)(s->params[P_ARP_BPM] + 0.5f), 0);
        draw_text(lcd, 174, 33, buf, COL_CREAM);
    } else if (media_eq > 0 && media_eq < BOC_MEDIA_COUNT) {
        static const char *k_med[] = {"FLT", "VHS", "NFB", "AM ", "CAS"};
        draw_text(lcd, 154, 33, k_med[media_eq], COL_TURQ);
        buf[0] = 'O';
        boc_fmt_int(buf + 1, sizeof(buf) - 1, s->octave_shift, 1);
        draw_text(lcd, 176, 33, buf, COL_CREAM);
    } else {
        draw_text(lcd, 156, 33, "OCT", COL_DIM);
        boc_fmt_int(buf, sizeof(buf), s->octave_shift, 1);
        draw_text(lcd, 176, 33, buf, COL_CREAM);
    }
    if (lcd->cpu_pct > 0) {
        boc_fmt_int(buf, sizeof(buf), lcd->cpu_pct, 0);
        draw_text(lcd, 212, 33, buf, lcd->cpu_pct > 75 ? COL_RUST : COL_TURQ);
        draw_text(lcd, 226, 33, "%", COL_DIM);
    }

    /* ===== MIDDLE VISUALS: OSCILLOSCOPE (LEFT) + CASSETTE DECK (RIGHT) (y=46..118) ===== */
    fill_rect(lcd, 6, 46, 118, 72, RGB565(14, 19, 18));
    draw_rect(lcd, 6, 46, 118, 72, COL_BORDER);
    draw_line(lcd, 7, 82, 122, 82, COL_TURQ_DK);

    int prev_y = 82;
    for (int x = 0; x < 114; ++x) {
        int idx = (s->scope_w + x) & (BOC_SCOPE_SIZE - 1);
        float sample = boc_clampf(s->scope_buf[idx], -1.0f, 1.0f);
        int y = 82 - (int)(sample * 30.0f);
        if (x > 0) draw_line(lcd, 8 + x - 1, prev_y, 8 + x, y, COL_TURQ);
        prev_y = y;
    }
    draw_text(lcd, 10, 50, "HEXAGON-78", COL_DIM);

    /* Right: Animated VHS / Cassette Deck */
    fill_rect(lcd, 128, 46, 106, 72, COL_PANEL);
    draw_rect(lcd, 128, 46, 106, 72, COL_BORDER);
    draw_line(lcd, 154, 58, 208, 58, COL_DIM);
    draw_reel(lcd, 154, 73, 14, lcd->reel_angle, COL_CREAM);
    draw_reel(lcd, 208, 73, 14, lcd->reel_angle * 1.13f, COL_CREAM);

    /* Tape AGE gauge + Brake/Dropout indicator */
    float age = s->params[P_TAPE_AGE];
    draw_text(lcd, 134, 102, "AGE", COL_DIM);
    fill_rect(lcd, 155, 102, 54, 8, COL_BG);
    fill_rect(lcd, 155, 102, (int)(age * 54.0f), 8, age > 0.7f ? COL_RUST : COL_ORANGE);

    if (s->tape_brake_held) {
        draw_text(lcd, 213, 102, "BRK", COL_RUST);
    } else if (s->fx.current_dropout > 0.08f) {
        draw_text(lcd, 213, 102, "DRP", COL_RUST);
    } else {
        boc_fmt_int(buf, sizeof(buf), (int)(age * 99.0f + 0.5f), 0);
        draw_text(lcd, 215, 102, buf, COL_CREAM);
    }

    /* ===== GUIDE / TOAST STRIP (y=122..140) ===== */
    if (lcd->toast_frames > 0 && lcd->toast[0]) {
        fill_rect(lcd, 6, 122, 228, 17, COL_ORANGE);
        draw_text_centered(lcd, 6, 228, 127, lcd->toast, COL_BG, 1);
    } else if (lcd->highlight_frames > 0 && lcd->selected_enc >= 0 && lcd->selected_enc < BOC_ENCODERS_PAGE) {
        boc_param_id_t pid = pg->encoders[lcd->selected_enc];
        const boc_param_meta_t *m = &g_boc_param_meta[pid];
        char vbuf[12];
        boc_format_param_value(pid, s->params[pid], vbuf, sizeof(vbuf));
        fill_rect(lcd, 6, 122, 228, 17, COL_TURQ_DK);
        draw_rect(lcd, 6, 122, 228, 17, COL_TURQ);
        char line[32];
        int p = 0;
        line[p++] = 'K'; line[p++] = (char)('1' + lcd->selected_enc); line[p++] = ' ';
        const char *nm = m->name;
        while (*nm && p < 20) line[p++] = *nm++;
        line[p++] = ':'; line[p++] = ' ';
        const char *vs = vbuf;
        while (*vs && p < 30) line[p++] = *vs++;
        line[p] = '\0';
        draw_text_centered(lcd, 6, 228, 127, line, COL_CREAM, 1);
    } else {
        fill_rect(lcd, 6, 122, 228, 17, COL_PANEL);
        draw_rect(lcd, 6, 122, 228, 17, COL_BORDER);
        draw_text_centered(lcd, 6, 228, 127, "SEL:PG ALG:BNK PRS:PAT SEQ:RND", COL_DIM, 1);
    }

    /* ===== BOTTOM ROW: 4 BIG SPACIOUS K1..K4 KNOB CARDS (y=144..234) ===== */
    /* Matches the 4 physical FM-1 knobs KNOB 1 | KNOB 2 | KNOB 3 | KNOB 4 left-to-right! */
    for (int e = 0; e < BOC_ENCODERS_PAGE; ++e) {
        int cw = 55;
        int ch = 90;
        int cx = 6 + e * (cw + 3);
        int cy = 144;

        boc_param_id_t pid = pg->encoders[e];
        const boc_param_meta_t *m = &g_boc_param_meta[pid];
        float val = s->params[pid];
        float norm = boc_clampf((val - m->min_val) / (m->max_val - m->min_val), 0.0f, 1.0f);

        int is_sel = (lcd->highlight_frames > 0 && lcd->selected_enc == e);
        fill_rect(lcd, cx, cy, cw, ch, is_sel ? COL_PANEL_HI : COL_PANEL);
        draw_rect(lcd, cx, cy, cw, ch, is_sel ? COL_ORANGE : COL_BORDER);

        /* Top K1..K4 badge header */
        fill_rect(lcd, cx + 1, cy + 1, cw - 2, 14, is_sel ? COL_ORANGE : COL_TURQ_DK);
        char ktag[3] = { 'K', (char)('1' + e), '\0' };
        draw_text_centered(lcd, cx, cw, cy + 5, ktag, is_sel ? COL_BG : COL_TURQ, 1);

        /* Parameter short name */
        draw_text_centered(lcd, cx, cw, cy + 21, m->short_name, is_sel ? COL_ORANGE : COL_OCHRE, 1);

        /* Crisp horizontal gauge bar */
        int bw = cw - 10;
        fill_rect(lcd, cx + 5, cy + 36, bw, 13, COL_BG);
        draw_rect(lcd, cx + 5, cy + 36, bw, 13, COL_BORDER);
        int fill_w = (int)(norm * (float)(bw - 2) + 0.5f);
        uint16_t bar_col = (pid == P_TAPE_AGE) ? COL_ORANGE : COL_TURQ;
        if (fill_w > 0) fill_rect(lcd, cx + 6, cy + 37, fill_w, 11, bar_col);

        /* Big readable value readout (2x scale if <= 4 chars, else crisp 1x) */
        char vbuf[10];
        boc_format_param_value(pid, val, vbuf, sizeof(vbuf));
        int vlen = lcd_strlen(vbuf);
        if (vlen <= 4) {
            draw_text_centered(lcd, cx, cw, cy + 60, vbuf, COL_CREAM, 2);
        } else {
            draw_text_centered(lcd, cx, cw, cy + 64, vbuf, COL_CREAM, 1);
        }
    }
}

void fm1_lcd_to_rgba8888(const fm1_lcd_t *lcd, uint32_t *rgba_out) {
    for (int i = 0; i < FM1_LCD_W * FM1_LCD_H; ++i) {
        uint16_t c = lcd->fb[i];
        uint8_t r = (uint8_t)(((c >> 11) & 0x1F) * 255 / 31);
        uint8_t g = (uint8_t)(((c >> 5)  & 0x3F) * 255 / 63);
        uint8_t b = (uint8_t)(( c        & 0x1F) * 255 / 31);
        rgba_out[i] = ((uint32_t)0xFF << 24) | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
    }
}

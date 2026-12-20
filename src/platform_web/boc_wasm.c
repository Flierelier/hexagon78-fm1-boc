/* SPDX-License-Identifier: MPL-2.0
 * Hexagon-78 WebAssembly Build (zero-libc, zero-libm freestanding C99)
 * Runs the EXACT same DSP engine & 240x240 RGB565 LCD UI as the M-VAVE FM-1 hardware!
 */

#include <stdint.h>
#include <stddef.h>

#define BOC_FREESTANDING 1
#define WASM_EXPORT(name) __attribute__((export_name(name)))

/* Freestanding memory helpers for wasm32 -nostdlib */
void *memset(void *dst, int c, size_t n) {
    uint8_t *p = (uint8_t *)dst;
    uint8_t v = (uint8_t)c;
    for (size_t i = 0; i < n; ++i) p[i] = v;
    return dst;
}

void *memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; ++i) d[i] = s[i];
    return dst;
}

size_t strlen(const char *s) {
    size_t n = 0;
    while (s[n]) n++;
    return n;
}

/* Unity build of exact Hexagon-78 DSP + 240x240 LCD UI */
#include "../dsp/boc_math.c"
#include "../dsp/boc_voice.c"
#include "../dsp/boc_texture.c"
#include "../dsp/boc_fx.c"
#include "../dsp/boc_presets.c"
#include "../dsp/boc_synth.c"
#include "../ui/fm1_lcd.c"

static boc_synth_t g_synth;
static fm1_lcd_t   g_lcd;
static float       g_out_l[BOC_BLOCK_SIZE];
static float       g_out_r[BOC_BLOCK_SIZE];
static uint32_t    g_rgba[FM1_LCD_W * FM1_LCD_H];

WASM_EXPORT("wasm_init")
void wasm_init(void) {
    boc_synth_init(&g_synth);
    fm1_lcd_init(&g_lcd);
}

WASM_EXPORT("wasm_process")
void wasm_process(int num_frames) {
    if (num_frames < 1) return;
    if (num_frames > BOC_BLOCK_SIZE) num_frames = BOC_BLOCK_SIZE;
    boc_synth_process(&g_synth, g_out_l, g_out_r, num_frames);
}

WASM_EXPORT("wasm_out_l")
uintptr_t wasm_out_l(void) { return (uintptr_t)g_out_l; }

WASM_EXPORT("wasm_out_r")
uintptr_t wasm_out_r(void) { return (uintptr_t)g_out_r; }

WASM_EXPORT("wasm_render_lcd")
uintptr_t wasm_render_lcd(float dt_sec) {
    fm1_lcd_render(&g_lcd, &g_synth, dt_sec);
    fm1_lcd_to_rgba8888(&g_lcd, g_rgba);
    return (uintptr_t)g_rgba;
}

WASM_EXPORT("wasm_note_on")
void wasm_note_on(int midi, float vel) {
    boc_synth_note_on(&g_synth, midi, vel);
}

WASM_EXPORT("wasm_note_off")
void wasm_note_off(int midi) {
    boc_synth_note_off(&g_synth, midi);
}

WASM_EXPORT("wasm_all_notes_off")
void wasm_all_notes_off(void) {
    boc_synth_all_notes_off(&g_synth);
}

WASM_EXPORT("wasm_cc")
void wasm_cc(int cc, int val) {
    boc_synth_cc(&g_synth, cc, val);
}

WASM_EXPORT("wasm_pitch_bend")
void wasm_pitch_bend(float bend) {
    boc_synth_pitch_bend(&g_synth, bend);
}

WASM_EXPORT("wasm_encoder_turn")
void wasm_encoder_turn(int slot, int delta) {
    if (slot < 0 || slot >= BOC_ENCODERS_PAGE) return;
    boc_synth_encoder_turn(&g_synth, slot, delta);
    fm1_lcd_notify_encoder(&g_lcd, slot);
}

WASM_EXPORT("wasm_set_param_norm")
void wasm_set_param_norm(int slot, float norm) {
    if (slot < 0 || slot >= BOC_ENCODERS_PAGE) return;
    boc_param_id_t pid = g_boc_ui_pages[g_synth.current_page].encoders[slot];
    const boc_param_meta_t *m = &g_boc_param_meta[pid];
    float v = boc_lerpf(m->min_val, m->max_val, boc_clampf(norm, 0.0f, 1.0f));
    boc_synth_set_param(&g_synth, pid, v);
    fm1_lcd_notify_encoder(&g_lcd, slot);
}

WASM_EXPORT("wasm_get_param_norm")
float wasm_get_param_norm(int slot) {
    if (slot < 0 || slot >= BOC_ENCODERS_PAGE) return 0.0f;
    boc_param_id_t pid = g_boc_ui_pages[g_synth.current_page].encoders[slot];
    const boc_param_meta_t *m = &g_boc_param_meta[pid];
    return boc_clampf((g_synth.params[pid] - m->min_val) / (m->max_val - m->min_val), 0.0f, 1.0f);
}

WASM_EXPORT("wasm_set_page")
void wasm_set_page(int page) {
    boc_synth_set_page(&g_synth, page);
}

WASM_EXPORT("wasm_get_page")
int wasm_get_page(void) { return g_synth.current_page; }

WASM_EXPORT("wasm_load_preset")
void wasm_load_preset(int idx) {
    boc_synth_load_preset(&g_synth, idx);
}

WASM_EXPORT("wasm_get_preset")
int wasm_get_preset(void) { return g_synth.current_preset; }

WASM_EXPORT("wasm_select_bank")
void wasm_select_bank(int bank) {
    if (bank < 0) bank = BOC_NUM_BANKS - 1;
    if (bank >= BOC_NUM_BANKS) bank = 0;
    boc_synth_select_bank(&g_synth, bank);
    char msg[32];
    const char *pfx = "BANK ";
    const char *bn = g_boc_bank_names[bank];
    int p = 0;
    while (pfx[p]) { msg[p] = pfx[p]; p++; }
    while (*bn && p < 30) msg[p++] = *bn++;
    msg[p] = '\0';
    fm1_lcd_toast(&g_lcd, msg);
}

WASM_EXPORT("wasm_randomize")
void wasm_randomize(uint32_t entropy) {
    const char *lbl = boc_synth_randomize_musical(&g_synth, entropy);
    char msg[32];
    const char *pfx = "RND: ";
    int p = 0;
    while (pfx[p]) { msg[p] = pfx[p]; p++; }
    while (*lbl && p < 30) msg[p++] = *lbl++;
    msg[p] = '\0';
    fm1_lcd_toast(&g_lcd, msg);
}

WASM_EXPORT("wasm_reload_preset")
void wasm_reload_preset(void) {
    boc_synth_load_preset(&g_synth, g_synth.current_preset);
    fm1_lcd_toast(&g_lcd, "PRESET RELOADED");
}

WASM_EXPORT("wasm_set_brake")
void wasm_set_brake(int held) {
    g_synth.tape_brake_held = held ? 1 : 0;
    if (held) fm1_lcd_toast(&g_lcd, "TAPE MOTOR BRAKE!");
}

WASM_EXPORT("wasm_toggle_post_rev")
void wasm_toggle_post_rev(void) {
    float nv = (g_synth.params[P_TAPE_POST_REV] >= 0.5f) ? 0.0f : 1.0f;
    boc_synth_set_param(&g_synth, P_TAPE_POST_REV, nv);
    fm1_lcd_toast(&g_lcd, nv >= 0.5f ? "TAPE: POST-REVERB" : "TAPE: PRE-REVERB");
}

WASM_EXPORT("wasm_set_octave")
void wasm_set_octave(int oct) {
    if (oct < -2) oct = -2;
    if (oct > 2)  oct = 2;
    g_synth.octave_shift = oct;
    char msg[24];
    const char *pfx = "OCTAVE ";
    int p = 0;
    while (pfx[p]) { msg[p] = pfx[p]; p++; }
    boc_fmt_int(msg + p, (int)sizeof(msg) - p, oct, 1);
    fm1_lcd_toast(&g_lcd, msg);
}

WASM_EXPORT("wasm_get_octave")
int wasm_get_octave(void) { return g_synth.octave_shift; }

WASM_EXPORT("wasm_map_key")
int wasm_map_key(int key_idx) {
    return boc_synth_map_key_to_midi(&g_synth, key_idx);
}

WASM_EXPORT("wasm_is_random")
int wasm_is_random(void) { return g_synth.is_random_patch; }

WASM_EXPORT("wasm_num_presets")
int wasm_num_presets(void) { return BOC_NUM_PRESETS; }

WASM_EXPORT("wasm_preset_name_ptr")
uintptr_t wasm_preset_name_ptr(int idx) {
    if (idx < 0 || idx >= BOC_NUM_PRESETS) idx = 0;
    return (uintptr_t)g_boc_presets[idx].name;
}

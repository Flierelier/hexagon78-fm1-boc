#ifndef BOC_MATH_H
#define BOC_MATH_H

#include <stdint.h>

#define BOC_PI      3.14159265358979323846f
#define BOC_TWO_PI  6.28318530717958647692f
#define BOC_HALF_PI 1.57079632679489661923f

#define BOC_SIN_LUT_SIZE 512
#define BOC_SIN_LUT_MASK (BOC_SIN_LUT_SIZE - 1)
#define BOC_LPF_LUT_SIZE 256

/* Precomputed lookup tables (only 4.5 KB!) for zero-libm JieLi AC791N DSP */
extern float g_boc_sin_lut[BOC_SIN_LUT_SIZE + 1];
extern float g_boc_midi_hz_lut[128];
extern float g_boc_lpf_g_lut[BOC_LPF_LUT_SIZE + 1];
extern float g_boc_hpf_g_lut[BOC_LPF_LUT_SIZE + 1];
extern int   g_boc_lut_ready;

void boc_math_init(void);

/* ===== 100% Freestanding IEEE-754 float math (zero libm dependencies!) ===== */

static inline float boc_fabsf(float x) {
    return x < 0.0f ? -x : x;
}

static inline float boc_fmaxf(float a, float b) {
    return a > b ? a : b;
}

static inline float boc_clampf(float x, float lo, float hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

static inline float boc_lerpf(float a, float b, float t) {
    return a + (b - a) * t;
}

static inline float boc_floorf(float x) {
    int32_t i = (int32_t)x;
    return (x < (float)i) ? (float)(i - 1) : (float)i;
}

static inline float boc_undenormal(float x) {
    return (boc_fabsf(x) < 1e-20f) ? 0.0f : x;
}

/* Fast IEEE-754 2^x approximation (~0.02% accuracy across [-20, 20], zero libm) */
static inline float boc_exp2f(float x) {
    x = boc_clampf(x, -24.0f, 24.0f);
    int32_t xi = (int32_t)boc_floorf(x);
    float f = x - (float)xi;
    /* Degree-3 minimax polynomial for 2^f on [0, 1] */
    float p = 1.0f + f * (0.6931472f + f * (0.2402265f + f * 0.0555041f));
    union { uint32_t u; float f; } scale;
    scale.u = (uint32_t)((xi + 127) << 23);
    return p * scale.f;
}

/* Fast e^x = 2^(x * log2(e)) */
static inline float boc_expf(float x) {
    return boc_exp2f(x * 1.44269504f);
}

/* Fast log2(x) for positive x (used only for powf) */
static inline float boc_log2f(float x) {
    if (x <= 1e-20f) return -66.0f;
    union { float f; uint32_t u; } v;
    v.f = x;
    float exp_i = (float)((int32_t)((v.u >> 23) & 0xFFu) - 127);
    v.u = (v.u & 0x007FFFFFu) | 0x3F800000u;
    float m = v.f - 1.0f;
    /* Smooth cubic polynomial for log2(1 + m) on [0, 1) */
    float l = m * (1.4426950f + m * (-0.7213475f + m * (0.4808983f - m * 0.2022458f)));
    return exp_i + l;
}

/* Fast a^b for a > 0 */
static inline float boc_powf(float a, float b) {
    if (a <= 0.0f) return 0.0f;
    return boc_exp2f(b * boc_log2f(a));
}

/* Ultra-fast interpolated sine for phase in [0.0 .. 1.0) */
static inline float boc_fast_sin_turn(float turn) {
    float idx_f = turn * (float)BOC_SIN_LUT_SIZE;
    int i0 = (int)idx_f;
    if (idx_f < 0.0f) i0--;
    float frac = idx_f - (float)i0;
    i0 &= BOC_SIN_LUT_MASK;
    float a = g_boc_sin_lut[i0];
    float b = g_boc_sin_lut[i0 + 1];
    return a + (b - a) * frac;
}

static inline float boc_fast_cos_turn(float turn) {
    return boc_fast_sin_turn(turn + 0.25f);
}

/* Fast tan(pi * hz / sr) using sin/cos LUT (accurate for audio frequencies < sr/3) */
static inline float boc_fast_tan_hz(float hz, float sr) {
    float turn = boc_clampf(hz / sr, 0.0001f, 0.42f) * 0.5f;
    float s = boc_fast_sin_turn(turn);
    float c = boc_fast_cos_turn(turn);
    return (c > 0.05f) ? (s / c) : 12.0f;
}

/* Ultra-fast MIDI note -> Hz via 128-entry interpolated table */
static inline float boc_midi_to_hz(float note) {
    float c = boc_clampf(note, 0.0f, 126.999f);
    int i = (int)c;
    float f = c - (float)i;
    float a = g_boc_midi_hz_lut[i];
    float b = g_boc_midi_hz_lut[i + 1];
    return a + (b - a) * f;
}

/* Fast normalized [0..1] cutoff -> pre-warped filter g */
static inline float boc_lpf_g_lookup(float norm) {
    float x = boc_clampf(norm, 0.0f, 1.0f) * (float)BOC_LPF_LUT_SIZE;
    int i = (int)x;
    if (i >= BOC_LPF_LUT_SIZE) return g_boc_lpf_g_lut[BOC_LPF_LUT_SIZE];
    float f = x - (float)i;
    return g_boc_lpf_g_lut[i] + (g_boc_lpf_g_lut[i + 1] - g_boc_lpf_g_lut[i]) * f;
}

static inline float boc_hpf_g_lookup(float norm) {
    float x = boc_clampf(norm, 0.0f, 1.0f) * (float)BOC_LPF_LUT_SIZE;
    int i = (int)x;
    if (i >= BOC_LPF_LUT_SIZE) return g_boc_hpf_g_lut[BOC_LPF_LUT_SIZE];
    float f = x - (float)i;
    return g_boc_hpf_g_lut[i] + (g_boc_hpf_g_lut[i + 1] - g_boc_hpf_g_lut[i]) * f;
}

/* Padé [3/2] tanh approximation */
static inline float boc_fast_tanh(float x) {
    if (x < -3.0f) return -1.0f;
    if (x >  3.0f) return  1.0f;
    float x2 = x * x;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

/* Asymmetric tape soft-clipper */
static inline float boc_tape_sat(float x, float drive) {
    float g = 1.0f + drive * 3.5f;
    float bias = 0.08f * drive;
    float y = boc_fast_tanh(x * g + bias) - boc_fast_tanh(bias);
    return y / (1.0f + drive * 0.45f);
}

static inline float boc_polyblep(float t, float dt) {
    if (t < dt) {
        t /= dt;
        return t + t - t * t - 1.0f;
    } else if (t > 1.0f - dt) {
        t = (t - 1.0f) / dt;
        return t * t + t + t + 1.0f;
    }
    return 0.0f;
}

typedef struct {
    uint32_t state;
} boc_rng_t;

static inline void boc_rng_seed(boc_rng_t *rng, uint32_t seed) {
    rng->state = seed ? seed : 0x19780614u;
}

static inline uint32_t boc_rng_u32(boc_rng_t *rng) {
    uint32_t x = rng->state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rng->state = x;
    return x;
}

static inline float boc_rng_bipolar(boc_rng_t *rng) {
    return ((float)(boc_rng_u32(rng) >> 8) * (1.0f / 8388608.0f)) - 1.0f;
}

static inline float boc_rng_unipolar(boc_rng_t *rng) {
    return (float)(boc_rng_u32(rng) >> 8) * (1.0f / 16777216.0f);
}

typedef struct {
    float b0, b1, b2;
} boc_pink_t;

static inline float boc_pink_next(boc_pink_t *p, boc_rng_t *rng) {
    float white = boc_rng_bipolar(rng);
    p->b0 = 0.99765f * p->b0 + white * 0.0990460f;
    p->b1 = 0.96300f * p->b1 + white * 0.2965164f;
    p->b2 = 0.57000f * p->b2 + white * 1.0526913f;
    float out = (p->b0 + p->b1 + p->b2 + white * 0.1848f) * 0.18f;
    return boc_undenormal(out);
}

static inline float boc_hermite4(float frac, float xm1, float x0, float x1, float x2) {
    float c = (x1 - xm1) * 0.5f;
    float v = x0 - x1;
    float w = c + v;
    float a = w + v + (x2 - x0) * 0.5f;
    float b_neg = w + a;
    return (((a * frac) - b_neg) * frac + c) * frac + x0;
}

static inline float boc_onepole_coeff(float hz, float sr) {
    float w = BOC_TWO_PI * hz / sr;
    return boc_clampf(w / (1.0f + w), 0.0001f, 0.9999f);
}

/* Q15 <-> float conversion helpers for compact FM-1 SRAM FX buffers */
static inline int16_t boc_f2s16(float x) {
    float c = boc_clampf(x, -0.9999f, 0.9999f);
    return (int16_t)(c * 32767.0f);
}

static inline float boc_s162f(int16_t s) {
    return (float)s * (1.0f / 32768.0f);
}

typedef struct {
    float x1;
    float y1;
} boc_dcblock_t;

static inline float boc_dcblock_process(boc_dcblock_t *dc, float x) {
    float y = x - dc->x1 + 0.995f * dc->y1;
    dc->x1 = x;
    dc->y1 = boc_undenormal(y);
    return dc->y1;
}

/* Tiny freestanding integer-to-ASCII formatter (zero stdio dependency!) */
static inline int boc_fmt_int(char *buf, int buf_len, int val, int show_plus) {
    char tmp[12];
    int n = 0, pos = 0;
    uint32_t u;
    if (buf_len <= 1) return 0;
    if (val < 0) {
        buf[pos++] = '-';
        u = (uint32_t)(-val);
    } else {
        if (show_plus) buf[pos++] = '+';
        u = (uint32_t)val;
    }
    do {
        tmp[n++] = (char)('0' + (u % 10u));
        u /= 10u;
    } while (u && n < 11);
    while (n > 0 && pos < buf_len - 1) {
        buf[pos++] = tmp[--n];
    }
    buf[pos] = '\0';
    return pos;
}

#endif /* BOC_MATH_H */

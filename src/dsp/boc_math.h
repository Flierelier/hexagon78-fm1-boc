#ifndef BOC_MATH_H
#define BOC_MATH_H

#include <stdint.h>

#define BOC_PI      3.14159265358979323846f
#define BOC_TWO_PI  6.28318530717958647692f
#define BOC_HALF_PI 1.57079632679489661923f

#define BOC_SIN_LUT_SIZE 512
#define BOC_SIN_LUT_MASK (BOC_SIN_LUT_SIZE - 1)
#define BOC_LPF_LUT_SIZE 256

/* Precomputed lookup tables (only 5.5 KB!) for zero-division AC791N DSP */
extern float g_boc_sin_lut[BOC_SIN_LUT_SIZE + 1];
extern float g_boc_midi_hz_lut[128];
extern float g_boc_lpf_g_lut[BOC_LPF_LUT_SIZE + 1];   /* tan(pi*fc/sr) for SVF */
extern float g_boc_lpf_G_lut[BOC_LPF_LUT_SIZE + 1];   /* g/(1+g) pre-divided for Ladder! */
extern float g_boc_hpf_g_lut[BOC_LPF_LUT_SIZE + 1];
extern int   g_boc_lut_ready;

void boc_math_init(void);

static inline float boc_fabsf(float x) { return x < 0.0f ? -x : x; }
static inline float boc_fmaxf(float a, float b) { return a > b ? a : b; }
static inline float boc_clampf(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }
static inline float boc_lerpf(float a, float b, float t) { return a + (b - a) * t; }

static inline float boc_floorf(float x) {
    int32_t i = (int32_t)x;
    return (x < (float)i) ? (float)(i - 1) : (float)i;
}

/* Flush denormals fast without branching overhead where possible */
static inline float boc_undenormal(float x) {
    return (boc_fabsf(x) < 1e-18f) ? 0.0f : x;
}

/* Fast IEEE-754 2^x (block-rate use only, zero libm) */
static inline float boc_exp2f(float x) {
    x = boc_clampf(x, -24.0f, 24.0f);
    int32_t xi = (int32_t)boc_floorf(x);
    float f = x - (float)xi;
    /* Continuous 4th-order polynomial on [0, 1]: exact at f=0 (1.0) and f=1 (2.0), max err < 1.4e-5 */
    float p = 1.0f + f * (0.6931472f + f * (0.2402265f + f * (0.0555041f + f * 0.0111222f)));
    union { uint32_t u; float f; } scale;
    scale.u = (uint32_t)((xi + 127) << 23);
    return p * scale.f;
}

static inline float boc_expf(float x) { return boc_exp2f(x * 1.44269504f); }

static inline float boc_log2f(float x) {
    if (x <= 1e-20f) return -66.0f;
    union { float f; uint32_t u; } v;
    v.f = x;
    float exp_i = (float)((int32_t)((v.u >> 23) & 0xFFu) - 127);
    v.u = (v.u & 0x007FFFFFu) | 0x3F800000u;
    float m = v.f - 1.0f;
    return exp_i + m * (1.4426950f + m * (-0.7213475f + m * (0.4808983f - m * 0.2022458f)));
}

static inline float boc_powf(float a, float b) {
    return (a <= 0.0f) ? 0.0f : boc_exp2f(b * boc_log2f(a));
}

/* Ultra-fast interpolated sine for phase in [0.0 .. 1.0) */
static inline float boc_fast_sin_turn(float turn) {
    float idx_f = turn * (float)BOC_SIN_LUT_SIZE;
    int i0 = (int)idx_f;
    if (idx_f < 0.0f) i0--;
    float frac = idx_f - (float)i0;
    i0 &= BOC_SIN_LUT_MASK;
    float a = g_boc_sin_lut[i0];
    return a + (g_boc_sin_lut[i0 + 1] - a) * frac;
}

static inline float boc_fast_cos_turn(float turn) {
    return boc_fast_sin_turn(turn + 0.25f);
}

static inline float boc_fast_tan_hz(float hz, float sr) {
    float turn = boc_clampf(hz / sr, 0.0001f, 0.42f) * 0.5f;
    float s = boc_fast_sin_turn(turn);
    float c = boc_fast_cos_turn(turn);
    return (c > 0.05f) ? (s / c) : 12.0f;
}

static inline float boc_midi_to_hz(float note) {
    float c = boc_clampf(note, 0.0f, 126.999f);
    int i = (int)c;
    float f = c - (float)i;
    float a = g_boc_midi_hz_lut[i];
    return a + (g_boc_midi_hz_lut[i + 1] - a) * f;
}

static inline float boc_lpf_g_lookup(float norm) {
    float x = boc_clampf(norm, 0.0f, 1.0f) * (float)BOC_LPF_LUT_SIZE;
    int i = (int)x;
    if (i >= BOC_LPF_LUT_SIZE) return g_boc_lpf_g_lut[BOC_LPF_LUT_SIZE];
    float f = x - (float)i;
    return g_boc_lpf_g_lut[i] + (g_boc_lpf_g_lut[i + 1] - g_boc_lpf_g_lut[i]) * f;
}

/* Pre-divided G = g/(1+g) lookup -> ZERO fdiv in Ladder filter! */
static inline float boc_lpf_G_lookup(float norm) {
    float x = boc_clampf(norm, 0.0f, 1.0f) * (float)BOC_LPF_LUT_SIZE;
    int i = (int)x;
    if (i >= BOC_LPF_LUT_SIZE) return g_boc_lpf_G_lut[BOC_LPF_LUT_SIZE];
    float f = x - (float)i;
    return g_boc_lpf_G_lut[i] + (g_boc_lpf_G_lut[i + 1] - g_boc_lpf_G_lut[i]) * f;
}

static inline float boc_hpf_g_lookup(float norm) {
    float x = boc_clampf(norm, 0.0f, 1.0f) * (float)BOC_LPF_LUT_SIZE;
    int i = (int)x;
    if (i >= BOC_LPF_LUT_SIZE) return g_boc_hpf_g_lut[BOC_LPF_LUT_SIZE];
    float f = x - (float)i;
    return g_boc_hpf_g_lut[i] + (g_boc_hpf_g_lut[i + 1] - g_boc_hpf_g_lut[i]) * f;
}

/* ZERO-DIVISION smooth cubic soft-clipper (C1 continuous, slope=1 at 0, saturates at +/-1.5)
 * ~10x faster than Padé tanh on pi32v2 FPU! */
static inline float boc_fast_tanh(float x) {
    if (x <= -1.5f) return -1.0f;
    if (x >=  1.5f) return  1.0f;
    return x * (1.0f - 0.14814815f * x * x);
}

/* ZERO-DIVISION asymmetric tape soft-clipper (caller passes precomputed gain & inv_norm) */
static inline float boc_tape_sat_fast(float x, float gain, float bias, float bias_sat, float inv_norm) {
    return (boc_fast_tanh(x * gain + bias) - bias_sat) * inv_norm;
}

/* ZERO-DIVISION PolyBLEP using precomputed inv_dt = 1/dt */
static inline float boc_polyblep_fast(float t, float dt, float inv_dt) {
    if (t < dt) {
        t *= inv_dt;
        return t + t - t * t - 1.0f;
    } else if (t > 1.0f - dt) {
        t = (t - 1.0f) * inv_dt;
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
    return (p->b0 + p->b1 + p->b2 + white * 0.1848f) * 0.18f;
}

static inline float boc_onepole_coeff(float hz, float sr) {
    float w = BOC_TWO_PI * hz / sr;
    return boc_clampf(w / (1.0f + w), 0.0001f, 0.9999f);
}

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
    dc->y1 = y;
    return y;
}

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

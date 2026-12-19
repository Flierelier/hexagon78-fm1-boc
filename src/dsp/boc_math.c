#include "boc_math.h"
#include "boc_params.h"

float g_boc_sin_lut[BOC_SIN_LUT_SIZE + 1];
float g_boc_midi_hz_lut[128];
float g_boc_lpf_g_lut[BOC_LPF_LUT_SIZE + 1];
float g_boc_hpf_g_lut[BOC_LPF_LUT_SIZE + 1];
int   g_boc_lut_ready = 0;

/* High-precision freestanding Taylor sine on [-pi/2, pi/2] for boot LUT init */
static float sin_init_rad(float x) {
    /* Reduce to [-pi, pi] */
    while (x >  BOC_PI) x -= BOC_TWO_PI;
    while (x < -BOC_PI) x += BOC_TWO_PI;
    /* Reflect to [-pi/2, pi/2] */
    if (x >  BOC_HALF_PI) x =  BOC_PI - x;
    if (x < -BOC_HALF_PI) x = -BOC_PI - x;
    float x2 = x * x;
    return x * (1.0f + x2 * (-0.16666667f + x2 * (0.008333331f + x2 * (-0.000198409f + x2 * 0.0000027526f))));
}

void boc_math_init(void) {
    if (g_boc_lut_ready) return;

    for (int i = 0; i <= BOC_SIN_LUT_SIZE; ++i) {
        float phase = (float)i / (float)BOC_SIN_LUT_SIZE;
        g_boc_sin_lut[i] = sin_init_rad(phase * BOC_TWO_PI);
    }

    for (int m = 0; m < 128; ++m) {
        g_boc_midi_hz_lut[m] = 440.0f * boc_exp2f(((float)m - 69.0f) * (1.0f / 12.0f));
    }

    /* Pre-warped 1-pole ZDF/Ladder filter g = tan(pi * fc / sr) */
    for (int i = 0; i <= BOC_LPF_LUT_SIZE; ++i) {
        float norm  = (float)i / (float)BOC_LPF_LUT_SIZE;
        float fc_lp = 36.0f * boc_powf(440.0f, norm);
        float g_lp  = boc_fast_tan_hz(boc_clampf(fc_lp, 30.0f, 17500.0f), BOC_SAMPLE_RATE);
        g_boc_lpf_g_lut[i] = boc_clampf(g_lp, 0.001f, 3.2f);

        float fc_hp = 18.0f * boc_powf(145.0f, norm);
        float g_hp  = boc_fast_tan_hz(boc_clampf(fc_hp, 18.0f, 5000.0f), BOC_SAMPLE_RATE);
        g_boc_hpf_g_lut[i] = boc_clampf(g_hp, 0.001f, 1.5f);
    }

    g_boc_lut_ready = 1;
}

#include "boc_fx.h"
#ifndef BOC_FREESTANDING
#include <string.h>
#endif

void boc_fx_init(boc_fx_t *fx) {
    memset(fx, 0, sizeof(*fx));
    boc_rng_seed(&fx->rng, 0x19701978u);
    fx->dropout_gain       = 1.0f;
    fx->dropout_target     = 1.0f;
    fx->current_tape_speed = 1.0f;
    fx->rev_grain_pos[0]   = 0.0f;
    fx->rev_grain_pos[1]   = 0.5f;
}

static inline float ring_read_hermite_i16(const int16_t *buf, int mask, int write_idx, float delay_samples) {
    float rpos = (float)write_idx - delay_samples;
    while (rpos < 0.0f) rpos += (float)(mask + 1);
    int i0 = (int)rpos;
    float frac = rpos - (float)i0;
    int im1 = (i0 - 1) & mask;
    int i1  = (i0 + 1) & mask;
    int i2  = (i0 + 2) & mask;
    i0 &= mask;
    return boc_hermite4(frac,
                        boc_s162f(buf[im1]),
                        boc_s162f(buf[i0]),
                        boc_s162f(buf[i1]),
                        boc_s162f(buf[i2]));
}

static inline float allpass_tick_i16(int16_t *buf, int len, int *idx, float input, float g) {
    float delayed = boc_s162f(buf[*idx]);
    float v = input - g * delayed;
    buf[*idx] = boc_f2s16(v);
    if (++(*idx) >= len) *idx = 0;
    return delayed + g * v;
}

/* 1. Vintage Mod FX: Juno Chorus / 4-Stage Small Stone Phaser / Tri-Phase Solina Ensemble */
static void process_mod_fx(boc_fx_t *fx, int mode, float mix, float *bl, float *br, int n) {
    if (mix < 0.005f) return;

    if (mode == BOC_MODFX_PHASER) {
        const float lfo_dt = 0.24f / BOC_SAMPLE_RATE;
        float fb = 0.35f + mix * 0.38f;
        for (int i = 0; i < n; ++i) {
            fx->chorus_lfo1 += lfo_dt;
            if (fx->chorus_lfo1 >= 1.0f) fx->chorus_lfo1 -= 1.0f;

            float sw_l = 0.5f + 0.5f * boc_fast_sin_turn(fx->chorus_lfo1);
            float sw_r = 0.5f + 0.5f * boc_fast_cos_turn(fx->chorus_lfo1);
            float a_l = 0.04f + sw_l * sw_l * 0.68f;
            float a_r = 0.04f + sw_r * sw_r * 0.68f;

            float xl = bl[i] + fx->ph_fb_l * fb;
            float xr = br[i] + fx->ph_fb_r * fb;

            for (int s = 0; s < 4; ++s) {
                float nl = a_l * (xl - fx->ph_ap_l[s]) + fx->ph_ap_l[s];
                float yl = 2.0f * nl - xl;
                fx->ph_ap_l[s] = boc_undenormal(nl);
                xl = yl;

                float nr = a_r * (xr - fx->ph_ap_r[s]) + fx->ph_ap_r[s];
                float yr = 2.0f * nr - xr;
                fx->ph_ap_r[s] = boc_undenormal(nr);
                xr = yr;
            }
            fx->ph_fb_l = boc_fast_tanh(xl);
            fx->ph_fb_r = boc_fast_tanh(xr);

            bl[i] = boc_lerpf(bl[i], (bl[i] + xl) * 0.65f, mix);
            br[i] = boc_lerpf(br[i], (br[i] + xr) * 0.65f, mix);
        }
        return;
    }

    const int mask = BOC_CHORUS_BUF_SIZE - 1;
    const float lfo1_dt = (mode == BOC_MODFX_ENSEMBLE ? 0.58f : 0.42f) / BOC_SAMPLE_RATE;
    const float lfo2_dt = (mode == BOC_MODFX_ENSEMBLE ? 5.65f : 0.67f) / BOC_SAMPLE_RATE;

    for (int i = 0; i < n; ++i) {
        float in_l = bl[i];
        float in_r = br[i];
        fx->chorus_l[fx->chorus_w] = boc_f2s16(in_l);
        fx->chorus_r[fx->chorus_w] = boc_f2s16(in_r);

        fx->chorus_lfo1 += lfo1_dt; if (fx->chorus_lfo1 >= 1.0f) fx->chorus_lfo1 -= 1.0f;
        fx->chorus_lfo2 += lfo2_dt; if (fx->chorus_lfo2 >= 1.0f) fx->chorus_lfo2 -= 1.0f;

        float w_l, w_r;
        if (mode == BOC_MODFX_ENSEMBLE) {
            float m1 = boc_fast_sin_turn(fx->chorus_lfo1) * 140.0f + boc_fast_sin_turn(fx->chorus_lfo2) * 24.0f;
            float m2 = boc_fast_sin_turn(fx->chorus_lfo1 + 0.333f) * 140.0f + boc_fast_sin_turn(fx->chorus_lfo2 + 0.333f) * 24.0f;
            float m3 = boc_fast_sin_turn(fx->chorus_lfo1 + 0.666f) * 140.0f + boc_fast_sin_turn(fx->chorus_lfo2 + 0.666f) * 24.0f;
            float t1 = ring_read_hermite_i16(fx->chorus_l, mask, fx->chorus_w, 340.0f + m1);
            float t2 = ring_read_hermite_i16(fx->chorus_r, mask, fx->chorus_w, 360.0f + m2);
            float t3 = ring_read_hermite_i16(fx->chorus_l, mask, fx->chorus_w, 380.0f + m3);
            w_l = (t1 + t3 * 0.7f) * 0.62f;
            w_r = (t2 + t3 * 0.7f) * 0.62f;
        } else {
            float mod_l = boc_fast_sin_turn(fx->chorus_lfo1) * 0.65f + boc_fast_sin_turn(fx->chorus_lfo2) * 0.35f;
            float mod_r = boc_fast_cos_turn(fx->chorus_lfo1) * 0.65f - boc_fast_sin_turn(fx->chorus_lfo2) * 0.35f;
            w_l = ring_read_hermite_i16(fx->chorus_l, mask, fx->chorus_w, 320.0f + mod_l * 165.0f);
            w_r = ring_read_hermite_i16(fx->chorus_r, mask, fx->chorus_w, 390.0f + mod_r * 175.0f);
        }

        fx->chorus_lp_l += (w_l - fx->chorus_lp_l) * 0.48f;
        fx->chorus_lp_r += (w_r - fx->chorus_lp_r) * 0.48f;

        bl[i] = boc_lerpf(in_l, (in_l + fx->chorus_lp_l) * 0.72f, mix);
        br[i] = boc_lerpf(in_r, (in_r + fx->chorus_lp_r) * 0.72f, mix);

        fx->chorus_w = (fx->chorus_w + 1) & mask;
    }
}

/* 2. Early-Sampler / VHS Lo-Fi Degrader */
static void process_lofi(boc_fx_t *fx, float amt, float *bl, float *br, int n) {
    if (amt < 0.005f) return;

    float sr_ratio = 1.0f - amt * 0.91f;
    if (sr_ratio < 0.085f) sr_ratio = 0.085f;

    float bits = 16.0f - amt * 10.5f;
    float levels = boc_exp2f(bits - 1.0f);
    float inv_levels = 1.0f / levels;

    float lp_hz = 16000.0f * boc_powf(0.14f, amt);
    float lp_c  = boc_onepole_coeff(lp_hz, BOC_SAMPLE_RATE);
    float blend = boc_clampf(amt * 3.0f, 0.0f, 1.0f);

    for (int i = 0; i < n; ++i) {
        fx->lofi_phase += sr_ratio;
        if (fx->lofi_phase >= 1.0f) {
            fx->lofi_phase -= 1.0f;
            fx->lofi_hold_l = boc_floorf(bl[i] * levels + 0.5f) * inv_levels;
            fx->lofi_hold_r = boc_floorf(br[i] * levels + 0.5f) * inv_levels;
        }
        fx->lofi_lp_l += (fx->lofi_hold_l - fx->lofi_lp_l) * lp_c;
        fx->lofi_lp_r += (fx->lofi_hold_r - fx->lofi_lp_r) * lp_c;

        bl[i] = boc_lerpf(bl[i], fx->lofi_lp_l, blend);
        br[i] = boc_lerpf(br[i], fx->lofi_lp_r, blend);
    }
}

/* 3. 5-Mode Delay: Tape Echo, Dark BBD, Reverse, Half-Speed (-1 Oct), Shimmer (+1 Oct) */
static void process_delay(boc_fx_t *fx, float time_norm, float fb_norm, float mix,
                          int mode, float age_macro, float *bl, float *br, int n) {
    if (mix < 0.004f) return;
    const int mask = BOC_DELAY_BUF_SIZE - 1;

    /* Delay time: 45 ms .. 0.70 s stereo (fits cleanly in 128 KB FM-1 SRAM!) */
    float dly_sec = 0.045f * boc_powf(15.2f, boc_clampf(time_norm, 0.0f, 1.0f));
    float dly_samples_l = boc_clampf(dly_sec * BOC_SAMPLE_RATE, 256.0f, (float)(BOC_DELAY_BUF_SIZE - 1024));
    float dly_samples_r = dly_samples_l * (mode == BOC_DLY_BBD ? 0.75f : 0.965f);

    float fb = boc_clampf(fb_norm * 0.88f, 0.0f, 0.88f);
    float lp_c = (mode == BOC_DLY_BBD) ? 0.16f : (0.32f - age_macro * 0.14f);
    const float hp_c = 0.015f;
    const float wow_dt = 0.58f / BOC_SAMPLE_RATE;

    float grain_len = boc_clampf(dly_samples_l, 4096.0f, 16384.0f);

    for (int i = 0; i < n; ++i) {
        float in_l = bl[i];
        float in_r = br[i];

        fx->dly_wow_phase += wow_dt;
        if (fx->dly_wow_phase >= 1.0f) fx->dly_wow_phase -= 1.0f;
        float dly_wow = boc_fast_sin_turn(fx->dly_wow_phase) * (18.0f + age_macro * 45.0f);

        float wet_l = 0.0f, wet_r = 0.0f;

        if (mode == BOC_DLY_TAPE || mode == BOC_DLY_BBD) {
            wet_l = ring_read_hermite_i16(fx->dly_l, mask, fx->dly_w, dly_samples_l + dly_wow);
            wet_r = ring_read_hermite_i16(fx->dly_r, mask, fx->dly_w, dly_samples_r - dly_wow * 0.7f);
        } else {
            float speed = (mode == BOC_DLY_REVERSE) ? -1.0f
                        : (mode == BOC_DLY_HALFSPEED ? 0.5f : 2.0f);
            float phase_step = 1.0f / grain_len;

            for (int g = 0; g < 2; ++g) {
                fx->rev_grain_pos[g] += phase_step;
                if (fx->rev_grain_pos[g] >= 1.0f) {
                    fx->rev_grain_pos[g] -= 1.0f;
                    float start_off = (mode == BOC_DLY_REVERSE) ? 64.0f
                                    : (mode == BOC_DLY_HALFSPEED ? grain_len * 0.55f : grain_len * 1.10f);
                    fx->rev_grain_read[g] = (float)fx->dly_w - start_off;
                }
                float win = 0.5f - 0.5f * boc_fast_cos_turn(fx->rev_grain_pos[g]);
                float r_delay = (float)fx->dly_w - fx->rev_grain_read[g];
                while (r_delay < 32.0f) r_delay += (float)(mask + 1);
                while (r_delay > (float)(mask - 32)) r_delay -= (float)(mask + 1);

                float gl = ring_read_hermite_i16(fx->dly_l, mask, fx->dly_w, r_delay);
                float gr = ring_read_hermite_i16(fx->dly_r, mask, fx->dly_w, r_delay + (g == 0 ? 190.0f : -190.0f));
                wet_l += gl * win;
                wet_r += gr * win;

                fx->rev_grain_read[g] += speed;
            }
            if (mode == BOC_DLY_SHIMMER) {
                float base_l = ring_read_hermite_i16(fx->dly_r, mask, fx->dly_w, dly_samples_l);
                float base_r = ring_read_hermite_i16(fx->dly_l, mask, fx->dly_w, dly_samples_r);
                wet_l = wet_l * 0.65f + base_l * 0.45f;
                wet_r = wet_r * 0.65f + base_r * 0.45f;
            }
        }

        fx->dly_fb_lp_l += (wet_l - fx->dly_fb_lp_l) * lp_c;
        fx->dly_fb_lp_r += (wet_r - fx->dly_fb_lp_r) * lp_c;
        fx->dly_fb_hp_l += (fx->dly_fb_lp_l - fx->dly_fb_hp_l) * hp_c;
        fx->dly_fb_hp_r += (fx->dly_fb_lp_r - fx->dly_fb_hp_r) * hp_c;

        float fb_l = boc_tape_sat(fx->dly_fb_lp_l - fx->dly_fb_hp_l, 0.35f + age_macro * 0.4f);
        float fb_r = boc_tape_sat(fx->dly_fb_lp_r - fx->dly_fb_hp_r, 0.35f + age_macro * 0.4f);

        float write_l = in_l + (fb_l * 0.85f + fb_r * 0.15f) * fb;
        float write_r = in_r + (fb_r * 0.85f + fb_l * 0.15f) * fb;

        fx->dly_l[fx->dly_w] = boc_f2s16(boc_fast_tanh(write_l));
        fx->dly_r[fx->dly_w] = boc_f2s16(boc_fast_tanh(write_r));
        fx->dly_w = (fx->dly_w + 1) & mask;

        bl[i] = in_l * (1.0f - mix * 0.45f) + wet_l * mix;
        br[i] = in_r * (1.0f - mix * 0.45f) + wet_r * mix;
    }
}

/* 4. Dark Vintage Hall / Spring Reverb (Dattorro stereo tank in Q15 SRAM) */
static void process_reverb(boc_fx_t *fx, float size_norm, float damp_norm, float mix,
                           float *bl, float *br, int n) {
    if (mix < 0.004f) return;

    float decay = 0.42f + boc_clampf(size_norm, 0.0f, 1.0f) * 0.51f;
    float damp_c = 0.08f + (1.0f - boc_clampf(damp_norm, 0.0f, 1.0f)) * 0.65f;
    const float mod_dt = 0.37f / BOC_SAMPLE_RATE;

    for (int i = 0; i < n; ++i) {
        float mono_in = (bl[i] + br[i]) * 0.5f;

        float x = allpass_tick_i16(fx->ap1, BOC_REV_AP1, &fx->ap1_i, mono_in, 0.72f);
        x       = allpass_tick_i16(fx->ap2, BOC_REV_AP2, &fx->ap2_i, x,       0.72f);
        x       = allpass_tick_i16(fx->ap3, BOC_REV_AP3, &fx->ap3_i, x,       0.62f);
        x       = allpass_tick_i16(fx->ap4, BOC_REV_AP4, &fx->ap4_i, x,       0.62f);

        fx->rev_mod_phase += mod_dt;
        if (fx->rev_mod_phase >= 1.0f) fx->rev_mod_phase -= 1.0f;
        int mod_off = (int)(boc_fast_sin_turn(fx->rev_mod_phase) * 11.0f);

        float l_in = x + fx->rev_tank_r * decay;
        float l1   = allpass_tick_i16(fx->l_ap1, BOC_REV_L_AP1, &fx->l_ap1_i, l_in, -0.68f);
        fx->l_d1[fx->l_d1_i] = boc_f2s16(l1);
        int l_r1 = (fx->l_d1_i + 1 + mod_off + BOC_REV_L_D1) % BOC_REV_L_D1;
        float ld1_out = boc_s162f(fx->l_d1[l_r1]);
        if (++fx->l_d1_i >= BOC_REV_L_D1) fx->l_d1_i = 0;

        fx->rev_lp_l += (ld1_out - fx->rev_lp_l) * damp_c;
        float l2 = allpass_tick_i16(fx->l_ap2, BOC_REV_L_AP2, &fx->l_ap2_i, fx->rev_lp_l * decay, 0.50f);
        fx->l_d2[fx->l_d2_i] = boc_f2s16(l2);
        float ld2_out = boc_s162f(fx->l_d2[(fx->l_d2_i + 1) % BOC_REV_L_D2]);
        if (++fx->l_d2_i >= BOC_REV_L_D2) fx->l_d2_i = 0;
        fx->rev_tank_l = boc_fast_tanh(ld2_out);

        float r_in = x + fx->rev_tank_l * decay;
        float r1   = allpass_tick_i16(fx->r_ap1, BOC_REV_R_AP1, &fx->r_ap1_i, r_in, -0.68f);
        fx->r_d1[fx->r_d1_i] = boc_f2s16(r1);
        int r_r1 = (fx->r_d1_i + 1 - mod_off + BOC_REV_R_D1) % BOC_REV_R_D1;
        float rd1_out = boc_s162f(fx->r_d1[r_r1]);
        if (++fx->r_d1_i >= BOC_REV_R_D1) fx->r_d1_i = 0;

        fx->rev_lp_r += (rd1_out - fx->rev_lp_r) * damp_c;
        float r2 = allpass_tick_i16(fx->r_ap2, BOC_REV_R_AP2, &fx->r_ap2_i, fx->rev_lp_r * decay, 0.50f);
        fx->r_d2[fx->r_d2_i] = boc_f2s16(r2);
        float rd2_out = boc_s162f(fx->r_d2[(fx->r_d2_i + 1) % BOC_REV_R_D2]);
        if (++fx->r_d2_i >= BOC_REV_R_D2) fx->r_d2_i = 0;
        fx->rev_tank_r = boc_fast_tanh(rd2_out);

        float tap_l = boc_s162f(fx->l_d1[(fx->l_d1_i + 266) % BOC_REV_L_D1]) * 0.45f
                    + boc_s162f(fx->r_d1[(fx->r_d1_i + 1990) % BOC_REV_R_D1]) * 0.35f
                    - boc_s162f(fx->l_d2[(fx->l_d2_i + 1200) % BOC_REV_L_D2]) * 0.30f;
        float tap_r = boc_s162f(fx->r_d1[(fx->r_d1_i + 353) % BOC_REV_R_D1]) * 0.45f
                    + boc_s162f(fx->l_d1[(fx->l_d1_i + 2111) % BOC_REV_L_D1]) * 0.35f
                    - boc_s162f(fx->r_d2[(fx->r_d2_i + 1066) % BOC_REV_R_D2]) * 0.30f;

        bl[i] = bl[i] * (1.0f - mix * 0.40f) + tap_l * mix * 0.95f;
        br[i] = br[i] * (1.0f - mix * 0.40f) + tap_r * mix * 0.95f;
    }
}

/* 5. Master Cassette / VHS Tape Machine */
static void process_tape_machine(boc_fx_t *fx, const float *params, float *bl, float *br, int n) {
    float age = boc_clampf(params[P_TAPE_AGE], 0.0f, 1.0f);

    float wow_amt     = boc_clampf(params[P_TAPE_WOW]      + age * 0.52f, 0.0f, 1.0f);
    float flutter_amt = boc_clampf(params[P_TAPE_FLUTTER]  + age * 0.45f, 0.0f, 1.0f);
    float sat_amt     = boc_clampf(params[P_TAPE_SAT]      + age * 0.48f, 0.0f, 1.0f);
    float tone_amt    = boc_clampf(params[P_TAPE_TONE]     + age * 0.55f, 0.0f, 1.0f);
    float drop_amt    = boc_clampf(params[P_TAPE_DROPOUTS] + age * 0.42f, 0.0f, 1.0f);

    const int mask = BOC_TAPE_BUF_SIZE - 1;

    float bump_lp_c = boc_onepole_coeff(135.0f, BOC_SAMPLE_RATE);
    float bump_hp_c = boc_onepole_coeff(48.0f,  BOC_SAMPLE_RATE);
    float oxide_hz  = 17500.0f * boc_powf(0.14f, tone_amt);
    float oxide_c   = boc_onepole_coeff(oxide_hz, BOC_SAMPLE_RATE);
    float bump_gain = tone_amt * 0.38f;

    const float wow1_dt = 0.41f / BOC_SAMPLE_RATE;
    const float wow2_dt = 0.89f / BOC_SAMPLE_RATE;
    const float flut_dt = 6.73f / BOC_SAMPLE_RATE;
    const float azim_dt = 0.23f / BOC_SAMPLE_RATE;

    float last_speed = 1.0f;

    for (int i = 0; i < n; ++i) {
        fx->tape_l[fx->tape_w] = boc_f2s16(bl[i]);
        fx->tape_r[fx->tape_w] = boc_f2s16(br[i]);

        fx->wow_phase1    += wow1_dt; if (fx->wow_phase1    >= 1.0f) fx->wow_phase1    -= 1.0f;
        fx->wow_phase2    += wow2_dt; if (fx->wow_phase2    >= 1.0f) fx->wow_phase2    -= 1.0f;
        fx->flutter_phase += flut_dt; if (fx->flutter_phase >= 1.0f) fx->flutter_phase -= 1.0f;
        fx->azimuth_phase += azim_dt; if (fx->azimuth_phase >= 1.0f) fx->azimuth_phase -= 1.0f;

        if ((i & 15) == 0) {
            fx->wow_walk     += (boc_rng_bipolar(&fx->rng) - fx->wow_walk) * 0.008f;
            fx->flutter_walk += (boc_rng_bipolar(&fx->rng) - fx->flutter_walk) * 0.08f;
        }

        float wow_sig = boc_fast_sin_turn(fx->wow_phase1) * 0.55f
                      + boc_fast_sin_turn(fx->wow_phase2) * 0.25f
                      + fx->wow_walk * 0.50f;
        float flut_sig = boc_fast_sin_turn(fx->flutter_phase) * 0.60f
                       + fx->flutter_walk * 0.55f;

        float mod_samples = wow_sig * (wow_amt * wow_amt * 340.0f)
                          + flut_sig * (flutter_amt * flutter_amt * 28.0f);
        float azim_skew   = boc_fast_sin_turn(fx->azimuth_phase) * (wow_amt * 14.0f + flutter_amt * 6.0f);

        float d_l = boc_clampf(620.0f + mod_samples + azim_skew, 16.0f, (float)(BOC_TAPE_BUF_SIZE - 32));
        float d_r = boc_clampf(620.0f + mod_samples - azim_skew, 16.0f, (float)(BOC_TAPE_BUF_SIZE - 32));

        float xl = ring_read_hermite_i16(fx->tape_l, mask, fx->tape_w, d_l);
        float xr = ring_read_hermite_i16(fx->tape_r, mask, fx->tape_w, d_r);
        fx->tape_w = (fx->tape_w + 1) & mask;

        if (drop_amt > 0.01f) {
            if (fx->dropout_timer > 0) {
                fx->dropout_timer--;
            } else {
                fx->dropout_target = 1.0f;
                float prob = 0.000018f + drop_amt * drop_amt * 0.00012f;
                if (boc_rng_unipolar(&fx->rng) < prob) {
                    fx->dropout_target = 1.0f - drop_amt * (0.25f + 0.55f * boc_rng_unipolar(&fx->rng));
                    fx->dropout_timer = 400 + (int)(boc_rng_unipolar(&fx->rng) * 3200.0f);
                }
            }
            fx->dropout_gain += (fx->dropout_target - fx->dropout_gain) * 0.0045f;
        } else {
            fx->dropout_gain += (1.0f - fx->dropout_gain) * 0.01f;
        }

        fx->bump_lp_l += (xl - fx->bump_lp_l) * bump_lp_c;
        fx->bump_hp_l += (fx->bump_lp_l - fx->bump_hp_l) * bump_hp_c;
        xl += (fx->bump_lp_l - fx->bump_hp_l) * bump_gain;

        fx->bump_lp_r += (xr - fx->bump_lp_r) * bump_lp_c;
        fx->bump_hp_r += (fx->bump_lp_r - fx->bump_hp_r) * bump_hp_c;
        xr += (fx->bump_lp_r - fx->bump_hp_r) * bump_gain;

        float peak = boc_fmaxf(boc_fabsf(xl), boc_fabsf(xr));
        float env_c = (peak > fx->tape_env) ? 0.02f : 0.0005f;
        fx->tape_env += (peak - fx->tape_env) * env_c;
        float comp = 1.0f / (1.0f + fx->tape_env * sat_amt * 0.65f);

        xl = boc_tape_sat(xl * comp, sat_amt);
        xr = boc_tape_sat(xr * comp, sat_amt);

        float drop_c = oxide_c * (0.45f + 0.55f * fx->dropout_gain);
        fx->oxide_lp_l  += (xl - fx->oxide_lp_l)  * drop_c;
        fx->oxide_lp2_l += (fx->oxide_lp_l - fx->oxide_lp2_l) * drop_c;
        fx->oxide_lp_r  += (xr - fx->oxide_lp_r)  * drop_c;
        fx->oxide_lp2_r += (fx->oxide_lp_r - fx->oxide_lp2_r) * drop_c;

        bl[i] = boc_dcblock_process(&fx->dc_l, fx->oxide_lp2_l * fx->dropout_gain);
        br[i] = boc_dcblock_process(&fx->dc_r, fx->oxide_lp2_r * fx->dropout_gain);

        last_speed = 1.0f + wow_sig * wow_amt * 0.14f + flut_sig * flutter_amt * 0.05f;
    }

    fx->current_tape_speed = last_speed;
    fx->current_dropout    = 1.0f - fx->dropout_gain;
}

void boc_fx_process_block(boc_fx_t *fx,
                          const float *params,
                          float *buf_l,
                          float *buf_r,
                          int num_samples) {
    float age = params[P_TAPE_AGE];
    int tape_post_rev = (params[P_TAPE_POST_REV] >= 0.5f) ? 1 : 0;

    process_mod_fx(fx, (int)(params[P_MODFX_MODE] + 0.5f), params[P_CHORUS_MIX],
                   buf_l, buf_r, num_samples);

    float eff_lofi = boc_clampf(params[P_LOFI_DEGRADE] + boc_fmaxf(0.0f, age - 0.55f) * 0.45f, 0.0f, 1.0f);
    process_lofi(fx, eff_lofi, buf_l, buf_r, num_samples);

    process_delay(fx,
                  params[P_DELAY_TIME],
                  params[P_DELAY_FEEDBACK],
                  params[P_DELAY_MIX],
                  (int)(params[P_DELAY_MODE] + 0.5f),
                  age,
                  buf_l, buf_r, num_samples);

    if (tape_post_rev) {
        process_reverb(fx, params[P_REVERB_SIZE], params[P_REVERB_DAMP], params[P_REVERB_MIX],
                       buf_l, buf_r, num_samples);
        process_tape_machine(fx, params, buf_l, buf_r, num_samples);
    } else {
        process_tape_machine(fx, params, buf_l, buf_r, num_samples);
        process_reverb(fx, params[P_REVERB_SIZE], params[P_REVERB_DAMP], params[P_REVERB_MIX],
                       buf_l, buf_r, num_samples);
    }

    float vol = params[P_MASTER_VOL] * 1.15f;
    for (int i = 0; i < num_samples; ++i) {
        buf_l[i] = boc_fast_tanh(buf_l[i] * vol);
        buf_r[i] = boc_fast_tanh(buf_r[i] * vol);
    }
}

#include "boc_texture.h"
#ifndef BOC_FREESTANDING
#include <string.h>
#endif

void boc_texture_init(boc_texture_t *t) {
    memset(t, 0, sizeof(*t));
    boc_rng_seed(&t->rng, 0x19780420u);
    t->current_root_midi = 45.0f;
}

void boc_texture_set_root(boc_texture_t *t, int midi_note) {
    int n = midi_note;
    while (n > 59) n -= 12;
    while (n < 36) n += 12;
    t->current_root_midi = (float)n;
}

void boc_texture_process(boc_texture_t *t,
                         int tex_mode,
                         float vinyl_hiss_amt,
                         float drone_level,
                         float drone_pitch_norm,
                         float age_macro,
                         float *out_l,
                         float *out_r,
                         int num_samples) {
    /* Pure user-controlled field level: FLVL=0% -> 100% DEAD SILENT noise floor! */
    float eff_tex = boc_clampf(vinyl_hiss_amt, 0.0f, 1.0f);
    if (eff_tex < 0.002f && drone_level < 0.002f) return;
    /* Smooth quadratic taper so low FLVL values are whisper-subtle */
    float tex_gain = eff_tex * (0.35f + 0.65f * eff_tex);

    float drone_midi = (drone_pitch_norm < 0.05f)
                       ? t->current_root_midi
                       : (36.0f + drone_pitch_norm * 36.0f);
    float drone_hz = boc_midi_to_hz(drone_midi);

    float block_dt = (float)num_samples * (1.0f / BOC_SAMPLE_RATE);
    t->drift_p1 += 0.17f * block_dt; if (t->drift_p1 >= 1.0f) t->drift_p1 -= 1.0f;
    t->drift_p2 += 0.29f * block_dt; if (t->drift_p2 >= 1.0f) t->drift_p2 -= 1.0f;

    float d1 = 1.0f + boc_fast_sin_turn(t->drift_p1) * (0.004f + age_macro * 0.008f);
    float d2 = 1.0f + boc_fast_sin_turn(t->drift_p2) * (0.006f + age_macro * 0.010f);

    float dt1 = (drone_hz * d1) * (1.0f / BOC_SAMPLE_RATE);
    float dt2 = (drone_hz * 1.4983f * d2) * (1.0f / BOC_SAMPLE_RATE);
    float dt3 = (drone_hz * 0.5004f) * (1.0f / BOC_SAMPLE_RATE);

    float bp_hz = boc_clampf(drone_hz * 2.0f + boc_fast_sin_turn(t->drift_p1) * 140.0f, 180.0f, 3200.0f);
    float g = boc_fast_tan_hz(bp_hz, BOC_SAMPLE_RATE);
    float k = 0.22f;
    float a1 = 1.0f / (1.0f + g * (g + k));
    float a2 = g * a1;
    float a3 = g * a2;

    const float hum_dt  = 50.0f / BOC_SAMPLE_RATE;
    const float proj_dt = 18.0f / BOC_SAMPLE_RATE; /* Classic 18fps 16mm silent/NFB projector */

    for (int i = 0; i < num_samples; ++i) {
        float tex_l = 0.0f, tex_r = 0.0f;

        if (eff_tex > 0.002f) {
            float pn = boc_pink_next(&t->pink_hiss, &t->rng);
            t->hiss_hp += (pn - t->hiss_hp) * 0.08f;
            float hp_sig = pn - t->hiss_hp;
            t->hiss_lp += (hp_sig - t->hiss_lp) * 0.32f;
            float hiss = t->hiss_lp * (0.0075f * tex_gain);

            t->hum_phase += hum_dt; if (t->hum_phase >= 1.0f) t->hum_phase -= 1.0f;
            float hum = (boc_fast_sin_turn(t->hum_phase) * 0.7f +
                         boc_fast_sin_turn(t->hum_phase * 2.0f) * 0.3f) * (0.0018f * tex_gain);

            switch (tex_mode) {
                case BOC_TEX_RAIN_TAPE: {
                    /* Soft stereo rain on windowpane + gentle droplet taps */
                    float w2 = boc_rng_bipolar(&t->rng);
                    t->rain_lp_l += (pn * 0.7f + w2 * 0.25f - t->rain_lp_l) * 0.12f;
                    t->rain_lp_r += (pn * 0.65f - w2 * 0.28f - t->rain_lp_r) * 0.10f;
                    if (boc_rng_unipolar(&t->rng) < 0.0009f * eff_tex) {
                        t->crackle_env += 0.35f * boc_rng_bipolar(&t->rng);
                    }
                    t->crackle_env *= 0.88f;
                    tex_l += t->rain_lp_l * 0.022f * tex_gain + t->crackle_env * 0.010f * tex_gain + hiss * 0.45f;
                    tex_r += t->rain_lp_r * 0.022f * tex_gain - t->crackle_env * 0.008f * tex_gain + hiss * 0.45f;
                    break;
                }
                case BOC_TEX_SHORTWAVE: {
                    /* Eerie Numbers Station / Shortwave Radio static + drifting heterodyne carrier */
                    t->sw_drift_phase += 0.11f / BOC_SAMPLE_RATE;
                    if (t->sw_drift_phase >= 1.0f) t->sw_drift_phase -= 1.0f;
                    float fade = 0.45f + 0.55f * boc_fast_sin_turn(t->sw_drift_phase);
                    float sw_hz = 1180.0f + boc_fast_sin_turn(t->sw_drift_phase * 2.3f) * 190.0f;
                    t->sw_carrier_phase += sw_hz * (1.0f / BOC_SAMPLE_RATE);
                    if (t->sw_carrier_phase >= 1.0f) t->sw_carrier_phase -= 1.0f;
                    float carrier = boc_fast_sin_turn(t->sw_carrier_phase) * 0.007f * fade * tex_gain;

                    if (boc_rng_unipolar(&t->rng) < 0.00014f * eff_tex) t->sw_pip_env = 1.0f;
                    t->sw_pip_env *= 0.9985f;
                    float pip = boc_fast_sin_turn(t->sw_carrier_phase * 0.66f) * t->sw_pip_env * 0.009f * tex_gain;

                    float sw_noise = t->hiss_lp * (0.014f * (0.4f + 0.6f * fade) * tex_gain);
                    tex_l += sw_noise + carrier + pip + hum;
                    tex_r += sw_noise * 0.88f - carrier * 0.7f + pip + hum;
                    break;
                }
                case BOC_TEX_PROJECTOR: {
                    /* 16mm National Film Board of Canada projector shutter flutter + optical dust */
                    t->proj_phase += proj_dt;
                    if (t->proj_phase >= 1.0f) {
                        t->proj_phase -= 1.0f;
                        t->pop_env += 0.40f + 0.30f * boc_rng_unipolar(&t->rng);
                    }
                    t->pop_env *= 0.992f;
                    float shutter = 0.65f + 0.35f * boc_fast_sin_turn(t->proj_phase);
                    float clatter = (boc_pink_next(&t->pink_drone, &t->rng) * 0.30f + 0.12f) * t->pop_env * 0.014f * tex_gain;
                    tex_l += hiss * 0.85f * shutter + clatter + hum * 1.1f;
                    tex_r += hiss * 0.78f * shutter + clatter * 0.85f + hum * 1.1f;
                    break;
                }
                case BOC_TEX_WIND_SEA: {
                    /* Scottish Highlands wind / distant ocean wash */
                    t->sw_drift_phase += 0.085f / BOC_SAMPLE_RATE;
                    if (t->sw_drift_phase >= 1.0f) t->sw_drift_phase -= 1.0f;
                    float swell = 0.35f + 0.65f * (0.5f + 0.5f * boc_fast_sin_turn(t->sw_drift_phase));
                    float wc = 0.035f + swell * 0.11f;
                    t->rain_lp_l += (pn - t->rain_lp_l) * wc;
                    t->rain_lp_r += (pn * 0.85f + boc_rng_bipolar(&t->rng) * 0.15f - t->rain_lp_r) * (wc * 0.85f);
                    tex_l += t->rain_lp_l * 0.028f * swell * tex_gain + hiss * 0.30f;
                    tex_r += t->rain_lp_r * 0.028f * (1.25f - swell * 0.45f) * tex_gain + hiss * 0.30f;
                    break;
                }
                case BOC_TEX_VHS_STATIC: {
                    /* Late-night VHS tracking buzz + 60Hz CRT hum + gentle oxide hiss */
                    t->sw_carrier_phase += 60.0f / BOC_SAMPLE_RATE;
                    if (t->sw_carrier_phase >= 1.0f) t->sw_carrier_phase -= 1.0f;
                    float crt = (boc_fast_sin_turn(t->sw_carrier_phase) * 0.55f
                               + boc_fast_sin_turn(t->sw_carrier_phase * 2.0f) * 0.35f
                               + boc_fast_sin_turn(t->sw_carrier_phase * 3.0f) * 0.20f) * (0.005f * tex_gain);
                    t->proj_phase += 25.0f / BOC_SAMPLE_RATE;
                    if (t->proj_phase >= 1.0f) t->proj_phase -= 1.0f;
                    float head_sw = (t->proj_phase < 0.03f) ? (pn * 0.012f * tex_gain) : 0.0f;
                    tex_l += hiss * 0.90f + crt + head_sw;
                    tex_r += hiss * 0.82f + crt * 0.90f - head_sw * 0.7f;
                    break;
                }
                case BOC_TEX_VINYL_HISS:
                default: {
                    float r = boc_rng_unipolar(&t->rng);
                    float crackle_prob = 0.00018f + eff_tex * 0.0012f;
                    float pop_prob     = 0.00003f + eff_tex * 0.00016f;
                    if (r < crackle_prob) {
                        t->crackle_env += (0.25f + 0.75f * boc_rng_unipolar(&t->rng)) *
                                          (boc_rng_unipolar(&t->rng) > 0.5f ? 1.0f : -1.0f);
                    }
                    if (r > (1.0f - pop_prob)) {
                        t->pop_env += 0.85f * (boc_rng_unipolar(&t->rng) > 0.5f ? 1.0f : -1.0f);
                    }
                    t->crackle_env *= 0.78f;
                    t->pop_env     *= 0.93f;
                    float raw_crackle = (t->crackle_env * 0.65f + t->pop_env * 0.35f) * 0.022f * tex_gain;
                    t->crackle_lp += (raw_crackle - t->crackle_lp) * 0.45f;

                    tex_l += hiss + t->crackle_lp + hum;
                    tex_r += hiss * 0.92f + (raw_crackle - t->crackle_lp * 0.35f) + hum;
                    break;
                }
            }
        }

        if (drone_level > 0.002f) {
            t->drone_p1 += dt1; if (t->drone_p1 >= 1.0f) t->drone_p1 -= 1.0f;
            t->drone_p2 += dt2; if (t->drone_p2 >= 1.0f) t->drone_p2 -= 1.0f;
            t->drone_p3 += dt3; if (t->drone_p3 >= 1.0f) t->drone_p3 -= 1.0f;

            float s1 = boc_fast_sin_turn(t->drone_p1);
            float s2 = boc_fast_sin_turn(t->drone_p2) * 0.55f;
            float s3 = boc_fast_sin_turn(t->drone_p3) * 0.65f;

            float dn = boc_pink_next(&t->pink_drone, &t->rng);
            float v3 = dn - t->bp_ic2;
            float v1 = a1 * t->bp_ic1 + a2 * v3;
            float v2 = t->bp_ic2 + a2 * t->bp_ic1 + a3 * v3;
            t->bp_ic1 = boc_undenormal(2.0f * v1 - t->bp_ic1);
            t->bp_ic2 = boc_undenormal(2.0f * v2 - t->bp_ic2);

            float d_body = boc_fast_tanh((s1 + s2 + s3) * 0.55f) * 0.11f;
            float d_air  = v1 * 0.015f;
            tex_l += (d_body + d_air) * drone_level;
            tex_r += (d_body * 0.95f - d_air * 0.85f + s2 * 0.03f) * drone_level;
        }

        out_l[i] += tex_l;
        out_r[i] += tex_r;
    }
}

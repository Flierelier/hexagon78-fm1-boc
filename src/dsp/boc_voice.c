#include "boc_voice.h"
#ifndef BOC_FREESTANDING
#include <string.h>
#endif

static const float k_fm_ratios[12] = {
    0.5f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f,
    3.5f, 4.0f, 5.0f, 2.005f, 2.756f, 3.012f
};

static const float k_vowel_f1[4] = { 340.0f, 700.0f, 310.0f, 260.0f };
static const float k_vowel_f2[4] = { 760.0f, 1180.0f, 2200.0f, 920.0f };

/* Musical cubic time curves (zero powf!) matching LCD ms/s display 1-to-1:
 *   Attack:  0% = 2ms, 25% = 0.11s, 50% = 0.85s, 75% = 2.8s, 100% = 6.6s
 *   Decay:   0% = 15ms, 50% = 0.94s, 100% = 7.0s
 *   Release: 0% = 15ms, 50% = 1.20s, 100% = 9.0s */
static inline float adsr_attack_sec(float norm) {
    float n = boc_clampf(norm, 0.0f, 1.0f);
    return 0.002f + 0.14f * n * n + 6.50f * n * n * n;
}
static inline float adsr_decay_sec(float norm) {
    float n = boc_clampf(norm, 0.0f, 1.0f);
    return 0.015f + 0.45f * n * n + 6.50f * n * n * n;
}
static inline float adsr_release_sec(float norm) {
    float n = boc_clampf(norm, 0.0f, 1.0f);
    return 0.015f + 0.50f * n * n + 8.50f * n * n * n;
}

static inline float exp_decay_coeff(float sec, float sr) {
    float samples = sec * sr;
    if (samples < 1.0f) samples = 1.0f;
    float u = 4.5f / samples;
    /* Exact Taylor series for 1 - exp(-u): eliminates float32 cancellation on 0.015s..9.0s tails! */
    if (u <= 0.5f) {
        return u * (1.0f - u * (0.5f - u * (0.16666667f - u * 0.04166667f)));
    }
    return 1.0f - boc_expf(-u);
}

static void adsr_update_rates(boc_adsr_t *e, float atk, float dec, float sus, float rel,
                              float scale, float sr) {
    float a_samples = adsr_attack_sec(atk) * scale * sr;
    if (a_samples < 1.0f) a_samples = 1.0f;
    e->attack_rate  = 1.0f / a_samples; /* True linear attack increment! */
    e->decay_rate   = exp_decay_coeff(adsr_decay_sec(dec) * scale, sr);
    e->sustain      = boc_clampf(sus, 0.0f, 1.0f);
    e->release_rate = exp_decay_coeff(adsr_release_sec(rel) * scale, sr);
    e->last_atk     = atk;
    e->last_dec     = dec;
    e->last_rel     = rel;
}

static inline void adsr_sync_live(boc_adsr_t *e, float atk, float dec, float sus, float rel,
                                  float scale, float sr) {
    e->sustain = boc_clampf(sus, 0.0f, 1.0f);
    if (atk != e->last_atk || dec != e->last_dec || rel != e->last_rel) {
        adsr_update_rates(e, atk, dec, sus, rel, scale, sr);
    }
}

static inline float adsr_tick(boc_adsr_t *e) {
    switch (e->stage) {
        case ENV_ATTACK:
            /* True linear ramp so long 1s..6.6s swells bloom evenly across the full duration! */
            e->value += e->attack_rate;
            if (e->value >= 1.0f) {
                e->value = 1.0f;
                e->stage = ENV_DECAY;
            }
            break;
        case ENV_DECAY:
            e->value += (e->sustain - e->value) * e->decay_rate;
            if (e->value <= e->sustain + 5e-4f) {
                e->stage = ENV_SUSTAIN;
            }
            break;
        case ENV_SUSTAIN:
            e->value += (e->sustain - e->value) * 0.01f;
            break;
        case ENV_RELEASE:
            e->value += (0.0f - e->value) * e->release_rate;
            if (e->value < 1e-4f) {
                e->value = 0.0f;
                e->stage = ENV_IDLE;
            }
            break;
        case ENV_IDLE:
        default:
            e->value = 0.0f;
            break;
    }
    return e->value;
}

static inline float svf_bp_tick(float in, float a1, float a2, float a3, float *ic1, float *ic2) {
    float v3 = in - *ic2;
    float v1 = a1 * (*ic1) + a2 * v3;
    float v2 = (*ic2) + a2 * (*ic1) + a3 * v3;
    *ic1 = 2.0f * v1 - (*ic1);
    *ic2 = 2.0f * v2 - (*ic2);
    return v1;
}

static const float k_voice_drift_rates[8] = {
    0.113f, 0.167f, 0.211f, 0.139f, 0.193f, 0.251f, 0.097f, 0.229f
};

static const float k_voice_pans[8] = {
    -0.40f, 0.36f, -0.20f, 0.24f, -0.46f, 0.44f, -0.10f, 0.14f
};

void boc_voice_init(boc_voice_t *v, int voice_idx) {
    memset(v, 0, sizeof(*v));
    boc_rng_seed(&v->rng, 0x19690001u + (uint32_t)voice_idx * 0x9E3779B9u);

    v->cal_pitch_cents  = boc_rng_bipolar(&v->rng) * 8.5f;
    v->cal_cutoff_ratio = boc_rng_bipolar(&v->rng) * 0.14f;
    v->cal_env_scale    = 1.0f + boc_rng_bipolar(&v->rng) * 0.10f;

    float pan = k_voice_pans[voice_idx & 7];
    float angle = (pan * 0.5f + 0.5f) * 0.25f;
    v->pan_l = boc_fast_cos_turn(angle);
    v->pan_r = boc_fast_sin_turn(angle);

    v->drift_rate   = k_voice_drift_rates[voice_idx & 7];
    v->drift_phase  = boc_rng_unipolar(&v->rng);
    v->drift_target = boc_rng_bipolar(&v->rng);
}

void boc_voice_note_on(boc_voice_t *v, int midi_note, float velocity,
                       float start_note, uint32_t age_counter,
                       const float *params) {
    v->active       = 1;
    v->gate         = 1;
    v->midi_note    = midi_note;
    v->velocity     = boc_clampf(velocity, 0.05f, 1.0f);
    v->target_note  = (float)midi_note;
    v->current_note = (params[P_GLIDE] > 0.01f && start_note > 0.0f) ? start_note : (float)midi_note;
    v->age          = age_counter;

    if (v->amp_env.stage == ENV_IDLE) {
        v->amp_env.value  = 0.0f;
        v->filt_env.value = 0.0f;
        v->phase_a1    = boc_rng_unipolar(&v->rng);
        v->phase_a2    = boc_rng_unipolar(&v->rng);
        v->phase_a3    = boc_rng_unipolar(&v->rng);
        v->phase_sub   = boc_rng_unipolar(&v->rng);
        v->phase_b_car = boc_rng_unipolar(&v->rng);
        v->phase_b_mod = boc_rng_unipolar(&v->rng);
        v->phase_b_mod2= boc_rng_unipolar(&v->rng);
        v->b_fb_prev   = 0.0f;
    }

    v->pitch_sag_env = 1.0f;
    v->b_pluck_env   = 1.0f;

    /* Compute ADSR rates once at note-on (zero powf/expf per block!) */
    adsr_update_rates(&v->amp_env,
                      params[P_AMP_ATTACK], params[P_AMP_DECAY],
                      params[P_AMP_SUSTAIN], params[P_AMP_RELEASE],
                      v->cal_env_scale, BOC_SAMPLE_RATE);
    adsr_update_rates(&v->filt_env,
                      params[P_FILT_ATTACK], params[P_FILT_DECAY],
                      0.25f, params[P_FILT_RELEASE],
                      v->cal_env_scale, BOC_SAMPLE_RATE);

    v->amp_env.stage  = ENV_ATTACK;
    v->filt_env.stage = ENV_ATTACK;
}

void boc_voice_note_off(boc_voice_t *v) {
    v->gate = 0;
    if (v->amp_env.stage != ENV_IDLE)  v->amp_env.stage  = ENV_RELEASE;
    if (v->filt_env.stage != ENV_IDLE) v->filt_env.stage = ENV_RELEASE;
}

/* Layer A: ZERO-DIVISION PolyBLEP vintage analog waveforms */
static inline float render_layer_a(boc_voice_t *v, float dt, float inv_dt,
                                   float dt2, float inv_dt2, float dt3, float inv_dt3,
                                   float dt_sub, float inv_dt_sub,
                                   int wave, float detune, float pwm,
                                   float sub_lvl, float noise_lvl, float f_env) {
    v->phase_a1 += dt;
    int wrapped = 0;
    if (v->phase_a1 >= 1.0f) { v->phase_a1 -= 1.0f; wrapped = 1; }

    v->phase_a2 += dt2;
    if (v->phase_a2 >= 1.0f) v->phase_a2 -= 1.0f;

    v->phase_sub += dt_sub;
    if (v->phase_sub >= 1.0f) v->phase_sub -= 1.0f;

    float p1 = v->phase_a1;
    float p2 = v->phase_a2;
    float pw = boc_clampf(0.10f + pwm * 0.80f, 0.08f, 0.92f);

    float osc = 0.0f;
    switch (wave) {
        case BOC_WAVE_SAW: {
            float s1 = 2.0f * p1 - 1.0f - boc_polyblep_fast(p1, dt, inv_dt);
            float s2 = 2.0f * p2 - 1.0f - boc_polyblep_fast(p2, dt2, inv_dt2);
            osc = (detune > 0.02f) ? ((s1 + s2) * 0.54f) : s1;
            break;
        }
        case BOC_WAVE_PULSE: {
            float p1_pw = p1 + 1.0f - pw; if (p1_pw >= 1.0f) p1_pw -= 1.0f;
            float p2_pw = p2 + 1.0f - pw; if (p2_pw >= 1.0f) p2_pw -= 1.0f;
            float sq1 = (p1 < pw ? 1.0f : -1.0f) + boc_polyblep_fast(p1, dt, inv_dt) - boc_polyblep_fast(p1_pw, dt, inv_dt);
            float sq2 = (p2 < pw ? 1.0f : -1.0f) + boc_polyblep_fast(p2, dt2, inv_dt2) - boc_polyblep_fast(p2_pw, dt2, inv_dt2);
            osc = (detune > 0.02f) ? ((sq1 + sq2) * 0.54f) : sq1;
            break;
        }
        case BOC_WAVE_TRI: {
            float t1 = 1.0f - 4.0f * boc_fabsf(p1 - 0.5f);
            float t2 = 1.0f - 4.0f * boc_fabsf(p2 - 0.5f);
            float sn = boc_fast_sin_turn(p1);
            float w1 = boc_lerpf(t1, sn, 0.25f + pwm * 0.35f);
            osc = boc_lerpf(w1, (w1 + t2) * 0.55f, detune);
            break;
        }
        case BOC_WAVE_SAW_TRI: {
            float s1 = 2.0f * p1 - 1.0f - boc_polyblep_fast(p1, dt, inv_dt);
            float t2 = 1.0f - 4.0f * boc_fabsf(p2 - 0.5f);
            float p1_pw = p1 + 1.0f - pw; if (p1_pw >= 1.0f) p1_pw -= 1.0f;
            float sq1 = (p1 < pw ? 1.0f : -1.0f) + boc_polyblep_fast(p1, dt, inv_dt) - boc_polyblep_fast(p1_pw, dt, inv_dt);
            osc = s1 * 0.45f + t2 * 0.35f + sq1 * (0.25f * pwm);
            break;
        }
        case BOC_WAVE_DUAL_SAW: {
            float s1 = 2.0f * p1 - 1.0f - boc_polyblep_fast(p1, dt, inv_dt);
            float s2 = 2.0f * p2 - 1.0f - boc_polyblep_fast(p2, dt2, inv_dt2);
            float p2_pw = p2 + 1.0f - pw; if (p2_pw >= 1.0f) p2_pw -= 1.0f;
            float sq2 = (p2 < pw ? 1.0f : -1.0f) + boc_polyblep_fast(p2, dt2, inv_dt2) - boc_polyblep_fast(p2_pw, dt2, inv_dt2);
            osc = (s1 + s2) * 0.42f + sq2 * 0.24f;
            break;
        }
        case BOC_WAVE_SUPER3: {
            v->phase_a3 += dt3;
            if (v->phase_a3 >= 1.0f) v->phase_a3 -= 1.0f;
            float s1 = 2.0f * p1 - 1.0f - boc_polyblep_fast(p1, dt, inv_dt);
            float s2 = 2.0f * p2 - 1.0f - boc_polyblep_fast(p2, dt2, inv_dt2);
            float s3 = 2.0f * v->phase_a3 - 1.0f - boc_polyblep_fast(v->phase_a3, dt3, inv_dt3);
            osc = (s1 + s2 + s3) * 0.36f;
            break;
        }
        case BOC_WAVE_SYNC: {
            float sync_mult = 1.0f + pwm * 3.2f + f_env * 1.4f;
            float dt_sl = dt * sync_mult;
            if (dt_sl > 0.45f) dt_sl = 0.45f;
            if (wrapped) v->phase_a3 = 0.0f;
            v->phase_a3 += dt_sl;
            if (v->phase_a3 >= 1.0f) v->phase_a3 -= 1.0f;
            float env_win = 1.0f - p1 * 0.35f;
            osc = (2.0f * v->phase_a3 - 1.0f) * env_win * 0.85f;
            break;
        }
        case BOC_WAVE_WORN_EP: {
            float fund = boc_fast_sin_turn(p1);
            float h2   = boc_fast_sin_turn(p1 * 2.0f) * (0.28f + pwm * 0.35f);
            float tine = boc_fast_sin_turn(p1 * 6.01f) * (0.35f * f_env * (0.3f + pwm));
            osc = boc_fast_tanh((fund * 0.80f + h2 + tine) * (1.1f + detune * 0.6f));
            break;
        }
        case BOC_WAVE_CS70_BRASS: {
            /* Yamaha CS-70M / CS-80 brassy detuned saw + warm mid-pulse */
            float s1 = 2.0f * p1 - 1.0f - boc_polyblep_fast(p1, dt, inv_dt);
            float s2 = 2.0f * p2 - 1.0f - boc_polyblep_fast(p2, dt2, inv_dt2);
            float p1_pw = p1 + 1.0f - pw; if (p1_pw >= 1.0f) p1_pw -= 1.0f;
            float sq = (p1 < pw ? 1.0f : -1.0f) + boc_polyblep_fast(p1, dt, inv_dt) - boc_polyblep_fast(p1_pw, dt, inv_dt);
            float h2 = boc_fast_sin_turn(p1 * 2.0f) * (0.28f * (0.35f + 0.65f * f_env));
            osc = (s1 * 0.44f + s2 * 0.36f + sq * 0.28f + h2);
            break;
        }
        case BOC_WAVE_RING_MOD:
        default: {
            /* Eerie Geogaddi analog ring-modulator (carrier x detuned ratio) */
            float rm_ratio = 1.0f + pwm * 2.50f;
            float dt_rm = dt * rm_ratio;
            if (dt_rm > 0.45f) dt_rm = 0.45f;
            v->phase_a3 += dt_rm;
            if (v->phase_a3 >= 1.0f) v->phase_a3 -= 1.0f;
            float car = boc_fast_sin_turn(p1);
            float mod = boc_fast_sin_turn(v->phase_a3);
            float tri = 1.0f - 4.0f * boc_fabsf(p2 - 0.5f);
            osc = boc_lerpf(tri, car * mod * 1.35f, 0.35f + detune * 0.65f);
            break;
        }
    }

    if (sub_lvl > 0.001f) {
        float sub_sq  = (v->phase_sub < 0.5f ? 1.0f : -1.0f) + boc_polyblep_fast(v->phase_sub, dt_sub, inv_dt_sub);
        float sub_sin = boc_fast_sin_turn(v->phase_sub);
        osc += (sub_sq * 0.45f + sub_sin * 0.55f) * sub_lvl * 0.70f;
    }

    if (noise_lvl > 0.001f) {
        osc += boc_pink_next(&v->pink, &v->rng) * noise_lvl * 0.85f;
    }

    return osc * 0.64f;
}

typedef struct {
    float bp1_a1, bp1_a2, bp1_a3;
    float bp2_a1, bp2_a2, bp2_a3;
    float fm_ratio;
    float q_steps, inv_q_steps;
} layer_b_coeffs_t;

static void compute_layer_b_coeffs(layer_b_coeffs_t *c, int mode, float freq,
                                   float ratio_norm, float fb_norm) {
    int r_idx = (int)(ratio_norm * 11.99f);
    if (r_idx < 0) r_idx = 0;
    if (r_idx > 11) r_idx = 11;
    c->fm_ratio = k_fm_ratios[r_idx];
    c->q_steps = 18.0f + (1.0f - fb_norm) * 180.0f;
    c->inv_q_steps = 1.0f / c->q_steps;

    if (mode == BOC_BMODE_MELLO_FLUTE || mode == BOC_BMODE_RECORDER) {
        float bp_hz = boc_clampf(freq * (mode == BOC_BMODE_RECORDER ? (2.4f + ratio_norm * 1.8f)
                                                                    : (1.8f + ratio_norm * 2.4f)),
                                 250.0f, 6000.0f);
        float g = boc_fast_tan_hz(bp_hz, BOC_SAMPLE_RATE);
        float k = (mode == BOC_BMODE_RECORDER) ? 0.32f : 0.25f;
        c->bp1_a1 = 1.0f / (1.0f + g * (g + k));
        c->bp1_a2 = g * c->bp1_a1;
        c->bp1_a3 = g * c->bp1_a2;
    } else if (mode == BOC_BMODE_STRING_MACH || mode == BOC_BMODE_NYLON_PLUCK || mode == BOC_BMODE_FELT_PIANO) {
        float f_hz = (mode == BOC_BMODE_STRING_MACH) ? (750.0f + ratio_norm * 1650.0f)
                   : (mode == BOC_BMODE_FELT_PIANO)  ? (340.0f + ratio_norm * 520.0f)
                                                     : (280.0f + ratio_norm * 650.0f);
        float g = boc_fast_tan_hz(f_hz, BOC_SAMPLE_RATE);
        float k = 0.60f - fb_norm * 0.35f;
        c->bp1_a1 = 1.0f / (1.0f + g * (g + k));
        c->bp1_a2 = g * c->bp1_a1;
        c->bp1_a3 = g * c->bp1_a2;
    } else if (mode == BOC_BMODE_VOCAL_CHOIR) {
        float pos = boc_clampf(ratio_norm, 0.0f, 0.999f) * 3.0f;
        int idx = (int)pos;
        float frac = pos - (float)idx;
        float f1 = boc_lerpf(k_vowel_f1[idx], k_vowel_f1[idx + 1], frac);
        float f2 = boc_lerpf(k_vowel_f2[idx], k_vowel_f2[idx + 1], frac);
        float q1 = 0.20f + (1.0f - fb_norm) * 0.14f;
        float q2 = 0.16f + (1.0f - fb_norm) * 0.14f;

        float g1 = boc_fast_tan_hz(f1, BOC_SAMPLE_RATE);
        c->bp1_a1 = 1.0f / (1.0f + g1 * (g1 + q1));
        c->bp1_a2 = g1 * c->bp1_a1;
        c->bp1_a3 = g1 * c->bp1_a2;

        float g2 = boc_fast_tan_hz(f2, BOC_SAMPLE_RATE);
        c->bp2_a1 = 1.0f / (1.0f + g2 * (g2 + q2));
        c->bp2_a2 = g2 * c->bp2_a1;
        c->bp2_a3 = g2 * c->bp2_a2;
    }
}

/* Layer B: ZERO-DIVISION haunted BoC engines */
static inline float render_layer_b(boc_voice_t *v, const layer_b_coeffs_t *c, float dt, float inv_dt,
                                   int mode, float ratio_norm, float index_norm,
                                   float feedback, float breath, float env_val) {
    v->phase_b_car += dt;
    if (v->phase_b_car >= 1.0f) v->phase_b_car -= 1.0f;

    switch (mode) {
        case BOC_BMODE_FM_WARM: {
            v->phase_b_mod += dt * c->fm_ratio;
            if (v->phase_b_mod >= 1.0f) v->phase_b_mod -= boc_floorf(v->phase_b_mod);
            float fb_amt = feedback * 0.22f;
            float mod_sig = boc_fast_sin_turn(v->phase_b_mod + v->b_fb_prev * fb_amt);
            v->b_fb_prev = 0.5f * (v->b_fb_prev + mod_sig);
            float idx = (0.04f + index_norm * 0.65f) * (0.30f + 0.70f * env_val);
            float car = boc_fast_sin_turn(v->phase_b_car + mod_sig * idx);
            if (breath > 0.01f) {
                car += boc_pink_next(&v->pink, &v->rng) * breath * 0.16f * env_val;
            }
            return car * 0.72f;
        }

        case BOC_BMODE_MELLO_FLUTE: {
            float p = v->phase_b_car;
            float h1 = boc_fast_sin_turn(p);
            float h2 = boc_fast_sin_turn(p * 2.0f) * (0.12f + 0.22f * index_norm);
            float h3 = boc_fast_sin_turn(p * 3.0f) * (0.18f + 0.15f * feedback);
            float n = boc_pink_next(&v->pink, &v->rng);
            float chiff = svf_bp_tick(n, c->bp1_a1, c->bp1_a2, c->bp1_a3, &v->bp1_ic1, &v->bp1_ic2);
            float flute = (h1 * 0.84f + h2 + h3) + chiff * (0.10f + breath * 0.38f) * (0.25f + 0.75f * env_val);
            return boc_fast_tanh(flute * 1.05f) * 0.74f;
        }

        case BOC_BMODE_COMBO_ORGAN: {
            v->phase_b_mod += dt * 0.5f;
            if (v->phase_b_mod >= 1.0f) v->phase_b_mod -= 1.0f;
            float p = v->phase_b_car;
            float p16 = v->phase_b_mod;
            float d16  = boc_fast_sin_turn(p16) * (0.25f + 0.55f * (1.0f - ratio_norm));
            float d8   = boc_fast_sin_turn(p) * 0.70f;
            float d513 = boc_fast_sin_turn(p16 * 3.0f) * (0.15f + 0.45f * ratio_norm);
            float d4   = boc_fast_sin_turn(p * 2.0f) * (0.20f + 0.45f * index_norm);
            float d223 = boc_fast_sin_turn(p * 3.0f) * (0.10f + 0.35f * index_norm);
            float d2   = boc_fast_sin_turn(p * 4.0f) * (0.05f + 0.30f * feedback);
            float org = (d16 + d8 + d513 + d4 + d223 + d2) * 0.45f;
            return boc_fast_tanh(org * (1.1f + feedback * 1.4f)) * 0.68f;
        }

        case BOC_BMODE_STRING_MACH: {
            float det = 0.0045f + ratio_norm * 0.012f;
            float dt2 = dt * (1.0f + det);
            float dt3 = dt * (1.0f - det * 0.85f);
            v->phase_b_mod  += dt2; if (v->phase_b_mod >= 1.0f)  v->phase_b_mod -= 1.0f;
            v->phase_b_mod2 += dt3; if (v->phase_b_mod2 >= 1.0f) v->phase_b_mod2 -= 1.0f;
            float s1 = 2.0f * v->phase_b_car - 1.0f - boc_polyblep_fast(v->phase_b_car, dt, inv_dt);
            float s2 = 2.0f * v->phase_b_mod - 1.0f;
            float s3 = (v->phase_b_mod2 < 0.25f ? 1.0f : -1.0f);
            float str = s1 * 0.42f + s2 * 0.42f + s3 * (0.15f + 0.25f * index_norm);
            float res = svf_bp_tick(str, c->bp1_a1, c->bp1_a2, c->bp1_a3, &v->bp1_ic1, &v->bp1_ic2);
            return (str * 0.55f + res * (0.45f + breath * 0.55f)) * 0.62f;
        }

        case BOC_BMODE_GLASS_BELL: {
            float r1 = 2.003f + ratio_norm * 1.5f;
            float r2 = 2.756f + feedback * 1.25f;
            v->phase_b_mod  += dt * r1; if (v->phase_b_mod >= 1.0f)  v->phase_b_mod  -= boc_floorf(v->phase_b_mod);
            v->phase_b_mod2 += dt * r2; if (v->phase_b_mod2 >= 1.0f) v->phase_b_mod2 -= boc_floorf(v->phase_b_mod2);
            float m1 = boc_fast_sin_turn(v->phase_b_mod);
            float m2 = boc_fast_sin_turn(v->phase_b_mod2);
            float idx = (0.05f + index_norm * 0.44f) * (0.25f + 0.75f * env_val);
            float bell = boc_fast_sin_turn(v->phase_b_car + (m1 * 0.7f + m2 * 0.35f) * idx);
            bell = bell * 0.75f + m1 * 0.15f * env_val + m2 * 0.10f * breath;
            return bell * 0.68f;
        }

        case BOC_BMODE_VOCAL_CHOIR: {
            v->phase_b_mod += dt * 1.0055f; if (v->phase_b_mod >= 1.0f) v->phase_b_mod -= 1.0f;
            float saw1 = 2.0f * v->phase_b_car - 1.0f - boc_polyblep_fast(v->phase_b_car, dt, inv_dt);
            float saw2 = 2.0f * v->phase_b_mod - 1.0f;
            float air  = boc_pink_next(&v->pink, &v->rng) * (0.03f + breath * 0.14f);
            float src  = (saw1 + saw2) * 0.48f + air;

            float f1 = svf_bp_tick(src, c->bp1_a1, c->bp1_a2, c->bp1_a3, &v->bp1_ic1, &v->bp1_ic2);
            float f2 = svf_bp_tick(src, c->bp2_a1, c->bp2_a2, c->bp2_a3, &v->bp2_ic1, &v->bp2_ic2);
            float vox = f1 * 1.15f + f2 * (0.65f + index_norm * 0.65f);
            return boc_fast_tanh(vox * 1.15f) * 0.68f;
        }

        case BOC_BMODE_NYLON_PLUCK: {
            v->b_pluck_env *= (0.9992f - index_norm * 0.0005f);
            float p = v->phase_b_car;
            float pe = v->b_pluck_env;
            float h1 = boc_fast_sin_turn(p);
            float h2 = boc_fast_sin_turn(p * 2.0f) * (0.48f * (0.25f + 0.75f * pe));
            float h3 = boc_fast_sin_turn(p * 3.0f) * (0.35f * pe * (0.4f + index_norm));
            float h4 = boc_fast_sin_turn(p * 4.0f) * (0.25f * pe * pe * index_norm);
            float pick_noise = boc_pink_next(&v->pink, &v->rng) * (pe * pe * pe) * (0.35f + breath * 0.85f);
            float str = h1 * 0.72f + h2 + h3 + h4 + pick_noise;
            float body = svf_bp_tick(str, c->bp1_a1, c->bp1_a2, c->bp1_a3, &v->bp1_ic1, &v->bp1_ic2);
            return boc_fast_tanh((str * 0.68f + body * (0.45f + breath * 0.45f)) * 1.1f) * 0.70f;
        }

        case BOC_BMODE_S1000_BRASS: {
            float det = 0.006f + ratio_norm * 0.012f;
            v->phase_b_mod += dt * (1.0f + det); if (v->phase_b_mod >= 1.0f) v->phase_b_mod -= 1.0f;
            float s1 = 2.0f * v->phase_b_car - 1.0f - boc_polyblep_fast(v->phase_b_car, dt, inv_dt);
            float s2 = 2.0f * v->phase_b_mod - 1.0f;
            float horn = s1 * 0.55f + s2 * 0.45f + boc_fast_sin_turn(v->phase_b_car * 2.0f) * 0.25f * index_norm;
            horn = boc_floorf(horn * c->q_steps + 0.5f) * c->inv_q_steps;
            return boc_fast_tanh(horn * (1.15f + breath * 0.5f)) * 0.68f;
        }

        case BOC_BMODE_FELT_PIANO: {
            /* Warped upright / honky-tonk muted felt tape piano (3 detuned unison strings!) */
            v->b_pluck_env *= (0.99945f - index_norm * 0.00035f);
            float det = 0.0018f + feedback * 0.0065f; /* Higher feedback -> honky-tonk detune */
            v->phase_b_mod  += dt * (1.0f + det); if (v->phase_b_mod  >= 1.0f) v->phase_b_mod  -= 1.0f;
            v->phase_b_mod2 += dt * (1.0f - det); if (v->phase_b_mod2 >= 1.0f) v->phase_b_mod2 -= 1.0f;

            float pe = v->b_pluck_env;
            float s1 = boc_fast_sin_turn(v->phase_b_car);
            float s2 = boc_fast_sin_turn(v->phase_b_mod);
            float s3 = boc_fast_sin_turn(v->phase_b_mod2);
            float h2 = boc_fast_sin_turn(v->phase_b_car * 2.0f) * (0.42f * (0.20f + 0.80f * pe));
            float h3 = boc_fast_sin_turn(v->phase_b_mod * 3.0f) * (0.24f * pe * (0.3f + index_norm));
            float felt_thump = boc_pink_next(&v->pink, &v->rng) * (pe * pe * pe * pe) * (0.30f + breath * 0.70f);
            float pno = (s1 + s2 * 0.85f + s3 * 0.85f) * 0.34f + h2 + h3 + felt_thump;
            float wood = svf_bp_tick(pno, c->bp1_a1, c->bp1_a2, c->bp1_a3, &v->bp1_ic1, &v->bp1_ic2);
            return boc_fast_tanh((pno * 0.72f + wood * 0.42f) * 1.08f) * 0.72f;
        }

        case BOC_BMODE_RECORDER:
        default: {
            /* 1970s school plastic recorder / hollow harmonium reed (Dawn Chorus / Wildlife) */
            float p = v->phase_b_car;
            float h1 = boc_fast_sin_turn(p) * 0.74f;
            float h3 = boc_fast_sin_turn(p * 3.0f) * (0.28f + 0.24f * index_norm);
            float h5 = boc_fast_sin_turn(p * 5.0f) * (0.10f + 0.16f * feedback);
            float n = boc_pink_next(&v->pink, &v->rng);
            float edge = svf_bp_tick(n, c->bp1_a1, c->bp1_a2, c->bp1_a3, &v->bp1_ic1, &v->bp1_ic2);
            float rec = h1 + h3 + h5 + edge * (0.12f + breath * 0.36f) * (0.30f + 0.70f * env_val);
            return boc_fast_tanh(rec * 1.12f) * 0.72f;
        }
    }
}

void boc_voice_process_block(boc_voice_t *v,
                             const float *params,
                             float effective_drift,
                             float lfo1_val,
                             float lfo2_val,
                             float pitch_bend_semis,
                             float *out_l,
                             float *out_r,
                             int num_samples) {
    if (!v->active) return;

    float block_dt = (float)num_samples * (1.0f / BOC_SAMPLE_RATE);

    /* Per-voice slow irrational analog drift */
    v->drift_phase += v->drift_rate * block_dt;
    if (v->drift_phase >= 1.0f) {
        v->drift_phase -= 1.0f;
        v->drift_target = 0.6f * v->drift_target + 0.4f * boc_rng_bipolar(&v->rng);
    }
    float slow_wave = boc_fast_sin_turn(v->drift_phase) * 0.55f + v->drift_target * 0.45f;
    v->drift_val      += (slow_wave - v->drift_val) * 0.04f;
    v->drift_filt_val += (boc_fast_cos_turn(v->drift_phase * 0.73f) - v->drift_filt_val) * 0.03f;

    /* Attack pitch sag decay */
    v->pitch_sag_env *= (1.0f - block_dt * 10.5f);
    if (v->pitch_sag_env < 0.0f) v->pitch_sag_env = 0.0f;
    float sag_semis = -v->pitch_sag_env * params[P_PITCH_SAG] * 1.15f;

    /* Live ADSR tracking (zero CPU cost unless user actually turns an ADSR knob!) */
    adsr_sync_live(&v->amp_env,
                   params[P_AMP_ATTACK], params[P_AMP_DECAY],
                   params[P_AMP_SUSTAIN], params[P_AMP_RELEASE],
                   v->cal_env_scale, BOC_SAMPLE_RATE);
    adsr_sync_live(&v->filt_env,
                   params[P_FILT_ATTACK], params[P_FILT_DECAY],
                   0.25f, params[P_FILT_RELEASE],
                   v->cal_env_scale, BOC_SAMPLE_RATE);

    /* Portamento / glide */
    float glide_norm = params[P_GLIDE];
    if (glide_norm < 0.01f) {
        v->current_note = v->target_note;
    } else {
        float gc = boc_clampf(block_dt / (0.010f + glide_norm * glide_norm * 0.80f), 0.002f, 1.0f);
        v->current_note += (v->target_note - v->current_note) * gc;
    }

    int   wave_a    = (int)(params[P_OSC_A_WAVE] + 0.5f);
    float detune_a  = params[P_OSC_A_DETUNE];
    float sub_a     = params[P_OSC_A_SUB];
    float pwm_base  = params[P_OSC_A_PWM];
    float noise_a   = params[P_OSC_A_NOISE];
    float oct_a     = boc_floorf(params[P_OSC_A_OCTAVE] + 0.5f) * 12.0f;

    int   mode_b    = (int)(params[P_OSC_B_MODE] + 0.5f);
    float ratio_b   = params[P_OSC_B_RATIO];
    float index_b   = params[P_OSC_B_INDEX];
    float fb_b      = params[P_OSC_B_FEEDBACK];
    float breath_b  = params[P_OSC_B_BREATH];
    float oct_b     = boc_floorf(params[P_OSC_B_OCTAVE] + 0.5f) * 12.0f;
    float layer_mix = boc_clampf(params[P_LAYER_MIX], 0.0f, 1.0f);

    int   filt_type   = (int)(params[P_FILT_TYPE] + 0.5f);
    float cutoff_norm = params[P_FILT_CUTOFF];
    float reso_norm   = params[P_FILT_RESO];
    float env_amt     = params[P_FILT_ENV_AMT];
    float drive_norm  = params[P_FILT_DRIVE];
    float hpf_norm    = params[P_FILT_HPF];
    float keytrack    = params[P_FILT_KEYTRACK];
    float vel_to_filt = params[P_VEL_TO_FILT];

    int   lfo1_dest   = (int)(params[P_LFO1_DEST] + 0.5f);
    float lfo1_depth  = params[P_LFO1_DEPTH];

    float lfo_pitch_semi = (lfo1_dest == BOC_DEST_PITCH)    ? (lfo1_val * lfo1_depth * 0.85f) : 0.0f;
    float lfo_filt_mod   = (lfo1_dest == BOC_DEST_FILTER)   ? (lfo1_val * lfo1_depth * 0.42f) : 0.0f;
    float lfo_pwm_mod    = (lfo1_dest == BOC_DEST_PWM)      ? (lfo1_val * lfo1_depth * 0.40f) : 0.0f;
    float lfo_fm_mod     = (lfo1_dest == BOC_DEST_FM_INDEX) ? (lfo1_val * lfo1_depth * 0.45f) : 0.0f;
    float lfo_amp_mod    = (lfo1_dest == BOC_DEST_AMP_TREM) ? (1.0f - lfo1_depth * 0.45f * (0.5f - 0.5f * lfo1_val)) : 1.0f;

    float pwm    = boc_clampf(pwm_base + lfo_pwm_mod + lfo2_val * 0.12f * effective_drift, 0.02f, 0.98f);
    float fm_idx = boc_clampf(index_b + lfo_fm_mod, 0.0f, 1.0f);
    float col_b  = boc_clampf(ratio_b + lfo2_val * 0.08f * effective_drift, 0.0f, 1.0f);

    float drift_cents = (v->cal_pitch_cents + v->drift_val * 26.0f) * effective_drift
                      + params[P_VARISPEED_CENTS];
    float base_note   = v->current_note + pitch_bend_semis + lfo_pitch_semi + sag_semis + drift_cents * 0.01f;

    float freq_a = boc_midi_to_hz(base_note + oct_a);
    float freq_b = boc_midi_to_hz(base_note + oct_b);
    float dt_a   = boc_clampf(freq_a * (1.0f / BOC_SAMPLE_RATE), 0.0001f, 0.45f);
    float dt_a2  = boc_clampf(dt_a * (1.0f + detune_a * 0.0135f), 0.0001f, 0.48f);
    float dt_a3  = boc_clampf(dt_a * (1.0f - detune_a * 0.0115f), 0.0001f, 0.48f);
    float dt_sub = dt_a * 0.5f;
    float dt_b   = boc_clampf(freq_b * (1.0f / BOC_SAMPLE_RATE), 0.0001f, 0.45f);

    /* Precompute reciprocals ONCE per block -> ZERO fdiv in oscillator inner loop! */
    float inv_dt_a   = 1.0f / dt_a;
    float inv_dt_a2  = 1.0f / dt_a2;
    float inv_dt_a3  = 1.0f / dt_a3;
    float inv_dt_sub = 2.0f * inv_dt_a;
    float inv_dt_b   = 1.0f / dt_b;

    layer_b_coeffs_t lb_c;
    float gain_a = boc_fast_cos_turn(layer_mix * 0.25f);
    float gain_b = boc_fast_sin_turn(layer_mix * 0.25f);
    if (gain_b > 0.002f) {
        compute_layer_b_coeffs(&lb_c, mode_b, freq_b, col_b, fb_b);
    }

    int use_hpf = (hpf_norm > 0.01f);
    float hpf_g  = boc_hpf_g_lookup(hpf_norm);
    float hpf_k  = (filt_type == BOC_FILT_DUAL) ? (1.30f - reso_norm * 0.55f) : 1.25f;
    float hpf_a1 = 1.0f / (1.0f + hpf_g * (hpf_g + hpf_k));
    float hpf_a2 = hpf_g * hpf_a1;
    float hpf_a3 = hpf_g * hpf_a2;

    float res_k      = reso_norm * 3.65f;
    float svf_k      = 1.85f - reso_norm * 1.72f;
    float drive_gain = 1.0f + drive_norm * 2.5f;
    float comp       = 1.0f + res_k * 0.16f;

    float base_cut_mod = cutoff_norm + lfo_filt_mod
                       + ((v->current_note - 60.0f) * (1.0f / 48.0f)) * keytrack * 0.40f
                       + (v->velocity - 0.5f) * vel_to_filt * 0.35f
                       + (v->cal_cutoff_ratio + v->drift_filt_val * 0.12f) * effective_drift;
    float vel_amp = (0.45f + 0.55f * v->velocity) * lfo_amp_mod * 0.94f;
    float pan_l   = v->pan_l;
    float pan_r   = v->pan_r;

    /* Filter coefficients refreshed every 16 samples -> ZERO fdiv in ladder loop! */
    float lad_G = 0.2f;
    float svf_a1 = 0.5f, svf_a2 = 0.1f, svf_a3 = 0.02f;
    int is_ladder = (filt_type == BOC_FILT_LP24 || filt_type == BOC_FILT_DUAL);

    float rev_swell = params[P_REV_SWELL];
    for (int i = 0; i < num_samples; ++i) {
        float a_env = adsr_tick(&v->amp_env);
        float f_env = adsr_tick(&v->filt_env);

        if (v->amp_env.stage == ENV_IDLE) {
            v->active = 0;
            break;
        }

        /* Natural perceptual swell curve (smooth loudness bloom on long attacks; deeper with SWEL!) */
        float a_nat = a_env * (0.45f + 0.55f * a_env);
        float amp_shaped = (rev_swell > 0.02f)
                           ? boc_lerpf(a_nat, a_env * a_env * a_env, rev_swell)
                           : a_nat;

        if ((i & 15) == 0) {
            float mc = boc_clampf(base_cut_mod + f_env * env_amt * 0.68f, 0.0f, 1.0f);
            if (is_ladder) {
                lad_G = boc_lpf_G_lookup(mc);
            } else {
                float gv = boc_lpf_g_lookup(mc);
                svf_a1 = 1.0f / (1.0f + gv * (gv + svf_k));
                svf_a2 = gv * svf_a1;
                svf_a3 = gv * svf_a2;
            }
        }

        float sig = 0.0f;
        if (gain_a > 0.002f) {
            sig += render_layer_a(v, dt_a, inv_dt_a, dt_a2, inv_dt_a2, dt_a3, inv_dt_a3,
                                  dt_sub, inv_dt_sub, wave_a, detune_a, pwm, sub_a, noise_a, f_env) * gain_a;
        }
        if (gain_b > 0.002f) {
            sig += render_layer_b(v, &lb_c, dt_b, inv_dt_b, mode_b, col_b, fm_idx, fb_b, breath_b, f_env) * gain_b;
        }

        if (use_hpf) {
            float v3 = sig - v->filter.hpf_ic2;
            float v1 = hpf_a1 * v->filter.hpf_ic1 + hpf_a2 * v3;
            float v2 = v->filter.hpf_ic2 + hpf_a2 * v->filter.hpf_ic1 + hpf_a3 * v3;
            v->filter.hpf_ic1 = 2.0f * v1 - v->filter.hpf_ic1;
            v->filter.hpf_ic2 = 2.0f * v2 - v->filter.hpf_ic2;
            sig = sig - hpf_k * v1 - v2;
        }

        float filt_out;
        if (is_ladder) {
            /* Ultra-fast zero-division saturating 4-pole ladder (2 saturators instead of 6!) */
            float u  = boc_fast_tanh(sig * drive_gain * comp - res_k * boc_fast_tanh(v->filter.s4));
            float y1 = v->filter.s1 + lad_G * (u  - v->filter.s1);
            float y2 = v->filter.s2 + lad_G * (y1 - v->filter.s2);
            float y3 = v->filter.s3 + lad_G * (y2 - v->filter.s3);
            float y4 = v->filter.s4 + lad_G * (y3 - v->filter.s4);
            v->filter.s1 = y1; v->filter.s2 = y2;
            v->filter.s3 = y3; v->filter.s4 = y4;
            filt_out = y4;
        } else {
            float driven = boc_fast_tanh(sig * drive_gain);
            float v3 = driven - v->filter.svf_ic2;
            float v1 = svf_a1 * v->filter.svf_ic1 + svf_a2 * v3;
            float v2 = v->filter.svf_ic2 + svf_a2 * v->filter.svf_ic1 + svf_a3 * v3;
            v->filter.svf_ic1 = 2.0f * v1 - v->filter.svf_ic1;
            v->filter.svf_ic2 = 2.0f * v2 - v->filter.svf_ic2;
            filt_out = (filt_type == BOC_FILT_BP12) ? (v1 * 1.45f) : v2;
        }

        float out = filt_out * amp_shaped * vel_amp;
        out_l[i] += out * pan_l;
        out_r[i] += out * pan_r;
    }

    /* Flush denormals once per block instead of per sample */
    v->filter.s1 = boc_undenormal(v->filter.s1);
    v->filter.s2 = boc_undenormal(v->filter.s2);
    v->filter.s3 = boc_undenormal(v->filter.s3);
    v->filter.s4 = boc_undenormal(v->filter.s4);
    v->filter.svf_ic1 = boc_undenormal(v->filter.svf_ic1);
    v->filter.svf_ic2 = boc_undenormal(v->filter.svf_ic2);
    v->filter.hpf_ic1 = boc_undenormal(v->filter.hpf_ic1);
    v->filter.hpf_ic2 = boc_undenormal(v->filter.hpf_ic2);
}

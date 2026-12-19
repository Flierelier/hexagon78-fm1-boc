#include "boc_drums.h"
#ifndef BOC_FREESTANDING
#include <string.h>
#endif

/* Bitmasks per 16-step pattern: bit 0 = Kick, bit 1 = Snare, bit 2 = Closed Hat,
   bit 3 = Open Hat, bit 4 = Woody Rim/Perc */
#define K  0x01
#define S  0x02
#define H  0x04
#define O  0x08
#define P  0x10

static const uint8_t k_beat_patterns[7][16] = {
    /* 1: MHTRTC Dusty Hip-Hop Boom-Bap (laid-back 90s head-nod) */
    { K|H, 0, H, 0,  S|H, 0, H, K,  H, 0, K|H, 0,  S|H, 0, O, P },
    /* 2: Roygbiv Bounce (warm punchy syncopated bounce) */
    { K|H, 0, H, P,  S|H, 0, K, H,  K|H, 0, H, K,  S|H, 0, H|P, O },
    /* 3: Aquarius Funk (swinging dusty breakbeat) */
    { K|H, 0, O, K,  S|H, 0, H, P,  0, K|H, H, 0,  S|H, P, K|H, O },
    /* 4: Geogaddi Broken (off-kilter hypnotic psychedelic pulse) */
    { K|H, P, 0, H,  0, S|H, K, 0,  H|P, K, 0, H,  S, 0, K|O, P },
    /* 5: Campfire Trip (relaxed sunlit shuffle) */
    { K|H, 0, H, 0,  S|H, 0, 0, K|H, 0, H, K, P,  S|H, 0, H, 0 },
    /* 6: Harvest Pulse (stark dystopian 80s analog machine) */
    { K|H, 0, H, 0,  K|S|H, 0, H, 0, K|H, 0, H, P,  K|S|H, 0, O, 0 },
    /* 7: Ambient Heartbeat (minimal deep sub-kick & distant rim) */
    { K, 0, 0, 0,  0, 0, P, 0,  0, 0, K, 0,  0, 0, H, 0 }
};

#undef K
#undef S
#undef H
#undef O
#undef P

void boc_drums_init(boc_drums_t *d) {
    memset(d, 0, sizeof(*d));
    boc_rng_seed(&d->rng, 0x19980420u);
}

void boc_drums_reset(boc_drums_t *d) {
    d->step = 0;
    d->sample_accum = 0.0f;
    d->next_step_samples = 0.0f;
    d->swing_odd = 0;
}

static void trigger_step(boc_drums_t *d, uint8_t mask) {
    /* Subtle organic velocity humanization */
    float hum = 0.86f + boc_rng_unipolar(&d->rng) * 0.24f;

    if (mask & 0x01) { /* Kick */
        d->kick_phase     = 0.0f;
        d->kick_env       = 1.0f;
        d->kick_pitch_env = 1.0f;
        d->kick_vel       = hum;
    }
    if (mask & 0x02) { /* Snare */
        d->snare_phase     = 0.0f;
        d->snare_env       = 1.0f;
        d->snare_noise_env = 1.0f;
        d->snare_vel       = hum * 0.95f;
    }
    if (mask & 0x04) { /* Closed Hat */
        d->hat_env   = 1.0f;
        d->hat_decay = 0.9968f;
        d->hat_vel   = hum * 0.65f;
    }
    if (mask & 0x08) { /* Open Hat */
        d->hat_env   = 1.0f;
        d->hat_decay = 0.9991f;
        d->hat_vel   = hum * 0.72f;
    }
    if (mask & 0x10) { /* Woody Rim / Perc */
        d->perc_phase = 0.0f;
        d->perc_env   = 1.0f;
        d->perc_vel   = hum * 0.68f;
    }
}

void boc_drums_process(boc_drums_t *d,
                       int pattern_idx,
                       float bpm,
                       float swing,
                       float level,
                       float tone,
                       float age_macro,
                       float *out_l,
                       float *out_r,
                       int num_samples) {
    if (pattern_idx <= 0 || level < 0.004f) return;
    int pat = pattern_idx - 1;
    if (pat > 6) pat = 6;

    float base_16th = (60.0f / boc_clampf(bpm, 50.0f, 160.0f)) * 0.25f * BOC_SAMPLE_RATE;
    if (d->next_step_samples < 100.0f) d->next_step_samples = base_16th;

    /* Tone sweeps muffled dusty 900 Hz <-> crisp crunchy 9.5 kHz */
    float lp_hz = 900.0f + tone * tone * 8600.0f;
    float lp_c  = boc_onepole_coeff(lp_hz, BOC_SAMPLE_RATE);
    float grit  = 0.25f + tone * 0.65f + age_macro * 0.35f;

    for (int i = 0; i < num_samples; ++i) {
        d->sample_accum += 1.0f;
        if (d->sample_accum >= d->next_step_samples) {
            d->sample_accum -= d->next_step_samples;
            trigger_step(d, k_beat_patterns[pat][d->step]);
            d->step = (d->step + 1) & 15;

            /* Loose BoC hip-hop swing + subtle micro-timing drift */
            float sw = boc_clampf(swing, 0.0f, 1.0f) * 0.30f;
            float sw_mult = d->swing_odd ? (1.0f - sw) : (1.0f + sw);
            d->swing_odd ^= 1;
            float micro = 1.0f + boc_rng_bipolar(&d->rng) * (0.015f + age_macro * 0.025f);
            d->next_step_samples = base_16th * sw_mult * micro;
        }

        float dl = 0.0f, dr = 0.0f;

        /* 1. Dusty Analog Punchy Kick */
        if (d->kick_env > 0.0005f) {
            float k_hz = 46.0f + d->kick_pitch_env * d->kick_pitch_env * 125.0f;
            d->kick_phase += k_hz * (1.0f / BOC_SAMPLE_RATE);
            if (d->kick_phase >= 1.0f) d->kick_phase -= 1.0f;
            float k_sig = boc_fast_tanh(boc_fast_sin_turn(d->kick_phase) * 1.45f) * d->kick_env * d->kick_vel * 0.72f;
            dl += k_sig;
            dr += k_sig;
            d->kick_env       *= 0.99962f;
            d->kick_pitch_env *= 0.9978f;
        }

        /* 2. Dusty Tape / S1000 Snare */
        if (d->snare_noise_env > 0.0005f) {
            d->snare_phase += (175.0f + d->snare_env * 45.0f) * (1.0f / BOC_SAMPLE_RATE);
            if (d->snare_phase >= 1.0f) d->snare_phase -= 1.0f;
            float body = boc_fast_sin_turn(d->snare_phase) * d->snare_env * 0.42f;
            float nz = boc_pink_next(&d->pink, &d->rng);
            d->snare_bp_l += (nz - d->snare_bp_l) * 0.28f;
            float snap = (nz - d->snare_bp_l * 0.55f) * d->snare_noise_env * 0.75f;
            float s_sig = boc_fast_tanh((body + snap) * (1.1f + grit * 0.8f)) * d->snare_vel * 0.58f;
            dl += s_sig * 0.96f;
            dr += s_sig * 1.04f;
            d->snare_env       *= 0.9991f;
            d->snare_noise_env *= 0.99942f;
        }

        /* 3. Vinyl Dusty Hat */
        if (d->hat_env > 0.0005f) {
            float w = boc_rng_bipolar(&d->rng);
            d->hat_hp += (w - d->hat_hp) * 0.55f;
            float h_sig = (w - d->hat_hp) * d->hat_env * d->hat_vel * 0.28f;
            dl += h_sig * 1.12f;
            dr += h_sig * 0.88f;
            d->hat_env *= d->hat_decay;
        }

        /* 4. Woody Analog Rim / Perc */
        if (d->perc_env > 0.0005f) {
            d->perc_phase += (420.0f + d->perc_env * 160.0f) * (1.0f / BOC_SAMPLE_RATE);
            if (d->perc_phase >= 1.0f) d->perc_phase -= 1.0f;
            float p_sig = boc_fast_sin_turn(d->perc_phase) * d->perc_env * d->perc_vel * 0.34f;
            dl += p_sig * 0.80f;
            dr += p_sig * 1.20f;
            d->perc_env *= 0.9982f;
        }

        /* Warm dusty drum bus filter + slight tape crunch */
        d->tone_lp_l += (dl - d->tone_lp_l) * lp_c;
        d->tone_lp_r += (dr - d->tone_lp_r) * lp_c;

        out_l[i] += d->tone_lp_l * level * 0.82f;
        out_r[i] += d->tone_lp_r * level * 0.82f;
    }
}

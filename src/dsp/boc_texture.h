#ifndef BOC_TEXTURE_H
#define BOC_TEXTURE_H

#include "boc_math.h"
#include "boc_params.h"

typedef struct {
    boc_rng_t  rng;
    boc_pink_t pink_hiss;
    boc_pink_t pink_drone;

    /* Vinyl / Rain / Shortwave / 16mm Projector state */
    float crackle_env;
    float pop_env;
    float crackle_lp;
    float hiss_hp;
    float hiss_lp;
    float rain_lp_l, rain_lp_r;
    float sw_carrier_phase;
    float sw_drift_phase;
    float sw_pip_env;
    float proj_phase;

    /* 50Hz mains hum phase */
    float hum_phase;

    /* Ambient shortwave/VHS drone state (3 drifting harmonics + resonant static) */
    float drone_p1, drone_p2, drone_p3;
    float drift_p1, drift_p2;
    float bp_ic1, bp_ic2;
    float current_root_midi;
} boc_texture_t;

void boc_texture_init(boc_texture_t *t);
void boc_texture_set_root(boc_texture_t *t, int midi_note);

void boc_texture_process(boc_texture_t *t,
                         int tex_mode,
                         float vinyl_hiss_amt,
                         float drone_level,
                         float drone_pitch_norm,
                         float age_macro,
                         float *out_l,
                         float *out_r,
                         int num_samples);

#endif /* BOC_TEXTURE_H */

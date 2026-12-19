#ifndef BOC_DRUMS_H
#define BOC_DRUMS_H

#include "boc_math.h"
#include "boc_params.h"

typedef struct {
    /* Sequencer clock */
    int   step;
    float sample_accum;
    float next_step_samples;
    int   swing_odd;

    /* Dusty Analog Kick */
    float kick_phase;
    float kick_env;
    float kick_pitch_env;
    float kick_vel;

    /* Tape / S1000 Snare */
    float snare_phase;
    float snare_env;
    float snare_noise_env;
    float snare_vel;
    float snare_bp_l;

    /* Vinyl Hat */
    float hat_env;
    float hat_decay;
    float hat_vel;
    float hat_hp;

    /* Woody Rim / Perc */
    float perc_phase;
    float perc_env;
    float perc_vel;

    /* Master drum tone filter */
    float tone_lp_l, tone_lp_r;

    boc_rng_t  rng;
    boc_pink_t pink;
} boc_drums_t;

void boc_drums_init(boc_drums_t *d);
void boc_drums_reset(boc_drums_t *d);

void boc_drums_process(boc_drums_t *d,
                       int pattern_idx,
                       float bpm,
                       float swing,
                       float level,
                       float tone,
                       float age_macro,
                       float *out_l,
                       float *out_r,
                       int num_samples);

#endif /* BOC_DRUMS_H */

#ifndef BOC_VOICE_H
#define BOC_VOICE_H

#include "boc_params.h"
#include "boc_math.h"

typedef enum {
    ENV_IDLE = 0,
    ENV_ATTACK,
    ENV_DECAY,
    ENV_SUSTAIN,
    ENV_RELEASE
} boc_env_stage_t;

typedef struct {
    boc_env_stage_t stage;
    float value;
    float attack_rate;
    float decay_rate;
    float sustain;
    float release_rate;
    float last_atk;
    float last_dec;
    float last_rel;
} boc_adsr_t;

/* Multi-mode filter state: 4-pole ladder + 2-pole SVF (LP12/BP12/HPF) */
typedef struct {
    float s1, s2, s3, s4;
    float svf_ic1, svf_ic2;
    float hpf_ic1, hpf_ic2;
} boc_filter_t;

typedef struct {
    int   active;
    int   gate;
    int   midi_note;
    uint32_t age;
    float velocity;
    float current_note;
    float target_note;

    /* Layer A phases */
    float phase_a1;
    float phase_a2;
    float phase_a3;
    float phase_sub;
    float pitch_sag_env;

    /* Layer B phases & resonant formant states */
    float phase_b_car;
    float phase_b_mod;
    float phase_b_mod2;
    float b_fb_prev;
    float b_pluck_env;
    float bp1_ic1, bp1_ic2; /* Formant 1 / flute chiff / string resonator */
    float bp2_ic1, bp2_ic2; /* Formant 2 for Vocal Choir / Mellotron Vox */

    /* Per-voice analog calibration & slow irrational drift */
    float cal_pitch_cents;
    float cal_cutoff_ratio;
    float cal_env_scale;
    float pan_l, pan_r;
    float drift_val;
    float drift_target;
    float drift_filt_val;
    float drift_phase;
    float drift_rate;

    /* Envelopes & filter */
    boc_adsr_t   amp_env;
    boc_adsr_t   filt_env;
    boc_filter_t filter;

    boc_rng_t  rng;
    boc_pink_t pink;
} boc_voice_t;

void boc_voice_init(boc_voice_t *v, int voice_idx);
void boc_voice_note_on(boc_voice_t *v, int midi_note, float velocity,
                       float start_note, uint32_t age_counter,
                       const float *params);
void boc_voice_note_off(boc_voice_t *v);

void boc_voice_process_block(boc_voice_t *v,
                             const float *params,
                             float effective_drift,
                             float lfo1_val,
                             float lfo2_val,
                             float pitch_bend_semis,
                             float *out_l,
                             float *out_r,
                             int num_samples);

#endif /* BOC_VOICE_H */

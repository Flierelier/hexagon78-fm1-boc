#ifndef BOC_SYNTH_H
#define BOC_SYNTH_H

#include "boc_params.h"
#include "boc_voice.h"
#include "boc_texture.h"
#include "boc_fx.h"

#define BOC_ARP_MAX_HELD 16
#define BOC_SCOPE_SIZE   128

typedef struct {
    float phase;
    float sh_val;
    float drift_val;
    float drift_target;
    boc_rng_t rng;
} boc_lfo_t;

typedef struct {
    int   held_notes[BOC_ARP_MAX_HELD];
    int   held_count;
    int   step_idx;
    int   direction;
    int   current_playing_note;
    float sample_accum;
    float next_step_samples;
    int   gate_samples_left;
    int   swing_odd;
    boc_rng_t rng;
} boc_arp_t;

typedef struct {
    float params[P_COUNT];
    int   current_preset;   /* 0 .. 63 (4 banks x 16) */
    int   current_page;     /* 0 .. 9  (10 FM-1 pages) */
    int   octave_shift;     /* -2 .. +2 */
    boc_scale_t scale_mode;
    float pitch_bend_semis;
    int   sustain_pedal;

    /* 8 Polyphonic Voices */
    boc_voice_t voices[BOC_MAX_VOICES];
    uint32_t    voice_age_counter;
    float       last_played_note;

    /* Global LFOs */
    boc_lfo_t lfo1;
    boc_lfo_t lfo2;

    /* Arpeggiator, Tape Motor Brake & Musical Patch Randomizer */
    boc_arp_t   arp;
    int         tape_brake_held;
    boc_rng_t   patch_rng;
    int         is_random_patch;
    char        random_label[16];

    /* Field-Recording Atmosphere / Drone & Master FX Chain */
    boc_texture_t texture;
    boc_fx_t      fx;

    /* Real-time telemetry for FM-1 LCD */
    float scope_buf[BOC_SCOPE_SIZE];
    int   scope_w;
    float peak_l, peak_r;
    int   active_voice_count;
    int   last_note_midi;
} boc_synth_t;

void boc_synth_init(boc_synth_t *s);
void boc_synth_load_preset(boc_synth_t *s, int preset_idx);
void boc_synth_select_bank(boc_synth_t *s, int bank_idx);
const char *boc_synth_randomize_musical(boc_synth_t *s, uint32_t entropy);
void boc_synth_set_param(boc_synth_t *s, boc_param_id_t id, float value);
void boc_synth_nudge_param(boc_synth_t *s, boc_param_id_t id, float delta);

/* MIDI & Hardware Key Input */
void boc_synth_note_on(boc_synth_t *s, int midi_note, float velocity);
void boc_synth_note_off(boc_synth_t *s, int midi_note);
void boc_synth_all_notes_off(boc_synth_t *s);
void boc_synth_pitch_bend(boc_synth_t *s, float bend_norm);
void boc_synth_cc(boc_synth_t *s, int cc, int value);

/* FM-1 Hardware Controls */
void boc_synth_encoder_turn(boc_synth_t *s, int encoder_idx, int delta);
void boc_synth_set_page(boc_synth_t *s, int page_idx);
int  boc_synth_map_key_to_midi(const boc_synth_t *s, int key_idx);

/* Real-Time Safe Audio Rendering */
void boc_synth_process(boc_synth_t *s, float *out_l, float *out_r, int num_samples);
void boc_synth_process_i16(boc_synth_t *s, int16_t *interleaved_lr, int num_frames);

#endif /* BOC_SYNTH_H */

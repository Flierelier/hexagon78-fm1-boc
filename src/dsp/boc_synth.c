#include "boc_synth.h"
#ifndef BOC_FREESTANDING
#include <string.h>
#endif

/* Iconic BoC chord intervals (6 1-finger chord modes!) */
static const int k_chord_intervals[6][4] = {
    {0, 4, 7, 11},  /* CHORD_MAJ7: warm Olson / Roygbiv nostalgia */
    {0, 3, 7, 14},  /* CHORD_MIN9: melancholic Geogaddi / Music Is Math */
    {0, 2, 7, 14},  /* CHORD_SUS2: floating Campfire Headphase */
    {0, 4, 7, 14},  /* CHORD_ADD9: sunlit Peacock Tail / Satellite Anthem */
    {0, 3, 10, 17}, /* CHORD_MIN11: deep misty dreamy open Min11 */
    {-12, 0, 7, 12} /* DUO_5TH: cinematic open 5th + sub octave drone */
};

static const int k_scales[BOC_SCALE_COUNT][12] = {
    {0,1,2,3,4,5,6,7,8,9,10,11},
    {0,2,3,5,7,8,10,12,14,15,17,19},
    {0,2,3,5,7,9,10,12,14,15,17,19},
    {0,2,4,5,7,9,10,12,14,16,17,19},
    {0,2,4,5,7,9,11,12,14,16,17,19},
    {0,3,5,7,10,12,15,17,19,22,24,27}
};

static void lfo_init(boc_lfo_t *lfo, uint32_t seed) {
    memset(lfo, 0, sizeof(*lfo));
    boc_rng_seed(&lfo->rng, seed);
    lfo->drift_target = boc_rng_bipolar(&lfo->rng);
}

static float lfo_tick(boc_lfo_t *lfo, float rate_norm, int shape, int num_samples) {
    float hz = 0.04f * boc_powf(420.0f, boc_clampf(rate_norm, 0.0f, 1.0f));
    float dp = hz * ((float)num_samples * (1.0f / BOC_SAMPLE_RATE));
    lfo->phase += dp;
    if (lfo->phase >= 1.0f) {
        lfo->phase -= boc_floorf(lfo->phase);
        lfo->sh_val = boc_rng_bipolar(&lfo->rng);
        lfo->drift_target = 0.55f * lfo->drift_target + 0.45f * boc_rng_bipolar(&lfo->rng);
    }

    switch (shape) {
        case BOC_LFO_SINE:
            return boc_fast_sin_turn(lfo->phase);
        case BOC_LFO_TRI:
            return 1.0f - 4.0f * boc_fabsf(lfo->phase - 0.5f);
        case BOC_LFO_SH:
            return lfo->sh_val;
        case BOC_LFO_DRIFT:
        default: {
            float target = boc_fast_sin_turn(lfo->phase) * 0.45f + lfo->drift_target * 0.55f;
            lfo->drift_val += (target - lfo->drift_val) * 0.08f;
            return lfo->drift_val;
        }
    }
}

void boc_synth_init(boc_synth_t *s) {
    boc_math_init();
    memset(s, 0, sizeof(*s));
    for (int i = 0; i < BOC_MAX_VOICES; ++i) {
        boc_voice_init(&s->voices[i], i);
    }
    lfo_init(&s->lfo1, 0x19701111u);
    lfo_init(&s->lfo2, 0x19782222u);
    boc_rng_seed(&s->arp.rng, 0x19693333u);
    boc_rng_seed(&s->patch_rng, 0x19787777u);
    s->arp.current_playing_note = -1;
    s->arp.direction = 1;
    boc_texture_init(&s->texture);
    boc_fx_init(&s->fx);
    s->last_played_note = 60.0f;
    s->last_note_midi = 60;
    s->scale_mode = BOC_SCALE_CHROMATIC;
    boc_synth_load_preset(s, 0);
}

void boc_synth_load_preset(boc_synth_t *s, int preset_idx) {
    if (preset_idx < 0) preset_idx = BOC_NUM_PRESETS - 1;
    if (preset_idx >= BOC_NUM_PRESETS) preset_idx = 0;
    s->current_preset = preset_idx;
    s->is_random_patch = 0;
    memcpy(s->params, g_boc_presets[preset_idx].values, sizeof(s->params));
    /* Keep the player's chosen keyboard scale across preset changes */
    s->params[P_SCALE] = (float)s->scale_mode;
}

static inline float rnd_range(boc_rng_t *rng, float lo, float hi) {
    return lo + boc_rng_unipolar(rng) * (hi - lo);
}

static inline int rnd_pick(boc_rng_t *rng, const int *choices, int count) {
    return choices[(int)(boc_rng_u32(rng) % (uint32_t)count)];
}

/* Musical Boards of Canada Patch Randomizer:
 * Generates a guaranteed playable, warm, noise-free BoC patch across 8 musical archetypes
 * (VHS Pad, SH-101 Lead, 16mm Flute/Recorder, 1969 Choir/Organ, Tape Keys/Guitar,
 *  Dream Reverse/Freeze Cloud, Analog Bass, and Preset Hybrid Morph). */
const char *boc_synth_randomize_musical(boc_synth_t *s, uint32_t entropy) {
    s->patch_rng.state ^= (entropy * 0x9E3779B9u) ^ 0xA5197831u;
    if (s->patch_rng.state == 0u) s->patch_rng.state = 0x19784201u;
    (void)boc_rng_u32(&s->patch_rng);
    boc_rng_t *rng = &s->patch_rng;

    /* Start from a clean, balanced base preset (A01) and preserve user's scale */
    memcpy(s->params, g_boc_presets[0].values, sizeof(s->params));
    float *p = s->params;
    p[P_TEX_VINYL_HISS] = 0.0f;
    p[P_DRONE_LEVEL]    = 0.0f;
    p[P_OSC_A_NOISE]    = 0.0f;
    p[P_LOFI_DEGRADE]   = 0.0f;
    p[P_ARP_MODE]       = (float)BOC_ARP_OFF;
    p[P_REV_SWELL]      = 0.0f;
    p[P_VARISPEED_CENTS]= 0.0f;
    p[P_VOICE_MODE]     = (float)BOC_VMODE_POLY8;
    p[P_OSC_A_OCTAVE]   = 0.0f;
    p[P_OSC_B_OCTAVE]   = 0.0f;
    p[P_TAPE_POST_REV]  = 1.0f;
    p[P_MASTER_VOL]     = 0.85f;
    p[P_SCALE]          = (float)s->scale_mode;

    int arch = (int)(boc_rng_u32(rng) & 7u);
    const char *label = "VHS PAD";

    switch (arch) {
        case 0: { /* Warm VHS Analog Pad */
            static const int wa[] = {BOC_WAVE_SAW, BOC_WAVE_DUAL_SAW, BOC_WAVE_SUPER3, BOC_WAVE_CS70_BRASS, BOC_WAVE_PULSE};
            static const int wb[] = {BOC_BMODE_STRING_MACH, BOC_BMODE_VOCAL_CHOIR, BOC_BMODE_MELLO_FLUTE, BOC_BMODE_GLASS_BELL};
            static const int ft[] = {BOC_FILT_LP24, BOC_FILT_LP12, BOC_FILT_DUAL};
            static const int mf[] = {BOC_MODFX_CHORUS, BOC_MODFX_ENSEMBLE, BOC_MODFX_PHASER, BOC_MODFX_FLANGER};
            static const int dm[] = {BOC_DLY_TAPE, BOC_DLY_BBD, BOC_DLY_SHIMMER};
            static const int mq[] = {BOC_MEDIA_FLAT, BOC_MEDIA_VHS, BOC_MEDIA_CASSETTE};
            p[P_OSC_A_WAVE]    = (float)rnd_pick(rng, wa, 5);
            p[P_OSC_A_DETUNE]  = rnd_range(rng, 0.28f, 0.68f);
            p[P_OSC_A_SUB]     = rnd_range(rng, 0.12f, 0.44f);
            p[P_OSC_A_PWM]     = rnd_range(rng, 0.25f, 0.65f);
            p[P_OSC_B_MODE]    = (float)rnd_pick(rng, wb, 4);
            p[P_OSC_B_RATIO]   = rnd_range(rng, 0.15f, 0.75f);
            p[P_OSC_B_INDEX]   = rnd_range(rng, 0.25f, 0.60f);
            p[P_LAYER_MIX]     = rnd_range(rng, 0.18f, 0.54f);
            p[P_FILT_TYPE]     = (float)rnd_pick(rng, ft, 3);
            p[P_FILT_CUTOFF]   = rnd_range(rng, 0.36f, 0.60f);
            p[P_FILT_RESO]     = rnd_range(rng, 0.10f, 0.34f);
            p[P_FILT_ENV_AMT]  = rnd_range(rng, 0.10f, 0.36f);
            p[P_FILT_DRIVE]    = rnd_range(rng, 0.16f, 0.42f);
            p[P_FILT_HPF]      = rnd_range(rng, 0.04f, 0.16f);
            p[P_AMP_ATTACK]    = rnd_range(rng, 0.30f, 0.60f);
            p[P_AMP_DECAY]     = rnd_range(rng, 0.48f, 0.74f);
            p[P_AMP_SUSTAIN]   = rnd_range(rng, 0.72f, 0.92f);
            p[P_AMP_RELEASE]   = rnd_range(rng, 0.54f, 0.80f);
            p[P_VOICE_DRIFT]   = rnd_range(rng, 0.42f, 0.72f);
            p[P_PITCH_SAG]     = rnd_range(rng, 0.08f, 0.26f);
            p[P_MODFX_MODE]    = (float)rnd_pick(rng, mf, 4);
            p[P_CHORUS_MIX]    = rnd_range(rng, 0.32f, 0.62f);
            p[P_DELAY_MODE]    = (float)rnd_pick(rng, dm, 3);
            p[P_DELAY_TIME]    = rnd_range(rng, 0.38f, 0.66f);
            p[P_DELAY_FEEDBACK]= rnd_range(rng, 0.30f, 0.52f);
            p[P_DELAY_MIX]     = rnd_range(rng, 0.20f, 0.40f);
            p[P_REVERB_SIZE]   = rnd_range(rng, 0.66f, 0.88f);
            p[P_REVERB_MIX]    = rnd_range(rng, 0.42f, 0.64f);
            p[P_TAPE_AGE]      = rnd_range(rng, 0.30f, 0.58f);
            p[P_MEDIA_EQ]      = (float)rnd_pick(rng, mq, 3);
            label = "VHS PAD";
            break;
        }
        case 1: { /* SH-101 / CS-70M Nostalgic Lead */
            static const int wa[] = {BOC_WAVE_SAW_TRI, BOC_WAVE_SAW, BOC_WAVE_PULSE, BOC_WAVE_CS70_BRASS, BOC_WAVE_SYNC};
            static const int wb[] = {BOC_BMODE_FM_WARM, BOC_BMODE_S1000_BRASS, BOC_BMODE_MELLO_FLUTE};
            static const int mf[] = {BOC_MODFX_CHORUS, BOC_MODFX_VIBRATO, BOC_MODFX_PHASER};
            p[P_OSC_A_WAVE]    = (float)rnd_pick(rng, wa, 5);
            p[P_OSC_A_DETUNE]  = rnd_range(rng, 0.16f, 0.42f);
            p[P_OSC_A_SUB]     = rnd_range(rng, 0.28f, 0.62f);
            p[P_OSC_A_PWM]     = rnd_range(rng, 0.26f, 0.58f);
            p[P_OSC_B_MODE]    = (float)rnd_pick(rng, wb, 3);
            p[P_LAYER_MIX]     = rnd_range(rng, 0.00f, 0.30f);
            p[P_FILT_TYPE]     = (float)BOC_FILT_LP24;
            p[P_FILT_CUTOFF]   = rnd_range(rng, 0.38f, 0.62f);
            p[P_FILT_RESO]     = rnd_range(rng, 0.20f, 0.46f);
            p[P_FILT_ENV_AMT]  = rnd_range(rng, 0.22f, 0.54f);
            p[P_FILT_DRIVE]    = rnd_range(rng, 0.28f, 0.52f);
            p[P_AMP_ATTACK]    = rnd_range(rng, 0.01f, 0.07f);
            p[P_AMP_DECAY]     = rnd_range(rng, 0.34f, 0.56f);
            p[P_AMP_SUSTAIN]   = rnd_range(rng, 0.54f, 0.82f);
            p[P_AMP_RELEASE]   = rnd_range(rng, 0.22f, 0.46f);
            p[P_FILT_ATTACK]   = rnd_range(rng, 0.01f, 0.08f);
            p[P_FILT_DECAY]    = rnd_range(rng, 0.22f, 0.46f);
            p[P_GLIDE]         = rnd_range(rng, 0.08f, 0.32f);
            p[P_VOICE_DRIFT]   = rnd_range(rng, 0.34f, 0.58f);
            p[P_PITCH_SAG]     = rnd_range(rng, 0.08f, 0.22f);
            p[P_MODFX_MODE]    = (float)rnd_pick(rng, mf, 3);
            p[P_CHORUS_MIX]    = rnd_range(rng, 0.14f, 0.36f);
            p[P_DELAY_MODE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_DLY_TAPE : BOC_DLY_BBD);
            p[P_DELAY_MIX]     = rnd_range(rng, 0.22f, 0.40f);
            p[P_REVERB_MIX]    = rnd_range(rng, 0.24f, 0.44f);
            p[P_TAPE_AGE]      = rnd_range(rng, 0.24f, 0.48f);
            p[P_MEDIA_EQ]      = (float)((boc_rng_u32(rng) & 1u) ? BOC_MEDIA_CASSETTE : BOC_MEDIA_FLAT);
            label = "101 LEAD";
            break;
        }
        case 2: { /* 16mm Mellotron Flute & School Recorder */
            static const int dm[] = {BOC_DLY_TAPE, BOC_DLY_REVERSE, BOC_DLY_HALFSPEED};
            static const int mq[] = {BOC_MEDIA_NFB_16MM, BOC_MEDIA_VHS, BOC_MEDIA_CASSETTE};
            p[P_OSC_A_WAVE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_WAVE_TRI : BOC_WAVE_SAW_TRI);
            p[P_OSC_B_MODE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_BMODE_MELLO_FLUTE : BOC_BMODE_RECORDER);
            p[P_OSC_B_RATIO]   = rnd_range(rng, 0.22f, 0.55f);
            p[P_OSC_B_INDEX]   = rnd_range(rng, 0.25f, 0.58f);
            p[P_OSC_B_BREATH]  = rnd_range(rng, 0.24f, 0.58f);
            p[P_LAYER_MIX]     = rnd_range(rng, 0.62f, 0.94f);
            p[P_FILT_TYPE]     = (float)((boc_rng_u32(rng) & 1u) ? BOC_FILT_LP24 : BOC_FILT_LP12);
            p[P_FILT_CUTOFF]   = rnd_range(rng, 0.48f, 0.72f);
            p[P_FILT_RESO]     = rnd_range(rng, 0.08f, 0.24f);
            p[P_AMP_ATTACK]    = rnd_range(rng, 0.14f, 0.34f);
            p[P_AMP_SUSTAIN]   = rnd_range(rng, 0.68f, 0.88f);
            p[P_AMP_RELEASE]   = rnd_range(rng, 0.44f, 0.70f);
            p[P_VOICE_DRIFT]   = rnd_range(rng, 0.46f, 0.70f);
            p[P_PITCH_SAG]     = rnd_range(rng, 0.16f, 0.34f);
            p[P_MODFX_MODE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_MODFX_VIBRATO : BOC_MODFX_CHORUS);
            p[P_CHORUS_MIX]    = rnd_range(rng, 0.16f, 0.38f);
            p[P_DELAY_MODE]    = (float)rnd_pick(rng, dm, 3);
            p[P_DELAY_MIX]     = rnd_range(rng, 0.26f, 0.46f);
            p[P_REVERB_MIX]    = rnd_range(rng, 0.38f, 0.58f);
            p[P_TAPE_AGE]      = rnd_range(rng, 0.36f, 0.60f);
            p[P_MEDIA_EQ]      = (float)rnd_pick(rng, mq, 3);
            p[P_VARISPEED_CENTS]= (float)((int)rnd_range(rng, -22.0f, 6.0f));
            label = "16MM FLUTE";
            break;
        }
        case 3: { /* 1969 Haunted Choir & Farfisa Organ */
            int is_choir = (int)(boc_rng_u32(rng) & 1u);
            static const int mf[] = {BOC_MODFX_PHASER, BOC_MODFX_ENSEMBLE, BOC_MODFX_FLANGER};
            p[P_OSC_A_WAVE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_WAVE_PULSE : BOC_WAVE_DUAL_SAW);
            p[P_OSC_B_MODE]    = (float)(is_choir ? BOC_BMODE_VOCAL_CHOIR : BOC_BMODE_COMBO_ORGAN);
            p[P_OSC_B_RATIO]   = rnd_range(rng, 0.05f, 0.85f);
            p[P_OSC_B_INDEX]   = rnd_range(rng, 0.35f, 0.72f);
            p[P_OSC_B_FEEDBACK]= rnd_range(rng, 0.25f, 0.58f);
            p[P_OSC_B_BREATH]  = rnd_range(rng, 0.22f, 0.52f);
            p[P_LAYER_MIX]     = rnd_range(rng, 0.64f, 0.92f);
            p[P_FILT_CUTOFF]   = rnd_range(rng, 0.44f, 0.66f);
            p[P_FILT_RESO]     = rnd_range(rng, 0.10f, 0.28f);
            p[P_AMP_ATTACK]    = is_choir ? rnd_range(rng, 0.24f, 0.50f) : rnd_range(rng, 0.02f, 0.12f);
            p[P_AMP_SUSTAIN]   = rnd_range(rng, 0.74f, 0.92f);
            p[P_AMP_RELEASE]   = rnd_range(rng, 0.42f, 0.76f);
            p[P_VOICE_DRIFT]   = rnd_range(rng, 0.46f, 0.68f);
            p[P_MODFX_MODE]    = (float)rnd_pick(rng, mf, 3);
            p[P_CHORUS_MIX]    = rnd_range(rng, 0.30f, 0.58f);
            p[P_DELAY_MIX]     = rnd_range(rng, 0.22f, 0.42f);
            p[P_REVERB_SIZE]   = rnd_range(rng, 0.68f, 0.88f);
            p[P_REVERB_MIX]    = rnd_range(rng, 0.42f, 0.62f);
            p[P_TAPE_AGE]      = rnd_range(rng, 0.34f, 0.60f);
            label = is_choir ? "1969 CHOIR" : "70S ORGAN";
            break;
        }
        case 4: { /* Campfire Tape Keys: Felt Piano / Nylon Guitar / Worn EP / Bell */
            static const int wb[] = {BOC_BMODE_FELT_PIANO, BOC_BMODE_NYLON_PLUCK, BOC_BMODE_FM_WARM, BOC_BMODE_GLASS_BELL};
            static const int mf[] = {BOC_MODFX_CHORUS, BOC_MODFX_PHASER, BOC_MODFX_VIBRATO};
            static const int dm[] = {BOC_DLY_TAPE, BOC_DLY_BBD, BOC_DLY_SHIMMER};
            p[P_OSC_A_WAVE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_WAVE_WORN_EP : BOC_WAVE_TRI);
            p[P_OSC_B_MODE]    = (float)rnd_pick(rng, wb, 4);
            p[P_OSC_B_RATIO]   = rnd_range(rng, 0.20f, 0.58f);
            p[P_OSC_B_INDEX]   = rnd_range(rng, 0.28f, 0.62f);
            p[P_OSC_B_FEEDBACK]= rnd_range(rng, 0.18f, 0.56f);
            p[P_LAYER_MIX]     = rnd_range(rng, 0.52f, 0.92f);
            p[P_FILT_TYPE]     = (float)((boc_rng_u32(rng) & 1u) ? BOC_FILT_LP12 : BOC_FILT_LP24);
            p[P_FILT_CUTOFF]   = rnd_range(rng, 0.50f, 0.76f);
            p[P_FILT_RESO]     = rnd_range(rng, 0.06f, 0.22f);
            p[P_FILT_ENV_AMT]  = rnd_range(rng, 0.12f, 0.36f);
            p[P_AMP_ATTACK]    = rnd_range(rng, 0.005f, 0.025f);
            p[P_AMP_DECAY]     = rnd_range(rng, 0.48f, 0.72f);
            p[P_AMP_SUSTAIN]   = rnd_range(rng, 0.16f, 0.40f);
            p[P_AMP_RELEASE]   = rnd_range(rng, 0.44f, 0.72f);
            p[P_VOICE_DRIFT]   = rnd_range(rng, 0.38f, 0.64f);
            p[P_MODFX_MODE]    = (float)rnd_pick(rng, mf, 3);
            p[P_CHORUS_MIX]    = rnd_range(rng, 0.18f, 0.44f);
            p[P_DELAY_MODE]    = (float)rnd_pick(rng, dm, 3);
            p[P_DELAY_MIX]     = rnd_range(rng, 0.24f, 0.44f);
            p[P_REVERB_MIX]    = rnd_range(rng, 0.36f, 0.58f);
            p[P_TAPE_AGE]      = rnd_range(rng, 0.30f, 0.54f);
            p[P_MEDIA_EQ]      = (float)((boc_rng_u32(rng) & 1u) ? BOC_MEDIA_CASSETTE : BOC_MEDIA_FLAT);
            label = "TAPE KEYS";
            break;
        }
        case 5: { /* Psychedelic Dream / Reverse / Freeze Cloud */
            static const int wa[] = {BOC_WAVE_TRI, BOC_WAVE_SUPER3, BOC_WAVE_WORN_EP, BOC_WAVE_CS70_BRASS};
            static const int wb[] = {BOC_BMODE_GLASS_BELL, BOC_BMODE_VOCAL_CHOIR, BOC_BMODE_MELLO_FLUTE, BOC_BMODE_STRING_MACH};
            static const int dm[] = {BOC_DLY_REVERSE, BOC_DLY_HALFSPEED, BOC_DLY_SHIMMER, BOC_DLY_FREEZE};
            p[P_OSC_A_WAVE]    = (float)rnd_pick(rng, wa, 4);
            p[P_OSC_B_MODE]    = (float)rnd_pick(rng, wb, 4);
            p[P_OSC_B_RATIO]   = rnd_range(rng, 0.12f, 0.68f);
            p[P_LAYER_MIX]     = rnd_range(rng, 0.38f, 0.76f);
            p[P_FILT_TYPE]     = (float)((boc_rng_u32(rng) & 1u) ? BOC_FILT_LP12 : BOC_FILT_LP24);
            p[P_FILT_CUTOFF]   = rnd_range(rng, 0.44f, 0.68f);
            p[P_FILT_RESO]     = rnd_range(rng, 0.08f, 0.26f);
            p[P_AMP_ATTACK]    = rnd_range(rng, 0.28f, 0.58f);
            p[P_AMP_SUSTAIN]   = rnd_range(rng, 0.68f, 0.90f);
            p[P_AMP_RELEASE]   = rnd_range(rng, 0.62f, 0.88f);
            p[P_REV_SWELL]     = (boc_rng_u32(rng) & 1u) ? rnd_range(rng, 0.30f, 0.72f) : 0.0f;
            p[P_VOICE_DRIFT]   = rnd_range(rng, 0.48f, 0.72f);
            p[P_MODFX_MODE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_MODFX_ENSEMBLE : BOC_MODFX_PHASER);
            p[P_CHORUS_MIX]    = rnd_range(rng, 0.30f, 0.58f);
            p[P_DELAY_MODE]    = (float)rnd_pick(rng, dm, 4);
            p[P_DELAY_TIME]    = rnd_range(rng, 0.48f, 0.76f);
            p[P_DELAY_FEEDBACK]= rnd_range(rng, 0.45f, 0.68f);
            p[P_DELAY_MIX]     = rnd_range(rng, 0.38f, 0.60f);
            p[P_REVERB_SIZE]   = rnd_range(rng, 0.78f, 0.94f);
            p[P_REVERB_MIX]    = rnd_range(rng, 0.48f, 0.68f);
            p[P_TAPE_AGE]      = rnd_range(rng, 0.36f, 0.60f);
            label = "DREAM CLD";
            break;
        }
        case 6: { /* Warm Analog BoC Bass */
            static const int wa[] = {BOC_WAVE_SAW, BOC_WAVE_SAW_TRI, BOC_WAVE_PULSE, BOC_WAVE_CS70_BRASS};
            p[P_OSC_A_WAVE]    = (float)rnd_pick(rng, wa, 4);
            p[P_OSC_A_DETUNE]  = rnd_range(rng, 0.14f, 0.38f);
            p[P_OSC_A_SUB]     = rnd_range(rng, 0.48f, 0.82f);
            p[P_OSC_A_OCTAVE]  = -1.0f;
            p[P_LAYER_MIX]     = rnd_range(rng, 0.00f, 0.18f);
            p[P_FILT_TYPE]     = (float)BOC_FILT_LP24;
            p[P_FILT_CUTOFF]   = rnd_range(rng, 0.25f, 0.44f);
            p[P_FILT_RESO]     = rnd_range(rng, 0.22f, 0.50f);
            p[P_FILT_ENV_AMT]  = rnd_range(rng, 0.36f, 0.68f);
            p[P_FILT_DRIVE]    = rnd_range(rng, 0.30f, 0.56f);
            p[P_AMP_ATTACK]    = rnd_range(rng, 0.005f, 0.02f);
            p[P_AMP_DECAY]     = rnd_range(rng, 0.30f, 0.52f);
            p[P_AMP_SUSTAIN]   = rnd_range(rng, 0.45f, 0.72f);
            p[P_AMP_RELEASE]   = rnd_range(rng, 0.14f, 0.30f);
            p[P_FILT_ATTACK]   = 0.008f;
            p[P_FILT_DECAY]    = rnd_range(rng, 0.18f, 0.36f);
            p[P_GLIDE]         = rnd_range(rng, 0.08f, 0.26f);
            p[P_VOICE_MODE]    = (float)((boc_rng_u32(rng) & 1u) ? BOC_VMODE_UNISON_MONO : BOC_VMODE_POLY8);
            p[P_VOICE_DRIFT]   = rnd_range(rng, 0.22f, 0.42f);
            p[P_CHORUS_MIX]    = rnd_range(rng, 0.0f, 0.24f);
            p[P_DELAY_MIX]     = rnd_range(rng, 0.0f, 0.18f);
            p[P_REVERB_MIX]    = rnd_range(rng, 0.08f, 0.22f);
            p[P_TAPE_AGE]      = rnd_range(rng, 0.18f, 0.38f);
            p[P_MEDIA_EQ]      = (float)((boc_rng_u32(rng) & 1u) ? BOC_MEDIA_CASSETTE : BOC_MEDIA_FLAT);
            label = "BOC BASS";
            break;
        }
        case 7:
        default: { /* Preset Hybrid Morph: Synth of Preset A + FX/Tape of Preset B + subtle drift! */
            int pa = (int)(boc_rng_u32(rng) % (uint32_t)BOC_NUM_PRESETS);
            int pb = (int)(boc_rng_u32(rng) % (uint32_t)BOC_NUM_PRESETS);
            if (pb == pa) pb = (pa + 17) % BOC_NUM_PRESETS;
            const float *va = g_boc_presets[pa].values;
            const float *vb = g_boc_presets[pb].values;

            /* Take Osc A/B, Filter, Envelopes from Preset A */
            for (int i = 0; i <= P_VOICE_MODE; ++i) p[i] = va[i];
            /* Take Tape, Mod FX, Delay, Reverb, Media EQ from Preset B */
            for (int i = P_TAPE_AGE; i <= P_REV_SWELL; ++i) p[i] = vb[i];

            /* Subtle musical spice & strict noise/playability guardrails */
            p[P_FILT_CUTOFF]    = boc_clampf(p[P_FILT_CUTOFF] + rnd_range(rng, -0.08f, 0.10f), 0.28f, 0.78f);
            p[P_FILT_RESO]      = boc_clampf(p[P_FILT_RESO]   + rnd_range(rng, -0.08f, 0.08f), 0.06f, 0.50f);
            p[P_TAPE_AGE]       = boc_clampf(p[P_TAPE_AGE]    + rnd_range(rng, -0.10f, 0.10f), 0.18f, 0.65f);
            p[P_LAYER_MIX]      = boc_clampf(p[P_LAYER_MIX]   + rnd_range(rng, -0.12f, 0.12f), 0.0f,  0.95f);
            p[P_TEX_VINYL_HISS] = 0.0f;
            p[P_DRONE_LEVEL]    = 0.0f;
            p[P_OSC_A_NOISE]    = 0.0f;
            p[P_LOFI_DEGRADE]   = boc_clampf(p[P_LOFI_DEGRADE], 0.0f, 0.16f);
            p[P_ARP_MODE]       = (float)BOC_ARP_OFF;
            p[P_MASTER_VOL]     = 0.85f;
            p[P_SCALE]          = (float)s->scale_mode;
            label = "BOC MORPH";
            break;
        }
    }

    s->is_random_patch = 1;
    int i = 0;
    while (label[i] && i < (int)sizeof(s->random_label) - 1) {
        s->random_label[i] = label[i];
        i++;
    }
    s->random_label[i] = '\0';
    return s->random_label;
}

void boc_synth_select_bank(boc_synth_t *s, int bank_idx) {
    if (bank_idx < 0) bank_idx = 0;
    if (bank_idx >= BOC_NUM_BANKS) bank_idx = BOC_NUM_BANKS - 1;
    int slot = s->current_preset % BOC_PRESETS_BANK;
    boc_synth_load_preset(s, bank_idx * BOC_PRESETS_BANK + slot);
}

void boc_synth_set_param(boc_synth_t *s, boc_param_id_t id, float value) {
    if ((int)id < 0 || id >= P_COUNT) return;
    const boc_param_meta_t *m = &g_boc_param_meta[id];
    float clamped = boc_clampf(value, m->min_val, m->max_val);
    if (m->is_discrete) {
        clamped = (float)((int)(clamped >= 0.0f ? (clamped + 0.5f) : (clamped - 0.5f)));
    }
    s->params[id] = clamped;
    if (id == P_SCALE) {
        int sc = (int)(clamped + 0.5f);
        if (sc < 0) sc = 0;
        if (sc >= BOC_SCALE_COUNT) sc = BOC_SCALE_COUNT - 1;
        s->scale_mode = (boc_scale_t)sc;
    }
}

void boc_synth_nudge_param(boc_synth_t *s, boc_param_id_t id, float delta) {
    if ((int)id < 0 || id >= P_COUNT) return;
    const boc_param_meta_t *m = &g_boc_param_meta[id];
    if (m->is_discrete) {
        float step = (delta > 0.0f) ? 1.0f : (delta < 0.0f ? -1.0f : 0.0f);
        boc_synth_set_param(s, id, s->params[id] + step);
    } else {
        float range = m->max_val - m->min_val;
        boc_synth_set_param(s, id, s->params[id] + delta * range * 0.04f);
    }
}

void boc_synth_encoder_turn(boc_synth_t *s, int encoder_idx, int delta) {
    if (encoder_idx < 0 || encoder_idx >= BOC_ENCODERS_PAGE || delta == 0) return;
    boc_param_id_t pid = g_boc_ui_pages[s->current_page].encoders[encoder_idx];
    boc_synth_nudge_param(s, pid, (float)delta);
}

void boc_synth_set_page(boc_synth_t *s, int page_idx) {
    if (page_idx < 0) page_idx = BOC_NUM_PAGES - 1;
    if (page_idx >= BOC_NUM_PAGES) page_idx = 0;
    s->current_page = page_idx;
}

int boc_synth_map_key_to_midi(const boc_synth_t *s, int key_idx) {
    int base = 48 + s->octave_shift * 12;
    if (s->scale_mode == BOC_SCALE_CHROMATIC) {
        return (int)boc_clampf((float)(base + key_idx), 12.0f, 108.0f);
    }
    int oct = key_idx / 7;
    int deg = key_idx % 7;
    int note = base + oct * 12 + k_scales[s->scale_mode][deg];
    return (int)boc_clampf((float)note, 12.0f, 108.0f);
}

static boc_voice_t *alloc_voice(boc_synth_t *s, int midi_note) {
    for (int i = 0; i < BOC_MAX_VOICES; ++i) {
        if (s->voices[i].active && s->voices[i].midi_note == midi_note) return &s->voices[i];
    }
    for (int i = 0; i < BOC_MAX_VOICES; ++i) {
        if (!s->voices[i].active) return &s->voices[i];
    }
    boc_voice_t *best = &s->voices[0];
    uint32_t oldest = 0xFFFFFFFFu;
    for (int i = 0; i < BOC_MAX_VOICES; ++i) {
        if (!s->voices[i].gate && s->voices[i].age < oldest) {
            oldest = s->voices[i].age;
            best = &s->voices[i];
        }
    }
    if (oldest != 0xFFFFFFFFu) return best;
    for (int i = 0; i < BOC_MAX_VOICES; ++i) {
        if (s->voices[i].age < oldest) {
            oldest = s->voices[i].age;
            best = &s->voices[i];
        }
    }
    return best;
}

static void trigger_voice_raw(boc_synth_t *s, int midi_note, float velocity) {
    int vmode = (int)(s->params[P_VOICE_MODE] + 0.5f);
    s->last_note_midi = midi_note;
    boc_texture_set_root(&s->texture, midi_note);

    if (vmode == BOC_VMODE_UNISON_MONO) {
        for (int u = 0; u < 3; ++u) {
            boc_voice_note_on(&s->voices[u], midi_note, velocity * 0.68f, s->last_played_note,
                              ++s->voice_age_counter, s->params);
        }
        s->last_played_note = (float)midi_note;
        return;
    }

    if (vmode >= BOC_VMODE_CHORD_MAJ7 && vmode <= BOC_VMODE_DUO_5TH) {
        int cidx = vmode - BOC_VMODE_CHORD_MAJ7;
        for (int k = 0; k < 4; ++k) {
            int cn = midi_note + k_chord_intervals[cidx][k];
            boc_voice_t *v = alloc_voice(s, cn);
            boc_voice_note_on(v, cn, velocity * 0.72f, s->last_played_note,
                              ++s->voice_age_counter, s->params);
        }
        s->last_played_note = (float)midi_note;
        return;
    }

    boc_voice_t *v = alloc_voice(s, midi_note);
    boc_voice_note_on(v, midi_note, velocity, s->last_played_note,
                      ++s->voice_age_counter, s->params);
    s->last_played_note = (float)midi_note;
}

static void release_voice_raw(boc_synth_t *s, int midi_note) {
    int vmode = (int)(s->params[P_VOICE_MODE] + 0.5f);

    if (vmode == BOC_VMODE_UNISON_MONO) {
        for (int u = 0; u < 3; ++u) {
            if (s->voices[u].midi_note == midi_note) boc_voice_note_off(&s->voices[u]);
        }
        return;
    }

    if (vmode >= BOC_VMODE_CHORD_MAJ7 && vmode <= BOC_VMODE_DUO_5TH) {
        int cidx = vmode - BOC_VMODE_CHORD_MAJ7;
        for (int k = 0; k < 4; ++k) {
            int cn = midi_note + k_chord_intervals[cidx][k];
            for (int i = 0; i < BOC_MAX_VOICES; ++i) {
                if (s->voices[i].active && s->voices[i].midi_note == cn) boc_voice_note_off(&s->voices[i]);
            }
        }
        return;
    }

    for (int i = 0; i < BOC_MAX_VOICES; ++i) {
        if (s->voices[i].active && s->voices[i].midi_note == midi_note) boc_voice_note_off(&s->voices[i]);
    }
}

static void arp_sort_held(boc_arp_t *a) {
    for (int i = 0; i < a->held_count - 1; ++i) {
        for (int j = i + 1; j < a->held_count; ++j) {
            if (a->held_notes[j] < a->held_notes[i]) {
                int tmp = a->held_notes[i];
                a->held_notes[i] = a->held_notes[j];
                a->held_notes[j] = tmp;
            }
        }
    }
}

void boc_synth_note_on(boc_synth_t *s, int midi_note, float velocity) {
    int arp_mode = (int)(s->params[P_ARP_MODE] + 0.5f);
    if (arp_mode != BOC_ARP_OFF) {
        boc_arp_t *a = &s->arp;
        for (int i = 0; i < a->held_count; ++i) {
            if (a->held_notes[i] == midi_note) return;
        }
        if (a->held_count < BOC_ARP_MAX_HELD) {
            a->held_notes[a->held_count++] = midi_note;
            arp_sort_held(a);
            if (a->held_count == 1) {
                a->step_idx = 0;
                a->sample_accum = a->next_step_samples;
            }
        }
        return;
    }
    trigger_voice_raw(s, midi_note, velocity);
}

void boc_synth_note_off(boc_synth_t *s, int midi_note) {
    boc_arp_t *a = &s->arp;
    for (int i = 0; i < a->held_count; ++i) {
        if (a->held_notes[i] == midi_note) {
            for (int j = i; j < a->held_count - 1; ++j) a->held_notes[j] = a->held_notes[j + 1];
            a->held_count--;
            break;
        }
    }
    if (a->held_count == 0 && a->current_playing_note >= 0) {
        release_voice_raw(s, a->current_playing_note);
        a->current_playing_note = -1;
    }

    int arp_mode = (int)(s->params[P_ARP_MODE] + 0.5f);
    if (arp_mode == BOC_ARP_OFF && !s->sustain_pedal) {
        release_voice_raw(s, midi_note);
    }
}

void boc_synth_all_notes_off(boc_synth_t *s) {
    s->arp.held_count = 0;
    s->arp.current_playing_note = -1;
    for (int i = 0; i < BOC_MAX_VOICES; ++i) boc_voice_note_off(&s->voices[i]);
}

void boc_synth_pitch_bend(boc_synth_t *s, float bend_norm) {
    s->pitch_bend_semis = boc_clampf(bend_norm, -1.0f, 1.0f) * 2.0f;
}

void boc_synth_cc(boc_synth_t *s, int cc, int value) {
    float norm = (float)value * (1.0f / 127.0f);
    if (cc >= 20 && cc < 20 + BOC_ENCODERS_PAGE) {
        boc_param_id_t pid = g_boc_ui_pages[s->current_page].encoders[cc - 20];
        const boc_param_meta_t *m = &g_boc_param_meta[pid];
        boc_synth_set_param(s, pid, boc_lerpf(m->min_val, m->max_val, norm));
        return;
    }
    switch (cc) {
        case 1:  boc_synth_set_param(s, P_TAPE_AGE, norm); break;
        case 7:  boc_synth_set_param(s, P_MASTER_VOL, norm); break;
        case 64:
            s->sustain_pedal = (value >= 64) ? 1 : 0;
            if (!s->sustain_pedal) boc_synth_all_notes_off(s);
            break;
        case 71: boc_synth_set_param(s, P_FILT_RESO, norm); break;
        case 74: boc_synth_set_param(s, P_FILT_CUTOFF, norm); break;
        case 91: boc_synth_set_param(s, P_REVERB_MIX, norm); break;
        case 93: boc_synth_set_param(s, P_CHORUS_MIX, norm); break;
        case 120:
        case 123: boc_synth_all_notes_off(s); break;
        default: break;
    }
}

static void arp_process(boc_synth_t *s, int num_samples) {
    int mode = (int)(s->params[P_ARP_MODE] + 0.5f);
    boc_arp_t *a = &s->arp;
    if (mode == BOC_ARP_OFF || a->held_count == 0) return;

    if (a->gate_samples_left > 0) {
        a->gate_samples_left -= num_samples;
        if (a->gate_samples_left <= 0 && a->current_playing_note >= 0) {
            release_voice_raw(s, a->current_playing_note);
            a->current_playing_note = -1;
        }
    }

    float bpm = boc_clampf(s->params[P_ARP_BPM], 50.0f, 160.0f);
    float base_16th = (60.0f / bpm) * 0.25f * BOC_SAMPLE_RATE;
    if (a->next_step_samples < 100.0f) a->next_step_samples = base_16th;

    a->sample_accum += (float)num_samples;
    if (a->sample_accum >= a->next_step_samples) {
        a->sample_accum -= a->next_step_samples;

        int note = a->held_notes[0];
        int play_step = 1;
        float vel = 0.78f + boc_rng_bipolar(&a->rng) * 0.14f;

        if (a->held_count > 1) {
            switch (mode) {
                case BOC_ARP_UP:
                    a->step_idx = (a->step_idx + 1) % a->held_count;
                    note = a->held_notes[a->step_idx];
                    break;
                case BOC_ARP_DOWN:
                    a->step_idx = (a->step_idx - 1 + a->held_count) % a->held_count;
                    note = a->held_notes[a->step_idx];
                    break;
                case BOC_ARP_UPDOWN:
                    a->step_idx += a->direction;
                    if (a->step_idx >= a->held_count - 1) { a->step_idx = a->held_count - 1; a->direction = -1; }
                    else if (a->step_idx <= 0) { a->step_idx = 0; a->direction = 1; }
                    note = a->held_notes[a->step_idx];
                    break;
                case BOC_ARP_RANDOM:
                    note = a->held_notes[boc_rng_u32(&a->rng) % (uint32_t)a->held_count];
                    break;
                case BOC_ARP_BOC_BROKEN:
                default: {
                    static const int k_broken_pat[8] = {1, 1, 0, 1, 1, 0, 1, 1};
                    a->step_idx = (a->step_idx + 1) & 7;
                    play_step = k_broken_pat[a->step_idx];
                    int idx = (a->step_idx + (boc_rng_u32(&a->rng) & 1)) % a->held_count;
                    note = a->held_notes[idx];
                    if ((a->step_idx == 6) && (boc_rng_unipolar(&a->rng) < 0.35f)) note += 12;
                    break;
                }
            }
        } else if (mode == BOC_ARP_BOC_BROKEN) {
            static const int k_single_offs[8] = {0, 0, 7, 0, 12, 0, 7, -1};
            a->step_idx = (a->step_idx + 1) & 7;
            if (k_single_offs[a->step_idx] < 0) play_step = 0;
            else note = a->held_notes[0] + k_single_offs[a->step_idx];
        }

        if (play_step) {
            if (a->current_playing_note >= 0) release_voice_raw(s, a->current_playing_note);
            trigger_voice_raw(s, note, boc_clampf(vel, 0.35f, 1.0f));
            a->current_playing_note = note;
            a->gate_samples_left = (int)(base_16th * 0.62f);
        }

        float swing = s->params[P_ARP_SWING] * 0.32f;
        float swing_mult = a->swing_odd ? (1.0f - swing) : (1.0f + swing);
        a->swing_odd ^= 1;
        float humanize = 1.0f + boc_rng_bipolar(&a->rng) * (0.03f + s->params[P_TAPE_AGE] * 0.04f);
        a->next_step_samples = base_16th * swing_mult * humanize;
    }
}

void boc_synth_process(boc_synth_t *s, float *out_l, float *out_r, int num_samples) {
    int offset = 0;
    while (offset < num_samples) {
        int n = num_samples - offset;
        if (n > BOC_BLOCK_SIZE) n = BOC_BLOCK_SIZE;

        float *bl = out_l + offset;
        float *br = out_r + offset;
        memset(bl, 0, (unsigned)n * sizeof(float));
        memset(br, 0, (unsigned)n * sizeof(float));

        /* 1. Arpeggiator */
        arp_process(s, n);

        /* 2. Global LFOs */
        float lfo1 = lfo_tick(&s->lfo1, s->params[P_LFO1_RATE], BOC_LFO_SINE, n);
        float lfo2 = lfo_tick(&s->lfo2, s->params[P_LFO2_RATE],
                              (int)(s->params[P_LFO2_SHAPE] + 0.5f), n);

        float eff_drift = boc_clampf(s->params[P_VOICE_DRIFT] + s->params[P_TAPE_AGE] * 0.28f,
                                     0.0f, 1.0f);

        /* 3. Render 8 Dual-Layer Polyphonic Voices */
        int active_cnt = 0;
        for (int v = 0; v < BOC_MAX_VOICES; ++v) {
            if (s->voices[v].active) {
                active_cnt++;
                boc_voice_process_block(&s->voices[v], s->params, eff_drift,
                                        lfo1, lfo2, s->pitch_bend_semis, bl, br, n);
            }
        }
        s->active_voice_count = active_cnt;

        /* 4. Master Vintage FX, Cassette/VHS Tape Machine, Tape Brake & Media EQ */
        boc_fx_process_block(&s->fx, s->params, s->tape_brake_held, bl, br, n);

        /* 5. Continuous Field-Recording Atmosphere & VHS Drone (POST-FX so hiss never gets crushed/smeared!) */
        if (s->params[P_TEX_VINYL_HISS] > 0.002f || s->params[P_DRONE_LEVEL] > 0.002f) {
            float tl[BOC_BLOCK_SIZE], tr[BOC_BLOCK_SIZE];
            memset(tl, 0, (unsigned)n * sizeof(float));
            memset(tr, 0, (unsigned)n * sizeof(float));
            boc_texture_process(&s->texture,
                                (int)(s->params[P_TEX_MODE] + 0.5f),
                                s->params[P_TEX_VINYL_HISS],
                                s->params[P_DRONE_LEVEL],
                                s->params[P_DRONE_PITCH],
                                s->params[P_TAPE_AGE],
                                tl, tr, n);
            float mv = s->params[P_MASTER_VOL];
            for (int i = 0; i < n; ++i) {
                bl[i] = boc_clampf(bl[i] + tl[i] * mv, -1.0f, 1.0f);
                br[i] = boc_clampf(br[i] + tr[i] * mv, -1.0f, 1.0f);
            }
        }

        /* 7. Update FM-1 LCD Oscilloscope & Peak Meters */
        float pl = 0.0f, pr = 0.0f;
        for (int i = 0; i < n; ++i) {
            float al = boc_fabsf(bl[i]);
            float ar = boc_fabsf(br[i]);
            if (al > pl) pl = al;
            if (ar > pr) pr = ar;
            if ((i & 3) == 0) {
                s->scope_buf[s->scope_w] = (bl[i] + br[i]) * 0.5f;
                s->scope_w = (s->scope_w + 1) & (BOC_SCOPE_SIZE - 1);
            }
        }
        s->peak_l = boc_fmaxf(pl, s->peak_l * 0.92f);
        s->peak_r = boc_fmaxf(pr, s->peak_r * 0.92f);

        offset += n;
    }
}

void boc_synth_process_i16(boc_synth_t *s, int16_t *interleaved_lr, int num_frames) {
    float tmp_l[BOC_BLOCK_SIZE];
    float tmp_r[BOC_BLOCK_SIZE];
    int offset = 0;
    while (offset < num_frames) {
        int n = num_frames - offset;
        if (n > BOC_BLOCK_SIZE) n = BOC_BLOCK_SIZE;
        boc_synth_process(s, tmp_l, tmp_r, n);
        for (int i = 0; i < n; ++i) {
            float l = boc_clampf(tmp_l[i], -1.0f, 1.0f);
            float r = boc_clampf(tmp_r[i], -1.0f, 1.0f);
            interleaved_lr[(offset + i) * 2 + 0] = (int16_t)(l * 32767.0f);
            interleaved_lr[(offset + i) * 2 + 1] = (int16_t)(r * 32767.0f);
        }
        offset += n;
    }
}

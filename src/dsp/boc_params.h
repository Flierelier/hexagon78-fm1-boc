#ifndef BOC_PARAMS_H
#define BOC_PARAMS_H

#include <stdint.h>

/*
 * Hexagon-78 ULTIMATE — Boards of Canada Polysynth Engine for M-VAVE FM-1
 * Target Hardware: JieLi AC791N (pi32v2 @ ~240 MHz dual-core w/ FPU, 2-8 MB SDRAM, 1-8 MB Flash)
 * Architecture:
 *   - 8-Voice Dual-Layer Synth (8 Analog/Classic Waves x 8 Haunted FM/Flute/Organ/Strings/Choir/Guitar/S1000)
 *   - 4 Filter Topologies (LP24 Ladder, LP12 CS-70M, BP12 Radio, Dual LPF+HPF) + Pitch Sag
 *   - 4 Field-Recording / Atmosphere Beds (Vinyl+Hiss, Rain+Tape, Shortwave Radio, 16mm Projector) + VHS Drone
 *   - Lightweight Synthesized Dusty BoC Beat Companion (7 authentic lo-fi groove patterns -> Master Tape Chain!)
 *   - Master Vintage FX: Juno Chorus / Small Stone Phaser / Solina Ensemble -> Akai S1000 Lo-Fi ->
 *     5-Mode Delay (Tape / BBD / Reverse / Half-Speed / Ping-Shimmer) -> Dark Hall Reverb ->
 *     Master Cassette/VHS Tape Machine (Wow, Flutter, Azimuth, Dropouts, Head Bump, Sat, Oxide, AGE Macro)
 *   - 64 Hand-Crafted Boards of Canada Presets across 4 Banks (stored in const Flash ROM = 0 bytes RAM!)
 */

#define BOC_SAMPLE_RATE     44100.0f
#define BOC_BLOCK_SIZE      128
#ifdef BOC_FREESTANDING
#define BOC_MAX_VOICES      6   /* 6 simultaneous voices on FM-1 AC791N -> zero xruns! */
#else
#define BOC_MAX_VOICES      8
#endif
#define BOC_NUM_PAGES       10
#define BOC_ENCODERS_PAGE   7
#define BOC_NUM_BANKS       4
#define BOC_PRESETS_BANK    16
#define BOC_NUM_PRESETS     (BOC_NUM_BANKS * BOC_PRESETS_BANK) /* 64 Presets! */

/* Layer A: 8 Vintage Analog & Classic Synth Waveforms */
typedef enum {
    BOC_WAVE_SAW = 0,     /* Warm SH-101 / CS-70M saw */
    BOC_WAVE_PULSE,       /* Variable PWM square/pulse */
    BOC_WAVE_TRI,         /* Rounded analog triangle */
    BOC_WAVE_SAW_TRI,     /* Classic SH-101 saw+tri+pulse blend */
    BOC_WAVE_DUAL_SAW,    /* Prophet-5 / CS-70M detuned dual saw */
    BOC_WAVE_SUPER3,      /* 3-osc detuned lush vintage unison stack */
    BOC_WAVE_SYNC,        /* Soft-edge analog hardsync (Harvest/Geogaddi leads) */
    BOC_WAVE_WORN_EP,     /* Warm vintage Rhodes/Wurlitzer electric piano bark */
    BOC_WAVE_COUNT
} boc_wave_t;

/* Layer B: 8 Haunted Early-Digital / Acoustic / Tape / Vocal Engines */
typedef enum {
    BOC_BMODE_FM_WARM = 0,   /* 2-op DX7 / TX81Z warm FM with envelope index */
    BOC_BMODE_MELLO_FLUTE,   /* NFB / Mellotron breathy wooden flute */
    BOC_BMODE_COMBO_ORGAN,   /* 1970s Farfisa / Acetone drawbar combo organ */
    BOC_BMODE_STRING_MACH,   /* Solina / VP-330 divide-down string ensemble */
    BOC_BMODE_GLASS_BELL,    /* Haunted slightly inharmonic nostalgic bell/pad */
    BOC_BMODE_VOCAL_CHOIR,   /* Dual-formant Mellotron Choir / 1969 Vocoder pad (OO-AA-EE-MM) */
    BOC_BMODE_NYLON_PLUCK,   /* Campfire Headphase warped acoustic/nylon guitar pluck */
    BOC_BMODE_S1000_BRASS,   /* Gritty 12-bit Akai S1000 / Mirage tape brass-horn pad */
    BOC_BMODE_COUNT
} boc_bmode_t;

/* 4 Filter Topologies */
typedef enum {
    BOC_FILT_LP24 = 0,    /* 24 dB/oct saturating Moog/SH-101 Ladder LPF */
    BOC_FILT_LP12,        /* 12 dB/oct airy Yamaha CS-70M / SEM LPF */
    BOC_FILT_BP12,        /* 12 dB/oct nasal shortwave / educational film BPF */
    BOC_FILT_DUAL,        /* CS-70M style 24 dB LPF + resonant 12 dB HPF */
    BOC_FILT_COUNT
} boc_filt_type_t;

/* LFO Waveforms */
typedef enum {
    BOC_LFO_SINE = 0,
    BOC_LFO_TRI,
    BOC_LFO_DRIFT,        /* Smooth organic random walk (classic BoC!) */
    BOC_LFO_SH,           /* Stepped sample & hold */
    BOC_LFO_COUNT
} boc_lfo_shape_t;

/* LFO1 Destinations */
typedef enum {
    BOC_DEST_PITCH = 0,
    BOC_DEST_FILTER,
    BOC_DEST_PWM,
    BOC_DEST_FM_INDEX,
    BOC_DEST_AMP_TREM,
    BOC_DEST_COUNT
} boc_lfo_dest_t;

/* 8 Voice Allocation & 1-Finger BoC Chord Modes */
typedef enum {
    BOC_VMODE_POLY8 = 0,
    BOC_VMODE_UNISON_MONO,
    BOC_VMODE_CHORD_MAJ7,   /* Olson / Roygbiv lush Maj7 */
    BOC_VMODE_CHORD_MIN9,   /* Geogaddi / Music Is Math melancholic Min9 */
    BOC_VMODE_CHORD_SUS2,   /* Campfire Headphase floating Sus2 */
    BOC_VMODE_CHORD_ADD9,   /* Sunlit Peacock Tail / Satellite Add9 */
    BOC_VMODE_CHORD_MIN11,  /* Deep misty dreamy Min11 voicing */
    BOC_VMODE_DUO_5TH,      /* Cinematic open 5th + sub octave power drone */
    BOC_VMODE_COUNT
} boc_vmode_t;

/* 3 Vintage Modulation FX Modes */
typedef enum {
    BOC_MODFX_CHORUS = 0,   /* Juno-60 BBD stereo chorus */
    BOC_MODFX_PHASER,       /* 4-stage Small Stone / Bi-Phase analog phaser */
    BOC_MODFX_ENSEMBLE,     /* Tri-phase Solina vintage string ensemble */
    BOC_MODFX_COUNT
} boc_modfx_mode_t;

/* 5 Psychedelic Delay Modes */
typedef enum {
    BOC_DLY_TAPE = 0,       /* Warm saturated Roland Space Echo RE-201 */
    BOC_DLY_BBD,            /* Dark bucket-brigade analog delay */
    BOC_DLY_REVERSE,        /* Windowed crossfaded backmasking reverse delay */
    BOC_DLY_HALFSPEED,      /* Octave-down syrupy 0.5x tape loop */
    BOC_DLY_SHIMMER,        /* Stereo ping-pong +1 oct octave-up VHS shimmer */
    BOC_DLY_COUNT
} boc_dly_mode_t;

/* 4 Field-Recording / Atmosphere Texture Modes */
typedef enum {
    BOC_TEX_VINYL_HISS = 0, /* Warm tape hiss + vinyl crackle + 50 Hz Scottish hum */
    BOC_TEX_RAIN_TAPE,      /* Soft lo-fi rain on cassette/windowpane + hiss */
    BOC_TEX_SHORTWAVE,      /* Numbers station / shortwave static + carrier drift */
    BOC_TEX_PROJECTOR,      /* 16mm NFB film projector mechanical flutter + optical hiss */
    BOC_TEX_COUNT
} boc_tex_mode_t;

/* 6 Arpeggiator Modes */
typedef enum {
    BOC_ARP_OFF = 0,
    BOC_ARP_UP,
    BOC_ARP_DOWN,
    BOC_ARP_UPDOWN,
    BOC_ARP_RANDOM,
    BOC_ARP_BOC_BROKEN,     /* Syncopated humanized nostalgic BoC pattern */
    BOC_ARP_COUNT
} boc_arp_mode_t;

/* 8 Dusty BoC Beat Companion Patterns (0 = OFF, 1..7 = synthesized lo-fi grooves) */
typedef enum {
    BOC_BEAT_OFF = 0,
    BOC_BEAT_MHTRTC,        /* Dusty head-nodding 90s hip-hop boom-bap */
    BOC_BEAT_ROYGBIV,       /* Warm bouncy punchy syncopated kick/snare */
    BOC_BEAT_AQUARIUS,      /* Funky swinging breakbeat groove */
    BOC_BEAT_GEOGADDI,      /* Eerie broken off-kilter psychedelic pulse */
    BOC_BEAT_CAMPFIRE,      /* Relaxed sunlit trip-hop shuffle */
    BOC_BEAT_HARVEST,       /* Stark dystopian 80s analog pulse */
    BOC_BEAT_HEARTBEAT,     /* Minimal ambient sub-kick & dusty rim */
    BOC_BEAT_COUNT
} boc_beat_pat_t;

/* Scale Quantizer Modes (for FM-1 27 touch keys) */
typedef enum {
    BOC_SCALE_CHROMATIC = 0,
    BOC_SCALE_MINOR,
    BOC_SCALE_DORIAN,
    BOC_SCALE_MIXOLYDIAN,
    BOC_SCALE_MAJOR,
    BOC_SCALE_PENTATONIC,
    BOC_SCALE_COUNT
} boc_scale_t;

/* Flat parameter IDs for MIDI CC, UI Encoders, Presets & Modulation */
typedef enum {
    /* Layer A: Vintage Analog */
    P_OSC_A_WAVE = 0,    /* 0..7 (boc_wave_t) */
    P_OSC_A_DETUNE,      /* 0..1 */
    P_OSC_A_SUB,         /* 0..1 */
    P_OSC_A_PWM,         /* 0..1 (PWM / Sync sweep / EP bark) */
    P_OSC_A_NOISE,       /* 0..1 (pink analog noise) */
    P_OSC_A_OCTAVE,      /* -2..+2 */
    P_VOICE_DRIFT,       /* 0..1 (per-voice pitch/filter/env instability) */
    P_PITCH_SAG,         /* 0..1 (tape/analog attack pitch drop!) */

    /* Layer B: Haunted FM / Flute / Organ / Strings / Choir / Nylon / S1000 */
    P_OSC_B_MODE,        /* 0..7 (boc_bmode_t) */
    P_OSC_B_RATIO,       /* 0..1 (FM ratio / vowel morph / drawbar / tone) */
    P_OSC_B_INDEX,       /* 0..1 (FM index / harmonics / pluck brightness) */
    P_OSC_B_FEEDBACK,    /* 0..1 (FM feedback / organ grit / resonance) */
    P_OSC_B_BREATH,      /* 0..1 (flute chiff / vocal air / body) */
    P_OSC_B_OCTAVE,      /* -2..+2 */
    P_LAYER_MIX,         /* 0..1 (0 = Layer A only, 1 = Layer B only) */

    /* Multi-Mode Filter + Drive */
    P_FILT_TYPE,         /* 0..3 (boc_filt_type_t) */
    P_FILT_CUTOFF,       /* 0..1 */
    P_FILT_RESO,         /* 0..1 */
    P_FILT_ENV_AMT,      /* -1..+1 */
    P_FILT_DRIVE,        /* 0..1 */
    P_FILT_HPF,          /* 0..1 */
    P_FILT_KEYTRACK,     /* 0..1 */
    P_VEL_TO_FILT,       /* 0..1 */

    /* Envelopes (Amp + Filter) */
    P_AMP_ATTACK,        /* 0..1 */
    P_AMP_DECAY,         /* 0..1 */
    P_AMP_SUSTAIN,       /* 0..1 */
    P_AMP_RELEASE,       /* 0..1 */
    P_FILT_ATTACK,       /* 0..1 */
    P_FILT_DECAY,        /* 0..1 */
    P_FILT_RELEASE,      /* 0..1 */

    /* Modulation, Drift, Glide & Play Mode */
    P_LFO1_RATE,         /* 0..1 */
    P_LFO1_DEPTH,        /* 0..1 */
    P_LFO1_DEST,         /* 0..4 */
    P_LFO2_RATE,         /* 0..1 */
    P_LFO2_SHAPE,        /* 0..3 */
    P_GLIDE,             /* 0..1 */
    P_VOICE_MODE,        /* 0..7 (boc_vmode_t) */

    /* Tape / Cassette / VHS / Lo-Fi Machine */
    P_TAPE_AGE,          /* 0..1 (MASTER NOSTALGIA MACRO!) */
    P_TAPE_WOW,          /* 0..1 */
    P_TAPE_FLUTTER,      /* 0..1 */
    P_TAPE_SAT,          /* 0..1 */
    P_TAPE_TONE,         /* 0..1 (head bump & oxide HF warmth) */
    P_TAPE_DROPOUTS,     /* 0..1 */
    P_LOFI_DEGRADE,      /* 0..1 (Akai S1000 / VHS SRR + bit reduction) */
    P_TAPE_POST_REV,     /* 0 or 1 */

    /* Mod FX, Delay, Reverb */
    P_MODFX_MODE,        /* 0..2 (Chorus / Phaser / Ensemble) */
    P_CHORUS_MIX,        /* 0..1 (Mod FX mix) */
    P_DELAY_TIME,        /* 0..1 */
    P_DELAY_FEEDBACK,    /* 0..1 */
    P_DELAY_MIX,         /* 0..1 */
    P_DELAY_MODE,        /* 0..4 (Tape/BBD/Reverse/HalfSpd/Shimmer) */
    P_REVERB_SIZE,       /* 0..1 */
    P_REVERB_DAMP,       /* 0..1 */
    P_REVERB_MIX,        /* 0..1 */

    /* Atmosphere, Field Recordings & Drone */
    P_TEX_MODE,          /* 0..3 (Vinyl+Hiss / Rain / Shortwave / 16mm Proj) */
    P_TEX_VINYL_HISS,    /* 0..1 (atmosphere level) */
    P_DRONE_LEVEL,       /* 0..1 */
    P_DRONE_PITCH,       /* 0..1 */

    /* Arpeggiator & Dusty BoC Beat Companion */
    P_ARP_MODE,          /* 0..5 */
    P_ARP_BPM,           /* 50..160 BPM */
    P_ARP_SWING,         /* 0..1 */
    P_ARP_GATE,          /* 0..1 (step gate length) */
    P_BEAT_PAT,          /* 0..7 (boc_beat_pat_t) */
    P_BEAT_LEVEL,        /* 0..1 */
    P_BEAT_TONE,         /* 0..1 (dusty muffled <-> crunchy S1000 drums) */

    P_MASTER_VOL,        /* 0..1 */

    P_COUNT
} boc_param_id_t;

typedef struct {
    const char *name;
    const char *short_name; /* <= 5 chars for FM-1 LCD */
    float min_val;
    float max_val;
    float default_val;
    int   is_discrete;
} boc_param_meta_t;

typedef struct {
    const char *name;       /* <= 14 chars for FM-1 LCD */
    const char *era;        /* Bank/Album tag */
    float values[P_COUNT];
} boc_preset_t;

typedef struct {
    const char *title;
    const char *short_title;
    boc_param_id_t encoders[BOC_ENCODERS_PAGE];
} boc_ui_page_t;

extern const char             *g_boc_bank_names[BOC_NUM_BANKS];
extern const boc_param_meta_t  g_boc_param_meta[P_COUNT];
extern const boc_ui_page_t     g_boc_ui_pages[BOC_NUM_PAGES];
extern const boc_preset_t      g_boc_presets[BOC_NUM_PRESETS];

void boc_format_param_value(boc_param_id_t id, float val, char *buf, int buf_len);

#endif /* BOC_PARAMS_H */

#ifndef BOC_PARAMS_H
#define BOC_PARAMS_H

#include <stdint.h>

/*
 * Hexagon-78 ENCYCLOPEDIA — Ultimate Boards of Canada Polysynth for M-VAVE FM-1
 * Target Hardware: JieLi AC791N (pi32v2 r3 @ 360 MHz w/ FPU, 432 KiB SRAM, 568 KiB XIP Flash)
 *
 * Pure 100% Synthesizer + Tape/VHS/FX Architecture (beat engine removed for maximum synth depth):
 *   - 10x10 Dual-Layer Synth:
 *       Layer A (10): SAW, PULSE, TRI, SH-101 S+T, 2x SAW, SUPER-3, SYNC, WORN-EP, CS-70M BRASS, RING-MOD
 *       Layer B (10): WARM FM, MELLO FLUTE, 70s ORGAN, SOLINA STRINGS, GLASS BELL,
 *                     FORMANT CHOIR, NYLON GUITAR, S1000 BRASS, FELT TAPE PIANO, SCHOOL RECORDER
 *   - 4 Filter Topologies (LP24 Ladder, LP12 CS-70M, BP12 Radio, Dual LPF+HPF) + Pitch Sag + Backwards Swell
 *   - 6 Field-Recording Atmospheres (Vinyl+Hiss, Rain, Shortwave, 16mm Projector, Highlands Wind, VHS Hum) + VHS Drone
 *   - 5 Vintage Mod FX (Juno Chorus, Small Stone Phaser, Solina Ensemble, Tape Flanger, VB-2 Vibrato)
 *   - 6 Psychedelic Delays (Tape Echo, Dark BBD, Reverse Backmask, Half-Speed -1 Oct, Shimmer +1 Oct, Infinite Freeze)
 *   - Dark Vintage Hall Reverb + Master Cassette/VHS Tape Machine (Wow, Flutter, Azimuth, Dropouts, Sat, Oxide, AGE!)
 *   - 5 Vintage Playback Media EQs (FLAT, VHS, 16mm NFB, AM Radio, Ferric Cassette) + Stereo Width + Varispeed Tuning
 *   - Live Performance Tape Motor Brake (hold PLAY on FM-1 -> authentic reel-to-reel power-down slowdown!)
 *   - 128 Authentic Boards of Canada Presets across 8 Banks (stored in const XIP Flash = 0 bytes RAM!)
 */

#define BOC_SAMPLE_RATE     44100.0f
#define BOC_BLOCK_SIZE      128
#ifdef BOC_FREESTANDING
#define BOC_MAX_VOICES      6   /* 6 simultaneous voices on FM-1 AC791N -> smooth, zero xruns */
#else
#define BOC_MAX_VOICES      8
#endif
#define BOC_NUM_PAGES       20
#define BOC_ENCODERS_PAGE   4
#define BOC_NUM_BANKS       8
#define BOC_PRESETS_BANK    16
#define BOC_NUM_PRESETS     (BOC_NUM_BANKS * BOC_PRESETS_BANK) /* 128 Presets! */

/* Layer A: 10 Vintage Analog & Classic BoC Synth Waveforms */
typedef enum {
    BOC_WAVE_SAW = 0,     /* Warm SH-101 / CS-70M saw */
    BOC_WAVE_PULSE,       /* Variable PWM square/pulse */
    BOC_WAVE_TRI,         /* Rounded analog triangle */
    BOC_WAVE_SAW_TRI,     /* Classic SH-101 saw+tri+pulse blend */
    BOC_WAVE_DUAL_SAW,    /* Prophet-5 / CS-70M detuned dual saw */
    BOC_WAVE_SUPER3,      /* 3-osc detuned lush vintage unison stack */
    BOC_WAVE_SYNC,        /* Soft-edge analog hardsync */
    BOC_WAVE_WORN_EP,     /* Warm vintage Rhodes/Wurlitzer bark */
    BOC_WAVE_CS70_BRASS,  /* Yamaha CS-70M / CS-80 brassy saw + sub-pulse */
    BOC_WAVE_RING_MOD,    /* Eerie analog ring-mod spectral carrier (Geogaddi!) */
    BOC_WAVE_COUNT
} boc_wave_t;

/* Layer B: 10 Haunted Early-Digital / Acoustic / Tape / Vocal Engines */
typedef enum {
    BOC_BMODE_FM_WARM = 0,   /* 2-op DX7 / TX81Z warm FM */
    BOC_BMODE_MELLO_FLUTE,   /* NFB / Mellotron breathy wooden flute */
    BOC_BMODE_COMBO_ORGAN,   /* 1970s Farfisa / Acetone drawbar combo organ */
    BOC_BMODE_STRING_MACH,   /* Solina / VP-330 divide-down string ensemble */
    BOC_BMODE_GLASS_BELL,    /* Haunted crystalline inharmonic bell/pad */
    BOC_BMODE_VOCAL_CHOIR,   /* Dual-formant Mellotron Choir / 1969 Vocoder (OO-AA-EE-MM) */
    BOC_BMODE_NYLON_PLUCK,   /* Campfire Headphase warped nylon acoustic guitar */
    BOC_BMODE_S1000_BRASS,   /* Gritty 12-bit Akai S1000 / Mirage tape brass-horn */
    BOC_BMODE_FELT_PIANO,    /* Warped upright / honky-tonk muted felt tape piano */
    BOC_BMODE_RECORDER,      /* 1970s plastic school recorder / harmonium reed */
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
    BOC_LFO_DRIFT,
    BOC_LFO_SH,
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
    BOC_VMODE_CHORD_MAJ7,
    BOC_VMODE_CHORD_MIN9,
    BOC_VMODE_CHORD_SUS2,
    BOC_VMODE_CHORD_ADD9,
    BOC_VMODE_CHORD_MIN11,
    BOC_VMODE_DUO_5TH,
    BOC_VMODE_COUNT
} boc_vmode_t;

/* 5 Vintage Modulation FX Modes */
typedef enum {
    BOC_MODFX_CHORUS = 0,   /* Juno-60 BBD stereo chorus */
    BOC_MODFX_PHASER,       /* 4-stage Small Stone / Bi-Phase analog phaser */
    BOC_MODFX_ENSEMBLE,     /* Tri-phase Solina string ensemble */
    BOC_MODFX_FLANGER,      /* Vintage Tape / Electric Mistress flanger */
    BOC_MODFX_VIBRATO,      /* Boss VB-2 warped vinyl pitch vibrato */
    BOC_MODFX_COUNT
} boc_modfx_mode_t;

/* 6 Psychedelic Delay Modes */
typedef enum {
    BOC_DLY_TAPE = 0,       /* Warm saturated Roland Space Echo RE-201 */
    BOC_DLY_BBD,            /* Dark bucket-brigade analog delay */
    BOC_DLY_REVERSE,        /* Windowed crossfaded backmasking reverse delay */
    BOC_DLY_HALFSPEED,      /* Octave-down syrupy 0.5x tape loop */
    BOC_DLY_SHIMMER,        /* Stereo ping-pong +1 oct VHS shimmer */
    BOC_DLY_FREEZE,         /* Infinite ambient swirling tape cloud freeze! */
    BOC_DLY_COUNT
} boc_dly_mode_t;

/* 6 Field-Recording / Atmosphere Texture Modes */
typedef enum {
    BOC_TEX_VINYL_HISS = 0, /* Warm tape hiss + vinyl crackle + 50 Hz Scottish hum */
    BOC_TEX_RAIN_TAPE,      /* Soft lo-fi rain on cassette/windowpane */
    BOC_TEX_SHORTWAVE,      /* Numbers station / shortwave static + carrier drift */
    BOC_TEX_PROJECTOR,      /* 16mm NFB film projector 18fps flutter + optical hiss */
    BOC_TEX_WIND_SEA,       /* Scottish Highlands wind / distant sea wash */
    BOC_TEX_VHS_STATIC,     /* Late-night VHS tracking buzz + CRT 60Hz hum + hiss */
    BOC_TEX_COUNT
} boc_tex_mode_t;

/* 5 Vintage Playback Media EQ Profiles */
typedef enum {
    BOC_MEDIA_FLAT = 0,     /* Full warm vintage analog bandwidth */
    BOC_MEDIA_VHS,          /* VHS Hi-Fi / LP tape curve */
    BOC_MEDIA_NFB_16MM,     /* 1970s 16mm NFB documentary optical soundtrack */
    BOC_MEDIA_AM_RADIO,     /* Hollow narrow AM / transistor radio box */
    BOC_MEDIA_CASSETTE,     /* Type-I ferric cassette head bump & warm roll-off */
    BOC_MEDIA_COUNT
} boc_media_eq_t;

/* 6 Arpeggiator Modes */
typedef enum {
    BOC_ARP_OFF = 0,
    BOC_ARP_UP,
    BOC_ARP_DOWN,
    BOC_ARP_UPDOWN,
    BOC_ARP_RANDOM,
    BOC_ARP_BOC_BROKEN,
    BOC_ARP_COUNT
} boc_arp_mode_t;

/* Scale Quantizer Modes */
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
    /* Layer A: Vintage Analog (10 waves) */
    P_OSC_A_WAVE = 0,
    P_OSC_A_DETUNE,
    P_OSC_A_SUB,
    P_OSC_A_PWM,
    P_OSC_A_NOISE,
    P_OSC_A_OCTAVE,
    P_VOICE_DRIFT,
    P_PITCH_SAG,

    /* Layer B: Haunted Early-Digital / Acoustic / Vocal (10 modes) */
    P_OSC_B_MODE,
    P_OSC_B_RATIO,
    P_OSC_B_INDEX,
    P_OSC_B_FEEDBACK,
    P_OSC_B_BREATH,
    P_OSC_B_OCTAVE,
    P_LAYER_MIX,

    /* Multi-Mode Filter + Drive */
    P_FILT_TYPE,
    P_FILT_CUTOFF,
    P_FILT_RESO,
    P_FILT_ENV_AMT,
    P_FILT_DRIVE,
    P_FILT_HPF,
    P_FILT_KEYTRACK,
    P_VEL_TO_FILT,

    /* Envelopes (Amp + Filter) */
    P_AMP_ATTACK,
    P_AMP_DECAY,
    P_AMP_SUSTAIN,
    P_AMP_RELEASE,
    P_FILT_ATTACK,
    P_FILT_DECAY,
    P_FILT_RELEASE,

    /* Modulation, Drift, Glide & Play Mode */
    P_LFO1_RATE,
    P_LFO1_DEPTH,
    P_LFO1_DEST,
    P_LFO2_RATE,
    P_LFO2_SHAPE,
    P_GLIDE,
    P_VOICE_MODE,

    /* Tape / Cassette / VHS / Lo-Fi Machine */
    P_TAPE_AGE,
    P_TAPE_WOW,
    P_TAPE_FLUTTER,
    P_TAPE_SAT,
    P_TAPE_TONE,
    P_TAPE_DROPOUTS,
    P_LOFI_DEGRADE,
    P_TAPE_POST_REV,

    /* Mod FX, Delay, Reverb */
    P_MODFX_MODE,        /* 0..4 (Chorus / Phaser / Ensemble / Flanger / Vibrato) */
    P_CHORUS_MIX,        /* Mod FX mix */
    P_DELAY_TIME,
    P_DELAY_FEEDBACK,
    P_DELAY_MIX,
    P_DELAY_MODE,        /* 0..5 (Tape/BBD/Reverse/HalfSpd/Shimmer/Freeze) */
    P_REVERB_SIZE,
    P_REVERB_DAMP,
    P_REVERB_MIX,

    /* Atmosphere, Field Recordings & Drone */
    P_TEX_MODE,          /* 0..5 (Vinyl / Rain / Shortwave / 16mm / Wind / VHS) */
    P_TEX_VINYL_HISS,
    P_DRONE_LEVEL,
    P_DRONE_PITCH,

    /* Arpeggiator & BoC Vintage Media / Varispeed / Width (Page 10!) */
    P_ARP_MODE,
    P_ARP_BPM,
    P_ARP_SWING,
    P_MEDIA_EQ,          /* 0..4 (FLAT / VHS / 16mm NFB / AM Radio / Cassette) */
    P_STEREO_WIDTH,      /* 0..1 (0 = vintage 70s Mono film, 1 = wide stereo!) */
    P_VARISPEED_CENTS,   /* -50..+50 cents (classic BoC off-pitch cassette tuning!) */
    P_REV_SWELL,         /* 0..1 (backwards-tape slow-gear swell curve!) */

    P_SCALE,             /* 0..5 (Chromatic / Minor / Dorian / Mixolydian / Major / Pentatonic) */
    P_MASTER_VOL,

    P_COUNT
} boc_param_id_t;

typedef struct {
    const char *name;
    const char *short_name;
    float min_val;
    float max_val;
    float default_val;
    int   is_discrete;
} boc_param_meta_t;

typedef struct {
    const char *name;
    const char *era;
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

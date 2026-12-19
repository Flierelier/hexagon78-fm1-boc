#include "boc_params.h"
#include "boc_math.h"

const char *g_boc_bank_names[BOC_NUM_BANKS] = {
    "A: MHTRTC / HiScores",
    "B: Geogaddi / Occult",
    "C: Campfire / Sunlit",
    "D: Harvest / Archive"
};

const boc_param_meta_t g_boc_param_meta[P_COUNT] = {
    /* Layer A */
    [P_OSC_A_WAVE]     = {"OscA Wave",    "WAVE",  0.0f, 7.0f, 3.0f, 1},
    [P_OSC_A_DETUNE]   = {"OscA Detune",  "DTUN",  0.0f, 1.0f, 0.35f, 0},
    [P_OSC_A_SUB]      = {"Sub Level",    "SUB",   0.0f, 1.0f, 0.30f, 0},
    [P_OSC_A_PWM]      = {"PWM / Shape",  "PWM",   0.0f, 1.0f, 0.45f, 0},
    [P_OSC_A_NOISE]    = {"Pink Noise",   "NOIS",  0.0f, 1.0f, 0.08f, 0},
    [P_OSC_A_OCTAVE]   = {"OscA Octave",  "OCTA", -2.0f, 2.0f, 0.0f, 1},
    [P_VOICE_DRIFT]    = {"Voice Drift",  "DRFT",  0.0f, 1.0f, 0.45f, 0},
    [P_PITCH_SAG]      = {"Pitch Sag",    "SAG",   0.0f, 1.0f, 0.12f, 0},

    /* Layer B */
    [P_OSC_B_MODE]     = {"LayerB Mode",  "MODE",  0.0f, 7.0f, 1.0f, 1},
    [P_OSC_B_RATIO]    = {"Color/Vowel",  "COLR",  0.0f, 1.0f, 0.30f, 0},
    [P_OSC_B_INDEX]    = {"Harm/Index",   "INDX",  0.0f, 1.0f, 0.40f, 0},
    [P_OSC_B_FEEDBACK] = {"Fdbk/Grit",    "FDBK",  0.0f, 1.0f, 0.20f, 0},
    [P_OSC_B_BREATH]   = {"Air/Chiff",    "AIR",   0.0f, 1.0f, 0.35f, 0},
    [P_OSC_B_OCTAVE]   = {"OscB Octave",  "OCTB", -2.0f, 2.0f, 0.0f, 1},
    [P_LAYER_MIX]      = {"Layer A/B",    "LMIX",  0.0f, 1.0f, 0.35f, 0},

    /* Multi-Mode Filter */
    [P_FILT_TYPE]      = {"Filter Type",  "FTYP",  0.0f, 3.0f, 0.0f, 1},
    [P_FILT_CUTOFF]    = {"Filter Cut",   "CUT",   0.0f, 1.0f, 0.52f, 0},
    [P_FILT_RESO]      = {"Filter Reso",  "RESO",  0.0f, 1.0f, 0.25f, 0},
    [P_FILT_ENV_AMT]   = {"Filt EnvAmt",  "FENV", -1.0f, 1.0f, 0.25f, 0},
    [P_FILT_DRIVE]     = {"Filter Drive", "DRIV",  0.0f, 1.0f, 0.25f, 0},
    [P_FILT_HPF]       = {"HPF Cutoff",   "HPF",   0.0f, 1.0f, 0.08f, 0},
    [P_FILT_KEYTRACK]  = {"Keytrack",     "KTRK",  0.0f, 1.0f, 0.50f, 0},
    [P_VEL_TO_FILT]    = {"Vel->Filter",  "VELF",  0.0f, 1.0f, 0.35f, 0},

    /* Envelopes */
    [P_AMP_ATTACK]     = {"Amp Attack",   "A.AT",  0.0f, 1.0f, 0.28f, 0},
    [P_AMP_DECAY]      = {"Amp Decay",    "A.DC",  0.0f, 1.0f, 0.50f, 0},
    [P_AMP_SUSTAIN]    = {"Amp Sustain",  "A.SU",  0.0f, 1.0f, 0.78f, 0},
    [P_AMP_RELEASE]    = {"Amp Release",  "A.RL",  0.0f, 1.0f, 0.55f, 0},
    [P_FILT_ATTACK]    = {"Filt Attack",  "F.AT",  0.0f, 1.0f, 0.25f, 0},
    [P_FILT_DECAY]     = {"Filt Decay",   "F.DC",  0.0f, 1.0f, 0.48f, 0},
    [P_FILT_RELEASE]   = {"Filt Release", "F.RL",  0.0f, 1.0f, 0.50f, 0},

    /* Modulation & Play Mode */
    [P_LFO1_RATE]      = {"LFO1 Rate",    "L1RT",  0.0f, 1.0f, 0.22f, 0},
    [P_LFO1_DEPTH]     = {"LFO1 Depth",   "L1DP",  0.0f, 1.0f, 0.15f, 0},
    [P_LFO1_DEST]      = {"LFO1 Dest",    "L1DS",  0.0f, 4.0f, 1.0f, 1},
    [P_LFO2_RATE]      = {"LFO2 Rate",    "L2RT",  0.0f, 1.0f, 0.16f, 0},
    [P_LFO2_SHAPE]     = {"LFO2 Shape",   "L2SH",  0.0f, 3.0f, 2.0f, 1},
    [P_GLIDE]          = {"Glide/Porta",  "GLID",  0.0f, 1.0f, 0.08f, 0},
    [P_VOICE_MODE]     = {"Voice Mode",   "VMOD",  0.0f, 7.0f, 0.0f, 1},

    /* Tape / VHS / Lo-Fi */
    [P_TAPE_AGE]       = {"Tape AGE",     "AGE!",  0.0f, 1.0f, 0.38f, 0},
    [P_TAPE_WOW]       = {"Tape Wow",     "WOW",   0.0f, 1.0f, 0.30f, 0},
    [P_TAPE_FLUTTER]   = {"Tape Flutter", "FLUT",  0.0f, 1.0f, 0.22f, 0},
    [P_TAPE_SAT]       = {"Tape Saturat", "TSAT",  0.0f, 1.0f, 0.30f, 0},
    [P_TAPE_TONE]      = {"Oxide Warmth", "OXID",  0.0f, 1.0f, 0.35f, 0},
    [P_TAPE_DROPOUTS]  = {"Dropouts",     "DROP",  0.0f, 1.0f, 0.18f, 0},
    [P_LOFI_DEGRADE]   = {"S1000 Lo-Fi",  "LOFI",  0.0f, 1.0f, 0.12f, 0},
    [P_TAPE_POST_REV]  = {"Tape PostRev", "POST",  0.0f, 1.0f, 1.0f, 1},

    /* Mod FX, Delay, Reverb */
    [P_MODFX_MODE]     = {"Mod FX Type",  "MTYP",  0.0f, 2.0f, 0.0f, 1},
    [P_CHORUS_MIX]     = {"Mod FX Mix",   "MMIX",  0.0f, 1.0f, 0.32f, 0},
    [P_DELAY_TIME]     = {"Delay Time",   "DTIM",  0.0f, 1.0f, 0.52f, 0},
    [P_DELAY_FEEDBACK] = {"Delay Fdbk",   "DFBK",  0.0f, 1.0f, 0.42f, 0},
    [P_DELAY_MIX]      = {"Delay Mix",    "DMIX",  0.0f, 1.0f, 0.28f, 0},
    [P_DELAY_MODE]     = {"Delay Mode",   "DMOD",  0.0f, 4.0f, 0.0f, 1},
    [P_REVERB_SIZE]    = {"Reverb Size",  "RSIZ",  0.0f, 1.0f, 0.65f, 0},
    [P_REVERB_DAMP]    = {"Reverb Damp",  "RDMP",  0.0f, 1.0f, 0.55f, 0},
    [P_REVERB_MIX]     = {"Reverb Mix",   "RMIX",  0.0f, 1.0f, 0.40f, 0},

    /* Atmosphere & Drone */
    [P_TEX_MODE]       = {"Field Mode",   "FMOD",  0.0f, 3.0f, 0.0f, 1},
    [P_TEX_VINYL_HISS] = {"Field Level",  "FLVL",  0.0f, 1.0f, 0.25f, 0},
    [P_DRONE_LEVEL]    = {"VHS Drone",    "DRON",  0.0f, 1.0f, 0.12f, 0},
    [P_DRONE_PITCH]    = {"Drone Pitch",  "DPIT",  0.0f, 1.0f, 0.0f, 0},

    /* Arp & Dusty Beat Companion */
    [P_ARP_MODE]       = {"Arp Mode",     "ARP",   0.0f, 5.0f, 0.0f, 1},
    [P_ARP_BPM]        = {"Tempo BPM",    "BPM",  50.0f, 160.0f, 92.0f, 1},
    [P_ARP_SWING]      = {"Swing/Feel",   "SWNG",  0.0f, 1.0f, 0.35f, 0},
    [P_ARP_GATE]       = {"Arp Gate",     "GATE",  0.0f, 1.0f, 0.55f, 0},
    [P_BEAT_PAT]       = {"Dusty Beat",   "BEAT",  0.0f, 7.0f, 0.0f, 1},
    [P_BEAT_LEVEL]     = {"Beat Level",   "BLVL",  0.0f, 1.0f, 0.55f, 0},
    [P_BEAT_TONE]      = {"Beat Tone",    "BTON",  0.0f, 1.0f, 0.42f, 0},

    [P_MASTER_VOL]     = {"Master Vol",   "VOL",   0.0f, 1.0f, 0.80f, 0}
};

/* 10 Hardware Pages mapped to the M-VAVE FM-1's 7 rotary encoders */
const boc_ui_page_t g_boc_ui_pages[BOC_NUM_PAGES] = {
    {"PERFORMANCE", "PERF", {P_FILT_CUTOFF, P_FILT_RESO, P_LAYER_MIX, P_VOICE_DRIFT, P_TAPE_AGE, P_DELAY_MIX, P_REVERB_MIX}},
    {"OSC A ANALOG","OSCA", {P_OSC_A_WAVE, P_OSC_A_DETUNE, P_OSC_A_SUB, P_OSC_A_PWM, P_OSC_A_NOISE, P_OSC_A_OCTAVE, P_PITCH_SAG}},
    {"OSC B HAUNT", "OSCB", {P_OSC_B_MODE, P_OSC_B_RATIO, P_OSC_B_INDEX, P_OSC_B_FEEDBACK, P_OSC_B_BREATH, P_OSC_B_OCTAVE, P_LAYER_MIX}},
    {"MULTI FILTER","FILT", {P_FILT_TYPE, P_FILT_CUTOFF, P_FILT_RESO, P_FILT_ENV_AMT, P_FILT_DRIVE, P_FILT_HPF, P_FILT_KEYTRACK}},
    {"ENVELOPES",   "ENV",  {P_AMP_ATTACK, P_AMP_DECAY, P_AMP_SUSTAIN, P_AMP_RELEASE, P_FILT_ATTACK, P_FILT_DECAY, P_FILT_RELEASE}},
    {"MOD & PLAY",  "MOD",  {P_LFO1_RATE, P_LFO1_DEPTH, P_LFO1_DEST, P_LFO2_RATE, P_GLIDE, P_VOICE_MODE, P_VOICE_DRIFT}},
    {"TAPE / VHS",  "TAPE", {P_TAPE_AGE, P_TAPE_WOW, P_TAPE_FLUTTER, P_TAPE_SAT, P_TAPE_TONE, P_TAPE_DROPOUTS, P_LOFI_DEGRADE}},
    {"MOD / DLY / RV","FX", {P_MODFX_MODE, P_CHORUS_MIX, P_DELAY_MODE, P_DELAY_TIME, P_DELAY_FEEDBACK, P_REVERB_SIZE, P_REVERB_DAMP}},
    {"FIELD & DRONE","ATMO",{P_TEX_MODE, P_TEX_VINYL_HISS, P_DRONE_LEVEL, P_DRONE_PITCH, P_TAPE_POST_REV, P_VEL_TO_FILT, P_MASTER_VOL}},
    {"ARP & BEATS", "GROV", {P_ARP_MODE, P_ARP_BPM, P_ARP_SWING, P_BEAT_PAT, P_BEAT_LEVEL, P_BEAT_TONE, P_ARP_GATE}}
};

static void copy_str(char *dst, int dst_len, const char *src) {
    int i = 0;
    while (src[i] && i < dst_len - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

void boc_format_param_value(boc_param_id_t id, float val, char *buf, int buf_len) {
    static const char *waves[]  = {"SAW", "PLS", "TRI", "S+T", "2SW", "SP3", "SNC", "WEP"};
    static const char *bmodes[] = {"FM",  "FLT", "ORG", "STR", "BEL", "VOX", "GTR", "S1K"};
    static const char *ftypes[] = {"L24", "L12", "B12", "DUL"};
    static const char *dests[]  = {"PIT", "FLT", "PWM", "FMX", "TRM"};
    static const char *lfosh[]  = {"SIN", "TRI", "DRF", "S&H"};
    static const char *vmodes[] = {"PLY", "UNI", "MJ7", "MN9", "SU2", "AD9", "M11", "5TH"};
    static const char *mfx[]    = {"CHR", "PHS", "ENS"};
    static const char *dmodes[] = {"TAP", "BBD", "REV", "HLF", "SHM"};
    static const char *tmodes[] = {"VNL", "RAN", "SWR", "16M"};
    static const char *arps[]   = {"OFF", "UP",  "DN",  "U/D", "RND", "BOC"};
    static const char *beats[]  = {"OFF", "MHT", "ROY", "AQU", "GEO", "CMP", "HRV", "HRT"};

    int iv = (int)boc_floorf(val + (val >= 0.0f ? 0.5f : -0.5f));
    switch (id) {
        case P_OSC_A_WAVE:    copy_str(buf, buf_len, waves[iv < 0 ? 0 : (iv > 7 ? 7 : iv)]); break;
        case P_OSC_B_MODE:    copy_str(buf, buf_len, bmodes[iv < 0 ? 0 : (iv > 7 ? 7 : iv)]); break;
        case P_FILT_TYPE:     copy_str(buf, buf_len, ftypes[iv < 0 ? 0 : (iv > 3 ? 3 : iv)]); break;
        case P_LFO1_DEST:     copy_str(buf, buf_len, dests[iv < 0 ? 0 : (iv > 4 ? 4 : iv)]); break;
        case P_LFO2_SHAPE:    copy_str(buf, buf_len, lfosh[iv < 0 ? 0 : (iv > 3 ? 3 : iv)]); break;
        case P_VOICE_MODE:    copy_str(buf, buf_len, vmodes[iv < 0 ? 0 : (iv > 7 ? 7 : iv)]); break;
        case P_MODFX_MODE:    copy_str(buf, buf_len, mfx[iv < 0 ? 0 : (iv > 2 ? 2 : iv)]); break;
        case P_DELAY_MODE:    copy_str(buf, buf_len, dmodes[iv < 0 ? 0 : (iv > 4 ? 4 : iv)]); break;
        case P_TEX_MODE:      copy_str(buf, buf_len, tmodes[iv < 0 ? 0 : (iv > 3 ? 3 : iv)]); break;
        case P_ARP_MODE:      copy_str(buf, buf_len, arps[iv < 0 ? 0 : (iv > 5 ? 5 : iv)]); break;
        case P_BEAT_PAT:      copy_str(buf, buf_len, beats[iv < 0 ? 0 : (iv > 7 ? 7 : iv)]); break;
        case P_TAPE_POST_REV: copy_str(buf, buf_len, iv ? "PST" : "PRE"); break;
        case P_OSC_A_OCTAVE:
        case P_OSC_B_OCTAVE:  boc_fmt_int(buf, buf_len, iv, 1); break;
        case P_ARP_BPM:       boc_fmt_int(buf, buf_len, iv, 0); break;
        case P_FILT_ENV_AMT:  boc_fmt_int(buf, buf_len, (int)(val * 99.0f), 1); break;
        default: {
            int n = boc_fmt_int(buf, buf_len - 1, (int)(val * 100.0f + 0.5f), 0);
            if (n < buf_len - 1) { buf[n++] = '%'; buf[n] = '\0'; }
            break;
        }
    }
}

#define PRESET_BASE \
    [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.35f, [P_OSC_A_SUB] = 0.25f, \
    [P_OSC_A_PWM] = 0.45f, [P_OSC_A_NOISE] = 0.06f, [P_OSC_A_OCTAVE] = 0.0f, \
    [P_VOICE_DRIFT] = 0.45f, [P_PITCH_SAG] = 0.10f, \
    [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_OSC_B_RATIO] = 0.30f, [P_OSC_B_INDEX] = 0.35f, \
    [P_OSC_B_FEEDBACK] = 0.20f, [P_OSC_B_BREATH] = 0.35f, [P_OSC_B_OCTAVE] = 0.0f, [P_LAYER_MIX] = 0.35f, \
    [P_FILT_TYPE] = BOC_FILT_LP24, [P_FILT_CUTOFF] = 0.50f, [P_FILT_RESO] = 0.22f, \
    [P_FILT_ENV_AMT] = 0.20f, [P_FILT_DRIVE] = 0.25f, [P_FILT_HPF] = 0.08f, \
    [P_FILT_KEYTRACK] = 0.45f, [P_VEL_TO_FILT] = 0.30f, \
    [P_AMP_ATTACK] = 0.25f, [P_AMP_DECAY] = 0.55f, [P_AMP_SUSTAIN] = 0.80f, [P_AMP_RELEASE] = 0.55f, \
    [P_FILT_ATTACK] = 0.25f, [P_FILT_DECAY] = 0.50f, [P_FILT_RELEASE] = 0.50f, \
    [P_LFO1_RATE] = 0.20f, [P_LFO1_DEPTH] = 0.12f, [P_LFO1_DEST] = BOC_DEST_FILTER, \
    [P_LFO2_RATE] = 0.15f, [P_LFO2_SHAPE] = BOC_LFO_DRIFT, [P_GLIDE] = 0.05f, [P_VOICE_MODE] = BOC_VMODE_POLY8, \
    [P_TAPE_AGE] = 0.38f, [P_TAPE_WOW] = 0.32f, [P_TAPE_FLUTTER] = 0.24f, [P_TAPE_SAT] = 0.30f, \
    [P_TAPE_TONE] = 0.35f, [P_TAPE_DROPOUTS] = 0.16f, [P_LOFI_DEGRADE] = 0.10f, [P_TAPE_POST_REV] = 1.0f, \
    [P_MODFX_MODE] = BOC_MODFX_CHORUS, [P_CHORUS_MIX] = 0.30f, \
    [P_DELAY_TIME] = 0.50f, [P_DELAY_FEEDBACK] = 0.38f, [P_DELAY_MIX] = 0.26f, [P_DELAY_MODE] = BOC_DLY_TAPE, \
    [P_REVERB_SIZE] = 0.65f, [P_REVERB_DAMP] = 0.55f, [P_REVERB_MIX] = 0.38f, \
    [P_TEX_MODE] = BOC_TEX_VINYL_HISS, [P_TEX_VINYL_HISS] = 0.22f, [P_DRONE_LEVEL] = 0.10f, [P_DRONE_PITCH] = 0.0f, \
    [P_ARP_MODE] = BOC_ARP_OFF, [P_ARP_BPM] = 90.0f, [P_ARP_SWING] = 0.38f, [P_ARP_GATE] = 0.55f, \
    [P_BEAT_PAT] = BOC_BEAT_OFF, [P_BEAT_LEVEL] = 0.52f, [P_BEAT_TONE] = 0.40f, [P_MASTER_VOL] = 0.82f

/* ============================================================================
 * 64 AUTHENTIC BOARDS OF CANADA PRESETS (4 BANKS x 16) — STORED IN FLASH ROM!
 * ============================================================================ */
const boc_preset_t g_boc_presets[BOC_NUM_PRESETS] = {

    /* ================= BANK A (01–16): MHTRTC, HI SCORES & TWOISM ================= */

    /* A01 */ {"A01 Olson VHS", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.55f, [P_OSC_A_SUB] = 0.30f,
        [P_VOICE_DRIFT] = 0.68f, [P_PITCH_SAG] = 0.18f, [P_OSC_B_MODE] = BOC_BMODE_STRING_MACH, [P_LAYER_MIX] = 0.36f,
        [P_FILT_CUTOFF] = 0.42f, [P_FILT_RESO] = 0.18f, [P_FILT_DRIVE] = 0.30f,
        [P_AMP_ATTACK] = 0.52f, [P_AMP_SUSTAIN] = 0.88f, [P_AMP_RELEASE] = 0.72f, [P_FILT_ATTACK] = 0.55f,
        [P_TAPE_AGE] = 0.52f, [P_TAPE_WOW] = 0.55f, [P_TAPE_FLUTTER] = 0.35f, [P_TAPE_TONE] = 0.48f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.52f, [P_REVERB_SIZE] = 0.78f, [P_REVERB_MIX] = 0.52f,
        [P_TEX_VINYL_HISS] = 0.32f, [P_DRONE_LEVEL] = 0.14f }},

    /* A02 */ {"A02 Roygbiv SH", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.22f, [P_OSC_A_SUB] = 0.55f,
        [P_VOICE_DRIFT] = 0.48f, [P_PITCH_SAG] = 0.15f, [P_LAYER_MIX] = 0.08f,
        [P_FILT_CUTOFF] = 0.46f, [P_FILT_RESO] = 0.36f, [P_FILT_ENV_AMT] = 0.34f, [P_FILT_DRIVE] = 0.40f,
        [P_AMP_ATTACK] = 0.04f, [P_AMP_DECAY] = 0.42f, [P_AMP_SUSTAIN] = 0.75f, [P_AMP_RELEASE] = 0.28f,
        [P_FILT_ATTACK] = 0.03f, [P_FILT_DECAY] = 0.35f, [P_GLIDE] = 0.28f,
        [P_TAPE_AGE] = 0.36f, [P_TAPE_WOW] = 0.38f, [P_TAPE_SAT] = 0.42f, [P_DELAY_MIX] = 0.24f, [P_REVERB_MIX] = 0.25f }},

    /* A03 */ {"A03 Turquoise", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_OSC_A_DETUNE] = 0.35f, [P_VOICE_DRIFT] = 0.52f,
        [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_OSC_B_RATIO] = 0.22f, [P_OSC_B_INDEX] = 0.42f, [P_LAYER_MIX] = 0.58f,
        [P_FILT_TYPE] = BOC_FILT_LP12, [P_FILT_CUTOFF] = 0.56f, [P_AMP_ATTACK] = 0.38f, [P_AMP_RELEASE] = 0.75f,
        [P_CHORUS_MIX] = 0.45f, [P_DELAY_TIME] = 0.60f, [P_DELAY_MIX] = 0.34f,
        [P_REVERB_SIZE] = 0.85f, [P_REVERB_MIX] = 0.58f, [P_TAPE_AGE] = 0.42f, [P_DRONE_LEVEL] = 0.15f }},

    /* A04 */ {"A04 Aquarius Bs", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW, [P_OSC_A_DETUNE] = 0.32f, [P_OSC_A_SUB] = 0.75f, [P_OSC_A_OCTAVE] = -1.0f,
        [P_VOICE_DRIFT] = 0.35f, [P_LAYER_MIX] = 0.0f, [P_FILT_CUTOFF] = 0.26f, [P_FILT_RESO] = 0.48f,
        [P_FILT_ENV_AMT] = 0.58f, [P_FILT_DRIVE] = 0.52f, [P_AMP_ATTACK] = 0.01f, [P_AMP_DECAY] = 0.40f,
        [P_AMP_SUSTAIN] = 0.55f, [P_AMP_RELEASE] = 0.18f, [P_FILT_ATTACK] = 0.01f, [P_FILT_DECAY] = 0.28f,
        [P_GLIDE] = 0.24f, [P_VOICE_MODE] = BOC_VMODE_UNISON_MONO, [P_TAPE_AGE] = 0.28f, [P_TAPE_SAT] = 0.48f,
        [P_CHORUS_MIX] = 0.12f, [P_DELAY_MIX] = 0.12f, [P_REVERB_MIX] = 0.14f }},

    /* A05 */ {"A05 Eagle Mind", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.28f, [P_VOICE_DRIFT] = 0.55f,
        [P_OSC_B_MODE] = BOC_BMODE_S1000_BRASS, [P_OSC_B_FEEDBACK] = 0.45f, [P_LAYER_MIX] = 0.55f,
        [P_FILT_TYPE] = BOC_FILT_DUAL, [P_FILT_CUTOFF] = 0.44f, [P_FILT_HPF] = 0.22f, [P_FILT_RESO] = 0.32f,
        [P_TAPE_AGE] = 0.48f, [P_LOFI_DEGRADE] = 0.28f, [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.38f,
        [P_DELAY_MODE] = BOC_DLY_BBD, [P_DELAY_MIX] = 0.36f, [P_REVERB_MIX] = 0.45f }},

    /* A06 */ {"A06 Telephasic", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_NOISE] = 0.14f, [P_VOICE_DRIFT] = 0.62f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.32f, [P_OSC_B_BREATH] = 0.55f, [P_LAYER_MIX] = 0.68f,
        [P_FILT_TYPE] = BOC_FILT_BP12, [P_FILT_CUTOFF] = 0.55f, [P_FILT_RESO] = 0.35f,
        [P_AMP_ATTACK] = 0.12f, [P_AMP_DECAY] = 0.45f, [P_AMP_SUSTAIN] = 0.62f,
        [P_LOFI_DEGRADE] = 0.36f, [P_TAPE_AGE] = 0.55f, [P_DELAY_MIX] = 0.40f, [P_REVERB_MIX] = 0.44f }},

    /* A07 */ {"A07 Sixtyten", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE] = 0.44f, [P_OSC_A_SUB] = 0.45f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.18f, [P_LAYER_MIX] = 0.32f,
        [P_FILT_CUTOFF] = 0.36f, [P_FILT_RESO] = 0.38f, [P_FILT_ENV_AMT] = 0.38f, [P_FILT_DRIVE] = 0.48f,
        [P_TAPE_AGE] = 0.44f, [P_TAPE_SAT] = 0.52f, [P_LOFI_DEGRADE] = 0.22f, [P_REVERB_MIX] = 0.34f }},

    /* A08 */ {"A08 Kaini Arp", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.25f, [P_VOICE_DRIFT] = 0.48f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.34f, [P_OSC_B_INDEX] = 0.45f, [P_LAYER_MIX] = 0.42f,
        [P_FILT_CUTOFF] = 0.48f, [P_FILT_RESO] = 0.28f, [P_FILT_ENV_AMT] = 0.42f,
        [P_AMP_ATTACK] = 0.01f, [P_AMP_DECAY] = 0.34f, [P_AMP_SUSTAIN] = 0.15f, [P_AMP_RELEASE] = 0.32f,
        [P_FILT_ATTACK] = 0.01f, [P_FILT_DECAY] = 0.25f, [P_ARP_MODE] = BOC_ARP_BOC_BROKEN, [P_ARP_BPM] = 88.0f,
        [P_ARP_SWING] = 0.45f, [P_DELAY_TIME] = 0.46f, [P_DELAY_FEEDBACK] = 0.48f, [P_DELAY_MIX] = 0.42f }},

    /* A09 */ {"A09 Balloon Key", "HiScores", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_WORN_EP, [P_OSC_A_DETUNE] = 0.30f, [P_VOICE_DRIFT] = 0.54f, [P_PITCH_SAG] = 0.22f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.18f, [P_OSC_B_INDEX] = 0.38f, [P_LAYER_MIX] = 0.46f,
        [P_FILT_CUTOFF] = 0.56f, [P_AMP_ATTACK] = 0.03f, [P_AMP_DECAY] = 0.58f, [P_AMP_SUSTAIN] = 0.45f,
        [P_LFO1_RATE] = 0.18f, [P_LFO1_DEPTH] = 0.10f, [P_LFO1_DEST] = BOC_DEST_PITCH,
        [P_TAPE_AGE] = 0.46f, [P_LOFI_DEGRADE] = 0.25f, [P_DELAY_MIX] = 0.30f, [P_TEX_VINYL_HISS] = 0.34f }},

    /* A10 */ {"A10 Nlogax 96", "HiScores", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.34f, [P_OSC_A_SUB] = 0.50f,
        [P_LAYER_MIX] = 0.15f, [P_FILT_CUTOFF] = 0.42f, [P_FILT_RESO] = 0.42f, [P_FILT_ENV_AMT] = 0.48f,
        [P_AMP_ATTACK] = 0.02f, [P_AMP_DECAY] = 0.36f, [P_AMP_SUSTAIN] = 0.42f, [P_AMP_RELEASE] = 0.24f,
        [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.44f, [P_TAPE_AGE] = 0.34f, [P_LOFI_DEGRADE] = 0.22f }},

    /* A11 */ {"A11 Smokes Qty", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_OSC_A_DETUNE] = 0.42f, [P_VOICE_DRIFT] = 0.65f,
        [P_OSC_B_MODE] = BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO] = 0.25f, [P_LAYER_MIX] = 0.48f,
        [P_FILT_CUTOFF] = 0.40f, [P_AMP_ATTACK] = 0.45f, [P_AMP_RELEASE] = 0.68f,
        [P_TAPE_AGE] = 0.58f, [P_TAPE_WOW] = 0.54f, [P_TAPE_DROPOUTS] = 0.32f, [P_REVERB_MIX] = 0.54f }},

    /* A12 */ {"A12 Open Light", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.48f, [P_VOICE_DRIFT] = 0.55f,
        [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_LAYER_MIX] = 0.42f, [P_FILT_TYPE] = BOC_FILT_LP12,
        [P_FILT_CUTOFF] = 0.60f, [P_AMP_ATTACK] = 0.62f, [P_AMP_RELEASE] = 0.80f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.58f, [P_DELAY_MODE] = BOC_DLY_SHIMMER,
        [P_DELAY_MIX] = 0.36f, [P_REVERB_SIZE] = 0.88f, [P_REVERB_MIX] = 0.58f, [P_TAPE_AGE] = 0.36f }},

    /* A13 */ {"A13 Wildlife", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE] = 0.50f, [P_VOICE_DRIFT] = 0.72f, [P_PITCH_SAG] = 0.28f,
        [P_OSC_B_MODE] = BOC_BMODE_S1000_BRASS, [P_OSC_B_FEEDBACK] = 0.52f, [P_LAYER_MIX] = 0.58f,
        [P_FILT_CUTOFF] = 0.38f, [P_AMP_ATTACK] = 0.44f, [P_AMP_RELEASE] = 0.66f, [P_VOICE_MODE] = BOC_VMODE_CHORD_MAJ7,
        [P_TAPE_AGE] = 0.64f, [P_TAPE_WOW] = 0.62f, [P_TEX_MODE] = BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS] = 0.40f }},

    /* A14 */ {"A14 Pete Alone", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_SUB] = 0.45f, [P_VOICE_DRIFT] = 0.52f,
        [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_LAYER_MIX] = 0.38f, [P_FILT_CUTOFF] = 0.46f, [P_FILT_RESO] = 0.30f,
        [P_AMP_ATTACK] = 0.14f, [P_AMP_RELEASE] = 0.48f, [P_DELAY_MODE] = BOC_DLY_BBD, [P_DELAY_MIX] = 0.38f,
        [P_TAPE_AGE] = 0.46f, [P_BEAT_PAT] = BOC_BEAT_MHTRTC, [P_ARP_BPM] = 86.0f, [P_BEAT_LEVEL] = 0.46f }},

    /* A15 */ {"A15 Happy Cycl", "MHTRTC", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW, [P_OSC_A_DETUNE] = 0.38f, [P_VOICE_DRIFT] = 0.58f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.65f, [P_LAYER_MIX] = 0.42f,
        [P_FILT_CUTOFF] = 0.48f, [P_FILT_RESO] = 0.32f, [P_LFO1_RATE] = 0.28f, [P_LFO1_DEPTH] = 0.26f,
        [P_LFO1_DEST] = BOC_DEST_FILTER, [P_DELAY_TIME] = 0.44f, [P_DELAY_FEEDBACK] = 0.55f, [P_DELAY_MIX] = 0.40f,
        [P_TAPE_AGE] = 0.48f, [P_REVERB_MIX] = 0.50f }},

    /* A16 */ {"A16 Twoism Pad", "Twoism", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.62f, [P_OSC_A_NOISE] = 0.14f, [P_VOICE_DRIFT] = 0.74f,
        [P_OSC_B_MODE] = BOC_BMODE_STRING_MACH, [P_LAYER_MIX] = 0.45f, [P_FILT_CUTOFF] = 0.36f,
        [P_AMP_ATTACK] = 0.56f, [P_AMP_RELEASE] = 0.78f, [P_VOICE_MODE] = BOC_VMODE_CHORD_MIN11,
        [P_TAPE_AGE] = 0.68f, [P_TAPE_WOW] = 0.65f, [P_TAPE_TONE] = 0.62f, [P_REVERB_SIZE] = 0.82f, [P_REVERB_MIX] = 0.58f }},


    /* ================= BANK B (17–32): GEOGADDI & IN A BEAUTIFUL PLACE ================= */

    /* B01 */ {"B01 Music Math", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.62f, [P_OSC_A_NOISE] = 0.14f,
        [P_VOICE_DRIFT] = 0.85f, [P_PITCH_SAG] = 0.25f, [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.18f,
        [P_LAYER_MIX] = 0.28f, [P_FILT_CUTOFF] = 0.40f, [P_FILT_RESO] = 0.32f,
        [P_AMP_ATTACK] = 0.30f, [P_AMP_SUSTAIN] = 0.82f, [P_AMP_RELEASE] = 0.60f,
        [P_TAPE_AGE] = 0.62f, [P_TAPE_WOW] = 0.65f, [P_TAPE_FLUTTER] = 0.48f, [P_TAPE_DROPOUTS] = 0.38f,
        [P_LOFI_DEGRADE] = 0.32f, [P_DELAY_MIX] = 0.35f, [P_REVERB_MIX] = 0.48f, [P_DRONE_LEVEL] = 0.18f }},

    /* B02 */ {"B02 1969 Choir", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.30f, [P_VOICE_DRIFT] = 0.64f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.40f, [P_OSC_B_INDEX] = 0.58f,
        [P_OSC_B_BREATH] = 0.50f, [P_LAYER_MIX] = 0.78f, [P_FILT_CUTOFF] = 0.52f, [P_FILT_DRIVE] = 0.42f,
        [P_AMP_ATTACK] = 0.26f, [P_AMP_SUSTAIN] = 0.88f, [P_AMP_RELEASE] = 0.55f,
        [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.42f,
        [P_TAPE_AGE] = 0.60f, [P_TAPE_WOW] = 0.54f, [P_TAPE_DROPOUTS] = 0.35f, [P_REVERB_MIX] = 0.52f }},

    /* B03 */ {"B03 1969 Organ", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.28f, [P_VOICE_DRIFT] = 0.60f,
        [P_OSC_B_MODE] = BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO] = 0.42f, [P_OSC_B_INDEX] = 0.55f,
        [P_OSC_B_FEEDBACK] = 0.48f, [P_LAYER_MIX] = 0.80f, [P_FILT_CUTOFF] = 0.52f, [P_FILT_RESO] = 0.28f,
        [P_FILT_DRIVE] = 0.45f, [P_FILT_HPF] = 0.16f, [P_AMP_ATTACK] = 0.05f, [P_AMP_SUSTAIN] = 0.90f,
        [P_LFO1_RATE] = 0.48f, [P_LFO1_DEPTH] = 0.16f, [P_LFO1_DEST] = BOC_DEST_PITCH,
        [P_TAPE_AGE] = 0.58f, [P_TAPE_WOW] = 0.52f, [P_TAPE_FLUTTER] = 0.44f, [P_REVERB_MIX] = 0.44f }},

    /* B04 */ {"B04 Julie Candy", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.42f, [P_VOICE_DRIFT] = 0.72f, [P_PITCH_SAG] = 0.28f,
        [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_OSC_B_RATIO] = 0.45f, [P_OSC_B_BREATH] = 0.75f, [P_LAYER_MIX] = 0.65f,
        [P_FILT_CUTOFF] = 0.48f, [P_FILT_RESO] = 0.30f, [P_FILT_DRIVE] = 0.38f, [P_GLIDE] = 0.18f,
        [P_TAPE_AGE] = 0.64f, [P_TAPE_WOW] = 0.62f, [P_TAPE_FLUTTER] = 0.52f, [P_TAPE_DROPOUTS] = 0.55f,
        [P_DELAY_TIME] = 0.55f, [P_DELAY_FEEDBACK] = 0.48f, [P_DELAY_MIX] = 0.36f, [P_REVERB_MIX] = 0.50f }},

    /* B05 */ {"B05 Gyroscope", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SYNC, [P_OSC_A_PWM] = 0.40f, [P_VOICE_DRIFT] = 0.66f,
        [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_LAYER_MIX] = 0.44f, [P_FILT_TYPE] = BOC_FILT_BP12,
        [P_FILT_CUTOFF] = 0.48f, [P_FILT_RESO] = 0.42f, [P_AMP_ATTACK] = 0.16f, [P_AMP_RELEASE] = 0.52f,
        [P_TEX_MODE] = BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS] = 0.48f, [P_DRONE_LEVEL] = 0.24f,
        [P_BEAT_PAT] = BOC_BEAT_GEOGADDI, [P_ARP_BPM] = 104.0f, [P_BEAT_LEVEL] = 0.52f, [P_TAPE_AGE] = 0.56f }},

    /* B06 */ {"B06 Sunshine Rc", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE] = 0.46f, [P_VOICE_DRIFT] = 0.62f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.15f, [P_LAYER_MIX] = 0.58f,
        [P_FILT_CUTOFF] = 0.46f, [P_AMP_ATTACK] = 0.44f, [P_AMP_RELEASE] = 0.68f,
        [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.54f, [P_TAPE_AGE] = 0.56f, [P_REVERB_MIX] = 0.54f }},

    /* B07 */ {"B07 Dawn Half", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.32f, [P_VOICE_DRIFT] = 0.64f,
        [P_OSC_B_MODE] = BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO] = 0.50f, [P_LAYER_MIX] = 0.55f,
        [P_FILT_CUTOFF] = 0.45f, [P_FILT_RESO] = 0.25f, [P_AMP_ATTACK] = 0.24f, [P_AMP_RELEASE] = 0.62f,
        [P_DELAY_MODE] = BOC_DLY_HALFSPEED, [P_DELAY_TIME] = 0.65f, [P_DELAY_FEEDBACK] = 0.55f, [P_DELAY_MIX] = 0.58f,
        [P_REVERB_SIZE] = 0.80f, [P_REVERB_MIX] = 0.48f, [P_TAPE_AGE] = 0.54f, [P_TAPE_WOW] = 0.56f }},

    /* B08 */ {"B08 Backmask", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_VOICE_DRIFT] = 0.58f,
        [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_OSC_B_BREATH] = 0.55f, [P_LAYER_MIX] = 0.72f,
        [P_FILT_CUTOFF] = 0.55f, [P_AMP_ATTACK] = 0.18f, [P_AMP_RELEASE] = 0.55f,
        [P_DELAY_MODE] = BOC_DLY_REVERSE, [P_DELAY_TIME] = 0.62f, [P_DELAY_FEEDBACK] = 0.58f, [P_DELAY_MIX] = 0.62f,
        [P_REVERB_SIZE] = 0.78f, [P_REVERB_MIX] = 0.50f, [P_TAPE_AGE] = 0.55f, [P_DRONE_LEVEL] = 0.20f }},

    /* B09 */ {"B09 Horizon Rdr", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.42f, [P_OSC_A_SUB] = 0.15f,
        [P_VOICE_DRIFT] = 0.78f, [P_PITCH_SAG] = 0.30f, [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.10f,
        [P_OSC_B_INDEX] = 0.22f, [P_LAYER_MIX] = 0.30f, [P_FILT_CUTOFF] = 0.34f, [P_FILT_DRIVE] = 0.35f,
        [P_AMP_ATTACK] = 0.34f, [P_AMP_SUSTAIN] = 0.78f, [P_AMP_RELEASE] = 0.68f,
        [P_TAPE_AGE] = 0.70f, [P_TAPE_WOW] = 0.72f, [P_TAPE_FLUTTER] = 0.52f, [P_TAPE_TONE] = 0.65f,
        [P_TAPE_DROPOUTS] = 0.42f, [P_REVERB_SIZE] = 0.76f, [P_REVERB_MIX] = 0.52f, [P_TEX_VINYL_HISS] = 0.45f }},

    /* B10 */ {"B10 A Is To B", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_VOICE_DRIFT] = 0.70f, [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR,
        [P_OSC_B_RATIO] = 0.82f, [P_LAYER_MIX] = 0.70f, [P_FILT_TYPE] = BOC_FILT_BP12, [P_FILT_CUTOFF] = 0.44f,
        [P_DELAY_MODE] = BOC_DLY_REVERSE, [P_DELAY_TIME] = 0.48f, [P_DELAY_FEEDBACK] = 0.62f, [P_DELAY_MIX] = 0.58f,
        [P_TEX_MODE] = BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS] = 0.42f, [P_TAPE_AGE] = 0.66f }},

    /* B11 */ {"B11 Alpha Omega", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SYNC, [P_OSC_A_PWM] = 0.55f, [P_OSC_A_SUB] = 0.48f,
        [P_OSC_B_MODE] = BOC_BMODE_COMBO_ORGAN, [P_LAYER_MIX] = 0.40f, [P_FILT_CUTOFF] = 0.42f, [P_FILT_RESO] = 0.36f,
        [P_FILT_DRIVE] = 0.54f, [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.48f,
        [P_TAPE_AGE] = 0.52f, [P_DELAY_MODE] = BOC_DLY_BBD, [P_DELAY_MIX] = 0.34f }},

    /* B12 */ {"B12 Corsair Drn", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.68f, [P_OSC_A_SUB] = 0.45f,
        [P_VOICE_DRIFT] = 0.80f, [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_LAYER_MIX] = 0.44f,
        [P_FILT_CUTOFF] = 0.32f, [P_AMP_ATTACK] = 0.82f, [P_AMP_SUSTAIN] = 0.95f, [P_AMP_RELEASE] = 0.90f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.65f, [P_REVERB_SIZE] = 0.95f, [P_REVERB_MIX] = 0.72f,
        [P_TAPE_AGE] = 0.58f, [P_TAPE_WOW] = 0.58f, [P_DRONE_LEVEL] = 0.55f, [P_TEX_VINYL_HISS] = 0.38f }},

    /* B13 */ {"B13 Kid 4 Today", "Country", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_WORN_EP, [P_OSC_A_DETUNE] = 0.28f, [P_VOICE_DRIFT] = 0.48f,
        [P_OSC_B_MODE] = BOC_BMODE_STRING_MACH, [P_LAYER_MIX] = 0.38f, [P_FILT_CUTOFF] = 0.54f,
        [P_AMP_ATTACK] = 0.14f, [P_AMP_DECAY] = 0.60f, [P_AMP_SUSTAIN] = 0.62f, [P_AMP_RELEASE] = 0.58f,
        [P_CHORUS_MIX] = 0.44f, [P_DELAY_TIME] = 0.56f, [P_DELAY_MIX] = 0.34f, [P_REVERB_MIX] = 0.48f,
        [P_TAPE_AGE] = 0.44f, [P_TEX_MODE] = BOC_TEX_RAIN_TAPE, [P_TEX_VINYL_HISS] = 0.32f }},

    /* B14 */ {"B14 Amo Bishop", "Country", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.40f, [P_VOICE_DRIFT] = 0.58f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.24f, [P_LAYER_MIX] = 0.44f,
        [P_FILT_TYPE] = BOC_FILT_DUAL, [P_FILT_CUTOFF] = 0.46f, [P_FILT_HPF] = 0.20f,
        [P_ARP_MODE] = BOC_ARP_UPDOWN, [P_ARP_BPM] = 94.0f, [P_ARP_SWING] = 0.32f,
        [P_AMP_ATTACK] = 0.02f, [P_AMP_DECAY] = 0.36f, [P_AMP_SUSTAIN] = 0.22f,
        [P_DELAY_MIX] = 0.42f, [P_REVERB_MIX] = 0.46f, [P_TAPE_AGE] = 0.46f }},

    /* B15 */ {"B15 Beaut Place", "Country", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_OSC_A_DETUNE] = 0.42f, [P_VOICE_DRIFT] = 0.66f, [P_PITCH_SAG] = 0.22f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.22f, [P_OSC_B_BREATH] = 0.60f, [P_LAYER_MIX] = 0.56f,
        [P_FILT_CUTOFF] = 0.46f, [P_AMP_ATTACK] = 0.46f, [P_AMP_RELEASE] = 0.74f, [P_VOICE_MODE] = BOC_VMODE_CHORD_MAJ7,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.52f, [P_REVERB_SIZE] = 0.84f, [P_REVERB_MIX] = 0.58f,
        [P_TAPE_AGE] = 0.54f, [P_DRONE_LEVEL] = 0.20f }},

    /* B16 */ {"B16 Friendly St", "Geogaddi", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_WORN_EP, [P_VOICE_DRIFT] = 0.72f, [P_PITCH_SAG] = 0.35f,
        [P_OSC_B_MODE] = BOC_BMODE_NYLON_PLUCK, [P_OSC_B_INDEX] = 0.48f, [P_LAYER_MIX] = 0.62f,
        [P_FILT_CUTOFF] = 0.50f, [P_AMP_ATTACK] = 0.01f, [P_AMP_DECAY] = 0.48f, [P_AMP_SUSTAIN] = 0.20f,
        [P_TAPE_AGE] = 0.68f, [P_TAPE_WOW] = 0.64f, [P_TAPE_DROPOUTS] = 0.45f,
        [P_TEX_MODE] = BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS] = 0.46f, [P_REVERB_MIX] = 0.42f }},


    /* ================= BANK C (33–48): THE CAMPFIRE HEADPHASE & TRANS CANADA ================= */

    /* C01 */ {"C01 Dayvan Str", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.48f, [P_OSC_A_SUB] = 0.20f, [P_VOICE_DRIFT] = 0.50f,
        [P_OSC_B_MODE] = BOC_BMODE_STRING_MACH, [P_OSC_B_RATIO] = 0.55f, [P_OSC_B_BREATH] = 0.50f, [P_LAYER_MIX] = 0.62f,
        [P_FILT_TYPE] = BOC_FILT_LP12, [P_FILT_CUTOFF] = 0.54f, [P_FILT_HPF] = 0.14f,
        [P_AMP_ATTACK] = 0.58f, [P_AMP_SUSTAIN] = 0.90f, [P_AMP_RELEASE] = 0.68f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.72f, [P_TAPE_AGE] = 0.38f,
        [P_REVERB_SIZE] = 0.82f, [P_REVERB_MIX] = 0.55f }},

    /* C02 */ {"C02 Peacock Flt", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_OSC_A_DETUNE] = 0.15f, [P_VOICE_DRIFT] = 0.55f, [P_PITCH_SAG] = 0.24f,
        [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_OSC_B_RATIO] = 0.35f, [P_OSC_B_BREATH] = 0.65f, [P_LAYER_MIX] = 0.74f,
        [P_FILT_CUTOFF] = 0.58f, [P_FILT_HPF] = 0.18f, [P_AMP_ATTACK] = 0.32f, [P_AMP_RELEASE] = 0.50f,
        [P_TAPE_AGE] = 0.46f, [P_TAPE_WOW] = 0.48f, [P_DELAY_TIME] = 0.58f, [P_DELAY_FEEDBACK] = 0.46f,
        [P_DELAY_MIX] = 0.38f, [P_REVERB_SIZE] = 0.72f, [P_REVERB_MIX] = 0.45f, [P_TEX_VINYL_HISS] = 0.30f }},

    /* C03 */ {"C03 Chromakey", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_WORN_EP, [P_OSC_A_SUB] = 0.18f, [P_VOICE_DRIFT] = 0.42f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.28f, [P_OSC_B_INDEX] = 0.48f, [P_LAYER_MIX] = 0.62f,
        [P_FILT_CUTOFF] = 0.62f, [P_FILT_ENV_AMT] = 0.28f, [P_AMP_ATTACK] = 0.03f, [P_AMP_DECAY] = 0.62f,
        [P_AMP_SUSTAIN] = 0.38f, [P_AMP_RELEASE] = 0.52f, [P_DELAY_MODE] = BOC_DLY_BBD, [P_DELAY_TIME] = 0.54f,
        [P_DELAY_FEEDBACK] = 0.48f, [P_DELAY_MIX] = 0.36f, [P_TAPE_AGE] = 0.35f, [P_LOFI_DEGRADE] = 0.18f }},

    /* C04 */ {"C04 Satellite G", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_VOICE_DRIFT] = 0.48f, [P_PITCH_SAG] = 0.20f,
        [P_OSC_B_MODE] = BOC_BMODE_NYLON_PLUCK, [P_OSC_B_RATIO] = 0.44f, [P_OSC_B_INDEX] = 0.58f,
        [P_OSC_B_BREATH] = 0.52f, [P_LAYER_MIX] = 0.84f, [P_FILT_TYPE] = BOC_FILT_LP12, [P_FILT_CUTOFF] = 0.64f,
        [P_AMP_ATTACK] = 0.01f, [P_AMP_DECAY] = 0.58f, [P_AMP_SUSTAIN] = 0.22f, [P_AMP_RELEASE] = 0.56f,
        [P_CHORUS_MIX] = 0.46f, [P_DELAY_TIME] = 0.52f, [P_DELAY_MIX] = 0.36f, [P_REVERB_SIZE] = 0.76f,
        [P_REVERB_MIX] = 0.50f, [P_TAPE_AGE] = 0.40f }},

    /* C05 */ {"C05 Saturday Sn", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.32f, [P_VOICE_DRIFT] = 0.46f,
        [P_OSC_B_MODE] = BOC_BMODE_NYLON_PLUCK, [P_OSC_B_INDEX] = 0.42f, [P_LAYER_MIX] = 0.54f,
        [P_FILT_CUTOFF] = 0.56f, [P_AMP_ATTACK] = 0.02f, [P_AMP_DECAY] = 0.52f, [P_AMP_SUSTAIN] = 0.44f,
        [P_VOICE_MODE] = BOC_VMODE_CHORD_ADD9, [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.36f,
        [P_DELAY_MIX] = 0.34f, [P_REVERB_MIX] = 0.46f, [P_TAPE_AGE] = 0.36f }},

    /* C06 */ {"C06 84 Pontiac", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE] = 0.42f, [P_OSC_A_SUB] = 0.34f,
        [P_OSC_B_MODE] = BOC_BMODE_STRING_MACH, [P_LAYER_MIX] = 0.35f, [P_FILT_CUTOFF] = 0.52f, [P_FILT_RESO] = 0.26f,
        [P_AMP_ATTACK] = 0.20f, [P_AMP_RELEASE] = 0.55f, [P_MODFX_MODE] = BOC_MODFX_CHORUS, [P_CHORUS_MIX] = 0.52f,
        [P_TAPE_AGE] = 0.36f, [P_DELAY_MIX] = 0.30f, [P_REVERB_MIX] = 0.44f }},

    /* C07 */ {"C07 Oscar RedEy", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.26f, [P_OSC_A_SUB] = 0.48f,
        [P_OSC_B_MODE] = BOC_BMODE_S1000_BRASS, [P_LAYER_MIX] = 0.38f, [P_FILT_CUTOFF] = 0.44f, [P_FILT_RESO] = 0.38f,
        [P_FILT_DRIVE] = 0.48f, [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.55f,
        [P_TAPE_AGE] = 0.42f, [P_LOFI_DEGRADE] = 0.20f, [P_DELAY_MODE] = BOC_DLY_BBD, [P_DELAY_MIX] = 0.32f }},

    /* C08 */ {"C08 Slow Bird", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_OSC_A_DETUNE] = 0.45f, [P_VOICE_DRIFT] = 0.58f,
        [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_OSC_B_BREATH] = 0.55f, [P_LAYER_MIX] = 0.58f,
        [P_FILT_CUTOFF] = 0.44f, [P_AMP_ATTACK] = 0.52f, [P_AMP_RELEASE] = 0.78f,
        [P_DELAY_MODE] = BOC_DLY_HALFSPEED, [P_DELAY_TIME] = 0.60f, [P_DELAY_MIX] = 0.45f,
        [P_REVERB_SIZE] = 0.86f, [P_REVERB_MIX] = 0.58f, [P_TAPE_AGE] = 0.48f }},

    /* C09 */ {"C09 Compound Ey", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.58f, [P_VOICE_DRIFT] = 0.65f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.12f, [P_LAYER_MIX] = 0.48f,
        [P_FILT_TYPE] = BOC_FILT_LP12, [P_FILT_CUTOFF] = 0.40f, [P_AMP_ATTACK] = 0.68f, [P_AMP_RELEASE] = 0.86f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.62f, [P_REVERB_SIZE] = 0.90f, [P_REVERB_MIX] = 0.66f,
        [P_TAPE_AGE] = 0.52f, [P_DRONE_LEVEL] = 0.25f }},

    /* C10 */ {"C10 Farewell Fr", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.46f, [P_VOICE_DRIFT] = 0.64f,
        [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_OSC_B_RATIO] = 0.18f, [P_LAYER_MIX] = 0.42f,
        [P_FILT_CUTOFF] = 0.36f, [P_AMP_ATTACK] = 0.60f, [P_AMP_RELEASE] = 0.88f,
        [P_DELAY_MODE] = BOC_DLY_SHIMMER, [P_DELAY_MIX] = 0.38f, [P_REVERB_SIZE] = 0.92f, [P_REVERB_MIX] = 0.68f,
        [P_TAPE_AGE] = 0.58f, [P_TEX_VINYL_HISS] = 0.40f }},

    /* C11 */ {"C11 Left Side", "TransCan", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE] = 0.36f, [P_OSC_A_SUB] = 0.38f,
        [P_OSC_B_MODE] = BOC_BMODE_S1000_BRASS, [P_LAYER_MIX] = 0.40f, [P_FILT_CUTOFF] = 0.50f, [P_FILT_ENV_AMT] = 0.30f,
        [P_AMP_ATTACK] = 0.12f, [P_AMP_RELEASE] = 0.52f, [P_MODFX_MODE] = BOC_MODFX_CHORUS, [P_CHORUS_MIX] = 0.46f,
        [P_TAPE_AGE] = 0.36f, [P_BEAT_PAT] = BOC_BEAT_CAMPFIRE, [P_ARP_BPM] = 96.0f, [P_BEAT_LEVEL] = 0.45f }},

    /* C12 */ {"C12 Skyliner", "TransCan", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_WORN_EP, [P_VOICE_DRIFT] = 0.44f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.42f, [P_OSC_B_INDEX] = 0.52f, [P_LAYER_MIX] = 0.58f,
        [P_FILT_CUTOFF] = 0.58f, [P_AMP_ATTACK] = 0.02f, [P_AMP_DECAY] = 0.48f, [P_AMP_SUSTAIN] = 0.36f,
        [P_DELAY_MODE] = BOC_DLY_SHIMMER, [P_DELAY_TIME] = 0.48f, [P_DELAY_MIX] = 0.40f,
        [P_REVERB_MIX] = 0.50f, [P_TAPE_AGE] = 0.34f }},

    /* C13 */ {"C13 Macquarie", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.42f, [P_VOICE_DRIFT] = 0.52f,
        [P_OSC_B_MODE] = BOC_BMODE_NYLON_PLUCK, [P_LAYER_MIX] = 0.48f, [P_FILT_CUTOFF] = 0.54f,
        [P_VOICE_MODE] = BOC_VMODE_CHORD_SUS2, [P_AMP_ATTACK] = 0.16f, [P_AMP_RELEASE] = 0.62f,
        [P_CHORUS_MIX] = 0.52f, [P_DELAY_MIX] = 0.36f, [P_REVERB_SIZE] = 0.80f, [P_REVERB_MIX] = 0.52f }},

    /* C14 */ {"C14 Sherbet Hd", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.36f, [P_VOICE_DRIFT] = 0.56f,
        [P_OSC_B_MODE] = BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO] = 0.62f, [P_LAYER_MIX] = 0.50f,
        [P_FILT_CUTOFF] = 0.48f, [P_FILT_RESO] = 0.30f, [P_LFO1_RATE] = 0.35f, [P_LFO1_DEPTH] = 0.24f,
        [P_LFO1_DEST] = BOC_DEST_PWM, [P_MODFX_MODE] = BOC_MODFX_PHASER, [P_CHORUS_MIX] = 0.44f, [P_TAPE_AGE] = 0.44f }},

    /* C15 */ {"C15 Moment Clr", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_VOICE_DRIFT] = 0.46f, [P_PITCH_SAG] = 0.18f,
        [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_OSC_B_RATIO] = 0.12f, [P_OSC_B_INDEX] = 0.34f, [P_LAYER_MIX] = 0.65f,
        [P_FILT_TYPE] = BOC_FILT_LP12, [P_FILT_CUTOFF] = 0.66f, [P_AMP_ATTACK] = 0.08f, [P_AMP_DECAY] = 0.65f,
        [P_AMP_SUSTAIN] = 0.40f, [P_AMP_RELEASE] = 0.72f, [P_DELAY_MODE] = BOC_DLY_SHIMMER, [P_DELAY_MIX] = 0.44f,
        [P_REVERB_SIZE] = 0.86f, [P_REVERB_MIX] = 0.56f, [P_TAPE_AGE] = 0.32f }},

    /* C16 */ {"C16 Const Chrom", "Campfire", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_WORN_EP, [P_OSC_A_DETUNE] = 0.40f, [P_VOICE_DRIFT] = 0.60f,
        [P_OSC_B_MODE] = BOC_BMODE_NYLON_PLUCK, [P_OSC_B_BREATH] = 0.45f, [P_LAYER_MIX] = 0.55f,
        [P_ARP_MODE] = BOC_ARP_BOC_BROKEN, [P_ARP_BPM] = 84.0f, [P_ARP_SWING] = 0.48f, [P_ARP_GATE] = 0.48f,
        [P_AMP_ATTACK] = 0.01f, [P_AMP_DECAY] = 0.44f, [P_AMP_SUSTAIN] = 0.18f,
        [P_DELAY_TIME] = 0.52f, [P_DELAY_FEEDBACK] = 0.52f, [P_DELAY_MIX] = 0.44f, [P_TAPE_AGE] = 0.46f }},


    /* ================= BANK D (49–64): TOMORROW'S HARVEST, ARCHIVE & BEATS ================= */

    /* D01 */ {"D01 Reach Dead", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.45f, [P_OSC_A_SUB] = 0.40f,
        [P_OSC_A_NOISE] = 0.12f, [P_VOICE_DRIFT] = 0.42f, [P_OSC_B_MODE] = BOC_BMODE_S1000_BRASS, [P_LAYER_MIX] = 0.28f,
        [P_FILT_CUTOFF] = 0.36f, [P_FILT_RESO] = 0.34f, [P_FILT_ENV_AMT] = 0.46f, [P_FILT_DRIVE] = 0.55f,
        [P_AMP_ATTACK] = 0.18f, [P_AMP_SUSTAIN] = 0.84f, [P_AMP_RELEASE] = 0.58f, [P_FILT_ATTACK] = 0.32f,
        [P_TAPE_AGE] = 0.40f, [P_LOFI_DEGRADE] = 0.16f, [P_REVERB_SIZE] = 0.84f, [P_REVERB_MIX] = 0.52f, [P_DRONE_LEVEL] = 0.22f }},

    /* D02 */ {"D02 Cold Earth", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_DETUNE] = 0.38f, [P_OSC_A_PWM] = 0.25f, [P_VOICE_DRIFT] = 0.50f,
        [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_LAYER_MIX] = 0.20f, [P_FILT_TYPE] = BOC_FILT_DUAL,
        [P_FILT_CUTOFF] = 0.44f, [P_FILT_RESO] = 0.35f, [P_FILT_HPF] = 0.15f,
        [P_LFO1_RATE] = 0.26f, [P_LFO1_DEPTH] = 0.32f, [P_LFO1_DEST] = BOC_DEST_PWM, [P_LFO2_SHAPE] = BOC_LFO_SH,
        [P_AMP_ATTACK] = 0.42f, [P_AMP_RELEASE] = 0.65f, [P_DELAY_MODE] = BOC_DLY_BBD, [P_DELAY_FEEDBACK] = 0.52f,
        [P_DELAY_MIX] = 0.42f, [P_TAPE_AGE] = 0.44f, [P_REVERB_MIX] = 0.48f, [P_DRONE_LEVEL] = 0.24f }},

    /* D03 */ {"D03 Jacquard", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SYNC, [P_OSC_A_PWM] = 0.38f, [P_OSC_A_SUB] = 0.35f, [P_VOICE_DRIFT] = 0.60f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.65f, [P_OSC_B_INDEX] = 0.60f, [P_LAYER_MIX] = 0.45f,
        [P_FILT_CUTOFF] = 0.46f, [P_FILT_RESO] = 0.40f, [P_FILT_ENV_AMT] = 0.36f, [P_FILT_DRIVE] = 0.50f,
        [P_ARP_MODE] = BOC_ARP_UP, [P_ARP_BPM] = 112.0f, [P_ARP_SWING] = 0.18f,
        [P_AMP_ATTACK] = 0.01f, [P_AMP_DECAY] = 0.30f, [P_AMP_SUSTAIN] = 0.24f,
        [P_DELAY_MODE] = BOC_DLY_TAPE, [P_DELAY_MIX] = 0.38f, [P_TAPE_AGE] = 0.48f }},

    /* D04 */ {"D04 White Cycl", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_NOISE] = 0.18f, [P_VOICE_DRIFT] = 0.55f,
        [P_OSC_B_MODE] = BOC_BMODE_STRING_MACH, [P_LAYER_MIX] = 0.52f, [P_FILT_TYPE] = BOC_FILT_BP12,
        [P_FILT_CUTOFF] = 0.42f, [P_FILT_RESO] = 0.30f, [P_AMP_ATTACK] = 0.48f, [P_AMP_RELEASE] = 0.72f,
        [P_TEX_MODE] = BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS] = 0.36f, [P_REVERB_SIZE] = 0.88f, [P_REVERB_MIX] = 0.60f }},

    /* D05 */ {"D05 Sick Times", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW, [P_OSC_A_SUB] = 0.55f, [P_OSC_A_OCTAVE] = -1.0f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.08f, [P_LAYER_MIX] = 0.44f,
        [P_FILT_CUTOFF] = 0.34f, [P_FILT_RESO] = 0.38f, [P_FILT_DRIVE] = 0.52f,
        [P_TAPE_AGE] = 0.54f, [P_TAPE_WOW] = 0.58f, [P_REVERB_SIZE] = 0.80f, [P_REVERB_MIX] = 0.50f }},

    /* D06 */ {"D06 Palace Posy", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_PULSE, [P_OSC_A_PWM] = 0.22f, [P_OSC_A_SUB] = 0.45f,
        [P_OSC_B_MODE] = BOC_BMODE_S1000_BRASS, [P_LAYER_MIX] = 0.36f, [P_FILT_CUTOFF] = 0.48f, [P_FILT_RESO] = 0.36f,
        [P_FILT_ENV_AMT] = 0.48f, [P_AMP_ATTACK] = 0.01f, [P_AMP_DECAY] = 0.32f, [P_AMP_SUSTAIN] = 0.30f,
        [P_BEAT_PAT] = BOC_BEAT_HARVEST, [P_ARP_BPM] = 110.0f, [P_BEAT_LEVEL] = 0.50f, [P_TAPE_AGE] = 0.38f }},

    /* D07 */ {"D07 New Seeds", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.50f, [P_VOICE_DRIFT] = 0.48f,
        [P_OSC_B_MODE] = BOC_BMODE_FM_WARM, [P_OSC_B_RATIO] = 0.32f, [P_LAYER_MIX] = 0.42f,
        [P_FILT_CUTOFF] = 0.48f, [P_FILT_ENV_AMT] = 0.32f, [P_AMP_ATTACK] = 0.30f, [P_AMP_RELEASE] = 0.66f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.52f, [P_DELAY_MIX] = 0.34f, [P_REVERB_MIX] = 0.52f }},

    /* D08 */ {"D08 Come 2 Dust", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.54f, [P_VOICE_DRIFT] = 0.62f,
        [P_OSC_B_MODE] = BOC_BMODE_STRING_MACH, [P_LAYER_MIX] = 0.48f, [P_FILT_CUTOFF] = 0.38f, [P_FILT_DRIVE] = 0.42f,
        [P_VOICE_MODE] = BOC_VMODE_DUO_5TH, [P_AMP_ATTACK] = 0.40f, [P_AMP_RELEASE] = 0.72f,
        [P_TAPE_AGE] = 0.56f, [P_REVERB_SIZE] = 0.86f, [P_REVERB_MIX] = 0.58f, [P_DRONE_LEVEL] = 0.28f }},

    /* D09 */ {"D09 Sundown Pad", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_OSC_A_DETUNE] = 0.48f, [P_VOICE_DRIFT] = 0.68f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.92f, [P_LAYER_MIX] = 0.54f,
        [P_FILT_TYPE] = BOC_FILT_LP12, [P_FILT_CUTOFF] = 0.36f, [P_AMP_ATTACK] = 0.76f, [P_AMP_RELEASE] = 0.90f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.58f, [P_REVERB_SIZE] = 0.94f, [P_REVERB_MIX] = 0.70f,
        [P_TAPE_AGE] = 0.54f, [P_DRONE_LEVEL] = 0.30f }},

    /* D10 */ {"D10 Semena Mrtv", "Harvest", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE] = 0.70f, [P_OSC_A_SUB] = 0.50f, [P_VOICE_DRIFT] = 0.84f,
        [P_OSC_B_MODE] = BOC_BMODE_COMBO_ORGAN, [P_OSC_B_OCTAVE] = -1.0f, [P_LAYER_MIX] = 0.46f,
        [P_FILT_CUTOFF] = 0.26f, [P_FILT_RESO] = 0.28f, [P_AMP_ATTACK] = 0.70f, [P_AMP_RELEASE] = 0.88f,
        [P_DELAY_MODE] = BOC_DLY_HALFSPEED, [P_DELAY_MIX] = 0.55f, [P_REVERB_SIZE] = 0.92f, [P_REVERB_MIX] = 0.66f,
        [P_TAPE_AGE] = 0.72f, [P_DRONE_LEVEL] = 0.42f }},

    /* D11 */ {"D11 1978 Attic", "Archive", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE] = 0.58f, [P_OSC_A_NOISE] = 0.16f,
        [P_VOICE_DRIFT] = 0.88f, [P_PITCH_SAG] = 0.38f, [P_OSC_B_MODE] = BOC_BMODE_COMBO_ORGAN, [P_LAYER_MIX] = 0.40f,
        [P_FILT_CUTOFF] = 0.38f, [P_FILT_DRIVE] = 0.44f, [P_AMP_ATTACK] = 0.46f, [P_AMP_RELEASE] = 0.74f,
        [P_VOICE_MODE] = BOC_VMODE_CHORD_MIN9, [P_TAPE_AGE] = 0.86f, [P_TAPE_WOW] = 0.78f, [P_TAPE_FLUTTER] = 0.68f,
        [P_TAPE_SAT] = 0.62f, [P_TAPE_TONE] = 0.72f, [P_TAPE_DROPOUTS] = 0.65f, [P_LOFI_DEGRADE] = 0.42f,
        [P_REVERB_SIZE] = 0.80f, [P_REVERB_MIX] = 0.56f, [P_TEX_VINYL_HISS] = 0.60f, [P_DRONE_LEVEL] = 0.28f }},

    /* D12 */ {"D12 NFB 16mm", "Archive", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_VOICE_DRIFT] = 0.68f, [P_PITCH_SAG] = 0.30f,
        [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_OSC_B_BREATH] = 0.68f, [P_LAYER_MIX] = 0.60f,
        [P_FILT_TYPE] = BOC_FILT_BP12, [P_FILT_CUTOFF] = 0.52f, [P_FILT_RESO] = 0.22f,
        [P_VOICE_MODE] = BOC_VMODE_CHORD_MAJ7, [P_AMP_ATTACK] = 0.36f, [P_AMP_RELEASE] = 0.62f,
        [P_TEX_MODE] = BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS] = 0.58f,
        [P_TAPE_AGE] = 0.72f, [P_TAPE_WOW] = 0.66f, [P_TAPE_DROPOUTS] = 0.48f, [P_REVERB_MIX] = 0.48f }},

    /* D13 */ {"D13 Numbers SW", "Archive", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_TRI, [P_VOICE_DRIFT] = 0.76f,
        [P_OSC_B_MODE] = BOC_BMODE_GLASS_BELL, [P_OSC_B_RATIO] = 0.48f, [P_LAYER_MIX] = 0.70f,
        [P_FILT_TYPE] = BOC_FILT_BP12, [P_FILT_CUTOFF] = 0.48f, [P_FILT_RESO] = 0.45f,
        [P_DELAY_MODE] = BOC_DLY_REVERSE, [P_DELAY_TIME] = 0.58f, [P_DELAY_FEEDBACK] = 0.60f, [P_DELAY_MIX] = 0.55f,
        [P_TEX_MODE] = BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS] = 0.65f, [P_DRONE_LEVEL] = 0.36f, [P_TAPE_AGE] = 0.68f }},

    /* D14 */ {"D14 Rain Study", "Archive", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_WORN_EP, [P_OSC_A_DETUNE] = 0.34f, [P_VOICE_DRIFT] = 0.56f,
        [P_OSC_B_MODE] = BOC_BMODE_NYLON_PLUCK, [P_LAYER_MIX] = 0.46f, [P_FILT_TYPE] = BOC_FILT_LP12,
        [P_FILT_CUTOFF] = 0.52f, [P_AMP_ATTACK] = 0.08f, [P_AMP_DECAY] = 0.62f, [P_AMP_SUSTAIN] = 0.44f,
        [P_AMP_RELEASE] = 0.70f, [P_VOICE_MODE] = BOC_VMODE_CHORD_MIN11,
        [P_TEX_MODE] = BOC_TEX_RAIN_TAPE, [P_TEX_VINYL_HISS] = 0.62f, [P_REVERB_SIZE] = 0.84f, [P_REVERB_MIX] = 0.58f,
        [P_TAPE_AGE] = 0.52f }},

    /* D15 */ {"D15 Dusty Jam", "Groove", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.40f, [P_OSC_A_SUB] = 0.32f, [P_VOICE_DRIFT] = 0.56f,
        [P_OSC_B_MODE] = BOC_BMODE_S1000_BRASS, [P_LAYER_MIX] = 0.38f, [P_FILT_CUTOFF] = 0.46f,
        [P_VOICE_MODE] = BOC_VMODE_CHORD_MAJ7, [P_AMP_ATTACK] = 0.22f, [P_AMP_RELEASE] = 0.52f,
        [P_BEAT_PAT] = BOC_BEAT_ROYGBIV, [P_ARP_BPM] = 88.0f, [P_ARP_SWING] = 0.46f, [P_BEAT_LEVEL] = 0.58f,
        [P_BEAT_TONE] = 0.44f, [P_TAPE_AGE] = 0.48f, [P_LOFI_DEGRADE] = 0.20f, [P_REVERB_MIX] = 0.36f }},

    /* D16 */ {"D16 Inf VHS", "Archive", { PRESET_BASE,
        [P_OSC_A_WAVE] = BOC_WAVE_SUPER3, [P_OSC_A_DETUNE] = 0.64f, [P_VOICE_DRIFT] = 0.80f,
        [P_OSC_B_MODE] = BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO] = 0.35f, [P_LAYER_MIX] = 0.52f,
        [P_FILT_CUTOFF] = 0.38f, [P_AMP_ATTACK] = 0.85f, [P_AMP_SUSTAIN] = 0.96f, [P_AMP_RELEASE] = 0.94f,
        [P_MODFX_MODE] = BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX] = 0.68f,
        [P_DELAY_MODE] = BOC_DLY_SHIMMER, [P_DELAY_FEEDBACK] = 0.68f, [P_DELAY_MIX] = 0.52f,
        [P_REVERB_SIZE] = 0.96f, [P_REVERB_MIX] = 0.74f, [P_TAPE_AGE] = 0.68f, [P_DRONE_LEVEL] = 0.46f,
        [P_BEAT_PAT] = BOC_BEAT_HEARTBEAT, [P_ARP_BPM] = 74.0f, [P_BEAT_LEVEL] = 0.38f }}
};

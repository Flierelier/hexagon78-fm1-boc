#include "boc_params.h"
#include "boc_math.h"

const char *g_boc_bank_names[BOC_NUM_BANKS] = {
    "A: MHTRTC",
    "B: Geogaddi",
    "C: Campfire",
    "D: Harvest",
    "E: Early & EPs",
    "F: Analog Lab",
    "G: Tape Acoustic",
    "H: VHS & Drones"
};

const boc_param_meta_t g_boc_param_meta[P_COUNT] = {
    /* Layer A (10 waves) */
    [P_OSC_A_WAVE]      = {"OscA Wave",    "WAVE",  0.0f, 9.0f, 3.0f, 1},
    [P_OSC_A_DETUNE]    = {"OscA Detune",  "DTUN",  0.0f, 1.0f, 0.35f, 0},
    [P_OSC_A_SUB]       = {"Sub Level",    "SUB",   0.0f, 1.0f, 0.30f, 0},
    [P_OSC_A_PWM]       = {"PWM / Shape",  "PWM",   0.0f, 1.0f, 0.45f, 0},
    [P_OSC_A_NOISE]     = {"Pink Noise",   "NOIS",  0.0f, 1.0f, 0.08f, 0},
    [P_OSC_A_OCTAVE]    = {"OscA Octave",  "OCTA", -2.0f, 2.0f, 0.0f, 1},
    [P_VOICE_DRIFT]     = {"Voice Drift",  "DRFT",  0.0f, 1.0f, 0.45f, 0},
    [P_PITCH_SAG]       = {"Pitch Sag",    "SAG",   0.0f, 1.0f, 0.12f, 0},

    /* Layer B (10 haunted engines) */
    [P_OSC_B_MODE]      = {"LayerB Mode",  "MODE",  0.0f, 9.0f, 1.0f, 1},
    [P_OSC_B_RATIO]     = {"Color/Vowel",  "COLR",  0.0f, 1.0f, 0.30f, 0},
    [P_OSC_B_INDEX]     = {"Harm/Index",   "INDX",  0.0f, 1.0f, 0.40f, 0},
    [P_OSC_B_FEEDBACK]  = {"Fdbk/Grit",    "FDBK",  0.0f, 1.0f, 0.20f, 0},
    [P_OSC_B_BREATH]    = {"Air/Chiff",    "AIR",   0.0f, 1.0f, 0.35f, 0},
    [P_OSC_B_OCTAVE]    = {"OscB Octave",  "OCTB", -2.0f, 2.0f, 0.0f, 1},
    [P_LAYER_MIX]       = {"Layer A/B",    "LMIX",  0.0f, 1.0f, 0.35f, 0},

    /* Multi-Mode Filter */
    [P_FILT_TYPE]       = {"Filter Type",  "FTYP",  0.0f, 3.0f, 0.0f, 1},
    [P_FILT_CUTOFF]     = {"Filter Cut",   "CUT",   0.0f, 1.0f, 0.52f, 0},
    [P_FILT_RESO]       = {"Filter Reso",  "RESO",  0.0f, 1.0f, 0.25f, 0},
    [P_FILT_ENV_AMT]    = {"Filt EnvAmt",  "FENV", -1.0f, 1.0f, 0.25f, 0},
    [P_FILT_DRIVE]      = {"Filter Drive", "DRIV",  0.0f, 1.0f, 0.25f, 0},
    [P_FILT_HPF]        = {"HPF Cutoff",   "HPF",   0.0f, 1.0f, 0.08f, 0},
    [P_FILT_KEYTRACK]   = {"Keytrack",     "KTRK",  0.0f, 1.0f, 0.50f, 0},
    [P_VEL_TO_FILT]     = {"Vel->Filter",  "VELF",  0.0f, 1.0f, 0.35f, 0},

    /* Envelopes */
    [P_AMP_ATTACK]      = {"Amp Attack",   "A.AT",  0.0f, 1.0f, 0.28f, 0},
    [P_AMP_DECAY]       = {"Amp Decay",    "A.DC",  0.0f, 1.0f, 0.50f, 0},
    [P_AMP_SUSTAIN]     = {"Amp Sustain",  "A.SU",  0.0f, 1.0f, 0.78f, 0},
    [P_AMP_RELEASE]     = {"Amp Release",  "A.RL",  0.0f, 1.0f, 0.55f, 0},
    [P_FILT_ATTACK]     = {"Filt Attack",  "F.AT",  0.0f, 1.0f, 0.25f, 0},
    [P_FILT_DECAY]      = {"Filt Decay",   "F.DC",  0.0f, 1.0f, 0.48f, 0},
    [P_FILT_RELEASE]    = {"Filt Release", "F.RL",  0.0f, 1.0f, 0.50f, 0},

    /* Modulation & Play Mode */
    [P_LFO1_RATE]       = {"LFO1 Rate",    "L1RT",  0.0f, 1.0f, 0.22f, 0},
    [P_LFO1_DEPTH]      = {"LFO1 Depth",   "L1DP",  0.0f, 1.0f, 0.15f, 0},
    [P_LFO1_DEST]       = {"LFO1 Dest",    "L1DS",  0.0f, 4.0f, 1.0f, 1},
    [P_LFO2_RATE]       = {"LFO2 Rate",    "L2RT",  0.0f, 1.0f, 0.16f, 0},
    [P_LFO2_SHAPE]      = {"LFO2 Shape",   "L2SH",  0.0f, 3.0f, 2.0f, 1},
    [P_GLIDE]           = {"Glide/Porta",  "GLID",  0.0f, 1.0f, 0.08f, 0},
    [P_VOICE_MODE]      = {"Voice Mode",   "VMOD",  0.0f, 7.0f, 0.0f, 1},

    /* Tape / VHS / Lo-Fi */
    [P_TAPE_AGE]        = {"Tape AGE",     "AGE!",  0.0f, 1.0f, 0.38f, 0},
    [P_TAPE_WOW]        = {"Tape Wow",     "WOW",   0.0f, 1.0f, 0.30f, 0},
    [P_TAPE_FLUTTER]    = {"Tape Flutter", "FLUT",  0.0f, 1.0f, 0.22f, 0},
    [P_TAPE_SAT]        = {"Tape Saturat", "TSAT",  0.0f, 1.0f, 0.30f, 0},
    [P_TAPE_TONE]       = {"Oxide Warmth", "OXID",  0.0f, 1.0f, 0.35f, 0},
    [P_TAPE_DROPOUTS]   = {"Dropouts",     "DROP",  0.0f, 1.0f, 0.18f, 0},
    [P_LOFI_DEGRADE]    = {"S1000 Lo-Fi",  "LOFI",  0.0f, 1.0f, 0.12f, 0},
    [P_TAPE_POST_REV]   = {"Tape PostRev", "POST",  0.0f, 1.0f, 1.0f, 1},

    /* Mod FX, Delay, Reverb */
    [P_MODFX_MODE]      = {"Mod FX Type",  "MTYP",  0.0f, 4.0f, 0.0f, 1},
    [P_CHORUS_MIX]      = {"Mod FX Mix",   "MMIX",  0.0f, 1.0f, 0.32f, 0},
    [P_DELAY_TIME]      = {"Delay Time",   "DTIM",  0.0f, 1.0f, 0.52f, 0},
    [P_DELAY_FEEDBACK]  = {"Delay Fdbk",   "DFBK",  0.0f, 1.0f, 0.42f, 0},
    [P_DELAY_MIX]       = {"Delay Mix",    "DMIX",  0.0f, 1.0f, 0.28f, 0},
    [P_DELAY_MODE]      = {"Delay Mode",   "DMOD",  0.0f, 5.0f, 0.0f, 1},
    [P_REVERB_SIZE]     = {"Reverb Size",  "RSIZ",  0.0f, 1.0f, 0.65f, 0},
    [P_REVERB_DAMP]     = {"Reverb Damp",  "RDMP",  0.0f, 1.0f, 0.55f, 0},
    [P_REVERB_MIX]      = {"Reverb Mix",   "RMIX",  0.0f, 1.0f, 0.40f, 0},

    /* Atmosphere & Drone */
    [P_TEX_MODE]        = {"Field Mode",   "FMOD",  0.0f, 5.0f, 0.0f, 1},
    [P_TEX_VINYL_HISS]  = {"Field Level",  "FLVL",  0.0f, 1.0f, 0.25f, 0},
    [P_DRONE_LEVEL]     = {"VHS Drone",    "DRON",  0.0f, 1.0f, 0.12f, 0},
    [P_DRONE_PITCH]     = {"Drone Pitch",  "DPIT",  0.0f, 1.0f, 0.0f, 0},

    /* Arp + Vintage Media EQ + Width + Varispeed + Swell */
    [P_ARP_MODE]        = {"Arp Mode",     "ARP",   0.0f, 5.0f, 0.0f, 1},
    [P_ARP_BPM]         = {"Arp BPM",      "BPM",  50.0f, 160.0f, 90.0f, 1},
    [P_ARP_SWING]       = {"Arp Swing",    "SWNG",  0.0f, 1.0f, 0.38f, 0},
    [P_MEDIA_EQ]        = {"Media EQ",     "MDIA",  0.0f, 4.0f, 0.0f, 1},
    [P_STEREO_WIDTH]    = {"Stereo Width", "WIDE",  0.0f, 1.0f, 0.85f, 0},
    [P_VARISPEED_CENTS] = {"Varispeed",    "VARI", -50.0f, 50.0f, 0.0f, 1},
    [P_REV_SWELL]       = {"Rev Swell",    "SWEL",  0.0f, 1.0f, 0.0f, 0},

    [P_SCALE]           = {"Key Scale",    "SCAL",  0.0f, 5.0f, 0.0f, 1},
    [P_MASTER_VOL]      = {"Master Vol",   "VOL",   0.0f, 1.0f, 0.85f, 0}
};

/* 20 Crystal-Clear 4-Knob Pages matching physical FM-1 buttons (K1..K4 left-to-right!) */
const boc_ui_page_t g_boc_ui_pages[BOC_NUM_PAGES] = {
    /* HOME (0..1) */
    {"HOME 1/2: PERF",  "PERF", {P_FILT_CUTOFF, P_FILT_RESO,   P_TAPE_AGE,     P_REVERB_MIX}},
    {"HOME 2/2: MIX",   "MIX",  {P_LAYER_MIX,   P_VOICE_DRIFT, P_DELAY_MIX,    P_CHORUS_MIX}},
    /* EDIT (2..6) */
    {"EDIT 1/5: OSC A", "OSCA", {P_OSC_A_WAVE,  P_OSC_A_DETUNE,P_OSC_A_SUB,    P_OSC_A_PWM}},
    {"EDIT 2/5: OSC B", "OSCB", {P_OSC_B_MODE,  P_OSC_B_RATIO, P_OSC_B_INDEX,  P_LAYER_MIX}},
    {"EDIT 3/5: OSC +", "OSC+", {P_OSC_A_OCTAVE,P_OSC_B_OCTAVE,P_OSC_B_BREATH, P_OSC_B_FEEDBACK}},
    {"EDIT 4/5: FILT",  "FILT", {P_FILT_TYPE,   P_FILT_CUTOFF, P_FILT_RESO,    P_FILT_ENV_AMT}},
    {"EDIT 5/5: FILT+", "FLT+", {P_FILT_DRIVE,  P_FILT_HPF,    P_FILT_KEYTRACK,P_VEL_TO_FILT}},
    /* ENV (7..8) */
    {"ENV 1/2: AMP",    "AENV", {P_AMP_ATTACK,  P_AMP_DECAY,   P_AMP_SUSTAIN,  P_AMP_RELEASE}},
    {"ENV 2/2: FILT",   "FENV", {P_FILT_ATTACK, P_FILT_DECAY,  P_FILT_RELEASE, P_REV_SWELL}},
    /* LFO (9..10) */
    {"LFO 1/2: MOD",    "LFO",  {P_LFO1_RATE,   P_LFO1_DEPTH,  P_LFO1_DEST,    P_LFO2_RATE}},
    {"LFO 2/2: PITCH",  "PIT",  {P_GLIDE,       P_VOICE_DRIFT, P_PITCH_SAG,    P_VARISPEED_CENTS}},
    /* FX (11..15) */
    {"FX 1/5: TAPE",    "TAPE", {P_TAPE_AGE,    P_TAPE_WOW,    P_TAPE_FLUTTER, P_TAPE_SAT}},
    {"FX 2/5: TONE",    "TONE", {P_TAPE_TONE,   P_TAPE_DROPOUTS,P_LOFI_DEGRADE,P_TAPE_POST_REV}},
    {"FX 3/5: MOD+DL",  "MDLY", {P_MODFX_MODE,  P_CHORUS_MIX,  P_DELAY_MODE,   P_DELAY_MIX}},
    {"FX 4/5: SPACE",   "SPCE", {P_DELAY_TIME,  P_DELAY_FEEDBACK,P_REVERB_SIZE,P_REVERB_DAMP}},
    {"FX 5/5: MEDIA",   "MDIA", {P_MEDIA_EQ,    P_STEREO_WIDTH,P_REVERB_MIX,   P_VARISPEED_CENTS}},
    /* SCL (16) */
    {"SCL: SCALE",      "SCAL", {P_SCALE,       P_VOICE_MODE,  P_GLIDE,        P_VARISPEED_CENTS}},
    /* ARP (17) */
    {"ARP: ARPEGGIO",   "ARP",  {P_ARP_MODE,    P_ARP_BPM,     P_ARP_SWING,    P_VOICE_MODE}},
    /* GLO (18..19) */
    {"GLO 1/2: ATMO",   "ATMO", {P_TEX_MODE,    P_TEX_VINYL_HISS,P_DRONE_LEVEL,P_MASTER_VOL}},
    {"GLO 2/2: GLOB",   "GLOB", {P_DRONE_PITCH, P_OSC_A_NOISE, P_TAPE_POST_REV,P_MEDIA_EQ}}
};

static void copy_str(char *dst, int dst_len, const char *src) {
    int i = 0;
    while (src[i] && i < dst_len - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

/* Format ADSR time in <= 4 chars ("2ms", "65ms", "0.8s", "6.6s") for BIG 2x FM-1 LCD display! */
static void fmt_env_sec(float sec, char *buf, int buf_len) {
    if (sec < 0.0995f) {
        int ms = (int)(sec * 1000.0f + 0.5f);
        if (ms < 1) ms = 1;
        int n = boc_fmt_int(buf, buf_len - 2, ms, 0);
        if (n + 2 < buf_len) { buf[n++] = 'm'; buf[n++] = 's'; buf[n] = '\0'; }
    } else {
        int tenths = (int)(sec * 10.0f + 0.5f);
        int whole  = tenths / 10;
        int frac   = tenths % 10;
        int n = boc_fmt_int(buf, buf_len - 3, whole, 0);
        if (n + 3 < buf_len) {
            buf[n++] = '.';
            buf[n++] = (char)('0' + frac);
            buf[n++] = 's';
            buf[n] = '\0';
        }
    }
}

void boc_format_param_value(boc_param_id_t id, float val, char *buf, int buf_len) {
    static const char *waves[]  = {"SAW","PLS","TRI","S+T","2SW","SP3","SNC","WEP","C70","RMD"};
    static const char *bmodes[] = {"FM","FLT","ORG","STR","BEL","VOX","GTR","S1K","HPN","REC"};
    static const char *ftypes[] = {"L24","L12","B12","DUL"};
    static const char *dests[]  = {"PIT","FLT","PWM","FMX","TRM"};
    static const char *lfosh[]  = {"SIN","TRI","DRF","S&H"};
    static const char *vmodes[] = {"PLY","UNI","MJ7","MN9","SU2","AD9","M11","5TH"};
    static const char *mfx[]    = {"CHR","PHS","ENS","FLG","VBR"};
    static const char *dmodes[] = {"TAP","BBD","REV","HLF","SHM","FRZ"};
    static const char *tmodes[] = {"VNL","RAN","SWR","16M","WND","VHS"};
    static const char *media[]  = {"FLT","VHS","NFB","AM","CAS"};
    static const char *arps[]   = {"OFF","UP","DN","U/D","RND","BOC"};
    static const char *scales[] = {"CHR","MIN","DOR","MIX","MAJ","PNT"};

    int iv = (int)(val >= 0.0f ? (val + 0.5f) : (val - 0.5f));
    switch (id) {
        case P_OSC_A_WAVE:      copy_str(buf, buf_len, waves[iv < 0 ? 0 : (iv > 9 ? 9 : iv)]); break;
        case P_OSC_B_MODE:      copy_str(buf, buf_len, bmodes[iv < 0 ? 0 : (iv > 9 ? 9 : iv)]); break;
        case P_FILT_TYPE:       copy_str(buf, buf_len, ftypes[iv < 0 ? 0 : (iv > 3 ? 3 : iv)]); break;
        case P_LFO1_DEST:       copy_str(buf, buf_len, dests[iv < 0 ? 0 : (iv > 4 ? 4 : iv)]); break;
        case P_LFO2_SHAPE:      copy_str(buf, buf_len, lfosh[iv < 0 ? 0 : (iv > 3 ? 3 : iv)]); break;
        case P_VOICE_MODE:      copy_str(buf, buf_len, vmodes[iv < 0 ? 0 : (iv > 7 ? 7 : iv)]); break;
        case P_MODFX_MODE:      copy_str(buf, buf_len, mfx[iv < 0 ? 0 : (iv > 4 ? 4 : iv)]); break;
        case P_DELAY_MODE:      copy_str(buf, buf_len, dmodes[iv < 0 ? 0 : (iv > 5 ? 5 : iv)]); break;
        case P_TEX_MODE:        copy_str(buf, buf_len, tmodes[iv < 0 ? 0 : (iv > 5 ? 5 : iv)]); break;
        case P_MEDIA_EQ:        copy_str(buf, buf_len, media[iv < 0 ? 0 : (iv > 4 ? 4 : iv)]); break;
        case P_ARP_MODE:        copy_str(buf, buf_len, arps[iv < 0 ? 0 : (iv > 5 ? 5 : iv)]); break;
        case P_SCALE:           copy_str(buf, buf_len, scales[iv < 0 ? 0 : (iv > 5 ? 5 : iv)]); break;
        case P_TAPE_POST_REV:   copy_str(buf, buf_len, iv ? "PST" : "PRE"); break;
        case P_OSC_A_OCTAVE:
        case P_OSC_B_OCTAVE:
        case P_VARISPEED_CENTS: boc_fmt_int(buf, buf_len, iv, 1); break;
        case P_ARP_BPM:         boc_fmt_int(buf, buf_len, iv, 0); break;
        case P_FILT_ENV_AMT:    boc_fmt_int(buf, buf_len, (int)(val * 99.0f), 1); break;
        case P_AMP_ATTACK:
        case P_FILT_ATTACK: {
            float n = boc_clampf(val, 0.0f, 1.0f);
            fmt_env_sec(0.002f + 0.14f * n * n + 6.50f * n * n * n, buf, buf_len);
            break;
        }
        case P_AMP_DECAY:
        case P_FILT_DECAY: {
            float n = boc_clampf(val, 0.0f, 1.0f);
            fmt_env_sec(0.015f + 0.45f * n * n + 6.50f * n * n * n, buf, buf_len);
            break;
        }
        case P_AMP_RELEASE:
        case P_FILT_RELEASE: {
            float n = boc_clampf(val, 0.0f, 1.0f);
            fmt_env_sec(0.015f + 0.50f * n * n + 8.50f * n * n * n, buf, buf_len);
            break;
        }
        default: {
            int n = boc_fmt_int(buf, buf_len - 1, (int)(val * 100.0f + 0.5f), 0);
            if (n < buf_len - 1) { buf[n++] = '%'; buf[n] = '\0'; }
            break;
        }
    }
}

#define B_BASE \
    [P_OSC_A_WAVE] = BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE] = 0.35f, [P_OSC_A_SUB] = 0.25f, \
    [P_OSC_A_PWM] = 0.45f, [P_OSC_A_NOISE] = 0.0f, [P_OSC_A_OCTAVE] = 0.0f, \
    [P_VOICE_DRIFT] = 0.45f, [P_PITCH_SAG] = 0.12f, \
    [P_OSC_B_MODE] = BOC_BMODE_MELLO_FLUTE, [P_OSC_B_RATIO] = 0.30f, [P_OSC_B_INDEX] = 0.35f, \
    [P_OSC_B_FEEDBACK] = 0.20f, [P_OSC_B_BREATH] = 0.28f, [P_OSC_B_OCTAVE] = 0.0f, [P_LAYER_MIX] = 0.35f, \
    [P_FILT_TYPE] = BOC_FILT_LP24, [P_FILT_CUTOFF] = 0.50f, [P_FILT_RESO] = 0.22f, \
    [P_FILT_ENV_AMT] = 0.20f, [P_FILT_DRIVE] = 0.22f, [P_FILT_HPF] = 0.06f, \
    [P_FILT_KEYTRACK] = 0.45f, [P_VEL_TO_FILT] = 0.30f, \
    [P_AMP_ATTACK] = 0.25f, [P_AMP_DECAY] = 0.55f, [P_AMP_SUSTAIN] = 0.80f, [P_AMP_RELEASE] = 0.55f, \
    [P_FILT_ATTACK] = 0.25f, [P_FILT_DECAY] = 0.50f, [P_FILT_RELEASE] = 0.50f, \
    [P_LFO1_RATE] = 0.20f, [P_LFO1_DEPTH] = 0.12f, [P_LFO1_DEST] = BOC_DEST_FILTER, \
    [P_LFO2_RATE] = 0.15f, [P_LFO2_SHAPE] = BOC_LFO_DRIFT, [P_GLIDE] = 0.05f, [P_VOICE_MODE] = BOC_VMODE_POLY8, \
    [P_TAPE_AGE] = 0.35f, [P_TAPE_WOW] = 0.30f, [P_TAPE_FLUTTER] = 0.20f, [P_TAPE_SAT] = 0.24f, \
    [P_TAPE_TONE] = 0.32f, [P_TAPE_DROPOUTS] = 0.10f, [P_LOFI_DEGRADE] = 0.0f, [P_TAPE_POST_REV] = 1.0f, \
    [P_MODFX_MODE] = BOC_MODFX_CHORUS, [P_CHORUS_MIX] = 0.30f, \
    [P_DELAY_TIME] = 0.50f, [P_DELAY_FEEDBACK] = 0.38f, [P_DELAY_MIX] = 0.26f, [P_DELAY_MODE] = BOC_DLY_TAPE, \
    [P_REVERB_SIZE] = 0.65f, [P_REVERB_DAMP] = 0.55f, [P_REVERB_MIX] = 0.38f, \
    [P_TEX_MODE] = BOC_TEX_VINYL_HISS, [P_TEX_VINYL_HISS] = 0.0f, [P_DRONE_LEVEL] = 0.0f, [P_DRONE_PITCH] = 0.0f, \
    [P_ARP_MODE] = BOC_ARP_OFF, [P_ARP_BPM] = 90.0f, [P_ARP_SWING] = 0.38f, \
    [P_MEDIA_EQ] = BOC_MEDIA_FLAT, [P_STEREO_WIDTH] = 0.85f, [P_VARISPEED_CENTS] = 0.0f, [P_REV_SWELL] = 0.0f, \
    [P_SCALE] = 0.0f, [P_MASTER_VOL] = 0.85f

#define P(nm, er, ...) { nm, er, { B_BASE, __VA_ARGS__ } }

/* ====================================================================================
 * 128 AUTHENTIC BOARDS OF CANADA PRESETS (8 BANKS x 16) — 0 BYTES RAM (XIP FLASH ROM!)
 * ==================================================================================== */
const boc_preset_t g_boc_presets[BOC_NUM_PRESETS] = {

/* =================== BANK A (001–016): MUSIC HAS THE RIGHT TO CHILDREN =================== */
P("A01 Olson VHS", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.55f, [P_OSC_A_SUB]=0.30f, [P_VOICE_DRIFT]=0.68f, [P_PITCH_SAG]=0.18f,
    [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH, [P_LAYER_MIX]=0.36f, [P_FILT_CUTOFF]=0.42f, [P_FILT_DRIVE]=0.32f,
    [P_AMP_ATTACK]=0.52f, [P_AMP_SUSTAIN]=0.88f, [P_AMP_RELEASE]=0.74f, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.52f,
    [P_TAPE_AGE]=0.50f, [P_TAPE_WOW]=0.54f, [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_REVERB_SIZE]=0.78f, [P_REVERB_MIX]=0.54f),

P("A02 Roygbiv SH", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE]=0.22f, [P_OSC_A_SUB]=0.56f, [P_VOICE_DRIFT]=0.48f, [P_PITCH_SAG]=0.15f,
    [P_LAYER_MIX]=0.08f, [P_FILT_CUTOFF]=0.46f, [P_FILT_RESO]=0.36f, [P_FILT_ENV_AMT]=0.34f, [P_FILT_DRIVE]=0.42f,
    [P_AMP_ATTACK]=0.04f, [P_AMP_DECAY]=0.42f, [P_AMP_SUSTAIN]=0.76f, [P_AMP_RELEASE]=0.28f, [P_GLIDE]=0.28f,
    [P_TAPE_AGE]=0.38f, [P_TAPE_WOW]=0.38f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_DELAY_MIX]=0.24f, [P_REVERB_MIX]=0.26f),

P("A03 Turquoise", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_OSC_A_DETUNE]=0.36f, [P_VOICE_DRIFT]=0.52f,
    [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_OSC_B_RATIO]=0.22f, [P_OSC_B_INDEX]=0.44f, [P_LAYER_MIX]=0.58f,
    [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.56f, [P_AMP_ATTACK]=0.38f, [P_AMP_RELEASE]=0.76f,
    [P_CHORUS_MIX]=0.46f, [P_DELAY_TIME]=0.60f, [P_DELAY_MIX]=0.34f, [P_REVERB_SIZE]=0.85f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.42f),

P("A04 Aquarius Bs", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW, [P_OSC_A_DETUNE]=0.32f, [P_OSC_A_SUB]=0.76f, [P_OSC_A_OCTAVE]=-1.0f,
    [P_VOICE_DRIFT]=0.35f, [P_LAYER_MIX]=0.0f, [P_FILT_CUTOFF]=0.26f, [P_FILT_RESO]=0.48f, [P_FILT_ENV_AMT]=0.58f, [P_FILT_DRIVE]=0.52f,
    [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.40f, [P_AMP_SUSTAIN]=0.55f, [P_AMP_RELEASE]=0.18f, [P_FILT_ATTACK]=0.01f, [P_FILT_DECAY]=0.28f,
    [P_GLIDE]=0.24f, [P_VOICE_MODE]=BOC_VMODE_UNISON_MONO, [P_TAPE_AGE]=0.28f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_REVERB_MIX]=0.14f),

P("A05 Eagle Mind", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.28f, [P_VOICE_DRIFT]=0.55f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS,
    [P_OSC_B_FEEDBACK]=0.46f, [P_LAYER_MIX]=0.56f, [P_FILT_TYPE]=BOC_FILT_DUAL, [P_FILT_CUTOFF]=0.44f, [P_FILT_HPF]=0.22f,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.42f, [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.36f, [P_LOFI_DEGRADE]=0.28f, [P_TAPE_AGE]=0.48f),

P("A06 Telephasic", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_NOISE]=0.14f, [P_VOICE_DRIFT]=0.62f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.32f, [P_OSC_B_BREATH]=0.55f, [P_LAYER_MIX]=0.70f, [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.55f,
    [P_LOFI_DEGRADE]=0.36f, [P_TAPE_AGE]=0.55f, [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_DELAY_MIX]=0.40f, [P_REVERB_MIX]=0.44f),

P("A07 Sixtyten", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.44f, [P_OSC_A_SUB]=0.46f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM,
    [P_OSC_B_RATIO]=0.18f, [P_LAYER_MIX]=0.32f, [P_FILT_CUTOFF]=0.36f, [P_FILT_RESO]=0.38f, [P_FILT_ENV_AMT]=0.38f, [P_FILT_DRIVE]=0.48f,
    [P_TAPE_AGE]=0.44f, [P_TAPE_SAT]=0.54f, [P_LOFI_DEGRADE]=0.22f, [P_REVERB_MIX]=0.34f),

P("A08 Kaini Rec", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.56f, [P_PITCH_SAG]=0.24f, [P_OSC_B_MODE]=BOC_BMODE_RECORDER,
    [P_OSC_B_BREATH]=0.62f, [P_LAYER_MIX]=0.72f, [P_FILT_CUTOFF]=0.54f, [P_ARP_MODE]=BOC_ARP_BOC_BROKEN, [P_ARP_BPM]=88.0f,
    [P_AMP_ATTACK]=0.03f, [P_AMP_DECAY]=0.38f, [P_AMP_SUSTAIN]=0.22f, [P_MEDIA_EQ]=BOC_MEDIA_NFB_16MM, [P_DELAY_MIX]=0.42f, [P_TAPE_AGE]=0.48f),

P("A09 Wildlife", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.52f, [P_VOICE_DRIFT]=0.74f, [P_PITCH_SAG]=0.28f,
    [P_OSC_B_MODE]=BOC_BMODE_RECORDER, [P_LAYER_MIX]=0.54f, [P_FILT_CUTOFF]=0.38f, [P_AMP_ATTACK]=0.44f, [P_AMP_RELEASE]=0.66f,
    [P_VOICE_MODE]=BOC_VMODE_CHORD_MAJ7, [P_TEX_MODE]=BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS]=0.44f, [P_MEDIA_EQ]=BOC_MEDIA_NFB_16MM,
    [P_STEREO_WIDTH]=0.30f, [P_VARISPEED_CENTS]=-18.0f, [P_TAPE_AGE]=0.66f),

P("A10 Open Light", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.48f, [P_VOICE_DRIFT]=0.56f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL,
    [P_LAYER_MIX]=0.44f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.60f, [P_AMP_ATTACK]=0.62f, [P_AMP_RELEASE]=0.82f,
    [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.58f, [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_MIX]=0.38f,
    [P_REVERB_SIZE]=0.88f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.38f),

P("A11 Pete Alone", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_SUB]=0.44f, [P_VOICE_DRIFT]=0.54f, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE,
    [P_LAYER_MIX]=0.42f, [P_FILT_CUTOFF]=0.46f, [P_FILT_RESO]=0.30f, [P_MODFX_MODE]=BOC_MODFX_VIBRATO, [P_CHORUS_MIX]=0.28f,
    [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.38f, [P_TAPE_AGE]=0.48f),

P("A12 Happy Cycl", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW, [P_OSC_A_DETUNE]=0.38f, [P_VOICE_DRIFT]=0.58f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.65f, [P_LAYER_MIX]=0.44f, [P_FILT_CUTOFF]=0.48f, [P_LFO1_RATE]=0.28f, [P_LFO1_DEPTH]=0.26f,
    [P_DELAY_TIME]=0.44f, [P_DELAY_FEEDBACK]=0.55f, [P_DELAY_MIX]=0.40f, [P_TAPE_AGE]=0.48f, [P_REVERB_MIX]=0.50f),

P("A13 Rue Whirl", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.35f, [P_VOICE_DRIFT]=0.58f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN,
    [P_LAYER_MIX]=0.52f, [P_MODFX_MODE]=BOC_MODFX_FLANGER, [P_CHORUS_MIX]=0.44f, [P_DELAY_MODE]=BOC_DLY_TAPE, [P_DELAY_MIX]=0.36f,
    [P_TAPE_AGE]=0.52f, [P_LOFI_DEGRADE]=0.24f),

P("A14 Smokes Qty", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_OSC_A_DETUNE]=0.44f, [P_VOICE_DRIFT]=0.66f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO,
    [P_OSC_B_FEEDBACK]=0.55f, [P_LAYER_MIX]=0.56f, [P_FILT_CUTOFF]=0.42f, [P_AMP_ATTACK]=0.38f, [P_AMP_RELEASE]=0.70f,
    [P_TAPE_AGE]=0.60f, [P_TAPE_WOW]=0.56f, [P_TAPE_DROPOUTS]=0.34f, [P_REVERB_MIX]=0.54f),

P("A15 Important", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_VOICE_DRIFT]=0.72f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO]=0.20f,
    [P_LAYER_MIX]=0.52f, [P_FILT_CUTOFF]=0.38f, [P_AMP_ATTACK]=0.54f, [P_AMP_RELEASE]=0.78f, [P_MEDIA_EQ]=BOC_MEDIA_VHS,
    [P_TEX_MODE]=BOC_TEX_VHS_STATIC, [P_TEX_VINYL_HISS]=0.42f, [P_TAPE_AGE]=0.62f, [P_REVERB_SIZE]=0.82f, [P_REVERB_MIX]=0.56f),

P("A16 Bocuma Flt", "MHTRTC",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.58f, [P_PITCH_SAG]=0.26f, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE,
    [P_OSC_B_BREATH]=0.68f, [P_LAYER_MIX]=0.78f, [P_FILT_CUTOFF]=0.54f, [P_AMP_ATTACK]=0.28f, [P_AMP_RELEASE]=0.64f,
    [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_VARISPEED_CENTS]=-12.0f, [P_DELAY_MIX]=0.36f, [P_REVERB_MIX]=0.52f, [P_TAPE_AGE]=0.50f),


/* =================== BANK B (017–032): GEOGADDI & OCCULT =================== */
P("B01 Music Math", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE]=0.62f, [P_OSC_A_NOISE]=0.14f, [P_VOICE_DRIFT]=0.86f, [P_PITCH_SAG]=0.26f,
    [P_OSC_B_MODE]=BOC_BMODE_FM_WARM, [P_OSC_B_RATIO]=0.18f, [P_LAYER_MIX]=0.28f, [P_FILT_CUTOFF]=0.40f, [P_FILT_RESO]=0.32f,
    [P_AMP_ATTACK]=0.30f, [P_AMP_RELEASE]=0.62f, [P_TAPE_AGE]=0.64f, [P_TAPE_WOW]=0.66f, [P_TAPE_DROPOUTS]=0.40f,
    [P_LOFI_DEGRADE]=0.32f, [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_DELAY_MIX]=0.35f, [P_REVERB_MIX]=0.48f),

P("B02 1969 Choir", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.30f, [P_VOICE_DRIFT]=0.64f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.40f, [P_OSC_B_INDEX]=0.58f, [P_OSC_B_BREATH]=0.52f, [P_LAYER_MIX]=0.78f, [P_FILT_CUTOFF]=0.52f,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.44f, [P_TAPE_AGE]=0.60f, [P_TAPE_WOW]=0.54f, [P_REVERB_MIX]=0.52f),

P("B03 1969 Organ", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_VOICE_DRIFT]=0.60f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO]=0.42f,
    [P_OSC_B_INDEX]=0.55f, [P_OSC_B_FEEDBACK]=0.50f, [P_LAYER_MIX]=0.82f, [P_FILT_CUTOFF]=0.52f, [P_FILT_DRIVE]=0.46f,
    [P_AMP_ATTACK]=0.05f, [P_LFO1_RATE]=0.48f, [P_LFO1_DEPTH]=0.16f, [P_LFO1_DEST]=BOC_DEST_PITCH,
    [P_TAPE_AGE]=0.58f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_REVERB_MIX]=0.44f),

P("B04 Julie Candy", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_VOICE_DRIFT]=0.72f, [P_PITCH_SAG]=0.28f, [P_OSC_B_MODE]=BOC_BMODE_RECORDER,
    [P_OSC_B_BREATH]=0.75f, [P_LAYER_MIX]=0.68f, [P_FILT_CUTOFF]=0.48f, [P_GLIDE]=0.18f,
    [P_TAPE_AGE]=0.66f, [P_TAPE_WOW]=0.62f, [P_TAPE_DROPOUTS]=0.56f, [P_DELAY_MIX]=0.38f, [P_REVERB_MIX]=0.50f),

P("B05 Gyroscope", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_RING_MOD, [P_OSC_A_PWM]=0.36f, [P_VOICE_DRIFT]=0.68f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL,
    [P_LAYER_MIX]=0.46f, [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.48f, [P_FILT_RESO]=0.42f,
    [P_TEX_MODE]=BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS]=0.50f, [P_DRONE_LEVEL]=0.26f, [P_MEDIA_EQ]=BOC_MEDIA_AM_RADIO, [P_TAPE_AGE]=0.58f),

P("B06 Sunshine Rc", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE]=0.48f, [P_VOICE_DRIFT]=0.64f, [P_OSC_B_MODE]=BOC_BMODE_RECORDER,
    [P_LAYER_MIX]=0.58f, [P_FILT_CUTOFF]=0.46f, [P_AMP_ATTACK]=0.44f, [P_AMP_RELEASE]=0.68f,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.56f, [P_TAPE_AGE]=0.56f, [P_REVERB_MIX]=0.54f),

P("B07 Dawn Half", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_VOICE_DRIFT]=0.64f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_LAYER_MIX]=0.55f,
    [P_FILT_CUTOFF]=0.45f, [P_AMP_ATTACK]=0.24f, [P_AMP_RELEASE]=0.64f, [P_DELAY_MODE]=BOC_DLY_HALFSPEED,
    [P_DELAY_TIME]=0.65f, [P_DELAY_FEEDBACK]=0.56f, [P_DELAY_MIX]=0.60f, [P_REVERB_SIZE]=0.80f, [P_REVERB_MIX]=0.48f, [P_TAPE_AGE]=0.56f),

P("B08 Backmask", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.58f, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE, [P_OSC_B_BREATH]=0.56f,
    [P_LAYER_MIX]=0.74f, [P_FILT_CUTOFF]=0.55f, [P_REV_SWELL]=0.45f, [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_TIME]=0.62f,
    [P_DELAY_FEEDBACK]=0.58f, [P_DELAY_MIX]=0.64f, [P_REVERB_SIZE]=0.78f, [P_REVERB_MIX]=0.52f, [P_TAPE_AGE]=0.56f),

P("B09 Horizon Rdr", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.44f, [P_VOICE_DRIFT]=0.80f, [P_PITCH_SAG]=0.30f,
    [P_OSC_B_MODE]=BOC_BMODE_FM_WARM, [P_OSC_B_RATIO]=0.10f, [P_LAYER_MIX]=0.32f, [P_FILT_CUTOFF]=0.34f, [P_AMP_ATTACK]=0.34f,
    [P_AMP_RELEASE]=0.70f, [P_TAPE_AGE]=0.72f, [P_TAPE_WOW]=0.74f, [P_TAPE_DROPOUTS]=0.44f, [P_MEDIA_EQ]=BOC_MEDIA_VHS,
    [P_STEREO_WIDTH]=0.35f, [P_VARISPEED_CENTS]=-24.0f, [P_REVERB_MIX]=0.54f),

P("B10 A Is To B", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_RING_MOD, [P_OSC_A_PWM]=0.22f, [P_VOICE_DRIFT]=0.72f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.82f, [P_LAYER_MIX]=0.66f, [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.44f,
    [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_FEEDBACK]=0.62f, [P_DELAY_MIX]=0.58f, [P_TEX_MODE]=BOC_TEX_SHORTWAVE, [P_TAPE_AGE]=0.66f),

P("B11 Alpha Omega", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_SYNC, [P_OSC_A_PWM]=0.55f, [P_OSC_A_SUB]=0.48f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN,
    [P_LAYER_MIX]=0.42f, [P_FILT_CUTOFF]=0.42f, [P_FILT_RESO]=0.36f, [P_FILT_DRIVE]=0.54f,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.48f, [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.36f, [P_TAPE_AGE]=0.52f),

P("B12 Corsair Drn", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.68f, [P_OSC_A_SUB]=0.45f, [P_VOICE_DRIFT]=0.80f,
    [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_LAYER_MIX]=0.44f, [P_FILT_CUTOFF]=0.32f, [P_AMP_ATTACK]=0.82f, [P_AMP_RELEASE]=0.92f,
    [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.66f, [P_DELAY_MODE]=BOC_DLY_FREEZE, [P_DELAY_MIX]=0.45f,
    [P_REVERB_SIZE]=0.95f, [P_REVERB_MIX]=0.74f, [P_DRONE_LEVEL]=0.52f, [P_TAPE_AGE]=0.58f),

P("B13 Friendly St", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_VOICE_DRIFT]=0.74f, [P_PITCH_SAG]=0.35f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO,
    [P_OSC_B_FEEDBACK]=0.68f, [P_LAYER_MIX]=0.72f, [P_FILT_CUTOFF]=0.48f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.48f,
    [P_AMP_SUSTAIN]=0.22f, [P_TEX_MODE]=BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS]=0.46f, [P_MEDIA_EQ]=BOC_MEDIA_NFB_16MM,
    [P_STEREO_WIDTH]=0.25f, [P_TAPE_AGE]=0.68f),

P("B14 Redpoint", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.52f, [P_VOICE_DRIFT]=0.66f, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH,
    [P_LAYER_MIX]=0.48f, [P_FILT_CUTOFF]=0.40f, [P_MODFX_MODE]=BOC_MODFX_FLANGER, [P_CHORUS_MIX]=0.48f,
    [P_TEX_MODE]=BOC_TEX_WIND_SEA, [P_TEX_VINYL_HISS]=0.40f, [P_REVERB_SIZE]=0.84f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.54f),

P("B15 Dandelion", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.68f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO]=0.22f,
    [P_LAYER_MIX]=0.78f, [P_REV_SWELL]=0.70f, [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_MIX]=0.56f,
    [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_STEREO_WIDTH]=0.30f, [P_TAPE_AGE]=0.64f, [P_REVERB_MIX]=0.54f),

P("B16 Feel Sky", "Geogaddi",
    [P_OSC_A_WAVE]=BOC_WAVE_RING_MOD, [P_OSC_A_PWM]=0.48f, [P_VOICE_DRIFT]=0.76f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.08f, [P_LAYER_MIX]=0.58f, [P_FILT_CUTOFF]=0.34f, [P_DELAY_MODE]=BOC_DLY_HALFSPEED, [P_DELAY_MIX]=0.52f,
    [P_TEX_MODE]=BOC_TEX_WIND_SEA, [P_TEX_VINYL_HISS]=0.44f, [P_REVERB_SIZE]=0.90f, [P_REVERB_MIX]=0.64f, [P_TAPE_AGE]=0.64f),


/* =================== BANK C (033–048): THE CAMPFIRE HEADPHASE =================== */
P("C01 Dayvan Str", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.48f, [P_VOICE_DRIFT]=0.50f, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH,
    [P_OSC_B_RATIO]=0.55f, [P_LAYER_MIX]=0.62f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.54f, [P_AMP_ATTACK]=0.58f,
    [P_AMP_RELEASE]=0.70f, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.72f, [P_REVERB_SIZE]=0.84f, [P_REVERB_MIX]=0.56f, [P_TAPE_AGE]=0.38f),

P("C02 Peacock Flt", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.55f, [P_PITCH_SAG]=0.24f, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE,
    [P_OSC_B_RATIO]=0.35f, [P_OSC_B_BREATH]=0.66f, [P_LAYER_MIX]=0.76f, [P_FILT_CUTOFF]=0.58f, [P_AMP_ATTACK]=0.32f,
    [P_DELAY_TIME]=0.58f, [P_DELAY_FEEDBACK]=0.46f, [P_DELAY_MIX]=0.38f, [P_REVERB_SIZE]=0.72f, [P_REVERB_MIX]=0.46f, [P_TAPE_AGE]=0.46f),

P("C03 Chromakey", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_OSC_A_SUB]=0.18f, [P_VOICE_DRIFT]=0.44f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM,
    [P_OSC_B_RATIO]=0.28f, [P_OSC_B_INDEX]=0.48f, [P_LAYER_MIX]=0.62f, [P_FILT_CUTOFF]=0.62f, [P_AMP_ATTACK]=0.03f,
    [P_AMP_DECAY]=0.62f, [P_AMP_SUSTAIN]=0.38f, [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.38f, [P_TAPE_AGE]=0.36f),

P("C04 Satellite G", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.48f, [P_PITCH_SAG]=0.20f, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK,
    [P_OSC_B_RATIO]=0.44f, [P_OSC_B_INDEX]=0.58f, [P_OSC_B_BREATH]=0.52f, [P_LAYER_MIX]=0.86f, [P_FILT_TYPE]=BOC_FILT_LP12,
    [P_FILT_CUTOFF]=0.64f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.58f, [P_AMP_SUSTAIN]=0.22f, [P_CHORUS_MIX]=0.46f,
    [P_DELAY_MIX]=0.36f, [P_REVERB_SIZE]=0.76f, [P_REVERB_MIX]=0.50f, [P_TAPE_AGE]=0.40f),

P("C05 Saturday Sn", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_VOICE_DRIFT]=0.46f, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_LAYER_MIX]=0.56f,
    [P_FILT_CUTOFF]=0.56f, [P_AMP_ATTACK]=0.02f, [P_AMP_DECAY]=0.52f, [P_AMP_SUSTAIN]=0.44f, [P_VOICE_MODE]=BOC_VMODE_CHORD_ADD9,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.38f, [P_DELAY_MIX]=0.34f, [P_REVERB_MIX]=0.46f, [P_TAPE_AGE]=0.36f),

P("C06 84 Pontiac", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.42f, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH, [P_LAYER_MIX]=0.36f,
    [P_FILT_CUTOFF]=0.52f, [P_AMP_ATTACK]=0.20f, [P_CHORUS_MIX]=0.54f, [P_DELAY_MIX]=0.30f, [P_REVERB_MIX]=0.44f, [P_TAPE_AGE]=0.36f),

P("C07 Oscar RedEy", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.26f, [P_OSC_A_SUB]=0.48f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS,
    [P_LAYER_MIX]=0.38f, [P_FILT_CUTOFF]=0.44f, [P_FILT_RESO]=0.38f, [P_FILT_DRIVE]=0.48f,
    [P_MODFX_MODE]=BOC_MODFX_FLANGER, [P_CHORUS_MIX]=0.52f, [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.32f, [P_TAPE_AGE]=0.42f),

P("C08 Slow Bird", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_OSC_A_DETUNE]=0.45f, [P_VOICE_DRIFT]=0.58f, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE,
    [P_LAYER_MIX]=0.58f, [P_FILT_CUTOFF]=0.44f, [P_AMP_ATTACK]=0.52f, [P_AMP_RELEASE]=0.78f,
    [P_DELAY_MODE]=BOC_DLY_HALFSPEED, [P_DELAY_MIX]=0.46f, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.48f),

P("C09 Compound Ey", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.58f, [P_VOICE_DRIFT]=0.65f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.12f, [P_LAYER_MIX]=0.48f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.40f, [P_AMP_ATTACK]=0.68f,
    [P_AMP_RELEASE]=0.86f, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.62f, [P_REVERB_SIZE]=0.90f, [P_REVERB_MIX]=0.66f, [P_TAPE_AGE]=0.52f),

P("C10 Farewell Fr", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE]=0.46f, [P_VOICE_DRIFT]=0.64f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO,
    [P_LAYER_MIX]=0.48f, [P_FILT_CUTOFF]=0.36f, [P_AMP_ATTACK]=0.56f, [P_AMP_RELEASE]=0.88f, [P_DELAY_MODE]=BOC_DLY_SHIMMER,
    [P_DELAY_MIX]=0.38f, [P_REVERB_SIZE]=0.92f, [P_REVERB_MIX]=0.68f, [P_TAPE_AGE]=0.58f, [P_TEX_VINYL_HISS]=0.40f),

P("C11 Macquarie", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_VOICE_DRIFT]=0.52f, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_LAYER_MIX]=0.50f,
    [P_FILT_CUTOFF]=0.54f, [P_VOICE_MODE]=BOC_VMODE_CHORD_SUS2, [P_AMP_ATTACK]=0.16f, [P_AMP_RELEASE]=0.62f,
    [P_CHORUS_MIX]=0.52f, [P_DELAY_MIX]=0.36f, [P_REVERB_SIZE]=0.80f, [P_REVERB_MIX]=0.52f),

P("C12 Sherbet Hd", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_VOICE_DRIFT]=0.56f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO]=0.62f,
    [P_LAYER_MIX]=0.50f, [P_LFO1_RATE]=0.35f, [P_LFO1_DEPTH]=0.24f, [P_LFO1_DEST]=BOC_DEST_PWM,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.46f, [P_TAPE_AGE]=0.44f),

P("C13 Moment Clr", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.46f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_OSC_B_RATIO]=0.12f,
    [P_LAYER_MIX]=0.66f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.66f, [P_AMP_ATTACK]=0.08f, [P_AMP_DECAY]=0.65f,
    [P_AMP_SUSTAIN]=0.40f, [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_MIX]=0.46f, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.56f),

P("C14 Const Chrom", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_VOICE_DRIFT]=0.60f, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_LAYER_MIX]=0.56f,
    [P_ARP_MODE]=BOC_ARP_BOC_BROKEN, [P_ARP_BPM]=84.0f, [P_ARP_SWING]=0.48f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.44f,
    [P_AMP_SUSTAIN]=0.18f, [P_DELAY_FEEDBACK]=0.52f, [P_DELAY_MIX]=0.44f, [P_TAPE_AGE]=0.46f),

P("C15 Rainbow Vn", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_VOICE_DRIFT]=0.68f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_LAYER_MIX]=0.52f,
    [P_MODFX_MODE]=BOC_MODFX_VIBRATO, [P_CHORUS_MIX]=0.45f, [P_REV_SWELL]=0.40f, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.62f, [P_TAPE_AGE]=0.56f),

P("C16 Ataronchrn", "Campfire",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_VOICE_DRIFT]=0.62f, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_LAYER_MIX]=0.62f,
    [P_MODFX_MODE]=BOC_MODFX_FLANGER, [P_CHORUS_MIX]=0.54f, [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_MIX]=0.44f, [P_TAPE_AGE]=0.52f),


/* =================== BANK D (049–064): TOMORROW'S HARVEST =================== */
P("D01 Reach Dead", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.46f, [P_OSC_A_SUB]=0.42f, [P_VOICE_DRIFT]=0.44f,
    [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS, [P_LAYER_MIX]=0.30f, [P_FILT_CUTOFF]=0.36f, [P_FILT_RESO]=0.34f,
    [P_FILT_ENV_AMT]=0.46f, [P_FILT_DRIVE]=0.56f, [P_AMP_ATTACK]=0.18f, [P_FILT_ATTACK]=0.32f,
    [P_TAPE_AGE]=0.42f, [P_REVERB_SIZE]=0.84f, [P_REVERB_MIX]=0.54f, [P_DRONE_LEVEL]=0.22f),

P("D02 Cold Earth", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.25f, [P_VOICE_DRIFT]=0.50f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL,
    [P_LAYER_MIX]=0.22f, [P_FILT_TYPE]=BOC_FILT_DUAL, [P_FILT_CUTOFF]=0.44f, [P_FILT_HPF]=0.16f,
    [P_LFO1_RATE]=0.26f, [P_LFO1_DEPTH]=0.32f, [P_LFO1_DEST]=BOC_DEST_PWM, [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.42f, [P_TAPE_AGE]=0.44f),

P("D03 Jacquard", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_SYNC, [P_OSC_A_PWM]=0.38f, [P_VOICE_DRIFT]=0.60f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM,
    [P_OSC_B_RATIO]=0.65f, [P_OSC_B_INDEX]=0.60f, [P_LAYER_MIX]=0.46f, [P_FILT_CUTOFF]=0.46f, [P_FILT_DRIVE]=0.50f,
    [P_ARP_MODE]=BOC_ARP_UP, [P_ARP_BPM]=112.0f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.30f, [P_AMP_SUSTAIN]=0.24f, [P_TAPE_AGE]=0.48f),

P("D04 White Cycl", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_A_NOISE]=0.18f, [P_VOICE_DRIFT]=0.56f, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH,
    [P_LAYER_MIX]=0.52f, [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.42f, [P_AMP_ATTACK]=0.48f, [P_AMP_RELEASE]=0.74f,
    [P_TEX_MODE]=BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS]=0.38f, [P_REVERB_SIZE]=0.88f, [P_REVERB_MIX]=0.60f),

P("D05 Sick Times", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW, [P_OSC_A_SUB]=0.56f, [P_OSC_A_OCTAVE]=-1.0f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.08f, [P_LAYER_MIX]=0.44f, [P_FILT_CUTOFF]=0.34f, [P_FILT_RESO]=0.38f, [P_FILT_DRIVE]=0.52f,
    [P_TAPE_AGE]=0.54f, [P_TAPE_WOW]=0.58f, [P_REVERB_SIZE]=0.80f, [P_REVERB_MIX]=0.50f),

P("D06 Palace Posy", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.22f, [P_OSC_A_SUB]=0.46f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS,
    [P_LAYER_MIX]=0.38f, [P_FILT_CUTOFF]=0.48f, [P_FILT_ENV_AMT]=0.48f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.32f,
    [P_AMP_SUSTAIN]=0.30f, [P_ARP_MODE]=BOC_ARP_BOC_BROKEN, [P_ARP_BPM]=110.0f, [P_TAPE_AGE]=0.38f),

P("D07 New Seeds", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.50f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM, [P_LAYER_MIX]=0.42f,
    [P_FILT_CUTOFF]=0.48f, [P_AMP_ATTACK]=0.30f, [P_AMP_RELEASE]=0.68f, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE,
    [P_CHORUS_MIX]=0.54f, [P_DELAY_MIX]=0.34f, [P_REVERB_MIX]=0.54f),

P("D08 Come 2 Dust", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.54f, [P_VOICE_DRIFT]=0.62f, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH,
    [P_LAYER_MIX]=0.48f, [P_FILT_CUTOFF]=0.38f, [P_VOICE_MODE]=BOC_VMODE_DUO_5TH, [P_AMP_ATTACK]=0.40f, [P_AMP_RELEASE]=0.74f,
    [P_TAPE_AGE]=0.56f, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.58f, [P_DRONE_LEVEL]=0.28f),

P("D09 Sundown Pad", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.68f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO]=0.92f,
    [P_LAYER_MIX]=0.56f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.36f, [P_AMP_ATTACK]=0.76f, [P_AMP_RELEASE]=0.90f,
    [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.58f, [P_DELAY_MODE]=BOC_DLY_FREEZE, [P_DELAY_MIX]=0.42f,
    [P_REVERB_SIZE]=0.94f, [P_REVERB_MIX]=0.70f, [P_TAPE_AGE]=0.54f),

P("D10 Semena Mrtv", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE]=0.70f, [P_OSC_A_SUB]=0.52f, [P_VOICE_DRIFT]=0.84f,
    [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_OSC_B_OCTAVE]=-1.0f, [P_LAYER_MIX]=0.46f, [P_FILT_CUTOFF]=0.26f,
    [P_AMP_ATTACK]=0.70f, [P_AMP_RELEASE]=0.90f, [P_DELAY_MODE]=BOC_DLY_HALFSPEED, [P_DELAY_MIX]=0.56f,
    [P_REVERB_SIZE]=0.92f, [P_REVERB_MIX]=0.66f, [P_TAPE_AGE]=0.72f, [P_DRONE_LEVEL]=0.42f),

P("D11 Gemini Brs", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.58f, [P_VOICE_DRIFT]=0.56f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS,
    [P_LAYER_MIX]=0.42f, [P_FILT_CUTOFF]=0.40f, [P_FILT_ENV_AMT]=0.50f, [P_FILT_ATTACK]=0.38f, [P_AMP_ATTACK]=0.26f,
    [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.48f),

P("D12 Nothing Rl", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_VOICE_DRIFT]=0.56f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_LAYER_MIX]=0.64f,
    [P_FILT_CUTOFF]=0.48f, [P_AMP_ATTACK]=0.02f, [P_AMP_DECAY]=0.58f, [P_AMP_SUSTAIN]=0.36f, [P_AMP_RELEASE]=0.62f,
    [P_DELAY_MODE]=BOC_DLY_TAPE, [P_DELAY_MIX]=0.38f, [P_REVERB_SIZE]=0.82f, [P_REVERB_MIX]=0.54f, [P_TAPE_AGE]=0.50f),

P("D13 Split Inf", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_SYNC, [P_OSC_A_SUB]=0.46f, [P_VOICE_DRIFT]=0.52f, [P_LAYER_MIX]=0.18f,
    [P_FILT_CUTOFF]=0.38f, [P_FILT_RESO]=0.42f, [P_FILT_DRIVE]=0.52f, [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.40f,
    [P_TEX_MODE]=BOC_TEX_WIND_SEA, [P_TEX_VINYL_HISS]=0.36f, [P_TAPE_AGE]=0.48f),

P("D14 Uritual", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_RING_MOD, [P_VOICE_DRIFT]=0.74f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_LAYER_MIX]=0.64f,
    [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.44f, [P_DELAY_MODE]=BOC_DLY_FREEZE, [P_DELAY_MIX]=0.52f,
    [P_REVERB_SIZE]=0.90f, [P_REVERB_MIX]=0.62f, [P_TAPE_AGE]=0.60f),

P("D15 Collapse", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_OCTAVE]=-1.0f, [P_VOICE_DRIFT]=0.72f, [P_PITCH_SAG]=0.42f,
    [P_LAYER_MIX]=0.22f, [P_FILT_CUTOFF]=0.32f, [P_AMP_ATTACK]=0.48f, [P_TAPE_AGE]=0.66f, [P_TAPE_WOW]=0.70f,
    [P_VARISPEED_CENTS]=-30.0f, [P_REVERB_MIX]=0.58f),

P("D16 Telepath", "Harvest",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.66f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO]=0.55f,
    [P_LAYER_MIX]=0.72f, [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.50f, [P_TEX_MODE]=BOC_TEX_SHORTWAVE,
    [P_TEX_VINYL_HISS]=0.48f, [P_MEDIA_EQ]=BOC_MEDIA_AM_RADIO, [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_MIX]=0.48f, [P_TAPE_AGE]=0.62f),


/* =================== BANK E (065–080): EARLY, TWOISM, HI SCORES, COUNTRY, TRANSCAN =================== */
P("E01 Balloon Key", "HiScores",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_OSC_A_DETUNE]=0.32f, [P_VOICE_DRIFT]=0.54f, [P_PITCH_SAG]=0.22f,
    [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_LAYER_MIX]=0.48f, [P_FILT_CUTOFF]=0.56f, [P_AMP_ATTACK]=0.03f,
    [P_AMP_DECAY]=0.58f, [P_AMP_SUSTAIN]=0.46f, [P_LFO1_RATE]=0.18f, [P_LFO1_DEPTH]=0.10f, [P_LFO1_DEST]=BOC_DEST_PITCH,
    [P_TAPE_AGE]=0.48f, [P_LOFI_DEGRADE]=0.24f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_DELAY_MIX]=0.32f),

P("E02 Nlogax 96", "HiScores",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.34f, [P_OSC_A_SUB]=0.50f, [P_LAYER_MIX]=0.15f,
    [P_FILT_CUTOFF]=0.42f, [P_FILT_RESO]=0.42f, [P_FILT_ENV_AMT]=0.48f, [P_AMP_ATTACK]=0.02f, [P_AMP_DECAY]=0.36f,
    [P_AMP_SUSTAIN]=0.42f, [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.44f, [P_TAPE_AGE]=0.34f, [P_LOFI_DEGRADE]=0.22f),

P("E03 June 9th", "HiScores",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_SUB]=0.42f, [P_VOICE_DRIFT]=0.58f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM,
    [P_LAYER_MIX]=0.38f, [P_FILT_CUTOFF]=0.44f, [P_AMP_ATTACK]=0.24f, [P_MODFX_MODE]=BOC_MODFX_CHORUS, [P_CHORUS_MIX]=0.46f,
    [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.36f, [P_TAPE_AGE]=0.48f),

P("E04 Seeya Later", "HiScores",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_VOICE_DRIFT]=0.62f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS, [P_LAYER_MIX]=0.48f,
    [P_FILT_CUTOFF]=0.40f, [P_LOFI_DEGRADE]=0.32f, [P_MODFX_MODE]=BOC_MODFX_FLANGER, [P_CHORUS_MIX]=0.42f, [P_TAPE_AGE]=0.52f),

P("E05 Twoism Pad", "Twoism",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.62f, [P_OSC_A_NOISE]=0.14f, [P_VOICE_DRIFT]=0.74f,
    [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH, [P_LAYER_MIX]=0.45f, [P_FILT_CUTOFF]=0.36f, [P_AMP_ATTACK]=0.56f, [P_AMP_RELEASE]=0.78f,
    [P_VOICE_MODE]=BOC_VMODE_CHORD_MIN11, [P_TAPE_AGE]=0.68f, [P_TAPE_WOW]=0.65f, [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_REVERB_MIX]=0.58f),

P("E06 Melissa Jc", "Twoism",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_VOICE_DRIFT]=0.64f, [P_PITCH_SAG]=0.24f, [P_OSC_B_MODE]=BOC_BMODE_RECORDER,
    [P_LAYER_MIX]=0.56f, [P_FILT_CUTOFF]=0.46f, [P_AMP_ATTACK]=0.34f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE,
    [P_VARISPEED_CENTS]=-16.0f, [P_REVERB_MIX]=0.52f, [P_TAPE_AGE]=0.58f),

P("E07 Sixtyniner", "Twoism",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_SUB]=0.45f, [P_VOICE_DRIFT]=0.52f, [P_LAYER_MIX]=0.25f,
    [P_FILT_CUTOFF]=0.44f, [P_FILT_RESO]=0.34f, [P_FILT_ENV_AMT]=0.40f, [P_MODFX_MODE]=BOC_MODFX_PHASER,
    [P_CHORUS_MIX]=0.44f, [P_TAPE_AGE]=0.46f),

P("E08 Iced Cooly", "Twoism",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW, [P_OSC_A_SUB]=0.62f, [P_OSC_A_OCTAVE]=-1.0f, [P_LAYER_MIX]=0.14f,
    [P_FILT_CUTOFF]=0.34f, [P_FILT_RESO]=0.44f, [P_FILT_ENV_AMT]=0.52f, [P_GLIDE]=0.22f, [P_TAPE_AGE]=0.42f, [P_LOFI_DEGRADE]=0.28f),

P("E09 Kid 4 Today", "Country",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_VOICE_DRIFT]=0.48f, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH, [P_LAYER_MIX]=0.40f,
    [P_FILT_CUTOFF]=0.54f, [P_AMP_ATTACK]=0.14f, [P_AMP_DECAY]=0.60f, [P_AMP_SUSTAIN]=0.62f, [P_CHORUS_MIX]=0.46f,
    [P_DELAY_MIX]=0.34f, [P_REVERB_MIX]=0.48f, [P_TEX_MODE]=BOC_TEX_RAIN_TAPE, [P_TEX_VINYL_HISS]=0.36f, [P_TAPE_AGE]=0.44f),

P("E10 Amo Bishop", "Country",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_VOICE_DRIFT]=0.58f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM, [P_LAYER_MIX]=0.44f,
    [P_FILT_TYPE]=BOC_FILT_DUAL, [P_FILT_CUTOFF]=0.46f, [P_FILT_HPF]=0.20f, [P_ARP_MODE]=BOC_ARP_UPDOWN, [P_ARP_BPM]=94.0f,
    [P_AMP_ATTACK]=0.02f, [P_AMP_DECAY]=0.36f, [P_AMP_SUSTAIN]=0.22f, [P_DELAY_MIX]=0.42f, [P_REVERB_MIX]=0.46f, [P_TAPE_AGE]=0.46f),

P("E11 Beaut Place", "Country",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.66f, [P_PITCH_SAG]=0.22f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.22f, [P_OSC_B_BREATH]=0.60f, [P_LAYER_MIX]=0.58f, [P_FILT_CUTOFF]=0.46f, [P_AMP_ATTACK]=0.46f,
    [P_AMP_RELEASE]=0.74f, [P_VOICE_MODE]=BOC_VMODE_CHORD_MAJ7, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.52f,
    [P_TEX_MODE]=BOC_TEX_WIND_SEA, [P_TEX_VINYL_HISS]=0.32f, [P_REVERB_SIZE]=0.84f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.54f),

P("E12 Zoetrope", "Country",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.62f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_LAYER_MIX]=0.74f,
    [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.48f, [P_AMP_ATTACK]=0.04f, [P_AMP_DECAY]=0.64f, [P_AMP_SUSTAIN]=0.30f,
    [P_AMP_RELEASE]=0.78f, [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_MIX]=0.36f, [P_REVERB_SIZE]=0.90f, [P_REVERB_MIX]=0.64f, [P_TAPE_AGE]=0.52f),

P("E13 Left Side", "TransCan",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_A_SUB]=0.38f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS, [P_LAYER_MIX]=0.40f,
    [P_FILT_CUTOFF]=0.50f, [P_FILT_ENV_AMT]=0.30f, [P_CHORUS_MIX]=0.46f, [P_DELAY_MIX]=0.34f, [P_REVERB_MIX]=0.44f, [P_TAPE_AGE]=0.38f),

P("E14 Skyliner", "TransCan",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_VOICE_DRIFT]=0.44f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM, [P_OSC_B_RATIO]=0.42f,
    [P_LAYER_MIX]=0.58f, [P_FILT_CUTOFF]=0.58f, [P_AMP_ATTACK]=0.02f, [P_AMP_DECAY]=0.48f, [P_AMP_SUSTAIN]=0.36f,
    [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_MIX]=0.42f, [P_REVERB_MIX]=0.50f, [P_TAPE_AGE]=0.34f),

P("E15 Telegraph", "TransCan",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_VOICE_DRIFT]=0.66f, [P_OSC_B_MODE]=BOC_BMODE_RECORDER, [P_LAYER_MIX]=0.48f,
    [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.48f, [P_MEDIA_EQ]=BOC_MEDIA_AM_RADIO, [P_STEREO_WIDTH]=0.20f,
    [P_TEX_MODE]=BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS]=0.44f, [P_TAPE_AGE]=0.62f),

P("E16 Coke Sign", "TransCan",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.64f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_LAYER_MIX]=0.66f,
    [P_FILT_CUTOFF]=0.42f, [P_AMP_ATTACK]=0.62f, [P_AMP_RELEASE]=0.86f, [P_DELAY_MODE]=BOC_DLY_FREEZE, [P_DELAY_MIX]=0.46f,
    [P_TEX_MODE]=BOC_TEX_VHS_STATIC, [P_TEX_VINYL_HISS]=0.42f, [P_REVERB_SIZE]=0.92f, [P_REVERB_MIX]=0.68f, [P_TAPE_AGE]=0.58f),


/* =================== BANK F (081–096): SH-101 / CS-70M / PROPHET ANALOG LAB =================== */
P("F01 SH101 SubBs", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_SUB]=0.82f, [P_OSC_A_OCTAVE]=-1.0f, [P_LAYER_MIX]=0.0f, [P_VOICE_DRIFT]=0.30f,
    [P_FILT_CUTOFF]=0.28f, [P_FILT_RESO]=0.32f, [P_FILT_ENV_AMT]=0.42f, [P_FILT_DRIVE]=0.46f, [P_AMP_ATTACK]=0.01f,
    [P_AMP_DECAY]=0.44f, [P_AMP_SUSTAIN]=0.64f, [P_AMP_RELEASE]=0.20f, [P_VOICE_MODE]=BOC_VMODE_UNISON_MONO, [P_GLIDE]=0.18f, [P_REVERB_MIX]=0.12f),

P("F02 SH101 Lead", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.36f, [P_OSC_A_SUB]=0.40f, [P_LAYER_MIX]=0.0f, [P_VOICE_DRIFT]=0.42f,
    [P_FILT_CUTOFF]=0.50f, [P_FILT_RESO]=0.42f, [P_FILT_ENV_AMT]=0.36f, [P_AMP_ATTACK]=0.02f, [P_GLIDE]=0.26f,
    [P_DELAY_MIX]=0.32f, [P_REVERB_MIX]=0.30f, [P_TAPE_AGE]=0.34f),

P("F03 CS70M Swell", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.56f, [P_VOICE_DRIFT]=0.58f, [P_LAYER_MIX]=0.0f,
    [P_FILT_TYPE]=BOC_FILT_DUAL, [P_FILT_CUTOFF]=0.38f, [P_FILT_HPF]=0.14f, [P_FILT_ENV_AMT]=0.44f,
    [P_AMP_ATTACK]=0.46f, [P_FILT_ATTACK]=0.52f, [P_AMP_RELEASE]=0.70f, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.52f, [P_REVERB_MIX]=0.54f),

P("F04 Prophet Pad", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE]=0.52f, [P_VOICE_DRIFT]=0.62f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.44f, [P_FILT_RESO]=0.24f, [P_AMP_ATTACK]=0.42f, [P_AMP_RELEASE]=0.68f, [P_CHORUS_MIX]=0.48f, [P_REVERB_MIX]=0.48f),

P("F05 ProOne Plk", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW, [P_OSC_A_DETUNE]=0.28f, [P_OSC_A_SUB]=0.32f, [P_LAYER_MIX]=0.0f, [P_VOICE_DRIFT]=0.38f,
    [P_FILT_CUTOFF]=0.32f, [P_FILT_RESO]=0.46f, [P_FILT_ENV_AMT]=0.62f, [P_FILT_DRIVE]=0.48f, [P_AMP_ATTACK]=0.01f,
    [P_AMP_DECAY]=0.36f, [P_AMP_SUSTAIN]=0.16f, [P_FILT_ATTACK]=0.01f, [P_FILT_DECAY]=0.24f, [P_DELAY_MIX]=0.36f),

P("F06 Hollow Tri", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_OSC_A_DETUNE]=0.30f, [P_VOICE_DRIFT]=0.58f, [P_PITCH_SAG]=0.24f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.58f, [P_AMP_ATTACK]=0.16f, [P_AMP_RELEASE]=0.58f, [P_MODFX_MODE]=BOC_MODFX_VIBRATO, [P_CHORUS_MIX]=0.36f,
    [P_TAPE_AGE]=0.52f, [P_REVERB_MIX]=0.48f),

P("F07 Juno 60 Pad", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_PULSE, [P_OSC_A_PWM]=0.40f, [P_OSC_A_SUB]=0.34f, [P_LAYER_MIX]=0.0f, [P_VOICE_DRIFT]=0.36f,
    [P_FILT_CUTOFF]=0.48f, [P_FILT_HPF]=0.16f, [P_LFO1_RATE]=0.22f, [P_LFO1_DEPTH]=0.38f, [P_LFO1_DEST]=BOC_DEST_PWM,
    [P_MODFX_MODE]=BOC_MODFX_CHORUS, [P_CHORUS_MIX]=0.68f, [P_AMP_ATTACK]=0.36f, [P_AMP_RELEASE]=0.64f, [P_REVERB_MIX]=0.46f),

P("F08 Super3 Wash", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.66f, [P_VOICE_DRIFT]=0.68f, [P_LAYER_MIX]=0.0f,
    [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.42f, [P_AMP_ATTACK]=0.60f, [P_AMP_RELEASE]=0.82f,
    [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.62f, [P_REVERB_SIZE]=0.88f, [P_REVERB_MIX]=0.62f, [P_TAPE_AGE]=0.52f),

P("F09 Sync Slicer", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_SYNC, [P_OSC_A_PWM]=0.48f, [P_VOICE_DRIFT]=0.44f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.46f, [P_FILT_RESO]=0.38f, [P_FILT_ENV_AMT]=0.42f, [P_FILT_DRIVE]=0.52f, [P_GLIDE]=0.20f,
    [P_DELAY_MODE]=BOC_DLY_BBD, [P_DELAY_MIX]=0.36f, [P_TAPE_AGE]=0.40f),

P("F10 RingMod Bel", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_RING_MOD, [P_OSC_A_DETUNE]=0.58f, [P_OSC_A_PWM]=0.32f, [P_VOICE_DRIFT]=0.62f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.52f, [P_AMP_ATTACK]=0.04f, [P_AMP_DECAY]=0.54f, [P_AMP_SUSTAIN]=0.26f, [P_AMP_RELEASE]=0.68f,
    [P_DELAY_MODE]=BOC_DLY_TAPE, [P_DELAY_MIX]=0.42f, [P_REVERB_MIX]=0.54f, [P_TAPE_AGE]=0.50f),

P("F11 Worn Rhodes", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_OSC_A_DETUNE]=0.26f, [P_OSC_A_PWM]=0.44f, [P_VOICE_DRIFT]=0.46f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.58f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.60f, [P_AMP_SUSTAIN]=0.34f, [P_AMP_RELEASE]=0.46f,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.36f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_TAPE_AGE]=0.42f),

P("F12 Acid 101", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW, [P_OSC_A_SUB]=0.48f, [P_LAYER_MIX]=0.0f, [P_VOICE_MODE]=BOC_VMODE_UNISON_MONO,
    [P_FILT_CUTOFF]=0.24f, [P_FILT_RESO]=0.72f, [P_FILT_ENV_AMT]=0.70f, [P_FILT_DRIVE]=0.62f, [P_AMP_ATTACK]=0.01f,
    [P_AMP_DECAY]=0.34f, [P_AMP_SUSTAIN]=0.25f, [P_FILT_DECAY]=0.22f, [P_GLIDE]=0.24f, [P_DELAY_MIX]=0.30f),

P("F13 Dusty Arp", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_A_DETUNE]=0.30f, [P_VOICE_DRIFT]=0.48f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.44f, [P_FILT_RESO]=0.32f, [P_FILT_ENV_AMT]=0.44f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.32f,
    [P_AMP_SUSTAIN]=0.14f, [P_ARP_MODE]=BOC_ARP_UPDOWN, [P_ARP_BPM]=96.0f, [P_DELAY_MIX]=0.42f, [P_TAPE_AGE]=0.44f),

P("F14 Tape Poly6", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_A_SUB]=0.36f, [P_VOICE_DRIFT]=0.56f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.42f, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.64f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE,
    [P_TAPE_AGE]=0.50f, [P_REVERB_MIX]=0.46f),

P("F15 Flanger Pad", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_DETUNE]=0.48f, [P_VOICE_DRIFT]=0.52f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.52f, [P_AMP_ATTACK]=0.38f, [P_AMP_RELEASE]=0.70f, [P_MODFX_MODE]=BOC_MODFX_FLANGER,
    [P_CHORUS_MIX]=0.66f, [P_REVERB_SIZE]=0.82f, [P_REVERB_MIX]=0.54f, [P_TAPE_AGE]=0.46f),

P("F16 Seasick Saw", "Analog",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_A_DETUNE]=0.64f, [P_VOICE_DRIFT]=0.86f, [P_PITCH_SAG]=0.36f, [P_LAYER_MIX]=0.0f,
    [P_FILT_CUTOFF]=0.38f, [P_MODFX_MODE]=BOC_MODFX_VIBRATO, [P_CHORUS_MIX]=0.56f, [P_TAPE_AGE]=0.72f,
    [P_TAPE_WOW]=0.76f, [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_REVERB_MIX]=0.52f),


/* =================== BANK G (097–112): MELLOTRON / FLUTES / CHOIRS / PIANOS / GUITARS =================== */
P("G01 NFB Flute", "Acoustic",
    [P_LAYER_MIX]=0.95f, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE, [P_OSC_B_RATIO]=0.32f, [P_OSC_B_BREATH]=0.72f,
    [P_VOICE_DRIFT]=0.58f, [P_PITCH_SAG]=0.26f, [P_FILT_CUTOFF]=0.60f, [P_AMP_ATTACK]=0.28f, [P_AMP_RELEASE]=0.54f,
    [P_MEDIA_EQ]=BOC_MEDIA_NFB_16MM, [P_TEX_MODE]=BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS]=0.38f, [P_REVERB_MIX]=0.48f, [P_TAPE_AGE]=0.54f),

P("G02 School Rec", "Acoustic",
    [P_LAYER_MIX]=0.96f, [P_OSC_B_MODE]=BOC_BMODE_RECORDER, [P_OSC_B_RATIO]=0.42f, [P_OSC_B_BREATH]=0.76f,
    [P_VOICE_DRIFT]=0.64f, [P_PITCH_SAG]=0.30f, [P_FILT_CUTOFF]=0.56f, [P_AMP_ATTACK]=0.20f, [P_AMP_RELEASE]=0.48f,
    [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_STEREO_WIDTH]=0.35f, [P_DELAY_MIX]=0.34f, [P_REVERB_MIX]=0.46f, [P_TAPE_AGE]=0.56f),

P("G03 Felt Piano", "Acoustic",
    [P_LAYER_MIX]=0.94f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_OSC_B_RATIO]=0.38f, [P_OSC_B_INDEX]=0.36f,
    [P_OSC_B_FEEDBACK]=0.30f, [P_OSC_B_BREATH]=0.58f, [P_VOICE_DRIFT]=0.52f, [P_FILT_CUTOFF]=0.52f,
    [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.62f, [P_AMP_SUSTAIN]=0.22f, [P_AMP_RELEASE]=0.58f,
    [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_REVERB_SIZE]=0.78f, [P_REVERB_MIX]=0.50f, [P_TAPE_AGE]=0.48f),

P("G04 Honky VHS", "Acoustic",
    [P_LAYER_MIX]=0.92f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_OSC_B_FEEDBACK]=0.86f, [P_OSC_B_INDEX]=0.56f,
    [P_VOICE_DRIFT]=0.78f, [P_PITCH_SAG]=0.32f, [P_FILT_CUTOFF]=0.48f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.54f,
    [P_AMP_SUSTAIN]=0.18f, [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_VARISPEED_CENTS]=-22.0f, [P_TAPE_AGE]=0.68f, [P_TAPE_WOW]=0.66f),

P("G05 Choir OOH", "Acoustic",
    [P_LAYER_MIX]=0.92f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO]=0.02f, [P_OSC_B_BREATH]=0.54f,
    [P_VOICE_DRIFT]=0.62f, [P_FILT_CUTOFF]=0.52f, [P_AMP_ATTACK]=0.46f, [P_AMP_RELEASE]=0.74f,
    [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.56f, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.60f, [P_TAPE_AGE]=0.52f),

P("G06 Choir AAH", "Acoustic",
    [P_LAYER_MIX]=0.92f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO]=0.35f, [P_OSC_B_INDEX]=0.56f,
    [P_OSC_B_BREATH]=0.58f, [P_VOICE_DRIFT]=0.58f, [P_FILT_CUTOFF]=0.58f, [P_AMP_ATTACK]=0.38f, [P_AMP_RELEASE]=0.70f,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.42f, [P_REVERB_SIZE]=0.82f, [P_REVERB_MIX]=0.56f, [P_TAPE_AGE]=0.48f),

P("G07 Choir EEH", "Acoustic",
    [P_LAYER_MIX]=0.92f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO]=0.68f, [P_OSC_B_INDEX]=0.64f,
    [P_VOICE_DRIFT]=0.60f, [P_FILT_CUTOFF]=0.60f, [P_AMP_ATTACK]=0.42f, [P_AMP_RELEASE]=0.72f,
    [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_MIX]=0.36f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.48f),

P("G08 Nylon Folk", "Acoustic",
    [P_LAYER_MIX]=0.96f, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_OSC_B_RATIO]=0.48f, [P_OSC_B_INDEX]=0.62f,
    [P_OSC_B_BREATH]=0.56f, [P_VOICE_DRIFT]=0.46f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.66f,
    [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.58f, [P_AMP_SUSTAIN]=0.18f, [P_AMP_RELEASE]=0.52f, [P_REVERB_MIX]=0.46f, [P_TAPE_AGE]=0.38f),

P("G09 Warped Gtr", "Acoustic",
    [P_LAYER_MIX]=0.92f, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_OSC_B_RATIO]=0.36f, [P_OSC_B_INDEX]=0.48f,
    [P_VOICE_DRIFT]=0.66f, [P_PITCH_SAG]=0.28f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.54f, [P_AMP_SUSTAIN]=0.20f,
    [P_MODFX_MODE]=BOC_MODFX_VIBRATO, [P_CHORUS_MIX]=0.42f, [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_MIX]=0.44f, [P_TAPE_AGE]=0.56f),

P("G10 Farfisa 72", "Acoustic",
    [P_LAYER_MIX]=0.94f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO]=0.48f, [P_OSC_B_INDEX]=0.60f,
    [P_OSC_B_FEEDBACK]=0.54f, [P_VOICE_DRIFT]=0.56f, [P_FILT_CUTOFF]=0.54f, [P_AMP_ATTACK]=0.03f, [P_AMP_RELEASE]=0.32f,
    [P_MODFX_MODE]=BOC_MODFX_PHASER, [P_CHORUS_MIX]=0.40f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_TAPE_AGE]=0.52f),

P("G11 Harmonium", "Acoustic",
    [P_LAYER_MIX]=0.90f, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_OSC_B_RATIO]=0.15f, [P_OSC_B_INDEX]=0.28f,
    [P_OSC_B_FEEDBACK]=0.32f, [P_VOICE_DRIFT]=0.66f, [P_FILT_CUTOFF]=0.40f, [P_AMP_ATTACK]=0.38f, [P_AMP_RELEASE]=0.64f,
    [P_TAPE_AGE]=0.60f, [P_REVERB_SIZE]=0.80f, [P_REVERB_MIX]=0.56f),

P("G12 Solina Str", "Acoustic",
    [P_LAYER_MIX]=0.95f, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH, [P_OSC_B_RATIO]=0.56f, [P_OSC_B_BREATH]=0.54f,
    [P_VOICE_DRIFT]=0.48f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.58f, [P_AMP_ATTACK]=0.52f, [P_AMP_RELEASE]=0.70f,
    [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE, [P_CHORUS_MIX]=0.78f, [P_REVERB_SIZE]=0.84f, [P_REVERB_MIX]=0.56f, [P_TAPE_AGE]=0.38f),

P("G13 DX7 Ghost", "Acoustic",
    [P_LAYER_MIX]=0.94f, [P_OSC_B_MODE]=BOC_BMODE_FM_WARM, [P_OSC_B_RATIO]=0.26f, [P_OSC_B_INDEX]=0.54f,
    [P_OSC_B_FEEDBACK]=0.28f, [P_VOICE_DRIFT]=0.54f, [P_FILT_CUTOFF]=0.62f, [P_AMP_ATTACK]=0.02f, [P_AMP_DECAY]=0.58f,
    [P_AMP_SUSTAIN]=0.32f, [P_DELAY_MODE]=BOC_DLY_TAPE, [P_DELAY_MIX]=0.38f, [P_REVERB_MIX]=0.50f, [P_TAPE_AGE]=0.44f),

P("G14 Glass Harm", "Acoustic",
    [P_LAYER_MIX]=0.94f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_OSC_B_RATIO]=0.18f, [P_OSC_B_INDEX]=0.44f,
    [P_VOICE_DRIFT]=0.56f, [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.66f, [P_AMP_ATTACK]=0.34f, [P_AMP_RELEASE]=0.80f,
    [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_MIX]=0.44f, [P_REVERB_SIZE]=0.88f, [P_REVERB_MIX]=0.60f, [P_TAPE_AGE]=0.42f),

P("G15 S1000 Horn", "Acoustic",
    [P_LAYER_MIX]=0.92f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS, [P_OSC_B_RATIO]=0.44f, [P_OSC_B_FEEDBACK]=0.62f,
    [P_VOICE_DRIFT]=0.58f, [P_PITCH_SAG]=0.22f, [P_FILT_CUTOFF]=0.46f, [P_AMP_ATTACK]=0.26f, [P_AMP_RELEASE]=0.58f,
    [P_LOFI_DEGRADE]=0.34f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE, [P_REVERB_MIX]=0.48f, [P_TAPE_AGE]=0.52f),

P("G16 Tape Harp", "Acoustic",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_OSC_B_OCTAVE]=1.0f, [P_LAYER_MIX]=0.74f,
    [P_VOICE_DRIFT]=0.56f, [P_AMP_ATTACK]=0.01f, [P_AMP_DECAY]=0.64f, [P_AMP_SUSTAIN]=0.12f, [P_AMP_RELEASE]=0.70f,
    [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_MIX]=0.46f, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.46f),


/* =================== BANK H (113–128): VHS / REVERSE / SHIMMER / DRONES / CHORDS =================== */
P("H01 1978 Attic", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_A_DETUNE]=0.58f, [P_VOICE_DRIFT]=0.88f, [P_PITCH_SAG]=0.38f,
    [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_LAYER_MIX]=0.40f, [P_FILT_CUTOFF]=0.38f, [P_AMP_ATTACK]=0.46f, [P_AMP_RELEASE]=0.74f,
    [P_VOICE_MODE]=BOC_VMODE_CHORD_MIN9, [P_TAPE_AGE]=0.86f, [P_TAPE_WOW]=0.78f, [P_TAPE_FLUTTER]=0.68f, [P_TAPE_DROPOUTS]=0.66f,
    [P_LOFI_DEGRADE]=0.42f, [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_VARISPEED_CENTS]=-28.0f, [P_REVERB_MIX]=0.58f, [P_TEX_VINYL_HISS]=0.60f),

P("H02 NFB 16mm", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_VOICE_DRIFT]=0.68f, [P_PITCH_SAG]=0.30f, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE,
    [P_LAYER_MIX]=0.60f, [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.52f, [P_VOICE_MODE]=BOC_VMODE_CHORD_MAJ7,
    [P_TEX_MODE]=BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS]=0.60f, [P_MEDIA_EQ]=BOC_MEDIA_NFB_16MM, [P_STEREO_WIDTH]=0.22f,
    [P_TAPE_AGE]=0.72f, [P_TAPE_WOW]=0.66f, [P_TAPE_DROPOUTS]=0.48f, [P_REVERB_MIX]=0.48f),

P("H03 Numbers SW", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.76f, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_LAYER_MIX]=0.70f,
    [P_FILT_TYPE]=BOC_FILT_BP12, [P_FILT_CUTOFF]=0.48f, [P_FILT_RESO]=0.45f, [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_MIX]=0.56f,
    [P_TEX_MODE]=BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS]=0.68f, [P_MEDIA_EQ]=BOC_MEDIA_AM_RADIO, [P_STEREO_WIDTH]=0.15f,
    [P_DRONE_LEVEL]=0.38f, [P_TAPE_AGE]=0.68f),

P("H04 Highlands", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_VOICE_DRIFT]=0.62f, [P_OSC_B_MODE]=BOC_BMODE_RECORDER, [P_LAYER_MIX]=0.52f,
    [P_VOICE_MODE]=BOC_VMODE_CHORD_SUS2, [P_AMP_ATTACK]=0.54f, [P_AMP_RELEASE]=0.82f, [P_TEX_MODE]=BOC_TEX_WIND_SEA,
    [P_TEX_VINYL_HISS]=0.58f, [P_DRONE_LEVEL]=0.32f, [P_REVERB_SIZE]=0.90f, [P_REVERB_MIX]=0.64f, [P_TAPE_AGE]=0.54f),

P("H05 Rain Study", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_VOICE_DRIFT]=0.56f, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_LAYER_MIX]=0.62f,
    [P_FILT_TYPE]=BOC_FILT_LP12, [P_FILT_CUTOFF]=0.52f, [P_AMP_ATTACK]=0.06f, [P_AMP_DECAY]=0.62f, [P_AMP_SUSTAIN]=0.36f,
    [P_AMP_RELEASE]=0.74f, [P_VOICE_MODE]=BOC_VMODE_CHORD_MIN11, [P_TEX_MODE]=BOC_TEX_RAIN_TAPE, [P_TEX_VINYL_HISS]=0.64f,
    [P_REVERB_SIZE]=0.84f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.52f),

P("H06 VHS Track", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_VOICE_DRIFT]=0.74f, [P_OSC_B_MODE]=BOC_BMODE_S1000_BRASS, [P_LAYER_MIX]=0.44f,
    [P_VOICE_MODE]=BOC_VMODE_CHORD_MAJ7, [P_TEX_MODE]=BOC_TEX_VHS_STATIC, [P_TEX_VINYL_HISS]=0.62f,
    [P_MEDIA_EQ]=BOC_MEDIA_VHS, [P_LOFI_DEGRADE]=0.36f, [P_TAPE_AGE]=0.74f, [P_TAPE_DROPOUTS]=0.58f, [P_REVERB_MIX]=0.52f),

P("H07 Freeze Cld", "Ambient",
    [P_OSC_A_WAVE]=BOC_WAVE_TRI, [P_VOICE_DRIFT]=0.62f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR, [P_OSC_B_RATIO]=0.26f,
    [P_LAYER_MIX]=0.64f, [P_AMP_ATTACK]=0.54f, [P_AMP_RELEASE]=0.86f, [P_DELAY_MODE]=BOC_DLY_FREEZE, [P_DELAY_MIX]=0.68f,
    [P_REVERB_SIZE]=0.94f, [P_REVERB_MIX]=0.68f, [P_TAPE_AGE]=0.50f),

P("H08 Backmask 2", "Ambient",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_OSC_B_MODE]=BOC_BMODE_NYLON_PLUCK, [P_LAYER_MIX]=0.62f, [P_REV_SWELL]=0.82f,
    [P_DELAY_MODE]=BOC_DLY_REVERSE, [P_DELAY_TIME]=0.68f, [P_DELAY_FEEDBACK]=0.66f, [P_DELAY_MIX]=0.72f,
    [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.58f, [P_TAPE_AGE]=0.58f),

P("H09 Half Melt", "Ambient",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_LAYER_MIX]=0.52f, [P_VOICE_DRIFT]=0.72f,
    [P_DELAY_MODE]=BOC_DLY_HALFSPEED, [P_DELAY_TIME]=0.72f, [P_DELAY_FEEDBACK]=0.64f, [P_DELAY_MIX]=0.70f,
    [P_REVERB_SIZE]=0.88f, [P_REVERB_MIX]=0.60f, [P_TAPE_AGE]=0.66f, [P_VARISPEED_CENTS]=-20.0f),

P("H10 Jet Flang", "FX",
    [P_OSC_A_WAVE]=BOC_WAVE_DUAL_SAW, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH, [P_LAYER_MIX]=0.48f, [P_AMP_ATTACK]=0.38f,
    [P_MODFX_MODE]=BOC_MODFX_FLANGER, [P_CHORUS_MIX]=0.78f, [P_DELAY_MIX]=0.38f, [P_REVERB_SIZE]=0.82f, [P_REVERB_MIX]=0.56f, [P_TAPE_AGE]=0.46f),

P("H11 VB2 Warble", "FX",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_B_MODE]=BOC_BMODE_MELLO_FLUTE, [P_LAYER_MIX]=0.46f, [P_VOICE_DRIFT]=0.74f,
    [P_MODFX_MODE]=BOC_MODFX_VIBRATO, [P_CHORUS_MIX]=0.74f, [P_TAPE_AGE]=0.62f, [P_TAPE_WOW]=0.64f, [P_REVERB_MIX]=0.50f),

P("H12 432Hz Tape", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_B_MODE]=BOC_BMODE_STRING_MACH, [P_LAYER_MIX]=0.42f, [P_VOICE_DRIFT]=0.58f,
    [P_VOICE_MODE]=BOC_VMODE_CHORD_ADD9, [P_VARISPEED_CENTS]=-32.0f, [P_MEDIA_EQ]=BOC_MEDIA_CASSETTE,
    [P_AMP_ATTACK]=0.46f, [P_AMP_RELEASE]=0.78f, [P_REVERB_SIZE]=0.86f, [P_REVERB_MIX]=0.60f, [P_TAPE_AGE]=0.54f),

P("H13 AM Memory", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_WORN_EP, [P_OSC_B_MODE]=BOC_BMODE_FELT_PIANO, [P_LAYER_MIX]=0.66f, [P_VOICE_DRIFT]=0.68f,
    [P_MEDIA_EQ]=BOC_MEDIA_AM_RADIO, [P_STEREO_WIDTH]=0.0f, [P_TEX_MODE]=BOC_TEX_SHORTWAVE, [P_TEX_VINYL_HISS]=0.48f,
    [P_TAPE_AGE]=0.68f, [P_TAPE_DROPOUTS]=0.46f, [P_REVERB_MIX]=0.42f),

P("H14 Mono 1974", "Archive",
    [P_OSC_A_WAVE]=BOC_WAVE_SAW_TRI, [P_OSC_B_MODE]=BOC_BMODE_COMBO_ORGAN, [P_LAYER_MIX]=0.58f, [P_VOICE_DRIFT]=0.66f,
    [P_MEDIA_EQ]=BOC_MEDIA_NFB_16MM, [P_STEREO_WIDTH]=0.0f, [P_TEX_MODE]=BOC_TEX_PROJECTOR, [P_TEX_VINYL_HISS]=0.50f,
    [P_TAPE_AGE]=0.66f, [P_REVERB_MIX]=0.44f),

P("H15 Sub Horizn", "Ambient",
    [P_OSC_A_WAVE]=BOC_WAVE_CS70_BRASS, [P_OSC_A_SUB]=0.70f, [P_OSC_A_OCTAVE]=-1.0f, [P_OSC_B_MODE]=BOC_BMODE_VOCAL_CHOIR,
    [P_OSC_B_RATIO]=0.05f, [P_LAYER_MIX]=0.44f, [P_VOICE_MODE]=BOC_VMODE_DUO_5TH, [P_FILT_CUTOFF]=0.28f, [P_AMP_ATTACK]=0.76f,
    [P_AMP_RELEASE]=0.92f, [P_DRONE_LEVEL]=0.55f, [P_REVERB_SIZE]=0.94f, [P_REVERB_MIX]=0.72f, [P_TAPE_AGE]=0.60f),

P("H16 Endless Shm", "Ambient",
    [P_OSC_A_WAVE]=BOC_WAVE_SUPER3, [P_OSC_B_MODE]=BOC_BMODE_GLASS_BELL, [P_LAYER_MIX]=0.54f, [P_VOICE_DRIFT]=0.68f,
    [P_VOICE_MODE]=BOC_VMODE_CHORD_MAJ7, [P_AMP_ATTACK]=0.74f, [P_AMP_RELEASE]=0.94f, [P_MODFX_MODE]=BOC_MODFX_ENSEMBLE,
    [P_CHORUS_MIX]=0.66f, [P_DELAY_MODE]=BOC_DLY_SHIMMER, [P_DELAY_FEEDBACK]=0.72f, [P_DELAY_MIX]=0.56f,
    [P_REVERB_SIZE]=0.96f, [P_REVERB_MIX]=0.74f, [P_DRONE_LEVEL]=0.34f, [P_TAPE_AGE]=0.58f)
};

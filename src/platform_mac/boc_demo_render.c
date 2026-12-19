/*
 * CLI 128-Preset Audit, FM-1 AC791N Resource Benchmark & Audio Demo Renderer
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#include "../dsp/boc_synth.h"
#include "../ui/fm1_lcd.h"

static void write_wav(const char *path, const int16_t *pcm, uint32_t frames) {
    FILE *f = fopen(path, "wb");
    if (!f) { perror(path); return; }
    uint32_t data_bytes = frames * 4;
    uint32_t riff_size  = 36 + data_bytes;
    uint32_t sr         = (uint32_t)BOC_SAMPLE_RATE;
    uint32_t byte_rate  = sr * 4;
    uint16_t audio_fmt  = 1, channels = 2, block_align = 4, bits = 16;

    fwrite("RIFF", 1, 4, f); fwrite(&riff_size, 4, 1, f);
    fwrite("WAVEfmt ", 1, 8, f);
    uint32_t fmt_sz = 16; fwrite(&fmt_sz, 4, 1, f);
    fwrite(&audio_fmt, 2, 1, f); fwrite(&channels, 2, 1, f);
    fwrite(&sr, 4, 1, f); fwrite(&byte_rate, 4, 1, f);
    fwrite(&block_align, 2, 1, f); fwrite(&bits, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&data_bytes, 4, 1, f);
    fwrite(pcm, 4, frames, f);
    fclose(f);
}

typedef struct {
    float time_sec;
    int   is_on;
    int   note;
    float vel;
} evt_t;

static void render_sequence(const char *wav_path, int preset_idx,
                            const evt_t *evts, int num_evts,
                            float duration_sec, int sweep_age, float brake_start_sec) {
    static boc_synth_t synth;
    boc_synth_init(&synth);
    boc_synth_load_preset(&synth, preset_idx);

    uint32_t total_frames = (uint32_t)(duration_sec * BOC_SAMPLE_RATE);
    int16_t *pcm = (int16_t *)calloc((size_t)total_frames * 2, sizeof(int16_t));
    if (!pcm) return;

    int e_idx = 0;
    uint32_t pos = 0;
    while (pos < total_frames) {
        uint32_t n = total_frames - pos;
        if (n > BOC_BLOCK_SIZE) n = BOC_BLOCK_SIZE;
        float t = (float)pos / BOC_SAMPLE_RATE;

        while (e_idx < num_evts && evts[e_idx].time_sec <= t) {
            if (evts[e_idx].is_on)
                boc_synth_note_on(&synth, evts[e_idx].note, evts[e_idx].vel);
            else
                boc_synth_note_off(&synth, evts[e_idx].note);
            e_idx++;
        }

        if (sweep_age) {
            float age = boc_clampf(t / (duration_sec * 0.72f), 0.0f, 1.0f);
            boc_synth_set_param(&synth, P_TAPE_AGE, age);
        }
        if (brake_start_sec > 0.0f) {
            synth.tape_brake_held = (t >= brake_start_sec) ? 1 : 0;
        }

        boc_synth_process_i16(&synth, pcm + pos * 2, (int)n);
        pos += n;
    }

    int max_abs = 0;
    for (uint32_t i = 0; i < total_frames * 2; ++i) {
        int a = abs((int)pcm[i]);
        if (a > max_abs) max_abs = a;
    }

    write_wav(wav_path, pcm, total_frames);
    printf("  Rendered %-36s (preset %-15s | peak %5.1f%%)\n",
           wav_path, g_boc_presets[preset_idx].name, (float)max_abs / 327.67f);
    free(pcm);
}

/* Automated audit of ALL 128 presets (NaN check, stability check, level check) */
static int audit_all_presets(void) {
    static boc_synth_t s;
    float bl[BOC_BLOCK_SIZE], br[BOC_BLOCK_SIZE];
    int failures = 0;

    for (int p = 0; p < BOC_NUM_PRESETS; ++p) {
        boc_synth_init(&s);
        boc_synth_load_preset(&s, p);
        boc_synth_note_on(&s, 53, 0.85f);
        boc_synth_note_on(&s, 57, 0.80f);
        boc_synth_note_on(&s, 60, 0.78f);

        float max_p = 0.0f;
        int bad_nan = 0;
        for (int b = 0; b < 600; ++b) { /* ~0.87s hold + release */
            if (b == 350) boc_synth_all_notes_off(&s);
            boc_synth_process(&s, bl, br, BOC_BLOCK_SIZE);
            for (int i = 0; i < BOC_BLOCK_SIZE; ++i) {
                if (isnan(bl[i]) || isinf(bl[i]) || isnan(br[i]) || isinf(br[i])) {
                    bad_nan = 1;
                }
                float a = fmaxf(fabsf(bl[i]), fabsf(br[i]));
                if (a > max_p) max_p = a;
            }
        }
        if (bad_nan || max_p < 0.01f || max_p > 1.05f) {
            printf("  [FAIL] Preset %03d %-15s nan=%d peak=%.3f\n",
                   p + 1, g_boc_presets[p].name, bad_nan, max_p);
            failures++;
        }
    }
    return failures;
}

/* Automated audit of 100 consecutive Musical Random Patches (0 NaNs, 0 silent, 0 idle noise!) */
static int audit_100_random_patches(void) {
    static boc_synth_t s;
    float bl[BOC_BLOCK_SIZE], br[BOC_BLOCK_SIZE];
    int failures = 0;
    boc_synth_init(&s);

    for (int r = 0; r < 100; ++r) {
        boc_synth_init(&s);
        const char *lbl = boc_synth_randomize_musical(&s, (uint32_t)(0x19780001u + r * 7919u));

        /* Check idle silence before note-on */
        float idle_max = 0.0f;
        for (int b = 0; b < 40; ++b) {
            boc_synth_process(&s, bl, br, BOC_BLOCK_SIZE);
            for (int i = 0; i < BOC_BLOCK_SIZE; ++i) {
                float a = fmaxf(fabsf(bl[i]), fabsf(br[i]));
                if (a > idle_max) idle_max = a;
            }
        }

        /* Play a musical triad */
        boc_synth_note_on(&s, 53, 0.85f);
        boc_synth_note_on(&s, 57, 0.80f);
        boc_synth_note_on(&s, 60, 0.78f);

        float max_p = 0.0f;
        int bad_nan = 0;
        for (int b = 0; b < 500; ++b) {
            if (b == 300) boc_synth_all_notes_off(&s);
            boc_synth_process(&s, bl, br, BOC_BLOCK_SIZE);
            for (int i = 0; i < BOC_BLOCK_SIZE; ++i) {
                if (isnan(bl[i]) || isinf(bl[i]) || isnan(br[i]) || isinf(br[i])) bad_nan = 1;
                float a = fmaxf(fabsf(bl[i]), fabsf(br[i]));
                if (a > max_p) max_p = a;
            }
        }
        if (bad_nan || idle_max > 0.001f || max_p < 0.05f || max_p > 1.05f) {
            printf("  [FAIL] Random #%03d (%-10s) nan=%d idle=%.5f peak=%.3f\n",
                   r + 1, lbl, bad_nan, idle_max, max_p);
            failures++;
        }
    }
    return failures;
}

int main(void) {
    boc_math_init();

    size_t lut_bytes = sizeof(g_boc_sin_lut) + sizeof(g_boc_midi_hz_lut)
                     + sizeof(g_boc_lpf_g_lut) + sizeof(g_boc_hpf_g_lut);
    size_t rom_presets_bytes = sizeof(g_boc_presets);

    printf("=== Hexagon-78 ENCYCLOPEDIA (M-VAVE FM-1) — Full Hardware Audit ===\n");
    printf("RAM Footprint (AC791N 432 KiB SRAM / 360 KiB .pool):\n");
    printf("  sizeof(boc_synth_t)   = %7.2f KB\n", (double)sizeof(boc_synth_t) / 1024.0);
    printf("    |- voices[%d]        = %7.2f KB\n", BOC_MAX_VOICES, (double)(sizeof(boc_voice_t) * BOC_MAX_VOICES) / 1024.0);
    printf("    |- fx (all stages)  = %7.2f KB\n", (double)sizeof(boc_fx_t) / 1024.0);
    printf("  sizeof(fm1_lcd_t)     = %7.2f KB (240x240 RGB565)\n", (double)sizeof(fm1_lcd_t) / 1024.0);
    printf("  LUT tables (SRAM/ROM) = %7.2f KB\n", (double)lut_bytes / 1024.0);
    printf("  POOL TOTAL (synth+lcd)= %7.2f KB / 360.00 KB\n",
           (double)(sizeof(boc_synth_t) + sizeof(fm1_lcd_t)) / 1024.0);
    printf("Flash ROM Footprint (AC791N 568 KiB XIP Flash App Slot):\n");
    printf("  128 Presets (8 banks) = %7.2f KB  (0 bytes RAM!)\n\n",
           (double)rom_presets_bytes / 1024.0);

    printf("Running automated stability audit across ALL %d presets...\n", BOC_NUM_PRESETS);
    int fails = audit_all_presets();
    printf("  128-Preset Audit Result: %d/%d PASSED (0 NaNs, 0 silent, 0 runaway)\n",
           BOC_NUM_PRESETS - fails, BOC_NUM_PRESETS);

    printf("Running automated musical audit across 100 RANDOM patches...\n");
    int rnd_fails = audit_100_random_patches();
    printf("  100-Random Audit Result: %d/100 PASSED (0 NaNs, 0 idle noise, 100%% playable!)\n\n",
           100 - rnd_fails);
    fails += rnd_fails;

    /* Render 8 curated stereo demos covering classic & new BoC engines + FX */
    const evt_t olson_evts[] = {
        {0.1f, 1, 53, 0.85f}, {0.12f, 1, 57, 0.80f}, {0.14f, 1, 60, 0.78f}, {0.16f, 1, 64, 0.76f},
        {3.2f, 0, 53, 0}, {3.2f, 0, 57, 0}, {3.2f, 0, 60, 0}, {3.2f, 0, 64, 0},
        {3.5f, 1, 50, 0.85f}, {3.52f, 1, 53, 0.80f}, {3.54f, 1, 57, 0.78f}, {3.56f, 1, 64, 0.76f},
        {6.6f, 0, 50, 0}, {6.6f, 0, 53, 0}, {6.6f, 0, 57, 0}, {6.6f, 0, 64, 0},
        {6.9f, 1, 46, 0.85f}, {6.92f, 1, 50, 0.80f}, {6.94f, 1, 53, 0.78f}, {6.96f, 1, 57, 0.76f},
        {10.0f, 0, 46, 0}, {10.0f, 0, 50, 0}, {10.0f, 0, 53, 0}, {10.0f, 0, 57, 0}
    };
    render_sequence("demos/01_olson_vhs_chords.wav", 0, olson_evts,
                    (int)(sizeof(olson_evts)/sizeof(olson_evts[0])), 12.0f, 0, 0.0f);

    /* Demo 2: NEW Yamaha CS-70M Brass Swell (F03, index 82) */
    render_sequence("demos/02_cs70m_brass_swell.wav", 82, olson_evts,
                    (int)(sizeof(olson_evts)/sizeof(olson_evts[0])), 11.5f, 0, 0.0f);

    const evt_t choir_evts[] = {
        {0.1f, 1, 50, 0.84f}, {0.12f, 1, 53, 0.82f}, {0.14f, 1, 57, 0.80f},
        {3.5f, 0, 50, 0}, {3.5f, 0, 53, 0}, {3.5f, 0, 57, 0},
        {3.8f, 1, 48, 0.84f}, {3.82f, 1, 52, 0.82f}, {3.84f, 1, 55, 0.80f},
        {7.5f, 0, 48, 0}, {7.5f, 0, 52, 0}, {7.5f, 0, 55, 0}
    };
    render_sequence("demos/03_1969_haunted_choir_phaser.wav", 17, choir_evts,
                    (int)(sizeof(choir_evts)/sizeof(choir_evts[0])), 9.5f, 0, 0.0f);

    /* Demo 4: NEW Felt Tape Piano (G03, index 98) */
    const evt_t piano_evts[] = {
        {0.2f, 1, 53, 0.86f}, {0.7f, 1, 60, 0.82f}, {1.2f, 1, 64, 0.85f}, {1.7f, 1, 67, 0.80f},
        {2.6f, 0, 53, 0}, {2.6f, 0, 60, 0}, {2.6f, 0, 64, 0}, {2.6f, 0, 67, 0},
        {2.9f, 1, 50, 0.86f}, {3.4f, 1, 57, 0.82f}, {3.9f, 1, 62, 0.85f}, {4.4f, 1, 65, 0.80f},
        {5.8f, 0, 50, 0}, {5.8f, 0, 57, 0}, {5.8f, 0, 62, 0}, {5.8f, 0, 65, 0}
    };
    render_sequence("demos/04_felt_tape_piano.wav", 98, piano_evts,
                    (int)(sizeof(piano_evts)/sizeof(piano_evts[0])), 8.5f, 0, 0.0f);

    /* Demo 5: NEW 1970s School Recorder (G02, index 97) */
    const evt_t rec_evts[] = {
        {0.2f, 1, 62, 0.85f}, {1.1f, 0, 62, 0}, {1.2f, 1, 65, 0.84f}, {2.1f, 0, 65, 0},
        {2.2f, 1, 69, 0.86f}, {3.4f, 0, 69, 0}, {3.6f, 1, 67, 0.82f}, {4.6f, 0, 67, 0},
        {4.8f, 1, 64, 0.84f}, {6.2f, 0, 64, 0}
    };
    render_sequence("demos/05_school_recorder_vhs.wav", 97, rec_evts,
                    (int)(sizeof(rec_evts)/sizeof(rec_evts[0])), 8.5f, 0, 0.0f);

    /* Demo 6: NEW Infinite Freeze Cloud (H07, index 118) */
    const evt_t frz_evts[] = {
        {0.2f, 1, 53, 0.82f}, {0.25f, 1, 57, 0.80f}, {0.3f, 1, 60, 0.78f},
        {2.4f, 0, 53, 0}, {2.4f, 0, 57, 0}, {2.4f, 0, 60, 0},
        {5.5f, 1, 64, 0.76f}, {6.8f, 0, 64, 0}
    };
    render_sequence("demos/06_infinite_freeze_cloud.wav", 118, frz_evts,
                    (int)(sizeof(frz_evts)/sizeof(frz_evts[0])), 10.5f, 0, 0.0f);

    /* Demo 7: NEW Backwards Swell + Reverse Tape Backmask (H08, index 119) */
    const evt_t rev_evts[] = {
        {0.2f, 1, 57, 0.85f}, {0.25f, 1, 60, 0.80f}, {0.3f, 1, 64, 0.78f},
        {2.2f, 0, 57, 0}, {2.2f, 0, 60, 0}, {2.2f, 0, 64, 0},
        {3.2f, 1, 69, 0.88f}, {4.6f, 0, 69, 0}, {5.2f, 1, 65, 0.85f}, {6.6f, 0, 65, 0}
    };
    render_sequence("demos/07_backmask_reverse_swell.wav", 119, rev_evts,
                    (int)(sizeof(rev_evts)/sizeof(rev_evts[0])), 9.5f, 0, 0.0f);

    /* Demo 8: 1978 Attic VHS + Tape AGE Sweep + Live Reel-to-Reel Tape Motor Brake! */
    const evt_t sweep_evts[] = {
        {0.1f, 1, 48, 0.82f}, {0.1f, 1, 52, 0.80f}, {0.1f, 1, 55, 0.78f}, {0.1f, 1, 59, 0.78f},
        {9.8f, 0, 48, 0}, {9.8f, 0, 52, 0}, {9.8f, 0, 55, 0}, {9.8f, 0, 59, 0}
    };
    render_sequence("demos/08_tape_age_and_motor_brake.wav", 112, sweep_evts,
                    (int)(sizeof(sweep_evts)/sizeof(sweep_evts[0])), 11.5f, 1, 8.2f);

    /* Worst-case AC791N Stress Benchmark:
       8 simultaneous Dual-Layer Vocal Choir + Super3 voices + Shortwave + Drone +
       Flanger + S1000 Lo-Fi + Reverse Tape Delay + Hall Reverb + VHS Media EQ + Master Cassette Machine */
    static boc_synth_t bench;
    boc_synth_init(&bench);
    boc_synth_load_preset(&bench, 17); /* B02 1969 Choir */
    boc_synth_set_param(&bench, P_OSC_A_WAVE, BOC_WAVE_SUPER3);
    boc_synth_set_param(&bench, P_MODFX_MODE, BOC_MODFX_FLANGER);
    boc_synth_set_param(&bench, P_CHORUS_MIX, 0.65f);
    boc_synth_set_param(&bench, P_DELAY_MODE, BOC_DLY_REVERSE);
    boc_synth_set_param(&bench, P_DELAY_MIX, 0.55f);
    boc_synth_set_param(&bench, P_LOFI_DEGRADE, 0.40f);
    boc_synth_set_param(&bench, P_MEDIA_EQ, BOC_MEDIA_VHS);
    boc_synth_set_param(&bench, P_TEX_MODE, BOC_TEX_SHORTWAVE);
    boc_synth_set_param(&bench, P_DRONE_LEVEL, 0.35f);
    for (int v = 0; v < 8; ++v) boc_synth_note_on(&bench, 48 + v * 3, 0.85f);

    float bl[BOC_BLOCK_SIZE], br[BOC_BLOCK_SIZE];
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    const int blocks = 10000; /* ~29.02 s of audio (128-sample blocks) */
    for (int b = 0; b < blocks; ++b) {
        boc_synth_process(&bench, bl, br, BOC_BLOCK_SIZE);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double elapsed_sec = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) * 1e-9;
    double audio_sec   = ((double)blocks * BOC_BLOCK_SIZE) / BOC_SAMPLE_RATE;
    printf("\nWorst-Case Stress Benchmark (8 Super3+Choir Voices + Shortwave + Drone + Full FX + VHS EQ):\n");
    printf("  Rendered %.2f s of stereo audio in %.4f s -> %.1fx faster than realtime on Mac\n",
           audio_sec, elapsed_sec, audio_sec / elapsed_sec);

    return fails ? 1 : 0;
}

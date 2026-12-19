# Hexagon-78 ULTIMATE — Boards of Canada Polysynth voor M-VAVE FM-1

Een tot het uiterste geoptimaliseerde, allocatievrije C99 Boards of Canada polysynth DSP-engine + RGB565 LCD UI met **64 presets in Flash ROM**, speciaal getuned voor de **M-VAVE FM-1** (JieLi AC791N / `pi32v2`, 240 MHz dual-core + FPU, 2–8 MB SDRAM, 1–8 MB SPI Flash) én direct bespeelbaar op macOS.

## Volledige Feature-Set (binnen AC791N CPU/RAM-budget)

- **8-Voice Dual-Layer Synth**:
  - **Layer A (8 Vintage Analog Waves)**: `SAW`, `PULSE (PWM)`, `TRI`, `SAW+TRI (SH-101)`, `2x SAW`, `SUPER-3`, `SYNC` (analog hardsync), `WORN-EP` (Rhodes/Wurlitzer).
  - **Layer B (8 Haunted Engines)**: `FM-WARM` (DX7/TX81Z), `MLO-FLT` (Mellotron/NFB flute), `70S-ORG` (Farfisa/Acetone), `STRINGS` (Solina), `GLS-BEL` (crystalline bell), `V-CHOIR` (dual-formant Mellotron Choir / 1969 Vocoder `OO→AA→EE→MM`), `NYLON-G` (*Campfire Headphase* warped acoustic guitar pluck), `S1000-HR` (12-bit Akai S1000 brass/horn pad).
  - **Per-Voice Analog Drift & Attack Pitch Sag** (`P_VOICE_DRIFT`, `P_PITCH_SAG`).
- **4 Filter-Topologieën**: `LP24` (saturating ladder), `LP12` (CS-70M/SEM), `BP12` (shortwave/NFB radio), `DUAL` (24 dB LPF + resonant 12 dB HPF).
- **8 Voice & 1-Finger BoC Chord Modes**: `POLY 8`, `UNISON MONO`, `MAJ7`, `MIN9`, `SUS2`, `ADD9`, `MIN11`, `DUO-5TH`.
- **Dusty BoC Beat Companion**: 7 lichtgewicht gesynthetiseerde lo-fi BoC grooves (`MHTRTC`, `Roygbiv`, `Aquarius`, `Geogaddi`, `Campfire`, `Harvest`, `Heartbeat`) die **door dezelfde Master Tape/VHS/Reverb-keten** lopen!
- **4 Field-Recording / Atmosphere Beds + VHS Drone**: `VINYL+HISS` (incl. 50 Hz hum), `RAIN+TAPE`, `SW-RADIO` (Numbers Station static & drifting carrier), `NFB-PROJ` (16mm filmprojector 18 fps shutter + optical hiss).
- **Volledige Master Vintage FX & Cassette/VHS Tape Machine**:
  - Mod FX: `Juno Chorus` / `4-Stage Small Stone Phaser` / `Tri-Phase Solina Ensemble`
  - Lo-Fi: `Akai S1000 / VHS` sample-rate & bit-depth degrader
  - 5-Mode Delay: `Tape Echo` / `Dark BBD` / `Windowed Reverse (Backmasking)` / `Half-Speed (-1 Oct)` / `Ping-Pong Octave Shimmer (+1 Oct)`
  - Reverb: `Dark Vintage Hall` (Dattorro stereo tank)
  - Tape Machine (Pre/Post Reverb): Dual Wow & Flutter, Stereo Azimuth Skew, Dropouts, 90 Hz Head Bump, Asymmetric Saturation, Oxide HF Roll-off & centrale **`AGE!`** macro-knop.
- **64 Presets in 4 Flash-banken (0 bytes RAM!)**:
  - **Bank A (A01–A16)**: *MHTRTC, Hi Scores & Twoism*
  - **Bank B (B01–B16)**: *Geogaddi & In a Beautiful Place Out in the Country*
  - **Bank C (C01–C16)**: *The Campfire Headphase & Trans Canada Highway*
  - **Bank D (D01–D16)**: *Tomorrow's Harvest, Archive, Field & Dusty Beats*
- **10 FM-1 Hardware-pagina's** (`PERF`, `OSCA`, `OSCB`, `FILT`, `ENV`, `MOD`, `TAPE`, `FX`, `ATMO`, `GROV`).

## Direct bouwen & spelen op macOS

```bash
make                  # Bouwt boc_fm1_sim én boc_demo_render
./boc_fm1_sim         # Interactieve M-VAVE FM-1 simulator (CoreAudio + CoreMIDI)
./boc_demo_render     # 64-preset audit, AC791N RAM/CPU benchmark + 8 stereo WAV demo's
```

## Porten naar je fysieke M-VAVE FM-1 (`.fwsc`)

- **Geheugen**: ~**705 KB statische RAM** (`boc_synth_t` + `fm1_lcd_t` + LUTs) + ~**17 KB Flash ROM** voor alle 64 presets — past met ruime marge in de AC791N.
- **AC791N Snelheid**: alle zware `sinf`/`cosf`/`tanf`/`powf` in binnenlussen zijn vervangen door 256/512-entry LUTs (`boc_math.c`) en 1x ZDF-ladder filtering. Op de dual-core AC791N kun je desgewenst Core 0 de 8 stemmen laten renderen en Core 1 de FX-keten + SPI LCD refresh.
- Koppel `src/dsp/*` en `src/ui/*` rechtstreeks aan de audio-DMA (`boc_synth_process_i16`), 7 encoders (`boc_synth_encoder_turn`), toetsen/MIDI en SPI-display (`fm1_lcd_render` → RGB565 `g_lcd.fb`) in `hugelton/Felucca` of `m-vave/fm1_open` en bouw de `.fwsc` via Docker.

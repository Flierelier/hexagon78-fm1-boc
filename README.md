# Hexagon-78 — Boards of Canada Polysynth for M-VAVE FM-1

![Hexagon-78 FM-1 Screen](docs/card.png)

**Hexagon-78** is an open-source, 100% pure-DSP Boards of Canada polysynth custom firmware for the **M-VAVE FM-1** pocket synthesizer (JieLi AC791N / `pi32v2 r3` @ 360 MHz with hardware FPU), built on top of [Felucca BSP](https://github.com/hugelton/Felucca) (`MPL-2.0`).

- **▶ Play Online in Your Browser (WebAssembly):** [https://flierelier.github.io/hexagon78-fm1-boc/](https://flierelier.github.io/hexagon78-fm1-boc/)
- **📖 English User Manual & 128-Preset Guide:** [MANUAL_EN.md](MANUAL_EN.md) · [Web Manual](https://flierelier.github.io/hexagon78-fm1-boc/manual.html)
- **📖 Nederlandse Handleiding:** [MANUAL.md](MANUAL.md)
- **⬇ Latest `.fwsc` Firmware:** [GitHub Releases](https://github.com/Flierelier/hexagon78-fm1-boc/releases)

---

## Highlights

- **128 Authentic Boards of Canada Presets across 8 Banks (`A01`–`H16`)** stored in XIP Flash (0 bytes RAM!), directly selectable via `ALGORITHM` (Bank), `PRESETS` (Patch), or MIDI Program Change `0–127`.
- **10 × 10 Dual-Layer Synth Engine** (6 voices on FM-1 hardware, 8 voices in WebAssembly/macOS):
  - **Layer A (Vintage Analog):** Saw, PWM Pulse, Triangle, SH-101 S+T, Prophet Dual Saw, Super-3, Analog Sync, Worn Rhodes EP, Yamaha CS-70M Brass, Geogaddi Ring-Mod + Sub Osc & Pitch Sag.
  - **Layer B (Haunted Digital / Acoustic / Vocal):** Warm DX7 FM, Mellotron/NFB Flute, 70s Farfisa Organ, Solina Strings, Glass Bell, Dual-Formant Choir (`OO→AA→EE→MM`), Nylon Acoustic Guitar, 12-bit S1000 Brass, Warped Felt/Honky Tape Piano, 1970s School Recorder.
- **4 Filter Topologies:** 24 dB Ladder, 12 dB CS-70M, 12 dB Radio Bandpass, and Dual LPF + Resonant HPF.
- **Full Vintage Tape / VHS / FX Chain:**
  - 5 Mod FX (`Juno Chorus`, `Small Stone Phaser`, `Solina Ensemble`, `Tape Flanger`, `Boss VB-2 Vibrato`)
  - 6 Psychedelic Delays (`Space Echo`, `Dark BBD`, `Backmask Reverse`, `Half-Speed -1 Oct`, `Shimmer +1 Oct`, `Infinite Freeze Cloud`)
  - Dark Vintage Hall Reverb + Master Cassette/VHS Machine (`AGE!`, Wow, Flutter, Azimuth, Saturation, Oxide EQ, Dropouts, S1000 Lo-Fi, Pre/Post Reverb)
  - 5 Vintage Playback Media EQs (`FLAT`, `VHS`, `16mm NFB`, `AM Radio`, `Cassette`), Mid-Side Mono↔Stereo Width, Master Varispeed (`±50 cents`), Backwards Swell, and **Live Tape Motor Brake** (hold `PLAY`!).
  - 6 Post-FX Field Atmospheres (`Vinyl`, `Rain`, `Shortwave`, `16mm Projector`, `Highlands Wind`, `VHS Static`) + VHS Drone — completely silent (`0%`) by default unless dialed in!
- **Musical BoC Patch Randomizer (`SEQ` button):** Generates a guaranteed playable, warm, noise-free patch across 8 BoC archetypes + preset hybrid morphing.
- **Intuitive 4-Knob (`K1`–`K4`) 240×240 Retro NFB UI:** `PRESETS` always browses presets, `ALGORITHM` always jumps banks, `SELECT` always scrolls pages, and `KNOB 1`–`4` always control the 4 large `K1`–`K4` cards on screen.
- **Safe Hardware Support:** Unique USB identity `FM-1_778`, full OTA update loader, supports both `P25Q80` (`0x856014`) and `UC25HQ80` (`0xB36014`) flash chips, 5s `OCT-`+`OCT+` UBOOT recovery, boot-loop guard, USB MIDI IN & 3.5 mm TRS MIDI IN.

---

## Building From Source

### macOS Simulator & Automated 128-Preset + 100-Random Audit
```bash
make
./boc_demo_render   # Audits all 128 presets + 100 random patches & renders WAV demos
./boc_fm1_sim       # Launches native macOS CoreAudio/CoreMIDI FM-1 simulator
```

### M-VAVE FM-1 Hardware Firmware (`.fwsc`)
Built automatically via GitHub Actions (`.github/workflows/build_fm1.yml`) using the JieLi `pi32v2` (`-mcpu=r3` hardware FPU) toolchain and [Felucca BSP](https://github.com/hugelton/Felucca).

---

## Credits & License

- Built on **Felucca BSP** (`MPL-2.0`) by Leo Kuroshita / Hügelton Instruments and contributors.
- Released under the **Mozilla Public License 2.0** ([LICENSE](LICENSE)). All sound synthesis and presets are 100% original real-time DSP (no copyrighted samples or ROMs).

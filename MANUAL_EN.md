# Hexagon-78 — User Manual (M-VAVE FM-1)

**Hexagon-78** is a 6-voice (8-voice in browser/macOS) dual-layer **Boards of Canada** custom polysynth firmware for the **M-VAVE FM-1** (JieLi AC791N). It dedicates 100% of the FM-1's DSP power and Flash to pure nostalgic synthesis, authentic tape/VHS/16mm effects, a **Musical Patch Randomizer**, and **128 built-in presets across 8 banks (`A01`–`H16`)**.

- **Play Online in Browser:** `https://flierelier.github.io/hexagon78-fm1-boc/`
- **Web Manual / Cheat Sheet:** `https://flierelier.github.io/hexagon78-fm1-boc/manual.html`
- **USB-MIDI Identity:** `FM-1_778` (includes full update loader + P25Q80 & UC25HQ80 Flash support)

---

## 1. The 240×240 Retro NFB Display

The screen is divided into five clear sections:

1. **Top Title Bar**
   - **Left:** Active preset badge (`A01`–`H16` in orange, or turquoise `RND` for a generated random patch) + preset name.
   - **Center:** Era/category badge (`MHTRTC`, `GEOGADDI`, `CAMPFIRE`, `HARVEST`, `HISCORES`, `TWOISM`, `COUNTRY`, `TRANSCAN`, `ANALOG`, `ACOUSTIC`, `ARCHIVE`, `AMBIENT`, `FX`, or `RANDOM`).
   - **Right:** 6 live voice activity LEDs + stereo peak VU meters (L/R).
2. **Page & Status Bar**
   - **Left:** Active button section and sub-page (e.g. `HOME 1/2: PERF`, `FX 1/5: TAPE`).
   - **Right:** Red `BRAKE!` when holding `PLAY` for the Tape Motor Brake, `AP` + BPM when Arpeggiator is active, or active Media EQ badge (`VHS`/`NFB`/`AM`/`CAS`) + Octave, plus live audio CPU percentage (`XX%`).
3. **Middle Visuals**
   - **Left:** Real-time turquoise output oscilloscope.
   - **Right:** Animated **cassette/VHS deck** — the reels spin and wobble with live Wow & Flutter and visibly slow to a halt when holding the **Tape Motor Brake**. Below sits the **`AGE`** bar (`0–99`), flashing **`DRP`** on dropouts and **`BRK`** while braking.
4. **Guide & Toast Bar**
   - Shows the fixed shortcut reminder: `SEL:PG ALG:BNK PRS:PAT SEQ:RND`.
   - Whenever you turn any knob (`K1`–`K4`) or press a button, it instantly displays the full parameter name and value or status toast (e.g. `K1 FILTER CUTOFF: 52%`, `BANK G: TAPE ACOUSTIC`, `MUSICAL RANDOM PATCH!`, `PRESET RELOADED`).
5. **Bottom Row — 4 Large `K1`–`K4` Parameter Cards**
   - Aligned 1-to-1 left-to-right with **`KNOB 1`**, **`KNOB 2`**, **`KNOB 3`**, and **`KNOB 4`** on the FM-1, with clear `K1`–`K4` headers, smooth gauges, and large readable values.

---

## 2. M-VAVE FM-1 Hardware Controls

### The 7 Encoders (Fixed, Predictable Roles on EVERY Page!)

| FM-1 Control | Function (Always Consistent!) |
| --- | --- |
| **`PRESETS`** | **Always browses all 128 presets (`A01`–`H16`)** |
| **`ALGORITHM`** | **Always jumps across all 8 banks (`A`–`H`)** with an on-screen bank banner |
| **`SELECT`** | **Always scrolls smoothly through all 20 parameter pages** |
| **`KNOB 1` – `KNOB 4`** | **Always control the 4 large `K1`–`K4` cards at the bottom of the screen** |
| **`MASTER` (pot)** | Smooth analog-taper output volume for speaker & headphones |

### The 14 Buttons (1-to-1 with Printed Panel Labels)

*Pressing the same section button again cycles through its sub-pages (e.g., `EDIT 1/5` → `2/5` → …).*

| FM-1 Button | Function in Hexagon-78 |
| --- | --- |
| **`HOME`** | Toggles **`HOME 1/2: PERF`** (`CUT`, `RESO`, `AGE!`, `RMIX`) ↔ **`HOME 2/2: MIX`** (`LMIX`, `DRFT`, `DMIX`, `MMIX`) |
| **`EDIT`** | Cycles **Oscillators & Filter**: `OSC A` → `OSC B` → `OSC +` → `FILT` → `FILT+` |
| **`ENV`** | Toggles **`AMP ENV`** (`A`, `D`, `S`, `R`) ↔ **`FILT ENV`** (`F.AT`, `F.DC`, `F.RL`, `SWEL`) |
| **`LFO`** | Toggles **`LFO MOD`** (`L1RT`, `L1DP`, `L1DS`, `L2RT`) ↔ **`PITCH`** (`GLID`, `DRFT`, `SAG`, `VARI`) |
| **`FX`** | Cycles **Tape & Effects**: `TAPE` → `TONE` → `MOD+DL` → `SPACE` → `MEDIA` |
| **`SCL`** | Opens **`SCALE & CHORD`**: `K1 SCAL` (Key Scale), `K2 VMOD` (Poly/Mono/1-Finger Chords), `K3 GLID`, `K4 VARI` |
| **`ARP`** | Opens **`ARPEGGIO`**: `K1 ARP`, `K2 BPM`, `K3 SWNG`, `K4 VMOD` |
| **`GLO`** | Toggles **`ATMO`** (`FMOD`, `FLVL` field atmosphere, `DRON`, `VOL`) ↔ **`GLOB`** (`DPIT`, `NOIS`, `POST`, `MDIA`) |
| **`SEQ`** | **Musical BoC Patch Randomizer!** Generates a guaranteed playable, warm, noise-free BoC patch (`VHS PAD`, `101 LEAD`, `16MM FLUTE`, `1969 CHOIR`, `70S ORGAN`, `TAPE KEYS`, `DREAM CLD`, `BOC BASS`, or `BOC MORPH` hybrid!) |
| **`SAVE`** | **Reload / Reset Current Preset** (instantly undoes knob tweaks or exits a random patch) |
| **`PLAY` (Hold)** | **Live Tape Motor Brake!** Smoothly brakes the master tape reel (including delay & reverb!) to a halt; release to spool back up to pitch |
| **`REC`** | Toggles **Tape Machine Post-Reverb (`PST`) ↔ Pre-Reverb (`PRE`)** |
| **`OCT-` / `OCT+`** | Shifts keyboard octave `-2` to `+2` |
| **`OCT-` + `OCT+` (5 sec)** | **Safe UBOOT recovery mode** for flashing/rescue |

---

## 3. All 20 Parameter Pages (`K1`–`K4`)

| Button | Page | `K1` | `K2` | `K3` | `K4` |
| --- | --- | --- | --- | --- | --- |
| **`HOME`** | `1/2 PERF` | `CUT` (Cutoff) | `RESO` (Reso) | `AGE!` (Tape AGE) | `RMIX` (Reverb Mix) |
| **`HOME`** | `2/2 MIX` | `LMIX` (Layer A/B) | `DRFT` (Drift) | `DMIX` (Delay Mix) | `MMIX` (Mod FX Mix) |
| **`EDIT`** | `1/5 OSC A` | `WAVE` (10 Analog) | `DTUN` (Detune) | `SUB` (Sub Osc) | `PWM` (PWM/Shape) |
| **`EDIT`** | `2/5 OSC B` | `MODE` (10 Haunted) | `COLR` (Color/Vowel) | `INDX` (Harm/Index) | `LMIX` (Layer A/B) |
| **`EDIT`** | `3/5 OSC +` | `OCTA` (Osc A Oct) | `OCTB` (Osc B Oct) | `AIR` (Air/Chiff) | `FDBK` (Fdbk/Grit) |
| **`EDIT`** | `4/5 FILT` | `FTYP` (`L24/L12/B12/DUL`) | `CUT` (Cutoff) | `RESO` (Resonance) | `FENV` (Filt Env Amt) |
| **`EDIT`** | `5/5 FILT+` | `DRIV` (Drive) | `HPF` (High-Pass) | `KTRK` (Keytrack) | `VELF` (Vel→Filter) |
| **`ENV`** | `1/2 AMP` | `A.AT` (Attack) | `A.DC` (Decay) | `A.SU` (Sustain) | `A.RL` (Release) |
| **`ENV`** | `2/2 FILT` | `F.AT` (Filt Atk) | `F.DC` (Filt Dec) | `F.RL` (Filt Rel) | `SWEL` (Rev Swell) |
| **`LFO`** | `1/2 MOD` | `L1RT` (LFO1 Rate) | `L1DP` (LFO1 Depth) | `L1DS` (LFO1 Dest) | `L2RT` (Drift Rate) |
| **`LFO`** | `2/2 PITCH` | `GLID` (Glide) | `DRFT` (Voice Drift) | `SAG` (Pitch Sag) | `VARI` (Varispeed) |
| **`FX`** | `1/5 TAPE` | `AGE!` (Tape AGE) | `WOW` (Tape Wow) | `FLUT` (Flutter) | `TSAT` (Tape Sat) |
| **`FX`** | `2/5 TONE` | `OXID` (Oxide EQ) | `DROP` (Dropouts) | `LOFI` (S1000 Lo-Fi) | `POST` (Post/Pre Rev) |
| **`FX`** | `3/5 MOD+DL` | `MTYP` (`CHR/PHS/ENS/FLG/VBR`) | `MMIX` (Mod Mix) | `DMOD` (`TAP/BBD/REV/HLF/SHM/FRZ`) | `DMIX` (Delay Mix) |
| **`FX`** | `4/5 SPACE` | `DTIM` (Delay Time) | `DFBK` (Delay Fdbk) | `RSIZ` (Reverb Size) | `RDMP` (Reverb Damp) |
| **`FX`** | `5/5 MEDIA` | `MDIA` (`FLT/VHS/NFB/AM/CAS`) | `WIDE` (Mono↔Stereo) | `RMIX` (Reverb Mix) | `VARI` (Varispeed) |
| **`SCL`** | `SCALE` | `SCAL` (`CHR/MIN/DOR/MIX/MAJ/PNT`) | `VMOD` (`PLY/UNI/MJ7..5TH`) | `GLID` (Glide) | `VARI` (Varispeed) |
| **`ARP`** | `ARPEGGIO` | `ARP` (`OFF/UP/DN/UD/RND/BOC`) | `BPM` (50–160) | `SWNG` (Swing) | `VMOD` (Voice Mode) |
| **`GLO`** | `1/2 ATMO` | `FMOD` (`VNL/RAN/SWR/16M/WND/VHS`) | `FLVL` (Field Level) | `DRON` (VHS Drone) | `VOL` (Master Vol) |
| **`GLO`** | `2/2 GLOB` | `DPIT` (Drone Pitch) | `NOIS` (Osc Pink Noise) | `POST` (Post/Pre Rev) | `MDIA` (Media EQ) |

### Synth Engines & Effects Reference
- **Layer A (10 Vintage Analog Waves):** `SAW`, `PLS` (PWM), `TRI`, `S+T` (SH-101), `2SW` (Prophet Dual Saw), `SP3` (Super-3), `SNC` (Analog Sync), `WEP` (Worn Rhodes/EP), `C70` (Yamaha CS-70M Brass), `RMD` (Geogaddi Ring-Mod).
- **Layer B (10 Haunted / Acoustic / Vocal Engines):** `FM` (DX7 Warm FM), `FLT` (Mellotron/NFB Flute), `ORG` (70s Farfisa Organ), `STR` (Solina Strings), `BEL` (Glass Bell), `VOX` (Formant Choir `OO→AA→EE→MM` via `COLR`), `GTR` (Nylon Guitar), `S1K` (12-bit S1000 Brass), `HPN` (Warped Felt/Honky Tape Piano), `REC` (1970s School Recorder).
- **4 Filters:** `L24` (24 dB Ladder), `L12` (12 dB CS-70M), `B12` (12 dB Radio Bandpass), `DUL` (24 dB LPF + Resonant 12 dB HPF).
- **5 Mod FX:** `CHR` (Juno-60 Chorus), `PHS` (4-Stage Small Stone Phaser), `ENS` (Solina Ensemble), `FLG` (Vintage Tape/Electric Mistress Flanger), `VBR` (Boss VB-2 Warped Vinyl Vibrato).
- **6 Psychedelic Delays:** `TAP` (Space Echo), `BBD` (Dark Analog), `REV` (Windowed Backmasking Reverse), `HLF` (Half-Speed -1 Oct), `SHM` (Ping-Pong Shimmer +1 Oct), `FRZ` (Infinite Ambient Freeze Cloud).
- **5 Vintage Playback Media EQs:** `FLT` (Flat), `VHS` (VHS Hi-Fi/LP), `NFB` (16mm Optical Film), `AM` (Transistor Radio), `CAS` (Ferric Type-I Cassette).
- **6 Field Atmospheres (Post-FX, clean `0%` default):** `VNL` (Vinyl+Hiss), `RAN` (Rain on Tape), `SWR` (Numbers Station Shortwave), `16M` (18fps 16mm Projector), `WND` (Scottish Highlands Wind/Sea), `VHS` (Late-Night VHS Tracking + 60 Hz CRT Hum).

---

## 4. All 128 Built-In Presets (8 Banks × 16)

Turn **`ALGORITHM`** to jump banks **`A`–`H`**, turn **`PRESETS`** to browse all 128 patches, or tap **`SEQ`** for a fresh musical random patch!

### Bank A (`A01`–`A16`) — *Music Has the Right to Children*
`A01 Olson VHS` · `A02 Roygbiv SH` · `A03 Turquoise` · `A04 Aquarius Bs` · `A05 Eagle Mind` · `A06 Telephasic` · `A07 Sixtyten` · `A08 Kaini Rec` · `A09 Wildlife` · `A10 Open Light` · `A11 Pete Alone` · `A12 Happy Cycl` · `A13 Rue Whirl` · `A14 Smokes Qty` · `A15 Important` · `A16 Bocuma Flt`

### Bank B (`B01`–`B16`) — *Geogaddi & Occult*
`B01 Music Math` · `B02 1969 Choir` · `B03 1969 Organ` · `B04 Julie Candy` · `B05 Gyroscope` · `B06 Sunshine Rc` · `B07 Dawn Half` · `B08 Backmask` · `B09 Horizon Rdr` · `B10 A Is To B` · `B11 Alpha Omega` · `B12 Corsair Drn` · `B13 Friendly St` · `B14 Redpoint` · `B15 Dandelion` · `B16 Feel Sky`

### Bank C (`C01`–`C16`) — *The Campfire Headphase*
`C01 Dayvan Str` · `C02 Peacock Flt` · `C03 Chromakey` · `C04 Satellite G` · `C05 Saturday Sn` · `C06 84 Pontiac` · `C07 Oscar RedEy` · `C08 Slow Bird` · `C09 Compound Ey` · `C10 Farewell Fr` · `C11 Macquarie` · `C12 Sherbet Hd` · `C13 Moment Clr` · `C14 Const Chrom` · `C15 Rainbow Vn` · `C16 Ataronchrn`

### Bank D (`D01`–`D16`) — *Tomorrow's Harvest*
`D01 Reach Dead` · `D02 Cold Earth` · `D03 Jacquard` · `D04 White Cycl` · `D05 Sick Times` · `D06 Palace Posy` · `D07 New Seeds` · `D08 Come 2 Dust` · `D09 Sundown Pad` · `D10 Semena Mrtv` · `D11 Gemini Brs` · `D12 Nothing Rl` · `D13 Split Inf` · `D14 Uritual` · `D15 Collapse` · `D16 Telepath`

### Bank E (`E01`–`E16`) — *Hi Scores, Twoism, Beautiful Place & Trans Canada*
`E01 Balloon Key` · `E02 Nlogax 96` · `E03 June 9th` · `E04 Seeya Later` · `E05 Twoism Pad` · `E06 Melissa Jc` · `E07 Sixtyniner` · `E08 Iced Cooly` · `E09 Kid 4 Today` · `E10 Amo Bishop` · `E11 Beaut Place` · `E12 Zoetrope` · `E13 Left Side` · `E14 Skyliner` · `E15 Telegraph` · `E16 Coke Sign`

### Bank F (`F01`–`F16`) — *SH-101 / CS-70M / Prophet Analog Lab*
`F01 SH101 SubBs` · `F02 SH101 Lead` · `F03 CS70M Swell` · `F04 Prophet Pad` · `F05 ProOne Plk` · `F06 Hollow Tri` · `F07 Juno 60 Pad` · `F08 Super3 Wash` · `F09 Sync Slicer` · `F10 RingMod Bel` · `F11 Worn Rhodes` · `F12 Acid 101` · `F13 Dusty Arp` · `F14 Tape Poly6` · `F15 Flanger Pad` · `F16 Seasick Saw`

### Bank G (`G01`–`G16`) — *Mellotron, Flutes, Choirs, Pianos & Guitars*
`G01 NFB Flute` · `G02 School Rec` · `G03 Felt Piano` · `G04 Honky VHS` · `G05 Choir OOH` · `G06 Choir AAH` · `G07 Choir EEH` · `G08 Nylon Folk` · `G09 Warped Gtr` · `G10 Farfisa 72` · `G11 Harmonium` · `G12 Solina Str` · `G13 DX7 Ghost` · `G14 Glass Harm` · `G15 S1000 Horn` · `G16 Tape Harp`

### Bank H (`H01`–`H16`) — *VHS Archive, Reverse, Freeze, Drones & Chords*
`H01 1978 Attic` · `H02 NFB 16mm` · `H03 Numbers SW` · `H04 Highlands` · `H05 Rain Study` · `H06 VHS Track` · `H07 Freeze Cld` · `H08 Backmask 2` · `H09 Half Melt` · `H10 Jet Flang` · `H11 VB2 Warble` · `H12 432Hz Tape` · `H13 AM Memory` · `H14 Mono 1974` · `H15 Sub Horizn` · `H16 Endless Shm`

---

## 5. MIDI Implementation (USB-C & 3.5 mm TRS MIDI IN)

| MIDI Message | Function |
| --- | --- |
| **Note On / Off** | Velocity-sensitive playback (amplitude + filter) |
| **Pitch Bend** | ±2 semitones |
| **Program Change (`0–127`)** | Selects all **128 presets (`A01`–`H16`)** 1-to-1 |
| **CC 1 (Mod Wheel)** | **`Tape AGE!`** master nostalgia macro |
| **CC 7** | Master Volume |
| **CC 20 – CC 23** | Controls **`K1`–`K4`** on the currently selected page |
| **CC 64** | Sustain pedal |
| **CC 71 / CC 74** | Filter Resonance / Filter Cutoff |
| **CC 91 / CC 93** | Reverb Mix / Mod FX Mix |
| **CC 120 / CC 123** | All Sound Off / Panic |

---

## 6. Quick Sound-Design Tips

- **Instant Vintage Tape Brake:** Hold a chord on `A01` or `H01` and press & hold **`PLAY`** — the whole tape deck (reverb & delay included!) winds down like a dying reel-to-reel motor, then spools back up when released.
- **True *Geogaddi* Backmasking:** On **`ENV 2/2`** turn up **`SWEL`**, and on **`FX 3/5`** set **`DMOD`** to **`REV`** — every note blooms backwards and echoes in reverse.
- **1974 NFB Documentary in 3 Seconds:** Go to **`FX 5/5: MEDIA`**, set **`MDIA`** to **`NFB`** (or **`AM`**), dial **`WIDE`** to `0%` (true mono), and set **`VARI`** to `-25` cents.
- **Choir Vowel Morph:** Load `B02 1969 Choir` or `G05 Choir OOH`, press **`EDIT`** twice (`OSC B`), and sweep **`KNOB 2` (`COLR`)** smoothly through `OOH → AAH → EEH → MMM`.
- **Endless Inspiration:** Tap **`SEQ`** anytime for a brand-new, noise-free, playable Boards of Canada patch — tap **`SAVE`** to jump back to your preset.

---

## 7. Installing, Updating & Recovery

- **One-Click Web Install:** Use **The Firmware Hub** (`https://thefirmwarehub.com/`) in Chrome or Edge over USB-MIDI.
- **Command-Line Install:**
  ```bash
  python3 fm1_base/firmware/bsp/tools/fm1_install.py hexagon78.fwsc
  ```
- **Switching Back to Stock V15 or Another Custom Firmware:** Hexagon-78 includes the full USB-MIDI OTA update loader (`FM-1_778`, supporting both P25Q80 `0x856014` and UC25HQ80 `0xB36014` flash chips), so you can flash away anytime with the same installer.
- **Emergency Recovery (UBOOT):** Hold **`OCT-` + `OCT+`** together for **5 seconds**. A built-in boot-loop guard also enters safe UBOOT automatically after two failed boots.

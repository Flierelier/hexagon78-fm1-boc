# Hexagon-78 ENCYCLOPEDIA — Gebruikershandleiding (M-VAVE FM-1)

**Hexagon-78 ENCYCLOPEDIA** is een puur op klank gerichte 6-stemmige (8-stemmig op macOS) dual-layer Boards of Canada polysynth-firmware voor de **M-VAVE FM-1** (JieLi AC791N). De drum-engine is volledig verwijderd zodat 100% van de DSP-kracht, SRAM en Flash naar synthese, authentieke tape/VHS-effecten en **128 Boards of Canada presets in 8 banken (`A01`–`H16`)** gaat.

---

## 1. Het Scherm (240×240 Retro NFB Display)

Het scherm is opgebouwd in vier zones:

1. **Bovenbalk (Title Card)**
   - **Links**: Huidige preset-code & naam (bijv. `A01 OLSON VHS`).
   - **Midden**: Era-/categorie-badge (`MHTRTC`, `GEOGADDI`, `CAMPFIRE`, `HARVEST`, `HISCORES`, `TWOISM`, `COUNTRY`, `TRANSCAN`, `ANALOG`, `ACOUSTIC`, `ARCHIVE`, `AMBIENT`, `FX`).
   - **Rechts-midden**: 6 stem-LEDs op de FM-1 (oranje = actieve stem).
   - **Uiterst rechts**: Stereo piek-VU meters (L/R).
2. **Statusbalk**
   - **Links**: Actieve pagina (`P1:PERFORMANCE` t/m `P10:MEDIA & ARP`).
   - **Rechts**: **`BRAKE!`** (rood wanneer je `PLAY` ingedrukt houdt voor de Tape Motor Brake), **`AP` + BPM** als de arpeggiator loopt, óf de actieve **Media EQ-badge** (`VHS` / `NFB` / `AM` / `CAS`) + octaaf, en uiterst rechts het **live CPU-percentage (`XX%`)** van de audio-engine.
3. **Middensectie**
   - **Links**: Live turquoise oscilloscoop van de master-uitgang.
   - **Rechts**: Geanimeerd **cassette/VHS-deck** — de spoelen draaien en wobbelen fysiek mee met de Wow & Flutter én remmen zichtbaar af tot stilstand wanneer je de **Tape Motor Brake** indrukt! Onder de spoelen staat de **`AGE`**-balk (0–99), met **`DRP`** bij tape-dropouts en **`BRK`** tijdens het remmen.
4. **Onderste 2 rijen — 7 Parameterkaarten**
   - **Bovenste rij (4 kaarten)**: gekoppeld aan **`KNOB 1`**, **`KNOB 2`**, **`KNOB 3`**, **`KNOB 4`**.
   - **Onderste rij (3 kaarten)**: gekoppeld aan **`SELECT`**, **`ALGORITHM`**, **`PRESETS`**.
   - *Let op:* Op Pagina 1 (`PERF`) bladert de **`PRESETS`**-encoder rechtstreeks door alle **128 presets** (`A01`–`H16`).

---

## 2. Bediening op de M-VAVE FM-1 Hardware

### Knoppen (14 stuks)

| Knop op FM-1 | Functie in Hexagon-78 |
| --- | --- |
| **`HOME`** | Ga naar **Pagina 1: `PERF`** (Performance macros). *Houd `HOME` ingedrukt + draai `SELECT` om door alle 10 pagina's te scrollen.* |
| **`EDIT`** | Wisselt tussen **Pagina 2: `OSCA`** (10 Analog Waves) en **Pagina 3: `OSCB`** (10 Haunted/Acoustic/Vocal Engines) |
| **`SCL`** | Ga naar **Pagina 4: `FILT`** (Multi-mode Filter & Drive) |
| **`ENV`** | Ga naar **Pagina 5: `ENV`** (Amp & Filter Envelopes) |
| **`LFO`** | Ga naar **Pagina 6: `MOD`** (LFOs, Glide, Voice/Chord Mode & Drift) |
| **`FX`** | Wisselt tussen **Pagina 7: `TAPE`** (Cassette/VHS/Lo-Fi) en **Pagina 8: `FX`** (5 Mod FX / 6 Delays / Hall Reverb) |
| **`GLO`** | Ga naar **Pagina 9: `ATMO`** (6 Field Recordings, VHS Drone & Tape Order) |
| **`ARP`** | Ga naar **Pagina 10: `BOC`** (Vintage Media EQ, Stereo Width, Varispeed, Backwards Swell & Arpeggiator) |
| **`SEQ`** | **Bank-switch**: springt direct naar de volgende presetbank (**A → B → C → D → E → F → G → H**) |
| **`SAVE`** | **Scale Quantizer**: wisselt de toonladder op de 27 toetsen (`Chromatic`, `Minor`, `Dorian`, `Mixolydian`, `Major`, `Pentatonic`) |
| **`PLAY` (ingedrukt houden)** | **Live Tape Motor Brake!** Remt de master-bandrecorder in realtime af tot een trage vinyl/tape power-down; loslaten spoelt het bandje met een lichte pitch-opstart weer op snelheid |
| **`REC`** | Schakelt **Tape Machine Post-Reverb (`PST`) ↔ Pre-Reverb (`PRE`)** |
| **`OCT-` / `OCT+`** | Verschuift het klavier van `-2` tot `+2` octaven |
| **`OCT-` + `OCT+` (5 sec)** | **Veilige UBOOT-modus** voor herstel / firmware-updates |

### Draaiknoppen (7 Encoders + Master Pot)

- **`MASTER` (potentiometer)**: Analoge volume-taper voor speaker & koptelefoon.
- **`KNOB 1` t/m `KNOB 4`**: Sturen altijd de bovenste 4 parameterkaarten op het scherm.
- **`SELECT`**: Stuurt de kaart linksonder (Encoder 5). Met `HOME` ingedrukt scrollt hij door alle 10 pagina's.
- **`ALGORITHM`**: Stuurt de kaart middenonder (Encoder 6).
- **`PRESETS`**:
  - Op **Pagina 1 (`PERF`)**: bladert direct door alle **128 presets** (`A01`–`H16`).
  - Op **Pagina 2–10**: stuurt de kaart rechtsonder (Encoder 7).

### 27 Aanraaktoetsen
- Bespeel het klavier direct polyfoon (6 stemmen op FM-1), in **Unison Mono**, of met **1-finger BoC Chords** (`MJ7`, `MN9`, `SU2`, `AD9`, `M11`, `5TH` op Pagina 6 `MOD` → `VMOD`).
- Elke ingedrukte toets licht zijn eigen middelste LED op.

---

## 3. Overzicht van alle 10 Parameterpagina's

### Pagina 1 — `PERF` (`HOME`)
| Encoder | Kaart | Parameter | Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `CUT` | Filter Cutoff | Hoofd-cutoff van het actieve filter |
| KNOB 2 | `RESO` | Filter Resonance | Resonantie tot aan zelf-oscillatie |
| KNOB 3 | `LMIX` | Layer A/B Mix | `0%` = alleen Analoog (A), `100%` = alleen Haunted/Acoustic (B) |
| KNOB 4 | `DRFT` | Voice Drift | Per-stem analoge toonhoogte- en filter-instabiliteit |
| SELECT | `AGE!` | **Tape AGE Macro** | **Hoofd-nostalgieknop**: draait Wow, Flutter, Hiss, Sat, Oxide en Dropouts tegelijk open |
| ALGO | `DMIX` | Delay Mix | Mengverhouding van de Tape / BBD / Reverse / Half-Spd / Shimmer / Freeze delay |
| PRESETS | *(Preset)* | **Preset Browser** | Bladert door alle 128 presets (`A01`–`H16`) |

### Pagina 2 — `OSCA` (`EDIT` 1×) — 10 Vintage Analog Waves
| Encoder | Kaart | Parameter | Waarden / Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `WAVE` | Osc A Golfvorm | `SAW`, `PLS` (PWM), `TRI`, `S+T` (SH-101), `2SW` (Dual Saw), `SP3` (Super-3), `SNC` (Analog Sync), `WEP` (Worn Rhodes/EP), **`C70`** (Yamaha CS-70M Brass), **`RMD`** (Geogaddi Ring-Mod) |
| KNOB 2 | `DTUN` | Detune | Ontstemming tussen de analoge oscillatoren (of Ring-Mod ratio bij `RMD`) |
| KNOB 3 | `SUB` | Sub Level | Warme `-1 oct` sub-oscillator (sinus/blok mix) |
| KNOB 4 | `PWM` | PWM / Shape | Pulsbreedte, Sync-sweep, CS-70M bite of Ring-Mod diepte |
| SELECT | `NOIS` | Pink Noise | Warme analoge roze ruis (per stem) |
| ALGO | `OCTA` | Osc A Octave | `-2` t/m `+2` octaven |
| PRESETS | `SAG` | Pitch Sag | Klassieke tape-start / Mellotron pitch-droop bij noot-aanslag |

### Pagina 3 — `OSCB` (`EDIT` 2×) — 10 Haunted / Acoustic / Vocal Engines
| Encoder | Kaart | Parameter | Waarden / Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `MODE` | Layer B Engine | `FM` (DX7 Warm FM), `FLT` (Mellotron/NFB Flute), `ORG` (70s Farfisa Organ), `STR` (Solina Strings), `BEL` (Glass Bell), `VOX` (Formant Choir `OO-AA-EE-MM`), `GTR` (Campfire Nylon Guitar), `S1K` (12-bit S1000 Brass), **`HPN`** (Warped Felt/Honky Tape Piano), **`REC`** (1970s School Recorder) |
| KNOB 2 | `COLR` | Color / Vowel | FM-ratio, orgel-drawbars, piano-ontstemming of **klinker-morph (`OO→AA→EE→MM`)** bij `VOX` |
| KNOB 3 | `INDX` | Harm / Index | FM-modulatie-index, piano-hamerhardheid, boventonen of pluck-helderheid |
| KNOB 4 | `FDBK` | Fdbk / Grit | FM-feedback, honky-tonk detune (`HPN`), orgel-drive, formant-Q of S1000 bit-grit |
| SELECT | `AIR` | Air / Chiff | Fluit-/blokfluit-adem, koor-lucht, vilt-hamer of gitaarkast-resonantie |
| ALGO | `OCTB` | Osc B Octave | `-2` t/m `+2` octaven |
| PRESETS | `LMIX` | Layer A/B Mix | Balans tussen Layer A en Layer B |

### Pagina 4 — `FILT` (`SCL`) — Multi-Mode Filter
| Encoder | Kaart | Parameter | Waarden / Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `FTYP` | Filter Type | `L24` (24 dB Ladder), `L12` (12 dB CS-70M), `B12` (12 dB Radio Bandpass), `DUL` (24 dB LPF + resonant 12 dB HPF) |
| KNOB 2 | `CUT` | Cutoff | Filter-afsnijfrequentie (36 Hz – 15.8 kHz) |
| KNOB 3 | `RESO` | Resonance | Resonantie met bas-compensatie |
| KNOB 4 | `FENV` | Filt Env Amt | `-99` t/m `+99` filter-envelope diepte |
| SELECT | `DRIV` | Filter Drive | Warme saturatie vóór het filter |
| ALGO | `HPF` | HPF Cutoff | 12 dB High-Pass (18 Hz – 2.6 kHz) voor luchtige pads |
| PRESETS | `KTRK` | Keytrack | Filter volgt de toonhoogte op het klavier |

### Pagina 5 — `ENV` (`ENV`) — Amp & Filter Envelopes
- **KNOB 1–4**: `A.AT` (Amp Attack), `A.DC` (Amp Decay), `A.SU` (Amp Sustain), `A.RL` (Amp Release)
- **SELECT / ALGO / PRESETS**: `F.AT` (Filt Attack), `F.DC` (Filt Decay), `F.RL` (Filt Release)

### Pagina 6 — `MOD` (`LFO`) — LFOs, Glide & Voice/Chord Modes
| Encoder | Kaart | Parameter | Waarden / Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `L1RT` | LFO1 Rate | 0.04 Hz – 17 Hz |
| KNOB 2 | `L1DP` | LFO1 Depth | Modulatiediepte |
| KNOB 3 | `L1DS` | LFO1 Dest | `PIT` (Pitch), `FLT` (Filter), `PWM`, `FMX` (Layer B Index), `TRM` (Tremolo) |
| KNOB 4 | `L2RT` | LFO2 Rate | Organische random-walk drift-LFO snelheid |
| SELECT | `GLID` | Glide / Porta | Portamento tussen noten (ideaal voor *Roygbiv* / *Aquarius*) |
| ALGO | `VMOD` | Voice Mode | `PLY` (6-voice Poly), `UNI` (3-osc Unison Mono), `MJ7`, `MN9`, `SU2`, `AD9`, `M11`, `5TH` (1-finger BoC chords!) |
| PRESETS | `DRFT` | Voice Drift | Per-stem analoge instabiliteit |

### Pagina 7 — `TAPE` (`FX` 1×) — Cassette / VHS / Lo-Fi Machine
| Encoder | Kaart | Parameter | Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `AGE!` | **Tape AGE** | Master nostalgie-macro (0% schoon analoog → 100% 1978 zolder-VHS) |
| KNOB 2 | `WOW` | Tape Wow | Langzame pitch-drift & stereo azimuth head-skew |
| KNOB 3 | `FLUT` | Tape Flutter | Snellere capstan-motor jitter |
| KNOB 4 | `TSAT` | Tape Sat | Asymmetrische magnetische tape-saturatie & lijmcompressie |
| SELECT | `OXID` | Oxide Warmth | 90 Hz head-bump + 2-polige hoge-tonen tape roll-off |
| ALGO | `DROP` | Dropouts | Willekeurige korte tape-slijtage dips in volume & hoog |
| PRESETS | `LOFI` | S1000 Lo-Fi | Sample-rate decimatie & bit-depth reductie met warm post-filter |

### Pagina 8 — `FX` (`FX` 2×) — 5 Mod FX, 6-Mode Delay & Reverb
| Encoder | Kaart | Parameter | Waarden / Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `MTYP` | Mod FX Type | `CHR` (Juno-60 Chorus), `PHS` (4-Stage Small Stone Phaser), `ENS` (Solina Ensemble), **`FLG`** (Vintage Tape / Electric Mistress Flanger), **`VBR`** (Boss VB-2 Warped Vinyl Vibrato) |
| KNOB 2 | `MMIX` | Mod FX Mix | Mengverhouding van de gekozen Mod FX |
| KNOB 3 | `DMOD` | Delay Mode | `TAP` (Space Echo), `BBD` (Dark Analog), **`REV`** (Backmasking Reverse), **`HLF`** (Half-Speed -1 oct), **`SHM`** (Ping-Pong Shimmer +1 oct), **`FRZ`** (Infinite Ambient Freeze Cloud!) |
| KNOB 4 | `DTIM` | Delay Time | 45 ms – 700 ms (bepaalt ook de grain-/wolk-lengte van `REV`/`HLF`/`SHM`/`FRZ`) |
| SELECT | `DFBK` | Delay Fdbk | Feedback met warme saturatie & bandpass in de loop |
| ALGO | `RSIZ` | Reverb Size | Grootte / decay van de Dark Vintage Hall |
| PRESETS | `RDMP` | Reverb Damp | Hoge-tonen demping in de galm |

### Pagina 9 — `ATMO` (`GLO`) — 6 Field Recordings, VHS Drone & Global
| Encoder | Kaart | Parameter | Waarden / Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `FMOD` | Field Mode | `VNL` (Vinyl + Hiss + 50 Hz hum), `RAN` (Rain on Tape), `SWR` (Numbers Station Shortwave Radio), `16M` (16mm NFB Film Projector), **`WND`** (Scottish Highlands Wind & Sea), **`VHS`** (Late-Night VHS Tracking Buzz + 60 Hz CRT Hum) |
| KNOB 2 | `FLVL` | Field Level | Volume van de doorlopende sfeerrand |
| KNOB 3 | `DRON` | VHS Drone | Volume van de 3-osc + bandpass shortwave drone |
| KNOB 4 | `DPIT` | Drone Pitch | `0%` = volgt automatisch je laatst gespeelde grondtoon; `>5%` = handmatig C2–C5 |
| SELECT | `POST` | Tape Order | `PST` = Tape vervormt ook de galm (echte BoC-cassette); `PRE` = Tape vóór de galm |
| ALGO | `VELF` | Vel → Filter | Hoe sterk MIDI-aanslag het filter opent |
| PRESETS | `VOL` | Master Vol | Software-uitgangsniveau (naast de fysieke MASTER pot) |

### Pagina 10 — `BOC` (`ARP`) — Vintage Playback Media, Varispeed, Swell & Arp
| Encoder | Kaart | Parameter | Waarden / Omschrijving |
| --- | --- | --- | --- |
| KNOB 1 | `MDIA` | **Media EQ** | Emuleert het fysieke afspeelmedium: `FLT` (Flat Analoog), **`VHS`** (VHS Hi-Fi/LP), **`NFB`** (16mm NFB Optische Filmband), **`AM`** (AM/Transistorradio), **`CAS`** (Type-I Ferric Cassette) |
| KNOB 2 | `WIDE` | Stereo Width | `0%` = authentieke jaren '70 mono film-/radiomix ↔ `100%` = breed stereo |
| KNOB 3 | `VARI` | **Varispeed** | `-50` t/m `+50` cents meester-bandverstemming (bijv. `-32` voor 432 Hz of vertraagde VHS-stemming!) |
| KNOB 4 | `SWEL` | **Rev Swell** | Concaaf "omgekeerd bandje" opzwel-karakter op elke noot-attack (ideaal bij *Geogaddi* pads & reverse delay) |
| SELECT | `ARP` | Arp Mode | `OFF`, `UP`, `DN`, `U/D`, `RND`, **`BOC`** (gesyncopeerd gehumaniseerd BoC-patroon) |
| ALGO | `BPM` | Arp BPM | 50 – 160 BPM |
| PRESETS | `SWNG` | Arp Swing | Losse jaren '90 swing & micro-timing drift |

---

## 4. Alle 128 Presets (8 Banken × 16)

Druk op **`SEQ`** om snel door Bank **A → B → C → D → E → F → G → H** te springen, of draai op **`HOME`/`PERF`** aan **`PRESETS`** om door alle 128 patches te bladeren.

### Bank A (`A01`–`A16`) — *Music Has the Right to Children*
- `A01 Olson VHS` — Warme opzwellende Super-3 + Solina VHS-akkoorden
- `A02 Roygbiv SH` — Klassieke SH-101 saw/tri bass-lead op cassette
- `A03 Turquoise` — Kristallijne glass-bell + warme driehoek-pad
- `A04 Aquarius Bs` — Rubbery unison SH-101/Pro-One funk-bas
- `A05 Eagle Mind` — S1000 brass + dual-filter + Small Stone phaser
- `A06 Telephasic` — Bandpass vocal-choir + lo-fi S1000 + VHS EQ
- `A07 Sixtyten` — Donkere verzadigde CS-70M brass + FM synth
- `A08 Kaini Rec` — 16mm school-recorder + **BoC Broken-Step Arp**
- `A09 Wildlife` — 1-finger `Maj7` CS-70M + recorder + **16mm projector**
- `A10 Open Light` — Hemelse Solina ensemble + **Octave Shimmer** pad
- `A11 Pete Alone` — Analoge + Mellotron fluit met VB-2 vibrato & BBD echo
- `A12 Happy Cycl` — Gefilterde koor/saw met LFO filter-sweep
- `A13 Rue Whirl` — PWM + Farfisa orgel door vintage **Tape Flanger**
- `A14 Smokes Qty` — Zwevende tri + **Felt Tape Piano** op oude cassette
- `A15 Important` — CS-70M + koor met **VHS Tracking Static**
- `A16 Bocuma Flt` — Intieme houtige Mellotron fluit (`-12c` varispeed)

### Bank B (`B01`–`B16`) — *Geogaddi & Occult*
- `B01 Music Math` — Zwaar ontstemde zeezieke akkoorden + S1000 VHS haze
- `B02 1969 Choir` — Spookachtig formant-koor + Small Stone phaser
- `B03 1969 Organ` — Occult jaren '70 Farfisa orgel op cassette
- `B04 Julie Candy` — Ontstemde school-recorder met diepe tape-dropouts
- `B05 Gyroscope` — **Ring-Mod** + glass-bell + **Shortwave Radio** & AM EQ
- `B06 Sunshine Rc` — Dual-saw + recorder door langzame phaser
- `B07 Dawn Half` — Orgel/pad met **Half-Speed (-1 oct) tape loop**
- `B08 Backmask` — Mellotron fluit + **Backwards Swell** + **Reverse Delay**
- `B09 Horizon Rdr` — Desolate melancholische vignette-synth met hoge drift
- `B10 A Is To B` — Spook-koor + **Reverse Delay** + Shortwave static
- `B11 Alpha Omega` — Bijtende analoge sync + Farfisa orgel + flanger
- `B12 Corsair Drn` — Eindeloze langzame horizon-pad + diepe VHS-drone
- `B13 Friendly St` — Vervormde EP + Felt Piano + **16mm projector**
- `B14 Redpoint` — Donkere CS-70M + formant-koor door phaser
- `B15 Dandelion` — **Backwards Swell** + **Reverse Delay** VHS-droom
- `B16 Feel Sky` — Warme **Freeze Cloud** + **Highlands Wind**

### Bank C (`C01`–`C16`) — *The Campfire Headphase*
- `C01 Dayvan Str` — Enorme Solina string ensemble + warme analoge bas
- `C02 Peacock Flt` — Iconische houtige NFB/Mellotron fluit + tape echo
- `C03 Chromakey` — Nostalgische EP + FM toetsen met donkere BBD echo
- `C04 Satellite G` — Warme verweerde **Campfire Nylon Guitar** pluck
- `C05 Saturday Sn` — Zonnige 1-finger `Add9` gitaar/synth + phaser
- `C06 84 Pontiac` — Klassieke chorus dual-saw + Solina strings
- `C07 Oscar RedEy` — Stevige pulse + S1000 brass door phaser
- `C08 Slow Bird` — Trage fluit/tri pad met **Half-Speed** delay
- `C09 Compound Ey` — Diepe koor + Super-3 ensemble ambient-pad
- `C10 Farewell Fr` — Zachte afscheids-pad met **Octave Shimmer**
- `C11 Macquarie` — 1-finger `Sus2` gitaar/analog pad
- `C12 Sherbet Hd` — PWM-orgel hybride met **Tape Flanger**
- `C13 Moment Clr` — Heldere kristallijne bell-pad + shimmer
- `C14 Const Chrom` — Broken-Step gitaar/EP arpeggio op 84 BPM
- `C15 Rainbow Vn` — Zwevende **Felt Piano** + VB-2 vibrato
- `C16 Ataronchrn` — Zomer-herinnering `Maj7` met **VHS Static** & freeze

### Bank D (`D01`–`D16`) — *Tomorrow's Harvest*
- `D01 Reach Dead` — Dystopische John Carpenter / **CS-70M** dark brass
- `D02 Cold Earth` — Kale woestijn PWM-pad + S&H drift + BBD echo
- `D03 Jacquard` — Sync + FM arpeggio op 112 BPM
- `D04 White Cycl` — Bandpass strings + **Shortwave Radio** & AM EQ
- `D05 Sick Times` — Diepe `-1 oct` bas + donker formant-koor
- `D06 Palace Posy` — **Ring-Mod** + S1000 brass + donkere tape drive
- `D07 New Seeds` — Brede Super-3 + FM ensemble pad
- `D08 Come 2 Dust` — 1-finger `DUO-5TH` cinematische power-drone
- `D09 Sundown Pad` — Zeer langzame `MMM`-koor zonsondergang-pad
- `D10 Semena Mrtv` — Donkere half-speed orgel/saw slot-drone
- `D11 Gemini Brs` — Kolossale **CS-70M Brass** opening-fanfare
- `D12 Nothing Rl` — Verweerde **Felt Piano** + **Highlands Wind**
- `D13 Split Inf` — Kille sync + **Tape Flanger** + S1000 lo-fi
- `D14 Uritual` — Spookachtige bandpass **Ring-Mod** + **Freeze Cloud**
- `D15 Collapse` — Zwaar vervormde **Varispeed (`-36c`)** apocalypse-pad
- `D16 Telepath` — Trage occulte **Backwards Swell** + **Shortwave**

### Bank E (`E01`–`E16`) — *Hi Scores, Twoism, Beautiful Place & Trans Canada*
- `E01 Balloon Key` — Versleten vintage Rhodes/Wurlitzer EP + tape wobble
- `E02 Nlogax 96` — Early-90s acid/pulse synth + phaser & grit
- `E03 June 9th` — Warme SH-101 + Solina 1995 rave-nostalgie
- `E04 Seeya Later` — Melancholische cassette-fluit + half-speed echo
- `E05 Twoism Pad` — Brede 1-finger `Min11` verweerde analoge pad
- `E06 Melissa Jc` — Zachte `Add9` gitaar/bell tape-ballad
- `E07 Sixtyniner` — Vroege zware analoge bas + VHS saturatie
- `E08 Iced Cooly` — Groovy SH-101 pulse + BBD slapback
- `E09 Kid 4 Today` — Warme EP + strings met **Rain on Tape**
- `E10 Amo Bishop` — Dual-filter FM-arpeggio op 94 BPM
- `E11 Beaut Place` — 1-finger `Maj7` dromerig koor + ensemble
- `E12 Zoetrope` — Trage zachte **Felt Piano** + **Shimmer** wolk
- `E13 Left Side` — Heldere analoge + S1000 drive-pad
- `E14 Skyliner` — Sprankelende FM/EP keys met **Shimmer** delay
- `E15 Telegraph` — CS-70M + recorder door **AM Radio** & Shortwave
- `E16 Coke Sign` — Nachtelijke **Freeze Cloud** + **VHS CRT Hum**

### Bank F (`F01`–`F16`) — *SH-101 / CS-70M / Prophet Analog Lab*
- `F01 SH101 SubBs` — Pure dikke SH-101 sub-bas (Unison Mono)
- `F02 SH101 Lead` — Klassieke SH-101 pulse/sub glide-lead
- `F03 CS70M Swell` — Authentieke **Yamaha CS-70M** dual-filter brass swell
- `F04 Prophet Pad` — Warme detuned Prophet-5 dual-saw poly-pad
- `F05 ProOne Plk` — Snappy Sequential Pro-One analog pluck
- `F06 Hollow Tri` — Holle analoge driehoek + **VB-2 Vibrato**
- `F07 Juno 60 Pad` — Klassieke PWM-pad met weelderige **Juno Chorus**
- `F08 Super3 Wash` — Enorme 3-osc unison LP12 ambient-wash
- `F09 Sync Slicer` — Bijtende analoge hardsync + BBD echo
- `F10 RingMod Bel` — Metallische analoge **Ring-Mod** klokken
- `F11 Worn Rhodes` — Versleten vintage Rhodes EP + Small Stone phaser
- `F12 Acid 101` — Zure zelf-oscillerende SH-101 resonantie-bas
- `F13 Dusty Arp` — 96 BPM Up/Down analoge arpeggio + tape echo
- `F14 Tape Poly6` — Korg Polysix ensemble-pad op ferric cassette
- `F15 Flanger Pad` — Brede CS-70M pad door **Tape Flanger**
- `F16 Seasick Saw` — Extreem ontstemde Super-3 + **VB-2** + VHS

### Bank G (`G01`–`G16`) — *Mellotron, Flutes, Choirs, Pianos & Guitars*
- `G01 NFB Flute` — Pure 16mm **Mellotron / NFB Flute** + projector
- `G02 School Rec` — Pure jaren '70 plastic **School Recorder** op VHS
- `G03 Felt Piano` — Intieme gedempte **Felt Tape Piano** op cassette
- `G04 Honky VHS` — Verweerde ontstemde **Honky-Tonk VHS Piano** (`-22c`)
- `G05 Choir OOH` — Mellotron koor op `OOH`-klinker + Solina ensemble
- `G06 Choir AAH` — Mellotron koor op `AAH`-klinker + Small Stone phaser
- `G07 Choir EEH` — Etherisch `EEH`-koor + **Octave Shimmer**
- `G08 Nylon Folk` — Warme akoestische **Nylon Guitar**
- `G09 Warped Gtr` — Zeezieke gitaar met **VB-2 Vibrato** & **Reverse**
- `G10 Farfisa 72` — Authentiek 1972 Farfisa combo-orgel + phaser
- `G11 Harmonium` — Warm ademend cassette-harmonium
- `G12 Solina Str` — Pure jaren '70 **Solina String Ensemble**
- `G13 DX7 Ghost` — Vroege-digitale spook-FM (TX81Z / DX7)
- `G14 Glass Harm` — Glasharmonica / kristallijne bell + shimmer
- `G15 S1000 Horn` — Gruizige 12-bit **Akai S1000** tape-hoorn
- `G16 Tape Harp` — Hoge getokkelde tape-harp + shimmer

### Bank H (`H01`–`H16`) — *VHS Archive, Reverse, Freeze, Drones & Chords*
- `H01 1978 Attic` — Extreem verweerde 1-finger `Min9` zolder-VHS (`-28c`)
- `H02 NFB 16mm` — 1-finger `Maj7` educatieve film + **16mm projector** (mono-achtig)
- `H03 Numbers SW` — Bandpass bell + **Reverse Delay** + **Shortwave** & AM EQ
- `H04 Highlands` — 1-finger `Sus2` Schotse Hooglanden + **Wind & Sea**
- `H05 Rain Study` — 1-finger `Min11` EP/Felt Piano met **Rain on Tape**
- `H06 VHS Track` — 1-finger `Maj7` met **VHS Tracking Buzz & 60 Hz CRT Hum**
- `H07 Freeze Cld` — Eindeloze zwevende **Infinite Freeze Cloud** + koor
- `H08 Backmask 2` — **Backwards Swell** + **Reverse Delay** (volledig omgekeerd gevoel)
- `H09 Half Melt` — Gesmolten CS-70M + Felt Piano door **Half-Speed (-1 oct)**
- `H10 Jet Flang` — Diepe **Tape / Electric Mistress Flanger** showcase
- `H11 VB2 Warble` — Zware **Boss VB-2** kromgetrokken vinyl-warble
- `H12 432Hz Tape` — 1-finger `Add9` in warme **432 Hz Varispeed (`-32c`)**
- `H13 AM Memory` — Puur mono **AM Transistorradio** geheugen-piano
- `H14 Mono 1974` — Puur mono **16mm NFB 1974** documentaire-orgel
- `H15 Sub Horizn` — 1-finger `DUO-5TH` sub-horizon + diepe VHS-drone
- `H16 Endless Shm` — Eindeloze 1-finger `Maj7` **Shimmer** + koor + drone

---

## 5. MIDI-besturing (USB-C & 3.5 mm TRS MIDI IN)

Sluit een extern MIDI-klavier, DAW of sequencer aan via USB-C of de 3.5 mm TRS MIDI IN-ingang:

| MIDI-bericht | Functie |
| --- | --- |
| **Note On / Off** | Speelt de synth (met volledige velocity-gevoeligheid op volume & filter) |
| **Pitch Bend** | ±2 halve tonen |
| **Program Change (`0–127`)** | Selecteert direct alle **128 presets** (`A01`–`H16`) 1-op-1! |
| **CC 1 (Mod Wheel)** | **`Tape AGE!`** master nostalgie-macro |
| **CC 7** | Master Volume |
| **CC 20 – CC 26** | Sturen de **7 encoders van de huidige pagina** |
| **CC 64** | Sustain-pedaal |
| **CC 71 / CC 74** | Filter Resonance / Filter Cutoff |
| **CC 91 / CC 93** | Reverb Mix / Mod FX Mix |
| **CC 120 / 123** | All Sound Off / Panic |

---

## 6. Snelle BoC Sound-Design Tips

- **Live Tape Motor Brake (zoals aan het eind van een BoC-track)**: speel een akkoord of houd een noot vast op `H01` of `A01`, en houd **`PLAY`** ingedrukt! De hele bandrecorder (inclusief galm en delay!) remt organisch af naar stilstand en trekt bij het loslaten weer op toonhoogte.
- **Echte *Geogaddi* backmasking**: zet op Pagina 10 (`BOC`) **`SWEL`** op `75%` en op Pagina 8 (`FX`) **`DMOD`** op **`REV`** — elke noot zwelt omgekeerd aan én echoot achterstevoren terug.
- **1974 NFB-documentaire in 1 draai**: zet op Pagina 10 (`BOC`) **`MDIA`** op **`NFB`** (of **`AM`**), draai **`WIDE`** naar `0%` (echt mono) en **`VARI`** naar `-25` cents.
- **Eindeloze ambient tapewolk**: kies `H07 Freeze Cld` (of zet `DMOD` op **`FRZ`**), speel een los akkoord, laat los en speel er een zachte melodie bovenop terwijl de wolk oneindig door de tape-wow blijft golven.
- **Klinkermorph op het koor**: kies `B02 1969 Choir` of `G05 Choir OOH`, druk 2× op `EDIT` (`OSCB`) en draai langzaam aan **`KNOB 2` (`COLR`)** om van `OOH → AAH → EEH → MMM` te morphen.

---

## 7. Firmware Updaten & Herstel

- **Nieuwe versie flashen over USB-MIDI**:
  ```bash
  python3 fm1_base/firmware/bsp/tools/fm1_install.py build_fm1/hexagon78.fwsc
  ```
- **Terug naar stock M-VAVE firmware of Felucca**: gebruik dezelfde installer (`fm1_install.py` of WebMIDI Installer in Chrome/Edge) met het gewenste `.fwsc`-bestand — Hexagon-78 houdt de OTA-updater (`FM-1_780`) altijd bereikbaar.
- **Noodherstel (UBOOT)**: houd **`OCT-` + `OCT+`** samen **5 seconden** ingedrukt. Bij twee mislukte boots op rij start de FM-1 bovendien automatisch in veilige UBOOT-modus.

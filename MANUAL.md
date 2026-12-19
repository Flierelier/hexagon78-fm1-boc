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
4. **Gids- & Meldingenbalk**
   - Toont altijd de vaste sneltoetsen: `SEL:PG ALG:BNK PRS:PAT SEQ:RND`.
   - Zodra je aan `KNOB 1`–`4` draait of een knop indrukt, toont deze balk direct de volledige naam + waarde (bijv. `K1 FILTER CUTOFF: 52%`, `BANK G: TAPE ACOUSTIC`, `MUSICAL RANDOM PATCH!`, `PRESET RELOADED`, `TAPE MOTOR BRAKE!`).
5. **Onderste rij — 4 Grote `K1`–`K4` Parameterkaarten**
   - 1-op-1 uitgelijnd van links naar rechts met de fysieke knoppen **`KNOB 1`**, **`KNOB 2`**, **`KNOB 3`**, **`KNOB 4`** op de FM-1, met duidelijke `K1`–`K4` badges, maatbalk en grote leesbare waarden.

---

## 2. Bediening op de M-VAVE FM-1 Hardware

### De 7 Draaiknoppen (Altijd Vaste, Voorspelbare Functies!)

| Draaiknop op FM-1 | Functie (werkt op ELKE pagina hetzelfde!) |
| --- | --- |
| **`PRESETS`** | **Bladert altijd door alle 128 presets (`A01`–`H16`)** |
| **`ALGORITHM`** | **Springt altijd door de 8 banken (`A` t/m `H`)** met duidelijke bank-melding op het scherm |
| **`SELECT`** | **Scrollt altijd soepel door alle 20 parameterpagina's** |
| **`KNOB 1` t/m `KNOB 4`** | **Besturen altijd de 4 grote kaarten `K1`, `K2`, `K3`, `K4` onderaan het scherm** |
| **`MASTER` (potmeter)** | Analoog uitgangsvolume voor speaker & koptelefoon |

### De 14 Knoppen (1-op-1 volgens de opdruk op de FM-1)

*Druk nogmaals op dezelfde sectieknop om naar de volgende subpagina binnen die sectie te stappen (bijv. `EDIT 1/5` → `2/5` → …).*

| Knop op FM-1 | Functie in Hexagon-78 |
| --- | --- |
| **`HOME`** | Wisselt tussen **`HOME 1/2: PERF`** (`CUT`, `RESO`, `AGE!`, `RMIX`) en **`HOME 2/2: MIX`** (`LMIX`, `DRFT`, `DMIX`, `MMIX`) |
| **`EDIT`** | Stapt door **Oscillatoren & Filter**: `OSC A` → `OSC B` → `OSC +` → `FILT` → `FILT+` |
| **`ENV`** | Wisselt tussen **`AMP ENV`** (`A`, `D`, `S`, `R`) en **`FILT ENV`** (`F.AT`, `F.DC`, `F.RL`, `SWEL`) |
| **`LFO`** | Wisselt tussen **`LFO MOD`** (`L1RT`, `L1DP`, `L1DS`, `L2RT`) en **`PITCH`** (`GLID`, `DRFT`, `SAG`, `VARI`) |
| **`FX`** | Stapt door **Tape & Effecten**: `TAPE` → `TONE` → `MOD+DL` → `SPACE` → `MEDIA` |
| **`SCL`** | Opent **`SCALE & CHORD`**: `K1 SCAL` (Toonladder), `K2 VMOD` (Poly/Mono/1-Finger Chords), `K3 GLID`, `K4 VARI` |
| **`ARP`** | Opent **`ARPEGGIO`**: `K1 ARP`, `K2 BPM`, `K3 SWNG`, `K4 VMOD` |
| **`GLO`** | Wisselt tussen **`ATMO`** (`FMOD`, `FLVL` field-ruis, `DRON`, `VOL`) en **`GLOB`** (`DPIT`, `NOIS`, `POST`, `MDIA`) |
| **`SEQ`** | **Musical BoC Randomizer!** Genereert met 1 druk een nieuwe, gegarandeerd muzikale en ruisvrije Boards of Canada patch (`VHS PAD`, `101 LEAD`, `16MM FLUTE`, `1969 CHOIR`, `70S ORGAN`, `TAPE KEYS`, `DREAM CLD`, `BOC BASS` of `BOC MORPH` hybride tussen 2 presets) *(de `SEQ`-LED licht op zolang een random patch actief is)* |
| **`SAVE`** | **Reset / Herlaad huidige preset** (maakt draaiknop-wijzigingen direct ongedaan) |
| **`PLAY` (ingedrukt houden)** | **Live Tape Motor Brake!** Remt de master-bandrecorder in realtime af tot stilstand; loslaten spoelt het bandje weer op snelheid |
| **`REC`** | Schakelt **Tape Machine Post-Reverb (`PST`) ↔ Pre-Reverb (`PRE`)** |
| **`OCT-` / `OCT+`** | Verschuift het klavier van `-2` tot `+2` octaven |
| **`OCT-` + `OCT+` (5 sec)** | **Veilige UBOOT-modus** voor herstel / firmware-updates |

### 27 Aanraaktoetsen
- Bespeel het klavier direct polyfoon (6 stemmen op FM-1), in **Unison Mono**, of met **1-finger BoC Chords** (`MJ7`, `MN9`, `SU2`, `AD9`, `M11`, `5TH` onder **`SCL` → `K2 VMOD`**).
- Elke ingedrukte toets licht zijn eigen middelste LED op.

---

## 3. Overzicht van alle 20 Parameterpagina's (`K1`–`K4`)

| Knop | Pagina | `K1` | `K2` | `K3` | `K4` |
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

- **Layer A (10 Waves)**: `SAW`, `PLS`, `TRI`, `S+T` (SH-101), `2SW` (Dual Saw), `SP3` (Super-3), `SNC` (Analog Sync), `WEP` (Worn EP), `C70` (Yamaha CS-70M Brass), `RMD` (Geogaddi Ring-Mod).
- **Layer B (10 Engines)**: `FM` (DX7 Warm FM), `FLT` (Mellotron Flute), `ORG` (70s Farfisa Organ), `STR` (Solina Strings), `BEL` (Glass Bell), `VOX` (Formant Choir `OO-AA-EE-MM`), `GTR` (Nylon Guitar), `S1K` (12-bit S1000 Brass), `HPN` (Warped Felt/Honky Tape Piano), `REC` (1970s School Recorder).
- **Ruisvrij standaard**: `FLVL` (Field Level) en `DRON` (VHS Drone) staan op gewone presets op `0%` (volledig stil in rust) en lopen ná de galm/delay, zodat je zelf met **`GLO` → `K2 FLVL`** precies kiest hoeveel vinyl, regen, shortwave, 16mm-projector, wind of VHS-sfeer je wilt toevoegen.

---

## 4. Alle 128 Presets (8 Banken × 16)

Draai aan **`ALGORITHM`** om direct tussen Bank **A → B → C → D → E → F → G → H** te springen, draai aan **`PRESETS`** om door alle 128 patches te bladeren, of druk op **`SEQ`** voor een nieuwe **muzikale random patch**!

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
| **CC 20 – CC 23** | Sturen de **4 `K1`–`K4` knoppen van de huidige pagina** |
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

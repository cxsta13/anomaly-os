# ANOMALY OS 0.7.0 Vintage — test alpha

Base: MIT H1 v0.4.0 by Jake Handy, d239dbf2133ad75c9c4cc6168c5a1ed64f959977. Retains the 12 selected H1 synth engines and preset algorithms, with names REEL, ORBIT, ATOM, PHANTOM, PLASMA, MUTANT, SPRING, MELTDOWN, PARADOX, VENOM, RELIC, CHROME, plus DUB SIREN, SURGE, ANOMALY. Original approved illustrations indexed to 31 colors at 240x240; short title on entry, momentary knob values, audio-reactive lightweight picture motion.

## PC/Mac
Extract the ZIP and open ANOMALY-0.7.0-gfx.html in Chrome or Edge. Activate audio; use computer keys or MIDI USB. For MIDI, if the browser blocks file://, serve via python3 -m http.server 8000 and open localhost:8000. Same WASM DSP as RemoteFM1.

## RemoteFM1
Import anomaly-0.7.0-gfx.rfm1. Software only, ABI-6. Not a hardware flash image. No hardware CPU or memory validation; new artwork uses approx. 865 KB of immutable image data. Fresh settings, no previous state migration.

## Controls
ALGORITHM chooses engine; PRESETS chooses patch. SELECT sets BPM on Home and FX. Tap FX to cycle COLOR / MOTION / ECHO / REVERB. HOME exits. K1..K4 edit current controls. COLOR PREAMP/TUBE/FUZZ/FOLD/COMP retained. CRUSH adds BIT, RATE and MIX; TONE while Color is off adjusts original global tone. MOTION CHORUS/PHASER/FLANGER/VIBRATO/TREMOLO/LESLIE with two rotor speeds, SLOW and FAST. ECHO tape/BBD, free/sync, TIME, FEEDBACK, MIX. REVERB spring/plate/hall, decay/damp/mix. No DECAY effect module; ENV ADSR retained. FX stored per engine (GLOBAL/PLAY FX EACH default, ALL optional). Fixed chain; no reordering editor. Delay/reverb are lightweight approximations, with shared-buffer spillover smoothing rather than separate tails. Longest subdivisions are limited to the delay buffer.
GLO hold: sync options. REC: momentary ANOMALY macro; EDIT+REC: macro settings. SEQ variation; hold larger mutation; HOME+SEQ undo; EDIT+SEQ random configuration. PLAY latch; OCT only octave; Tap ARP for H1, hold 450 ms to toggle Strum (35 ms nominal per note, input order). No recording/capture or motion recording. SAVE long resets patch. HOME long panic.
Dub starts from MIDI note, ceiling in Hz; at higher MIDI notes than ceiling the MIDI note remains the lower bound. Surge rises while held and impacts/falls on release with independent times. Sounds require listening and refinement.

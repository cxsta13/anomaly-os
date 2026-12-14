# ANOMALY OS 0.2.0 — native-first RFM1 alpha

A dual-bank monophonic performance sound generator, not a sequencer or groovebox. Original Japanese Radio pixel-art UI and original synthesis. RemoteFM1 is the audition host; the physical firmware port is not yet verified.

## Play

- **SEL (DUB / FX)** switches between independent banks. First six white keys trigger the six timbres in the bank (one voice). DUB: Classic, Wail, Pulse, Sweep, Trill, Unstable. FX: Death Ray, UFO Signal, Radio Static, Cosmic Drop, Black Hole, Sonar.
- Other white keys: trigger current, latch, tap BPM, reset LFO phase, echo throw, freeze, double rate, echo on/off, drift, panic.
- Black keys are momentary performance modifiers: pitch octave up/down, rate x2/half, ring, sample and hold, drive, echo throw, freeze, chaos (rate drift), tape stop.
- Top three encoders: PATCH, PAGE, BPM. K1–4 edit the four displayed parameters. MASTER is global.
- FX cycles ECHO, TAPE, REVERB, DIRT. ENV opens ADSR; LFO cycles LFO1/LFO2/CLOCK; EDIT opens OSC, GLO tap BPM; PLAY triggers current patch; ARP latch; SEQ next page; REC echo throw; HOME panic & return to perform. SAVE persists all 12 patches, current bank/timbre, tempo and volume. OCT +/- doubles/halves frequency.
- MIDI clock (24 pulses/beat) updates global BPM while present. Tap tempo and BPM knob work without external clock. Note input triggers performance pads rather than a chromatic synth.
- Select/last played patch is edited in place. Changes are recalled on returning to each timbre; SAVE commits to emulated flash. Old 0.1 saves are intentionally not compatible.

## Pages
| Page | K1 | K2 | K3 | K4 |
|---|---|---|---|---|
| PERFORM | Pitch Hz | Motion Hz | Depth | Tone |
| OSC (DUB) | Pulse blend | Width | LFO2 amount | Drive |
| OSC (FX) | Wavetable morph | Osc2 blend | Osc2 ratio | Character |
| ADSR | Attack ms | Decay ms | Sustain | Release ms |
| LFO 1 | Shape | Target | Rate Hz | Depth |
| LFO 2 | Shape | Target | Rate Hz | Depth |
| ECHO | Free time / actual synced time | Feedback | Mix | Sync division |
| TAPE | Heads | Wear | Wow | Flutter |
| REVERB | Off/Spring/Plate/Hall | Mix | Decay | Tone |
| DIRT | Drive | Noise | Gate / one shot | Tone |
| CLOCK | LFO1 sync | LFO2 sync | Echo sync | Gate / one shot |

LFO pitch modulation is continuously interpolated in cents, with smooth oscillator-frequency slew. Sine, triangle, ramp, square, sample-and-hold and smooth random; two LFOs can modulate pitch, the other LFO's rate, tone, amplitude or wavetable morph (morph target only applies to FX). Square and S&H transitions are deliberately abrupt. Rate knob is ignored when that LFO uses rhythmic sync. Dub has dedicated pulse oscillator, PWM, drift, asymmetrical sweeps, saturated output; not component-accurate hardware emulation.

Delay is a mono three-head selectable approximation of tape echo with feedback saturation, wow/flutter and bandwidth loss. The longest read head is synced; other heads are 2/3 and 1/3 of this time. Maximum is 1.48 s (clamped longer divisions display actual time). Turning TIME returns to free mode. One shared, half-rate multi-mode algorithmic reverb uses different line lengths, diffusers and damping. Switching reverb types clears the prior reverb tail. FX settings are stored individually rather than instantiating twelve processing chains.

## Budget and build

44.1 kHz mono, fixed-point audio, control update every 16 samples, 22.05 kHz effects. 89,836-byte portable DSP state on native test host, approximately the same as 0.1.1. Wave ROM is five harmonic frames × four bandlimits × 128 samples (5 KiB); no dynamic DSP allocation. Patch cache is 816 bytes. The host-only LCD, flash and arena are not hardware requirements. CPU load, available hardware RAM, audio I/O and actual audio fidelity must be measured on the physical FM1.

```sh
cc -std=c11 -O2 -fsanitize=undefined native/dsp.c native/params.c native/test.c -o /tmp/anomaly-test
/tmp/anomaly-test
bash native/build.sh
```

CI validates ABI6 in Node and unmodified upstream wasm3 0.5.0; compressed relocations are essential. Import the .rfm1 into RemoteFM1 only; never flash it onto hardware. Start at low volume. Format: https://github.com/Quixotic7/RemoteFM1IOS/blob/main/docs/RFM1-FORMAT.md

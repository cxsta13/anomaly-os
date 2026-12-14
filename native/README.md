# ANOMALY OS 0.3.0 — performance sound terminal

RemoteFM1 alpha, native-first original fixed-point synthesis, not a physical FM-1 package. No capture/recorder, tracks, sample library or rhythm sequencer.

## Two modes
REC (tap) switches SFX / SYNTH. Hold REC in synth for ANOMALY.
- SFX: white keys 1–8 select DUB, COSMIC, SIGNAL, MACHINE, GLITCH, VOID, IMPACT, BIO without triggering new audio. White 9–14 trigger six timbres in the selected family; 15 HOLD, 16 momentary ANOMALY. Black 1–7 pitch +/- rate x2/half, S&H, ring, drive; black 8–11 default throw/freeze/verb throw/tape stop; assign per preset with long FX. 
- SYNTH: all 27 keys chromatic (F3 through G5 at default octave), 3 families ANALOG, ETHEREAL, EXPERIMENTAL, 6 patches per family. Monophonic; velocity, portamento, two wavetable oscillators, sub and noise. External MIDI notes outside panel range supported in synth. Pressure routing uses host key_lean and MIDI channel pressure if delivered by host.
- SELECT encoder = family; ALGORITHM = timbre; PRESETS = BPM. Four knobs edit displayed contextual parameters. MASTER global. OCT +/- octave in synth, frequency x2/half in SFX. Hold for momentary octave modulation.

## Buttons (short / long ~450 ms)
| Button | Short | Long |
|---|---|---|
| FX | ECHO / TAPE / REVERB / INSERT / DIRT | PERF FX / INSERT |
| SEL | Next family | Favorites |
| ENV | ADSR / MOD ENV | MOD ENV |
| LFO | LFO1 / LFO2 / CLOCK | MATRIX1 / MATRIX2 |
| EDIT | OSC / FILTER | FILTER |
| GLO | Tap tempo | CLOCK / SYSTEM |
| HOME | Perform | Panic |
| SAVE | Save all (or confirm copy / assign favorite) | Save As (copy settings) |
| ARP | Toggle arp and open settings | ARP ADV / ARP |
| SEQ | Mutate | Generate |
| PLAY | Trigger chosen FX / reference note | Latch |
| REC | SFX / SYNTH | ANOMALY in SYNTH |
| OCT -/+ | Octave | Momentary pitch +/- |

Hold SEL while tapping SEQ to toggle Evolve; long SEL enters favorites browser, SELECT or K1 chooses favorite slot; PLAY recalls and SAVE assigns the current timbre. SAVE long opens 'copy parameters' screen; SELECT or K1 chooses destination family, ALGORITHM or K2 slot, SAVE confirms; target keeps its family/variant oscillator algorithm. SAVE persistence format changed from 0.2 (older saves not loaded); all 66 current patches retained in RAM and explicitly saved to host flash. No hardware installation.

## DSP
Eleven families, 66 original presets; generated from genpresets.py. Dub pulse-width oscillator, six free-frequency siren presets. Other families share two bandlimited wavetable oscillators with mode-dependent FM/ring/noise/pulse/feedback/dual band formants; this is a compact procedural approximation, not circuit-accurate emulation. Synth notes are chromatic; ADSR, modulation ADSR, four filter modes, bounded resonance (not self-oscillating), sub, glide. Two LFOs and two extra matrix routes from LFOs, envelope, velocity and pressure; target pitch, rate, tone, amp, morph, echo feedback, reverb mix, insert amount. Ten LFO shapes incl Bernoulli/chaos/exp/burst approximations; free or rhythmic sync. ANOMALY slews pitch, morph, rate, feedback, effects, drive up and back without destructive patch edits. Mutate/generate edit parameters; Evolve periodically produces small changes. 
Dedicated shared tape echo (three heads, sync, wear/wow/flutter, longest 1.48s). Spring/plate/hall lightweight algorithmic reverb, stereo decorrelation; reverb type change clears its old tail, delay line survives timbre changes. One extra shared insert at a time: ring, approximate frequency shift, bitcrush, sample rate reduction, comb, resonator, segmented reverse delay, phaser, short stutter, octave-up shimmer approximation, sweep, chaos. Stutter internal line is not a capture feature. Assignable four black keys offer throws, reverse, stutter and other momentary mods. Audio synthesis 44.1 kHz, delay/reverb 22.05 kHz. Output limited.
ARP sample clock: up/down/up-down/random/as-played/Turing-like, 1/4, 1/8, 1/16, 1/32, 1/8 triplet, gate, swing, probability, ratchet, octave span in synth, latch. SFX arp steps through held timbre keys; takes a snapshot of ARP settings on enable, edit ARP page to update. Tap/BPM/MIDI clock tempo, MIDI start resets step and stop releases. External clock phase accuracy beyond this not verified.

## Build and tests
```sh
cc -std=c11 -O2 -Wall -Wextra -fsanitize=undefined native/dsp.c native/params.c native/arp.c native/test.c -o /tmp/anomaly-test
/tmp/anomaly-test
bash native/build.sh
```
CI compiles WASM with compressed relocations, tests ABI6 and runs original wasm3 0.5.0. Device benchmark and listening tests pending. Core state ~90 KiB, plus patch cache and small arp state; host-only display, flash and arena must not be ported. System page deliberately does not invent CPU measurements. 

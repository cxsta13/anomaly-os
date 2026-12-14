# ANOMALY — native-first RFM1 alpha

The native C DSP and display are the canonical hardware-oriented implementation; the earlier browser playground is an independent sound sketch, not the porting source. The RemoteFM1 adapter is a test harness, not the hardware firmware.

## Constraints
- Single mono effect, two audio oscillators, 44.1 kHz, fixed-point per-sample path.
- Int16 mono fractional-read delay, 35–1000 ms. DSP state 90,276 bytes on the tested host (88.2 KiB); no audio heap allocation.
- 1024-entry int16 sine table, semitone ratio lookup. 32-sample control update. One-pole cascade / bounded resonance, tape coloration and feedback, saturation, peak protection.
- UI via rectangle callback at up to 12.5 fps while sounding; no required portable-core framebuffer. Host adapter allocates its own 240x240 RGB565 framebuffer, 1 MiB emulated flash and 2 MiB host communication arena. These **must not be carried to embedded RAM**.
- No sequencing, tracks, sampling, polysynth, reverb buffer or second-core dependency. Actual FM1 cycles/stack/SDK memory are not measured yet.

## Playing
White keys: six FX (Siren, Ray, UFO, Radio, Drop, Hole), then higher variations, then four lower variations. Black keys (left to right): pitch +/-12, double/half motion, ring, sample-and-hold, drive, echo throw, freeze, chaos, tape stop. SELECT = time; ALGORITHM = character; PRESETS = feedback; K1–4 = pitch, motion, depth, color. MASTER = output. FX toggles tape; SEL latch; ENV mutate; LFO chaos; EDIT echo throw; GLO reset; HOME panic; SAVE saves current patch; ARP/SEQ mix down/up (no sequencer); PLAY triggers selected FX; REC freeze; octave buttons shift pitch. One-shots decay; latch engages continuous tones.

## Build
```sh
cc -std=c11 -O2 -fsanitize=undefined native/dsp.c native/test.c -o /tmp/anomaly-test && /tmp/anomaly-test
bash native/build.sh
```
Needs Clang + wasm-ld, Python 3 and Node. Github Actions builds and validates `anomaly-0.1.1.rfm1`. The package is an original test module implementing the documented RFM1 ABI6; import via RemoteFM1's Add firmware. Use low output volume initially. Not a .fwsc, never flash it. A successful Node ABI smoke test does not prove the iOS interpreter or hardware path.

No open-source license has been selected for the project yet; the manifest uses a LicenseRef for individual prototype testing. No third-party firmware implementation is incorporated. Interface documentation: https://github.com/Quixotic7/RemoteFM1IOS/blob/main/docs/RFM1-FORMAT.md

### 0.1.1 compatibility
WebAssembly is linked with compressed relocations. Wasm3 0.5.0 rejects a noncanonical padded table-index immediate (five-byte LEB zero) in call_indirect with "LEB encoded value overflow", even though modern WebAssembly engines accept it. CI now compiles and runs the binary on the original wasm3 0.5.0 interpreter before artifact publication.

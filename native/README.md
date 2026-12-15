# ANOMALY OS 0.4.0 — RemoteFM1 alpha

Original instrument for real-time vintage sci-fi/dub effects and analog-style synth.
No sampled assets, capture, motion recorder or sequencer. Not physical FM1 firmware.
Japanese Radio palette and original reactive pixel art. Four engines, 36 factory patches.

## Load

Extract anomaly-0.4.0.rfm1 from the Actions ZIP. In RemoteFM1, select Add firmware file and import the extracted file. Older 0.3 saved patches have a different schema; the new build starts with its own factory patches. Save edits with SAVE.

## Controls
| Control | Function |
|---|---|
| SELECT | BPM (40–240), on every page |
| ALGORITHM | DUB SIREN / UFO / SURGE / CHROMA |
| PRESETS | Preset within selected engine |
| K1–K4 | Edit four parameters on current page |
| 27 keys | Sound only, chromatic pitch for DUB/UFO/CHROMA; register influences SURGE |
| FX short | COLOR → MOTION → ECHO → TAPE → REVERB → DECAY → RACK → INSERT |
| FX hold | FX RACK (effect order and echo model) |
| SEL | CLOCK; on SURGE, rise/fall sync |
| ENV | Amplitude ADSR / filter envelope |
| LFO short / hold | LFO1/LFO2; matrix 1/2 |
| EDIT short | OSC; CHROMA: OSC1 → OSC2 → VOICE → FILTER |
| EDIT hold | Filter |
| GLO short / hold | Tap tempo / Clock or System page |
| HOME short / hold | Performance / panic (stop all sound and tails) |
| SAVE | Save all edited patch parameters |
| ARP short / hold | CHROMA arp on/off / arp settings pages |
| SEQ (DIRT) short / hold | Dirt parameters / restore current factory patch |
| PLAY short / hold | Audition; hold toggles latch (not SURGE) |
| REC | Unassigned |
| OCT +/- | Octave (hold: momentary pitch shift in SFX) |

DUB SIREN and UFO preserve patch parameters from v0.3 with continuously modulated pitch. SURGE (six patches) rises immediately, reaches a plateau, and stays there until release; release triggers a transient and downer with independent fall timing. Set rise/fall on main or SEL sync page; editing free time returns that parameter to FREE. CHROMA (18 patches) has original Poly 5, DCO 60 and Ladder voicings, two morphable oscillators plus sub, selectable mono/legato/4-voice poly, amplitude and filter ADSR, FM, PWM, tuning, glide, filter, two LFOs and modulation matrix. Arp has order, division, gate, swing, octaves, probability, ratchet. No actual recording.

## FX
COLOR (preamp, tube, fuzz, howl, squash), MOTION (chorus, doubler, vibrato, phaser, tremolo, ring), DECAY (cassette, vinyl, broken, radio, digital), SPACE (tape, BBD, reverse, fracture echo + spring, plate, hall). Three pre-space routings; SPACE always last, echo/reverb independent. INSERT retained for experimental patches; bypassed when MOTION uses the shared short buffer. FX are lightweight original approximations rather than hardware emulations; no convolution. Echo has 1.48-second maximum including tempo sync. Rise/fall and LFO have up to 8-bar subdivisions. No recorded automation. Some controls are engine-specific; SURGE intentionally has its own rise/fall envelopes.

## Build & limits
Portable 44.1 kHz fixed-point DSP with 22.05 kHz tape/reverb, shared buffers, four compact voices. 92,432 bytes DSP state on native compile, under 96 KiB. Host adapter flash/framebuffer/arena separate. Actual FM1 memory map/CPU not benchmarked. No physical hardware port or flash image. Build with `bash native/build.sh` (clang/wasm-ld); the workflow tests native UB, Node ABI6 and upstream wasm3 0.5.0. No RemoteFM1 app listening test performed by the author.

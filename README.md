# ANOMALY OS — Alpha 0.1 / AN-01

Original real-time sound-effects instrument for the M-Vave FM1 project by Cxsta. This is the browser playground, **not a flashable firmware**.

## Play
Open the GitHub Pages version in Safari or Chrome (when Pages is enabled). Tap **Enable audio**, then hold a pad or tap a one-shot. Begin with low output volume. Keyboard shortcuts: 1–6, Escape = panic.

Six procedural FX: DUB SIREN, DEATH RAY, UFO SIGNAL, RADIO STATIC, COSMIC DROP, BLACK HOLE. No sampled sounds, sequencing, tracks or drum machine.

- Pitch, Motion, Depth, Color, Character: live synthesis macros.
- Tape: continuously variable echo time, feedback coloration, saturation and wow/flutter. Echo Throw adds feedback and wet signal temporarily; Panic clears the delay and voice.
- Latch holds continuous sounds; one-shots always decay. Mutate varies the current patch; Reset FX restores defaults.
- Original 240×240 pixel display using the Japanese Radio palette (#EEE9DC, #292D2E, #8C9996, #D05038).

## Develop
No framework or dependencies. Serve this folder over HTTP (localhost) or HTTPS.
```sh
python3 -m http.server 8000
npm test
```
AudioWorklet is preferred. A deprecated ScriptProcessor fallback is provided for compatibility; it can be less responsive. The monophonic DSP core is separated from UI and audio transport to facilitate a later C/C++ port. The display animation follows the active engine, control values and output activity; it's not an oscilloscope.

## FM1 next steps
Confirm hardware revision and existing recovery path. Evaluate compatible SDK/build chain, port DSP to native C/C++, benchmark on the device, map hardware controls to the UI, and only then build a tested firmware image. No .fwsc is included. Never flash the web prototype. The audio algorithms are an original starting point; they haven't been tuned against the user's reference WAVs.

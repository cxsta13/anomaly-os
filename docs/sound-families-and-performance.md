# ANOMALY OS — decisões de design
2026-12-14. Aprovado conceitualmente; não implementado. A versão 0.2.0 continua intacta.

Instrumento de FX em tempo real, não groovebox, sem canais rítmicos/sequenciador. Continuar testes no RemoteFM1, desde o início sob restrições do FM1 físico. Não portar/flashar ainda. Identidade Japanese Radio, pixel art reativo. Timbres originais sintetizados em tempo real.

## Famílias (6 timbres cada, 48 no total)
| Família | Timbres | Macros K1/K2/K3/K4 |
| --- | --- | --- |
| DUB | Classic, Wail, Pulse, Sweep, Trill, Unstable | Pitch / Rate / Depth / Tone |
| COSMIC | Death Ray, UFO, Blaster, Abduction, Meteor, Warp | Frequency / Sweep / Morph / FM |
| SIGNAL | Shortwave, Radar, Beacon, Static, Intercept, Numbers | Tuning / Bandwidth / Interference / Pulse |
| MACHINE | Turbine, Hydraulic, Servo, Piston, Metal, Engine | Speed / Resonance / Friction / Metal |
| GLITCH | Corrupt, Overload, Stutter, Crash, Error, Circuit | Rate / Corruption / Density / Chaos |
| VOID | Abyss, Phantom, Gravity, Erosion, Eclipse, Ghost | Frequency / Drift / Density / Texture |
| IMPACT | Shockwave, Burst, Discharge, Implosion, Whoosh, Thunder | Pitch / Length / Punch / Noise |
| BIO | Creature, Swarm, Breath, Growl, Parasite, Mutation | Formant / Motion / Intensity / Texture |

O motor Dub deve ser dedicado e autêntico. Outras famílias compartilham algoritmos/buffers, sem 48 vozes simultâneas. Macros são específicos por timbre; edição profunda por páginas.

## Teclado
27 teclas (16 brancas, 11 pretas), sem escala cromática.
- Brancas 1–8: selecionar família, sem disparar áudio.
- Brancas 9–14: disparar um dos seis timbres da família.
- Brancas 15–16: HOLD e ANOMALY (macro de desestabilização progressiva, retorno suave ao soltar).
- Pretas esquerda para direita: pitch +, pitch -, rate ×2, rate ÷2, S&H, ring, dirt, echo throw, freeze, reverb throw, tape stop.
- Encoders superiores: SELECT = família; ALGORITHM = timbre; PRESETS = BPM.
- K1–K4 macros contextuais; edição de oscilador, ADSR, filtros, LFO, FX e clock por páginas.

## Direção de DSP
BPM/tap/MIDI clock, wavetable, ADSR, LFOs de pitch/rate contínuos, FX por timbre, Tape Echo inspirado em fita com BPM sync, Spring/Plate/Hall. Modulation matrix, filtros, macros, mutação e FX experimentais são propostas de expansão, ainda a validar. CPU/RAM físico ainda não medido.

## Expansão aprovada: SYNTH + ARP
- Sem Capture/gravador: a SP-404 já resolve com Skip Back.
- Acrescentar modo SYNTH separado do SFX, com teclado cromático e arpejador. Somente três famílias de synth: ANALOG, ETHEREAL e EXPERIMENTAL (não ACID, METAL ou ORGANIC como bancos independentes).
- Manter SFX como propósito principal, synth complementar ao SMK37. Base monofônica; vozes extra dependem de medição no FM1.
- Proposta a validar: REC alterna SFX/SYNTH; ARP com BPM sync, padrões, gate, swing, latch, probabilidade e ratchet; FX ARP (disparo rítmico de timbres) como extensão opcional. Nenhuma implementação física por enquanto.

## 0.3.0 — implementação experimental RemoteFM1
Implementados os 66 timbres, modos SFX/SYNTH, novas teclas, arp, macros, filtros, modenv/matrix, insert experimental, reverb estéreo, mutação/evolve/generate, favoritos e novo save. Consulte native/README.md para controles e limites; não flashar no FM1 físico.

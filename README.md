# ANOMALY OS 0.16.0 • FM1 • versão de teste

GLIDE TIME de 1 a 1000 ms, padrão de 100 ms. Curva quadrática, aceleração máxima de 2x e fader imediato. RATE indica ms por oitava.
Menus com faders analógicos, base marfim e destaque na cor de cada engine. Navegação preservada.
16 personagens animados e 125 timbres. Base H1 0.4.0 de Jake Handy (MIT), d239dbf2133ad75c9c4cc6168c5a1ed64f959977.

## MAMMOTH

Selecione a 16ª engine com ALGORITHM. PRESET percorre BUTTER, VOODOO, FATBACK, RUBBER, P-FUNK, MIDNIGHT, STANK e QUAKE.
K1 CUTOFF, K2 EMPHASIS, K3 CONTOUR, K4 DRIVE. Síntese original monofônica com três osciladores e filtro ladder de quatro polos.

Toques curtos em EDIT percorrem OSC 1, OSC 2, OSC 3, FILTER ENV, ANALOG e MONO. HOME volta. Os ajustes dessas páginas ficam por timbre durante a sessão. OSC 1 afina em passos de dois cents, OSC 2 e 3 em cents. ANALOG controla drift, ruído, acompanhamento do teclado e feedback.
Em MONO, LAST dá prioridade à última nota, LOW à mais grave e HIGH à mais aguda. LEGATO mantém o envelope de volume nas notas sobrepostas. RETRIG reinicia o ataque do filtro nessas transições. VELOCITY controla a resposta à força das notas. Para slides use ENV duas vezes e selecione LEGATO em GLIDE. Chord Memory continua disponível, mas o MAMMOTH emite uma nota por vez.

## Chord Memory

Segure EDIT e toque ARP. Repita para alternar entre as três telas. HOME volta à performance.

1. CHORD — K1 liga o modo, K2 escolhe banco A–D, K3 seleciona F, F#, G, G#, A, A# ou B. Ligue LEARN em K4. Toque de uma a seis notas diferentes, juntas ou uma por vez, no painel ou por MIDI. OCT± permite alcançar outras oitavas. Pressione SAVE/TAP ou desligue LEARN para substituir a posição selecionada. HOME cancela. O aparelho guarda as alturas e inversões, em ordem do grave ao agudo. Espere a cauda acabar e a indicação de gravação antes de desligar. Os 28 acordes são globais e persistentes. Os demais ajustes voltam aos padrões no boot, com Chord Mode desligado.
2. CHORD PLAY — K1 transpõe os acordes em até 24 semitons para cada lado. K2 controla STRUM de 0 a 250 ms entre notas, K3 humaniza o tempo e a intensidade, K4 alterna HOLD. PLAY também alterna HOLD. Com HOLD, toque outro acorde para substituir ou repita o mesmo para soltar.
3. CHORD SET — K1 escolhe o F inicial dos sete disparadores MIDI externos, de F1 a F5 (padrão F3, MIDI 53–59, C4 = 60). K2 ajusta a velocidade dos acordes e K3 habilita sua saída MIDI. Para apagar a posição selecionada, arme CLEAR em K4 e confirme em SAVE/TAP. Saia da página para cancelar.

No FM1 os primeiros sete semitons F–B ficam fixos. A partir de C, toque solo. OCT± só vale para as próximas notas do solo do painel. A nota já pressionada fica até soltar. Segure EDIT e toque OCT± para transpor apenas os acordes. Segure EDIT e pressione os dois OCT para zerar a transposição. As notas MIDI externas fora da zona de disparo preservam a altura recebida. HOLD não prende o solo. HOME longo interrompe tudo.

Para ouvir as vozes em conjunto, use um timbre polifônico, sem glide mono e sem arpejador. Há oito vozes no núcleo. O STRUM de CHORD PLAY é independente do STRUM geral. A memória de acordes usa os setores 0xDA000–0xDBFFF da área de dados do aplicativo. Faça backup de dados e loops antigos antes de instalar. Esta versão não foi testada em um painel físico.

## Arquivos

- FM1 físico — anomaly-0.16.0-test.fwsc. Use o pacote destinado ao FM1.
- RemoteFM1 — anomaly-0.16.0-gfx.rfm1. A persistência depende do suporte do host à flash.
- PC/Mac — ANOMALY-0.16.0-gfx.html em Chrome ou Edge. Shift+C abre CHORD, Enter confirma, V alterna HOLD e as setas esquerda/direita mudam a oitava. A memória depende do armazenamento local do navegador.

## Novidades da 0.10.0

O andamento inicial é 90 BPM. EDIT percorre FILTER, FILTER ENV e FILTER MOD. Cada engine começa com o filtro desligado. Em FILTER, K4 escolhe OFF, LP12, LP24, HP12, HP24, BP ou NOTCH. K1 controla o corte de 20 Hz a 20 kHz, K2 a ressonância e K3 a saturação. A saída estéreo passa pelo filtro antes dos quatro efeitos. O acorde compartilha o envelope, disparado pela última nota. Em FILTER MOD ajuste envelope bipolar, acompanhamento de teclado, velocity e LFO 1. CUTOFF e RESO também recebem modulação da MATRIX.

MOTION inclui chorus estéreo com duas leituras por canal, flanger com realimentação filtrada, vibrato, tremolo e crush. Phaser e Leslie saíram. Tape e reverb mantêm o processamento anterior.

No TEST TONE, segure a nota MIDI e gire K1 devagar para ajustar em passos de 1 Hz, ou rápido para atravessar a faixa. A frequência muda com uma rampa de 4 ms. A próxima nota volta ao teclado. Comece com volume baixo ao testar tons puros.

Segure REC para variar o timbre continuamente. EDIT + REC alterna CHAOS (AMOUNT, SPEED, SMOOTH, RANDOM) e CHAOS ENV (ATTACK, DECAY, SUSTAIN, RELEASE), por engine. RANDOM mistura movimento periódico e aleatório. ATTACK controla o tempo de entrada e RELEASE o de saída. Soltar restaura o som sem escrever nos parâmetros. A Matrix continua aceitando REC como fonte independente. Na DUB automática variam a velocidade e a cor, preservando os limites da varredura. Com RATE zerado e no TEST TONE mudam os harmônicos. Na VENOM variam PRESS e DRY, sem alterar SLIDE ou SHAKE.

## Recursos da 0.9.0

- ENV alterna ADSR e GLIDE. Cada engine tem seu próprio ajuste. K1 escolhe OFF, ALWAYS ou LEGATO (teclas sobrepostas). K2 vai de 1 a 5000 ms. K3 vai de linear a exponencial. K4 escolhe TIME (tempo fixo) ou RATE (tempo por oitava). O primeiro toque parte da própria nota.
- DUB SIREN começa na nota MIDI. Em TEST TONE ou com RATE zerado nos demais timbres, mova PITCH com a nota pressionada para assumir o controle de 100 a 3200 Hz. A próxima nota volta ao teclado. Com RATE ativo nos outros timbres, PITCH controla o teto da varredura.
- EDIT + SEQ ajusta a variação local (20 pontos), a mutação (100%), a probabilidade independente por knob e a distribuição UNIFORM, CENTER ou EDGES. Pressione SEQ para variar ou segure por 650 ms para uma mutação. HOME + SEQ desfaz a última alteração.
- ECHO mantém só a fita, livre ou sincronizada. Todo boot começa nos padrões de fábrica. Alterações feitas durante a sessão ficam na RAM. Anote suas configurações antes de desligar.

## Performance

- ALGORITHM escolhe a engine. PRESETS muda o timbre. HOME volta e, segurado, interrompe as notas. SELECT controla BPM na tela inicial e nos efeitos.
- SAVE passa a TAP. Marque de dois a cinco toques, de 40 a 240 BPM. O núcleo prioriza MIDI Clock quando recebe F8.
- ARP alterna ARP e STRUM. Use OFF, UP, DOWN, ALT ou RANDOM. SPEED vai de 2 a 250 ms conforme a resolução do host. VEL cria uma rampa de velocidade. HUMAN varia tempo e intensidade. Janela inicial de 18 ms. Só um dos modos toca por vez.
- LFO alterna LFO 1, LFO 2 e MATRIX. EDIT + LFO na página do oscilador troca livre e sincronizado. Na matriz selecione o slot com K4, a fonte com K1, o destino com K2 e o valor bipolar com K3. Os quatro slots são globais e recebem os LFOs antes do controle DEPTH. Cada engine tem seus próprios dois LFOs.
- SEQ varia exclusivamente os quatro knobs. Segure para uma nova combinação. HOME + SEQ desfaz. EDIT + SEQ configura a intensidade. PLAY segura notas. Segure REC para CHAOS. EDIT + REC abre os ajustes. GLO longo abre SYNC.
- FX percorre COLOR, MOTION, ECHO e REVERB. MOTION inclui CRUSH (BIT, RATE, MIX). TAPE tem inércia e leve flutuação. ECHO oferece OFF, TAPE FREE e TAPE SYNC. A duração máxima depende do buffer.
- ANOMALY mantém oito algoritmos. CHAOS modula afinação, velocidade e mutação harmônica.
- SURGE separa as subidas LIFTOFF e VERTIGO, a descida GRAVITY, o impacto AFTERSHOCK, o crash STARDUST, o reverso VACUUM e SUB DROP. Só SUPERNOVA dispara impacto ao soltar. K3 regula o impacto nesse preset.

# ANOMALY OS 0.19.0-test • ORACLE
ORACLE substitui RELIC. SOLINA, VELVET, VIOLIN, CELLO, HALO, STACCATO, CHOIR e CINEMA.
TONE ajusta brilho, ENSEMBLE modula a desafinação das vozes, BODY adiciona graves e BLOOM controla a entrada gradual das cordas. Experimente SOLINA na parte A e DOCTOR na B. Segure SAVE para PARTS, EDIT + SAVE alterna A/B, segure ARP para acordes.
COLOR oferece OFF, TUBE, FUZZ, FOLD. MOTION oferece OFF, CHORUS, FLANGER, VIBRATO, TREMOLO.

## Performance
16 engines, 126 timbres. DOCTOR substitui ALCHEMIST e inclui o baixo DROPTOP. MAMMOTH permanece mono.
Segure SAVE para PARTS e gire SELECT para PART MIX e PART TUNE. EDIT + SAVE troca a parte editada sem cortar as notas. Use engines distintas. LAYER comporta até 4+4 vozes e CHORD + LEAD até quatro notas em A e solo mono em B. Cada parte tem COLOR, MOTION, ECHO e REVERB próprios. O eco está limitado a aproximadamente 735 ms a 44,1 kHz.
ENV duas vezes abre GLIDE com tempo fixo, VOICE e PRIORITY. GLOBAL controla WIDTH (50% preserva a largura original).
Segure ARP para abrir ou percorrer as páginas de acordes. Toque curto alterna ARP e STRUM.

## Downloads
Na aba Actions, selecione a execução da 0.19.0-test na branch h1-vintage. O pacote do FM1 contém anomaly-0.19.0-test.fwsc. O outro workflow gera o HTML e o RemoteFM1. Faça backup antes de instalar. Versão de teste sem validação física.
Base H1 v0.4.0 de Jake Handy (MIT).
## MAMMOTH

Selecione a 16ª engine com ALGORITHM. PRESET percorre BUTTER, VOODOO, FATBACK, RUBBER, P-FUNK, MIDNIGHT, STANK e QUAKE.
K1 CUTOFF, K2 EMPHASIS, K3 CONTOUR, K4 DRIVE. Síntese original monofônica com três osciladores e filtro ladder de quatro polos.

Toques curtos em EDIT percorrem OSC 1, OSC 2, OSC 3, FILTER ENV, ANALOG e MONO. HOME volta. Os ajustes dessas páginas ficam por timbre durante a sessão. OSC 1 afina em passos de dois cents, OSC 2 e 3 em cents. ANALOG controla drift, ruído, acompanhamento do teclado e feedback.
Em MONO, LAST dá prioridade à última nota, LOW à mais grave e HIGH à mais aguda. LEGATO mantém o envelope de volume nas notas sobrepostas. RETRIG reinicia o ataque do filtro nessas transições. VELOCITY controla a resposta à força das notas. Para slides use ENV duas vezes e selecione LEGATO em GLIDE. Chord Memory continua disponível, mas o MAMMOTH emite uma nota por vez.

## Chord Memory

Segure ARP. Repita para alternar entre as três telas. HOME volta à performance.

1. CHORD — K1 liga o modo, K2 escolhe banco A–D, K3 seleciona F, F#, G, G#, A, A# ou B. Ligue LEARN em K4. Toque de uma a seis notas (até quatro em CHORD + LEAD) diferentes, juntas ou uma por vez, no painel ou por MIDI. OCT± permite alcançar outras oitavas. Pressione SAVE/TAP ou desligue LEARN para substituir a posição selecionada. HOME cancela. O aparelho guarda as alturas e inversões, em ordem do grave ao agudo. Espere a cauda acabar e a indicação de gravação antes de desligar. Os 28 acordes são globais e persistentes. Os demais ajustes voltam aos padrões no boot, com Chord Mode desligado.
2. CHORD PLAY — K1 transpõe os acordes em até 24 semitons para cada lado. K2 controla STRUM de 0 a 250 ms entre notas, K3 humaniza o tempo e a intensidade, K4 alterna HOLD. PLAY também alterna HOLD. Com HOLD, toque outro acorde para substituir ou repita o mesmo para soltar.
3. CHORD SET — K1 escolhe o F inicial dos sete disparadores MIDI externos, de F1 a F5 (padrão F3, MIDI 53–59, C4 = 60). K2 ajusta a velocidade dos acordes e K3 habilita sua saída MIDI. Para apagar a posição selecionada, arme CLEAR em K4 e confirme em SAVE/TAP. Saia da página para cancelar.

No FM1 os primeiros sete semitons F–B ficam fixos. A partir de C, toque solo. OCT± só vale para as próximas notas do solo do painel. A nota já pressionada fica até soltar. Segure EDIT e toque OCT± para transpor apenas os acordes. Segure EDIT e pressione os dois OCT para zerar a transposição. As notas MIDI externas fora da zona de disparo preservam a altura recebida. HOLD não prende o solo. HOME longo interrompe tudo.

Para ouvir as vozes em conjunto, use um timbre polifônico, sem glide mono e sem arpejador. Há oito vozes no núcleo. O STRUM de CHORD PLAY é independente do STRUM geral. A memória de acordes usa os setores 0xDA000–0xDBFFF da área de dados do aplicativo. Faça backup de dados e loops antigos antes de instalar. Esta versão não foi testada em um painel físico.


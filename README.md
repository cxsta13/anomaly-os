# ANOMALY OS 0.22.0-test

[SMK-37 Pro · mapa, limites e segurança](SMK37.md)

Na 0.22.0, mudanças grandes de tempo em SYNC misturam duas leituras por 32 ms. Em FREE o tempo continua deslizando. DAMP é suavizado e a troca de reverb reduz o retorno antes de mudar a rede.
Versão experimental para FM1. No computador, abra o HTML e clique em Ativar áudio. O .rfm1 é para RemoteFM1. Apenas o .fwsc gerado pela compilação física é instalável.
## Tape Echo e Reverb

Os controles e atalhos da 0.20 continuam iguais. Cada parte tem seu próprio delay e reverb.

- Em FXS → ECHO, comece com TAPE FREE, TIME 50 (205 ms), FEEDBACK 55 e MIX 30. O tempo varia de 35 a 715 ms em FREE. Em SYNC, o limite físico da linha é de aproximadamente 735 ms a 44,1 kHz. Divisões mais longas ficam nesse limite.
- As repetições perdem graves e agudos gradualmente. A saturação da fita atua sobre o sinal gravado. Acima de 90 de FEEDBACK as repetições podem crescer até a auto-oscilação. Comece com volume baixo. Volte FEEDBACK a zero para interromper a regeneração e deixe a última repetição sair.
- Em FXS → REVERB, compare SPRING, PLATE e HALL com DECAY 65, DAMP 40 e MIX 35. SPRING usa dispersão e dois circuitos de mola. PLATE cruza as reflexões entre dois bancos. HALL acrescenta reflexões iniciais estéreo e uma rede de oito linhas. DAMP mais alto escurece a cauda.
- No FM1, teste primeiro uma nota curta em SINGLE. Em seguida, teste LAYER com dois reverbs, dois delays e oito vozes. Verifique se há estalos ao mover TIME, trocar de timbre ou soltar o acorde. Os testes automatizados usam o núcleo em computador e não medem a carga da CPU do FM1.


## Controles de palco

- SEL percorre KEYS, VOICE, MIDI e MIDI 2. KEYS ajusta ROOT, SCALE, GLIDE e TIME. VOICE escolhe mono/poli, prioridade, velocidade e transposição. MAMMOTH permanece mono.
- MIDI configura canal geral, bend, wheel e pedal. Em MIDI 2 escolha canais A/B e destinos do bend e pedal. Para testar LAYER com dois controladores, deixe o geral em ALL e use A=1, B=2. Canais individuais disparam as partes diretamente, sem ARP ou STRUM. Deixe ambos em ALL para tocar as duas juntas.
- Segure TAP para PARTS. EDIT + TAP alterna a parte editada. PLAY curto mantém Hold. Segure PLAY para PART MIX (volume e pan A/B) e segure novamente para LIVE MIX (mute/solo, fade e troca de engines). O centro do fade mantém as duas partes. A troca é bloqueada se colocar uma engine mono nos acordes.
- Segure ARP para CHORD. Teste acordes de até quatro notas em F–B e um solo acima. OCT muda as próximas notas do solo e mantém os gatilhos.
- Segure GLO para SYNC. CLOCK aceita AUTO, INT ou MIDI. ENGINE controla sync de DUB e ANOMALY. CLK OUT usa clock interno pela USB no modo computador. TAP DIV permite metade ou dobro do tempo.
- GLO e giro de SELECT até SETUP dão acesso a ANIM, MAX VOL, SCREEN e LEDS. Modos de LED disponíveis PLAYED, CHORD, SCALE, ROOT e OFF.
- Segure HOME e toque ENV para restaurar os quatro macros ou EDIT para restaurar a engine. Para restaurar os timbres de todas as engines, repita HOME + GLO em até três segundos. Os bancos de acordes são preservados.
- FXS percorre COLOR, MOTION, ECHO e REVERB. Restam as artes do ANOMALY. PARADOX é o gato e ORACLE é a vidente.

## Validação pendente no FM1

1. Teste MIDI do computador por USB-C, depois por TRS e pelas duas entradas. Verifique as notas ao soltar o pedal.
2. Segure OCT− e OCT+ juntos por mais de um segundo para USB Host. Use teclado com alimentação externa ou hub alimentado. Toque via TRS enquanto o teclado USB está conectado. Desconecte o teclado com nota pressionada e verifique se ela para. Repita o atalho para voltar ao computador.
3. Em LAYER e CHORD + LEAD, edite as partes separadamente com FX ativos. Procure estalos, notas presas e cortes nas caudas. Confira sincronismo externo, LEDs, resets e bancos de acordes após religar.
4. O gravador de loops e o salvamento de sessões estão desativados. As edições de sessão são voláteis. Mantivemos a memória dos acordes e a saída de áudio USB estéreo.

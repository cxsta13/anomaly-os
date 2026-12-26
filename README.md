# ANOMALY OS · FM1 0.25.0-test

Versão experimental para FM1. No computador, abra o HTML e clique em Ativar áudio. O .rfm1 é para RemoteFM1. Apenas o .fwsc gerado pela compilação física é instalável.
## FM1 0.25.0

- SEL duas vezes abre VOICE. KEY VEL fixa a velocidade do painel e regula o máximo do MIDI externo proporcionalmente (127 mantém a dinâmica original). TRANSP soma até ±12 semitons após a escala, inclusive na reprodução de acordes, sem deslocar os disparadores F–B. O banco mantém sua velocidade própria e a transposição de CHORD é adicional.
- Ordem de navegação em SINGLE, LAYER e CH+LEAD — REEL, ORACLE, CHROME, MUTANT, PARADOX, ATOM, PLASMA, PHANTOM, ORBIT, MAMMOTH, MELTDOWN, DOCTOR, VENOM, DUB SIREN e ANOMALY. Em A/B, a seleção pula combinações incompatíveis.
- GLO duas vezes abre CHARACTER. AGE controla saturação e perda de brilho, WOW a oscilação lenta e FLUTTER a instabilidade rápida. MIX dosa o efeito e começa zerado. Experimente 40, 35, 20 e 80.
- Em SEL → MIDI, BEND define de 0 a 24 semitons em cada direção (0 desliga, padrão 2). WHEEL habilita CC1. Em MIDI 2, BEND escolhe a parte.
- Pressione SEL outra vez para MOD WHEEL. TARGET seleciona vibrato, K1–K4, filtro, echo, reverb ou matriz. DEPTH controla a intensidade. RATE ajusta o vibrato de 2 a 8 Hz. PART seleciona AUTO, A, B ou BOTH. AUTO controla as duas partes em LAYER e só o solo em CH+LEAD. Os canais configurados em MIDI 2 continuam valendo. Para controle de filtro e efeitos, ligue o bloco correspondente. A matriz continua recebendo CC1.
- O vibrato inicial usa 5,2 Hz e 35 cents na posição máxima. O CC121 recentraliza o bend e zera a modulação do canal.

## Bateria no FM1 · 0.24.1

Toque e solte HOME para ver a bateria no rodapé por cerca de 2,5 segundos. Segurar HOME mantém HUSH. USB indica conexão USB ativa. BAT -- indica que ainda não há leitura. O simulador não mede a bateria.

A porcentagem é uma estimativa linear baseada nos três limites das barras do FM1 (531, 561 e 591 correspondem a 25%, 50% e 75%). Pode variar com o consumo e a alimentação externa.

## Novidades da 0.24.0

- REEL ganha WARMTH no K1. Removemos a camada de estalos, chiado e o zumbido contínuo de RADIO. Os osciladores de serra e pulso usam tabelas com menos harmônicos nas notas agudas.
- Aperte GLO duas vezes para CHARACTER. AGE, WOW, FLUTTER e MIX atuam na saída estéreo sem gerar ruído. MIX inicia em zero.
- SEL → KEYS inclui menor harmônica, menor melódica ascendente, frígio, frígio dominante, mixolídio e lídio.
- Com CHORD ativo, repita EDIT + ARP até HARMONY. SAVED usa o banco gravado. TRIAD, 7, 9, 11 e 13 geram acordes temporários nos sete gatilhos a partir de escalas de sete notas. Para as extensões acima da sétima usamos fundamental, terça, sétima e a extensão. INV escolhe a inversão, VOICING alterna CLOSE, OPEN e DROP 2, e LEADING aproxima cada voz da anterior por oitavas. HUMAN em CHORD PLAY varia intensidade e tempo.
- O FM1 consulta a fila MIDI durante o desenho da tela. No STRUM externo a janela inicial de agrupamento passou de 18 para 5 ms. Para avaliar a latência, use a saída direta, ataque curto, STRUM e ARP desligados.

## Escalas e resposta

Em SEL → KEYS, selecione ROOT e SCALE. Com F e MINOR, as brancas C D E F G A B tocam F G Ab Bb C Db Eb. CHROM mantém as notas originais. Em CH+LEAD os sete gatilhos F–B continuam cromáticos. O Dó seguinte inicia a escala do solo. As pretas repetem a branca imediatamente inferior no solo. Soltar uma tecla mantém o som enquanto a outra estiver pressionada. A gravação dos acordes continua cromática.

O FM1 agora tem 15 engines. MAMMOTH ocupa a antiga posição de SPRING. O firmware verifica teclas e MIDI depois do desenho, durante envios longos ao LCD e depois de preparar o próximo quadro. A latência física ainda precisa ser medida.

## Efeitos por parte

- COLOR oferece OFF e TAPE com DRIVE, TONE e MIX.
- MOTION oferece OFF, CHORUS e BIT CRUSH. BIT vai de 3 a 16 bits, RATE controla a taxa de amostragem de 1/32 à taxa original e MIX dosa o efeito.
- ECHO mantém FREE e SYNC. A segunda leitura dá largura às repetições e se cancela na soma mono.

- Em FXS → ECHO, comece com TAPE FREE, TIME 50 (205 ms), FEEDBACK 55 e MIX 30. O tempo varia de 35 a 715 ms em FREE. Em SYNC, o limite físico da linha é de aproximadamente 735 ms a 44,1 kHz. Divisões mais longas ficam nesse limite.
- As repetições perdem graves e agudos gradualmente. A saturação da fita atua sobre o sinal gravado. Acima de 90 de FEEDBACK as repetições podem crescer até a auto-oscilação. Comece com volume baixo. Volte FEEDBACK a zero para interromper a regeneração e deixe a última repetição sair.
- Em FXS → REVERB, selecione PLATE. Experimente DECAY 65, DAMP 40 e MIX 25. A e B mantêm caudas independentes.
- No FM1, teste primeiro uma nota curta em SINGLE. Em seguida, teste LAYER com dois reverbs, dois delays e oito vozes. Verifique se há estalos ao mover TIME, trocar de timbre ou soltar o acorde. Os testes automatizados usam o núcleo em computador e não medem a carga da CPU do FM1.


## Controles de palco

- SEL percorre KEYS, VOICE, MIDI, MIDI 2 e MOD WHEEL. KEYS ajusta ROOT, SCALE, GLIDE e TIME. VOICE escolhe mono/poli, prioridade, velocidade e transposição. MAMMOTH permanece mono.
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

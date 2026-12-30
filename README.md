# ANOMALY OS 0.28.0-test · SMK-37 Pro

Versão experimental com as 17 engines do ANOMALY 0.28.0. SCALE duas vezes abre VOICE. KEY VEL limita proporcionalmente teclas, pads e MIDI. TRANSP vai de −12 a +12 semitons. SCALE três vezes abre MIDI com BEND até 24. Cinco vezes abre MOD WHEEL. GLOBE duas vezes abre CHARACTER. A fila de notas é atendida durante o desenho e a transmissão da tela. O bloco de áudio passou de 256 para 128 amostras. A latência física ainda precisa ser medida.

 Somente SMK-37 Pro, identidade SMK-37 Pro_923. Não use no FM-1, Elite ou MKE. Testes automatizados do núcleo não validam o painel físico. Antes de instalar, faça e verifique um backup completo de 1 MiB e tenha o firmware original do seu modelo. [Backup e recuperação](https://github.com/genkigenki/fm1-to-smk37/blob/54252ffa2219e3c9cd7eb70f4e99b361eaa048e1/docs/02-update-and-recovery.md). Use um instalador compatível com o Pro que valide o modelo, inclusive ao retomar uma atualização. Nunca force uma identidade divergente. Para voltar ao original use o M-UPGRADE com o pacote de fábrica Pro.

| Controle | Função |
|---|---|
| K1 / K2 / K3 / K4 | Volume / tempo e páginas / engine / preset |
| K5–K8 | Quatro parâmetros da tela ou macros da parte em edição |
| KNOB BANK | Alternar edição A/B |
| FADER BANK | Alternar bancos de quatro faders |
| Faders A | Cutoff, ressonância, mix de echo, mix de reverb |
| Faders B | Nível A, nível B, pan A, pan B |
| Faders C | Tempo de echo, feedback, decay, damping |
| Setas | Preset anterior/seguinte em SINGLE ou foco A/B |
| PATCH / PARA | Home / Edit (filtro) |
| SCALE / CHORD / NOTE REPEAT | Keys e MIDI / Envelope / LFO |
| ARP | Arpejador e Strum. Segure para Chord |
| BT | Tap tempo, confirmar acorde. Segure para Parts |
| GLOBE | Global. Segure para Sync |
| FX | Color, Motion, Echo e Reverb |
| SEQ / SEQ PLAY / SEQ REC | Random / Hold (segure para Mix) / Chaos |
| OCT− e OCT+ | Oitavas. Os gatilhos mantêm a posição |
| Pitch e Mod | Bend e CC1 internos, ativos ao ligar |
| Teclado | 37 teclas C3–C6 com velocidade. Primeiro F–B cromático dispara acordes quando ativo |
| Pads | Duas fileiras cromáticas a partir de F3, de baixo para cima e da esquerda para a direita. Em KEYS, os sete primeiros duplicam os gatilhos de acordes |

Os faders atuam ao mover. Ative o filtro ou efeito na respectiva página. Comece com volume baixo, sem tocar nas rodas ao ligar. Teste a ordem dos encoders, as duas fileiras de pads, velocidade e oitavas, depois LAYER e CHORD + LEAD. Acordes persistem ao salvar uma cena. Áudio pela saída do teclado. USB MIDI em modo dispositivo. Sem USB Host, USB Audio, pedal ou Bluetooth neste port.

## Guia rápido da 0.28

Comece na tela inicial. Nas combinações, pressione primeiro PATCH e toque o segundo botão em menos de meio segundo. Solte ambos. Em uma tela especial, PATCH sozinho volta ao sintetizador. Para salvar use BT e espere a confirmação. Não desligue durante a gravação.

| Atalho | Função |
|---|---|
| PATCH + SCALE | MIDI OUT. PARA alterna execução e edição. Setas selecionam FM1 ou mapas B, C, D. SEQ PLAY envia Panic |
| PATCH + OCT+ | EQ e ANALOG. FX liga ou desliga o EQ. K4 controla variação analógica. K5–K8 controlam LOW, MID, frequência e HIGH |
| PATCH + NOTE REPEAT | SETLIST. K4 ou setas preparam a posição. K5 vincula uma cena. SEQ PLAY chama a posição e prepara a seguinte. Pad chama diretamente |
| PATCH + FX | Alterna efeitos momentâneos nos oito pads superiores. Segure para aplicar e solte para retornar |
| PATCH + ARP | Alterna disparo de acordes entre pads e teclas em CH+LEAD |
| PATCH + SEQ PLAY | Alterna o mapa de 16 cenas |
| PATCH + BT | Abre gravação de USER ou SCENE |
| PATCH + SEQ | Desfaz a última randomização disponível |
| PATCH + CHORD | Restaura as macros do algoritmo |
| PATCH + PARA | Restaura a engine em edição |
| PATCH + GLOBE duas vezes em até 3 s | Restaura os sons em edição. Não é um comando de gravação |
| Segurar PATCH por 0,65 s | HUSH interrompe as notas do sintetizador |
| PARA + K2 | Volume do instrumento |
| PARA + BT | PARTS em SINGLE ou troca de foco A/B. Também disponível em KNOB BANK |
| PARA + NOTE REPEAT | Alterna livre/sincronizado no LFO selecionado |
| PARA + ARP | Avança nas páginas de acordes |
| PARA + OCT− ou OCT+ | Transpõe os acordes. As duas oitavas com PARA voltam ao centro |
| PARA + SEQ | Ajustes de randomização |
| PARA + SEQ REC | CHAOS e envelope de CHAOS |

## Uso dos novos modos

Em MIDI OUT, teclas, pads, oito knobs, quatro faders e rodas enviam MIDI por USB dispositivo e TRS OUT experimental. O sintetizador fica silenciado. As setas mudam o mapa. As teclas OCT mudam a oitava. O mapa FM1 inicia no canal 1 com K5–K8 nos CCs 20–23. As rodas enviam pitch bend e CC1. O computador precisa atuar como host USB, ou use MIDI OUT para um receptor MIDI IN compatível. Evite duas rotas duplicadas.

Em MIDI MAP, K1 limita a velocity, K2 escolhe o canal das teclas e rodas, K3 seleciona o controle, K4 troca NOTE ou CC para pads, K5 define a nota ou CC e K6 o canal do controle. Pode tocar o pad para selecioná-lo. PARA volta a tocar. BT salva os quatro mapas, banco atual, setlist, EQ e intensidade analógica juntos. Solte as teclas antes de salvar. Esses dados são independentes das cenas.

SETLIST tem 16 posições. Cada uma referencia uma das cenas e usa o nome dela. Pode repetir cenas. Verde indica a posição chamada, âmbar a próxima. No mapa SCENES os pads apontam diretamente para as cenas originais. Em ambos os casos a mudança é imediata e interrompe notas anteriores.

Em PERFORM FX, os pads superiores da esquerda para a direita são SWEEP, RESONANCE, TAPE, BIT CRUSH, ECHO, FEEDBACK, REVERB e PITCH DIVE. A fileira inferior continua tocando. Para usar acordes e efeitos entre em CHORD PADS antes de ativar PERFORM FX. Os efeitos são momentâneos e não são gravados no preset.

GLOBE duas vezes abre CHARACTER. K5–K8 controlam AGE, WOW, FLUTTER e MIX. Se MIX estiver zerado, mover os outros parâmetros acima de zero liga o efeito em 100%. Reduza MIX para dosar ou zerar. O Master EQ é separado. ANALOG afeta afinação, ataque e brilho por voz, com variação de fase em engines compatíveis.

MELLOTRON oferece FLUTE, CHOIR, CELLO e VIOLINS. Os ciclos de timbres são sintetizados previamente para esta versão, não são gravações de um Mellotron físico. TONE ajusta brilho, AGE a saturação e perda de agudos, WOBBLE a afinação e SWELL o crescimento. PREPARED usa síntese aditiva inarmônica. METAL ajusta a inarmonicidade, MUTE o amortecimento, HAMMER o ataque e RING a ressonância.

O visor tenta identificar acordes de três ou mais notas e baixos invertidos. Usa sustenidos, MIN para menor e MAJ para maior com extensão. Se não reconhecer, apresenta as notas. O reconhecimento é heurístico. Em HARMONY há ORIGINAL, OPEN, DROP 2, DROP 3, ROOTLESS, QUARTAL, CLOSE e SMOOTH. A opção LEADING também pode suavizar os movimentos em outros voicings.

## Fontes e compilação

A saída TRS utiliza o HAL smk_uart_tx.h de M. Geisler (genkigenki/makkuro), sob GPL-3.0-only, [referência SMKTRON](https://github.com/4t59m4f784-creator/SMKTRON/blob/85dcd104d7b10a378e3c4399a21f0b2a7b35e18f/firmware/firmware/hal/smk_uart_tx.h). As fitas são geradas por smk37/tapes.py.


A rotina em .github/workflows/smk37.yml aplica h1.patch, fm1-024.patch, battery.py (sem leitura de bateria no SMK) , fm1-025.patch e smk-026.patch ao H1 v0.4.0, adapta uma cópia independente com smk37/adapt.py sobre genkigenki/Felucca b67312cd25bd01b097ed69388b83e86bd8449365 e compila com BOARD=smk37 MODEL=pro FELUCCA_SIZE=0 FELUCCA_CDC=0 FELUCCA_UAC=0 sh build.sh. Código combinado do teclado sob GPL-3.0-only. H1 de Jake Handy (MIT), Felucca de Leo Kuroshita e Hügelton Instruments, suporte SMK de M. Geisler (genkigenki). Consulte os avisos e licenças das bases e os créditos de samples.

## USER e SCENES

Em PLAY, K4 percorre os timbres da engine e os 8 USER ocupados em sequência. Voltar um passo a partir do primeiro timbre acessa o último USER. O som entra na hora e o visor mostra o número e o nome. Não há menu de importação.

Para salvar pressione PATCH + BT e solte. A tela sugere uma posição livre (se estiver cheio, confira o destino). K5 escolhe USER à esquerda ou SCENE à direita. Selecione o destino no pad correspondente ou em K4. K7 move o cursor e K8 muda a letra. BT grava, PATCH cancela. Para substituir, confirme novamente com BT. Se aparecer WAIT FOR SILENCE, solte as notas e aguarde as caudas antes de repetir BT. Espere SAVED antes de desligar. FLASH ERROR ou NO FREE SECTOR indica falha de leitura ou espaço insuficiente.

PATCH + SEQ PLAY alterna entre os pads de cena e o mapa anterior. As 16 cenas ocupam os pads da esquerda para a direita, 1–8 embaixo e 9–16 em cima. Azul indica ocupação, verde a última cena selecionada. Toque para carregar, inclusive durante a execução. O som anterior é interrompido. Neste mapa PATCH + BT já abre SAVE SCENE. Tocar o pad na tela de gravação apenas seleciona o destino.

USER guarda o som da parte em foco. SCENE inclui os sons ativos de SINGLE, LAYER ou CH+LEAD, foco, mix, afinação, disparo por pads ou teclas, escala, oitava, transposição, strum e cópia dos acordes. BPM, Character, master e canais MIDI continuam globais. Salve de novo a cena para atualizar a cópia. Bancos de 0.26 usam o mesmo formato inicial, com o oitavo acorde de cada banco vazio. Outros firmwares e restaurações podem apagar os bancos. Não há exportação nesta versão.

## CHORD PADS

PATCH + ARP entra em CH+LEAD com a parte A nos pads e a parte B nas 37 teclas. Repita o atalho ou toque EXIT para voltar aos gatilhos F–B em CH+LEAD. Para sair de CH+LEAD selecione SINGLE em PARTS.

| Fileira | Da esquerda para a direita |
|---|---|
| Superior | REC, HOLD, banco A, banco B, banco C, banco D, STOP, EXIT |
| Inferior | Acordes 1 a 8 do banco selecionado |

Toque REC na fileira superior, depois o destino na inferior. Toque até 5 notas diferentes mantendo ao menos uma pressionada até terminar. Soltar todas finaliza. Uma sexta nota cancela a tomada. Uma gravação válida substitui o acorde anterior sem confirmação. STOP cancela a tomada ou libera o acorde. HOLD mantém o acorde, e tocar outro pad substitui o anterior. Os pads lilás indicam acordes, rosa indica execução e o destino pisca durante REC. Se a harmonia automática estiver ligada, selecione SAVED para tocar o banco gravado. Gravar um acorde ativa SAVED.

O teclado guarda automaticamente o slot editado no banco global quando há silêncio. Aguarde CHORD SAVED. CHORD SAVE ERR indica falha de gravação. Abrir uma cena carrega sua cópia local dos acordes. Reiniciar recupera o banco global. Cinco vozes é o máximo, sujeito à proteção de carga do sintetizador.

## Guia rápido da 0.28

Comece na tela inicial. Nas combinações, pressione primeiro PATCH e toque o segundo botão em menos de meio segundo. Solte ambos. Em uma tela especial, PATCH sozinho volta ao sintetizador. Para salvar use BT e espere a confirmação. Não desligue durante a gravação.

| Atalho | Função |
|---|---|
| PATCH + SCALE | MIDI OUT. PARA alterna execução e edição. Setas selecionam FM1 ou mapas B, C, D. SEQ PLAY envia Panic |
| PATCH + OCT+ | EQ e ANALOG. FX liga ou desliga o EQ. K4 controla variação analógica. K5–K8 controlam LOW, MID, frequência e HIGH |
| PATCH + NOTE REPEAT | SETLIST. K4 ou setas preparam a posição. K5 vincula uma cena. SEQ PLAY chama a posição e prepara a seguinte. Pad chama diretamente |
| PATCH + FX | Alterna efeitos momentâneos nos oito pads superiores. Segure para aplicar e solte para retornar |
| PATCH + ARP | Alterna disparo de acordes entre pads e teclas em CH+LEAD |
| PATCH + SEQ PLAY | Alterna o mapa de 16 cenas |
| PATCH + BT | Abre gravação de USER ou SCENE |
| PATCH + SEQ | Desfaz a última randomização disponível |
| PATCH + CHORD | Restaura as macros do algoritmo |
| PATCH + PARA | Restaura a engine em edição |
| PATCH + GLOBE duas vezes em até 3 s | Restaura os sons em edição. Não é um comando de gravação |
| Segurar PATCH por 0,65 s | HUSH interrompe as notas do sintetizador |
| PARA + K2 | Volume do instrumento |
| PARA + BT | PARTS em SINGLE ou troca de foco A/B. Também disponível em KNOB BANK |
| PARA + NOTE REPEAT | Alterna livre/sincronizado no LFO selecionado |
| PARA + ARP | Avança nas páginas de acordes |
| PARA + OCT− ou OCT+ | Transpõe os acordes. As duas oitavas com PARA voltam ao centro |
| PARA + SEQ | Ajustes de randomização |
| PARA + SEQ REC | CHAOS e envelope de CHAOS |

## Uso dos novos modos

Em MIDI OUT, teclas, pads, oito knobs, quatro faders e rodas enviam MIDI por USB dispositivo e TRS OUT experimental. O sintetizador fica silenciado. As setas mudam o mapa. As teclas OCT mudam a oitava. O mapa FM1 inicia no canal 1 com K5–K8 nos CCs 20–23. As rodas enviam pitch bend e CC1. O computador precisa atuar como host USB, ou use MIDI OUT para um receptor MIDI IN compatível. Evite duas rotas duplicadas.

Em MIDI MAP, K1 limita a velocity, K2 escolhe o canal das teclas e rodas, K3 seleciona o controle, K4 troca NOTE ou CC para pads, K5 define a nota ou CC e K6 o canal do controle. Pode tocar o pad para selecioná-lo. PARA volta a tocar. BT salva os quatro mapas, banco atual, setlist, EQ e intensidade analógica juntos. Solte as teclas antes de salvar. Esses dados são independentes das cenas.

SETLIST tem 16 posições. Cada uma referencia uma das cenas e usa o nome dela. Pode repetir cenas. Verde indica a posição chamada, âmbar a próxima. No mapa SCENES os pads apontam diretamente para as cenas originais. Em ambos os casos a mudança é imediata e interrompe notas anteriores.

Em PERFORM FX, os pads superiores da esquerda para a direita são SWEEP, RESONANCE, TAPE, BIT CRUSH, ECHO, FEEDBACK, REVERB e PITCH DIVE. A fileira inferior continua tocando. Para usar acordes e efeitos entre em CHORD PADS antes de ativar PERFORM FX. Os efeitos são momentâneos e não são gravados no preset.

GLOBE duas vezes abre CHARACTER. K5–K8 controlam AGE, WOW, FLUTTER e MIX. Se MIX estiver zerado, mover os outros parâmetros acima de zero liga o efeito em 100%. Reduza MIX para dosar ou zerar. O Master EQ é separado. ANALOG afeta afinação, ataque e brilho por voz, com variação de fase em engines compatíveis.

MELLOTRON oferece FLUTE, CHOIR, CELLO e VIOLINS. Os ciclos de timbres são sintetizados previamente para esta versão, não são gravações de um Mellotron físico. TONE ajusta brilho, AGE a saturação e perda de agudos, WOBBLE a afinação e SWELL o crescimento. PREPARED usa síntese aditiva inarmônica. METAL ajusta a inarmonicidade, MUTE o amortecimento, HAMMER o ataque e RING a ressonância.

O visor tenta identificar acordes de três ou mais notas e baixos invertidos. Usa sustenidos, MIN para menor e MAJ para maior com extensão. Se não reconhecer, apresenta as notas. O reconhecimento é heurístico. Em HARMONY há ORIGINAL, OPEN, DROP 2, DROP 3, ROOTLESS, QUARTAL, CLOSE e SMOOTH. A opção LEADING também pode suavizar os movimentos em outros voicings.

## Fontes e compilação

A saída TRS utiliza o HAL smk_uart_tx.h de M. Geisler (genkigenki/makkuro), sob GPL-3.0-only, [referência SMKTRON](https://github.com/4t59m4f784-creator/SMKTRON/blob/85dcd104d7b10a378e3c4399a21f0b2a7b35e18f/firmware/firmware/hal/smk_uart_tx.h). As fitas são geradas por smk37/tapes.py.


A rotina em .github/workflows/smk37.yml aplica h1.patch, fm1-024.patch, battery.py (sem leitura de bateria no SMK) , fm1-025.patch e smk-026.patch ao H1 v0.4.0, adapta uma cópia independente com smk37/adapt.py sobre genkigenki/Felucca b67312cd25bd01b097ed69388b83e86bd8449365 e compila com BOARD=smk37 MODEL=pro FELUCCA_SIZE=0 FELUCCA_CDC=0 FELUCCA_UAC=0 sh build.sh. Código combinado do teclado sob GPL-3.0-only. H1 de Jake Handy (MIT), Felucca de Leo Kuroshita e Hügelton Instruments, suporte SMK de M. Geisler (genkigenki). Consulte os avisos e licenças das bases e os créditos de samples.

## USER e SCENE

Pressione PATCH e BT juntos e solte. K5 para a esquerda seleciona USER (8 por engine, parte em foco), para a direita SCENE (16). K4 ou K6 escolhe posição. K7 move o cursor e K8 altera a letra do nome de dez caracteres. Renomear seleciona SAVE. K3 para a direita salva, para a esquerda carrega. Confira a ação no visor e pressione BT para confirmar. Repita BT para substituir. PATCH cancela. Depois do último preset de fábrica, avance com K4 para percorrer os USER ocupados e confirme com BT.

Para gravar, solte as notas e aguarde as caudas. Se aparecer WAIT FOR SILENCE, espere e aperte BT novamente. Espere SAVED antes de desligar. FLASH ERROR ou NO FREE SECTOR indica falha de leitura ou espaço insuficiente. Os bancos usam somente setores vazios ou próprios na área de dados do SMK. Outros firmwares e restaurações podem apagar os bancos. Não há exportação nesta versão.

USER guarda o som editado, inclusive macros, envelope, LFOs, filtro, matriz, glide, efeitos e opções de MAMMOTH. SCENE guarda os sons ativos de SINGLE, LAYER ou CH+LEAD, foco, mix, afinação, divisão, escala, oitava, transposição, strum e bancos de acordes. Carregar interrompe as notas e substitui as edições atuais, incluindo os acordes em uma cena. BPM, Character, master e canais MIDI continuam globais.

MUTANT agora é um brass polifônico com CUTOFF, CONTOUR, SPREAD e SWELL. Esta versão também revisa as transições monofônicas e a cauda do Plate.

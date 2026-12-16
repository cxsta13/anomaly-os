# ANOMALY OS 0.9.0 • versão de teste

15 engines e 117 timbres. Base H1 0.4.0 de Jake Handy (MIT), commit d239dbf2133ad75c9c4cc6168c5a1ed64f959977. Cenas geradas em C em 240 × 240. O pacote antigo de ilustrações fica fora da compilação.

## Como testar

- PC ou Mac — abra ANOMALY-0.9.0-gfx.html no Chrome ou Edge, ative o áudio e use as teclas ou MIDI USB. O HTML inicia com os padrões a cada recarga.
- RemoteFM1 — importe anomaly-0.9.0-gfx.rfm1 (ABI 6).
- FM1 — imagem experimental anomaly-0.9.0-test.fwsc. Faça backup antes de instalar. Teste em bancada antes do palco. A compilação não valida o painel físico, o USB ou a carga de áudio ao vivo.

## Novidades da 0.9.0

- ENV alterna ADSR e GLIDE. Cada engine tem seu próprio ajuste. K1 escolhe OFF, ALWAYS ou LEGATO (teclas sobrepostas). K2 vai de 1 a 5000 ms. K3 vai de linear a exponencial. K4 escolhe TIME (tempo fixo) ou RATE (tempo por oitava). O primeiro toque parte da própria nota.
- DUB SIREN começa na nota MIDI. Em TEST TONE ou com RATE zerado nos demais timbres, mova PITCH com a nota pressionada para assumir o controle de 100 a 3200 Hz. A próxima nota volta ao teclado. Com RATE ativo nos outros timbres, PITCH controla o teto da varredura.
- EDIT + SEQ ajusta a variação local (20 pontos), a mutação (100%), a probabilidade independente por knob e a distribuição UNIFORM, CENTER ou EDGES. Pressione SEQ para variar ou segure por 650 ms para uma mutação. HOME + SEQ desfaz a última alteração.
- ECHO mantém só a fita, livre ou sincronizada. Todo boot começa nos padrões de fábrica. Alterações feitas durante a sessão ficam na RAM. Anote suas configurações antes de desligar.

## Performance

- ALGORITHM escolhe a engine. PRESETS muda o timbre. HOME volta e, segurado, interrompe as notas. SELECT controla BPM na tela inicial e nos efeitos.
- SAVE passa a TAP. Marque de dois a cinco toques, de 40 a 240 BPM. O núcleo prioriza MIDI Clock quando recebe F8.
- ARP alterna ARP e STRUM. Use OFF, UP, DOWN, ALT ou RANDOM. SPEED vai de 2 a 250 ms conforme a resolução do host. VEL cria uma rampa de velocidade. HUMAN varia tempo e intensidade. Janela inicial de 18 ms. Só um dos modos toca por vez.
- LFO alterna LFO 1, LFO 2 e MATRIX. EDIT + LFO na página do oscilador troca livre e sincronizado. Na matriz selecione o slot com K4, a fonte com K1, o destino com K2 e o valor bipolar com K3. Os quatro slots são globais e recebem os LFOs antes do controle DEPTH. Cada engine tem seus próprios dois LFOs.
- SEQ varia exclusivamente os quatro knobs. Segure para uma nova combinação. HOME + SEQ desfaz. EDIT + SEQ configura a intensidade. PLAY segura notas. REC aplica a macro configurada em EDIT + REC. GLO longo abre SYNC.
- FX percorre COLOR, MOTION, ECHO e REVERB. MOTION inclui CRUSH (BIT, RATE, MIX) e LESLIE (SLOW, FAST). TAPE tem inércia e leve flutuação. ECHO oferece OFF, TAPE FREE e TAPE SYNC. A duração máxima depende do buffer.
- ANOMALY mantém oito algoritmos. CHAOS modula afinação, velocidade e mutação harmônica.
- SURGE separa as subidas LIFTOFF e VERTIGO, a descida GRAVITY, o impacto AFTERSHOCK, o crash STARDUST, o reverso VACUUM e SUB DROP. Só SUPERNOVA dispara impacto ao soltar. K3 regula o impacto nesse preset.

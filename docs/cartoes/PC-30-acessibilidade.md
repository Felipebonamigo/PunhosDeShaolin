# PC-30: acessibilidade

**Objetivo:** uma aba "Acessibilidade" nas opções: tamanho do texto (0,8 a 1,6), cores dos jogadores (padrão ou para
daltonismo), clarões fortes (ligado/suave), câmera lenta (ligada/desligada) e vibração (0 a 100%). Cada jogador
ganha também uma forma (círculo, triângulo, quadrado, losango) no marcador e na faixa, para que a cor nunca seja a
única pista. As cores para daltonismo foram conferidas por simulação: as quatro se separam em protanopia,
deuteranopia e tritanopia; as padrão confundem o verde e o vermelho.
**O que o Felipe vê:** captura com 4 monges nas duas paletas lado a lado (as mesmas cenas passadas por um filtro de
deuteranopia), e vídeo de 30 s trocando o tamanho do texto e desligando clarões e câmera lenta.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (opções), PC-10 (cor dos jogadores) e PC-27 (legendas) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSAcessibilidade.*`, testado (2286 conferências): as duas paletas, a forma de cada jogador, a
  simulação de daltonismo e a diferença de cor; as opções novas no progresso.
- `FPDSOpcoes`: `TamanhoDoTexto`, `Paleta`, `bClaroes`, `bCameraLenta`, `Vibracao`.
- `UPDSInstanciaDoJogo`: `GetCorDoJogador` (linear, para o material), `GetFormaDoJogador`, `GetTamanhoDoTexto`,
  `GetIntensidadeDosClaroes`, `QuerCameraLenta`, `GetVibracao`. A câmera lenta da esquiva e da finalização já
  respeita a opção.
- Revisão de 16/12/2026, já no código: o evento `AoMudarOpcoes` da instância, no fim de todo `DefinirOpcoes` (para
  repintar o que foi pintado no BeginPlay); o volume das opções é aplicado de novo a cada mapa carregado (a troca de
  mapa podia tirar o mix e a música voltar a 100%).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Opcoes`: a aba Acessibilidade com os cinco controles, mexendo em `FPDSOpcoes` e chamando `DefinirOpcoes`.
3. Trocar a cor fixa dos jogadores (PC-10) por `GetCorDoJogador` na faixa, nas vestes e no marcador; o marcador ganha
   a forma de `GetFormaDoJogador`. A troca de paleta vale na hora, sem reabrir a fase: pintar no `Possessed` (ou na
   troca de controle), não no `BeginPlay` (quem entra no meio ainda não tem controle ali, e a cor vem do índice do
   controle), e de novo no `AoMudarOpcoes`.
4. Legendas, dicas e menus: a fonte multiplica por `GetTamanhoDoTexto`, sem cortar texto em 1,6 a 1080p; os widgets
   abertos refazem a fonte no `AoMudarOpcoes`.
5. Clarões: o pós-processo e os Niagara de clarão (finalização, poder, raio da fase 4) multiplicam a força por
   `GetIntensidadeDosClaroes`. O `AoClarear` traz só a cor e a duração: a opacidade vem de `GetOpacidadeDoClarao`,
   que já leva a opção em conta.
6. Vibração: todo Force Feedback do jogo passa a escala `GetVibracao` (0 desliga). A do combate já a usa (PC-59);
   a tocada em Blueprint, fora do combate, multiplica à mão. O tremor da câmera vai só ao controle do jogador 1:
   com uma tela só, é o certo.
7. Conferir jogando:
   - na paleta de daltonismo, com o filtro de deuteranopia do editor (Show > Visualize > Color Deficiency, se houver;
     senão pós-processo de simulação), os 4 marcadores se distinguem de longe;
   - texto em 1,6 cabe na legenda mais longa de `Data/Falas.csv` e na dica mais longa;
   - com câmera lenta desligada, esquiva perfeita e finalização seguem em tempo normal, e nada fica preso lento;
   - vibração 0 não vibra nada;
   - as opções ficam salvas depois de fechar o jogo;
   - trocar a paleta pela pausa repinta os monges na hora;
   - música em 20% continua em 20% ao passar para a fase seguinte;
   - câmera lenta desligada: na volta da câmera do chefe (PC-57) os inimigos comuns seguem em tempo normal; anotar
     no diário se ficar estranho na onda 5 da Sobrevivência.
8. Captura e vídeo (1920×1080) em `docs/img/pc-30/`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 7 passam.
- Captura, vídeo e diário.

## Diário
(o PC escreve aqui)

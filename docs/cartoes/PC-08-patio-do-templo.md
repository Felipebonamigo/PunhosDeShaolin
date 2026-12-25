# PC-08: o Pátio do Templo, do começo ao fim

**Objetivo:** a primeira fase jogável inteira. O Long anda pelo pátio, a arena tranca em cada uma das 4 ondas, os
inimigos entram pelos dois lados, cai chá e pergaminho, e no fim o Mestre Sombra. Dá para morrer, renascer, perder
tudo e tentar de novo, e para vencer e ver "fase concluída".
**O que o Felipe vê:** o executável de teste com a fase 1 e um vídeo de 2 a 3 min jogando ela do começo ao fim.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-02 (o pátio), PC-05 (Sombras que lutam) e PC-07 (Mestre Sombra) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Regras da fase no núcleo (`Nucleo/PDSFase.h`), testadas: as ondas de `Data/Ondas.csv` disparam pela distância do
  jogador mais adiantado; a arena (24 m, a tela do protótipo) tranca centrada nos jogadores e só abre quando todos os
  inimigos do mapa caem (invocados também); com dois jogadores nasce um inimigo a mais; a fase conclui no fim do
  comprimento de `Data/Fases.csv` (tabela nova). 3 vidas, renasce em 1,6 s com vida cheia, chi de pelo menos 30 e
  2,5 s intocável; fim de jogo quando ninguém está vivo nem tem vida. Itens: 14% de chance por inimigo comum, chá
  (+35 de vida) se alguém está abaixo de 60%, senão pergaminho (+60 de chi), 50 pontos.
- `APDSDiretorDaFase`: posto no chão no começo da fase, com a seta apontando para onde a fase anda. Faz nascer cada
  inimigo pelo Blueprint do mapa `Inimigos` (sombra → BP_Sombra...), segura os jogadores na arena, cuida das vidas e
  dos pontos, solta os itens. Eventos para a interface: `AoOndaComecar`, `AoOndaVencida` ("siga"), `AoCaminhoLivre`,
  `AoFaseConcluida`, `AoFimDeJogo`, `AoJogadorRenascer`; `RecomecarFase` reabre o mapa.
- `APDSItem`: chá e pergaminho no chão; o jogador pega passando por cima.
- Componente: `Renascer`, `GanharPontos`, intocável depois de renascer.

## Regras
- Arte do pátio: a do PC-02. Para a Garra e o Bruto, sem arte própria ainda, o `BP_Garra` e o `BP_Bruto` usam a
  malha do Sombra com outra cor (o Bruto um pouco maior). Tipo sem Blueprint no mapa nasce como o `sombra`, com um
  aviso no log: se aparecer o aviso, falta a linha no mapa.
- Itens com arte nossa simples: um bule de chá de barro e um pergaminho enrolado (Megascans ou malha simples).
- Nada pago; linha em `docs/licencas.csv` para cada asset. Assets só no repositório de arte.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. Mapa `L_Fase1_Patio`: o pátio do PC-02 esticado ao longo de 90 m (comprimento da tabela) e com pelo menos 9 m de
   largura de chão; paredes ou muros dos lados. `APDSDiretorDaFase` no começo, `Fase` = 1, seta para o fim,
   `bMostrarArena` ligado no ensaio. `Inimigos`: sombra → BP_Sombra, garra → BP_Garra, bruto → BP_Bruto,
   mestreSombra → BP_MestreSombra. A câmera fica à direita da seta, olhando para a esquerda: o fundo do cenário
   (os prédios do templo) vai do lado esquerdo da seta, e a frente (o lado da câmera) fica livre de parede alta.
3. `BP_Cha` e `BP_Pergaminho` (filhos de `APDSItem`) com malha e som; ligar no diretor. A base da malha no pivô
   (o diretor põe o item com o pivô no chão): se o bule afundar ou flutuar, acertar o pivô, não o código.
4. Interface (`WBP_Luta`): vida, chi, combo, pontos e vidas do jogador; aviso de onda ("Onda 2/4"), "SIGA" com seta,
   "CAMINHO LIVRE", "FASE CONCLUÍDA"; e `WBP_FimDeJogo` com "Tentar de novo" (chama `RecomecarFase`). A barra do chefe
   é a do PC-07.
5. Jogar a fase inteira e conferir:
   - cada onda tranca a arena e só libera quando o último cai; os inimigos entram andando pelos dois lados;
   - morrer tira uma vida e renasce na arena, piscando (intocável); sem vidas, aparece o fim de jogo e
     "Tentar de novo" recomeça a fase;
   - o chá cura e o pergaminho enche o chi;
   - a fase conclui só depois do Mestre Sombra, no fim do pátio;
   - 60 fps com a onda maior (2 Sombras, Garra e Bruto) e o Sopro;
   - pular num buraco do cenário (se houver) traz o monge de volta perto do grupo, piscando, sem perder a vida.
6. Ajustar `Data/Ondas.csv` (distâncias e quantidades) e `Data/Fases.csv` (comprimento) ao mapa real; anotar cada
   valor. A partir daqui as tabelas de fase passam a ser a fonte (o protótipo não manda mais nelas): anotar a data em
   `CLAUDE.md`, regra 3.
7. Empacotar um executável de teste (Development, Win64) com `Data/` junto ("Additional Non-Asset Directories to
   Copy") e confirmar que ele abre e joga a fase fora do editor.
8. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-08/patio-do-templo.mp4`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando; o executável roda fora do editor.
- Vídeo, linhas em `docs/licencas.csv` e diário com os valores ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- Vasos que quebram e soltam item (os do protótipo), passar vida e chi de uma fase para a outra, salvar o progresso,
  menu e escolha de monge, o segundo jogador.

## Diário
**24/12/2026, adiantado sem a Unreal** (o PC estava com o Detonauto). Nada disto foi compilado nem visto no jogo.
- Interface em C++, só passada no conferidor: `UPDSTelaDaLuta` (até 4 painéis, "ONDA 2/4", "SIGA", "CAMINHO LIVRE", "FASE
  CONCLUÍDA"), `UPDSPainelDoJogador`, `UPDSFimDeJogo` ("Tentar de novo") e `FPDSBarraQueEspera`, que a barra do chefe do
  PC-07 passou a usar. As peças com `BindWidget` dizem os nomes que o `WBP_Luta`, o `WBP_PainelDoJogador` e o
  `WBP_FimDeJogo` precisam ter. Textos já traduzidos em `Data/en/Textos.csv`.
- Pinceladas da interface: `Tools/gerar-pinceladas.py` (escreve em `Art/Interface/`).
- Cenário: 30 peças feitas por `Tools/blender/modelar-templo.py` (escreve em `Art/Templo/`), conferidas em foto do Blender.
  As funções comuns às peças pequenas foram para `Tools/blender/oficina.py`.
- Câmera, por conta feita no papel, a provar na tela: com os -28 graus de sempre, só aparecem uns 2,2 m de uma parede a
  6,5 m atrás do caminho, e o templo some. Usar `InclinacaoDaCamera` = -14 no mapa (a arena soma -10) e quatro
  `APDSTrechoDaCamera` com +6 graus e +400 cm: antes da onda 1, entre a 1 e a 2, antes do chefe e no fim.
- Planta pensada: portão arrombado (0 a 23 m), pátio do sino com a serra e a lua ao fundo (23 a 42 m), pátio de treino
  (42 a 55 m), templo com a escadaria de frente (55 a 81 m) e a subida final ao terraço (degraus em 81,5 m, fim em 88 m).
- Planta em `Tools/planta_do_patio.py` (só dados), vista pela câmera do jogo com `Tools/blender/ver-patio.py`; a montagem
  (`Tools/montar-pc08.py`) lê a mesma planta. Teste jogado em `Tools/testar-pc08-no-play.py`. Os dois ainda não rodaram.
- O teste cobre começo, vidas, "FIM DE JOGO", "Tentar de novo", as 4 ondas, itens e o fim da fase. Os 60 fps na onda 3 saem do
  `Tools/gravar-pc08.py`, o robô do vídeo. O executável se confere à parte.
- Falta: rodar tudo isto na Unreal e os passos deste cartão.

**25/12/2026, ainda sem a Unreal.**
- **Pausa sem volta, achada antes de rodar.** O modo de luta pausa sozinho quando a janela perde o foco ou um controle
  desliga, mas nada no jogo desfazia a pausa: no executável, um alt-tab congelaria a luta. O `montar-pc08.py` agora cria o
  `IA_Pausar` (Esc e Start), o `BP_ControleDoJogador` e o liga no `BP_ModoDeLuta`; a `UPDSTelaDaLuta` escreve "PAUSA"
  enquanto o jogo está parado. A tela de verdade da pausa é o PC-26. O teste ganhou a cena `pausa`.
- **Empacotar:** o `Config/DefaultGame.ini` diz o mapa que entra no pacote (`MapsToCook`). Mapa novo do jogo entra ali. O
  mapa de abertura é o `GameDefaultMap`, no `Config/DefaultEngine.ini`: era o `L_Teste`, agora é o `L_Fase1_Patio`.

**25/12/2026, montado, vestido e jogado na Unreal.**
- Passo 1: compila sem erro na 5.8.4. Passos 2 a 4: `Tools/montar-pc08.py` monta o mapa `L_Fase1_Patio` (303 peças, 33 luzes), os
  itens, a interface, os sons e o fundo.
- **Cada um com o seu corpo.** A regra lá de cima, da Garra e do Bruto com a malha do Sombra em outra cor, caducou: o Long é o
  MetaHuman de monge, e a Sombra, a Garra, o Bruto e o Mestre têm corpo e traje próprios, costurados por script no Blender
  (diário no PC-02). O elenco, no ensaio do Blender: `docs/img/pc-08/elenco-ensaio.jpg`. O Mestre veste a faixa vinho do clã
  com debruns de bronze velho; preto com dourado lembraria personagem de outro jogo.
- Passo 5: `Tools/testar-pc08-no-play.py`, a fase inteira jogada por script: 112 conferências, 0 falhas. Cobre a lista do passo,
  menos os 60 fps (abaixo) e o buraco no cenário, que o Pátio não tem.
- Defeitos achados jogando e corrigidos (os da câmera, do voo do morto, da marca de fogo, dos sons e do fundo, com o teste
  visto falhar antes):
  - o monge sumia pela metade na beira da frente da arena: a conta da câmera não via que perto dela cabe menos largura. E a engine
    segurava a altura vista, não a largura: em tela 16:10 a imagem mostrava 10% menos dos lados, e em ultrawide abriria duas
    vezes. O meio da câmera também anda mais na arena (6 m para cada lado, antes 4): a luta na parede não fica colada na borda;
  - o inimigo morto subia quase 4 m e saía pelo alto da tela: levava para a gravidade do mundo a velocidade da gravidade de luta;
  - o Sopro na parede deixava nela uma faixa escura: a marca de queimado agora só fica no chão;
  - quem era jogado por cima da balaustrada não voltava, e o Long se prendia atrás do pilar: duas paredes invisíveis seguram os
    lutadores a 4,8 m do meio (a estrela, os corpos soltos e as partes passam);
  - o clã era um vulto preto na noite: panos mais claros, um contorno leve na cor de cada um e uma luz que só pega em quem luta;
  - as serras de malha sumiam na névoa: agora são seis pinturas em camadas (`Tools/gerar-fundo.py`);
  - a caixa de acerto do ensaio aparecia na tela, o milhar saía à inglesa, "PáTIO" saía com o "á" minúsculo (virou regra no
    conferidor), e o fogo de fora do portão ardia sem lenha.
- **A placa travava ao abrir o mapa** (`DXGI_ERROR_DEVICE_HUNG` no primeiro quadro, 2 vezes em umas 17 aberturas), sempre no corte do
  Nanite para as sombras, com a luz do Lumen na fila paralela. É da engine 5.8.4 com placa NVIDIA; há relato igual no fórum da
  Epic. `r.Lumen.DiffuseIndirect.AsyncCompute=0` no `Config/DefaultEngine.ini` tira a luz da fila paralela. Depois dele, 24 aberturas
  seguidas do executável sem travar nenhuma.
- 60 fps: na onda 3 (2 Sombras, Garra e Bruto) com o Sopro, sem teto, em janela 1920×1080: média de 8,0 ms, o 1% mais lento em
  11,6 ms. **As medidas de antes, inclusive a do PC-07 (9 a 10 ms), estavam infladas:** 8 a 10 ms eram do roteiro em Python, que
  procurava o jogador entre todos os objetos a cada quadro. O roteiro agora guarda o que achou.
- Passo 6: nenhum valor das tabelas mudou. O mapa foi feito para as distâncias da `Data/Ondas.csv`.
- Sons: os lutadores e o pátio estavam mudos. Os de golpe e de ambiente são feitos por script (`Tools/gerar-sons.py`) e estão
  marcados como gerados por IA nas licenças. Falta voz.
- Passo 7: executável Development Win64 em `Saved/Pacote` (1,7 GB, 7 min 42 s para fazer, 0 erros), com as 62 tabelas de `Data/`
  dentro. Abre na fase em 4 s e joga fora do editor: andar, onda 1, socos, combo, pontos, pausa, volta e vida perdida, com teclas
  mandadas à janela. O `Data/` vai pelo `PunhosDeShaolin.Build.cs`, sem a opção de diretório que o passo cita. As teclas de hoje são
  WASD com J, K, L; as setas e o Z, X, C entram no PC-10. Na primeira abertura a imagem engasga uns 5 s: anotado no PC-55.
  (25/12, tarde: o erro de `GameFeatureData` do log sumiu no executável novo, com a regra marcada só para o editor.)
- Passo 8: `docs/img/pc-08/patio-do-templo.mp4` (2 min 22 s, com som). Quem joga é o robô do `Tools/gravar-pc08.py`. Ele passou as 3
  primeiras ondas com dois chás e sem morrer; na do Mestre precisou de 2 socorros de vida, o primeiro 6 s depois de ela começar:
  duas Sombras e o Mestre juntos apertam muito. Fica para o Felipe dizer se a dificuldade está certa.
- **Diversão e visual:** agora há um lugar para atravessar e não uma arena de teste. Cada onda pede uma luta diferente (duas
  Sombras, três, o Bruto com a Garra, o Mestre), e a noite com fogo, templo e serra ao fundo dá tamanho ao monge.

# PC-10: até 4 monges na mesma tela

**Objetivo:** o Pátio do Templo jogado por 4 pessoas juntas, numa câmera só que enquadra todo mundo, sem ninguém sair
da tela. Quem chega atrasado aperta Start e entra no meio da fase, perto do grupo.
**O que o Felipe vê:** um vídeo de 60 a 90 s com 4 monges (2 Long e 2 Shen, cada um na sua cor) cercados pela onda
maior do pátio; a câmera se afastando quando eles se espalham e voltando quando se juntam; um quarto jogador
entrando com Start no meio da luta.
**Teto de tempo:** 5 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 fechado (menu, escolha e modo de luta).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo, testado (349 conferências):
  - `Nucleo/PDSCamera.h`: a câmera do grupo olha o meio da caixa que cabe todos os vivos, 2 m adiante para onde a fase
    anda (na arena trancada, até 4 m do centro), e se afasta de 9 m até 16 m quando o grupo se espalha (a
    profundidade pesa 1,6×). Suavização igual à do protótipo. Ninguém se afasta mais de 14 m do resto do grupo. Quem
    entra no meio da fase nasce 1,5 m atrás do meio do grupo, intocável por 2 s.
  - A distância conta com o campo de visão de 55° (`CampoDeVisaoDaCamera`, o mesmo que a ponte põe na câmera): a
    câmera recua até o mais de fora caber com 1 m de margem, e espalhados ela deixa de olhar adiante. Assim o grupo
    mais espalhado que a separação deixa cabe a 16 m, e na arena quem foi até a parede cabe. Os trechos de câmera não
    aproximam além disso. Quem renasce volta perto de quem está de pé (sozinho, onde caiu).
  - Escolha para até 4: cada um entra com o próprio botão, já no monge seguinte ao do jogador de número menor mais
    próximo que está dentro (todos em ordem: Long, Shen, Long, Shen); vários podem ser o mesmo monge; Voltar é de
    cada um. No menu, a instância ouve cada aparelho (ver o PC-09): ninguém precisa de controle de jogador lá.
  - Controles (`ArranjoDosControles`): com o 1 sozinho, o controle 0 é dele, junto com o teclado; sem nenhum
    controle, o teclado se divide como no protótipo (1 nas setas, 2 no WASD, J faz o 2 entrar). Com o 1 jogando no
    teclado, quem pega o controle 0 e aperta Start entra como 2, e os controles passam a ir a partir do 2 ("Skip
    Assigning Gamepad to Player 1", ligado pelo código). Com dois ou mais dentro, ninguém troca de aparelho até a
    partida acabar: nem fase nova, nem controle que liga ou cai. Com os dois no teclado, controle ligado depois
    espera a próxima partida.
  - Ondas: um inimigo a mais por jogador além do primeiro, revezando os tipos da onda.
- `APDSModoDeLuta`: cria os 4 jogadores locais no começo da fase; só nasce lutador para quem entrou; `EntrarNaLuta`
  (com "CONTINUAR?" aberto, quem entra traz todos de volta; os mapas dos lutadores só se refazem se a divisão do
  teclado mudou). Cada jogador nasce no PlayerStart com Player Start Tag igual ao número dele (1 a 4), se houver.
  Controle desconectado pausa com o dono certo (com o teclado sozinho com o 1, o controle 0 é do 2).
- `APDSControleDoJogador` (novo controle de jogador): Start de quem está fora chama `EntrarNaLuta`; o Start do
  controle 0 com o 1 sozinho no teclado faz entrar o 2 (`EntrarNoControleDoUm`).
- A conta dos controles no Windows: o controle 0 pode dividir o aparelho 0 com o teclado; a instância conta ele
  quando há controle ligado e põe a conta no log ("Controles conectados: N ...") sempre que ela muda.
- `APDSDiretorDaFase`: câmera única (`Camera`, `InclinacaoDaCamera`, `AlturaDoOlhar`), todos os controles olham por
  ela; segura o grupo junto; põe quem entra perto do grupo.
- `APDSLutador`: os mapas de controle entram em `NotifyControllerChanged` (antes ficavam no `BeginPlay`, que roda
  antes de o lutador que o modo de jogo faz nascer ganhar controle); o movimento segue a câmera que se vê;
  teclado dividido com `MapaDasSetas`, `MapaDoWasd` e `AcoesDoWasd`.
- `Config/DefaultEngine.ini`: `bUseSplitscreen=False`. `Build.cs`: `EngineSettings` e `ApplicationCore`.

## Regras
- Cada jogador com a sua cor na faixa e nas vestes (jogador 1 açafrão, 2 azul, 3 verde, 4 vermelho), do mesmo
  MetaHuman: material com parâmetro, nada de malha nova por cor.
- 60 fps com 4 monges e a onda maior (6 inimigos com 4 jogadores) no PC do Felipe. Se não segurar, anotar o que pesa
  e baixar primeiro sombras e partículas de fundo, nunca o fogo dos golpes.
- Nada pago. Testar com os controles que o PC tiver; se tiver menos de 3, testar 4 jogadores com o teclado dividido
  mais os controles que houver e anotar no diário o que não foi possível ver.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. `BP_ControleDoJogador` (filho de `APDSControleDoJogador`): `MapaDeQuemEstaFora` com Start do controle e Enter;
   `AcaoEntrar`. Pôr no `BP_ModoDeLuta` como Player Controller Class.
3. Entrada (`Content/PunhosDeShaolin/Entrada/`): `IMC_Setas` (setas, Z, X, C, V, B, Espaço) e `IMC_Wasd` (WASD, J, K,
   L, U, I, H) com as ações `IA_Wasd_*`; ligar em `BP_Long` e `BP_Shen` (`MapaDasSetas`, `MapaDoWasd`, `AcoesDoWasd`).
   O `MapaDeControles` de sempre continua para quem joga com controle. No teclado dividido o mapa dos monges não
   entra: pôr também no `IMC_Setas` as ações da pausa do PC-26, com Trigger when Paused (`IA_Pausar` no Esc,
   `IA_NavegarNaPausa` nas setas para cima e para baixo, `IA_ConfirmarNaPausa` no Enter, `IA_VoltarNaPausa` no
   Backspace, `IA_Mudo` no M). Sem isso, no teclado dividido ninguém pausa, e o alt-tab pausa sem volta.
4. Cores: parâmetro de cor na faixa e nas vestes; o lutador pega a cor pelo índice do jogador ao ganhar controle
   (Blueprint fino, no `BP_Long`/`BP_Shen`).
5. `WBP_Luta` para até 4: a barra de cada um num canto (vida, chi, pontos, vidas, na cor dele) e "Aperte Start" no
   canto de quem está fora. Criar uma vez só, no controle do jogador 1 (índice 0): o `BeginPlay` do
   `BP_ControleDoJogador` roda nos 4, e cada um criaria a sua.
6. `L_Fase1_Patio`: 4 PlayerStart lado a lado, com Player Start Tag 1, 2, 3 e 4; tirar `bMostrarArena`; ajustar no
   diretor `InclinacaoDaCamera` e `AlturaDoOlhar`, e em `Nucleo/PDSCamera.h` as distâncias mínima e máxima e a
   separação máxima, até 4 monges espalhados caberem com folga (anotar os valores; mudar a constante no núcleo e rodar
   `Tools/testar-nucleo.sh`). Mudar o campo de visão pede mudar junto `MeiaLarguraPorDistancia` (a tangente da metade;
   o teste confere). Se o de cima ou o de baixo da tela é que sai (a profundidade), é `PesoDoLado` ou a inclinação,
   não a largura.
7. Conferir jogando:
   - 1, 2, 3 e 4 jogadores escolhidos no menu nascem com o monge e a cor certos;
   - com 1 jogador a câmera fica como antes (perto); com 4 espalhados ela se afasta e ninguém sai da tela;
   - ninguém consegue correr para longe do grupo; quem renasce volta para perto;
   - os 4 começam lado a lado, cada um no seu PlayerStart, ninguém dentro do outro;
   - Start no controle de quem está fora o faz entrar perto do grupo, piscando; sem controle, J faz o 2 entrar;
   - a conta dos controles no log ("Controles conectados: N") bate com 0, 1 e 2 controles ligados, e o Start de
     cada controle chega a um jogador diferente; se não, copiar as linhas do log no diário (a nuvem acerta a conta);
   - com um controle: o 1 jogando no teclado, um amigo pega o controle, aperta Start e entra como 2; com o 1
     jogando no controle, o Start pausa; na escolha do menu, o mesmo com o botão de confirmar;
   - desligar o controle do 2 pausa com o 2 de dono; com "CONTINUAR?" na tela, o Start de quem está fora traz
     todos de volta;
   - no teclado dividido, Esc pausa e despausa, e o alt-tab volta com Esc;
   - os inimigos dividem a atenção entre os 4 (o cerco e as fichas de ataque continuam funcionando);
   - a passagem para a próxima fase leva os 4 com os seus pontos e vidas;
   - 60 fps no pior momento.
8. Vídeo (1920×1080, 60 fps) em `docs/img/pc-10/quatro-na-mesma-tela.mp4`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 7 passam, jogando, no executável.
- Vídeo e diário com os valores ajustados da câmera.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Notas da revisão (15/12/2026)
- Duas finalizações ao mesmo tempo: a câmera lenta só volta ao normal quando a última acaba.
- O Golpe Conjunto não puxa o monge caído, no ar, preso ou finalizando (conta como fora, igual ao morto).
- Com 4 monges, as fichas de ataque continuam 2 no total e cada inimigo só troca de alvo quando o dele sai da luta.
  Se a luta ficar vazia para 4, anotar no diário: a nuvem decide com o Felipe (fichas por monge ou mais fichas).

## Fica para depois
- Golpe Conjunto para quem está de chi cheio junto.
- Sangue e desmembramento: cartão PC-11 (já escrito).
- Pausa (Start de quem já está dentro).

## Diário
**25/12/2026, na Unreal.** Montado, testado no editor e filmado (`docs/img/pc-10/quatro-na-mesma-tela.mp4`).
- **Teste (`Tools/testar-pc10-no-play.py`), 0 falhas em cada parte:** `grupo` 21, `piso` 12, `entrada` 19, `teclado` 21.
- **O que o jogo tinha de errado e foi corrigido:**
  - os cinco inimigos iam todos no mesmo monge. Agora cada um escolhe o mais perto com um desconto de 4 m por inimigo que
    já está em cima (`EscolherQuemAtacar`, no núcleo). As fichas de ataque continuam duas;
  - o ponto de nascer de cada jogador saía sorteado: a engine o escolhia no `Login`, antes de saber de que jogador era o
    controle, e guardava (`ShouldSpawnAtStartSpot`, no modo de luta);
  - com o grupo espalhado, a câmera a 16 m via o vazio embaixo do piso, que acabava 2,4 m antes da borda da tela. O
    `montar-pc10.py` põe mais duas fileiras de lajes na frente do Pátio.
- **Câmera, sem ajuste:** 900 cm com o grupo junto, 1518 cm com ele espalhado por 13,8 m, e todos na tela.
- **Quadros na onda maior, com o teto de 60:** média de 16,7 ms e 1% pior de 17,9 ms, gravando a tela. Falta medir sem teto.
- **Diversão e visual, em uma linha:** com quatro, a luta se espalha pela arena e cada um tem a sua briga; a faixa na cor do
  jogador deixa achar o seu monge num relance.
- **Falta conferir:** no executável (só o editor foi jogado), com controles de verdade (a conta no Windows, o Start de cada
  um, o controle desligado que pausa), a passagem de fase com os quatro (ainda só há uma fase) e a aprovação do Felipe.

**25/12/2026, adiantado sem a Unreal** (o PC estava com o Detonauto). Nada disto foi compilado nem visto no jogo.
- **Cor de cada jogador:** o lutador põe a cor do jogador no dado de cada peça do corpo (`CorDoJogador`, Custom Primitive
  Data) quando ganha controle, e de novo se a paleta de daltonismo muda. O `M_Pano` mistura essa cor ao pano o tanto que
  a tinta pedir (`DoJogador`: a faixa toda, a túnica 35%). Quem não é de jogador fica como era, sem material novo. Quem
  joga sozinho também: o monge usa as cores do traje, e passa à cor do jogador quando o segundo entra.
- **"Aperte Start para entrar":** pulsa no canto de quem está fora e tem um controle livre (`Convite`, no
  `UPDSPainelDoJogador`). No teclado dividido não aparece: quem joga sozinho veria o convite a partida inteira.
- **`pds.Controles N`** (console, fora da versão final): finge N controles ligados, para testar e filmar os 4 jogadores.
- **`Tools/montar-pc10.py`:** `IA_Entrar` no `IMC_DeFora` (Start e Enter), `IMC_Setas` e `IMC_Wasd` com as teclas do
  protótipo (U agarra e I defende no WASD; no teclado inteiro, o I agarra), a túnica e a faixa do Long, e o convite no
  `WBP_PainelDoJogador`. O Esc pausa no `IMC_Setas`. Rodar depois do 07, do 08 e do 09, sempre que um deles rodar de novo.
- **`Tools/testar-pc10-no-play.py`**, em três partes: `grupo` (quatro escolhidos no menu, onda maior, câmera, separação,
  quem cai), `entrada` (o convite e quem chega com Start, com a arena trancada) e `teclado` (dois no mesmo teclado, com
  teclas de verdade).
- **`Tools/gravar-pc10.py`:** quatro robôs, um por jogador, na onda maior; mede os quadros nela.
- Mudou para quem joga: sem controle ligado, o jogador 1 passa das letras para as setas (Z, X, C, V, B, espaço), porque o
  WASD fica para o segundo. Com um controle ligado, o teclado inteiro é dele, como antes.
- Sem os aparelhos não dá para conferir: a conta dos controles no Windows, o Start de cada um e o controle desligado que
  pausa. Fica para quem tiver os controles na mão.
- 27/12/2026: **a câmera de dois a quatro foi refeita**, a pedido do Felipe ("ache a melhor tela"): três quartos, ângulo fixo, e só a distância
  muda (bíblia, seção 3). Comparadas cinco câmeras em quatro arrumações do grupo (`Tools/comparar-cameras.py`); em 24 de 24 medidas os quatro
  cabem inteiros, com o menor monge entre 15,6% e 28,6% da altura da imagem. Repetidas no jogo as cenas que dependem da câmera no PC-08, 10, 12, 13, 17, 18, 83, 84, 99, 100, 101 e o
  Bambuzal inteiro com quatro (PC-105), com 0 falhas. Vídeo: `docs/img/pc-10/camera-de-quatro.mp4`. Não medido no executável.

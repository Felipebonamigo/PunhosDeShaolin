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
    aproximam além disso. Quem renasce volta perto de onde caiu (sem passar dos limites do grupo).
  - Escolha para até 4: cada um entra com o próprio botão, já no monge seguinte ao de quem entrou antes (Long, Shen,
    Long, Shen); vários podem ser o mesmo monge; Voltar é de cada um.
  - Controles: com controle para todos, controle 0 no jogador 1 (que também tem o teclado); faltando um, o teclado
    fica só com o 1 e os controles vão a partir do 2 ("Skip Assigning Gamepad to Player 1", ligado pelo código);
    sem nenhum controle, o teclado se divide como no protótipo (1 nas setas, 2 no WASD, J faz o 2 entrar).
  - Ondas: um inimigo a mais por jogador além do primeiro, revezando os tipos da onda.
- `APDSModoDeLuta`: cria os 4 jogadores locais no começo da fase; só nasce lutador para quem entrou; `EntrarNaLuta`.
- `APDSControleDoJogador` (novo controle de jogador): Start de quem está fora chama `EntrarNaLuta`.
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
   O `MapaDeControles` de sempre continua para quem joga com controle.
4. Cores: parâmetro de cor na faixa e nas vestes; o lutador pega a cor pelo índice do jogador ao ganhar controle
   (Blueprint fino, no `BP_Long`/`BP_Shen`).
5. `WBP_Luta` para até 4: a barra de cada um num canto (vida, chi, pontos, vidas, na cor dele) e "Aperte Start" no
   canto de quem está fora.
6. `L_Fase1_Patio`: tirar `bMostrarArena`; ajustar no diretor `InclinacaoDaCamera` e `AlturaDoOlhar`, e em
   `Nucleo/PDSCamera.h` as distâncias mínima e máxima e a separação máxima, até 4 monges espalhados caberem com
   folga (anotar os valores; mudar a constante no núcleo e rodar `Tools/testar-nucleo.sh`). Mudar o campo de visão
   pede mudar junto `MeiaLarguraPorDistancia` (a tangente da metade; o teste confere). Se o de cima ou o de baixo
   da tela é que sai (a profundidade), é `PesoDoLado` ou a inclinação, não a largura.
7. Conferir jogando:
   - 1, 2, 3 e 4 jogadores escolhidos no menu nascem com o monge e a cor certos;
   - com 1 jogador a câmera fica como antes (perto); com 4 espalhados ela se afasta e ninguém sai da tela;
   - ninguém consegue correr para longe do grupo; quem renasce volta para perto;
   - Start no controle de quem está fora o faz entrar perto do grupo, piscando; sem controle, J faz o 2 entrar;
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
(o PC escreve aqui)

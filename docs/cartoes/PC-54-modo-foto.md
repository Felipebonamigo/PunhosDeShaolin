# PC-54: modo foto

**Objetivo:** o jogo é para ser bonito de ver, e quem joga vai querer guardar o golpe. Na pausa, o item novo "Modo
foto" solta a câmera do grupo: o dono da pausa a leva para onde quiser, dentro de 15 m do ponto que ela olhava (sem
atravessar parede nem descer abaixo do chão), gira, inclina e escolhe campo de visão, desfoque, foco, filtro
(Natural, Preto e branco, Sépia, Nanquim, Entardecer, Inverno) e vinheta num painel. Confirmar esconde o painel para
a foto (a captura é a da Steam, F12, ou a do sistema); Voltar devolve a câmera ao grupo e o menu da pausa. O jogo
fica parado o tempo todo.
**O que o Felipe vê:** vídeo de 40 s na fase 1: o Long no meio de um chute com 3 Sombras em volta, a pausa, o modo
foto, a câmera descendo até a altura do chão e girando até o rosto do Long, o desfoque no fundo, o filtro Nanquim, o
painel escondido; Voltar e a luta seguindo de onde parou. E 3 fotos tiradas assim em `docs/img/pc-54/`.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-26 (pausa) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSModoFoto.*`: a câmera presa no raio e acima do chão, andar e girar pela guinada, o painel com 7
  itens dando a volta, os limites de cada ajuste, o Recentrar (volta a câmera e mantém filtro e desfoque), o f-stop
  do desfoque (f/32 a f/1.2), o foco automático no ponto olhado, as cores dos filtros e os textos do painel. A pausa
  ganhou o item Modo foto entre Opções e Recomeçar. 4063 conferências.
- `APDSModoDeLuta`: `AoMudarModoFoto`, `EstaNoModoFoto`, `PainelDaFotoEscondido`, `GetAjusteDaFoto`,
  `GetFiltroDaFoto`, `GetNomeDoAjusteDaFoto(Ajuste)` e `GetValorDoAjusteDaFoto(Ajuste)`. Ele move a câmera do
  diretor (com varredura no canal Camera contra parede), põe a pós-produção da foto por cima da que a câmera tinha e
  devolve tudo ao sair (Voltar, Continuar, Start, Recomeçar, Menu, ou um controle que cai e muda o dono da pausa).
  Enquanto a foto está aberta, os controles fazem o tick completo pausados (senão a vista não seria relida com o
  jogo parado). No teclado dividido, o que chega pelo jogador 1 vale para o dono da foto.
- `APDSDiretorDaFase`: `GetOlharDaCamera` e `GetChaoDoOlhar` (o chão de verdade embaixo, por um traço no
  WorldStatic).
- `APDSControleDoJogador`: `MapaDaFoto` (ligado só no controle do dono, prioridade 10) e as ações
  `AcaoMoverNaFoto`, `AcaoGirarNaFoto`, `AcaoSubirNaFoto` e `AcaoAjustarNaFoto`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Criar as 4 ações (`IA_MoverNaFoto` e `IA_GirarNaFoto` 2D, `IA_SubirNaFoto` e `IA_AjustarNaFoto` 1D), todas com
   "Trigger when Paused", e o `IMC_Foto`: analógico esquerdo e WASD → Mover; analógico direito e setas → Girar
   (para cima no analógico olha para cima); gatilho direito e E → Subir, gatilho esquerdo e Q → Subir negado;
   direcional esquerda e direita, Z e C → Ajustar; e R e F → `IA_NavegarNaPausa` (R para cima, F negado), porque
   as setas do teclado viram Girar e o painel ficaria sem cima e baixo no teclado (no controle, o direcional para
   cima e para baixo continua no mapa dos monges). Ligar tudo no `BP_ControleDoJogador`.
3. Conferir que o analógico esquerdo, no modo foto, não anda pelo menu (o `IMC_Foto` tapa o mapa dos monges); se
   andar, marcar "Consume Input" nas ações da foto.
4. `WBP_Pausa`: o item "Modo foto" entre Modo Aprendiz (PC-64) e Recomeçar; some enquanto `EstaNoModoFoto`. A interface da luta,
   os anúncios e as setas dos jogadores também somem (escutam `AoMudarModoFoto`).
5. `WBP_ModoFoto`: um painel estreito à esquerda com os 7 itens (`GetNomeDoAjusteDaFoto` e
   `GetValorDoAjusteDaFoto`), o marcado em destaque, e embaixo a legenda dos botões (mover, girar, subir, esconder
   o painel, voltar). Some todo com `PainelDaFotoEscondido`.
6. Conferir: a câmera não atravessa parede nem o chão; não passa de 15 m do grupo; Recentrar volta ao lugar; o
   jogador 2 não mexe na foto do jogador 1; Start sai da foto e continua a luta; o filtro e o desfoque não ficam na
   câmera depois de sair; no teclado dividido, quem pausou pelo WASD também move a câmera.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-54/modo-foto.mp4` e as 3 fotos.

## Regras
- Nada pago. Fonte do painel a mesma da pausa.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 6 passam.
- Vídeo, fotos e diário.

## Diário
(o PC escreve aqui)

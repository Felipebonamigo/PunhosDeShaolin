# PC-49: cerco de 360°

**Objetivo:** os inimigos cercam o monge de todos os lados, como a bíblia pede (§2 e §4), em vez de só pela
esquerda e pela direita numa linha (o cerco do protótipo 2D). E o cerco segue a câmera, não o X do mundo.
**O que o Felipe vê:** vídeo de 40 s, de cima e na câmera do jogo: uma onda de 6 Sombras chegando e se espalhando em
volta do Long (frente, trás e lados), e o golpe direcional (PC-18) fazendo sentido contra elas.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 (o Sombra luta de volta) e PC-18 (esquiva e direcional) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSCerco.*`: as vagas em volta de cada monge (com um ou dois inimigos, os dois lados da tela,
  como antes; com mais, o círculo inteiro, sempre com uma vaga em cada lado) e quem fica com cada uma (a livre mais
  perto de onde o inimigo está, o par mais perto primeiro: ninguém atravessa o monge). 3813 conferências. Com
  número ímpar, a vaga de 90° fica longe da câmera (corrigido depois da revisão: caía entre a câmera e o monge).
- `APDSInimigo::PontoNoCerco` (o Aproximar anda até a vaga) e `DireitaDaTela` (a direita da câmera do primeiro
  jogador; o `EixoDoCerco` só vale sem câmera). Os invocados do Feiticeiro nascem nesse eixo também.
- Revisão de 17/12/2026, já no código: o cerco só guiava a chegada. Agora quem espera a ficha longe da vaga (chegou
  pelo lado errado, alguém morreu e abriu buraco, o monge andou) se ajeita até ela a meio passo (`RitmoAoRodear` 0,5;
  folga de 40 cm), de frente para o alvo (`bOrientRotationToMovement` desligado só enquanto rodeia), e o caminho até a
  vaga contorna o monge 45° por vez (`AnguloAteAVaga`, `RaioDoContorno`) em vez de cortar por ele. O atirador saiu do
  círculo (ficava com a vaga do lado da câmera, fora do quadro, e tirava vaga dos de perto): fica no lado da tela em
  que está (`VagaDoAtirador`, 0° ou 180°). A vaga na parede, num vão sem chão, na área de uma armadilha do cenário ou
  a menos de 70 cm de outro monge não serve (`VagaServe`): o inimigo vem pelo lado em que já está. A direita da tela e
  os controles dos monges usam o giro do trilho da câmera do grupo (`APDSDiretorDaFase::GiroDoTrilho`): a volta da
  câmera lenta do chefe não gira mais o cerco nem o analógico. O `LadoDoCerco` do núcleo ficou sem uso na ponte (o
  sorteio fica, para não mudar a sequência da luta). 5545 conferências.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Ensaiar numa arena com 6 Sombras e `bMostrarDecisao` ligado: elas se espalham em volta do monge e não se
   amontoam num lado; quando uma morre, as outras se reacomodam devagar, de frente para ele, sem cruzar por cima.
   O `bMostrarDecisao` escreve o que a IA decidiu ("espera", "vem"), não desenha a vaga.
3. Conferir que só dois atacam por vez (as fichas não mudaram) e que os de trás esperam na vaga, encarando.
4. Na fase 1 de ponta a ponta: o cerco não empurra inimigo para fora da área andável nem para dentro de parede
   (se empurrar, anotar onde). Ensaios a mais: 1 arqueiro com 4 Sombras (ele fica no lado da tela dele, fora do
   círculo); o monge na beira de um vão e ao lado do braseiro (ninguém espera no vão nem no fogo); 4 monges juntos
   (a vaga de um não cai no corpo do outro); todos os inimigos chegando por um lado só (os de trás contornam).
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-49/cerco-de-360.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências dos passos 2 a 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

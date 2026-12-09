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

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Ensaiar numa arena com 6 Sombras e `bMostrarDecisao` ligado: elas se espalham em volta do monge e não se
   amontoam num lado; quando uma morre, as outras se reacomodam sem cruzar por cima do monge.
3. Conferir que só dois atacam por vez (as fichas não mudaram) e que os de trás esperam na vaga, encarando.
4. Na fase 1 de ponta a ponta: o cerco não empurra inimigo para fora da área andável nem para dentro de parede
   (se empurrar, anotar onde; a nuvem pode pôr a vaga dentro dos limites da arena).
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-49/cerco-de-360.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências dos passos 2 a 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

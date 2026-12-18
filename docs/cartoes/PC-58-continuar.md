# PC-58: "Continuar?"

**Objetivo:** cair com o grupo todo não precisa jogar fora meia hora de história. Quando todos ficam sem vidas na
história (ou numa fase avulsa), a tela mostra "CONTINUAR?" com uma contagem grande de 10 até 1. O Start de qualquer
jogador traz o grupo de volta ali mesmo, de vida cheia e com as vidas do começo, mas com os pontos zerados (o placar
não premia quem comprou mais tempo). A contagem chegando a zero é o fim de jogo de sempre. Sobrevivência e Desafio
dos Quatro não continuam: o fim é a medida deles.
**O que o Felipe vê:** vídeo de 30 s: dois monges caindo sem vidas na fase 2, a contagem, o Start no 6, os dois de
volta lutando com os pontos em zero; depois, a contagem indo até o fim e a tela de fim de jogo.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-26 (pausa) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSContinuar.*`: quem pode continuar, a contagem de 10 s, o número da tela arredondado para
  cima, o Start que aceita uma vez só e a contagem que fecha uma vez só. 4204 conferências.
- `APDSDiretorDaFase`: o fim de jogo virou `EncerrarJogo` (recordes, placar e `AoFimDeJogo`), chamado direto na
  Sobrevivência e no Desafio dos Quatro, e na história só quando a contagem zera. `AoAbrirContinuar`,
  `AoContinuar`, `GetNumeroDoContinuar`, `EstaNoContinuar`, `GetContinuacoes` e `AceitarContinuar`, que levanta
  todos onde caíram (dentro da arena), zera vidas, levantar e pontos, e avisa `AoJogadorRenascer` de cada um.
  A contagem anda no tempo real (a câmera lenta não a estica).
- `APDSModoDeLuta::ApertouPausa`: com a tela aberta, o Start continua em vez de pausar.
- Revisão: quem entra de pé durante a contagem (o Start de um controle que estava fora) fecha a tela e a luta
  segue; "Voltar ao menu" no meio da contagem registra o fim de jogo (`DesistirDoContinuar`); nenhuma cena abre por
  cima da contagem; quem continuou não ganha "fase sem morrer" e a experiência da fase conta desde o zero; o bônus
  de estilo de antes do Continuar se perde.
- **Para o Felipe decidir:** o "Recomeçar fase" da pausa volta os pontos e as vidas guardados na entrada da fase,
  então quem continuou recupera os pontos de antes recomeçando. Padrão até ele decidir: fica assim (recomeçar
  também refaz a fase inteira). Recomeçar no meio da contagem é desistir: o fim de jogo vale e a fase recomeça do
  zero, sem os pontos guardados.
- Revisão de 18/12/2026, já no código: o Start de um segundo jogador apertado junto não abre a pausa logo depois do
  aceite (`ContinuouHaPouco`, 0,75 s em tempo real); a legenda e a dica do companheiro caído só saem com outro monge
  de pé (com todos caídos, a dica ficava na fila e aparecia depois do Continuar).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Montar a tela no `WBP_` da luta: "CONTINUAR?" e o número grande (`GetNumeroDoContinuar`), aberta no
   `AoAbrirContinuar` e fechada no `AoContinuar` e no `AoFimDeJogo`. Um som curto a cada número, se houver um livre
   na biblioteca (linha em `docs/licencas.csv`). A tela não toma a entrada (nada de "Input Mode UI Only": o Start
   chega pelo modo de luta); no teclado dividido, o Start do lado WASD também aceita.
3. Conferir: os inimigos continuam de pé durante a contagem e ninguém apanha caído (a música e as armadilhas seguem);
   dois jogadores apertando Start juntos continuam sem abrir a pausa; depois do Start, os monges ficam intocáveis o
   tempo do renascer de sempre; os pontos aparecem zerados na tela. Nos mapas com vão, deixar o KillZ logo abaixo
   dele.
4. Conferir que a fase seguinte não traz pontos velhos e que o placar da história conta só o que veio depois.
5. Conferir na Sobrevivência que a tela não abre (o fim vem direto).
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-58/continuar.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências dos passos 3 a 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

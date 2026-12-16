# PC-28: resultado da fase

**Objetivo:** no fim de cada fase, depois da cena do fim, uma tela com a ficha de cada monge lado a lado (pontos da
fase, derrubados, finalizações, maior combo, nota máxima, dano levado, quedas, companheiros levantados, esquivas
perfeitas, armadilhas) e os destaques: "Punho de Ferro", "Intocável", "Anjo da Guarda", "Cabeça-Dura"... Cada monge
ganha no máximo um, empate não dá destaque, e sozinho não há destaque. A tela espera todos apertarem um botão
(depois de 1,5 s) ou segue sozinha em 20 s.
**O que o Felipe vê:** vídeo de 40 s com 3 monges terminando a fase 1: a tela com as três fichas, dois destaques, os
"pronto" acendendo um por um e a fase 2 abrindo.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (diretor da fase), PC-10 (4 na mesma tela) e PC-27 (cena do fim) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSResultado.*`, testado (992 conferências): fichas, destaques sem empate e um por monge, a tela que
  espera todos.
- `Data/Destaques.csv`: dez destaques, na ordem em que são dados; nome, descrição e limite ajustáveis sem compilar.
- `UPDSComponenteCombate`: a ficha (`GetFichaDaFase`), contada no combate e no diretor.
- `APDSDiretorDaFase`: `AoResultado(Fichas, Destaques)`, `AoMongePronto(Jogador)`, `AoFecharResultado`,
  `EstaNoResultado`, `EstaProntoNoResultado`, `GetTempoQueFaltaNoResultado`. O botão vem pelo subsistema, como na
  cena da história.
- Revisão de 16/12/2026, já no código:
  - fechado o resultado (e o santuário), a luta segue parada até a próxima fase, que abre em 0,5 s (antes os monges
    ficavam 4 s soltos: andavam, apanhavam das armadilhas e podiam cair no fim de jogo com a fase vencida);
  - na última fase, a próxima tela espera quem está escrevendo as iniciais do placar (antes, a volta ao menu as
    fechava com as letras de antes);
  - quem aperta Start na cena do fim aparece no resultado, mas fica fora dos destaques ("Intocável" sem ter lutado);
  - a pose de levantar o companheiro e as dicas não ficam por cima da tela.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Resultado`: uma coluna por monge, na cor dele, com os números da ficha e o destaque em cima (nome e
   descrição, com o valor). O "pronto" acende no `AoMongePronto`; um relógio discreto com o tempo que falta. Abre no
   `AoResultado`, fecha no `AoFecharResultado`. Números que contam subindo, um toque de gongo por destaque. O
   `AoTempoDaFase` (PC-33) chega antes do `AoResultado`: ouvir os dois no `BP_DiretorDaFase` (ou ler
   `GetTempoDeLuta`), não num widget criado no `AoResultado`. Sem pegar foco nem usar UIOnly. A faixa "FASE
   CONCLUÍDA" e o clarão saem junto com a cena do fim: decidir se a faixa some quando a cena começa (diário).
3. Conferir jogando:
   - com 1 monge: a ficha aparece, sem destaque;
   - com 2 ou 3: cada um tem no máximo um destaque; quem empatou não ganha aquele;
   - os pontos da ficha são só os desta fase (não os trazidos da anterior);
   - quem levantou um companheiro tem o número certo em "levantou";
   - apertar na primeira fração de segundo não conta; o pronto de um não fecha a tela dos outros;
   - em 20 s a tela fecha sozinha e a fase 2 abre logo depois, sem os monges voltarem a andar;
   - durante a tela, nenhum golpe sai;
   - um monge que entra na cena do fim tem ficha, mas nenhum destaque;
   - `bTocarCenas` desligado: o resultado sai sem destaques (a tabela deles é lida junto com as cenas).
4. Vídeo (1920×1080, 60 fps) em `docs/img/pc-28/resultado.mp4`.

## Regras
- Nada pago. Interface no estilo do jogo (pincel), sem copiar tela de resultado de outro jogo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam, jogando.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

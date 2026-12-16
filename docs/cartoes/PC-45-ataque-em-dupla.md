# PC-45: ataque em dupla

**Objetivo:** premiar quem luta junto. Dois monges batendo no mesmo inimigo, um logo depois do outro, fazem golpes
em dupla: tiram um pouco mais, e o quarto golpe alternado joga o inimigo para o alto para os dois emendarem no ar.
**O que o Felipe vê:** vídeo de 40 s com 2 monges: Long e Shen alternando socos numa Sombra, os punhos acendendo
na barra dela (2, 3), o lançamento no quarto golpe com o brilho e o som, e o destaque "Dois Punhos" no resultado.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-21 (juntos é melhor) e PC-28 (resultado da fase) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDupla.*`: janela de 0,8 s, +15% de dano no golpe em dupla, corrente que sobe a cada troca de
  monge (o mesmo monge batendo de novo mantém a corrente, sem subir) e lança na quarta (1300 cm/s). Ação de estilo
  `Dupla`, `Duplas` na ficha da fase, destaque "Dois Punhos" (`Data/Destaques.csv`) e conquista "Irmãos de Templo"
  (100 golpes em dupla; 29 conquistas). 3483 conferências.
- `UPDSComponenteCombate`: cada inimigo guarda a corrente; o golpe do monge passa pela regra antes de bater e o estado
  só fica se o golpe tirou vida (defendido, esquivado ou protegido não contam). Evento `AoGolpeEmDupla(Alvo, Corrente,
  bLancou, Parceiro)` em quem bateu; `GetCorrenteDaDupla()` no inimigo; `Duplas` em `FPDSFichaDaFase`; medida `duplas`
  para a conquista.
- Revisão de 16/12/2026, já no código: o lançamento da dupla só tira do chão: o quarto golpe num inimigo que já está
  no ar segue o malabarismo e a cravada (antes, o chute aéreo do quarto golpe cancelava a cravada e relançava a 1300).
  `bLancou` só vem verdadeiro com o inimigo lançado de fato (falso no chefe, na armadura, no firme, no pisão, no alvo
  já no ar e no que morreu: o morto voa derrubado, sem o sino). O evento ganhou `Parceiro`, o jogador (0 a 3) do golpe
  anterior, para a faísca nas cores dos dois com 3 ou 4 jogadores. A ficar como está (decisão): a joelhada, o
  arremesso, a arma arremessada e o Golpe Conjunto não entram na corrente; o terceiro soco sozinho ainda lança chefe e
  Bruto, como no protótipo (só a dupla não os lança).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Barra de vida do inimigo: dois punhos pequenos que acendem com `GetCorrenteDaDupla` (2 e 3 acendem; volta a 0
   quando a janela passa).
3. No `AoGolpeEmDupla` do monge: faísca nas cores dos dois monges no ponto do golpe (`GetCorDoJogador` do dono de
   quem bateu e do `Parceiro`); com `bLancou`, um anel de chi maior, som de sino curto e um tremor de câmera médio.
   A barra vê no máximo a corrente 3: depois do lançamento ela volta a 1 (apagada).
4. Tela de resultado: o destaque "Dois Punhos" com o ícone dos dois punhos (vem da tabela, só precisa do ícone).
5. Conferir jogando com 2 controles:
   - sozinho nunca acende os punhos;
   - golpe defendido não acende nem conta;
   - alternando rápido, o quarto golpe lança; os dois conseguem emendar no ar;
   - chefe e Bruto (armadura): levam o bônus, mas não voam no quarto golpe (`bLancou` vem falso). O quarto golpe
     do teste não pode ser o terceiro soco, que lança sozinho (regra de antes; anotar no diário se incomodar);
   - um inimigo lançado, o quarto golpe é o chute aéreo: ele é cravado e quica, não sobe de novo;
   - com 3 jogadores, a faísca sai nas cores dos dois que alternaram;
   - batendo no chefe protegido ou num inimigo que esquivou, os punhos não acendem.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-45/ataque-em-dupla.mp4`.

## Regras
- Nada pago. Efeitos e som com o que já existe no projeto (PC-19, PC-20).

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

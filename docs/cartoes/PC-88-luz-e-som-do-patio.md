# PC-88: a luz, o clima e o som de ambiente do Pátio

**Objetivo:** dar ao Pátio o clima que o define: a noite de festival virando incêndio, com o fogo quente das lanternas
e dos braseiros contra o azul da noite. É o que mais dá "cara de filme" por hora gasta (`docs/plano-de-producao.md`,
seção 5, item 3). Lumen, névoa, o ar cheio de coisa, o fogo dos golpes iluminando o cenário de verdade e o som de
ambiente que faz o lugar existir mesmo sem luta.
**O que o Felipe vê:** 60 s andando pela fase sem luta (luz e som), 2 min da onda maior com 4 jogadores e 4 capturas
paradas, do mesmo ponto das do PC-87, para comparar antes e depois.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-87 (o cenário) fechado. O PC-78 ajuda (o perfil portátil do passo 6), mas não é obrigatório.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. O perfil de efeitos por plataforma (`Nucleo/PDSDesempenho.*`, PC-78) e o som do golpe em camadas
  (`UPDSComponenteSom`) já existem; aqui é luz, névoa, partículas e som de ambiente.

## Passos
1. **Luz principal:** lua fraca e azulada, alta, com sombra longa; céu com névoa e as lanternas do festival subindo ao
   longe, que ninguém mais acende (roteiro, 0.1).
2. **Luzes de destaque:** lanternas de papel (luz quente e mole, que balança com o vento), braseiros, o telhado
   queimando ao fundo do salão (a luz mais forte da fase, que cresce do começo ao fim), velas no salão.
3. **O ar:** fumaça do incêndio entrando no pátio, brasas e cinza no ar, poeira nos golpes, névoa baixa no vale.
4. **O golpe ilumina:** o fogo e o chi dos poderes acendem o cenário em volta por um instante (poucas luzes curtas no
   Niagara), sem estourar a exposição.
5. **Leitura:** as poças e a pedra molhada refletem o fogo; o sino e a escadaria se leem contra o fundo. Os monges e
   os inimigos se destacam do fundo em toda a fase.
6. **Perfil portátil:** a mesma fase com `-Perfil=portatil` (PC-78). Anotar no diário o que se perde. A luz do
   Switch 2 sem Lumen vira cartão próprio quando houver o kit.
7. **Som de ambiente:** vento da montanha, fogo crepitando (mais forte perto do salão), sinos de vento, bandeiras
   batendo, madeira estalando, gritos e gongos distantes da invasão. Em camadas que mudam por trecho, abaixo da trilha
   (PC-19). Sons grátis (Fab, Freesound com licença CC0), com linha em `docs/licencas.csv`.
8. **Medir:** `stat unit` e `stat gpu` na onda maior, com 4 jogadores e todos os efeitos. A meta é 16,6 ms no PC do
   Felipe.

## Regras
- **Nada pago.** Só o grátis, cada item com a sua linha em `docs/licencas.csv`.
- Assets só no repositório de arte, nunca no Git deste repositório.
- Sem truque que não vá para o jogo: a luz é a do jogo, na câmera do jogo.

## Critério de pronto
- Vídeos em `docs/img/pc-88/`: `patio-sem-luta.mp4` (60 s) e `patio-onda-maior.mp4` (2 min), mais as 4 capturas.
- Os tempos de quadro do passo 8 e o que se perde no perfil portátil, no diário.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

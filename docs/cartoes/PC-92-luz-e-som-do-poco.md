# PC-92: a luz, o clima e o som de ambiente da Cisterna

**Objetivo:** dar à Cisterna o clima que o define: o escuro quase total, com as almas azuis como única luz e o fogo
dos golpes como a única luz quente. É o que mais dá "cara de filme" por hora gasta (`docs/plano-de-producao.md`, seção
5, item 3). Lumen, névoa, o ar cheio de coisa, o fogo dos golpes iluminando o cenário de verdade e o som de ambiente
que faz o lugar existir mesmo sem luta.
**O que o Felipe vê:** 60 s andando pela fase sem luta (luz e som), 2 min da onda maior com 4 jogadores e 4 capturas
paradas, do mesmo ponto das do PC-91, para comparar antes e depois.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-91 (o cenário) fechado. O PC-78 ajuda (o perfil portátil do passo 6), mas não é obrigatório.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. O perfil de efeitos por plataforma (`Nucleo/PDSDesempenho.*`, PC-78) e o som do golpe em camadas
  (`UPDSComponenteSom`) já existem; aqui é luz, névoa, partículas e som de ambiente.

## Passos
1. **Luz principal:** nenhuma luz de céu: o ambiente quase preto, com um mínimo de luz para os monges nunca sumirem
   (luz de preenchimento fraca e fria, presa à câmera ou ao grupo).
2. **Luzes de destaque:** as almas azuis nas paredes (luzes frias e pequenas, que se mexem devagar), a névoa do abismo
   acesa de baixo, os olhos e as rachaduras do Gigante.
3. **O ar:** névoa subindo do abismo, gotas caindo, poeira de pedra nos golpes, partículas azuis perto das almas.
4. **O golpe ilumina:** o fogo e o chi dos poderes acendem o cenário em volta por um instante (poucas luzes curtas no
   Niagara), sem estourar a exposição.
5. **Leitura:** no escuro, a borda do abismo, os espetos e as correntes precisam se ler: um brilho de borda, a névoa
   acesa de baixo; os golpes de fogo e de chi iluminam a parede de verdade. Os monges e os inimigos se destacam do
   fundo em toda a fase.
6. **Perfil portátil:** a mesma fase com `-Perfil=portatil` (PC-78). Anotar no diário o que se perde. A luz do
   Switch 2 sem Lumen vira cartão próprio quando houver o kit.
7. **Som de ambiente:** gotas e eco longo, vento subindo do abismo, correntes rangendo, pedras rolando ao longe,
   sussurros das almas (sem palavras), o passo grave do Gigante antes de ele aparecer. Em camadas que mudam por
   trecho, abaixo da trilha (PC-19). Sons grátis (Fab, Freesound com licença CC0), com linha em `docs/licencas.csv`.
8. **Medir:** `stat unit` e `stat gpu` na onda maior, com 4 jogadores e todos os efeitos. A meta é 16,6 ms no PC do
   Felipe.

## Regras
- **Nada pago.** Só o grátis, cada item com a sua linha em `docs/licencas.csv`.
- Assets só no repositório de arte, nunca no Git deste repositório.
- Sem truque que não vá para o jogo: a luz é a do jogo, na câmera do jogo.

## Critério de pronto
- Vídeos em `docs/img/pc-92/`: `poco-sem-luta.mp4` (60 s) e `poco-onda-maior.mp4` (2 min), mais as 4 capturas.
- Os tempos de quadro do passo 8 e o que se perde no perfil portátil, no diário.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

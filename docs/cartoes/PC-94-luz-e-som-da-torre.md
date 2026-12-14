# PC-94: a luz, o clima e o som de ambiente da Torre

**Objetivo:** dar à Torre o clima que a define: a tempestade, com chuva forte, relâmpagos que clareiam tudo por um
instante e, no alto, o ritual acendendo. É o que mais dá "cara de filme" por hora gasta (`docs/plano-de-producao.md`,
seção 5, item 3). Lumen, névoa, o ar cheio de coisa, o fogo dos golpes iluminando o cenário de verdade e o som de
ambiente que faz o lugar existir mesmo sem luta.
**O que o Felipe vê:** 60 s andando pela fase sem luta (luz e som), 2 min da onda maior com 4 jogadores e 4 capturas
paradas, do mesmo ponto das do PC-93, para comparar antes e depois.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-93 (o cenário) fechado. O PC-78 ajuda (o perfil portátil do passo 6), mas não é obrigatório.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. O perfil de efeitos por plataforma (`Nucleo/PDSDesempenho.*`, PC-78) e o som do golpe em camadas
  (`UPDSComponenteSom`) já existem; aqui é luz, névoa, partículas e som de ambiente.

## Passos
1. **Luz principal:** céu de tempestade, escuro e frio, com relâmpagos de fundo de tempos em tempos (fora do relógio
   da armadilha do raio, para não confundir) que clareiam a fase inteira por um quadro.
2. **Luzes de destaque:** as tochas da torre (apagando e voltando com o vento), a luz dos vitrais por dentro, o
   círculo do ritual e as três pedras, no verde-pálido da energia do poço (o mesmo da corrupção da Floresta).
3. **O ar:** chuva pesada e respingos, vento empurrando a névoa, poças com respingo nos passos, vidro e faíscas nos
   golpes.
4. **O golpe ilumina:** o fogo e o chi dos poderes acendem o cenário em volta por um instante (poucas luzes curtas no
   Niagara), sem estourar a exposição.
5. **Leitura:** a marca do raio e a do ritual se leem antes de queimar, mesmo com o relâmpago de fundo; a beirada se
   vê contra o vazio. Os monges e os inimigos se destacam do fundo em toda a fase.
6. **Perfil portátil:** a mesma fase com `-Perfil=portatil` (PC-78). Anotar no diário o que se perde. A luz do
   Switch 2 sem Lumen vira cartão próprio quando houver o kit.
7. **Som de ambiente:** chuva forte, vento uivando nas ameias, trovão casado com cada relâmpago de fundo, vidro
   vibrando nos vitrais, o pulso do ritual que acelera na luta com o Feiticeiro. Em camadas que mudam por trecho,
   abaixo da trilha (PC-19). Sons grátis (Fab, Freesound com licença CC0), com linha em `docs/licencas.csv`.
8. **Medir:** `stat unit` e `stat gpu` na onda maior, com 4 jogadores e todos os efeitos. A meta é 16,6 ms no PC do
   Felipe.

## Regras
- **Nada pago.** Só o grátis, cada item com a sua linha em `docs/licencas.csv`.
- Assets só no repositório de arte, nunca no Git deste repositório.
- Sem truque que não vá para o jogo: a luz é a do jogo, na câmera do jogo.

## Critério de pronto
- Vídeos em `docs/img/pc-94/`: `torre-sem-luta.mp4` (60 s) e `torre-onda-maior.mp4` (2 min), mais as 4 capturas.
- Os tempos de quadro do passo 8 e o que se perde no perfil portátil, no diário.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

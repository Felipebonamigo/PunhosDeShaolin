# PC-16: as armadilhas do cenário

**Objetivo:** jogar o inimigo no cenário vale mais do que bater até ele cair (bíblia, princípio 3: estilo é
recompensa). Cada fase tem as suas: braseiro e sino no Pátio, estacas e raízes na Floresta, abismo e espetos no
Poço, beirada e raio na Torre. Inimigo comum arremessado nas estacas, no abismo ou nos espetos morre na hora; chefe
só leva o dano. O sino deixa tonto quem está em volta, pronto para a finalização. Quem jogou ganha pontos e chi.
**O que o Felipe vê:** vídeo de 60 a 90 s no `L_Treino`, com as 8 armadilhas, e o texto de estilo subindo na tela.
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-06 (agarrão e arremesso) e PC-11 (sangue) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `Data/Armadilhas.csv`: uma linha por armadilha (dano no voo, se mata no voo, dano andando, quanto prende,
  recarga, raio e tempo do tonto do sino, ciclo e aviso do raio, pontos e chi de estilo, se pega os monges).
- Núcleo `Nucleo/PDSArmadilha.*`, testado (601 conferências): o que acontece com quem chega voando (arremessado ou
  lançado) e andando, a recarga, o estilo com o multiplicador do combo e o relógio do raio (a marca acende antes).
- `APDSArmadilhaDoCenario` (`Public/PDSArmadilhaDoCenario.h`): caixa `Area`, `Malha`, `IdDaArmadilha`, `Desfase`
  (raios fora de compasso), `PontoDeVolta` (o monge que cai no abismo volta pela beirada, com o dano), efeitos e
  sons (parado, toque, badalada, marca e raio) e os eventos `AoCairNaArmadilha` e `AoEstilo`.
- No combate: `Atordoar` (o sino; chefe só cambaleia), `Prender` (as raízes), `GetQuemMeJogou` (arremesso e
  lançamento por golpe) e `GanharEstilo`. O subsistema da luta lê a tabela.
- Os pontos do inimigo que o cenário mata (armadilha, raio, tronco) vão para quem o empurrou: o último monge que o
  acertou ou arremessou, até 3 s antes (`GetQuemMeEmpurrou`; decisão do Felipe, 15/12/2026). O estilo continua só
  de quem o jogou na armadilha.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Um `BP_Armadilha_<id>` para cada linha, filho de `APDSArmadilhaDoCenario`, com malha e Niagara:
   - `braseiro`: bacia de ferro com brasas e fogo vivo (`EfeitoParado`), faíscas e fumaça no toque;
   - `sino`: sino de bronze grande num pórtico de madeira; onda de ar e poeira na badalada, som grave e longo;
   - `estacas`: bambus cortados em ponta, lascas e sangue no toque;
   - `raizes`: raízes que saem do chão e se fecham no pé (sem dano);
   - `abismo` e `beirada`: caixa na borda, névoa subindo, `PontoDeVolta` em terra firme;
   - `espetos`: espetos de ferro enferrujado no chão da caverna;
   - `raio`: marca no chão acendendo (`EfeitoDaMarca`) e o raio caindo (`EfeitoDoRaio`), luz forte de um quadro.
3. Pôr as armadilhas no `L_Treino` e nas fases (bíblia, seção 8), sem tapar o caminho das ondas.
4. `WBP_Luta`: escutar `AoEstilo` e subir o texto "+500 ESTILO" sobre quem jogou.
5. Conferir jogando:
   - arremesso nas estacas mata o Sombra na hora; o Mestre Sombra só leva o dano;
   - quem arremessou ganha o estilo e também os pontos do Sombra (os pontos sobem na barra dele); o Sombra que
     entra sozinho no braseiro, sem ninguém o ter acertado há mais de 3 s, não dá pontos a ninguém;
   - o monge passa pelas estacas sem se ferir e se queima no braseiro;
   - o sino badala e os inimigos em volta ficam tontos (finalização liberada); o chefe só cambaleia;
   - as raízes prendem por pouco mais de 1 s e não pegam de novo antes de 4 s;
   - o monge que cai no abismo volta pela beirada, com o dano;
   - a marca do raio acende pouco mais de 1 s antes; quem sai a tempo não leva;
   - 60 fps com 8 inimigos, 4 monges e as armadilhas acesas.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-16/armadilhas.mp4`.

## Regras
- **Originalidade:** armadilhas do gênero (fogo, espeto, abismo) podem; nada de cenário copiado de outro jogo
  (nem a ponte com espetos embaixo, nem o poço de ácido de lá). As nossas têm a cara do templo, da floresta, do poço
  e da torre.
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas; o log não mostra erro de tabela.
- As conferências do passo 5 passam, jogando.
- Vídeo e diário com os números ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

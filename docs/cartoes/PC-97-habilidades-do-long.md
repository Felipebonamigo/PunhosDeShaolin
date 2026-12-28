# PC-97: as seis habilidades do Long

**Objetivo:** as seis habilidades do Long funcionando e bonitas, cada uma mudando de verdade como se luta.
**O que o Felipe vê:** vídeo de 60 a 90 s no `L_Treino`, uma habilidade por vez contra um grupo de inimigos, e uma
luta curta com cada lado inteiro.
**Teto de tempo:** 12 h (2 h por habilidade). Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-96 (a tela da árvore) e PC-14 (os poderes de cada monge) fechados.

## As habilidades
| Id | O que faz | Imagem que se busca |
|---|---|---|
| `rastroDeBrasa` | O Sopro do Dragão deixa um corredor em chamas por 3 s | Fogo que ilumina a pedra molhada; o chão esfria do laranja ao preto |
| `passoDeCinza` | Na esquiva perfeita, reaparece atrás de quem atacou | O corpo se desfaz em cinza e se refaz, com ar tremendo |
| `redemoinho` | A Garra Flamejante termina num vórtice que puxa o grupo | Brasas e poeira girando rente ao chão |
| `chuvaDePalmas` | Depois do soco 3, segurar o soco: rajada até soltar | Cada palma empurra o ar, a chuva e a poeira |
| `coroaDeBrasas` | A Coluna de Brasa vira um anel de colunas em volta | Colunas sobem em sequência e acendem o pátio |
| `palmaDoSilencio` | Segurar o poder e soltar: a onda atravessa a fila | O som some, e só então a onda distorce o ar |

## Passos
1. Uma habilidade de cada vez, até o fim: regra no núcleo, ponte, animação, efeito, som, captura.
2. Ordem: `rastroDeBrasa` (a mais simples), `passoDeCinza`, `redemoinho`, `chuvaDePalmas`, `coroaDeBrasas`, `palmaDoSilencio`.
3. Mostrar a primeira ao Felipe antes de fazer as outras: ela acerta o nível do visual.
4. Medir o quadro com 8 inimigos e a habilidade mais pesada na tela.
5. Atualizar a lista de golpes da pausa e o vídeo em `docs/img/pc-97/`.

## Regras
- Os números (dano, chi, tempo, alcance) entram em `Data/`, junto com o efeito que os usa, e se acertam jogando.
- Regra nova vai para o núcleo com teste visto falhar antes; a ponte só chama (`docs/online-depois.md`).
- Sempre pelo `UPDSInstanciaDoJogo::TemHabilidade(Jogador, Habilidade)`: sem a habilidade, o golpe fica como é hoje.
- 60 fps com 8 inimigos; a opção "Clarões" desligada suaviza; versão leve no Switch 2.
- Nada de forma ou nome de golpe de outro jogo (`docs/arvore-de-habilidades.md`, "Originalidade"). Nada pago.

## Critério de pronto
- As seis funcionam e somem quando a escolha é outra; 16,6 ms por quadro com 8 inimigos; o Felipe aprovou o vídeo.

## Diário
(o PC escreve aqui)

- 28/12/2026: a regra do Rastro de Brasa está no núcleo (`PDSBrasa`, com os números em `Data/NumerosDasHabilidades.csv`) e testada. Falta a ponte,
  o fogo no chão, o teste jogado e o vídeo.
- 28/12/2026: o Rastro de Brasa está no jogo. O chão abre em fendas de brasa que esfriam até a cinza, com línguas de fogo baixas por cima. Quem pisa
  é interrompido e perde 3 de vida a cada meio segundo; quem pula passa; o monge não se queima; quem morre no fogo conta para o Long. Dois
  corredores cruzados, de dois Longs, queimam uma vez só por batida. `testar-pc97-no-play.py` (`brasa` e `brasaDosQuatro`): 17 conferências, sem
  falha. Quatro monges e dois corredores a 1080p: 8,3 ms por quadro em média. Falta medir com 8 inimigos. Vídeo em
  `docs/img/pc-97/rastro-de-brasa.mp4`. As outras cinco esperam o Felipe ver esta.

# Balanço (gerado)

Gerado por `Tools/gerar-balanco.sh` com as regras do núcleo e as tabelas de `Data/`. Não editar à mão: mude as
tabelas e gere de novo. É a conta, não a sensação: o PC confirma jogando.

- Sequência de socos do Long: 21 de dano; do Shen: 26.
- Vida do Long: 100; do Shen: 120.
- "Sequências": quantas sequências de socos do Long derrubam o inimigo (arredondado para cima).
- "Golpes no Long": quantos golpes médios do inimigo (pelo peso da IA) o Long aguenta de vida cheia.
- Nas elites, o dano é o médio vezes o da elite, sem o arredondamento de cada golpe (aproximado).

## Inimigos comuns

| Inimigo | Vida (Fácil / Normal / Difícil) | Sequências (F / N / D) | Dano no Long (F / N / D / Aprendiz) | Golpes no Long (F / N / D / Aprendiz) |
|---|---|---|---|---|
| Sombra | 21 / 30 / 39 | 1 / 2 / 2 | 4,5 / 6,8 / 9,2 / 4,2 | 23 / 15 / 11 / 24 |
| Garra | 38 / 55 / 72 | 2 / 3 / 4 | 6,0 / 9,0 / 13,0 / 5,0 | 17 / 12 / 8 / 20 |
| Bruto | 91 / 130 / 169 | 5 / 7 / 9 | 10,8 / 17,0 / 23,5 / 10,5 | 10 / 6 / 5 / 10 |
| Arqueiro | 24 / 35 / 46 | 2 / 2 / 3 | 5,0 / 8,0 / 11,0 / 5,0 | 20 / 13 / 10 / 20 |
| Lobo-Raiz | 28 / 40 / 52 | 2 / 2 / 3 | 4,0 / 6,0 / 8,0 / 4,0 | 25 / 17 / 13 / 25 |
| Alma Presa | 24 / 35 / 46 | 2 / 2 / 3 | 5,0 / 8,0 / 11,0 / 5,0 | 20 / 13 / 10 / 20 |
| Guarda da Torre | 49 / 70 / 91 | 3 / 4 / 5 | 7,0 / 10,0 / 14,0 / 6,0 | 15 / 10 / 8 / 17 |

## Elites (no Normal)

| Inimigo | Elite | Vida | Sequências | Dano no Long | Golpes no Long | Pontos |
|---|---|---|---|---|---|---|
| Sombra | comum | 30 | 2 | 6,8 | 15 | 100 |
| | Veterano | 51 | 3 | 8,1 | 13 | 200 |
| | Veloz | 27 | 2 | 6,8 | 15 | 150 |
| | Couraçado | 39 | 2 | 6,8 | 15 | 200 |
| | Furioso | 33 | 2 | 10,1 | 10 | 250 |
| Garra | comum | 55 | 3 | 9,0 | 12 | 200 |
| | Veterano | 94 | 5 | 10,8 | 10 | 400 |
| | Veloz | 50 | 3 | 9,0 | 12 | 300 |
| | Couraçado | 72 | 4 | 9,0 | 12 | 400 |
| | Furioso | 61 | 3 | 13,5 | 8 | 500 |
| Bruto | comum | 130 | 7 | 17,0 | 6 | 350 |
| | Veterano | 221 | 11 | 20,4 | 5 | 700 |
| | Veloz | 117 | 6 | 17,0 | 6 | 525 |
| | Couraçado | 169 | 9 | 17,0 | 6 | 700 |
| | Furioso | 143 | 7 | 25,5 | 4 | 875 |
| Guarda da Torre | comum | 70 | 4 | 10,0 | 10 | 250 |
| | Veterano | 119 | 6 | 12,0 | 9 | 500 |
| | Veloz | 63 | 3 | 10,0 | 10 | 375 |
| | Couraçado | 91 | 5 | 10,0 | 10 | 500 |
| | Furioso | 77 | 4 | 15,0 | 7 | 625 |

## Chefes (vida pelo tamanho do grupo)

| Chefe | 1 monge (F / N / D) | 2 monges | 3 monges | 4 monges | Sequências sozinho no Normal | Dano no Long (N) |
|---|---|---|---|---|---|---|
| Mestre Sombra | 224 / 320 / 416 | 336 / 480 / 624 | 448 / 640 / 832 | 560 / 800 / 1040 | 16 | 10,4 |
| Grão-Presa | 315 / 450 / 585 | 472 / 675 / 878 | 630 / 900 / 1170 | 788 / 1125 / 1462 | 22 | 15,8 |
| O Gigante da Cisterna | 392 / 560 / 728 | 588 / 840 / 1092 | 784 / 1120 / 1456 | 980 / 1400 / 1820 | 27 | 21,3 |
| O Feiticeiro | 448 / 640 / 832 | 672 / 960 / 1248 | 896 / 1280 / 1664 | 1120 / 1600 / 2080 | 31 | 13,5 |

Dificuldades usadas: Fácil (vida dos inimigos 0,70×, dano nos monges 0,65×); Normal (vida dos inimigos 1,00×, dano nos monges 1,00×); Difícil (vida dos inimigos 1,30×, dano nos monges 1,40×).

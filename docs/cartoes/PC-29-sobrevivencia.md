# PC-29: modo Sobrevivência

**Objetivo:** um modo à parte, no menu ao lado da história: uma arena só e ondas sem fim até todos ficarem sem vidas.
Cada onda é maior que a anterior; de 5 em 5 vem um chefe (Mestre Sombra, Grão-Presa, Gigante, e de novo, mais forte
a cada volta); depois do chefe, um chá no meio da arena. Nunca mais de 8 inimigos vivos: o resto entra conforme os
outros caem. No fim, as ondas vencidas, os pontos do grupo e o recorde. A Sobrevivência não muda o final da história
nem leva vida ou pontos dela.
**O que o Felipe vê:** vídeo de 2 min com 2 monges: as ondas 1 a 6 (a 5 com o Mestre Sombra, o chá na 6), a contagem
entre as ondas e a tela de fim com "recorde novo".
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (diretor da fase), PC-09 (menu), PC-13 (chefes) e PC-15 (inimigos das fases) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSSobrevivencia.*`, testado (2263 conferências): orçamento da onda, tipos liberados por onda,
  rodízio dos chefes, fila de no máximo 8, descanso entre ondas, recorde no progresso.
- `Data/Sobrevivencia.csv` (custo e onda de cada tipo; ajustável sem compilar) e a linha 10 de `Data/Fases.csv`
  (mapa `L_Sobrevivencia`, 2400 cm). Conquista nova "Inabalável" (10 ondas) em `Data/Conquistas.csv`.
- `APDSDiretorDaFase`: `bSobrevivencia`, `AoFimDaSobrevivencia(Vencidas, Pontos, bRecorde)`,
  `GetOndaDaSobrevivencia`, `GetDescansoQueFalta`; `AoOndaComecar` e `AoOndaVencida` valem aqui (total 0).
- `UPDSInstanciaDoJogo`: `AbrirSobrevivencia`, `GetRecordeDeOndas`, `GetRecordeDePontosNaSobrevivencia`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Mapa `L_Sobrevivencia`: o pátio do templo cortado numa arena de 24 m (pode reaproveitar o `L_Fase1_Patio`), com
   o `BP_DiretorDaFase` de Fase 10 e `bSobrevivencia` ligado, braseiros e um sino de armadilha.
3. Menu: "Sobrevivência" abaixo de "História", mostrando o recorde (ondas e pontos); chama `AbrirSobrevivencia`.
4. HUD: "Onda N" grande no `AoOndaComecar`, a contagem do descanso (`GetDescansoQueFalta`) e, no
   `AoFimDaSobrevivencia`, a tela de fim com as ondas, os pontos e "recorde novo" quando for o caso.
5. Conferir jogando:
   - a onda 1 só tem Sombras; tipos novos aparecem nas ondas da tabela;
   - nunca mais de 8 inimigos vivos, mesmo com 4 monges nas ondas altas;
   - na onda 5 o Mestre Sombra, na 10 o Grão-Presa, na 15 o Gigante, na 20 o Mestre Sombra com mais vida;
   - o chá aparece no começo da onda 6;
   - finalizar na Sobrevivência não muda o final da história (conferir o caminho antes e depois);
   - o recorde fica salvo depois de fechar o jogo;
   - o desempenho fica em 60 fps com 8 inimigos e 4 monges.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-29/sobrevivencia.mp4`.

## Regras
- Nada pago. A arena reaproveita o que já existe.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

# PC-71: o prólogo no Novo jogo e o arqueiro no Pátio

**Objetivo:** duas faltas achadas comparando a bíblia, o roteiro e o plano com o código:
- **Prólogo:** as cenas 0.1 (Festival das Lanternas) e 0.2 (Os sinos param) estavam na tabela, mas nenhum caminho
  da história as tocava. Agora o **Novo jogo** abre a fase 1 com 0.1, 0.2 e então 1.1. Continuar, fase avulsa e Sala
  de Treino não tocam o prólogo (a Sala de Treino não toca cena nenhuma). O treino dos controles básicos é a
  primeira onda do Pátio, com as dicas (PC-25).
- **Arqueiro no Pátio:** o plano pede três tipos de inimigo na fatia vertical. A terceira onda do Pátio passa a ser
  2 sombras, 1 garra e 1 arqueiro.
**O que o Felipe vê:** vídeo de 40 s: Novo jogo, o festival, os sinos param, a invasão, e a terceira onda com o
arqueiro atirando do fundo.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** as cenas da história (PC das cinemáticas) e o arqueiro montado (o BP do arqueiro da Floresta).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `CenasParaTocar` em `Nucleo/PDSHistoria.*` (o prólogo antes da 1.1; nada na fase 0). 4462 conferências.
- Ponte: `UPDSInstanciaDoJogo::NovoJogo` deixa `bPrologoPendente`; `ConsumirPrologo` o apaga; o diretor da fase 1 o
  consome no começo. `Data/Ondas.csv`: `fase1.onda3` com `arqueirox1`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Novo jogo: conferir 0.1, 0.2 e 1.1 em seguida. Pular a 0.1 pula as três (é o mesmo momento): anotar se incomoda.
3. Continuar uma partida salva na fase 1 e abrir a fase 1 avulsa: só a 1.1. Sala de Treino: nenhuma cena.
4. O cenário do prólogo é o próprio Pátio em festa: se a cena precisar de outro lugar (lanternas subindo, Wu no
   pátio), montar no `L_Fase1_Patio` antes da invasão e anotar aqui.
5. Terceira onda do Pátio com o arqueiro: conferir que ele nasce no fundo e que cabem 8 em tela com 4 jogadores
   (2 sombras, 1 garra, 1 arqueiro e mais 3).
6. Vídeo em `docs/img/pc-71/prologo.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- Os passos 2, 3 e 5 conferidos.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

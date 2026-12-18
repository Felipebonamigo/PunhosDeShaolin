# PC-71: o prólogo no Novo jogo e o Bruto no Pátio

**Objetivo:** duas faltas achadas comparando a bíblia, o roteiro e o plano com o código:
- **Prólogo:** as cenas 0.1 (Festival das Lanternas) e 0.2 (Os sinos param) estavam na tabela, mas nenhum caminho
  da história as tocava. Agora o **Novo jogo** abre a fase 1 com 0.1, 0.2 e então 1.1. Continuar, fase avulsa e Sala
  de Treino não tocam o prólogo (a Sala de Treino não toca cena nenhuma). O treino dos controles básicos é a
  primeira onda do Pátio, com as dicas (PC-25).
- **Bruto no Pátio:** o plano pede três tipos de inimigo na fatia vertical, e a lista de animações
  (`docs/animacoes.md`) diz quais: Sombra, Garra e Bruto. A terceira onda do Pátio passa a ser 2 sombras, 1 garra e
  1 Bruto.
**O que o Felipe vê:** vídeo de 40 s: Novo jogo, o festival, os sinos param, a invasão, e a terceira onda com o
Bruto.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-27 (cenas da história) e PC-82 (o `BP_Bruto`) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `CenasParaTocar` em `Nucleo/PDSHistoria.*` (o prólogo antes da 1.1; nada na fase 0). 4462 conferências.
- Ponte: `UPDSInstanciaDoJogo::NovoJogo` deixa `bPrologoPendente`; `ConsumirPrologo` o apaga; o diretor da fase 1 o
  consome no começo. `Data/Ondas.csv`: `fase1.onda3` com `brutox1`.
- Revisão de 18/12/2026, já no código: nenhuma mudança no código; o cartão corrigido: a linha do Bruto no mapa
  `Inimigos`, o passo 3 (o Continuar do menu nunca abre a fase 1) e a conta da onda com 4 jogadores (7, com 2 Brutos).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Novo jogo: conferir 0.1, 0.2 e 1.1 em seguida (sequências `L_Cena_0_1` e `L_Cena_0_2`; sem elas, só
   legendas). Pular a 0.1 pula as três (é o mesmo momento): anotar se incomoda. Sem a tela de falas ligada, o
   prólogo fica pendente e toca no Recomeçar seguinte.
3. O Continuar do menu só aparece da fase 2 em diante: continuar uma volta na fase 2 não toca o prólogo. A fase 1
   avulsa (Escolher fase, com a fase 2 alcançada): só a 1.1. Sala de Treino: nenhuma cena. O Caminho do Mestre
   também toca o prólogo (dá para pular).
4. O cenário do prólogo é o próprio Pátio em festa: se a cena precisar de outro lugar (lanternas subindo, Wu no
   pátio), montar no `L_Fase1_Patio` antes da invasão e anotar aqui.
5. Antes: no `BP_Diretor` do `L_Fase1_Patio`, a linha `bruto` → `BP_Bruto` no mapa `Inimigos` (sem ela o Bruto
   nasce com o corpo do Sombra; o log avisa). Terceira onda do Pátio com o Bruto: conferir que a onda não fica
   pesada demais para um monge só no Normal (o Bruto pede 7 sequências) e que cabem 7 em tela com 4 jogadores (os 3
   a mais revezam os tipos: 3 sombras, 2 garras e 2 Brutos). O Ouro da fase 1 (240 s) foi medido sem o Bruto:
   reavaliar.
6. Vídeo em `docs/img/pc-71/prologo.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- Os passos 2, 3 e 5 conferidos.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

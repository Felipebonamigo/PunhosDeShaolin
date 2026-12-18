# PC-59: vibração do controle

**Objetivo:** sentir o golpe na mão. Cada controle sente o próprio monge: o soco que entra dá um toque curto no motor
pequeno; o golpe que derruba e o golpe levado batem no grande; a queda, a finalização e a Fúria sacodem os dois; a
esquiva perfeita dá um zumbido seco. A opção "vibração" (PC-30) escala tudo e o 0 desliga. Pausado, o controle fica
quieto.
**O que o Felipe vê:** sente, com um controle na mão: uma luta da fase 1 com a vibração em 100% e depois em 30%.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-30 (acessibilidade) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSVibracao.*`: os 11 tipos com a força dos dois motores e a duração, o golpe dado e o levado pelo
  resultado, até 4 pulsos misturados (cada motor segue o mais forte, que some suave na segunda metade) e a escala
  da opção. 4234 conferências.
- `APDSControleDoJogador`: ouve o `UPDSComponenteCombate` do peão que possui (acerto, golpe recebido, finalização,
  agarrão, arremesso, esquiva perfeita, Fúria) e larga ao perder o peão; no `PlayerTick`, em tempo real, manda os
  dois motores por `PlayDynamicForceFeedback` (a versão C++ com o puxador: `Start`, `Update`, `Stop`, duração
  negativa até o `Stop`).
- Revisão: o `EndPlay` e a pausa calam os motores na hora (`CalarVibracao`); o golpe aguentado sem dano não vibra.
  O puxador vem só do `Start`: o `MandarMotor` o guarda, seja qual for o retorno do `Update`.
- Revisão de 18/12/2026, já no código: o `MandarMotor` não depende mais do retorno do `Update` (um zero ali abria
  outro motor a cada quadro); o comentário do `GetVibracao` agora diz que o C++ já aplica a força da opção.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado). Se a versão do
   `PlayDynamicForceFeedback` com o puxador mudou na 5.8 (ou a duração negativa não tocar), trocar dentro de
   `MandarMotor` e anotar aqui.
2. Jogar com um controle: o leve quase não se sente, o forte e o levado se sentem, a queda é a mais forte. Se algum
   cansar a mão, ajustar os números em `DadosDaVibracao` e anotar aqui.
3. Conferir: dois jogadores, cada controle só sente o seu monge; pausar para o tremor na hora; vibração 0 não vibra
   nada; a câmera lenta não deixa o controle tremendo mais tempo. Não ligar o `GetVibracao` no Force Feedback Scale
   (o C++ já aplica: 30% viraria 9%). Conferir também no arranjo TecladoSozinho com `bOffsetPlayerGamepadIds`: o
   controle do jogador 2 vibra com o monge dele, não com o do teclado.
4. Diário com os números finais.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam.
- Diário.

## Diário
(o PC escreve aqui)

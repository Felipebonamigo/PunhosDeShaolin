# PC-65: aparar

**Objetivo:** dar ao monge que gosta de ficar plantado a mesma recompensa de quem esquiva. Defender no instante em
que o golpe chega (até 0,15 s depois de apertar a defesa) é **aparar**: o golpe não tira nada, o monge ganha chi,
quem bateu de perto fica cambaleando (0,9 s; o chefe, 0,35 s) e abre a janela de contra-ataque da esquiva perfeita
(o próximo golpe tira 1,5×). Apertar sem parar não apara: a janela só reabre 0,6 s depois. Agarrão, armadilha e o
golpe imbloqueável do chefe não se aparam; o projétil aparado só some.
**O que o Felipe vê:** vídeo de 20 s, com trechos em câmera lenta: aparar o soco do Bruto, a faísca, ele cambaleando
e o contra; aparar o chefe da fase 1; e uma defesa comum para comparar.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** o combate básico e a esquiva (PC da esquiva) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSAparar.*` (janela, intervalo, chi, contra, desequilíbrio), a folga do Aprendiz
  (`FAjudaDoAprendiz::FolgaDoAparar`), a ação de estilo `Aparar`, a medida `aparos` na ficha. 4363 conferências.
- Dados: conquista `maoDeSeda` (25 aparos; agora 34, `docs/steam/` regenerado), a dica `aparar` (gatilho
  `defendeuUmGolpe`, na primeira defesa comum) e a linha "Aparar" na lista de golpes. **Textos são rascunho à espera
  do Felipe.**
- Ponte: `UPDSComponenteCombate` abre a janela ao começar a defender (só monge), apara no `ReceberGolpe` antes do
  acerto, prende quem bateu (`Prender`), chama a câmera lenta curta da esquiva e avisa `AoAparar(QuemBateu)`; o
  controle vibra como na esquiva perfeita; `FPDSFichaDaFase::Aparos`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. No `BP_` do monge, ligar `AoAparar`: faísca (`NS_`) entre o punho e quem bateu, som de impacto seco (`SW_`), o
   mesmo brilho do contra da esquiva. Quem bateu toca a animação de "atingido" enquanto está preso (o `Prender` só
   para o movimento): anotar aqui qual montagem ficou.
3. Sentir a janela: 0,15 s é o começo. Se ficar difícil demais ou fácil demais jogando o Bruto e o chefe da fase 1,
   mudar `JanelaDoAparar` em `Nucleo/PDSAparar.h` (e o teste) e anotar aqui o valor e o porquê.
4. Conferir: apertar e segurar a defesa antes do golpe vira defesa comum (20% do dano); apertar sem parar não apara;
   pelas costas não apara; o agarrão passa.
5. Vídeo em `docs/img/pc-65/aparar.mp4`.

## Regras
- Nada pago. Faísca e som do que já temos (Niagara do projeto, sons já licenciados em `docs/licencas.csv`).
- Nada de copiar o "parry" de outro jogo na forma (nome, efeito característico): é a defesa do monge, com a nossa
  faísca.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- A conferência do passo 4 passa; a janela foi sentida jogando (passo 3).
- Vídeo e diário.

## Diário
(o PC escreve aqui)

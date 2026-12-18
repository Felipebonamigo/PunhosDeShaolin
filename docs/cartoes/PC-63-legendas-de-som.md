# PC-63: legendas de som

**Objetivo:** quem joga sem ouvir (ou com o som baixo, com a casa dormindo) não pode perder o aviso que só o som
dá. Com a opção "legendas de som" ligada (Opções, Acessibilidade; desligada por padrão), o som que avisa de algo que
a tela não mostra vira uma linha no canto, entre colchetes, com o lado de onde veio: "◀ [passos se aproximando]",
"[rugido de chefe] ▶", "[companheiro pedindo ajuda] ×2". Até 3 linhas; perigo (prioridade 3) pode ter outra cor.
**O que o Felipe vê:** vídeo de 20 s da fase 1 sem som, com a opção ligada: os inimigos chegando de fora da tela, o
sino e a chegada do chefe legendados.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-30 (acessibilidade) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSLegendasDeSom.*`: a tabela, o lado pela posição na tela, as 3 linhas com prioridade, renovar e
  contar "×2", o texto com as setas; a opção `legendasDeSom` no progresso. 4322 conferências.
- `Data/LegendasDeSom.csv`: 15 sons (chefe entra, companheiro caído, inimigos chegando, projétil, armadilha, chefe
  chamando reforços, chefe sumindo, inimigo sumindo, sino, trovão, fogo, madeira rangendo, troncos rolando, vidro
  quebrando, cântico do ritual). **Textos são rascunho à espera do Felipe.**
- `FPDSOpcoes::bLegendasDeSom`; `UPDSSubsistemaLuta::Legendar` (BlueprintCallable, com "só fora da tela"),
  `LegendarPor` e `GetLegendas`. Já legendam: a chegada do chefe, o inimigo que nasce fora da tela, o projétil de
  inimigo disparado de fora da tela, a armadilha tocada fora da tela, o sino, o raio, o monge que cai sem vidas com
  companheiros, o chefe que invoca e o que some.
- Revisão de 18/12/2026, já no código: as legendas contam o tempo do som (`GetAudioTimeSeconds`): não se gastam na
  pausa; atrás da câmera a seta segue o lado de verdade (antes ia sempre ao canto); a legenda do companheiro caído só
  sai com outro monge de pé.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Opções: a caixa "Legendas de som" na aba de acessibilidade.
3. HUD: um `WBP_` no canto inferior esquerdo com `GetLegendas` (lido a cada quadro, numa variável antes de
   desenhar), fundo escuro translúcido, o tamanho do texto da opção (PC-30), prioridade 3 em amarelo. A fonte
   precisa ter ◀, ▶ e ×. Escondido no modo foto.
4. Sons do cenário que avisam algo (fogo, madeira, sino no Blueprint de cada mapa): chamar `Legendar` com o id da
   tabela (anotar aqui quais ficaram). Nas armadilhas, a legenda só sai com o som ligado no Blueprint e perto da
   câmera (raio, tronco e aviso). A `LegendaDoGolpe` vem "trovao": nos troncos e no ritual, trocar (None ou outro
   id; o log avisa).
5. Conferir com o som do PC desligado: dá para jogar a fase 1 sabendo de onde vem cada ameaça.
6. Vídeo em `docs/img/pc-63/legendas.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- A conferência do passo 5 passa.
- Vídeo e diário.

## Notas da revisão (09/12/2026)
- O chefe não leva mais a legenda de "passos" ao nascer (o anúncio dele já legenda): `FazerNascer(…, bLegendar)`.
- Desligar a opção no meio da luta limpa o que estava na tela; sem a tabela, não há aviso a cada som; o relógio vai
  como `float` explícito (`GetRealTimeSeconds` é `double` na UE5).

## Diário
(o PC escreve aqui)

# PC-67: postura e guarda quebrada

**Objetivo:** defender não pode ser um esconderijo, para nenhum dos lados. Cada golpe defendido enche a **postura**
de quem defende (8 por golpe mais 1,5 por ponto de dano do golpe). Em 100, a guarda **quebra**: quem defendia fica
aberto, cambaleando, por 1,2 s (o chefe, 0,6 s), e a postura zera. Um segundo sem defender nada e ela esvazia 30 por
segundo; aparar (PC-65) zera. O inimigo que defende cai depois de 6 socos seguidos; o monge que só defende também.
O Aprendiz enche 30% mais devagar.
**O que o Felipe vê:** vídeo de 20 s: Long martela um inimigo que defende até a guarda quebrar e emenda o combo;
depois o Bruto quebra a guarda de Shen, que fica aberto; a barra de postura enchendo e esvaziando.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-65 (aparar) com a ponte compilada.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSPostura.*` (encher, esvaziar depois do descanso, quebrar, zerar, o tempo aberto). 4400
  conferências.
- Dados: conquista `quebraMuralha` (30 guardas abertas; agora 35, `docs/steam/` regenerado) e a dica
  `guardaQuebrada`. **Textos são rascunho à espera do Felipe.**
- Ponte: `UPDSComponenteCombate` enche a postura em todo golpe defendido (monge e inimigo), quebra a guarda no lugar
  do bloqueio (`Prender` + montagem de atingido + `AoQuebrarGuarda(QuemQuebrou)`), zera ao aparar e ao renascer;
  `GetFracaoDaPostura` (0 a 1) para a barra; a medida `guardasQuebradas` conta para o monge que abriu a guarda.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. A barra de postura: um `WBP_` pequeno acima da cabeça (ou junto da vida do inimigo), só visível com
   `GetFracaoDaPostura() > 0`; amarela, vermelha perto de cheia.
3. `AoQuebrarGuarda` no `BP_` do lutador: estalo seco (`SW_`), faísca larga (`NS_`), um tremor curto de câmera.
4. Sentir: 6 socos para abrir um inimigo comum é o começo. Se ficar rápido ou lento demais jogando, mudar
   `PosturaPorGolpe`/`PosturaPorDano` em `Nucleo/PDSPostura.h` (e o teste) e anotar aqui o porquê.
5. Conferir: aparar zera a barra; a barra esvazia sozinha depois de um segundo; o monge com a guarda quebrada não
   consegue defender até voltar; o chefe quebra mais rápido de voltar.
6. Vídeo em `docs/img/pc-67/guarda.mp4`.

## Regras
- Nada pago. Sons e efeitos do que já temos (com linha em `docs/licencas.csv`).

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- A conferência do passo 5 passa e o número do passo 4 foi sentido jogando.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

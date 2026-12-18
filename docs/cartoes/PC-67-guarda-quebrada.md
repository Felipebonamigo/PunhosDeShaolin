# PC-67: postura e guarda quebrada

**Objetivo:** defender não pode ser um esconderijo, para nenhum dos lados. Cada golpe defendido enche a **postura**
de quem defende (8 por golpe mais 1,5 por ponto de dano do golpe). Em 100, a guarda **quebra**: quem defendia fica
aberto, cambaleando, por 1,2 s (o chefe, 0,6 s), e a postura zera. Um segundo sem defender nada e ela esvazia 30 por
segundo; aparar (PC-65) zera. O inimigo que defende e segura um golpe insiste na defesa, e cai depois de 6 socos de Long (5 de Shen); o monge
que só defende também.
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
- Revisão de 18/12/2026, já no código: um golpe em quem já está com a guarda quebrada não encurta a abertura (o tempo
  forçado zerava e 1,2 s viravam 0,3 s no primeiro soco); na Fúria a postura nem enche, porque nada interrompe o monge
  nela (bíblia §3).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. A barra de postura: um `WBP_` pequeno acima da cabeça (ou junto da vida do inimigo), só visível com
   `GetFracaoDaPostura() > 0` e o lutador vivo (a postura não zera na morte); amarela, vermelha perto de cheia.
3. `AoQuebrarGuarda`: estalo seco (`SW_`), faísca larga (`NS_`), um tremor curto de câmera. São três classes
   (`APDSLutador`, `APDSInimigo`, `APDSBonecoDeTreino`): ligar no `BP_` do monge e nos de inimigo (no boneco é
   opcional). O `AoReceber` da quebra ainda chega como `Bloqueou` (som e vibração de bloqueio tocam junto): o peso
   vem do `AoQuebrarGuarda`.
4. Sentir: 6 socos para abrir um inimigo comum é o começo (o giro do especial de Shen, com 4 tiques, quase
   quebra sozinho: aceitável, custa chi). Se ficar rápido ou lento demais jogando, mudar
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

## Notas da revisão (09/12/2026)
- A IA defendia só 0,55 s e baixava a guarda: a postura dela nunca enchia. Agora quem segura um golpe segue
  defendendo (`ManterDefesaAoBloquear`), até a guarda quebrar.
- O monge que segura o botão de defesa volta a defender sozinho depois da guarda quebrada (sem abrir a janela de
  aparar).
- O boneco da sala de treino não conta para a Quebra-Muralha (texto: "Quebre 30 guardas"); `Restaurar` zera a
  postura; a quebra por projétil é de quem atirou (`Instigator`); a dica de defesa não sai junto da de guarda
  quebrada.
- A postura usa o dano como sai de quem bate (elite, Fúria), sem a dificuldade: ela muda a vida, não a guarda.
- O `AoReceber` da quebra ainda diz `Bloqueou` (som e vibração de bloqueio): o `BP_` do `AoQuebrarGuarda` dá o peso.

## Diário
(o PC escreve aqui)

# PC-101: o puzzle do Bambuzal, o caminho da névoa

**Objetivo:** o segundo puzzle da campanha (`docs/historia-longa.md`, seção 9). Três trilhas iguais; só numa as lanternas balançam contra o
vento. A trilha errada dá num bando de lobos e devolve o grupo ao começo.
**O que o Felipe vê:** vídeo de 45 s: o grupo erra uma vez, luta com os lobos, repara nas lanternas e acerta.
**Teto de tempo:** 5 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-83 (o Bambuzal) e PC-99 (o portão, que já tem a dica e o tempo).

## Passos
1. Regra no núcleo, com teste visto falhar: qual trilha é a certa (sorteio de `GetAleatorio()`), errar, acertar, a dica aos 40 s e a
   abertura aos 90 s. O tempo e a dica são os mesmos dos sinos (`Nucleo/PDSSinos.h`): separar o que for comum, sem copiar.
2. Na ponte: três bocas de trilha numa clareira, as lanternas balançando com o vento e contra ele.
3. Com quatro jogadores, vale a trilha onde entrar o primeiro; o limite do grupo já segura os outros.
4. Testar com 1 e 4 jogadores, gravar.

## Critério de pronto
- Um jogador sozinho resolve; sem ninguém resolver, o caminho abre aos 90 s, sem o prêmio.
- A diferença das lanternas se vê parado, na tela inteira com quatro jogadores, e também com as opções de acessibilidade ligadas.
- Errar chama no máximo dois bandos; o terceiro erro só devolve ao começo.

## Diário
26/12/2026: passo 1 feito com o PC ocupado: `Nucleo/PDSNevoa.h`, com teste visto falhar. Os tempos são os do `PDSSinos.h`.

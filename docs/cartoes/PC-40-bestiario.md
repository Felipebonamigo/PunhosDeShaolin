# PC-40: bestiário

**Objetivo:** uma tela no menu com uma ficha para cada inimigo. A ficha aparece na primeira vez que o grupo derrota
aquele tipo (antes, só a silhueta e "???"), e a dica de como vencê-lo aparece depois de algumas derrotas. Dá vontade
de conhecer todos e ensina sem tutorial.
**O que o Felipe vê:** vídeo de 30 s: o aviso "Novo no bestiário: Lobo-Raiz" no meio da fase; no menu, a tela com
as fichas (umas reveladas, outras em silhueta), uma ficha aberta com o modelo girando, a descrição e a dica.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSBestiario.*` e `Data/Bestiario.csv` (11 fichas: descrição, dica e quantas derrotas até a dica).
  **Os textos são rascunho**, como as falas: o Felipe aprova antes de valer. 3265 conferências.
- `UPDSInstanciaDoJogo`: `GetBestiario` (fichas na ordem da tabela, com nome, descrição e dica só quando
  reveladas), `GetFichasReveladas`, `GetTotalDeFichas` e o evento `AoMudarBestiario(Id, Estado)` (ficha nova ou
  dica nova).
- O diretor anota cada inimigo comum derrotado; o subsistema da luta anota o chefe (também o Mestre Sombra, que foge).
- Conquista "Conheça o Inimigo" (os 11 tipos).
- Revisão de 16/12/2026, já no código:
  - `GetNomeDoLutador` acha os ids com maiúscula no meio (`loboRaiz`, `mestreSombra`): o aviso saía sem nome;
  - a ficha nova avisa "novo" (`Revelada`) mesmo quando já chega com a dica (o Feiticeiro, que pede uma derrota só);
  - o inimigo comum que cai fora do mundo (um buraco sem a armadilha do vão) morre ali, como de qualquer morte, e
    conta; o que chega ao vão ainda intocável também morre.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Bestiario` no menu (item "Bestiário" em Extras, ou ao lado das conquistas): grade com as fichas e "7 de 11";
   ficha escondida em silhueta preta com "???"; ao abrir uma ficha revelada, o modelo do inimigo girando (o mesmo
   Blueprint do diretor, num palco de captura), o nome, a descrição e, se já tiver, a dica; sem a dica, "Derrote
   mais N para a dica". Chefes com moldura dourada.
3. HUD: em `AoMudarBestiario`, um aviso pequeno no canto ("Novo no bestiário: Lobo-Raiz" ou "Dica nova: Bruto"),
   com o nome de `GetNomeDoLutador(Id)`, que some sozinho, sem parar a luta.
4. Conferir jogando:
   - a primeira derrota de cada tipo revela a ficha; a do Mestre Sombra aparece quando ele foge; a do Feiticeiro
     avisa "Novo" e já abre com a dica;
   - o inimigo jogado num buraco conta;
   - a dica aparece no número de derrotas da tabela (o Bruto, na sexta);
   - derrotas na Sobrevivência e no desafio do dia também contam;
   - o novo jogo não apaga o bestiário; apagar o progresso apaga.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-40/bestiario.mp4`.

## Regras
- Nada pago. Textos em rascunho até o Felipe aprovar.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

# PC-37: placar local com iniciais

**Objetivo:** o gosto de fliperama. Os dez melhores da história e da Sobrevivência, com os pontos do grupo, até onde
chegou, quantos jogaram e com quais monges. Quem entra escolhe três letras com o direcional.
**O que o Felipe vê:** vídeo de 30 s: um fim de jogo na fase 2, a tela das iniciais (letra piscando, direcional
para cima e para baixo, confirmar confirma, voltar volta) e o placar com a linha nova piscando.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu) e PC-28 (resultado da fase) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSPlacar.*`: a entrada no placar, o empate, as iniciais e o placar no progresso.
  2736 conferências.
- `UPDSInstanciaDoJogo`: `AnotarNoPlacar` já chamado na vitória, no fim de jogo (pelo diretor) e na Sobrevivência;
  evento `AoEntrarNoPlacar(Modo, Posicao)`; `MudarLetraDoPlacar`, `ConfirmarLetraDoPlacar`, `VoltarLetraDoPlacar`,
  `GetIniciaisEmEdicao`, `GetLetraEmEdicao`, `EstaEscrevendoIniciais`, `AoMudarIniciais`; `GetPlacar(Modo)`.
- Revisão de 16/12/2026, já no código:
  - as letras só vão para a linha com a terceira confirmada (ou ao sair do mapa com a tela aberta): fechar o jogo no
    meio deixa as de antes;
  - sem ninguém ouvindo o `AoEntrarNoPlacar`, a linha entra com as últimas iniciais e a edição nem abre (antes, a
    volta ao menu depois de zerar esperava para sempre);
  - `MostrarIniciais` (o `WBP_Iniciais` chama no Construct): daí o ouvido das teclas passa as letras de qualquer
    jogador; o primeiro que mexe fica com elas, e o primeiro meio segundo não conta (quem martelava o soco);
  - `ConsumirEntradaNoPlacar(Modo, Posicao)`: a linha que a última partida pôs no placar, uma vez, para o menu
    (depois de zerar, a fase volta ao menu sozinha e não dava tempo de ver o placar);
  - depois de zerar, a pausa não abre no resultado nem na cena final (`VenceuAHistoriaAgora`): recomeçar a fase 4
    punha a mesma volta duas vezes no placar.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Iniciais`: o HUD ouve `AoEntrarNoPlacar`, que chega antes da tela anterior (na vitória, antes da cena final;
   no fim de jogo, antes do `AoFimDeJogo`; na Sobrevivência, antes do `AoFimDaSobrevivencia`), e abre as iniciais
   quando ela fecha (na vitória, no `AoFecharResultado`), nunca por cima de uma cena. No Construct, `MostrarIniciais`.
   A tela não lê teclas (a instância lê de todos os aparelhos): redesenha em `AoMudarIniciais`, com as letras de
   `GetIniciaisEmEdicao` e a de `GetLetraEmEdicao` piscando, e fecha quando `EstaEscrevendoIniciais` fica falso.
   Direcional para cima ou para a direita avança a letra, para baixo ou para a esquerda volta; confirmar (o da
   escolha) confirma, voltar volta uma letra. As telas do fim só oferecem "de novo" e "menu" depois das iniciais.
3. `WBP_Placar`: no menu (Extras), com as duas abas (História, Sobrevivência), e ao chegar no menu depois de uma
   partida que entrou no placar: `ConsumirEntradaNoPlacar` dá a aba e a linha nova, que pisca (depois da vitória,
   abre depois da tela de vitória e dos créditos). Ícone pequeno de cada monge de quem jogou.
4. Conferir jogando:
   - perder na fase 2 com pontos: entra; as letras começam nas últimas usadas;
   - pontos que não passam do décimo: a tela das iniciais não abre;
   - zerar o jogo: entra com alcance 4;
   - Sobrevivência: entra no placar dela, com as ondas;
   - fechar o jogo no meio das iniciais: a linha fica com as letras de antes;
   - dois jogadores mexendo nas iniciais: só o primeiro muda as letras;
   - zerar e apertar Start no resultado ou na cena final: a pausa não abre.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-37/placar.mp4`.

## Regras
- Nada pago. Placar online fica fora deste cartão.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

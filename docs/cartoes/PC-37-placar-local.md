# PC-37: placar local com iniciais

**Objetivo:** o gosto de fliperama. Os dez melhores da história e da Sobrevivência, com os pontos do grupo, até onde
chegou, quantos jogaram e com quais monges. Quem entra escolhe três letras com o direcional.
**O que o Felipe vê:** vídeo de 30 s: um fim de jogo na fase 2, a tela das iniciais (letra piscando, direcional
para cima e para baixo, soco confirma, chute volta) e o placar com a linha nova piscando.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu) e PC-28 (resultado da fase) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSPlacar.*`: a entrada no placar, o empate, as iniciais e o placar no progresso.
  2736 conferências.
- `UPDSInstanciaDoJogo`: `AnotarNoPlacar` já chamado na vitória, no fim de jogo (pelo diretor) e na Sobrevivência;
  evento `AoEntrarNoPlacar(Modo, Posicao)`; `MudarLetraDoPlacar`, `ConfirmarLetraDoPlacar`, `VoltarLetraDoPlacar`,
  `GetIniciaisEmEdicao`, `GetLetraEmEdicao`, `EstaEscrevendoIniciais`, `AoMudarIniciais`; `GetPlacar(Modo)`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Iniciais`: abre quando `EstaEscrevendoIniciais` e a tela anterior (fim de jogo, cena final ou fim da
   Sobrevivência) já fechou, nunca por cima de uma cena. Três letras grandes, a da vez piscando; direcional muda,
   soco confirma, chute volta. Qualquer jogador pode escrever.
3. `WBP_Placar`: no menu (Extras) e logo depois das iniciais, com as duas abas (História, Sobrevivência). A linha
   nova pisca. Ícone pequeno de cada monge de quem jogou.
4. Conferir jogando:
   - perder na fase 2 com pontos: entra; as letras começam nas últimas usadas;
   - pontos que não passam do décimo: a tela das iniciais não abre;
   - zerar o jogo: entra com alcance 4;
   - Sobrevivência: entra no placar dela, com as ondas;
   - fechar o jogo no meio das iniciais: a linha fica com as letras de antes.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-37/placar.mp4`.

## Regras
- Nada pago. Placar online fica fora deste cartão.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

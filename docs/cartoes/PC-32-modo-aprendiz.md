# PC-32: modo Aprendiz por jogador

**Objetivo:** na tela de escolha, cada jogador pode ligar o "Aprendiz" (um botão, antes de confirmar). O aprendiz
apanha 40% menos, ganha 2 de chi a mais por acerto e tem 0,1 s a mais de esquiva perfeita. Vale só para ele: dá para
jogar com alguém que está começando sem deixar o jogo fácil para os outros. Não tira conquista nem pontos.
**O que o Felipe vê:** vídeo de 40 s com 2 monges, um aprendiz: a tela de escolha com o selo de Aprendiz e os dois
levando o mesmo golpe do Bruto, com a barra de vida do aprendiz descendo menos.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (escolha) e PC-18 (esquiva) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `AjudaDoAprendiz` e `DificuldadeDoMonge` em `Nucleo/PDSAcessibilidade.*`; `AlternarAprendiz` e
  `EhAprendiz` na escolha (`Nucleo/PDSProgresso.*`); folga da esquiva em `Nucleo/PDSEsquiva.*`. 2405 conferências.
- `UPDSInstanciaDoJogo::AlternarAprendiz` e `EhAprendiz` (jogador de 0 a 3); `UPDSComponenteCombate::EhAprendiz`.
  O diretor liga o modo no combate de cada monge ao começar a fase.
- Revisão de 16/12/2026, já no código:
  - a tela de escolha ouve o botão do Aprendiz por aparelho, como os outros (o WBP não precisa ligar a tecla): o
    botão de cima do controle (Y, Triângulo, X), Tab no teclado e L do lado do WASD no teclado dividido. Pelo índice
    do evento no WBP, o controle 0 ligava o modo do jogador 1 quando o 1 jogava no teclado;
  - quem sai da escolha e entra de novo (ou entra no meio da fase com Start) entra sem o modo: antes, o modo ligado
    antes de sair voltava junto.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Selecao`: um selo "Aprendiz" no cartão do jogador quando `EhAprendiz` (redesenhar no `AoMudarEscolha`; o
   botão já é do C++). Uma linha curta explica o modo quando o selo aparece pela primeira vez.
3. HUD: um símbolo pequeno de broto ao lado da vida de quem é aprendiz (`UPDSComponenteCombate::EhAprendiz`). O
   diretor liga o modo no primeiro Tick, depois de o monge nascer: ler por binding ou no `AoMudarEscolha`, não só
   ao criar o HUD.
4. Conferir jogando:
   - o mesmo golpe do Bruto tira menos do aprendiz que do outro, nas três dificuldades;
   - o chi do aprendiz enche mais rápido batendo no mesmo inimigo;
   - a esquiva perfeita do aprendiz pega um golpe um pouco mais tarde;
   - depois de confirmar, o botão não muda mais o modo; ao passar de fase, o modo continua;
   - quem entra no meio da fase (Start) entra sem o modo, mesmo que tenha ligado antes na escolha e saído;
   - com o jogador 1 no teclado e o 2 no controle 0, o Y do controle liga o modo do 2, não o do 1;
   - a conferir com o PC-64: no teclado dividido, o Esc do WASD chega pelo controle 0 e a pausa alterna o Aprendiz
     do jogador 1; anotar no diário se o dono da pausa sai errado.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-32/aprendiz.mp4`.

## Regras
- Nada pago. O selo e o broto no estilo do jogo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

# PC-26: pausa com até 4 jogadores

**Objetivo:** pausar a luta a qualquer hora. Start (Esc no teclado) de qualquer monge na luta pausa, e quem pausou é
o dono do menu: só ele anda, confirma e volta; os outros esperam. Menu: Continuar, Opções, Modo foto (PC-54),
Recomeçar a fase, Voltar ao menu. As duas últimas perguntam "Tem certeza?" com o Não marcado. Um controle de quem está na luta que se
desconecta pausa o jogo, com ele de dono.
**O que o Felipe vê:** vídeo de 45 s com 2 controles: o jogador 2 pausa, o 1 tenta mexer e não consegue, o 2 abre as
opções, desiste de voltar ao menu, recomeça a fase; depois um controle desligado pausa sozinho.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu e escolha) e PC-10 (4 na mesma tela) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSPausa.*`, testado (865 conferências): dono, menu que dá a volta, pergunta com o Não marcado,
  voltar que fecha a pergunta, controle caído.
- `APDSModoDeLuta`: a pausa, `AoMudarPausa`, `AoAbrirOpcoesNaPausa`, `FecharOpcoesDaPausa`, os getters
  (`EstaPausado`, `GetDonoDaPausa`, `GetItemDaPausa`, `EstaPerguntando`, `SimMarcado`) e o aviso de aparelho
  desconectado.
- `APDSControleDoJogador`: `AcaoPausar`, `AcaoNavegarNaPausa` (eixo), `AcaoConfirmarNaPausa`, `AcaoVoltarNaPausa`.
- Revisão de 16/12/2026, já no código: com as Opções abertas por cima da pausa (`EstaComOpcoesAbertas`), os botões
  da pausa não mexem no menu de trás; ao despausar, as teclas apertadas são esquecidas (o A do "Continuar" não vira
  soco, o B segurado não vira agarrão); recomeçar com o "CONTINUAR?" aberto registra o fim de jogo antes (recorde e
  placar), como o Voltar ao menu já fazia.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Assets de entrada: `IA_Pausar` (Start, Esc), `IA_NavegarNaPausa` (eixo: analógico e direcional para cima e para
   baixo, setas), `IA_ConfirmarNaPausa` (A, Enter), `IA_VoltarNaPausa` (B, Backspace), todos com **Trigger when
   Paused** ligado, no mapa dos monges; ligar no `BP_ControleDoJogador`. No `IA_NavegarNaPausa`, para cima é
   positivo: seta e direcional para baixo levam o modificador Negate (o analógico já vem com o sinal), e o gatilho
   é Pressed com Actuation Threshold 0,6 (o C++ só anda acima de 0,5 e lê o primeiro valor do toque). Junto,
   `IA_Mudo` (M) em `AcaoMudo`, também com Trigger when Paused, no mapa dos monges e no de quem está fora (para
   valer no menu também). No teclado dividido o mapa dos monges não entra: as mesmas ações vão também no
   `IMC_Setas` (PC-10, passo 3).
3. `WBP_Pausa`: fundo escurecido com a luta parada atrás, os itens (6 desde o PC-64, na ordem do `GetItemDaPausa`), o marcador no item do `GetItemDaPausa`, a
   pergunta quando `EstaPerguntando`, e "Pausado pelo jogador N" (cor do jogador). Escuta `AoMudarPausa`. No
   `AoAbrirOpcoesNaPausa`, abre o `WBP_Opcoes` por cima (com o Owning Player do dono da pausa e o modo de entrada
   Game and UI, para os botões da pausa seguirem chegando ao C++) e, ao fechar, chama `FecharOpcoesDaPausa`. A
   legenda (PC-14) fica por cima da pausa ou some com ela: escolher e anotar no diário.
4. Conferir jogando:
   - Start do jogador 2 pausa; o jogador 1 não mexe no menu nem despausa;
   - Recomeçar e Voltar ao menu com Não marcado não fazem nada sem querer;
   - recomeçar a fase devolve vida, chi e pontos de quando a fase começou;
   - desligar o controle de um monge pausa; o de quem está fora não pausa;
   - M cala a música e os efeitos e devolve no mesmo volume das Opções;
   - no jogo empacotado (ou em Standalone), um alt-tab no meio da luta pausa com o jogador 1 de dono (no editor não
     pausa, de propósito; `pds.PausarSemFoco 0` no console desliga, para ensaio e gravação); a suspensão do console pausa com o primeiro monge na luta de
     dono (se isso confundir, anotar no diário);
   - com as Opções abertas, o B fecha as Opções e não a pausa de trás; o direcional não mexe no menu de trás;
   - despausar com o A não solta soco; despausar segurando B não agarra;
   - recomeçar a fase com o "CONTINUAR?" na tela grava o recorde daquela tentativa;
   - com o jogo parado, nenhum golpe sai ao confirmar (só as ações da pausa respondem);
   - o som e a câmera lenta voltam ao normal depois da pausa.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-26/pausa.mp4`.

## Regras
- Nada pago. Interface no estilo do jogo (pincel), sem copiar menu de outro jogo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam, jogando.
- Vídeo e diário.

## Diário
**25/12/2026.** Já existem, do PC-08: o `IA_Pausar` (Esc e Start, com Trigger when Paused) no `IMC_Luta`, o
`BP_ControleDoJogador` com a ação ligada e a palavra "PAUSA", que a `UPDSTelaDaLuta` escreve enquanto o jogo está parado.
A tela deste cartão substitui a palavra; navegar, confirmar e voltar ainda não têm ação nem tecla. No teclado dividido
(PC-10), o Esc está no `IMC_Setas`: as outras ações da pausa entram lá também.

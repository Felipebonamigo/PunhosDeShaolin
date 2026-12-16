# PC-31: desafios de combo na sala de treino

**Objetivo:** na sala de treino, cada monge tem 8 desafios de combo em ordem (`Data/Desafios.csv`): do soco triplo
ao combo com poder e finalização. Os passos aparecem como botões na tela; cada passo acende quando sai, cada um
precisa vir em até 1,5 s do anterior, e fora da ordem recomeça. Feito, toca um gongo, fica salvo e vem o próximo. Com
os 16 feitos, a conquista "Mestre do Treino".
**O que o Felipe vê:** vídeo de 60 s com Long e Shen lado a lado fazendo os desafios 1 a 3, um erro que recomeça e
um desafio feito.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-03 (golpes), PC-06 (agarrão) e PC-12 (finalizações) fechados; boneco de treino do PC-03.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDesafios.*`, testado (2390 conferências): leitura, janela entre passos, eco do mesmo golpe,
  recomeço, progresso. O teste confere que todo passo da tabela é golpe do lutador ou evento conhecido.
- `APDSSalaDeTreino` (com `UPDSOuvinteDoTreino` por monge): `AoMudarDesafio`, `AoPassoDoDesafio`,
  `AoDesafioFeito`, `AoTodosOsDesafios`, `GetPassosDoDesafio`, `GetPassoAtual`, `GetJanelaQueFalta`,
  `TrocarDesafio`.
- `UPDSComponenteCombate::GetGolpeDoUltimoAcerto` e `UPDSInstanciaDoJogo::MarcarDesafioFeito`.
- Revisão de 16/12/2026, já no código:
  - os passos se comparam sem caixa: no jogo empacotado o chute e o especial chegavam como "Chute" e "Especial" e
    os desafios 2, 6 e 8 nunca fechavam (no editor funcionava);
  - os desafios 4 e 6 começavam com um golpe que derruba (o boneco caído não apanha a tempo): agora o golpe que
    derruba vem no fim ou antes do poder (`soco1 soco2 chuteAereo`; `soco1 soco2 investida especial`). O teste
    confere a regra para a tabela inteira; o passo antes de "finalizar" tem 3,5 s (o boneco cai, levanta e fica
    tonto);
  - o boneco ganhou `IntervaloDoAtaque` (um soco lento no monge perto, para a esquiva perfeita do desafio 5: sem
    ele, o desafio 5 e a conquista "Mestre do Treino" eram impossíveis) e `bTontoAoLevantar` (levanta sempre
    tonto, com qualquer vida: o desafio 8);
  - o Golpe Conjunto continua na sala, e conta como "especial" para os dois monges; o especial de quem já contou
    não conta de novo;
  - nada feito na sala de treino conta para as conquistas (só os desafios): esquivas, provocações, conjuntos...;
  - quem já fez todos entra no desafio 1 (antes, entrava sem desafio); `AoTodosOsDesafios` só sai na hora em que o
    último que faltava é feito; `FezTodosOsDesafios(Jogador)` serve para o selo.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Pôr um `APDSSalaDeTreino` no `L_Treino`, com um `APDSDiretorDaFase` de Fase 0 (é ele que diz ao jogo que é a
   sala de treino) e três bonecos de treino: um comum, um com `IntervaloDoAtaque` 3 (desafio 5) e um com
   `bTontoAoLevantar` (desafio 8).
3. `WBP_Desafio` por monge, no canto dele: nome, dica, os passos como ícones de botão (soco, chute, agarrar...) que
   acendem até `GetPassoAtual`, uma barra fina com `GetJanelaQueFalta`, um tremor vermelho no `bErrou`. Os
   direcionais esquerda/direita chamam `TrocarDesafio` (só na sala de treino): o C++ não tem essa entrada; o BP liga
   o direcional de cada controle ao índice do `GetPlayerControllerID` (no teclado não há tecla livre).
   - O último passo não acende: `AoDesafioFeito` e `AoMudarDesafio` saem no mesmo quadro. No `AoDesafioFeito`,
     acender todos e segurar um instante antes de redesenhar com o desafio novo.
   - Nome e dica só chegam por `AoMudarDesafio`, no primeiro Tick da sala: o widget tem de existir antes disso.
4. Conferir jogando:
   - os 8 desafios de cada monge dão para fazer com o boneco (se algum não der, anotar o porquê e ajustar a tabela),
     no jogo empacotado também, não só no editor;
   - a joelhada dura 0,32 s e o eco do mesmo golpe é 0,3 s: se a afinação baixar a joelhada de 0,3 s, a segunda
     vira eco e o desafio 3 quebra;
   - golpe que acerta duas vezes (giratório) não conta dobrado;
   - o especial e o poder contam quando saem, mesmo que o projétil chegue depois;
   - fechar e abrir o jogo mantém os desafios feitos; com os 16, sai a conquista;
   - dois monges fazendo desafios ao mesmo tempo não se atrapalham.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-31/desafios.mp4`.

## Regras
- Nada pago. Ícones dos botões no estilo do jogo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

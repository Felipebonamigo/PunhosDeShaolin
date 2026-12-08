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

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Pôr um `APDSSalaDeTreino` no `L_Treino`, com dois bonecos de treino (um deles fica tonto fácil, para o desafio
   que pede finalizar).
3. `WBP_Desafio` por monge, no canto dele: nome, dica, os passos como ícones de botão (soco, chute, agarrar...) que
   acendem até `GetPassoAtual`, uma barra fina com `GetJanelaQueFalta`, um tremor vermelho no `bErrou`. Os
   direcionais esquerda/direita chamam `TrocarDesafio` (só na sala de treino).
4. Conferir jogando:
   - os 8 desafios de cada monge dão para fazer com o boneco (se algum não der, anotar o porquê e ajustar a tabela);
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

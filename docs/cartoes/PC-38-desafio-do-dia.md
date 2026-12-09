# PC-38: desafio do dia

**Objetivo:** um motivo para voltar todo dia. A arena da Sobrevivência com dois modificadores sorteados pela data do
PC (os mesmos em todo PC no mesmo dia, sem internet), recorde só do dia e a conquista "Todo Dia" (sete dias
diferentes).
**O que o Felipe vê:** vídeo de 40 s: no menu, a tela do desafio de hoje com os dois modificadores e o recorde do
dia; uma partida em que se vê o efeito (por exemplo, inimigos mais rápidos e mais elites).
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-29 (Sobrevivência) e PC-34 (elites) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDesafioDoDia.*` e `Data/Modificadores.csv` (8 modificadores em 6 grupos). 2797 conferências.
- `UPDSInstanciaDoJogo`: `AbrirDesafioDoDia`, `EhDesafioDoDia`, `GetModificadoresDeHoje`,
  `GetRecordeDeHojeEmOndas`, `GetRecordeDeHojeEmPontos`, `GetDiasDeDesafio`. O fim da partida grava o recorde do dia
  (não entra no placar nem no recorde da arena).
- `APDSDiretorDaFase` (com `bSobrevivencia`): vida, dano, velocidade, pontos e chance de elite dos inimigos; o
  "Jejum" tira o chá do descanso.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Menu: item "Desafio do dia" (ao lado da Sobrevivência). A tela mostra a data, os dois modificadores (nome e
   descrição), o recorde de hoje e "Entrar"; entra pela escolha dos monges, como a Sobrevivência.
3. HUD da arena: os dois nomes pequenos no canto enquanto for desafio do dia.
4. Conferir jogando:
   - dois PCs (ou o mesmo PC com a data mudada) no mesmo dia mostram os mesmos modificadores; mudar a data muda;
   - com "Jejum", o chá não aparece; com "Noite das Elites", aparecem bem mais elites (ainda no máximo duas por onda);
   - o recorde do dia não mexe no recorde da Sobrevivência nem no placar;
   - virar a meia-noite com o jogo aberto não estraga a partida em curso (o efeito foi lido ao entrar).
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-38/desafio-do-dia.mp4`.

## Regras
- Nada pago. Sem internet: o sorteio é só pela data.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

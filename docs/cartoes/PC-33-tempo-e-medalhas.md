# PC-33: tempo e medalhas por fase

**Objetivo:** cada fase tem um relógio de luta e, no fim, uma medalha de ouro, prata ou bronze pelo tempo, com o
recorde da fase guardado. Dá motivo para jogar de novo uma fase já vencida, sozinho ou em grupo.
**O que o Felipe vê:** vídeo de 40 s: o relógio no HUD da fase 1 mudando de cor ao passar da meta do ouro para a da
prata, e a tela de resultado com a medalha e o selo "Recorde!".
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-28 (resultado da fase) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSMedalhas.*` e as metas em `Data/Medalhas.csv` (fase, ouro, prata, bronze, em segundos). Recorde
  por fase no progresso (`recordeDaFase.<n>.*`). Conquista "Ouro em Tudo". 2433 conferências.
- `APDSDiretorDaFase`: `GetTempoDeLuta` (só anda com a luta correndo) e o evento `AoTempoDaFase(Tempo, Medalha,
  bRecorde)`, que vem logo antes do `AoResultado`.
- `UPDSInstanciaDoJogo`: `GetMelhorTempoDaFase`, `GetMelhoresPontosDaFase`, `GetMedalhaDaFase`, `GetMetaDaMedalha`
  e `GetMedalhaDoTempo` (para a cor do relógio).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. HUD: um relógio discreto no alto (mm:ss) com `GetTempoDeLuta`; a cor segue `GetMedalhaDoTempo` (ouro, prata,
   bronze, cinza). Some nas cenas e no resultado.
3. `WBP_Resultado`: ao receber `AoTempoDaFase`, mostrar o tempo, a medalha e "Recorde!" quando `bRecorde`.
4. Menu de fases (ou a tela de continuar): a melhor medalha e o melhor tempo de cada fase já vencida.
5. Conferir jogando:
   - o relógio para nas cenas que param a luta, na pausa e no resultado; anda na cena da transformação do chefe;
   - jogar a fase 1 duas vezes: a segunda, mais lenta, não troca o recorde nem rebaixa a medalha;
   - fechar e abrir o jogo: recorde e medalha continuam.
6. Ajustar as metas de `Data/Medalhas.csv` jogando: ouro exige jogar bem, bronze qualquer um termina. Anotar no
   diário os tempos que o PC fez em cada fase.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-33/medalhas.mp4`.

## Regras
- Nada pago. As medalhas no estilo do jogo (bronze, prata e ouro de templo, sem cara de moeda de outro jogo).

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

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
- Revisão de 16/12/2026, já no código:
  - `EstaComALutaParada()` no diretor: cena que para a luta, resultado, santuário, saída para a próxima fase e
    CONTINUAR?. `EstaNaHistoria` não serve para esconder o relógio: na transformação do chefe a história roda e a
    luta (e o relógio) segue;
  - "Recorde!" (`bRecorde`) só quando bate um tempo de antes: na primeira vitória da fase não sai;
  - ao abrir o jogo, a medalha guardada sobe se o melhor tempo vale mais com as metas de agora (o PC afinou
    `Medalhas.csv`); meta apertada não tira medalha de ninguém.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. HUD: um relógio discreto no alto com `GetTempoDeLuta`; a cor segue `GetMedalhaDoTempo` (ouro, prata, bronze,
   cinza). Some com `EstaComALutaParada`.
   - Mostrar com décimos (4:00.1) ou arredondar para cima: o tempo vale em décimos e a meta usa "até": 240,04 s é
     prata, mas um mm:ss cortado mostraria "4:00", a meta do ouro.
   - No 0:00, `GetMedalhaDoTempo` devolve Nenhuma: tratar 0 como ouro (senão o relógio nasce cinza).
   - Esconder no treino e nas arenas (`GetMetaDaMedalha(Fase, Bronze) == 0`): a Sobrevivência e o Desafio dos
     Quatro têm relógio próprio.
3. `WBP_Resultado`: ao receber `AoTempoDaFase`, mostrar o tempo, a medalha e "Recorde!" quando `bRecorde`.
4. Menu de fases (ou a tela de continuar): a melhor medalha e o melhor tempo de cada fase já vencida.
5. Conferir jogando:
   - o relógio para nas cenas que param a luta, na pausa e no resultado; anda na cena da transformação do chefe;
     também para com ninguém de pé (todos caídos ou no CONTINUAR?) e nos 2,4 s da câmera lenta da queda do chefe
     (de propósito: com a câmera lenta desligada nas opções, a conta é a mesma);
   - a primeira vitória numa fase não mostra "Recorde!"; a segunda, mais rápida, mostra;
   - jogar a fase 1 duas vezes: a segunda, mais lenta, não troca o recorde nem rebaixa a medalha;
   - fechar e abrir o jogo: recorde e medalha continuam.
6. Ajustar as metas de `Data/Medalhas.csv` jogando: ouro exige jogar bem, bronze qualquer um termina. Anotar no
   diário os tempos que o PC fez em cada fase e em qual dificuldade (Fácil, Aprendiz e continuar não mudam as metas).
   Apertar uma meta não rebaixa a medalha já ganha: para conferir as metas novas, usar um salvo limpo.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-33/medalhas.mp4`.

## Regras
- Nada pago. As medalhas no estilo do jogo (bronze, prata e ouro de templo, sem cara de moeda de outro jogo).

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

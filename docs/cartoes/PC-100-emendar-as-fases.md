# PC-100: do Pátio ao Bambuzal sem tela de carregamento

**Objetivo:** a fase seguinte começa no mesmo mundo, sem tela preta, com o resultado e o santuário no meio. É o "caminho só" aprovado em
26/12/2026 (`docs/historia-longa.md`, seção 9), agora na campanha, e não na prova do PC-99.
**O que o Felipe vê:** vídeo de 90 s: o Mestre Sombra foge, o resultado, o santuário, os três sinos, a escadaria e a primeira onda do
Bambuzal, sem corte.
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-83 (o Bambuzal) e PC-99 (a prova).

## Como (decisão de 26/12/2026)
- **Cada fase continua um mapa próprio**, que abre sozinho em "Escolher fase" e no "Continuar". Na campanha, o mapa seguinte entra por
  carregamento em segundo plano, no lugar certo do mundo.
- **Um diretor acordado por vez.** Muito código procura "o" diretor do mundo (cerca de vinte lugares). O da fase seguinte nasce dormindo se
  já houver outro acordado, e todos passam a perguntar por `APDSDiretorDaFase::Acordado(Mundo)`. Na passagem, o antigo sai e o novo acorda
  com o estado limpo. Zerar o estado de um diretor só, à mão, deixaria sobra de uma fase na outra.
- **O carregamento começa na vitória**, atrás do resultado e do santuário, com a luta parada: um engasgo ali não se nota.
- **Se o mapa seguinte falhar**, vale o caminho de hoje (`OpenLevel`): nunca a partida presa.

## Passos
1. No diretor: dormir, acordar, passar a vez; trocar as buscas soltas por `Acordado`. Regra que der para o núcleo, com teste.
2. Na instância: a próxima fase vira a atual sem `OpenLevel`, com o progresso gravado e vida, chi, vidas e pontos como hoje.
3. HUD, trilha, câmera e som de ambiente seguem de um diretor para o outro sem piscar.
4. O portão dos três sinos no fim do Pátio; abre depois do santuário e só com o Bambuzal pronto.
5. Limpar o Pátio quando o grupo já não pode voltar, para a memória não somar oito fases.
6. Testar com 1 e 4 jogadores, com a troca durante uma queda, com "Continuar" e com "Escolher fase". Medir quadro e memória. Gravar.

## Critério de pronto
- Compila sem erro; núcleo com 0 falhas; os testes do PC-08, 09, 10, 17 e 99 seguem verdes.
- Do Mestre Sombra à primeira onda do Bambuzal sem `OpenLevel` nem tela preta.
- Nenhum quadro acima de 33 ms fora das telas de resultado e santuário; a memória volta ao que era depois de limpar o Pátio.
- "Continuar" e "Escolher fase" abrem o Bambuzal sozinho, como hoje.

## Diário
(o PC escreve aqui)

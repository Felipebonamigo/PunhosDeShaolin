# PC-43: estatísticas

**Objetivo:** uma tela no menu com os números da jornada: tempo jogado, partidas, inimigos derrotados, finalizações,
maior combo, conquistas e bestiário ("12 de 28"), medalhas de ouro e os recordes das arenas. O progresso já guardava
quase tudo; faltava a tela (e três contagens que ninguém somava).
**O que o Felipe vê:** captura da tela de estatísticas depois de umas partidas, com os quatro grupos e os números
batendo com o que foi jogado.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSEstatisticas.*`: 17 linhas em quatro grupos (Jornada, Combate, Coleção, Arenas), com o valor já
  em texto: "2 h 05 min", "1.532", "7:11.87", "4 de 11", "—" para arena nunca jogada. 3447 conferências.
- `UPDSInstanciaDoJogo::GetEstatisticas`.
- Contagens que faltavam: o diretor soma o tempo jogado (a cada quadro, em qualquer fase ou arena) e as vidas
  perdidas; o chá e o pergaminho contam ao ser pegos.
- Revisão de 16/12/2026, já no código: a sala de treino não soma itens, quedas nem recorde de pontos (`ContarItemPor`
  e `ContarQuedaPor` olham o diretor da fase 0; o fim de jogo na fase 0 não grava recorde); o tempo jogado conta a
  sala de propósito e soma no máximo 0,25 s por quadro (o engasgo de carregar ou o PC que dormiu não viram horas).
  "Partidas" conta só o que começa pela escolha dos monges (`ComecarLuta`, na história e nas três arenas): o "de novo"
  da arena, o Recomeçar da pausa e a sala não contam. A Sobrevivência mostra "—" só se nunca foi jogada (caiu na
  primeira onda com pontos: "0 ondas, 1.200 pontos"); o desafio do dia nunca jogado mostra "—", não "0 dias". 5507
  conferências.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Estatisticas` no menu (item "Estatísticas", perto de Conquistas e Bestiário): uma coluna por grupo, ou um
   grupo embaixo do outro, com o rótulo à esquerda e o valor à direita. Chamar `GetEstatisticas` uma vez no
   Construct e guardar numa variável.
3. Conferir jogando: jogar uma fase, pegar um chá, perder uma vida; voltar ao menu: tempo, itens, quedas, inimigos e
   partidas subiram. Fechar e abrir o jogo: os números continuam. Recomeçar pela pausa e o "de novo" da
   Sobrevivência não sobem as partidas. Na sala de treino, pegar item e cair não mudam itens nem quedas (o tempo
   sobe).
4. Captura (1920×1080) em `docs/img/pc-43/estatisticas.png`.

## Regras
- Nada pago. Os rótulos ficam em português; a tradução vem com a localização.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam.
- Captura e diário.

## Diário
(o PC escreve aqui)

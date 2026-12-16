# PC-44: escolher fase

**Objetivo:** rejogar do menu qualquer fase da história já liberada, para buscar a medalha de ouro (PC-33) ou só
pela luta, sem mexer na história: não libera fase, não decide o final, não dá experiência nem entra no placar.
**O que o Felipe vê:** vídeo de 30 s: no menu, "Escolher fase" com as quatro fases (as não liberadas trancadas),
cada uma com a medalha e o melhor tempo; escolher a 2, jogar, ganhar a prata, voltar ao menu com a medalha nova
na tela.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu) e PC-33 (tempo e medalhas) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSEscolherFase.*`: quais fases estão liberadas (da 1 até a fase alcançada, a mais longe de sempre,
  que o novo jogo não apaga), a lista com medalha e tempo, e as regras da partida avulsa. 3459 conferências.
- `UPDSInstanciaDoJogo`: `EscolherFase(Fase)` (prepara a escolha dos monges, como o Continuar), `EhFaseAvulsa`,
  `GetFasesParaEscolher`. Na avulsa: os inimigos não contam para o final, não há experiência, o fim volta ao menu, e
  o fim de jogo não entra no recorde de pontos nem no placar. Tempo, medalha, estatísticas e conquistas valem.
- Revisão de 16/12/2026, já no código: vencer de novo uma fase avulsa e recomeçar pela pausa não reabre mais o
  "Continuar" de uma história já vencida (o `AbrirFase` só devolve a volta da última fase fora da avulsa).
  `GetTextoDoRelogio(Segundos)` dá o tempo como na tela de estatísticas ("4:07.25"), para a lista, o HUD e o
  resultado.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Menu: item "Escolher fase" (aparece quando a fase alcançada passar da 1). `WBP_EscolherFase`: um cartão por fase
   com o nome, a medalha (bronze, prata, ouro ou vazia), o melhor tempo (`GetTextoDoRelogio`; "—" quando o tempo é
   0, fase nunca vencida) e um cadeado nas não liberadas (a lista vem
   de `GetFasesParaEscolher`, chamada uma vez no Construct e guardada numa variável); escolher
   chama `EscolherFase` e abre a escolha dos monges.
3. HUD e tela de resultado: um selo pequeno "fase avulsa" quando `EhFaseAvulsa`; no fim, o botão leva ao menu. No
   resultado da avulsa, esconder a experiência (ela não vale). O `WBP_Selecao` lê `EhFaseAvulsa` no Construct, não
   no evento da escolha (a bandeira liga logo depois dele). Um só `BP_DiretorDaFase` por mapa.
4. Conferir jogando:
   - fase avulsa vencida não muda o "Continuar" nem a experiência; o final (Raiva ou Disciplina) não muda;
   - medalha e tempo novos aparecem na lista;
   - fim de jogo na avulsa não abre as iniciais do placar;
   - "tentar de novo" e "recomeçar" da pausa continuam na avulsa; voltar ao menu sai dela;
   - história vencida → fase 4 avulsa → vencer → pausar no resultado → Recomeçar → voltar ao menu: o "Continuar"
     não aparece.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-44/escolher-fase.mp4`.

## Regras
- Nada pago. As cenas da fase tocam como na história (dá para pular segurando o agarrar).

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

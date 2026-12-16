# PC-48: menu principal completo

**Objetivo:** o menu principal mostra tudo o que o jogo tem, na ordem certa e com as travas certas. A lista do
núcleo só conhecia Novo jogo, Continuar, Opções e Sair; os cartões PC-24 a PC-44 pediam "um item novo no menu" cada
um, feito à mão no Blueprint. Agora a lista vem pronta do C++.
**O que o Felipe vê:** captura do menu com o progresso apagado (12 itens) e, com a história já vencida, depois de
um novo jogo que passou da fase 1 (15 itens, com "Continuar" no topo e o "Desafio dos Quatro" aparecendo). Logo
depois de vencer a história são 14, com "Novo jogo" no topo: a volta acabou e o "Continuar" some.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu e escolha) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `ItensDoMenu` (em `Nucleo/PDSProgresso.*`): Continuar, Novo jogo, Escolher fase, Sala de Treino,
  Sobrevivência, Desafio do dia, Desafio dos Quatro, Conquistas, Bestiário, Trajes, Placar, Estatísticas, Opções,
  Créditos, Sair.
  "Continuar" só com uma volta em andamento além da fase 1; "Escolher fase" depois de alcançar a fase 2; o Desafio
  dos Quatro só depois de vencer a história.
  `NomeDoItemDoMenu` dá o texto. 3733 conferências.
- `EPDSItemDoMenu` com os 15 (um `static_assert` por item confere que espelha o núcleo); `GetNomeDoItemDoMenu(Item)`.
- `UPDSInstanciaDoJogo::AbrirSalaDeTreino()`: a sala dos desafios de combo (PC-31), que antes não tinha entrada.
- Revisão de 16/12/2026, já no código: a Sala de Treino passa pela escolha dos monges, como as arenas
  (`EPDSArena::SalaDeTreino`): antes abria com a escolha que estivesse na memória (só o jogador 1, de Long, ou os
  quatro da última partida). As arenas e a sala entram por `EscolherParaArena` e o `ComecarLuta` da seleção abre o
  mapa (a partida conta ali; a sala não conta). Um `static_assert` por item entre `EPDSItemDoMenu` e o núcleo (antes
  só a contagem: trocar dois de lugar passaria).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Menu`: trocar os botões fixos por uma lista feita de `GetItensDoMenu`, com o texto de `GetNomeDoItemDoMenu`.
   Um `switch` no item leva aonde já levava: Novo jogo (dificuldade), Continuar, Escolher fase (`WBP_EscolherFase`),
   Sala de Treino, Sobrevivência, Desafio do dia e Desafio dos Quatro (`EscolherParaArena(EPDSArena::...)` e abrir
   o `WBP_Selecao`; o `ComecarLuta` da seleção abre o mapa. Não chamar `AbrirSalaDeTreino` nem os outros `Abrir`
   do menu: pula a escolha, e junto com o `ComecarLuta` abriria o mapa duas vezes. Com `false` do
   `EscolherParaArena`, o item não faz nada), Conquistas, Bestiário, Estatísticas, Trajes (a galeria do PC-36),
   Placar (o `WBP_Placar` do PC-37), Opções, Créditos (`WBP_Creditos`) e Sair. Refazer a lista ao voltar das Opções
   (apagar o progresso não dispara evento; sem refazer, Continuar e Escolher fase ficam na tela e não fazem nada).
3. Tirar do `WBP_Menu` os itens soltos que os cartões anteriores tenham posto à mão, para nada aparecer duas vezes.
4. Conferir: com o progresso apagado, 12 itens e o foco em "Novo jogo"; depois de passar da fase 1, o foco abre em
   "Continuar"; logo depois de vencer a história, 14 itens com "Novo jogo" no topo e o Desafio dos Quatro; um novo
   jogo além da fase 1, 15; a Sala de Treino abre a escolha dos monges e depois o `L_Treino` com os desafios de
   combo, com o monge escolhido (o Shen também) e os jogadores que entraram.
5. Duas capturas (1920×1080) em `docs/img/pc-48/`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Capturas e diário.

## Diário
(o PC escreve aqui)

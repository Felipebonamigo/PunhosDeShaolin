# PC-105: o caminho vivo no Bambuzal

**Objetivo:** o pedido do Felipe de 26/12/2026: atravessar lugares com história, chefões e inimigos variados, "e não num local parado que vai
vindo inimigos apenas". Desenho em `docs/caminho-vivo.md`. Aprovado por ele no mesmo dia ("Pode refazer").
**O que o Felipe vê:** vídeo de 4 a 5 min do Bambuzal com os jeitos novos de lutar, para comparar com `docs/img/pc-83/fase-2.mp4`.
**Teto de tempo:** 10 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-83 (o mapa) e PC-104 (o cenário nas finalizações).

## Passos
1. Núcleo, com teste visto falhar antes: o jeito de cada luta (`Tipo`), o que os inimigos faziam (`Fazendo`), notar o grupo e avisar os
   vizinhos, luta que não tranca, quem ficou para trás desiste, trancar só com motivo. Luta sem `Tipo` continua como hoje.
2. Ponte: inimigo que já está no lugar, emboscada em volta, a barreira de raízes que fecha e abre, os troncos soltos pelo Bruto.
3. Falas andando, com legenda, sem parar o jogo; a cena só na virada do lugar. Tirar o "ONDA 1/5" da tela na campanha.
4. O Bruto dos troncos como chefe menor; a Grão-Presa derrubando as tendas na segunda metade.
5. Refazer as lutas do Bambuzal pela tabela do desenho; testar com 1 e 4 jogadores; medir o quadro; gravar.

## Critério de pronto
- Núcleo com 0 falhas; os testes do PC-08, 10, 17, 83 e 99 seguem verdes.
- No Bambuzal, nunca duas lutas seguidas do mesmo jeito, e a tela tranca no máximo duas vezes além do chefe final.
- Nenhuma partida presa, com 1 e com 4 jogadores.

## Diário
**26 e 27/12/2026, no PC.**

O que mudou no Bambuzal, na ordem em que se vê:
1. Três lobos comem um cervo; um vê o grupo e avisa os outros. A tela não tranca.
2. Duas Sombras vigiam o riacho e um Arqueiro guarda o posto dele.
3. Três Sombras caem do bambu em volta do grupo. Quem fica muito para trás desiste e some.
4. A árvore velha fecha a trilha com raízes dos dois lados (tranca). Vencida a luta, elas descem.
5. Na encosta, corre-se de troncos e lobos.
6. O Bruto dos Troncos, chefe menor, com nome e barra; os troncos só rolam com ele de pé (tranca).
7. O acampamento conversa sem saber do grupo.
8. A Grão-Presa chega derrubando uma tenda; na fúria caem as outras duas, e o fogo delas fica no chão da arena (tranca).

As conversas da história acontecem andando, com legenda; só a última cena, na boca da caverna, para o jogo.

Consertado jogando:
- O acampamento acordava no meio da luta do Bruto: havia raízes-armadilha embaixo dele. Quem ainda não viu o grupo não cai mais em armadilha.
- A tenda caída ficava em pé, feito parede: agora murcha. O fogo do chão era uma coroa de pontas e depois um clarão: quatro labaredas largas.
- Um rochedo da boca da caverna invadia a beira do caminho.
- Com quatro jogadores, vinham três Brutos: o chefe menor é um só.
- O conferidor de C++ ganhou a regra do erro que escapou (método nosso chamado num iterador de classe do motor).

Uma queda do jogo, uma vez só, na parte `guarda` (`Assertion failed: (Index >= 0) & (Index < ArrayNum)`, dentro da engine, sem função nossa
na pilha, logo depois de uma foto). A mesma parte rodou de novo duas vezes sem cair. Fica anotada para a próxima vez que aparecer.

- O acampamento conversava durante a luta do Bruto, cuja arena encosta no ponto da conversa: numa arena trancada, ninguém puxa conversa nova.

**Medido:** núcleo com 8017 conferências e 0 falhas. No jogo, 0 falhas em todas as partes do PC-105 (a fase jogada em duas metades, com 1 e com 4
jogadores; `luta1` a `luta3` e `lutaDosQuatro`, a fase de uma vez só, não foram repetidas depois dos acertos: o vídeo a joga inteira com um), e no
PC-08, PC-10, PC-16, PC-17, PC-83, PC-99 (menos `luta1` a `luta3`) e PC-104. Quadro em 1080p, quatro monges contra a Grão-Presa: 8,4 ms em média,
9,1 ms em 95% dos quadros. O robô leva 5 min 16 s sozinho, do começo ao santuário.

**Vídeos:** `docs/img/pc-105/fase-2-caminho-vivo.mp4` (o Long, a fase inteira) e `docs/img/pc-105/os-quatro.mp4` (do riacho ao cerco).

**Falta ver ou acertar:**
- No vídeo, a emboscada emenda no cerco: quem corre adiante leva as Sombras junto para dentro das raízes. É a regra, mas a luta 3 quase some.
- Uma sombra em blocos aparece no chão, à direita, na arena da Grão-Presa (aos 4 min 22 s do vídeo).
- Só o Felipe, jogando com controle, diz se o ritmo ficou bom. Nada disto foi visto no executável nem nos consoles.
- Fechar depois da aprovação dele.

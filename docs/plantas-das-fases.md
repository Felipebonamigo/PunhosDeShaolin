# Plantas das fases (gerado)

Gerado por `Tools/gerar-plantas-das-fases.py` a partir de `Data/` (fases, ondas, armadilhas, relíquias,
armas e cenas). Não editar à mão: mude as tabelas e gere de novo (o CI confere que está em dia).

Como ler: a fase é um caminho reto de comprimento fixo, medido a partir da entrada (o eixo do diretor da fase,
que aponta para o fim). Nas lutas em que a tabela diz a arena, ela tranca quando o monge mais adiantado passa a
distância; nas outras, a tela não tranca. A arena
tem 24 m e fica centrada no grupo, sem passar das pontas. Não há volume de gatilho no
mapa: basta o chão ir de 0 ao fim, com pelo menos 9 m de largura nas arenas e paredes dos lados (os inimigos
entram andando pelos dois lados). A fase conclui 2 m antes do fim, depois da última onda.

Com mais jogadores vem um inimigo a mais por jogador além do primeiro. Nenhuma onda passa de 8
inimigos em tela com 4 jogadores (o gerador confere; chefe que invoca soma os invocados por cima).

## Fase 1: Pátio do Templo

- Mapa `L_Fase1_Patio`, cenário `patio`, **90 m** de comprimento.
- Cenas: 1.1 "A invasão" no começo; 1.1b "As lanternas acesas" andando; 1.1c "O toque errado" andando; 1.1d "Quem vai avisar" andando; 1.1e "A voz no salão" andando; 1.2 "O salão das pedras" na chegada do chefe; 1.3 "A última pedra" no fim.

| Luta | Onde | Jeito | Arena (aprox.) | Com 1 jogador | Com 4 jogadores | Chefe |
|---|---|---|---|---|---|---|
| 1 | 13 m | já estavam ali | não tranca | 2 Sombra | 5 Sombra (5 em tela) | — |
| 2 | 29 m | emboscada | não tranca | 3 Sombra | 6 Sombra (6 em tela) | — |
| 3 | 39 m | quem foge avisa | não tranca | 1 Garra | 4 Garra (4 em tela) | — |
| 4 | 47 m | chefe menor | 35 a 59 m | 1 Bruto, 1 Garra, 2 Sombra | 1 Bruto, 3 Garra, 3 Sombra (7 em tela) | Quebra-Portão |
| 5 | 66,25 m | chefe | 54,25 a 78,25 m | 2 Sombra | 5 Sombra (6 em tela) | Mestre Sombra |
| fim | 88 m | — | — | fase concluída | | |

**Armadilhas** (dentro das arenas, à beira do caminho, para dar onde jogar o inimigo; sem tapar a entrada das ondas):
- Braseiro (`BP_Armadilha_braseiro`): 18 em quem é jogado nela; fere 4 quem anda nela.
- Sino do Templo (`BP_Armadilha_sino`): 15 em quem é jogado nela; ao ser batida, deixa tontos por 2 s os inimigos a 5 m.
- Escadaria do Templo (`BP_Armadilha_escadaria`): 5 em quem é jogado nela; quem é jogado rola até o pé.

**Relíquias** (fora do caminho, num canto que pede um desvio):  
Lanterna do Festival, Faixa de Discípulo.

**Armas no chão:** Bastão de Treino, Lança Quebrada, Jarro de Barro.

## Fase 2: Bambuzal da Névoa

- Mapa `L_Fase2_Floresta`, cenário `floresta`, **100 m** de comprimento.
- Cenas: 2.1 "A floresta corrompida" andando; 2.1c "As três trilhas" andando; 2.1b "Os rastros" andando; 2.2 "O caminho curto" andando; 2.2b "A encosta" andando; 2.2c "Quem solta os troncos" andando; 2.3 "A voz do poço" andando; 2.4 "O curativo" no fim.

| Luta | Onde | Jeito | Arena (aprox.) | Com 1 jogador | Com 4 jogadores | Chefe |
|---|---|---|---|---|---|---|
| 1 | 14 m | já estavam ali | não tranca | 3 Lobo-Raiz | 6 Lobo-Raiz (6 em tela) | — |
| 2 | 30 m | passagem | não tranca | 2 Sombra, 1 Arqueiro | 4 Sombra, 2 Arqueiro (6 em tela) | — |
| 3 | 39,5 m | emboscada | não tranca | 3 Sombra | 6 Sombra (6 em tela) | — |
| 4 | 46 m | cerco | 34 a 58 m | 2 Lobo-Raiz, 1 Garra, 1 Arqueiro | 3 Lobo-Raiz, 2 Garra, 2 Arqueiro (7 em tela) | — |
| 5 | 55 m | correndo | não tranca | 3 Lobo-Raiz | 6 Lobo-Raiz (6 em tela) | — |
| 6 | 67,5 m | chefe menor | 55,5 a 79,5 m | 1 Bruto, 2 Sombra | 1 Bruto, 5 Sombra (6 em tela) | Bruto dos Troncos |
| 7 | 85 m | já estavam ali | não tranca | 2 Sombra, 1 Garra, 1 Arqueiro | 3 Sombra, 2 Garra, 2 Arqueiro (7 em tela) | — |
| 8 | 91,5 m | chefe | 76 a 100 m | 2 Lobo-Raiz | 5 Lobo-Raiz (6 em tela) | Grão-Presa |
| fim | 98 m | — | — | fase concluída | | |

**Armadilhas** (dentro das arenas, à beira do caminho, para dar onde jogar o inimigo; sem tapar a entrada das ondas):
- Estacas de Bambu (`BP_Armadilha_estacas`): mata o inimigo comum jogado nela (chefe e monge levam 30); não fere os monges.
- Raízes que Prendem (`BP_Armadilha_raizes`): prende quem anda nela por 1,2 s.
- Troncos Rolando (`BP_Armadilha_troncos`): de 9 em 9 s a encosta ronca e, 1,5 s depois, rola de ponta a ponta e tira 22.

**Relíquias** (fora do caminho, num canto que pede um desvio):  
Diário do Batedor, Semente que Brilha.

**Armas no chão:** Bastão de Treino, Jarro de Barro, Galho Nodoso.

## Fase 3: Cisterna dos Selos

- Mapa `L_Fase3_Poco`, cenário `poco`, **105 m** de comprimento.
- Cenas: 3.1 "A descida" no começo; 3.2 "As almas falam" no começo; 3.3 "O segredo de Wu" na chegada do chefe.

| Luta | Onde | Jeito | Arena (aprox.) | Com 1 jogador | Com 4 jogadores | Chefe |
|---|---|---|---|---|---|---|
| 1 | 17 m | já estavam ali | não tranca | 2 Alma Presa | 5 Alma Presa (5 em tela) | — |
| 2 | 28 m | passagem | não tranca | 2 Sombra, 1 Arqueiro | 4 Sombra, 2 Arqueiro (6 em tela) | — |
| 3 | 53,5 m | emboscada | não tranca | 3 Garra | 6 Garra (6 em tela) | — |
| 4 | 67 m | cerco | 55 a 79 m | 1 Bruto, 2 Alma Presa | 3 Bruto, 3 Alma Presa (6 em tela) | — |
| 5 | 94 m | chefe | 81 a 105 m | 2 Alma Presa | 5 Alma Presa (6 em tela) | O Gigante da Cisterna |
| fim | 103 m | — | — | fase concluída | | |

**Armadilhas** (dentro das arenas, à beira do caminho, para dar onde jogar o inimigo; sem tapar a entrada das ondas):
- Abismo (`BP_Armadilha_abismo`): mata o inimigo comum jogado nela (chefe e monge levam 40).
- Espetos (`BP_Armadilha_espetos`): mata o inimigo comum jogado nela (chefe e monge levam 30); fere 6 quem anda nela.
- Correntes Penduradas (`BP_Armadilha_correntes`): 10 em quem é jogado nela; prende quem é jogado por 2 s.

**Relíquias** (fora do caminho, num canto que pede um desvio):  
Placa dos Doze Mestres, Elo Gasto.

**Armas no chão:** Lança Quebrada, Jarro de Barro, Corrente da Cisterna.

## Fase 4: Torre do Feiticeiro

- Mapa `L_Fase4_Torre`, cenário `torre`, **85 m** de comprimento.
- Cenas: 4.1 "A torre na tempestade" no começo; 4.2 "A proposta de Kuro" na chegada do chefe; 4.3 "A recusa" na chegada do chefe; 4.4 "O Feiticeiro liberto" na transformação do chefe; 4.5d "Final da Disciplina" no fim (final disciplina); 4.5r "Final da Raiva" no fim (final raiva).

| Luta | Onde | Jeito | Arena (aprox.) | Com 1 jogador | Com 4 jogadores | Chefe |
|---|---|---|---|---|---|---|
| 1 | 11,25 m | cerco | 0 a 24 m | 2 Guarda da Torre, 2 Sombra | 4 Guarda da Torre, 3 Sombra (7 em tela) | — |
| 2 | 28,75 m | cerco | 16,75 a 40,75 m | 1 Bruto, 2 Arqueiro | 3 Bruto, 3 Arqueiro (6 em tela) | — |
| 3 | 46,25 m | cerco | 34,25 a 58,25 m | 2 Guarda da Torre, 1 Bruto | 4 Guarda da Torre, 2 Bruto (6 em tela) | — |
| 4 | 62,5 m | chefe | 50,5 a 74,5 m | — | 3 Sombra (4 em tela) | O Feiticeiro (invoca) |
| fim | 83 m | — | — | fase concluída | | |

**Armadilhas** (dentro das arenas, à beira do caminho, para dar onde jogar o inimigo; sem tapar a entrada das ondas):
- Beirada da Torre (`BP_Armadilha_beirada`): mata o inimigo comum jogado nela (chefe e monge levam 40).
- Raio da Tempestade (`BP_Armadilha_raio`): de 7 em 7 s a marca acende e, 1,2 s depois, tira 20 de quem está nela.
- Vitral da Torre (`BP_Armadilha_vitral`): 25 em quem é jogado nela; quebra na primeira vez.
- Círculo do Ritual (`BP_Armadilha_ritual`): de 10 em 10 s a marca acende e, 2 s depois, tira 25 de quem está nela.

**Relíquias** (fora do caminho, num canto que pede um desvio):  
Pincel de Osso, Carta Nunca Mandada.

**Armas no chão:** Lança Quebrada, Jarro de Barro, Tocha da Torre.

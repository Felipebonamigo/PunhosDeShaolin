# PC-85: a Torre do Feiticeiro em blocos cinzas

**Objetivo:** a fase 4 jogável do começo ao fim, em blocos cinzas, para acertar o ritmo antes da arte (etapa 4
do plano de produção: "primeiro em blocos cinzas, depois com arte"). Hoje só o Pátio tem mapa (PC-08): o PC-13 deixou as arenas dos
chefes "para os cartões das fases", e eles não existiam. A planta está pronta em `docs/plantas-das-fases.md`
(gerada das tabelas): onde cada onda tranca, quem vem nela, as cenas, as armadilhas, as relíquias e as armas.
**O que o Felipe vê:** vídeo de 3 a 4 min jogando a fase inteira com o Long, das ondas ao Feiticeiro, e 60 s da onda
maior com 4 jogadores.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (o diretor da fase e o Pátio como modelo), PC-13 (o Feiticeiro), PC-15 (o Guarda da Torre), PC-16 (as armadilhas) e PC-82 (o Bruto e o Arqueiro) fechados.

**26/12/2026, com o caminho contínuo aprovado:** o mapa já se monta com curva e desnível (a spline do diretor foi jogada no PC-99 e
funciona) e começa na passagem que vem da fase anterior: por ora a saída do poço para a tempestade. Continua um mapa próprio, que abre sozinho; a emenda com a fase anterior é o
PC-100. Onde este cartão fala em linha reta, vale a curva.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo: o diretor da fase lê `Data/Fases.csv` e `Data/Ondas.csv`; as ondas disparam pela distância, sem
  volume de gatilho no mapa.
- `docs/plantas-das-fases.md`, seção "Fase 4": 85 m de caminho, as arenas, quem vem com 1 e com 4
  jogadores (nenhuma onda passa de 8 em tela), as armadilhas da fase (`Data/Armadilhas.csv`, coluna `Fases`).

## Passos
1. Mapa `L_Fase4_Torre` em blocos cinzas (BSP ou as formas básicas do editor): uma ponte e um terraço reto por fora da torre (a beirada sempre de um lado) até o topo aberto, onde fica a arena do Feiticeiro. Chão de 0 a 85 m no
   eixo da fase, com pelo menos 9 m de largura nas arenas e paredes dos lados. O eixo da fase é uma linha reta, na altura do
   diretor, enquanto o diretor não ler o caminho com curva e desnível (mudança C do `docs/plano-de-producao.md`).
   A regra já está no núcleo (`Nucleo/PDSCaminhoDaFase.h`); a ponte, uma spline no diretor, entra antes deste
   cartão, quando o PC estiver compilando. Com ela, o caminho pode fazer curva e subir dentro dos limites de lá
   (curva com raio de pelo menos 6 m, rampa até 35 graus, arena quase reta: até 8 graus de inclinação e 30 de giro);
   sem ela, montar reto e deixar o desnível no que se vê em volta. Luz simples que já diga o lugar:
   noite de tempestade, clarões de raio (a luz do `BP_Armadilha_raio`) e o brilho do círculo no topo.
2. `BP_DiretorDaFase` no começo, `Fase` = 4, seta para o fim, `bMostrarArena` ligado no ensaio. No mapa
   `Inimigos`, todos os inimigos das ondas desta fase (a planta lista) e o chefe.
3. Armadilhas: a Beirada da Torre e o Raio da Tempestade (PC-16), cada uma dentro de uma arena, à beira do caminho (onde dá para jogar o inimigo nela).
   Para o Vitral e o Círculo do Ritual (PC-70): deixar uma parede de vitral numa arena e o centro da arena do Feiticeiro livre, marcados com blocos laranja.
4. Armas no chão e os pontos das relíquias da planta (a relíquia em si é do PC-61): blocos amarelos onde vão ficar.
5. Jogar a fase inteira e conferir:
   - o log não mostra "sem Blueprint" para nenhum inimigo da fase;
   - cada onda tranca onde a planta diz, e a arena cabe na tela com o cerco à vista;
   - a fase conclui só depois do Feiticeiro, no fim do caminho;
   - 60 fps com a onda maior e 4 jogadores.
6. Ajustar `Data/Ondas.csv` (distâncias) e `Data/Fases.csv` (comprimento) ao mapa real se precisar; depois,
   `python3 Tools/gerar-plantas-das-fases.py` (o CI falha se a planta ficar fora de dia). Anotar no diário.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-85/fase-4.mp4`.

## Regras
- É bloco cinza: nada de arte de verdade agora; a arte da fase vem depois de o ritmo passar (PC-93 e o seguinte).
- **Originalidade:** o lugar é o da bíblia (seção 8), nada de cenário copiado de outro jogo.
- Nada pago. Assets só no repositório de arte.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando; a planta em dia com as tabelas.
- Vídeo e diário com os valores ajustados.
- Em uma linha no diário: o ritmo da fase está bom? Onde cansa, onde falta luta.

## Notas da montagem (revisão de 18/12/2026)
- A câmera fica à direita da seta (8 a 15 m de lado, 4 a 12 m acima) e não tem colisão: desse lado, só muro baixo (até
  uns 2 m) e nada de teto sobre o caminho. A parede alta, o teto alto das correntes (PC-70) e o vitral vão no lado
  esquerdo.
- Sem teto sobre o caminho abaixo de 4 m acima do diretor: o chão é procurado de 4 m para baixo, e o inimigo (e o chá,
  e quem renasce) nasceria em cima do teto.
- Toda a beira com parede (ou bloqueio invisível), menos na abertura da armadilha; nela, um vão de verdade, com a
  caixa inteira dentro, `PontoDeVolta` em terra firme e `KillZ` logo abaixo (PC-16, passo 2). Sem isso, quem cai não
  volta, o chefe que passa do KillZ some sem cena e o inimigo morre sem dar pontos.
- Os 9 m da arena são centrados no eixo do diretor: os inimigos nascem a até 4,5 m dele, e a beira do vão fica além
  disso (senão o vão engole o inimigo na entrada e a onda acaba sozinha).
- Armas: preencher o mapa `Armas` do diretor com os `BP_Arma_*` (PC-39); sem isso o log diz "não tem Blueprint em
  Armas".
- As arenas se sobrepõem e se centram na média do grupo: armadilha "dentro de uma arena" fica no trecho só dela, longe
  das pontas (±12 m), por onde os inimigos entram.
- A spline já está no diretor (o componente `Caminho`, ligado com `bCaminhoComCurva`, não compilado): editar os pontos
  da entrada ao fim e ler no log do Play o que o caminho não pode ter. Se ela falhar, montar reto.
- Na Torre, a beirada fica à direita (o lado da câmera) e a parede da torre à esquerda. Com a spline, o caminho
  sobe com a torre (rampa até 35 graus); sem ela, tudo fica a ±4 m da altura do diretor.
- Clarões da tempestade na fase toda: uma luz de clima à parte (o `BP_Armadilha_raio` só mostra a até 40 m da câmera,
  para nas cenas e avisa dano). Os invocados do Feiticeiro vêm de `ClasseDosInvocados` (PC-13), não do mapa
  `Inimigos`; na onda 4 com 4 jogadores podem passar de 8 se ninguém os matar: anotar o fps.

## Diário
**27/12/2026, sem a Unreal**
- O ritmo da fase está em `docs/caminho-vivo.md`, "A Torre, no mesmo ritmo": vale no lugar das quatro ondas iguais. A `Data/Ondas.csv` só muda junto
  com o mapa, para a tabela e o lugar serem jogados de uma vez.
- O puzzle dos quatro selos tem a regra pronta e testada (`Nucleo/PDSSelos.*`). Falta a ponte, no molde de `PDSCisterna`: os selos na porta, o
  golpe reconhecido em `PDSComponenteCombate` (fraco, forte, arremesso, poder), o raio do erro, a Sombra do terceiro selo e o chi do quarto.
- Falta tudo o que se vê: a planta, as peças, o mapa, os testes jogados e o vídeo.

**27/12/2026, montada e jogada**
- `Tools/planta_da_torre.py` (o caminho com curva e subida), `Tools/blender/modelar-torre.py` (31 peças, em `Art/Torre/`),
  `Tools/montar-pc85.py` (o `L_Fase4_Torre`) e `Tools/testar-pc85-no-play.py` (que a joga sozinho). A conta das plantas em curva, repetida na
  Cisterna, foi para o `Tools/trilho.py`; a planta da Cisterna saiu idêntica.
- As lutas novas na `Data/Ondas.csv`: sentinelas aos 16 m, a ponte aos 26 m, os vitrais aos 58,5 m (a primeira que tranca) e o Feiticeiro aos
  90 m. A fase passou de 85 para 102 m: as arenas dos vitrais e do Feiticeiro têm 24 m cada, e a escada fica entre as duas.
- **Os quatro selos** (`PDSPortaDosSelos`): um fica aceso por vez, com o desenho do golpe na pedra (punho, pé, corpo no ar, chama). O golpe
  errado chama um raio em quem bateu, com o aviso da armadilha: quem sai a tempo não leva. Do terceiro sai uma Sombra para jogar nele, e no
  quarto ninguém fica sem chi. Dica aos 40 s e porta aberta aos 90 s, sem prêmio, como nos outros puzzles.
- A porta é uma laje que desce, e não duas folhas: abertas, elas ficariam entre a câmera e o grupo.
- **A tempestade** (`PDSTempestade`): céu e mar de nuvens, chuva em volta da câmera e clarões com o trovão depois. É só imagem e som; os clarões
  seguem a opção de reduzir clarões e nunca passam de dois por segundo.
- O muro invisível do fim do terraço ficava dentro da arena do chefe; foi para 4 m além do fim do caminho.
- Na segunda vida, com pouca vida, o Feiticeiro ergue a proteção e só o Golpe Conjunto o derruba. O robô dos primeiros ensaios só batia, e a luta
  não acabava: o defeito era do robô, e não do jogo. Agora ele espera o chi e pede o Conjunto.
- O robô joga a fase inteira em 263 s sozinho e em 141 s com quatro (a vida dele é reposta e a do chefe, encurtada: isto mede o caminho, não a
  dificuldade). As quatro lutas acontecem, só os vitrais e o chefe trancam, e a fase conclui depois do Feiticeiro.
- Quadro em 1920 x 1080 com quatro monges, já com a chuva, no editor em `-game`: 7,7 ms de média nos vitrais (p95 9,2) e 7,5 ms no Feiticeiro (p95
  8,3), com quadros soltos de 44 e 37 ms. Falta medir no executável.
- A arena do chefe pegava o fim da escada: o diretor recua o centro quando a fase acaba perto. O terraço cresceu 1,3 m, e o `Tools/trilho.py` agora
  faz a mesma conta e acusa.
- A chuva não aparecia: a importação vira a coordenada vertical da peça, e o esmaecer das pontas apagava tudo. Corrigido no material.
- Defeito de todas as fases com porta de arena, achado aqui: a porta fechava com um Guarda ainda lá fora, e ele lutava através dela. Agora quem ficou
  de fora é trazido para dentro (`EixoComPortaFechada`, em `Nucleo/PDSFase.h`, com teste; jogado em `portaFechadaDosQuatro`).
- Vídeo em `docs/img/pc-85/fase-4.mp4`, com cortes: o Long do começo ao fim e, depois, os vitrais com quatro (24 s, porque a luta acabou aí).
- Ritmo: a luta com o Feiticeiro é o trecho que mais se alonga com o robô (80 s, já com a vida dele encurtada); os vitrais vêm em seguida, com 85 s.
  A ver com o Felipe jogando.
- Fica para depois: uma bolinha branca, reflexo de luz no chão molhado, que aparece em alguns pontos; a arma `tochaDaTorre`, que não tem Blueprint (PC-39), e a arte final.

# PC-84: a Cisterna dos Selos em blocos cinzas

**Objetivo:** a fase 3 jogável do começo ao fim, em blocos cinzas, para acertar o ritmo antes da arte (etapa 4
do plano de produção: "primeiro em blocos cinzas, depois com arte"). Hoje só o Pátio tem mapa (PC-08): o PC-13 deixou
as arenas dos chefes "para os cartões das fases", e eles não existiam. A planta está pronta em
`docs/plantas-das-fases.md` (gerada das tabelas): onde cada onda tranca, quem vem nela, as cenas, as armadilhas, as
relíquias e as armas.
**O que o Felipe vê:** vídeo de 3 a 4 min jogando a fase inteira com o Long, das ondas ao Gigante da Cisterna, e 60 s
da onda maior com 4 jogadores.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (o diretor da fase e o Pátio como modelo), PC-13 (o Gigante), PC-15 (a Alma Presa), PC-16 (as
armadilhas) e PC-82 (o Bruto e o Arqueiro) fechados.

**26/12/2026, com o caminho contínuo aprovado:** o mapa já se monta com curva e desnível (a spline do diretor foi jogada no PC-99 e
funciona) e começa na passagem que vem da fase anterior: por ora a garganta da montanha, vindo do Bambuzal. Continua um mapa próprio, que abre sozinho; a emenda com a fase anterior é o
PC-100. Onde este cartão fala em linha reta, vale a curva.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo: o diretor da fase lê `Data/Fases.csv` e `Data/Ondas.csv`; as ondas disparam pela distância, sem
  volume de gatilho no mapa.
- `docs/plantas-das-fases.md`, seção "Fase 3": 105 m de caminho, as arenas, quem vem com 1 e com 4
  jogadores (nenhuma onda passa de 8 em tela), as armadilhas da fase (`Data/Armadilhas.csv`, coluna `Fases`).

## Passos
1. Mapa `L_Fase3_Poco` em blocos cinzas (BSP ou as formas básicas do editor): galeria reta e plana de caverna, com a
   beira do abismo de um lado nas arenas (o fundo desce só à vista); a arena do Gigante é a mais larga (12 m). Chão de
   0 a 105 m no eixo da fase, com pelo menos 9 m de largura nas arenas e paredes dos lados. O eixo da fase é uma linha
   reta, na altura do diretor, enquanto o diretor não ler o caminho com curva e desnível (mudança C do
   `docs/plano-de-producao.md`). A regra já está no núcleo (`Nucleo/PDSCaminhoDaFase.h`); a ponte, uma spline no
   diretor, entra antes deste cartão, quando o PC estiver compilando. Com ela, o caminho pode fazer curva e subir
   dentro dos limites de lá (curva com raio de pelo menos 6 m, rampa até 35 graus, arena quase reta: até 8 graus de
   inclinação e 30 de giro); sem ela, montar reto e deixar o desnível no que se vê em volta. Luz simples que já diga o
   lugar: escuro de caverna, só a luz azul das almas (a bíblia, seção 8: nada de tochas).
2. `BP_DiretorDaFase` no começo, `Fase` = 3, seta para o fim, `bMostrarArena` ligado no ensaio. No mapa
   `Inimigos`, todos os inimigos das ondas desta fase (a planta lista) e o chefe.
3. Armadilhas: o Abismo e os Espetos (PC-16), cada uma dentro de uma arena, à beira do caminho (onde dá para jogar o
   inimigo nela). Para as Correntes Penduradas (PC-70): deixar um ponto de teto alto numa arena, marcado com um bloco
   laranja.
4. Armas no chão e os pontos das relíquias da planta (a relíquia em si é do PC-61): blocos amarelos onde vão ficar.
5. Jogar a fase inteira e conferir:
   - o log não mostra "sem Blueprint" para nenhum inimigo da fase;
   - cada onda tranca onde a planta diz, e a arena cabe na tela com o cerco à vista;
   - a fase conclui só depois do Gigante da Cisterna, no fim do caminho;
   - 60 fps com a onda maior e 4 jogadores.
6. Ajustar `Data/Ondas.csv` (distâncias) e `Data/Fases.csv` (comprimento) ao mapa real se precisar; depois,
   `python3 Tools/gerar-plantas-das-fases.py` (o CI falha se a planta ficar fora de dia). Anotar no diário.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-84/fase-3.mp4`.

## Regras
- É bloco cinza: nada de arte de verdade agora; a arte da fase vem depois de o ritmo passar (PC-91 e o seguinte).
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
- A arena do Gigante com 12 m é só cenário: o diretor tem uma largura de arena só. O teleporte da Alma Presa procura
  chão até uns 3 m abaixo: um fundo à vista raso vira lugar de teleporte.

## Diário
26/12/2026, com o PC ocupado: planta e peças prontas, sem a Unreal. `Tools/planta_da_cisterna.py` (o caminho com curva e descida, dentro dos
limites do diretor), `Tools/blender/modelar-cisterna.py` (a caverna e 11 peças, em `Art/Cisterna/`) e `Tools/blender/ver-cisterna.py` (as fotos
pela câmera do jogo). O ritmo é o do `docs/caminho-vivo.md`, e não mais o das cinco ondas. Falta: as lutas novas na `Data/Ondas.csv`, o
`montar-pc84.py`, os inimigos no lugar, a água que sobe e desce e a arena que encolhe com o Gigante.
27/12/2026, com o PC ocupado: as cinco lutas novas na `Data/Ondas.csv` (túmulo 17 m, beira do abismo 28 m, lodo 53,5 m, correntes 67 m e o Gigante
94 m), com teste no núcleo. Os lugares na planta ainda não foram vistos no jogo. As grades são a barreira `grades`, sem Blueprint por ora.
27/12/2026: o puzzle das quatro comportas. Regra em `Nucleo/PDSComportas.h`, com teste visto falhar: bater numa roda vira a câmara dela e a
seguinte, sempre com saída em duas ou três batidas, e com a dica aos 40 s e a abertura aos 90 s dos outros puzzles. Ponte em `PDSCisterna`
(compilada, ainda não jogada). Peças novas: roda, pilar, queda-d'água e porta; a água agora alaga o caminho até o joelho. Montagem escrita em
`Tools/montar-pc84.py`, ainda não rodada.
27/12/2026, montada e jogada: `Tools/montar-pc84.py` monta o `L_Fase3_Poco` e `Tools/testar-pc84-no-play.py` o joga sozinho. O robô vai do começo ao
Gigante em cerca de 3 minutos (ele tem a vida reposta, então isto mede o caminho, não a dificuldade): cinco lutas, o puzzle e o chefe.
- Comportas: a câmera fica de lado ali (teto de giro por trecho, em `Nucleo/PDSCamera.h`), e cada comporta fica logo atrás da roda dela. Na parede
  do fundo não se via qual estava cheia.
- A beira do Gigante (`Nucleo/PDSBeira.h`, ponte em `PDSBeiraQueCai`): cinco lajes tapam o vão. Abaixo de meia vida ele pisa, a laje de pé mais
  perto treme por 1,1 s e cai. Uma por vez, e o meio do caminho nunca cai.
- Corrigido: a caixa do abismo era estreita para esta sala. Quem era jogado longe passava por fora e só parava no fim do mundo, e o inimigo morria
  sem valer. Agora ela vai da beira à parede.
- As almas (cena 3.2) falam andando, diante dos rostos dos mestres, e não mais na entrada.
- Com quatro monges, a fase vai do começo ao Gigante com todos na tela. Quadro em 1920 x 1080, no editor em `-game`: 7,2 ms de média no cerco
  (p95 8,7) e 6,4 ms no Gigante (p95 7,4), com quadros soltos de 46 e 39 ms. Falta medir no executável.
- Vídeo em `docs/img/pc-84/fase-3.mp4`, com cortes. Fica para depois: os 60 s com quatro, e a arma `correnteDoPoco`, que não tem Blueprint (PC-39).
- Ritmo: o cerco do Bruto é o trecho que mais cansa (50 s com o robô, que só bate). A ver com o Felipe jogando.

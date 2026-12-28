# PC-83: o Bambuzal da Névoa em blocos cinzas

**Objetivo:** a fase 2 jogável do começo ao fim, em blocos cinzas, para acertar o ritmo antes da arte (etapa 4
do plano de produção: "primeiro em blocos cinzas, depois com arte"). Hoje só o Pátio tem mapa (PC-08): o PC-13 deixou
as arenas dos
chefes "para os cartões das fases", e eles não existiam. A planta está pronta em `docs/plantas-das-fases.md`
(gerada das tabelas): onde cada onda tranca, quem vem nela, as cenas, as armadilhas, as relíquias e as armas.
**O que o Felipe vê:** vídeo de 3 a 4 min jogando a fase inteira com o Long, das ondas à Grão-Presa, e 60 s da onda
maior com 4 jogadores.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (o diretor da fase e o Pátio como modelo), PC-13 (a Grão-Presa), PC-15 (o Lobo-Raiz), PC-16 (as
armadilhas) e PC-82 (o Bruto e o Arqueiro) fechados.

**26/12/2026, com o caminho contínuo aprovado:** o mapa já se monta com curva e desnível (a spline do diretor foi jogada no PC-99 e
funciona) e começa na passagem que vem da fase anterior: a escadaria que desce do templo, com as peças da prova. Continua um mapa próprio, que abre sozinho; a emenda com a fase anterior é o
PC-100. Onde este cartão fala em linha reta, vale a curva.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo: o diretor da fase lê `Data/Fases.csv` e `Data/Ondas.csv`; as ondas disparam pela distância, sem
  volume de gatilho no mapa.
- `docs/plantas-das-fases.md`, seção "Fase 2": 100 m de caminho, as arenas, quem vem com 1 e com 4
  jogadores (nenhuma onda passa de 8 em tela), as armadilhas da fase (`Data/Armadilhas.csv`, coluna `Fases`).

## Passos
1. Mapa `L_Fase2_Floresta` em blocos cinzas (BSP ou as formas básicas do editor): trilha de bambuzal que se abre em
   clareiras: cada arena numa clareira; a trilha entre elas só parece mais estreita
   (o que se vê em volta), mas o chão livre tem pelo menos 9 m em todo o trecho de 0 a 98 m (as arenas se sobrepõem e
   os inimigos nascem entre as clareiras, a até 4,5 m do eixo). Chão de 0 a 100 m no
   eixo da fase, com pelo menos 9 m de largura nas arenas e paredes dos lados. O eixo da fase é uma linha reta, na
   altura do
   diretor, enquanto o diretor não ler o caminho com curva e desnível (mudança C do `docs/plano-de-producao.md`).
   A regra já está no núcleo (`Nucleo/PDSCaminhoDaFase.h`); a ponte, uma spline no diretor, entra antes deste
   cartão, quando o PC estiver compilando. Com ela, o caminho pode fazer curva e subir dentro dos limites de lá
   (curva com raio de pelo menos 6 m, rampa até 35 graus, arena quase reta: até 8 graus de inclinação e 30 de giro);
   sem ela, montar reto e deixar o desnível no que se vê em volta. Luz simples que já diga o lugar:
   névoa baixa e uma luz verde, fraca, da corrupção, vindo do fundo.
2. `BP_DiretorDaFase` no começo, `Fase` = 2, seta para o fim, `bMostrarArena` ligado no ensaio. No mapa
   `Inimigos`, todos os inimigos das ondas desta fase (a planta lista) e o chefe.
3. Armadilhas: as Estacas de Bambu e as Raízes que Prendem (PC-16), cada uma dentro de uma arena, à beira do caminho
   (onde dá para jogar o inimigo nela).
   Para os Troncos Rolando (PC-70): deixar uma encosta livre ao lado de uma arena, marcada com um bloco laranja.
4. Armas no chão e os pontos das relíquias da planta (a relíquia em si é do PC-61): blocos amarelos onde vão ficar.
5. Jogar a fase inteira e conferir:
   - o log não mostra "sem Blueprint" para nenhum inimigo da fase;
   - cada onda tranca onde a planta diz, e a arena cabe na tela com o cerco à vista;
   - a fase conclui só depois da Grão-Presa, no fim do caminho;
   - 60 fps com a onda maior e 4 jogadores.
6. Ajustar `Data/Ondas.csv` (distâncias) e `Data/Fases.csv` (comprimento) ao mapa real se precisar; depois,
   `python3 Tools/gerar-plantas-das-fases.py` (o CI falha se a planta ficar fora de dia). Anotar no diário.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-83/fase-2.mp4`.

## Regras
- É bloco cinza: nada de arte de verdade agora; a arte da fase vem depois de o ritmo passar (PC-89 e o seguinte).
- **Originalidade:** o lugar é o da bíblia (seção 8), nada de cenário copiado de outro jogo.
- Nada pago. Assets só no repositório de arte.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando; a planta em dia com as tabelas.
- Vídeo e diário com os valores ajustados.
- Em uma linha no diário: o ritmo da fase está bom? Onde cansa, onde falta luta.

## Notas da montagem (revisão de 18/12/2026)
- Chão e paredes WorldStatic (BSP ou formas básicas sem "Movable"): o chão dos inimigos e da arma caída só procura
  WorldStatic. A câmera fica à direita da seta: desse lado, nada de bambuzal alto nem teto sobre o caminho (abaixo de
  4 m acima do diretor, o inimigo nasceria em cima).
- Passo 2: preencher também o mapa `Armas` (sem ele nenhuma arma cai) e o `ClasseDoCha`/`ClasseDoPergaminho`.
- Se já existir um `L_Fase2_Floresta` provisório (PC-09), refazer este por cima dele.
- A spline já está no diretor (o componente `Caminho`, ligado com `bCaminhoComCurva`, não compilado): editar os pontos
  da entrada ao fim e ler no log do Play o que o caminho não pode ter. Se ela falhar, montar reto.

## Diário
**26/12/2026, noite.** O mapa existe: `L_Fase2_Floresta`, com curva em S (até 27° nas arenas) e ladeira de até 6,5°, montado por
`Tools/montar-pc83.py` a partir de `Tools/planta_da_floresta.py` (peças em `Tools/blender/modelar-floresta.py`): o pé da escadaria, o riacho,
a árvore velha, a encosta dos troncos, o acampamento do clã e a boca da caverna.
- `ondas`: 27 de 27 (cada onda tranca com quem a tabela diz, abre vencida, e a fase só conclui depois da Grão-Presa). `andar`: 4 de 4.
- Achado jogando: o Arqueiro recuava para fora da arena trancada (a 17 m do centro; o monge vai até 11,4 m) e a onda não acabava. Agora quem
  atira de longe recua só até onde o monge chega (`EixoNaArena`, testado no núcleo e compilado). **Ainda não visto no jogo**: a repetição
  de `luta1` e `luta2` foi interrompida na onda 2, com as janelas fechadas às 20:49.
- `chao`: só falhava na lanterna caída, que invadia o caminho; ela foi afastada e o mapa remontado, sem repetir o teste.
- As armas no chão (PC-39) e as relíquias (PC-61) ainda não têm peça: o lugar está na planta, sem bloco no mapa.
- Falta: `chao` e `luta1` a `luta3` (o ritmo), `quatro` com o tempo de quadro, e o vídeo (`Tools/gravar-pc83.py`, escrito e não rodado).

**26/12/2026, mais tarde.** Visto no jogo, com a correção do Arqueiro:
- `luta1`: 6 de 6. A fase inteira se vence lutando e a onda não prende mais. Ritmo do Long sozinho, em segundos (andando, lutando):
  1,6 e 25; 3,6 e 46; 7 e 58; 4,1 e 25; 3 e 106 no chefe. Ao todo 281 s, dos quais só 19 andando.
- `chao` 3 de 3 e `quatro` 3 de 3.
- Quadro com quatro monges e a onda maior, em 1280×720: 7,3 ms em média, 8,3 ms em 95% deles, um quadro de 49,5 ms sem causa achada. A
  medida de 19,1 ms com o roteiro lutando é do próprio roteiro em Python. Falta medir em 1080p.
- Vídeo: `docs/img/pc-83/fase-2.mp4` (3 min 52 s). São três tomadas: a fase até o meio do chefe, o fim do chefe de outra tomada, e só 11 s
  com os quatro jogadores (o cartão pedia cerca de 60 s).
- `luta2` e `luta3` não foram repetidas: são a mesma luta com outro sorteio.
- **O Felipe quer outro ritmo:** lugares, história e chefões, "e não num local parado que vai vindo inimigos apenas". O desenho está em
  `docs/caminho-vivo.md` e o trabalho no PC-105.

**28/12/2026.** As duas bandeiras do acampamento nasciam enterradas ao pé do mastro; agora pendem do alto dele, como no Pátio e na Torre. O
teste `chao` passou a conferir isso (visto falhar antes). Mapa e passagem remontados: PC-83 `chao` 4 de 4, PC-104 `noBambuzal` 11 de 11,
PC-105 `quietos` 7 de 7, PC-100 `emenda` 16 de 16 e PC-101 `trilhas` 9 de 9.

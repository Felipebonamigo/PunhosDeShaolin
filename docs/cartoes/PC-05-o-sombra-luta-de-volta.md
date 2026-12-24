# PC-05: o Sombra luta de volta

**Objetivo:** a primeira luta de verdade. Três Sombras cercam o Long, revezam o ataque (só dois batem por vez),
pausam, trocam de lado e às vezes defendem. Dá medo de ser cercado, mas é justo.
**O que o Felipe vê:** um vídeo de 40 s do Long contra 3 Sombras no pátio, vencendo com socos, chute e o Sopro. E,
se quiser, o executável de teste para jogar.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-03 fechado (montagens de golpe e de "atingido"). O PC-04 ajuda (o Sopro na luta).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Cérebro no núcleo (`Nucleo/PDSIa.h`), testado: aproxima pelo lado do cerco, ataca só com ficha de ataque,
  sorteia o golpe pelo peso da tabela, pausa entre ataques, troca de lado, defende quando o golpe do jogador começa
  perto. Atirador mantém distância; chefe arremessa de longe; a Garra investe de meia distância.
- `Data/Golpes.csv` ganhou a coluna `IaPeso` (chance de a IA escolher o golpe de perto); `Data/Lutadores.csv` já
  tinha as colunas `Ia*`. Os dois são lidos na hora do Play: ajustar e dar Play de novo.
- `APDSInimigo`: personagem com o mesmo `UPDSComponenteCombate` do jogador. `IdDoLutador` escolhe a linha da tabela
  (vida, armadura, velocidade, IA). `EscalaDaVelocidade` para domar a velocidade convertida do 2D, `bIaLigada` e
  `bMostrarDecisao` para ensaiar. O cerco chega pelos lados da tela (`EixoDoCerco`, X do mundo com a câmera atual).
- `UPDSSubsistemaLuta`: as fichas de ataque do mapa (2) e a tabela de lutadores.
- Módulo novo no `Build.cs`: `AIModule`. Compilar com o editor fechado.

## Regras
- A tabela manda: agressividade, pausa, alcance e pesos se ajustam no CSV, não no Blueprint. Anotar no diário cada
  valor mudado (antes e depois); a mudança no CSV vai num commit separado.
- Animações só grátis (Mixamo), linha em `docs/licencas.csv`. Assets só no repositório de arte.
- O Sombra é nosso: capuz escuro, faixa roxa, sem máscara nem símbolo de outro jogo.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. `BP_Sombra` (filho de `APDSInimigo`): malha (Manny ou um MetaHuman de capuz), ABP com locomoção, `Montagens`
   `soco1` e `chute`, `MontagemAtingido`, `MontagemBloqueio`.
3. Em `L_Treino`, 3 `BP_Sombra` em volta do Long, `bMostrarDecisao` ligado. Jogar e conferir:
   - nunca mais de 2 batem ao mesmo tempo; o terceiro espera encarando;
   - eles chegam pelos dois lados, não em fila;
   - errar o tempo leva soco; defender de frente segura (20%);
   - o Sombra às vezes defende o primeiro soco; o golpe pelas costas passa;
   - o Sopro derruba e o Sombra caído não pensa até levantar;
   - o Long morrendo faz os Sombras pararem (por ora não há tela de derrota).
4. Ajustar `EscalaDaVelocidade` até o andar do Sombra combinar com a animação (o 2D convertido dá 438 cm/s).
   Se a velocidade certa for fixa, mudar a coluna `Velocidade` da tabela e voltar a escala para 1.
5. Ajustar `IaAgressividade`, `IaPausaMin/Max` e `IaPeso` até a luta ser tensa e justa no Normal.
6. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-05/sombra-luta-de-volta.mp4`.

## Notas da revisão (15/12/2026)
- A defesa é sorteada uma vez por golpe do Long, com a chance do protótipo (IaDefende 0,15 por quadro dá uns 39%
  por golpe); antes, sorteada a cada quadro, ela subia com o fps. Defendendo, o Sombra vira no passo normal (dá
  para contorná-lo e bater pelas costas); caído, tonto ou preso, ele não gira nem levanta a guarda.
- Para anotar no diário, sem mexer agora (decisão de desenho, com o PC-10): as fichas de ataque são 2 no total, não
  por monge; o inimigo só troca de alvo quando o dele sai da luta; o cerco não usa o lado sorteado (`LadoDoCerco`)
  e conta nas vagas quem está caído; o inimigo não tem limite de arena. Se algo disso aparecer jogando (fila, dois
  Sombras trocando de vaga e tremendo, um Sombra fora da arena), escrever o que se viu.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam, jogando; 60 fps com 3 Sombras e o Sopro.
- Vídeo, linhas em `docs/licencas.csv` e diário com os valores ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- Chefe que some e reaparece atrás (`Teleporta`) e o Feiticeiro que invoca: cartão dos chefes.
- Desvio de obstáculos (NavMesh): hoje o inimigo anda reto até o ponto; arena aberta basta para o PC-05.

## Diário
### 24/12/2026: três Sombras no pátio (o Claude no PC, sem o Felipe)
- Passo 1: compila sem erro na 5.8.4 (junto com a ponte da árvore de habilidades).
- `Tools/montar-pc05.py`: `M_Sombra` (pano quase preto, contorno roxo), `AM_Bloqueio`, `BP_Sombra` e `L_PatioSombras`
  (cópia do pátio do PC-02 com três Sombras). O corpo é o Manny, provisório: falta o capuz e a faixa. O `L_Treino`
  ficou como estava, porque o teste do PC-03 usa os bonecos dele.
- Passo 3: `Tools/testar-pc05-no-play.py`, jogado por script, 0 falhas:
  - no máximo 2 fichas e 2 batendo ao mesmo tempo, os três revezam, chegam pelos dois lados, quem espera encara;
  - o soco tira 6 e o chute 9; defender de frente deixa passar 1 de 6;
  - a Sombra defendeu 15 de 40 socos (37,5%; a regra dá 39%); pelas costas de quem defende passa inteiro (5);
  - o Sopro tira 22 e derruba; caída, ela não gira nem ataca; com o Long morto, param.
- O teste do PC-03 foi repetido (o `BP_Long` ganhou a montagem de bloqueio): 0 falhas. Núcleo: 5652, 0 falhas.
- Medidas: 8,7 a 9,1 ms por quadro na luta, 1% pior 12,9 a 14,0 ms (o alvo é 16,7), 1920×1080, sem o Sopro na tela.
  Parado, o Long leva 15 golpes em 14 s; o primeiro chega em 0,7 s. A Sombra anda a 438 cm/s.
- Nenhum valor das tabelas mudou.
- Vídeo: `docs/img/pc-05/sombra-luta-de-volta.mp4` (41 s), com o Long jogado por um robô (`Tools/gravar-pc05.py`) que
  só usa os botões do controle. A cada queda entra outra Sombra. O Long vence com 42 de vida.
- Visto jogando: sem limite, a luta subia a varanda e se enroscava atrás dos postes. O mapa ganhou duas paredes
  invisíveis (fundo e frente). Dentro da arena, sem desvio de obstáculos, uma Sombra ainda pode parar atrás do braseiro.
- O golpe do Long sai para onde o corpo está virado: quem só toca no analógico soca para o lado errado. Ver, com o
  Felipe no controle, se o golpe deve virar sozinho para o inimigo mais perto.
- Na diversão e no visual: agora há perigo pelas costas, e o vulto escuro contra o fogo já parece o jogo.
- O Sopro na luta e o quadro com ele foram vistos e medidos no PC-04 (6,6 ms por quadro com 3 Sopros no ar).
- **Aprovado pelo Felipe em 24/12/2026, pelo vídeo.** Ele ainda não jogou: ver, com o controle na mão, se a luta está
  tensa e justa (passo 5), se o andar combina com a velocidade (passo 4) e se o golpe deve virar para o inimigo.
- Fica para depois, sem segurar o cartão: o corpo da Sombra com capuz e faixa, no lugar do Manny.

FECHADO

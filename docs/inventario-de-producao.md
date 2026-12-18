# Inventário de produção: o que o jogo inteiro pede de arte, animação e som

Levantado das tabelas de `Data/` e da bíblia em 11/12/2026, para o Felipe decidir a fonte de animação e o orçamento
de arte, hoje o maior pedaço que falta. As contagens vêm das tabelas; as de animação são **estimativas** (a lista
fina por personagem está em `docs/animacoes.md`, que hoje cobre só a fatia vertical). Nada aqui tem preço: preço se
cota em reais quando o Felipe pedir, e nada é pago sem ele aprovar item e preço.

## 1. Personagens (malhas, materiais, roupas)

| O quê | Quantos | Observação |
|---|---|---|
| Monges jogáveis (Long, Shen) | 2 | MetaHuman; cada um com 7 trajes (`Data/Trajes.csv`: 14 no total, a maioria troca de cor e tecido) |
| Inimigos comuns humanos (Sombra, Garra, Bruto, Arqueiro, Guarda da Torre) | 5 | Dá para partir de uma base humana e variar roupa, armadura e arma |
| Inimigos que não são humanos (Lobo-Raiz, Alma Presa) | 2 | Lobo com raízes e musgo; alma de fumaça azul (mais efeito do que malha) |
| Variações de elite (`Data/Elites.csv`) | 4 | Troca de material e brilho, não malha nova |
| Chefes (Mestre Sombra, Grão-Presa, Gigante da Cisterna, Feiticeiro) | 4 | Grão-Presa é fera de armadura; o Gigante é enorme; o Feiticeiro se transforma (2 formas) |
| Personagens das cenas (Mestre Wu, as almas dos mestres) | 2 | Só nas cenas (`Data/QuemFala.csv`); o Kuro é o próprio Mestre Sombra (o mesmo modelo, de máscara e sem) |
| Corpo desmembrável | todos os que sangram | Cada personagem precisa das partes que caem (cabeça, braços, pernas) e dos tocos |

## 2. Animação (estimativa)

| Grupo | Clipes, perto de | De onde dá para tirar |
|---|---|---|
| Locomoção dos monges e dos humanos | 10 por esqueleto | Game Animation Sample (grátis) |
| Golpes dos monges (`Data/Golpes.csv`: 9 de Long, 9 de Shen; mais 4 poderes, `GolpesDosPoderes.csv`) | 22 | Mixamo para testar; os de destaque, captura por vídeo ou pacote pago |
| Defesa, esquiva, pulo, agarrão, arremessos, provocação | 20 por monge | Mixamo e pacotes; o agarrão é em par (precisa casar os dois corpos) |
| Reações (atingido, lançado, no ar, queda, no chão, levantar, tonto, morte, quique) | 15 por esqueleto | Mixamo serve bem para reação |
| Finalizações (`Data/Finalizacoes.csv`) | 8, em par (16 clipes) | As mais difíceis: dois corpos, corte com parte saindo na hora certa. Captura ou à mão |
| Inimigos comuns (2 golpes cada, mais reações) | ~15 por tipo humano; o lobo à parte | Mixamo para os humanos; o lobo pede pacote de quadrúpede |
| Chefes (golpes da tabela, os da fase de fúria, `GolpesDosChefes.csv`, teleporte, grito) | ~20 por chefe | Pacotes ou captura; o Gigante e a Grão-Presa não são humanos |
| Cenas finais dos chefes (`Data/GolpesFinais.csv`) | 4 sequências | Cinemática com os monges; captura |
| Cenas da história (`Data/Cenas.csv`) | 18 cenas | Cinemática; rosto animado (MetaHuman Animator com um celular) |

Ao todo, algo entre **300 e 400 clipes**, dos quais uns 80 a 100 (finalizações, golpes de destaque, cenas) são os
que fazem o jogo "parecer filme" e não saem bem do Mixamo.

## 3. Cenários

| Fase | Armadilhas e objetos do cenário que precisam de arte |
|---|---|
| Sala de Treino | bonecos de treino |
| Pátio do Templo | braseiro, sino, estacas de bambu, escadaria, vasos, lanternas do festival |
| Bambuzal da Névoa | raízes que prendem, troncos rolando, abismo |
| Cisterna dos Selos | espetos, correntes penduradas |
| Torre do Feiticeiro | beirada, raio da tempestade, vitral, círculo do ritual |
| Sobrevivência | uma arena (pode reaproveitar o Pátio) |

São 13 armadilhas (`Data/Armadilhas.csv`), 6 armas que caem no chão (`Data/Armas.csv`), 8 relíquias escondidas e os
itens. Pacotes de cenário asiático da Fab e o Quixel (Megascans) cobrem boa parte; os objetos pequenos podem sair de
geração 3D por IA (Meshy, já conectado), marcados `gerado_por_ia` na `docs/licencas.csv`.

## 4. Efeitos (Niagara)

Sangue (jato, poça, mancha, toco que jorra), lascas de pedra, fumaça de sombra, fogo do Sopro do Dragão e dos
poderes, queima, raio, teleporte, a fumaça da fuga, o ritual, os clarões. Todos leem a escala do perfil portátil
(PC-78). A Epic e a Fab têm efeitos grátis que servem de base.

## 5. Som, música e voz

| O quê | Quantos | Observação |
|---|---|---|
| Falas das cenas (`Data/Falas.csv`) | 52 | Long 18, Shen 14, Mestre Wu 8, Kuro 8, almas 3, Feiticeiro 1; dublagem em português, depois inglês |
| Sons de golpe, corte, osso, queda, armas | ~60 | Bibliotecas grátis com licença comercial e gravação própria |
| Sons de cenário com legenda (`Data/LegendasDeSom.csv`) | 14 | Sino, trovão, fogo, madeira, tronco, vidro, ritual... |
| Música | ~8 faixas | Menu, uma por fase, chefe, vitória |

## 6. O que o Felipe decide

1. **A fonte de animação.** Três caminhos:
   - **Grátis:** Game Animation Sample, Mixamo e os pacotes grátis da Fab. Dá para fazer o jogo inteiro, mas as
     finalizações e as cenas ficam abaixo do "parece filme".
   - **Misto (recomendado):** o grátis para locomoção, reações e inimigos; captura por vídeo com IA (Move.ai,
     Rokoko Vision ou QuickMagic) com alguém que saiba lutar, para os 80 a 100 clipes de destaque. É o PC-22
     (comparar as fontes lado a lado) que prova se basta.
   - **Profissional:** pacotes pagos de artes marciais e, para as cenas, um estúdio de captura.
2. **O orçamento de arte**, item por item: com a escolha acima, cotamos em reais.
3. **Vozes:** dublagem própria (amigos, o próprio Felipe), dubladores contratados ou voz sintética (marcada
   `gerado_por_ia`, e a Steam pede a declaração).

Até ele decidir, vale o padrão de sempre: nada pago, e o grátis primeiro.

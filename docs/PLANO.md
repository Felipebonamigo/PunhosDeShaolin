# Punhos de Shaolin — plano da versão fotorrealista

Estado: **pré-produção começou em 08/12/2026**. Decidido pelo Felipe: Unreal Engine 5.8, PC e consoles (09/12/2026), repositório público
(por isso a arte fica fora dele: `docs/arte-fora-do-git.md`). O dia a dia está em `docs/estado-atual.md`.
Como seguir daqui até o jogo pronto (etapas, portões e decisões) está em `docs/plano-de-producao.md`, proposta de
13/12/2026 para o Felipe aprovar.

## 1. O que queremos

Um beat-em-up em 3D, cooperativo local para até 4 jogadores na mesma tela, com visual fotorrealista, muito efeito e violência forte (bastante sangue e desmembramento, com opção de desligar). Na sensação de jogo, a referência é o gênero de *Shaolin Monks*:
- câmera cinematográfica que acompanha a luta;
- golpes em qualquer direção, com o direcional ou o analógico direito;
- inimigos lançados para o alto e combos no ar;
- poderes de chi espetaculares;
- finalizações e armadilhas do cenário;
- uma história contada em cinemáticas entre as fases.

Personagens, nomes, história e golpes **são nossos**. Reaproveitamos o que já criamos: Long, Shen, os inimigos, os chefes e as fases. Não usamos personagens, nomes, golpes característicos nem o universo de Mortal Kombat. Os poderes seguem o mesmo *tipo*: projétil de fogo, bastão giratório, voadora, teleporte, invocação. Mas têm forma, nome e efeito próprios.

## 2. O que já existe e vamos aproveitar

O jogo web (`web/index.html` + `web/js/`) passa a ser **protótipo e referência de design**:

| Já existe | Vira na versão nova |
|---|---|
| `motor.js`: tabela de golpes (início, ativo, alcance, lançamento, recuo, chi) | Tabelas de dados (DataTables) com os mesmos campos |
| 2 heróis: **Long** (punhos, Sopro do Dragão) e **Shen** (bastão, Tempestade do Bastão) | Os dois protagonistas |
| Inimigos: Sombra, Garra, Bruto, Arqueiro | Tropas básicas |
| Chefes: Mestre Sombra, Grão-Presa, Gigante da Cisterna, Feiticeiro | Chefes das fases |
| Fases: Pátio do Templo, Bambuzal da Névoa, Cisterna dos Selos, Torre do Feiticeiro | Os quatro primeiros capítulos |
| Ondas que travam a câmera, "SIGA →", chi, agarrão, finalização | Mesmo ritmo de jogo |
| Acaso semeado e conferidor no Node | Testes automáticos de combate no motor |

## 3. Tecnologia proposta: Unreal Engine 5

Fotorrealismo de verdade não cabe em Canvas 2D e fica limitado no navegador. A recomendação é **Unreal Engine 5**, na mesma versão e com o mesmo fluxo de trabalho do Detonauto: nuvem para código e documentos, PC para compilar, rodar e capturar.

- **Gráficos:** Lumen (luz global), Nanite (geometria densa), Virtual Shadow Maps, pós-processamento cinematográfico.
- **Personagens:** MetaHuman, com corpo, rosto e cabelo realistas, e roupas de monge feitas sob medida.
- **Animação:** este é o ponto mais crítico, porque luta fotorrealista com animação ruim fica pior do que desenho. Três opções, que podem se combinar:
  1. pacotes de captura de movimento de artes marciais da loja Fab (pagos, os de melhor qualidade);
  2. captura por vídeo com IA (Move.ai, Rokoko Vision) gravando gente de verdade;
  3. o Game Animation Sample gratuito da Epic para locomoção, com motion matching.
- **Rosto nas cinemáticas:** MetaHuman Animator, gravado com iPhone.
- **Cenários:** Megascans (gratuitos na Unreal), Fab, peças geradas no Meshy e modelos do Sketchfab.
- **Efeitos:** Niagara para fogo, chi, poeira, sangue e destroços.
- **Som:** MetaSounds, bibliotecas livres e vozes, com IA ou atores.
- **Código:** C++ para combate e IA, Blueprint para montagem de fases e telas, Sequencer para cinemáticas.
- **Plataformas:** PC/Steam, com controle e teclado, PlayStation 5, Xbox Series X|S e Nintendo Switch 2
  (decisão do Felipe, 09/12/2026). Ver `docs/consoles.md`.

## 4. História (rascunho para discutir)

**Premissa.** O Templo da Montanha guarda o Selo das Almas, que mantém fechada a Cisterna onde o Feiticeiro foi aprisionado séculos atrás. Numa noite de festival, o Mestre Sombra, um ex-discípulo expulso do templo, invade o pátio com seu clã e rouba três das quatro pedras do Selo. Long (impulsivo, punhos e fogo) e Shen (calmo, bastão e terra) são os únicos discípulos de pé.

1. **Pátio do Templo:** o ataque. Tutorial integrado à invasão. O mestre dos dois cai protegendo a última pedra. Chefe: **Mestre Sombra**, que foge numa bomba de fumaça.
2. **Bambuzal da Névoa:** a trilha do clã até o vale. A floresta foi corrompida pela energia da Cisterna. Chefe: **Grão-Presa**, uma fera de armadura. Revelação: o Mestre Sombra só obedece ao Feiticeiro.
3. **Cisterna dos Selos:** a descida. Almas presas ensinam o terceiro poder de cada herói (um por capítulo, bíblia seção 4). Chefe: **o Gigante da Cisterna**, o guardião. Os heróis descobrem que o mestre deles fez parte do aprisionamento, e o porquê.
4. **Torre do Feiticeiro:** o ritual de libertação. Luta final em duas etapas. O Mestre Sombra muda de lado ou cai, conforme o desempenho no jogo (dois finais).

Assunto da história: disciplina contra raiva. Long precisa aprender o controle que Shen tem, e Shen precisa da coragem de Long. Isso também aparece na mecânica: o **Golpe Conjunto** só sai quando os dois jogadores enchem o chi juntos.

## 5. Combate

- Soco, chute, agarrão, defesa, esquiva e pulo. Ataque na direção do analógico direito, para cercos de 360°.
- **Lançamento e combos no ar**, quique na parede e no chão.
- **Chi** enche ao acertar. Cada herói tem 3 poderes, liberados ao longo da história:
  - **Long:** Sopro do Dragão (bola de fogo), Garra Flamejante (avanço em chamas), Coluna de Brasa (gancho que lança em espiral de fogo).
  - **Shen:** Tempestade do Bastão (giro), Racha-Montanha (onda de choque no chão), Bastão Eco (arremesso que volta).
- **Golpe Conjunto** no cooperativo e **Fúria** com o chi cheio.
- **Finalizações** curtas e brutais, com câmera lenta, e **armadilhas do cenário**: estacas, braseiros, abismo, sinos.
- Golpes guardados em tabelas de dados, ajustados sem recompilar, e testados automaticamente como no conferidor atual.
- Progressão: pontos de experiência compram melhorias entre as fases (vida, chi, Fúria, força); os golpes novos
  chegam com os capítulos (bíblia, seção 3).

## 6. Etapas

Cada etapa termina com uma versão jogável no PC e um critério claro de pronto.

| Etapa | Entrega | Critério de pronto |
|---|---|---|
| **0. Pré-produção** | Bíblia do jogo, roteiro, referências visuais, lista de animações, escolha das fontes de animação, prova técnica de um MetaHuman lutando | Você aprova visual, história e orçamento |
| **1. Fatia vertical** | Long em um trecho do Pátio, fotorrealista, com 3 tipos de inimigo, combate completo, 1 poder, 1 finalização e o Mestre Sombra | Jogar 5 minutos e "parecer jogo de verdade", a 60 fps no seu PC. **Ponto de decisão: seguir, ajustar ou mudar o rumo** |
| **2. Dupla** | Shen, cooperativo local (tela única), Golpe Conjunto | Dois jogadores terminam o Pátio juntos |
| **3. Capítulos** | Floresta, Cisterna e Torre: primeiro em blocos cinzas (ritmo), depois com arte | As 4 fases jogáveis do começo ao fim |
| **4. História** | Cinemáticas com rosto animado, vozes, dois finais | A campanha inteira com história |
| **5. Acabamento** | Menus, opções, conquistas e troféus, salvamento, desempenho, página na Steam, certificação dos consoles | Versão de teste fechada |

A etapa 1 é a mais importante: ela prova se o fotorrealismo e a animação ficam bons **antes** de construirmos o jogo inteiro.

## 7. Como trabalhamos

- **Nuvem:** código C++, tabelas de golpes, roteiro, documentos, testes de lógica.
- **PC:** abrir o editor, compilar, montar cenários, rodar, gravar vídeos e capturas para você aprovar.
- Cada pedido ao PC vira um cartão com objetivo e critério, como no Detonauto.
- O jogo web fica guardado em `web/` como referência.

## 8. Riscos

| Risco | Como tratar |
|---|---|
| Animação de luta fraca estraga o realismo | Decidir a fonte de animação na etapa 0 e provar na etapa 1 antes de seguir |
| Escopo grande demais | Fechar a fatia vertical primeiro; as 4 fases só depois |
| **Repositório público com assets licenciados** | A licença da Fab, da Epic e de outras lojas proíbe redistribuir os arquivos. O repositório fica público (decisão do Felipe) e a arte fica fora dele (`docs/arte-fora-do-git.md`) |
| Tamanho do repositório (GBs de arte) | Git LFS ou arte fora do Git, como no Detonauto |
| Desempenho com Lumen e muitos inimigos | Orçamento de quadro desde a etapa 1, com no máximo 8 inimigos em tela |

## 9. Decisões

Tomadas em 08/12/2026: Unreal Engine 5.8; só PC (mudou em 09/12/2026: PC, PlayStation 5, Xbox Series X|S e Nintendo Switch 2); repositório de código público; arte num repositório privado
(`PunhosDeShaolin-Arte`).

Pendentes, com o padrão adotado até o Felipe decidir:
1. Orçamento para animação, pacotes e captura: zero até ele aprovar item e preço.

Decidida em 24/12/2026: cooperativo só local, sem online próprio; no PC, a internet fica para o Remote Play Together da
Steam (a confirmar quando houver página). O código fica preparado para um online futuro (`docs/online-depois.md`).

Decididas em 08/12/2026, depois: até 4 jogadores na mesma tela; violência forte, com bastante sangue e
desmembramento, desligável no menu; muito realismo visual e muito efeito.

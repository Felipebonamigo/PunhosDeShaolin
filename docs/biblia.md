# Bíblia do jogo

Versão 1, 08/12/2026. Proposta para o Felipe aprovar; o que mudar entra aqui primeiro.

## 1. Em uma frase

Dois monges guerreiros, e outros três que se juntam a eles, sozinhos ou em até quatro, atravessam num caminho só um
templo invadido, uma floresta corrompida, uma vila congelada, um desfiladeiro, uma fundição, um poço de almas, uma
lembrança e a torre de um feiticeiro, num beat-em-up de câmera cinematográfica, com combos no ar, poderes de chi e
finalizações, num visual fotorrealista.

## 2. Os pilares

1. **O golpe tem peso.** Congelamento de acerto, tremor, som, poeira, o corpo reage. Cada acerto se sente.
2. **Cerco justo.** Os inimigos te cercam de todos os lados, mas só dois atacam por vez (fichas de ataque), e
   você bate em qualquer direção.
3. **Estilo é recompensa.** Lançar, emendar no ar, usar o cenário e finalizar dá mais pontos e mais chi do que
   apertar soco.
4. **Juntos é melhor.** No cooperativo (até 4 na mesma tela), quem está de chi cheio junto solta o Golpe Conjunto.
   O monge que cai sem vidas é levantado pelo companheiro que segura B ao lado dele (2,5 s, volta com 40%), e o
   chefe cresce com o grupo (1× a 2,5× a vida). Regras em `Nucleo/PDSJuntos.*`.
5. **Parece real.** Luz, pele, pano, pedra e fogo com cara de filme. Animação de luta de gente de verdade.

## 3. Câmera e controle

- **Câmera:** cinematográfica e guiada pela fase (trilhos por trecho), como nos beat-em-ups 3D do gênero: o
  jogador não gira a câmera. Nas arenas ela se afasta para mostrar o cerco. Com até 4 jogadores, enquadra todos e se
  afasta quando o grupo se espalha; ninguém sai da tela. Os trechos são caixas no mapa que mudam a distância, a
  inclinação e o lado enquanto o grupo passa; na arena trancada, a câmera recua, olha mais de cima e enquadra os
  inimigos do cerco, e nenhum trecho a aproxima. O olhar sobe e desce com o chão do grupo (escada, rampa). O monge
  caído sem vidas fica no quadro até ser levantado. Em tela mais larga que 16:9, o campo abre e a altura vista fica a
  mesma (`Nucleo/PDSCamera.*`).
- **De dois a quatro jogadores** (pedido do Felipe, 27/12/2026: "ache a melhor tela"). A câmera fica de três quartos, virada 35 graus para
  onde o caminho vai e olhando 26 graus para baixo. O ângulo não muda quando o grupo se abre: só a distância, de 8,5 m até o mínimo em que
  os quatro cabem de corpo inteiro. Ela recua depressa e chega perto devagar. O caminho sobe pela imagem até o lugar seguinte, e quem está
  na frente não tapa quem está atrás. Na arena trancada ela vai para o lado. O recuo que um trecho do mapa pede é um mínimo, e não uma soma.
- **Um jogador só:** andando sem luta, ela chega a 6,5 m, baixa, quase por trás do monge. Na luta solta abre um pouco; na arena trancada é a
  de cima. Depois da luta espera 1,5 s antes de chegar perto de novo. Quando entra o segundo, passa para a de três quartos.
- **Controle (padrão Xbox):**

| Botão | Ação |
|---|---|
| Analógico esquerdo | Andar; empurrar até o fim corre |
| Analógico direito | Atacar na direção apontada (golpe direcional) |
| X | Soco (sequência de 3) |
| Y | Chute |
| A | Pulo; no ar, X ou Y é golpe aéreo |
| B | Agarrar; perto de inimigo tonto, finaliza (parado, para frente ou para trás: três finalizações; especial com 50 de chi perto do tonto: a de chi) |
| RB | Defender; com direção, esquiva |
| RT | Poder de chi: parado, para a frente ou para trás escolhe qual dos 3 (trancado sai o primeiro; "trás" é em relação a onde o monge olhava antes de virar, por 0,4 s; o "trás" sai para esse olhar, no inimigo da frente, e o "frente" sai para a mira) |
| LT + RT | Fúria (chi cheio): 8 s com dano 1,5×, mais rapidez e sem ser interrompido; o chi não enche nela |
| Os dois jogadores, RT juntos | Golpe Conjunto |
| Direcional para baixo | Provocar (teclado: T) |

Teclado e mouse também funcionam, mas o jogo é pensado para controle.

## 4. Combate

Regras já portadas do protótipo e testadas em `Source/PunhosDeShaolin/Nucleo/PDSRegras.*`:

- **Fases do golpe:** preparo, ativo, recuperação (tabela `Data/Golpes.csv`).
- **Sequência:** o próximo soco só entra na recuperação de um golpe que **acertou**.
- **Cancelar em especial:** golpe que acertou pode virar poder de chi, se houver chi.
- **Defesa:** segura só pela frente; leva 20% do dano, nunca zero, e enche a postura (seção 49). No instante do golpe,
  apara (seção 47).
- **Reações:** atingido, lançado, malabarismo (no ar, quica de novo), derrubado, aguentou (armadura), morto.
- **Combo:** janela de 1,6 s; a cada 5 acertos o multiplicador de pontos sobe 0,5.
- **Nota de estilo:** Noviço, Discípulo, Monge, Mestre, Dragão. Sobe variando (repetir rende cada vez menos), cai
  parado e ao apanhar (um golpe derruba uma nota, nunca duas; defender não derruba); a nota alta junta pontos pagos
  no fim da fase (`Nucleo/PDSEstilo.*`).
- **Chi:** +4 por acerto de punho ou arma, até 100; projétil e arremesso não enchem.
- **Finalização:** ao levantar com até 22% da vida (chefe: 10%), o inimigo fica tonto por 3 s.
- **Finalização no cenário:** com o tonto a até 3,3 m das estacas, do braseiro, do sino, das raízes ou dos espetos, agarrar (parado ou para a
  frente) o joga ali, com uma finalização própria do lugar (`Data/Finalizacoes.csv`, coluna `Lugar`). Não vale em chefe.
- **Fichas de ataque:** no máximo 2 inimigos atacando ao mesmo tempo.
- **Dificuldade:** muda só a vida e o dano dos inimigos (fácil 0,7/0,65, normal 1/1, difícil 1,3/1,4).

Novidades da versão 3D, ainda a desenhar em detalhe:

- **Golpe direcional** com o analógico direito, para cercos de 360°: um peteleco gira o monge e soca, mirando o
  inimigo no cone de 50° para cada lado (`Nucleo/PDSEsquiva.*`).
- **Esquiva** com quadros de invulnerabilidade: RB com direção, 0,4 s e 380 cm, invulnerável no meio. Escapar de um
  golpe no meio é a esquiva perfeita: câmera lenta curta, 15 de chi e o próximo golpe com 1,5× de dano.
- **Arremesso no cenário:** jogar o inimigo em estacas, braseiros, abismos e sinos. Cada fase tem as suas
  armadilhas.
- **Golpe Conjunto** (dois jogadores com o chi cheio) e **Fúria** (um jogador, chi cheio).
- **Progressão:** os pontos feitos numa fase viram experiência do grupo (1 a cada 10 pontos). Entre as fases, no
  santuário, ela compra melhorias por monge (`Data/Melhorias.csv`): mais vida, mais chi por acerto, Fúria mais longa
  e mais força. Os golpes novos chegam pelo capítulo (`Data/Poderes.csv`). Regras em `Nucleo/PDSCaminho.*`.
- **Árvore de habilidades:** em cada santuário, cada jogador escolhe de graça uma de duas habilidades do seu monge
  (`docs/arvore-de-habilidades.md`, `Data/Habilidades.csv`). Regras em `Nucleo/PDSHabilidades.*`.

## 5. Os heróis

### Long, o Dragão do Templo
Discípulo impulsivo, luta com punhos e pés, rápido. Vida 100. Elemento: fogo.

| Poder | Como é | Chi | Quando libera |
|---|---|---|---|
| Sopro do Dragão | Projétil de fogo em linha reta, derruba | 30 | Capítulo 1 |
| Garra Flamejante | Avanço curto com os punhos em chamas, atravessa o grupo | 35 | Capítulo 2 |
| Coluna de Brasa | Gancho em espiral de fogo que lança o inimigo alto, para malabarismo | 40 | Capítulo 3 |

### Shen, o Bastão da Montanha
Discípulo calmo, luta com bastão, alcance maior e mais lento. Vida 120. Elemento: terra.

| Poder | Como é | Chi | Quando libera |
|---|---|---|---|
| Tempestade do Bastão | Giro com o bastão, acerta dos dois lados, derruba no fim | 35 | Capítulo 1 |
| Racha-Montanha | Golpe no chão que solta uma onda de pedra em frente | 35 | Capítulo 2 |
| Bastão Eco | Arremessa o bastão, que volta acertando na ida e na volta | 40 | Capítulo 3 |

### Lian, Yun e Jin (aprovados em 26/12/2026, por fazer)
| Monge | Elemento | Como luta | Papel no grupo | Entra |
|---|---|---|---|---|
| Lian | Água e gelo | Mangas compridas de seda molhada, que chicoteiam e endurecem em lâmina de gelo | Alcance, freia o inimigo, cura um pouco | Fim da Vila |
| Yun | Ar | Pernas e giros, com uma faixa de bandeiras de oração na cintura | Combo no ar | Fim do Desfiladeiro |
| Jin | Metal e som | Dois pratos de bronze e o peso do corpo | Quebra guarda, atordoa | Fim da Fundição |

Liberados, servem em qualquer fase; com 4 jogadores, continua valendo repetir monge. Kuro (sombra) é o sexto, segredo do Final da
Disciplina. Poderes, árvore e originalidade de cada um em `docs/historia-longa.md`, seções 1, 6 e 7.

### Golpe Conjunto: Dragão e Montanha
Shen ergue uma coluna de pedra e Long a incendeia; a explosão acerta a tela toda. Só no cooperativo (a exceção é a
proteção do Feiticeiro, seção 7, que no jogo solo o solta sozinho).

## 6. Inimigos

| Inimigo | Papel | Vida | Particularidade |
|---|---|---|---|
| Sombra | Tropa do clã, encapuzada | 30 | Básico, defende às vezes |
| Garra | Assassino com lâminas nos punhos | 55 | Investida de média distância |
| Bruto | Brutamontes de armadura | 130 | Armadura: golpe leve não interrompe; pancada no chão |
| Arqueiro | Fica longe e atira | 35 | Mantém distância |
| Lobo-Raiz | Lobo do Bambuzal da Névoa tomado por raízes e musgo (fase 2) | 40 | Rápido, em bando; mordida e salto de meia distância |
| Alma Presa | Alma azul da Cisterna, presa com os mestres (fase 3) | 35 | Corpo de fumaça; some depois de 2 golpes e volta atrás; lamento de longe |
| Guarda da Torre | Guarda de lança do Feiticeiro (fase 4) | 70 | Alcance longo, defende muito, estocada e varrida dos dois lados |

## 7. Chefes

| Chefe | Fase | Vida | Como luta |
|---|---|---|---|
| Mestre Sombra | Pátio do Templo | 320 | Rápido, teleporta, arremessa estrelas; foge no fim |
| Grão-Presa | Bambuzal da Névoa | 450 | Fera de armadura com lâminas; investidas e pancada no chão |
| O Gigante da Cisterna | Cisterna dos Selos | 560 | Enorme e lento; pancadas que tremem a arena |
| O Feiticeiro | Torre do Feiticeiro | 640 | Teleporta, invoca, chama das almas e caveiras de fogo; luta final em 2 etapas |

**Chefes novos** (aprovados em 26/12/2026, por fazer): a Barqueira (Vila), a Senhora das Pipas (Desfiladeiro), o Fundidor (Fundição), o
Jovem Wu (Templo do Avesso) e Kuro sem máscara (Torre, antes do Feiticeiro). As lutas estão em `docs/historia-longa.md`, seção 4.

Cada chefe ganha na versão 3D uma **fase de arena** com mudança de padrão aos 50% de vida: grita (joga longe quem
está perto), fica mais rápido e ganha golpes novos (`Data/Chefes.csv` e `Data/GolpesDosChefes.csv`). Cada luta acaba
como a história manda:

| Chefe | Na fúria | Fim |
|---|---|---|
| Mestre Sombra | Rasteira, mais estrelas | Foge numa bomba de fumaça com as pedras (não é finalizado) |
| Grão-Presa | Salto com pancada, retalho de lâminas, investidas | Morre; fica tonta com 10% e pode ser finalizada |
| O Gigante da Cisterna | Pisada que derruba em volta, pedras arremessadas | Corpo de pedra (lascas, não sangra, não perde parte); se rende e abre o caminho |
| O Feiticeiro | Raio | Etapa 1 com corpo de sombra; transforma-se no liberto (vida cheia, corpo de carne), que aos 15% ergue a proteção que só o Golpe Conjunto quebra |

**Golpe final:** cada luta de chefe fecha com uma cena curta de botões no tempo (Atrás da Fumaça, Quebra-Couraça,
Acalmar o Guardião, O Último Sopro): o botão acende sobre o monge 0,5 s antes da marca e vale de 0,3 s antes a 0,3 s
depois dela (0,35 s no Acalmar o Guardião). Errar não trava a história; acertar dá pontos, estilo e a cena inteira. No
cooperativo, quem erra perde a vez naquele passo e o colega ainda pode acertar; no Feiticeiro os passos alternam entre
os monges. Regras em `Nucleo/PDSGolpeFinal.*`, números em `Data/GolpesFinais.csv`.

**Golpe Conjunto:** dois monges de chi cheio apertam o poder com até 0,4 s de diferença, a até 9 m um do outro. Quando
a proteção do Feiticeiro sobe, o chi de todos enche (e volta a encher a cada 3 s enquanto ela está de pé, para quem
gastou o chi ou voltou à luta); no jogo solo, o Conjunto sai sozinho contra ela e o outro monge entra para o golpe
final.

## 8. Fases

**Um caminho só** (aprovado em 26/12/2026): do pátio ao alto da torre, sem tela de carregamento. Entre dois lugares há uma passagem de 20 a
40 s, onde o lugar seguinte carrega e fica o santuário; cada lugar tem um puzzle de até um minuto, que um jogador sozinho resolve e que se
abre sozinho aos 90 s. As oito fases da história: Pátio, Bambuzal, Vila do Rio Parado, Desfiladeiro das Mil Bandeiras, Fundição dos Sinos,
Cisterna, Templo do Avesso e Torre. O detalhe está em `docs/historia-longa.md`, seções 3 e 9.

As quatro que já existem no jogo, com o número que têm hoje (a Cisterna passa a 6 e a Torre a 8 quando a Vila entrar, no PC-103):

| Capítulo | Fase | Lugar e luz | Armadilhas |
|---|---|---|---|
| 1 | Pátio do Templo | Templo de pedra na montanha, noite de festival, lanternas e fogo | Braseiros, sino, escadaria |
| 2 | Bambuzal da Névoa | Bambuzal e floresta antiga, névoa, luz verde da corrupção | Estacas de bambu, raízes que prendem, troncos rolando |
| 3 | Cisterna dos Selos | Caverna funda, ossos, almas azuis como única luz | Abismo, espetos, correntes |
| 4 | Torre do Feiticeiro | Torre no topo da montanha, tempestade, raios | Beirada, raio da tempestade, vitrais, o círculo do ritual |

As ondas de cada fase estão em `Data/Ondas.csv`. Cada uma dispara quando o grupo passa a distância dela no eixo da
fase (coluna `Distancia`, contada pelo diretor da fase): não há volume de gatilho no mapa. A planta de cada fase
(arenas, quem vem, armadilhas, relíquias e armas), gerada das tabelas, está em `docs/plantas-das-fases.md`.

As armadilhas estão em `Data/Armadilhas.csv` (regras em `Nucleo/PDSArmadilha.*`; a coluna `Fases` diz onde cada uma
vai). Inimigo comum arremessado ou lançado nas estacas, no abismo, nos espetos ou da beirada morre na hora; chefe e
monge só levam o dano (do abismo, voltam à beirada). Andando, o braseiro e os espetos ferem pouco e as raízes prendem;
caído no chão, nada disso pega (só a escadaria segue rolando quem cai nela). Nas cenas da história, as armadilhas
param. O sino, quando alguém bate nele, deixa tontos os inimigos em volta (prontos para a finalização). O raio cai de
tempos em tempos onde a marca acende. Quem jogou ganha pontos e chi de estilo. Quem é jogado na escadaria rola até o
pé, levando um pouco a cada degrau; nas correntes, fica enroscado (pronto para a finalização); no vitral, leva um
corte e o vidro se vai. Os troncos da encosta roncam e depois rolam de ponta a ponta, e o círculo do ritual pulsa e
queima quem estiver dentro, monge ou inimigo, no mesmo relógio do raio. O tronco pega quem estiver no caminho de
uma ponta à outra dele, e joga para onde rola.

## 9. Visual

- **Referência:** cinema de artes marciais de época, com luz quente de fogo contra o azul da noite, poeira e
  fumaça no ar, pano pesado e pele suada. Fotografia, não desenho.
- **Personagens:** MetaHuman, com roupas de monge feitas sob medida, faixas e marcas de batalha que aumentam ao
  longo da fase.
- **Cenários:** Megascans e kits da Fab para pedra, madeira e vegetação, com montagem à mão.
- **Efeitos:** Niagara, com fogo e chi brilhantes mas com fumaça e calor reais, bastante sangue e desmembramento
  (membros e cabeça), tudo com opção de desligar.

## 10. Som

- Golpes gravados, com camadas (impacto, pano, osso, voz), volume e tom pelo peso, sem repetir a mesma variação;
  quem bate grita (kiai) no especial e a cada 3 golpes.
- Trilha com percussão tradicional e orquestra, em 5 camadas tocando juntas: base, percussão (luta quente), tensão
  (cerco de 5 ou monge com menos de 30%), chefe e Fúria. Sobem em 0,5 s e descem em 3 s. Regras em
  `Nucleo/PDSSom.*`.
- Vozes nas cinemáticas: atores ou IA aprovada pelo Felipe.

## 11. Conquistas

Trinta e cinco conquistas dentro do jogo (`Data/Conquistas.csv`): cada chefe, os dois finais (ocultos até ganhar),
contagens (inimigos, combo, finalizações, esquivas perfeitas, golpes aparados, guardas quebradas, armadilhas, levantar
o companheiro, cenas perfeitas) e desafios (nota Dragão, fase sem perder vida, vencer no difícil, 10 ondas na
Sobrevivência, todos os desafios de combo). Ficam no progresso, o novo jogo não as tira. A Steam só espelha estas
quando existir a página. Regras em `Nucleo/PDSConquistas.*`.

## 12. Dicas

Sem tutorial: uma faixa curta aparece na hora em que a dica serve (inimigo tonto, chi cheio, companheiro caído) e
some sozinha, uma de cada vez, poucas vezes no total, com opção de desligar. Textos em `Data/Dicas.csv`, regras em
`Nucleo/PDSDicas.*`.

## 13. Cenas da história

Cenas curtas nos pontos do roteiro: no começo da fase, antes do chefe, na transformação do Feiticeiro e no fim (a
4.5 conforme o final). Legenda embaixo com o nome de quem fala; qualquer botão adianta a fala e segurar o agarrar
pula a cena. A transformação não para a luta. Tabelas em `Data/Cenas.csv` e `Data/Falas.csv` (falas em rascunho até
o Felipe aprovar), regras em `Nucleo/PDSHistoria.*`.

## 14. Resultado da fase

No fim de cada fase, depois da cena: a ficha de cada monge lado a lado e destaques para quem brilhou em alguma coisa
(derrubou mais, apanhou menos, levantou o companheiro, caiu mais vezes e voltou). Um destaque por monge, nenhum no
empate, nenhum jogando sozinho: o placar é para rir junto, não para brigar. Tabela em `Data/Destaques.csv`, regras em
`Nucleo/PDSResultado.*`.

## 15. Sobrevivência

Um modo à parte: uma arena, ondas sem fim que crescem com o número da onda e com o grupo, um chefe de 5 em 5 (em
rodízio, mais forte a cada volta), no máximo 8 inimigos vivos. Vale o recorde de ondas e de pontos. Não mexe na
história, e a história não mexe nela: os monges entram sem as melhorias do santuário (o recorde mede a mão de quem
joga). Os inimigos derrotados contam nas estatísticas e nas conquistas; sair pela pausa no meio vale como um fim de
jogo. Tabela em `Data/Sobrevivencia.csv`, regras em `Nucleo/PDSSobrevivencia.*`.

## 16. Acessibilidade

Modo Aprendiz por jogador, ligado na escolha (o botão de cima do controle, Tab ou L no teclado) ou na pausa (seção
46): quem está começando apanha menos, ganha mais chi e tem mais folga na esquiva e no aparar, sem mudar o jogo dos
outros. Os sete botões de ação trocam de lugar em cada perfil (controle, teclado, setas e WASD do teclado dividido);
andar, o direcional, a provocação, o mudo (M) e a pausa ficam fixos. Tamanho do texto, cores dos jogadores para
daltonismo (conferidas por simulação), clarões desligáveis (a tela não pisca), câmera lenta e vibração ajustáveis,
e legendas de som (seção 45). Cada jogador tem cor e forma, para a cor nunca ser a única pista. Regras em
`Nucleo/PDSAcessibilidade.*`.

## 17. Sala de treino

Além do boneco, oito desafios de combo por monge, em ordem, do soco triplo ao combo com poder e finalização: ensinam
os golpes sem texto longo. Ficam salvos. Tabela em `Data/Desafios.csv`, regras em `Nucleo/PDSDesafios.*`. Um golpe
que derruba ou lança só vem no fim do desafio ou antes do poder (o boneco caído não apanha a tempo), e o passo antes
de finalizar tem mais tempo. Um boneco solta um soco lento de tempos em tempos (para a esquiva perfeita) e outro
levanta sempre tonto (para a finalização). Nada do que se faz na sala conta para as conquistas, só os desafios.
Entra-se pelo menu, pela escolha dos monges, como nas arenas (qualquer monge, até quatro jogadores). Na sala, os
itens, as quedas, as partidas e o recorde de pontos também não contam; o tempo jogado conta.

## 18. Tempo e medalhas

Cada fase tem um relógio que só anda com a luta correndo (cenas, resultado, pausa, ninguém de pé e a câmera lenta da
queda do chefe não contam; a cena da transformação do chefe conta, porque a luta segue). O tempo dá ouro, prata ou
bronze pela tabela `Data/Medalhas.csv`, e cada fase guarda o melhor tempo, os melhores pontos e a melhor medalha.
Jogar de novo uma fase vencida serve para bater o próprio tempo ("Recorde!" só quando bate um tempo de antes). Se as
metas mudarem, a medalha guardada só sobe. Ouro nas quatro dá a conquista "Ouro em Tudo". As metas são um primeiro
chute: o PC ajusta jogando. Regras em `Nucleo/PDSMedalhas.*`.

## 19. Inimigos de elite

De vez em quando um inimigo comum vem marcado, com um brilho de cor no contorno e nos olhos e o nome da elite na
barra: **Veterano** (dourado; aguenta muito e bate um pouco mais), **Veloz** (jade; corre), **Couraçado** (ferro; a
armadura do Bruto: não cambaleia com golpe leve, não é agarrado nem voa na dupla, da fase 2) e **Furioso** (vermelho;
bate forte, da fase 3). Vale mais pontos. A chance cresce com a fase, com a onda e com a dificuldade; nunca no treino,
nunca no chefe, nunca nas duas primeiras ondas do jogo, e no máximo duas por onda. Tabela em `Data/Elites.csv`, regras
em `Nucleo/PDSElites.*`.

## 20. Trajes

Cada monge tem sete trajes: o padrão e seis que as conquistas liberam (cem inimigos, dois chefes, combinando com o
lugar da luta, cada final, o ouro em todas as fases). Só mudam a aparência. Cada jogador escolhe o seu na tela de
escolha, e a galeria mostra os que faltam e como ganhar; os que dependem de um final escondido ficam "???" até ele
sair. Tabela em `Data/Trajes.csv`, regras em `Nucleo/PDSTrajes.*`. A arte de cada traje é do PC, no estilo do jogo,
sem lembrar roupa de personagem de outro jogo.

## 21. Placar local

Como no fliperama: os dez melhores da história e da Sobrevivência, com os pontos do grupo, até onde chegou, quantos
jogaram e com quais monges. Quem entra escolhe três letras com o direcional; as últimas usadas já vêm escritas.
Qualquer jogador escreve (o primeiro que mexer fica com as letras), e elas só valem com a terceira confirmada: fechar
o jogo no meio deixa as de antes. Ao voltar ao menu, o placar abre com a linha nova piscando. Depois de zerar, a pausa
não abre no resultado nem na cena final (recomeçar a última fase contaria a mesma volta duas vezes). Fica no
progresso. Regras em `Nucleo/PDSPlacar.*`. Placar online fica fora por ora.

## 22. Desafio do dia

A arena da Sobrevivência com dois modificadores sorteados pela data: Pele de Pedra, Mãos Pesadas, Vento nas Costas,
Noite das Elites, Jejum (nenhum chá: nem no descanso, nem dos inimigos e dos vasos)... Todo PC sorteia os mesmos no
mesmo dia, sem internet; os que deixam mais difícil valem mais pontos. Valem os do dia em que a escolha dos monges
abriu: a partida que passa da meia-noite segue com eles e conta naquele dia. O recorde é só do dia e não entra no
placar. Jogar em sete dias diferentes dá a conquista "Todo Dia". Tabela em `Data/Modificadores.csv`, regras em
`Nucleo/PDSDesafioDoDia.*`.

## 23. Armas do cenário

Bastão de treino, lança quebrada, jarro de barro, galho nodoso, corrente do poço e tocha da torre: cada fase tem as
suas, postas no chão ou largadas por inimigo comum. O monge pega com o botão de agarrar (quando não há ninguém para
segurar) e bate com o soco e o chute de sempre, com o alcance e o peso da arma (o golpe que lança ainda lança, e o
malabarismo segue); cada golpe que acerta gasta um uso, e a arma quebra no último. Agarrar de novo arremessa: derruba
quem pegar, e o jarro, o galho nodoso e a tocha se espatifam onde batem. Quem cai larga a arma. A que cai no abismo
some, e no máximo oito armas caídas ficam no chão (a mais velha some). O especial é sempre do monge. Quebrar 20 armas
dá a conquista "Tudo Serve". Tabela em `Data/Armas.csv`, regras em `Nucleo/PDSArmas.*`.

## 24. Bestiário

Uma ficha para cada um dos 11 inimigos, numa tela do menu. Antes da primeira derrota, só a silhueta e "???"; depois,
o nome, quem é e, após algumas derrotas (seis do Bruto, uma do Feiticeiro), a dica de como vencê-lo. Conta a história,
a arena e o desafio do dia. Conhecer todos dá a conquista "Conheça o Inimigo". Tabela em `Data/Bestiario.csv` (textos
em rascunho), regras em `Nucleo/PDSBestiario.*`.

## 25. Desafio dos Quatro

Depois de vencer a história, o menu ganha o Desafio dos Quatro: na arena da Sobrevivência, o Mestre Sombra, a
Grão-Presa, o Gigante da Cisterna e o Feiticeiro, um de cada vez. Entre um e outro, seis segundos de descanso devolvem
35% da vida a quem está de pé. O relógio só corre lutando; o melhor tempo fica no menu ("melhor tempo!" só quando bate
um de antes), e vencer dá a conquista "Os Quatro Mestres". Sair pela pausa com o último chefe já caído ainda é
vitória. Regras em `Nucleo/PDSDesafioDosQuatro.*`.

## 26. Créditos

Sobem depois do final e pelo item "Créditos" do menu: a equipe e, em "Recursos de terceiros", cada asset que pede
atribuição, gerado de `docs/licencas.csv` (uma licença CC BY sem o crédito não passa no teste). Qualquer jogador
segurando o confirmar acelera. Regras em `Nucleo/PDSCreditos.*`.

## 27. Estatísticas

Uma tela do menu com a jornada (tempo jogado, partidas, fases, vezes que venceu, recorde), o combate (inimigos,
finalizações, maior combo, itens, quedas), a coleção (conquistas, bestiário, medalhas de ouro, desafios de combo) e as
arenas (Sobrevivência, desafio do dia, Desafio dos Quatro). Uma partida é o que começa pela escolha dos monges: jogar
de novo ou recomeçar continua a mesma. O que nunca se jogou mostra "—". Regras em `Nucleo/PDSEstatisticas.*`.

## 28. Escolher fase

Do menu, qualquer fase da história já liberada (da 1 até a mais longe que o jogador já alcançou) pode ser jogada de
novo, avulsa: vale o tempo, a medalha, as estatísticas e as conquistas, mas a história fica como está (não libera
fase, não muda o final, não dá experiência, não entra no placar, não reabre o "Continuar"). No fim, volta ao menu.
Regras em `Nucleo/PDSEscolherFase.*`.

## 29. Ataque em dupla

Dois monges que batem no mesmo inimigo, um logo depois do outro (até 0,8 s), fazem golpe em dupla: 15% a mais de dano,
e a corrente sobe a cada troca de monge. No quarto golpe alternado, o inimigo que está no chão vai para o alto e os
dois emendam no ar; chefe e armadura não voam, e quem já está no ar segue o malabarismo (o chute aéreo crava como
sempre). A faísca sai nas cores dos dois monges. Sozinho não há dupla; golpe defendido não conta. Vale estilo, o
destaque "Dois Punhos" e a conquista "Irmãos de Templo". Regras em `Nucleo/PDSDupla.*`.

## 30. Lista de golpes

Na pausa, cada monge tem a sua lista: básicos, agarrão, os três poderes (os trancados com o capítulo), as quatro
finalizações e o que se faz junto, com os botões do aparelho do jogador dono daquele monge (com as trocas dele). Quem
joga sem o analógico direito (o teclado, por ora) não vê o golpe direcional. Os poderes e as finalizações saem das
tabelas deles, para a lista nunca mentir; o resto vem de `Data/ListaDeGolpes.csv` (textos em rascunho, uma linha por
monge onde o golpe muda, como o chute do Long e a varrida do Shen). Regras em `Nucleo/PDSListaDeGolpes.*`.

## 31. Correr e investida

Empurrar o analógico até o fim por um instante corre (no teclado, segurar a direção); correr é o andar vezes a razão
Corrida/Velocidade de `Data/Lutadores.csv`, e a Fúria acelera os dois. Empurrando contra o limite da arena ou do
grupo, o monge não sai do lugar e não corre. Correndo, soco ou chute é a investida do monge (Voo do Dragão, Estocada),
que derruba. Regras em `Nucleo/PDSCorrida.*`.

## 32. Cerco de 360°

Em volta de cada monge abrem-se vagas espaçadas por igual: com um ou dois inimigos, os dois lados da tela; com mais,
o círculo inteiro. Cada inimigo fica com a vaga livre mais perto de onde está e chega contornando o monge, sem
atravessá-lo. O lado da tela é o do trilho da câmera do grupo (a volta da câmera lenta não o gira). Só dois atacam
por vez (as fichas); os outros esperam na vaga, e quem está longe dela se ajeita devagar, de frente para o monge. A
vaga na parede, num vão, numa armadilha ou em cima de outro monge não serve. O atirador fica fora do círculo, no lado
da tela em que está. Regras em `Nucleo/PDSCerco.*`.

## 33. Santuário entre as fases

Depois do resultado de uma fase da história que tem próxima, o santuário: cada jogador compra melhorias do Caminho
do Monge para o monge dele, com a experiência do grupo (um caixa só, que os pontos de todos enchem), e aperta
"Seguir"; pode voltar atrás enquanto os outros não seguiram. A próxima fase abre quando
todos seguem, ou depois de 2 minutos. Não há santuário na fase avulsa, na sobrevivência nem depois da última fase.
Regras em `Nucleo/PDSSantuario.*`.

## 34. Vasos quebráveis

Como no protótipo, cada fase tem 3 ou 4 vasos no caminho: um golpe do monge quebra e o vaso solta chá ou pergaminho.
A urna grande aguenta 3 golpes e trinca antes; cada golpe conta uma vez, mesmo o giro que acerta várias. O poder de
chi quebra o vaso no caminho e segue voando. Golpe de inimigo não quebra vaso: o prêmio é dos monges. O vaso não
segura ninguém nem nada (corpo, membro, sangue). Regras em `Nucleo/PDSVasos.*`.

## 35. Anúncios e clarões

Como no protótipo: o golpe com nome mostra o nome quando acerta (uma vez por golpe, nunca em quem defendeu), o
especial mostra o dele, o combo anuncia a cada 5
acertos, o inimigo tonto pede "FINALIZE!", e há "ARREMESSO!", "FINALIZAÇÃO", "INVOCAÇÃO", "CHEFE DERROTADO" e
"CAMINHO LIVRE". A tela clareia num instante: branco no golpe forte (no máximo um a cada 0,35 s) e na fase
concluída, preto na finalização, vermelho na morte por finalização. Com a opção "clarões" desligada, a tela não
clareia e os efeitos ficam suaves. A chegada e a queda do chefe tremem a tela. Regras em `Nucleo/PDSAnuncios.*`.

## 36. Modo foto

Na pausa, o dono dela solta a câmera: anda até 15 m em volta do grupo (sem atravessar parede nem o chão), gira,
inclina e escolhe campo de visão, desfoque, foco, filtro (Natural, Preto e branco, Sépia, Nanquim, Entardecer,
Inverno) e vinheta. O foco automático vai no que está na frente da câmera. No filtro Natural a cor da fase fica como
está. Um botão esconde o painel para a foto. O jogo fica parado, sem tremor e sem comandos da luta; ao sair, a
câmera volta ao grupo. Só abre com a luta andando (não no santuário, no resultado, no Continuar?, na história nem no
fim de jogo). Regras em `Nucleo/PDSModoFoto.*`.

## 37. Tela de carregamento

Enquanto a fase carrega, o nome dela e uma frase: um pedaço da história que o jogador já viu (nunca o que vem) ou
um conselho de jogo. Sorteada sem repetir a última, fica no mínimo o tempo de ler. Antes do prólogo e nos desafios
(do Dia e dos Quatro), só as frases que valem para todas as fases. O menu carrega sem ela. Frases em
`Data/Carregamento.csv`, regras em `Nucleo/PDSCarregamento.*`.

## 38. Provocação

Um botão (direcional para baixo) faz o monge parar e chamar a luta: os até 4 inimigos mais perto largam quem
caçavam e vêm nele, o que tira o cerco de cima do companheiro caído enquanto outro o levanta. Os chefes não caem
nisso. Aguentar o gesto até o fim sem apanhar, tendo puxado alguém, rende chi; há uma recarga de 8 s. Só se
provoca no chão, e apanhar ou ser jogado longe no meio corta o gesto. Regras em `Nucleo/PDSProvocacao.*`.

## 39. Câmera lenta do fim

O chefe que cai deixa o mundo lento, e a câmera chega perto e dá uma volta em torno dele antes de a fase seguir. O
último inimigo de cada arena cai numa câmera lenta curta. A opção "câmera lenta" desligada deixa só a volta da
câmera. A volta para antes da parede, e os monges seguem presos à arena enquanto ela dura. Regras em
`Nucleo/PDSCameraLenta.*`.

## 40. Continuar

Como nos fliperamas do gênero: quando o grupo todo cai sem vidas na história, a tela pergunta "CONTINUAR?" com uma
contagem de 10. O Start de qualquer monge traz todos de volta ali mesmo, de vida cheia e com as vidas do começo,
mas os pontos voltam a zero. A contagem no zero é o fim de jogo. Sobrevivência e Desafio dos Quatro não continuam.
Dois Starts apertados juntos continuam sem abrir a pausa; recomeçar a fase no meio da contagem é desistir.

## 41. Vibração do controle

Cada controle sente o próprio monge: um toque curto no soco que entra, um baque no golpe que derruba e no que se
leva, os dois motores na queda, na finalização e na Fúria, um zumbido seco na esquiva perfeita. A opção de
vibração escala tudo; pausado, o controle fica quieto.

## 42. Aviso de golpe pelas costas

No cerco de 360°, o inimigo de trás não pega ninguém de surpresa: enquanto prepara um golpe que vai pegar um monge,
fora da vista dele, uma marca no chão em volta do monge, na cor do jogador, aponta para o inimigo e enche até a hora
do acerto. Vale também para a flecha que já voa na direção dele. Até 3 marcas por monge; pausado, nenhuma. Regras
em `Nucleo/PDSAvisoDeGolpe.*`.

## 43. Relíquias escondidas

Duas em cada fase da história, fora do caminho: uma lanterna, uma faixa, um diário, uma carta, cada uma com um
pedaço da história do templo que as cenas não contam. Quem passa por cima guarda para o grupo; ficam no progresso e
se leem no bestiário, na aba "Relíquias". A já achada continua no lugar, apagada e parada.
Achar as 8 dá a conquista "Guardião da Memória". Regras em
`Nucleo/PDSReliquias.*`; a tabela é `Data/Reliquias.csv`.

## 44. Caminho do Mestre

Depois de vencer a história, o "Novo jogo" oferece o Caminho do Mestre: a história de novo, com as melhorias e a
experiência guardadas, mas com os inimigos mais duros (35% mais vida, 25% mais dano, por cima da dificuldade) e mais
elites. O final recomeça do zero. Vencer dá a conquista "Mestre do Templo". Regras em `Nucleo/PDSCaminhoDoMestre.*`.

## 45. Legendas de som

Opção de acessibilidade, desligada por padrão: o som que avisa de algo que a tela não mostra (passos chegando, o
rugido do chefe, o companheiro caído, a flecha vindo, o sino) vira uma linha no canto, entre colchetes, com o lado
de onde veio. Até 3 linhas; o perigo tem prioridade; pausado, elas não se gastam. O companheiro caído só é
legendado quando há alguém de pé para levantá-lo. Regras em `Nucleo/PDSLegendasDeSom.*`; a tabela é
`Data/LegendasDeSom.csv`.

## 46. Ajuda quando está difícil

A pausa tem o item "Modo Aprendiz": quem abriu a pausa liga ou desliga o próprio Aprendiz no meio da fase, sem sair
dela, e a escolha vale para as fases seguintes. Quem cai 3 vezes na mesma fase sem ele recebe uma dica lembrando
disso (uma vez por fase; no solo, logo depois do "Continuar?"). As quedas da sala de treino não contam. Ninguém é
empurrado: o jogo só oferece. Regras em `Nucleo/PDSPausa.*` e
`Nucleo/PDSProgresso.*`.

## 47. Aparar

Defender segura 80% do golpe; defender no instante em que ele chega (0,15 s depois de apertar) é aparar: não tira
nada, enche chi, deixa quem bateu cambaleando (menos no chefe) e abre a mesma janela de contra-ataque da esquiva
perfeita. É a resposta de quem prefere ficar parado a sair do lugar: o par da esquiva perfeita. Apertar sem parar
não apara (a janela só reabre 0,6 s depois); o que fura a defesa (armadilha, o Conjunto) não se apara. O
Aprendiz ganha 0,1 s de folga. Conquista "Mão de Seda" (25 aparos). Regras em `Nucleo/PDSAparar.*`.

## 48. Pisão

Caído no chão ninguém apanha, menos do pisão: de pé, parado e com um inimigo caído à frente, o chute vira um pisão
seco. Só pega quem ainda está no chão (não quem já levanta), não levanta nem empurra, e quem morre assim fica no
chão; o pisão segura o caído no chão um instante a mais, para caber o segundo. Duas vezes por queda, somando os
monges: o caído não vira saco de pancada, e quem quer mais lança de novo. É o
fecho brutal do combo, o que o gênero pede. Regras em `Nucleo/PDSPisao.*`; o golpe é `<monge>.pisao` em
`Data/Golpes.csv`.

## 49. Postura e guarda quebrada

Cada golpe defendido enche a postura de quem defende (um pouco por golpe, mais pelo peso dele). Cheia, a guarda
quebra: quem defendia fica aberto, cambaleando, por pouco mais de um segundo (o chefe, metade). Sem defender nada
por um segundo, a postura esvazia; aparar zera. Vale para os dois lados: o monge que só se esconde atrás da defesa
quebra, e o inimigo que segura um golpe insiste na defesa até cair, depois de cinco ou seis socos. O Aprendiz enche
mais devagar. Na Fúria a postura não enche. Apanhar com a guarda aberta não encurta a abertura.
Uma barra pequena perto do lutador mostra a postura quando ela não está vazia. Conquista "Quebra-Muralha" (30
guardas abertas). Regras em `Nucleo/PDSPostura.*`.

## 50. Quique na parede e no chão

O lançado que bate numa parede rápido o bastante leva um pouco de dano e volta quicando para o meio da luta, ainda
no ar, à altura do malabarismo: o combo continua. O monge no ar que acerta um inimigo no ar com o chute aéreo o crava
no chão, e ele quica para o alto, pronto para mais. Cada quique uma vez por voo. O estilo e os pontos são de quem
lançou. Regras em `Nucleo/PDSQuique.*`.

## 51. Plataformas

PC (Steam), PlayStation 5, Xbox Series X|S e Nintendo Switch 2 (decisão do Felipe, 09/12/2026); a geração
anterior fica de fora. O jogo é o
mesmo; nos consoles o menu não tem "Sair", o progresso vai no salvo da plataforma e as 35 conquistas viram conquistas
do Xbox (1000 de gamerscore) e troféus do PlayStation (bronze, prata, ouro e a platina). Detalhes e o que depende do
cadastro em cada plataforma em `docs/consoles.md`.

## 52. Fora do escopo por ora

Online próprio (decisão do Felipe em 24/12/2026: cooperativo só local, com o código preparado para depois), heróis além dos cinco monges e de Kuro, modo versus, celular e a geração anterior de consoles (PS4, Xbox One, Switch 1).

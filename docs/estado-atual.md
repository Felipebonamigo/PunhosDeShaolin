# Estado atual

Diário curto, a entrada mais nova em cima. Leia só as 30 primeiras linhas.

## 26/12/2026: reação imediata, mais sangue, poderes, e a proposta da história longa

- **Reação ao golpe** (pedido do Felipe): o corpo saía do lugar do 3º ao 10º quadro depois do dano; agora, até o 2º, em jogador e inimigo,
  com tranco diferente a cada golpe, tremida na pausa e pausa maior para quem bate. Regras em `Nucleo/PDSReacao.*`.
- **Mais violência** (pedido do Felipe): a morte arranca partes com mais frequência, às vezes duas, e os golpes fortes soltam pedaços de
  carne também de quem segue vivo. Tudo segue desligando no menu. Vídeo: `docs/img/reacao/reacao-e-sangue.mp4`.
- **Prova do caminho contínuo (PC-99)** montada, testada e em vídeo: pátio, puzzle dos três sinos, descida em curva e bambuzal, sem corte.
- PC-14, PC-18 e PC-82 montados, testados e em vídeo.
- **Montagem:** `Tools/montar-reacao.py` roda por último, depois de qualquer script que refaça um lutador.
- **Aprovados pelo Felipe:** a história longa e o caminho contínuo (`docs/historia-longa.md`, roteiro versão 2). Ordem: PC-83 (Bambuzal), PC-100
  (emendar as fases), PC-101 (puzzle da névoa), Cisterna e Torre; depois a Lian com a Vila do Rio (PC-102 e PC-103).
- PC-13 montado, testado e em vídeo: os quatro chefes, as etapas e o Golpe Conjunto. O tiro do inimigo agora chega à altura do monge.
- Na entrada da onda, ninguém mais nasce em cima de outro, e o Bruto e os chefes não nascem enterrados.
- Santuário entre as fases montado, testado e em vídeo (PC-17, 50 e 96): escolher habilidade, comprar e seguir.
- PC-16 montado, testado e em vídeo: as 13 armadilhas, quatro delas no Pátio.
- PC-15 montado, testado e em vídeo: Lobo-Raiz, Alma Presa e Guarda da Torre.
- **O monge não fica mais preso apanhando:** o quarto golpe seguido derruba, e quem levanta respira 0,6 s (antes, 52 seguidos).
- Dificuldade a decidir: o Arqueiro às vezes emenda três flechas (`IaAgressividade` 0,6) e prende quem corre reto para ele.
- Falta: executável e as aprovações. Os testes antigos foram repetidos em 26/12 com a regra do aperto, sem falha.

## 26/12/2026: PC-12 no PC, finalizações

- As oito finalizações montadas, testadas (189 conferências, 0 falhas) e em vídeo: `docs/img/pc-12/finalizacoes.mp4`.
- A arena trancada agora segura também o inimigo jogado por um golpe: antes ele levantava tonto fora do alcance.
- Proposta à espera do Felipe: `docs/historia-longa.md`, agora com o caminho contínuo e os puzzles (seção 9).
- Falta: executável e a aprovação. Próximo: PC-82, o Bruto e o Arqueiro.

## 25/12/2026: PC-11 no PC, sangue e desmembramento
- Vídeo com som em `docs/img/pc-11/sangue-e-desmembramento.mp4`: luta aberta, quatro mortes seguidas, o Sopro queimando, a
  finalização e o sangue desligado pela opção.
- Teste no jogo por script (editor): 39 conferências, 0 falhas. O sangue ficou mais vivo e maior, o traje não some mais
  debaixo dele e a morte arranca mais (15%, 35% e 55% pela força da pancada).
- Falta: executável, quatro monges juntos com sangue e a aprovação. Próximo: PC-12, finalizações.

## 25/12/2026: PC-10 no PC, os quatro na mesma tela
- Vídeo com som em `docs/img/pc-10/quatro-na-mesma-tela.mp4`: três monges na onda maior, o quarto entra com Start, o Mestre no fim.
- Teste no jogo por script (editor): 73 conferências, 0 falhas. Corrigidos: o bando inteiro num monge só, o ponto de nascer
  sorteado e o vazio embaixo do piso com a câmera afastada.
- Falta: executável, controles de verdade e a aprovação. Próximo: PC-11, sangue e desmembramento.

## 25/12/2026: PC-09 no PC, o menu, a escolha do monge e o Shen em campo
- Vídeo com som em `docs/img/pc-09/menu-e-escolha.mp4`. O jogo abre no menu (`L_Menu`), guarda o progresso e volta no "Continuar".
- O Shen joga com o bastão, vestido, com 120 de vida e o andar dele. Testes no jogo por script: 141 conferências, 0 falhas.
- Falta a aprovação. Próximo: PC-10, os quatro na mesma tela.

## 25/12/2026: PC-08 no PC, o Pátio do Templo do começo ao fim
- Vídeo com som em `docs/img/pc-08/patio-do-templo.mp4`, jogado por um robô: as 4 ondas até o Mestre, com 2 socorros de vida na
  luta final. Teste no Play por script: 112 conferências, 0 falhas. 8,0 ms por quadro na onda maior. Falta a aprovação.
- O Long, a Sombra, a Garra, o Bruto e o Mestre já têm corpo e traje próprios.
- A placa travava ao abrir o mapa (defeito da engine 5.8.4 com NVIDIA): contornado no `Config/DefaultEngine.ini`.

## 25/12/2026: PC-07 no PC, a luta contra o Mestre Sombra
- Vídeo em `docs/img/pc-07/mestre-sombra.mp4`, jogado por um robô: nome na entrada, barra, sumiço na fumaça, fúria e
  fuga. Teste no Play por script: 39 conferências, 0 falhas. Falta a aprovação.
- O Mestre ainda é o Manny, com capuz, mantelete e faixa feitos no Blender. Próximo: PC-08, o Pátio do Templo.

## 24/12/2026: PC-06 no PC, o agarrão joga
- Vídeo em `docs/img/pc-06/agarrao.mp4`, jogado por um robô. Teste no Play por script: 26 conferências, 0 falhas.
- Dois defeitos corrigidos: a pose que sumia depois da joelhada e o B/I que não estavam gravados. Falta a aprovação.
- O arremesso cai a 9,3 m, fora do quadro de quem fica parado: decidir com o Felipe. Próximo: PC-07, o Mestre Sombra.

## 24/12/2026: PC-04 FECHADO, o Sopro do Dragão aprovado pelo Felipe
- Vídeo em `docs/img/pc-04/sopro-do-dragao.mp4`. Teste no Play por script: 0 falhas; o raspão foi corrigido.
- 6,6 ms por quadro com 3 Sopros no ar (um quadro lento no disparo). Falta ouvir os sons.

## 24/12/2026: PC-05 FECHADO, três Sombras cercam o Long, aprovado pelo Felipe
- Vídeo em `docs/img/pc-05/sombra-luta-de-volta.mp4`, jogado por um robô. Teste no Play por script: 0 falhas.
- 9 ms por quadro com 3 Sombras. Falta o Felipe jogar no controle. Diário no cartão.

## 24/12/2026: cooperativo só local, com a porta aberta para o online
- Decisão do Felipe. Regras para o código novo e o que mudaria no dia: `docs/online-depois.md`. Nenhum código mudou.
- Árvore de habilidades aprovada: 2 lados por monge, 12 habilidades, escolha por jogador em cada santuário. Regras,
  tabela e ponte escritas e compiladas na Unreal (ainda não chamadas em jogo). Tela e efeitos: PC-96, PC-97 e PC-98.

## 23/12/2026: PC-02 no PC, o pátio à noite e o rosto do Long
- Pátio com pedra escaneada, lanternas, fogo e poças: `docs/img/pc-02/patio-noite.mp4`. 5,9 ms por quadro (com o Manny).
- Unreal atualizada para a 5.8.4 (o Detonauto usa a mesma). Long em MetaHuman: `docs/img/pc-02/long-retrato.jpg`.
- Falta o Felipe entrar na conta da Epic no PC, para sair o esqueleto e a montagem do Long. Diário no cartão.

## 23/12/2026: PC-02 preparado na nuvem, com prioridade para o visual
- O Felipe aprovou fazer o PC-02 antes de qualquer outro sistema de luta: luz, névoa e pedra molhada primeiro.
- `Tools/montar-pc02-patio.py` monta o pátio noturno em blocos, com a luz final. Falta a primeira rodada no PC.
- O MetaHuman do Long precisa da conta da Epic aberta no editor (só o Felipe entra).

## 23/12/2026: PC-03 FECHADO, o primeiro soco aprovado pelo Felipe
- Vídeo em `docs/img/pc-03/primeiro-soco.mp4`. Teste no Play por script: 17 conferências, 0 falhas. Núcleo: 5600.
- Poses por estado e punho no tempo do acerto no componente de combate; tremor de acerto; chute aéreo alcança o
  lançado com `GravidadeNoAr` 3 e o analógico para a frente. Diário no cartão.
- O Felipe aprovou o peso do golpe e o pulo. A gravidade 3 no voo foi para os inimigos (`APDSInimigo`); o monge
  segue com 5. Próximo na ordem do `CAMINHO.md`: PC-02, a prova do monge.

## 22/12/2026: PC-01 no PC, a ponte compila na Unreal 5.8
- Primeira compilação de verdade: o Claude rodou o PC-01 no PC do Felipe. Núcleo no `cl`: 5585, 0 falhas.
- 4 defeitos que só o PC via, corrigidos: 2 do `cl` no núcleo (um ponteiro para texto já destruído nas medalhas),
  2 da UE 5.8 na ponte. `PunhosDeShaolinEditor`: Succeeded (com até 6 compilações em paralelo, por memória).
- Repositório de arte privado criado e clonado como `Content/`; mapa `L_Teste` é o inicial; editor abre sem erro.
- Falta a captura do editor (a tela estava bloqueada). Próximo: PC-03, o primeiro soco. Diário no cartão.

## 19/12/2026: o jogo em inglês e a passada de compilação em toda a ponte (PC-95)
- Inglês: `Data/en/` traduz todas as tabelas; `Data/en/Textos.csv`, os textos escritos no C++ (`PDS_TX`).
- O idioma segue o do sistema; `-Idioma=en`/`-Idioma=pt` passa por cima. A CI confere que nada falta.
- Glossário dos nomes em inglês: `docs/glossario-ingles.md`. O PC faz os textos dos WBP por String Table (PC-95).
- Passada de compilação em toda a ponte (4 revisões): nenhum erro certo; casts double→float e includes de reforço.
- O caminho com curva e desnível chegou à ponte: o componente `Caminho` (spline) do diretor, ligado com
  `bCaminhoComCurva`; eixo, lado, câmera e nascimento seguem a curva. Desligado, a reta de sempre.
- Núcleo: 5585 conferências, 0 falhas; estrito e conferidor da ponte limpos.

## 18/12/2026: revisões da página da Steam, Bruto e Arqueiro e das fases em blocos cinzas (PC-69, 82 a 85)
- Nomes próprios: Bambuzal da Névoa, Cisterna dos Selos, Gigante da Cisterna e Coluna de Brasa (lembravam outro jogo).
- Golpes de frente crescem com a escala do lutador: o soco do Bruto e da Grão-Presa agora chega ao monge.
- Página: os finais vêm do que se faz com os tontos; o Golpe Conjunto com dois de chi cheio.
- Mapas: câmera à direita (sem parede alta nem teto desse lado), 9 m livres, vão com `PontoDeVolta` e `KillZ`.
- Com isso, todos os cartões foram revisados; a nuvem fica de plantão para os erros de compilação do PC.
- Núcleo: 5560 conferências, 0 falhas; estrito e conferidor da ponte limpos.

## 18/12/2026: revisões da lista de golpes, Switch 2, portátil, opções e salvo ilegível (PC-76 a 81)
- `{voltar}` no teclado é o Backspace (o Esc fecharia a pausa inteira).
- Portátil: a marca do aviso, a onda do sino e o fogo parado não encolhem (mostram onde a armadilha pega).
- Salvo estragado: a cópia vem do principal ou da reserva, não apaga a anterior; sem cópia, nada grava por cima.
- `AvisoDeEstragadoVisto()`: o aviso do menu sai uma vez só.
- Cartões: refazer a lista de golpes ao trocar de aparelho; escolha dos monges com `{confirmar}`/`{voltar}`.
- Núcleo: 5560 conferências, 0 falhas; estrito e conferidor da ponte limpos.
- Próximo: revisões do PC-82 em diante.

## 18/12/2026: revisões de relíquias, armadilhas, console, conquistas, botões e salvando (PC-61, 70, 72 a 75)
- Relíquias: a já achada não gira mais; quem revive em cima pega. Tronco: caixa do tamanho dele, giro no sentido.
- Armadilhas: morto no tronco voa para onde rola; `MontagemEnroscado`; `SubidaNaEscada` no BP; som só no 1º degrau.
- Salvo: linha `fim=1` (`ProgressoInteiro`); o pedaço cortado não passa no lugar da reserva. Gravação: 10 s de limite.
- Conquistas: o `AutoLogin` que não começa não trava mais; pausa do fundo e do foco não abrem depois da vitória.
- Botões: a dica do direcional não sai para quem não tem o botão (WASD). `SalvarNaHora` atende o `FTSTicker`.
- Núcleo: 5560 conferências, 0 falhas; estrito e conferidor da ponte limpos.
- Próximo: revisões do PC-76 em diante.

## 18/12/2026: revisões do Aprendiz na pausa, aparar, pisão, guarda quebrada, quique e prólogo (PC-64 a 68, 71)
- Aprendiz: a dica da terceira queda sai depois do "Continuar?" (no solo sumia); sala de treino e WASD fora dela.
- Aparar: a montagem de quem cambaleia dura o desequilíbrio. Pisão: segura o caído 0,35 s para caber o segundo.
- Guarda quebrada: apanhar não encurta a abertura; na Fúria a postura não enche.
- Quique: `AoQuicar` com `Onde` e `Normal`; sangue e corpo do baque para fora da parede; sem velocidade velha.
- PC-71 só no cartão: a linha do Bruto no `BP_Diretor`, o passo 3 e a onda com 4 jogadores (7, com 2 Brutos).
- Núcleo: 5557 conferências, 0 falhas; estrito e conferidor da ponte limpos.
- Próximo: revisões do PC-61 e do PC-72 em diante.

## 18/12/2026: revisões da provocação, câmera lenta, Continuar, vibração, aviso e legendas (PC-56 a 60, 63)
- Provocação: só no chão; o grito do chefe corta o gesto. Câmera lenta: o mundo volta a ficar lento quando a de um
  lutador acaba antes; monges presos à arena durante a volta; a volta para antes da parede; centro no chão do chefe.
- Continuar: o Start de quem apertou junto não pausa (0,75 s); a dica do caído só com alguém de pé para levantá-lo.
- Vibração: o puxador do motor vem só do `Start`. Aviso pelas costas: segue a faixa do golpe, não o alvo; o projétil
  em voo avisa até chegar; some na pausa. Legendas: não se gastam na pausa; a seta atrás da câmera segue o lado.
- Núcleo: 5557 conferências, 0 falhas; estrito e conferidor da ponte limpos.
- Próximo: revisões do PC-64 (Aprendiz na pausa) em diante.

## 17/12/2026: revisões do cerco, vasos, câmera, anúncios, modo foto e carregamento (PC-49, 51 a 55)
- Cerco: quem espera longe da vaga se ajeita devagar, de frente; contorna o monge até ela; o atirador fica fora do
  círculo; vaga na parede, no vão, na armadilha ou em outro monge não serve; o cerco e os controles seguem o trilho.
- Vasos: a caixa não segura corpo nem sangue; o giro conta uma vez na urna.
- Câmera: o caído sem vidas fica no quadro; o olhar segue o chão do grupo; trecho não aproxima na arena; ultrawide.
- Anúncios: "clarões" desligado não clareia a tela; acerto forte a cada 0,35 s; "LANÇOU!" uma vez e não na defesa.
- Modo foto: sem tick completo pausado (`UpdateCamera`); para o tremor; cor da fase no Natural; foco no que está na
  frente; `PodeAbrirModoFoto`. Carregamento: só frases gerais antes do prólogo e nos desafios.
- Núcleo: 5545 conferências, 0 falhas; estrito e conferidor da ponte limpos.
- Próximo: revisões do PC-56 (provocação) em diante.

## 16/12/2026: revisões das estatísticas, escolher fase, dupla, lista, corrida e menu (PC-43 a 48)
- Estatísticas: a sala de treino não conta itens, quedas nem recorde; partida é só o que começa pela escolha (o "de
  novo" e o Recomeçar não); tempo por quadro limitado a 0,25 s; "—" no que nunca se jogou.
- Escolher fase: recomeçar uma avulsa vencida não reabre o "Continuar"; `GetTextoDoRelogio` para os tempos.
- Dupla: o quarto golpe só lança quem está no chão (no ar, a cravada vale); `bLancou` falso na morte; `Parceiro`.
- Lista: sem golpe direcional no teclado; botões do dono do monge; chute e golpe aéreo com texto certo.
- Corrida: não corre parado contra o limite da arena; a pausa zera o empurrão. Menu: a Sala de Treino passa pela
  escolha dos monges (`EPDSArena::SalaDeTreino`); `static_assert` por item.
- Próximo: revisões do PC-49 (cerco de 360°) em diante.

## 16/12/2026: revisões do placar, desafio do dia, armas, bestiário, Quatro e créditos (PC-37 a 42)
- Arenas: `EscolherParaArena` abre a escolha dos monges para a Sobrevivência, o desafio do dia e o dos Quatro (antes
  nada abria); a escolha nova limpa o modo de antes; o dia do desafio fica preso na escolha (meia-noite).
- Placar: as letras só valem confirmadas; sem tela ligada a vitória não trava; qualquer jogador escreve (o primeiro);
  o menu mostra a linha nova (`ConsumirEntradaNoPlacar`); sem pausa depois de zerar (linha duplicada).
- Jejum sem nenhum chá. Armas: o golpe que lança ainda lança; o jarro arremessado quebra no impacto; a do abismo
  some; teto de 8 caídas. Bestiário: nomes com maiúscula no meio; o Feiticeiro avisa "novo"; queda fora do mundo
  conta. Quatro: sem "SIGA" entre chefes; "melhor tempo!" só batendo um de antes; `GetChefeDoDesafio`.
- Créditos: `AlguemSegurandoConfirmar` (qualquer jogador); o teste confere nome e papel de cada terceiro.
- Próximo: revisões do PC-43 (estatísticas) em diante.

## 16/12/2026: revisões dos desafios, Aprendiz, medalhas, elites, botões e trajes (PC-31 a 36)
- Desafios: passos sem caixa (três nunca fechavam no empacotado); desafios 4 e 6 com o golpe que derruba no fim; o
  boneco pode atacar (esquiva) e levantar sempre tonto (finalização); nada da sala conta para as conquistas.
- Aprendiz: Y/Tab/L na escolha, por aparelho; quem sai e entra de novo (ou entra no meio) vem sem o modo.
- Medalhas: `EstaComALutaParada` para o relógio do HUD; "Recorde!" só batendo um tempo de antes; meta afrouxada
  sobe a medalha guardada. Elites: `pds.ChanceDeElite` para gravar; o Couraçado tem a armadura do Bruto.
- Botões: a troca recusa as fixas (provocar, mudo, o outro lado) e conta o gatilho analógico como botão; a mesma
  tecla não marca o perfil; `GetPerfilDoJogador`. Trajes: a galeria diz como liberar.
- Próximo: revisões do PC-37 (placar) em diante.

## 16/12/2026: revisões das conquistas, dicas, cenas, resultado, Sobrevivência e acessibilidade (PC-24 a 30)
- Conquistas: as medidas sem caixa (seis nunca saíam no empacotado); as arenas contam inimigos e partidas; o boneco
  do treino não conta combo nem dupla; "fase sem perder vida" pede nenhuma queda.
- Dicas: dizem de qual jogador são (os botões do aparelho dele); cerco, caído e dois de chi cheio só na borda; a da
  cena final passa na frente; nenhuma por cima de cena, resultado ou santuário; desligar apaga a faixa.
- Cenas e resultado: depois do resultado e do santuário a luta fica parada (a próxima fase abre em 0,5 s); a última
  fase espera as iniciais; quem entra na cena do fim não ganha destaque; a Fúria não se gasta na cena.
- Sobrevivência: mapa de 36 m (os inimigos entram andando); sair pela pausa registra a partida; Fase 10 liga o modo
  sozinha; sem as melhorias do santuário. Opções: `AoMudarOpcoes` e o volume reaplicado a cada mapa.
- PC-15: a Alma Presa some com a legenda de inimigo, não a de chefe.
- Núcleo com teste; cartões PC-15, 24, 25, 27, 28, 29, 30 e 50 com as notas de montagem.

## 16/12/2026: revisões das armadilhas, do caminho, do estilo, do juntos e da pausa (PC-16, 17, 20, 21 e 26)
- Ids sem caixa: no jogo empacotado o FName guarda a caixa do primeiro registro ("Vida", "Sombra"), e as buscas por
  id das tabelas falhavam fora do editor. O núcleo compara ids sem olhar maiúsculas (`Nucleo/PDSIds.h`, com teste).
- Armadilhas: caído, levantando ou no agarrão não queima nem prende; o abismo tira do vão o monge e o chefe (e mata o
  inimigo comum que fica nele); o voo e o andar têm recargas separadas; as cenas param as armadilhas; o primeiro raio
  tem o aviso inteiro; o sino e as correntes não deixam o chefe tonto; raio e tronco longe da câmera ficam mudos.
- Caminho: recomeçar a fase ou sair dela sem vencer devolve o caminho da entrada; o "Continuar" segue a volta atual
  (`FaseDaVolta`, com migração do progresso antigo); o tonto do cenário não conta como poupado.
- Estilo: apanhar tira 20 (uma nota, nunca duas); defender não tira; a dupla não apaga a repetição; o medidor para
  nas cenas; o bônus fica na ficha e o fim de jogo também paga; a nota do treino não vale conquista.
- Juntos e pausa: só ajuda quem está livre (com a pose exposta); B perto do caído só segura; o chefe cresce com quem
  entra no meio; o caído fica na arena. Com as Opções abertas a pausa de trás não mexe; despausar esquece as teclas.
- 5450 conferências, 0 falhas; conferidor de C++ e núcleo estrito limpos. Cartões PC-16, 17, 20, 21, 26 e 62 com
  as notas de montagem.

## 16/12/2026: revisões dos chefes, do golpe final, dos poderes e da esquiva (PC-13, PC-14, PC-18 e PC-23)
- Chefes: com a proteção do Feiticeiro de pé, o chi dos monges volta a encher a cada 3 s (antes, quem gastou o chi
  na Fúria deixava a luta sem saída). O diretor fecha a câmera na cena final e no Golpe Conjunto. A cena da
  Grão-Presa paga a finalização a quem agarrou; a cena abre com todos de pé; quem entra com ela rodando fica
  intocável; o aviso de "vencido" do Feiticeiro espera a cena; O Último Sopro começa 0,8 s depois (o Conjunto acabava
  em cima do primeiro botão).
- Poderes: o "trás" sai para onde o monge olhava e o "frente" para a mira; o Bastão Eco volta à mão mesmo com o
  Shen andando (núcleo, com teste) e não sai outro com ele no ar; a fase que libera os poderes é a maior entre a
  jogada e a alcançada (arenas: a alcançada; mapa aberto direto: a do diretor); LT + RT sem chi dá o "negado".
- Esquiva: o soco do analógico direito não apaga mais a mira do esquerdo (RB virava esquiva, RT e o pulo saíam de
  lado); o direcional ignora caídos; armadilha não dá esquiva perfeita. Ficaram para o PC ver: a esquiva na escada,
  o empurrão do grito e a dica do direcional no teclado. Cartões e bíblia atualizados.

## 16/12/2026: revisões do menu, da escolha e do jogo a quatro (PC-09 e PC-10)
- Menu: o Novo jogo só grava ao começar a luta; recomeçar a fase recém-vencida volta ao que se trouxe; Apagar
  progresso guarda as teclas; Opções só reaplicam tela e qualidade quando mudam; nome e título do monge para a
  escolha; a fase abre com a entrada em "só jogo"; sem tela de falas, as cenas passam direto; log se o Fase do
  diretor não bate com o mapa aberto.
- Jogo a quatro: a escolha do menu ouve cada controle pela instância (antes só o jogador 1 conseguia agir lá). Novo
  arranjo dos controles no núcleo: quem pega o controle do jogador 1, que joga no teclado, entra com Start; com dois
  ou mais dentro, ninguém troca de aparelho até a partida acabar. Também: a conta do controle 0 no Windows, com log;
  dono certo da pausa quando um controle cai; entrar no "CONTINUAR?" traz todos; um PlayerStart por jogador.
- Cartões PC-09, PC-10, PC-17 e PC-26 atualizados (pausa no teclado dividido, HUD criada uma vez, conferências).

## 16/12/2026: pente-fino de compilação do que entrou na ponte desde 10/12
- Três revisões só de compilação nas cerca de 1800 linhas novas (corpo, lutador e inimigo; combate e projéteis;
  sangue, som, diretor e subsistema). Nenhum erro certo. Corrigido o que dependia da sorte do cabeçalho
  pré-compilado: três includes que faltavam (o movimento do personagem no diretor, o componente primitivo e o som
  no subsistema). Também: conversões de double para float explícitas, um local com o nome de um método do diretor
  e o último argumento do FindFloor por extenso. O conferidor ganhou a regra do tipo do motor usado com -> sem o
  cabeçalho que o completa (pega os dois casos no código de antes).

## 16/12/2026: revisões do Sopro com os projéteis e do Mestre Sombra com a trilha
- Mestre Sombra e chefes: a queda (anúncio, barra, câmera lenta) sai no golpe que leva o chefe ao piso, não quando
  ele some; o grito, a cena e a fuga esperam ele tocar o chão; o teleporte só aceita ponto com chão e sem parede
  (atrás ou dos lados) e desiste se não achar; o rendido deixa os monges passarem; sem segunda câmera lenta quando
  o chefe que fugiu some; o tiro do chefe dá a morte a quem o acertou por último. Trilha: a fúria do chefe acende.
- Fúria: o chi não enche nela, venha de onde vier (a bíblia já pedia); morrer ou ser finalizado acaba com ela;
  a barra tem `GetFracaoDaFuria` (passava de 100% com a Fúria mais longa).
- Projéteis: levam o multiplicador de dano (elite, Desafio do Dia, Punho de Pedra); quem se esquiva deixa o tiro
  passar; o poder de longe conta como especial no estilo; só o golpe que soltou o tiro libera emendar; luz sem
  sombra e apagada com intensidade 0 (flecha); param em portão que se mexe; a arma jogada volta fora da parede.
  O Golpe Conjunto soma o acerto aos dois monges. 5182 conferências.
- Ficaram em cartão, para conferir jogando: o raspão do tiro (PC-04), o Arqueiro sem linha de visão (PC-82) e a
  onda de pedra em rampa (PC-14).

## 15/12/2026: revisões do primeiro Play, da finalização, do sangue, do som e do diretor da fase
- Primeiro Play (PC-03): os mapas do teclado são refeitos depois de criar os jogadores; o Long é posto no mapa com
  Auto Possess Player 0 até o PC-09; aviso no log se faltar o Mapa De Controles; ABP com leitura thread-safe.
- Finalização: o par se encara e não atravessa parede; as montagens esticam à `Duracao` (aviso se a diferença
  passa de 10%); eventos `AoTerminarFinalizacao` e `AoCameraLentaDaFinalizacao`; a câmera lenta do diretor não
  briga com a da finalização. O Mestre Sombra saiu do cartão PC-12: nenhum chefe da história é finalizado.
- Sangue: o jato sai do osso, a poça espera o corpo parar, a queima é uma só, as partes não batem nas cápsulas, e
  "Sangue desligado" limpa a tela. Som: o sorteio sem repetir é um só para todos (no subsistema).
- Diretor: a câmera conta com o campo de visão (55°) e recua até todos caberem (separação máxima 18 m → 14 m;
  na arena, quem vai até a parede cabe); quem cai num buraco volta perto do grupo; ninguém entra depois do fim de
  jogo; inimigos e itens nascem no chão e dentro do mapa; tipo sem Blueprint nasce com o do Sombra; telas sem
  widget não travam a fase. 5162 conferências.
- Decisão do Felipe: o inimigo que o cenário mata (armadilha, raio, tronco) dá os pontos a quem o empurrou, o
  último monge que o acertou ou arremessou até 3 s antes (antes, de ninguém). Ficaram de fora 4 achados menores
  do sangue e do som, só possíveis; o corte do roteiro com o sangue desligado está anotado no código.

## 15/12/2026: revisão do laço do golpe, do Sombra e do agarrão antes do PC
- Duas revisões independentes de comportamento, no código nunca compilado. Corrigido no laço do golpe:
  - o chute cancelava qualquer golpe, até no preparo, e se reiniciava (malabarismo infinito com um botão). Agora,
    como no protótipo e na bíblia, golpeando o chute só sai como o segundo pisão;
  - o empurrão de chão punha o alvo "no ar" por uns quadros (mais o congelamento): o golpe seguinte, de outro monge
    ou do giro, virava malabarismo, a Fúria caía e o soco virava chute aéreo. "No ar" agora mede o chão;
  - golpe em quem esquiva, intocável ou protegido rendia combo, chi, emenda e congelamento;
  - menores: montagem de reação que sobrava ao estado, congelamento curto encurtando o longo, a malha contando como
    acerto, o morto soltando no meio do congelamento, o pulo sem a velocidade do analógico, o Shift em duas ações.
- No Sombra e no agarrão: a defesa era sorteada por quadro e subia com o fps (agora uma vez por golpe, com a chance
  do protótipo, 5150 conferências); o Sombra defendendo virava na hora para o monge e girava caído ou preso; o
  atropelo dava os pontos ao corpo voando; o arremesso para trás saía de dentro do monge; agarrar pegava o caído
  da frente em vez do de pé atrás; o preso entrava na parede; a cápsula do arremessado parava no primeiro.
- Decisões de desenho anotadas nos cartões, sem mexer: fichas de ataque 2 no total com 4 monges, alvo que não
  troca, cerco que não usa o lado sorteado (PC-05, PC-10). Poses por estado no ABP (PC-03, PC-06).

## 15/12/2026: revisão da camada do corpo antes do PC e os mortos no chão
- O PC ainda não começou (PC-01 a fazer). Uma revisão independente da ponte do corpo, que nunca foi compilada,
  não achou erro de compilação provável e achou 3 defeitos de comportamento, agora corrigidos:
  - as molas da reação ficavam no osso e, no boneco de pano, puxavam o morto de volta à pose (duro, meio em pé);
  - a cápsula ficava onde ele morreu, invisível e com colisão, e a poça de sangue nascia lá, longe do corpo;
  - o morto pelo pisão voava, contra a regra do combate ("fica no chão"). Regra no núcleo: `FPancada::NoChao`.
- Menores, também corrigidos: sem Physics Asset o morto não se solta (ficaria congelado de pé); o corpo só dorme
  depois de parar; a animação do corpo solto pausa; a investida vai com "Warp Translation" desligado (PC-86).
- Os mortos não sumiam da fase (já era assim antes da camada): na Sobrevivência, sem fim, cada um um personagem
  inteiro a desenhar. Agora o morto que sai da tela some e, na tela, passando de 8 (4 no Switch 2), o mais velho
  se desfaz (`DestinoDosMortos` no núcleo, 5145 conferências; parâmetro `Sumir` no material, opcional). O chefe
  fica. E o finalizado no chão não segura mais os monges (a cápsula de pé barrava quem passava).
- A revisão independente disso achou 2 defeitos, corrigidos: o chefe morto (ou rendido) ficava para sempre na
  Sobrevivência e no Desafio dos Quatro, que o repetem (agora o diretor o registra); e o desfazer só pegava o
  corpo, não a tampa do toco nem os efeitos presos a ele. Menores: o morto não some mais dentro do aviso de morte
  (quem bateu ainda o usava) nem antes do primeiro quadro; conta só a imagem na tela, não a sombra; o parâmetro
  de sumir é opcional (sem ele, some de uma vez). O PC-01 ganhou o caminho certo dos testes pelo `cl`.

## 14/12/2026: a camada do corpo, o canto bonito e a arte das fases (PC-22, PC-86 a PC-94)
- O Felipe respondeu "Siga" ao plano: seguimos com A, B e o caminho "linear com respiro" até ele mudar. As horas
  de PC ele deixou comigo: premissa de 8 h por semana, sem tirar do Detonauto (canto bonito em até 4 semanas;
  calendário no plano, seção 6, refeito com as horas medidas no PC-86).
- Camada do corpo: regras em `Nucleo/PDSCorpo.h` (5081 conferências) e a ponte `UPDSComponenteCorpo` (não
  compilada) no monge e no inimigo. O golpe chega ao alvo (Motion Warping), o corpo cede onde apanhou e o morto
  cai solto; tudo desliga com `pds.Corpo 0`.
- Cartões PC-86 (o canto bonito) e PC-22 (as fontes de animação lado a lado). O `CAMINHO.md` põe o canto bonito
  primeiro: 7 cartões, até 29 h 30 de PC.
- Cartões de arte das fases, que não existiam: cenário (10 h) e luz, clima e som de ambiente (6 h) de cada uma,
  PC-87 a PC-94. Os do Pátio entram na fatia vertical (o plano pede o Pátio inteiro na qualidade do canto bonito):
  até 77 h 30, perto de 10 semanas a 8 h por semana. Uma fase fecha antes da outra; a página da Steam (PC-69) passa
  a depender das 4 prontas. Os 94 cartões somam até 326 h.
- O caminho com curva e desnível (mudança C): regra no núcleo, `Nucleo/PDSCaminhoDaFase.h` (5133 conferências).
  Sem caminho, a reta de sempre. Confere quina, curva fechada, ladeira, o caminho perto de si e arena torta ou em
  ladeira. A ponte (spline no diretor) fica para quando o PC estiver compilando, antes do PC-83.

## 13/12/2026: plano de produção (proposta, espera o Felipe)
- `docs/plano-de-producao.md`: como seguir até um jogo muito bem feito e fotorrealista. Três mudanças de rumo: parar
  de criar sistema novo e compilar; provar a qualidade num "canto bonito" de 30 a 60 s antes do resto; dar forma às
  fases. Sete etapas com portão. Até ele aprovar, nenhum sistema de jogo novo na nuvem.
- Achados ao escrever: toda fase é hoje um corredor reto e plano (o diretor mede numa linha reta), e a ponte não
  tem a camada do corpo (golpe que alcança o alvo, reação física, pés firmes). PC-83 a PC-85 corrigidos: pediam
  rampa e escada em espiral.

## 12/12/2026: as fases 2 a 4 em blocos cinzas (PC-83 a PC-85)
- Nenhum cartão montava os mapas da Floresta, da Cisterna e da Torre (o PC-13 deixou as arenas "para os cartões das
  fases", que não existiam). `Tools/gerar-plantas-das-fases.py` (no CI) gera `docs/plantas-das-fases.md` das tabelas:
  onde cada onda tranca, quem vem com 1 e 4 jogadores (nenhuma passa de 8), cenas, armadilhas, relíquias e armas.
- `Data/Armadilhas.csv` ganhou a coluna `Fases` (lida e testada no núcleo: 5027 conferências). Cartões PC-83 a
  PC-85; o PC-61 e o PC-70 passam a depender deles. O conferidor de cartões reprova mapa de fase sem cartão.

## 11/12/2026: o caminho do PC e o Bruto e o Arqueiro (PC-82)
- `Tools/conferir-cartoes.py` (também no CI) confere as dependências dos cartões e gera `docs/cartoes/CAMINHO.md`:
  a ordem para o PC e as horas (fatia vertical em 9 cartões, até 35 h 30; os 81 somam até 238 h 15).
- Achou 13 dependências erradas ou sem número (ex.: conquistas dependiam do "PC-05 (menu)"; o menu é o PC-09),
  corrigidas; e que nenhum cartão montava o Bruto, o Arqueiro, a flecha e a caveira do Feiticeiro, que as ondas
  usam (sem Blueprint nasceriam invisíveis). Novo cartão PC-82; o PC-71 passa a depender dele.

## 11/12/2026: a lista de animações do jogo inteiro
- `docs/animacoes-do-jogo.md`, gerado das tabelas (`Tools/gerar-lista-de-animacoes.py`; o CI confere que está em
  dia): 144 montagens com nome `AM_`, e para cada golpe os tempos de acerto, fim do acerto e total que a animação
  tem que respeitar; as 8 finalizações em par com os instantes dos cortes; as 4 cenas finais dos chefes.

## 11/12/2026: inventário de produção
- `docs/inventario-de-producao.md`: tudo o que o jogo inteiro pede de personagens, animação (300 a 400 clipes,
  80 a 100 de destaque), cenário, efeitos, som e voz (52 falas), e as três escolhas de animação para o Felipe
  (grátis, misto recomendado, profissional). Sem preços: cotar em reais quando ele pedir.

## 11/12/2026: núcleo conferido como no compilador da Microsoft
- `Tools/conferir-nucleo-estrito.sh` (também no CI): cada cabeçalho e arquivo do núcleo compila sozinho, sem
  includes por tabela, e sem conversão implícita de número. Passou de primeira; os testes também rodam com a libc++.

## 10/12/2026: pente-fino de compilação de toda a ponte
- Três revisões só de compilação em toda a ponte (cerca de 17 mil linhas) acharam dois erros certos, corrigidos:
  `EstaIntocavel()` declarado duas vezes no combate e ponteiro fraco de tipo incompleto no subsistema da luta. O
  conferidor ganhou uma regra para cada um. Também: conversões de double para float explícitas, e a mancha de
  sangue não pede mais para destruir o dono ao sumir.

## 10/12/2026: pente-fino de compilação (PC-72 a PC-80)
- Uma revisão só de compilação no C++ da ponte achou dois prováveis erros, corrigidos: uma função de controles com
  nome que não existe na Unreal e o aviso de "ir para o fundo" na forma antiga (obsoleta desde a 5.5). O resto
  bate, pela leitura; a palavra final é da compilação no PC.

## 10/12/2026: o salvo que não se deixa ler (PC-81)
- Antes, um salvo que a plataforma não entregava valia como primeira vez, e o primeiro "salvar" gravava o padrão
  por cima do progresso. Agora o jogo tenta 3 vezes, não grava por cima e avisa; o estragado ganha uma cópia.
  4945 conferências; ponte não compilada.

## 10/12/2026: texto maior no portátil (PC-80)
- No Switch 2, quem joga pela primeira vez começa com o texto em 1,3 (tela pequena); depois vale a escolha do
  jogador. 4932 conferências; ponte não compilada.

## 09/12/2026: desenho dos botões nas opções (PC-79)
- A tela de trocar os botões mostra o desenho do aparelho do jogador (no console, só a coluna do controle). Corrigido
  o escape do texto antes de uma marca nas dicas. 4917 conferências; ponte não compilada.

## 09/12/2026: perfil portátil para o Switch 2 (PC-78)
- Revisão: todo efeito criado em C++ (jorro, queima, projéteis, armadilhas) recebe a escala; log do perfil na
  abertura. 4920 conferências.
- O jogo escolhe o perfil pela plataforma: completo no PC, PS5 e Xbox; portátil no Switch 2 (metade do sangue no
  chão, menos jatos e partículas, a mesma jogabilidade). No PC, -Perfil=portatil simula. 4899 conferências.

## 09/12/2026: confirmar onde a plataforma manda (PC-77)
- Para o Switch 2: confirmar e voltar da pausa seguem a plataforma (lá o A, à direita, confirma), sem mudar os
  golpes. Marcas {confirmar} e {voltar} para os textos de ajuda. 4883 conferências; ponte não compilada.
- Pergunta para o Felipe: no Switch 2, aceitar um Joy-Con sozinho por jogador (precisaria de um esquema de botões
  mais simples) ou pedir o par de Joy-Con ou o controle Pro? Padrão até ele decidir: pedir o par ou o Pro.

## 09/12/2026: plataformas decididas
- O Felipe decidiu: PC (Steam), PlayStation 5, Xbox Series X|S e Nintendo Switch 2 (este com perfil de qualidade
  próprio). A geração anterior fica de fora. Próximo passo dele: o cadastro nas três plataformas (`docs/consoles.md`).

## 09/12/2026: lista de golpes com os botões do aparelho e controles no console (PC-76)
- A lista de golpes da pausa traz o comando com o desenho dos botões do jogador que abriu. Fora do PC, a
  distribuição dos controles não conta com teclado: cada jogador com o controle do usuário dele. 4868 conferências;
  ponte não compilada.

## 09/12/2026: gravar sem travar e o aviso de "salvando" (PC-75)
- O progresso grava numa thread de trabalho, uma gravação de cada vez, com nova tentativa e aviso de erro; o jogo
  indo para o fundo grava na hora. Aviso de "salvando" de no mínimo 1,5 s. 4809 conferências; ponte não compilada.

## 09/12/2026: o desenho dos botões por aparelho (PC-74)
- As marcas das dicas ({soco}, {mover}...) viram o desenho do botão do aparelho de cada jogador: teclado, Xbox,
  PlayStation ou Nintendo; no console, sempre o do console. 4742 conferências; ponte não compilada; os desenhos são
  do PC (nossos até o cadastro nas plataformas).

## 09/12/2026: conquistas na plataforma e jogo suspenso (PC-73)
- As conquistas ganhas vão para a plataforma pelo Online Subsystem (Null até o AppID da Steam; nos consoles, o de
  cada um). O jogo suspenso pelo console grava e volta pausado. 4512 conferências.

## 09/12/2026: PC e consoles (PC-72)
- O Felipe decidiu lançar em PC e consoles (padrão: PS5 e Xbox Series X|S; Switch 2 a avaliar). Plano em
  `docs/consoles.md`. Feito sem o cadastro: salvo da plataforma, `Data/` dentro do pacote, menu sem "Sair" no
  console, gamerscore (1000) e troféus nas 35 conquistas. Cadastro, kits e custos esperam o Felipe. 4472 conferências.

## 09/12/2026: o prólogo, o Bruto no Pátio e os documentos em dia (PC-71)
- Comparação da bíblia, do roteiro e do plano com o código. Faltava tocar o prólogo: agora abre o Novo jogo (0.1,
  0.2, 1.1). O Pátio ganhou o Bruto (os três tipos da fatia vertical, como em `docs/animacoes.md`). Textos corrigidos: poderes por capítulo no
  roteiro, correntes e vitrais como armadilhas, fuga em fumaça, experiência compra melhorias, ondas pela distância,
  provocação fixa nos controles, dicas do Bruto e do Mestre Sombra. 4462 conferências.
- Revisão do PC-70: raízes não enroscam, a escadaria rola até o pé (até 8 degraus), o tronco joga para onde rola.

## 09/12/2026: as armadilhas que faltavam (PC-70)
- Escadaria (quem rola desce), troncos rolando no relógio do raio, correntes que enroscam, vitral que quebra e o
  círculo do ritual saíram das "ideias para depois" da bíblia: núcleo, tabela e ponte. 4451 conferências.

## 09/12/2026: revisão do PC-68
- O quique na parede agora acontece de verdade: limite de 3 m/s (o terceiro soco chega), volta à altura do
  malabarismo, esfera em vez de linha; dá pontos e estilo a quem lançou; só o chute aéreo crava. 4423 conferências.

## 09/12/2026: página da Steam (PC-69)
- Rascunho dos textos da loja em `docs/steam/pagina.md` (descrições, etiquetas, conteúdo adulto, capturas, roteiro
  do trailer). Preço e taxa do Steam Direct esperam o Felipe. O cartão PC-69 faz capturas, trailer e requisitos.

## 09/12/2026: revisão do PC-67 e núcleo do quique (PC-68)
- A IA que segura um golpe agora insiste na defesa (antes a guarda dela nunca quebrava); o monge que segura a defesa
  volta a defender depois da quebra; o boneco de treino não conta para a conquista. 4422 conferências.
- Quique na parede e no chão (PC-68): núcleo em `Nucleo/PDSQuique.*`, ponte escrita (não compilada).

## 09/12/2026: postura e guarda quebrada (PC-67)
- Cada golpe defendido enche a postura; cheia, a guarda quebra e quem defendia fica aberto. Vale para monges e
  inimigos; aparar zera. Conquista "Quebra-Muralha" (agora 35) e dica (textos em **rascunho**). Núcleo em
  `Nucleo/PDSPostura.*`, 4400 conferências; ponte não compilada.

## 09/12/2026: revisão do PC-66
- O pisão não é cancelado por quem martela o chute, o segundo sai emendando; cone de 35° e 90 cm para o lado (a
  caixa do acerto alcança); não lança em dupla, não usa a arma, arranca perna (é do pé). 4388 conferências.

## 09/12/2026: pisão (PC-66)
- Parado, com um inimigo caído à frente, o chute vira pisão: só pega quem está no chão, duas vezes por queda, sem
  levantar nem empurrar; quem morre fica no chão. `long.pisao` e `shen.pisao` em `Data/Golpes.csv`, núcleo em
  `Nucleo/PDSPisao.*`, 4385 conferências; ponte não compilada.

## 09/12/2026: revisão do PC-65
- Quem é aparado toca a animação de atingido; o chefe protegido não cambaleia; o projétil aparado não conta como
  acerto. Não há golpe de chefe imbloqueável: os textos que falavam dele foram corrigidos.

## 09/12/2026: aparar (PC-65)
- Defender no instante em que o golpe chega apara: sem dano, chi, quem bateu cambaleia e abre o contra-ataque.
  Conquista "Mão de Seda" (agora 34), dica e linha na lista de golpes (textos em **rascunho**). Núcleo em
  `Nucleo/PDSAparar.*`, 4363 conferências; ponte não compilada.

## 09/12/2026: revisão do PC-63/64
- O item "Modo Aprendiz" acha o controle pelo ID e não desliga nada quando o dono não está na escolha; queda com o
  Aprendiz não conta para a oferta. Legendas: o chefe não ganha linha dupla, desligar limpa a tela. 4339 conferências.

## 09/12/2026: Modo Aprendiz na pausa (PC-64)
- A pausa ganhou o item "Modo Aprendiz" (liga e desliga o do dono da pausa na hora; vale nas fases seguintes) e,
  depois de 3 quedas na fase, a dica oferece a ajuda. Texto da dica em **rascunho**. 4338 conferências; ponte não
  compilada.

## 09/12/2026: legendas de som (PC-63)
- Opção de acessibilidade (desligada por padrão): o som que avisa de algo fora da tela vira texto no canto, com o
  lado ("◀ [passos se aproximando]"). Até 3 linhas por prioridade. Núcleo em `Nucleo/PDSLegendasDeSom.*`, tabela
  `Data/LegendasDeSom.csv` (textos em **rascunho**), 4322 conferências; ponte não compilada.

## 09/12/2026: revisão do PC-61/62
- O "Continuar" de um Caminho do Mestre interrompido pulava para a fase 4 (agora guarda a fase da volta); o selo do
  HUD usa `MestreNestaFase`. Relíquias: o Blueprint já vê o `bJaAchada`, quem está em cima pega na hora, o `Id` não
  diferencia maiúsculas e um `Id` errado avisa; o "Elo Partido" virou "Elo Gasto". 4289 conferências.

## 09/12/2026: revisão do PC-59/60
- O aviso pelas costas agora vale para o projétil (o alcance é o voo) e para a investida (soma o avanço); o controle
  para de vibrar ao trocar de mapa e na pausa, e o golpe aguentado sem dano não vibra.

## 09/12/2026: Caminho do Mestre (PC-62)
- Novo jogo + depois de vencer a história: melhorias e experiência guardadas, inimigos com 35% mais vida e 25% mais
  dano, mais elites, final recomeçando; só nas fases da história. Conquista "Mestre do Templo" (agora 33). Núcleo em
  `Nucleo/PDSCaminhoDoMestre.*`, 4283 conferências; ponte não compilada.

## 09/12/2026: relíquias escondidas (PC-61)
- Duas relíquias por fase da história, fora do caminho, guardadas no progresso e lidas numa aba do bestiário; a
  conquista "Guardião da Memória" (agora 32). Núcleo em `Nucleo/PDSReliquias.*`, 4267 conferências; ator
  `APDSReliquia`, ponte não compilada. Os 8 textos de `Data/Reliquias.csv` são **rascunho** à espera do Felipe.

## 09/12/2026: aviso de golpe pelas costas (PC-60)
- No cerco de 360°, o inimigo que prepara um golpe pelas costas de um monge acende uma marca no chão em volta dele,
  apontando para o inimigo e enchendo até a hora do acerto (até 3). Núcleo em `Nucleo/PDSAvisoDeGolpe.*`, 4247
  conferências; ponte não compilada; a marca em si (decal) é do PC.

## 09/12/2026: revisão do PC-57/58
- A câmera lenta curta vinha logo depois da do chefe e podia deixar o mundo lento na tela de resultado e no
  santuário: agora o relógio anda neles e a curta não vem depois da do chefe. No Continuar: quem entra de pé
  durante a contagem fecha a tela; sair para o menu no meio registra o fim de jogo; cena não abre por cima; quem
  continuou não ganha "fase sem morrer" e a experiência da fase conta do zero. Pendência para o Felipe no PC-58: o
  "Recomeçar fase" devolve os pontos de antes do Continuar.

## 09/12/2026: vibração do controle (PC-59)
- A opção "vibração" existia, mas nada vibrava. Agora cada controle sente o próprio monge (acerto, golpe levado,
  queda, finalização, agarrão, arremesso, esquiva perfeita, Fúria), com dois motores e até 4 pulsos misturados,
  escala da opção e silêncio na pausa. Núcleo em `Nucleo/PDSVibracao.*`, 4234 conferências; ponte não compilada.

## 09/12/2026: "Continuar?" (PC-58)
- Na história e na fase avulsa, o grupo todo sem vidas vê "CONTINUAR?" com 10 s de contagem; o Start de qualquer um
  traz todos de volta ali mesmo, de vida cheia e vidas do começo, com os pontos zerados. Sobrevivência e Desafio
  dos Quatro acabam direto. Núcleo em `Nucleo/PDSContinuar.*`, 4204 conferências; ponte não compilada.

## 09/12/2026: câmera lenta do fim (PC-57)
- Revisão do PC-55/56: frases de carregamento que adiantavam o capítulo trocadas (a fase 1 só conta o prólogo); a
  tela não volta com frase velha num carregamento fora de `AbrirFase`; provocar larga o levantar, para o gesto
  quando é cortado e é cortado também por golpe aguentado na Fúria; armadilha de prender pega quem provoca.
- O chefe que cai: mundo 4× mais lento e a câmera dando uma volta de 70° perto dele por 2,4 s, com a fase esperando;
  o último inimigo de cada arena: câmera lenta curta. Respeita a opção "câmera lenta" e não briga com a da esquiva
  e a da finalização. Núcleo em `Nucleo/PDSCameraLenta.*`, 4189 conferências; ponte não compilada.

## 09/12/2026: provocação (PC-56)
- Botão novo (direcional para baixo; T): o monge chama os até 4 inimigos mais perto (chefe não), para proteger o
  caído enquanto outro o levanta; aguentar o gesto até o fim rende 12 de chi, recarga de 8 s. Estado novo
  `Provocando`, a dica `provocar`, uma frase de carregamento e a conquista "Isca de Sombras" (agora 31). 4164
  conferências; ponte não compilada. Textos da dica e da conquista: rascunho à espera do Felipe.

## 09/12/2026: tela de carregamento (PC-55)
- Entre as fases, o nome da fase e uma frase de `Data/Carregamento.csv` (história sem spoiler ou conselho), sem
  repetir a última, pelo MoviePlayer (só no jogo empacotado). As 28 frases são **rascunho** à espera do Felipe.
  4143 conferências; ponte não compilada (`Build.cs` ganhou MoviePlayer, UMG, Slate e SlateCore).
- Revisão do PC-53/54, da pausa e do QuemFala: a vista do modo foto não andava com o jogo pausado (agora o tick
  completo pausado), o teclado sem cima e baixo no painel (R e F), o teclado dividido, a varredura dentro de parede;
  o mudo não reaplica mais a janela e a qualidade; o tremor vai sempre para a vista desenhada (a do jogador 1); o
  nome de quem fala ignora a caixa do FName.

## 09/12/2026: modo foto (PC-54)
- A pausa ganhou "Modo foto": o dono solta a câmera (até 15 m do grupo, sem atravessar parede nem o chão), com
  campo de visão, desfoque, foco, 6 filtros e vinheta; um botão esconde o painel. A câmera e a pós-produção voltam
  como estavam ao sair. Núcleo em `Nucleo/PDSModoFoto.*`, 4063 conferências; ponte não compilada.

## 09/12/2026: auditoria dos dados e a conquista dos vasos
- Cruzei as tabelas com o roteiro e a bíblia: tudo se referencia certo; acertados só textos. A dica da Fúria (é
  segurar e apertar o especial), a "estrela" do Arqueiro que os monges não têm, os trajes de chefe trocados de tema,
  correntes e vitrais do roteiro (só cenário), e o nome de quem fala na legenda (`Data/QuemFala.csv`; wu, kuro e
  almas não tinham nome). A coluna Arma de `Lutadores.csv` é lida e não usada (fica para a arte dos monges).
- Conquista nova, Oleiro Desastrado (30 vasos): agora são 30. 3992 conferências.

## 09/12/2026: pausa ao perder o foco e a tecla de mudo
- Como no protótipo, um alt-tab no meio da luta pausa (`PausarPorFoco`, testado; o modo de luta olha o foco 4 vezes
  por segundo, fora do editor) e M cala o som (`AlternarMudo`, sem mexer nos volumes guardados). Entraram no PC-26.

## 09/12/2026: PC-53 na nuvem (anúncios, clarões e tremores) e a revisão do PC-51 e do PC-52
- Uma varredura do protótipo contra o 3D achou o que faltava na tela: os textos do golpe e do combo, os clarões, os
  tremores do chefe, o aviso do especial sem chi. Núcleo `Nucleo/PDSAnuncios.*`, testado; a ponte anuncia pelo
  subsistema da luta. 3933 conferências.
- Corrigido da revisão: uma local escondendo membro (não compilaria; o conferidor ganhou a regra); a câmera fugia
  sem ninguém vivo dentro de um trecho; o pergaminho do vaso curava quem estava colado; inimigo empacava no vaso; o
  olhar guardado falhava girando o analógico; o vizinho do teclado não escolhia no santuário.
- Para o Felipe decidir: no protótipo a vida dos inimigos cresce 15% por fase; no 3D só as elites e a dificuldade
  mudam a vida. Fica como está até ele dizer. Também ficou de fora o
  congelamento do mundo inteiro no acerto (no 3D só quem bate e quem apanha congelam, pensando em 4
  jogadores).

## 09/12/2026: PC-52 na nuvem (câmera da arena e trechos)
- A câmera recua e olha mais de cima na arena trancada, com os inimigos do cerco no quadro; os trechos de câmera
  (`APDSTrechoDaCamera`) fazem os "trilhos por trecho" da bíblia. 3903 conferências. Com isto, a varredura da
  bíblia contra o código não tem mais buraco aberto na nuvem.

## 09/12/2026: PC-51 na nuvem (vasos quebráveis)
- Os vasos do protótipo voltam: núcleo `Nucleo/PDSVasos.*`, testado, e `APDSVaso` (vaso e urna). Golpe e poder do
  monge quebram; o item cai pelo diretor. Dos buracos da varredura da bíblia, falta só a câmera da arena.

## 09/12/2026: revisão do PC-48 ao PC-50
- Corrigido: a vaga de 90° do cerco caía entre a câmera e o monge (a Unreal é canhota); no santuário só o jogador
  com o foco da interface conseguia seguir (agora agarrar segue, soco compra e o direcional escolhe, por monge); o
  menu não tinha Placar nem Trajes, que o PC-36 e o PC-37 pediam.

## 09/12/2026: o "trás + RT" do poder
- O monge vira para a mira a 900°/s, então o poder "para trás" quase nunca saía. O núcleo agora lembra para onde
  ele olhava quando o analógico foi para o lado novo e usa esse olhar por 0,4 s (`FOlharAntesDaMira`). A finalização
  não tinha o problema (compara com a direção do inimigo agarrado). Conferir no PC junto do PC-18. 3836 conferências.

## 09/12/2026: PC-50 na nuvem (santuário entre as fases)
- Núcleo `Nucleo/PDSSantuario.*`, testado; o diretor abre o santuário depois do resultado e a próxima fase espera
  todos seguirem (ou 2 minutos). As compras usam a loja do PC-17. 3826 conferências.

## 09/12/2026: PC-49 na nuvem (cerco de 360°)
- Núcleo `Nucleo/PDSCerco.*`, testado: vagas em volta do monge, cada inimigo na mais perto. O cerco segue a câmera
  (antes era o X do mundo, fixo). 3813 conferências.

## 09/12/2026: PC-48 na nuvem (menu completo) e a bíblia comparada com o código
- Uma varredura da bíblia contra o código achou 9 diferenças. Corrigidas na nuvem: a Fúria e o Couraçado eram
  interrompidos; a esquiva andava cerca de 1 m em vez de 380 cm; pulo, Fúria e direcional não adiantavam a fala; o
  menu só tinha 4 itens (PC-48, com a Sala de Treino, que não tinha entrada). Ficam para os próximos cartões: o
  cerco só por dois lados; a câmera que não se afasta na arena; o "para trás" do poder e da finalização difícil de
  sair; o santuário entre as fases; os vasos quebráveis do protótipo.

## 09/12/2026: PC-47 na nuvem (correr e investida)
- Achado: no 3D o monge não corria (andar fixo, coluna Corrida sem uso) e a investida dos monges não tinha botão.
  Núcleo `Nucleo/PDSCorrida.*`, testado; a ponte acerta a velocidade a cada quadro (Fúria incluída). 3622
  conferências.

## 09/12/2026: PC-46 na nuvem (lista de golpes)
- Núcleo `Nucleo/PDSListaDeGolpes.*`, testado: a lista da pausa por monge, com poderes e finalizações tirados das
  tabelas deles e o resto de `Data/ListaDeGolpes.csv` (texto em **rascunho**). 3599 conferências. Achado: a
  investida do Long e do Shen está na tabela, mas nenhum botão a dispara (só a IA dos inimigos usa).

## 09/12/2026: revisão da ponte dos PC-42 a PC-44
- 7 achados corrigidos: créditos parados na segunda abertura e a posição da lista; estatísticas perdidas ao sair
  pela pausa ou fechar o jogo; fase 4 avulsa tocava o final; câmera lenta tirava tempo jogado; avulsa gravava
  recorde de pontos; a lista de fases lia o disco a cada avaliação.

## 09/12/2026: PC-45 na nuvem (ataque em dupla)
- Núcleo `Nucleo/PDSDupla.*`, testado: dois monges alternando no mesmo inimigo ganham dano e, no quarto golpe,
  lançam. Destaque "Dois Punhos" e conquista "Irmãos de Templo" (29 conquistas). 3483 conferências.

## 09/12/2026: PC-44 na nuvem (escolher fase)
- Núcleo `Nucleo/PDSEscolherFase.*`, testado: rejogar uma fase liberada em partida avulsa, que não mexe na
  história, no final, na experiência nem no placar; tempo e medalha valem. 3459 conferências.

## 09/12/2026: revisão da ponte dos PC-39 a PC-41
- 6 bugs corrigidos: arma arremessada sumia em inimigo colado; com arma, o agarrar não finalizava o tonto; arma não
  era pega com alguém na frente; vencer o Desafio dos Quatro não encerrava a partida; "tentar de novo" levava as
  iniciais abertas; inimigo sem tabela sem a velocidade do desafio do dia. Mais 4 ajustes menores.

## 09/12/2026: PC-43 na nuvem (estatísticas)
- Núcleo `Nucleo/PDSEstatisticas.*`, testado: as linhas da tela do menu, com o texto em português. 3447
  conferências. Achado: tempo jogado, itens e quedas existiam no progresso, mas a ponte nunca somava; agora soma.

## 09/12/2026: PC-42 na nuvem (créditos)
- Núcleo `Nucleo/PDSCreditos.*`, testado: a equipe em `Data/Creditos.csv` (o Felipe confere o próprio nome) e os
  créditos de terceiros gerados de `docs/licencas.csv` por `Tools/gerar-creditos.py`; o teste falha se o gerado
  ficar atrasado. 3412 conferências. A instância entrega a lista e rola.

## 09/12/2026: PC-41 na nuvem (Desafio dos Quatro)
- Núcleo `Nucleo/PDSDesafioDosQuatro.*`, testado: os quatro chefes em sequência na arena, liberado depois de vencer
  a história; descanso que cura 35%; vale só o tempo de luta. Conquista "Os Quatro Mestres" (28 conquistas). 3395
  conferências. A instância abre e guarda o recorde; o diretor da arena roda o modo.

## 09/12/2026: PC-40 na nuvem (bestiário)
- Núcleo `Nucleo/PDSBestiario.*`, testado: 11 fichas em `Data/Bestiario.csv` (descrição e dica em **rascunho**,
  para o Felipe aprovar), reveladas na primeira derrota e com a dica depois de algumas; derrotas no progresso.
  Conquista "Conheça o Inimigo" (27 conquistas). 3265 conferências. A instância anota e entrega as fichas à tela.

## 09/12/2026: PC-39 na nuvem (armas do cenário) e correções da ponte
- Núcleo `Nucleo/PDSArmas.*`, testado: 6 armas em `Data/Armas.csv` com usos, alcance, arremesso e as fases de cada
  uma; o inimigo comum larga uma arma da fase 8% das vezes. Conquista "Tudo Serve" (26 conquistas). 3232
  conferências. Ponte: `APDSArmaNoChao`; o agarrar pega e arremessa.
- A revisão da ponte dos PC-34 a PC-38 achou 6 problemas, corrigidos: teclas padrão vazias no menu (instância tem
  `LutadorDasTeclasPadrao`), cópias de mapa que ficavam no jogador, gatilhos perdidos na tecla trocada, edição de
  iniciais que passava de partida, recorde do desafio na virada do dia, elite sem efeito no inimigo sem tabela.

## 09/12/2026: relatório de balanço
- `Tools/gerar-balanco.sh` escreve `docs/balanco.md` com as regras do núcleo e as tabelas: vida, sequências de socos
  para derrubar e dano no monge de cada inimigo, por dificuldade, Aprendiz, elites e chefes por tamanho do grupo.
  Gerar de novo depois de mexer nas tabelas.
- Para o PC olhar jogando: o Bruto Veterano pede 11 sequências do Long (talvez demais); o Aprendiz no Normal apanha
  quase como o Fácil; o Gigante sozinho pede 27 sequências.

## 09/12/2026: PC-38 na nuvem (desafio do dia)
- Núcleo `Nucleo/PDSDesafioDoDia.*`, testado: 8 modificadores em `Data/Modificadores.csv`, dois por dia sorteados
  pela data (nunca do mesmo grupo), efeito somado, recorde do dia, conquista "Todo Dia" (25 conquistas).
  2797 conferências. A instância abre o modo; o diretor aplica nos inimigos.
- Conferidor: regra nova (a ponte precisa incluir o cabeçalho do núcleo de cada `PDS::Regras::Tipo` que usa).
  0 erros em 101.

## 08/12/2026: PC-37 na nuvem (placar local)
- Núcleo `Nucleo/PDSPlacar.*`, testado: os dez melhores da história e da Sobrevivência, empate a favor de quem chegou
  antes, iniciais letra por letra (A a Z, 0 a 9), placar no progresso. 2736 conferências. A instância anota a
  vitória, o fim de jogo e a Sobrevivência. Conferidor: 0 erros em 99.

## 08/12/2026: PC-36 na nuvem (trajes)
- Núcleo `Nucleo/PDSTrajes.*`, testado: 7 trajes por monge em `Data/Trajes.csv`, liberados por conquistas, escolha
  por jogador passando só pelos liberados. 2698 conferências. A instância monta a galeria (trajes de final escondido
  ficam "???"); o diretor veste no começo da fase. Conferidor: 0 erros em 97.

## 08/12/2026: PC-35 na nuvem (trocar os botões) e revisão da ponte do PC-29 ao PC-33
- Núcleo `Nucleo/PDSControles.*`, testado: 7 botões em 4 perfis, troca que permuta, teclas recusadas, teclado
  dividido sem invadir o outro lado, progresso só dos perfis mudados. 2640 conferências. O lutador monta uma cópia
  do mapa com as teclas. Conferidor: 0 erros em 95.
- Revisão da ponte do PC-29 ao PC-33: o recorde de pontos da fase somava as fases anteriores, e o especial de vários
  acertos contava duas vezes no treino (o desafio shen8 ficava impossível). Os dois corrigidos.

## 08/12/2026: PC-34 na nuvem (inimigos de elite)
- Núcleo `Nucleo/PDSElites.*`, testado: 4 elites em `Data/Elites.csv`, chance por fase, onda e dificuldade, no
  máximo 2 por onda, conquista "Caçador de Elites" (24 conquistas). 2468 conferências. O diretor sorteia, o inimigo
  aplica, o combate multiplica o dano. Conferidor: 0 erros em 93.

## 08/12/2026: PC-33 na nuvem (tempo e medalhas por fase)
- Núcleo `Nucleo/PDSMedalhas.*`, testado: metas em `Data/Medalhas.csv`, medalha do tempo, recorde por fase no
  progresso, conquista "Ouro em Tudo" (23 conquistas). 2433 conferências. O diretor conta o tempo de luta e avisa
  `AoTempoDaFase` antes do resultado. Conferidor: 0 erros em 91.

## 08/12/2026: PC-32 na nuvem (modo Aprendiz)
- Modo Aprendiz por jogador na escolha: apanha 40% menos, mais chi, mais folga na esquiva perfeita; só para ele.
  2405 conferências. Ponte na instância, no diretor e no combate. Conferidor: 0 erros em 89.

## 08/12/2026: PC-31 na nuvem (desafios de combo)
- Núcleo `Nucleo/PDSDesafios.*`, testado: 8 desafios por monge em `Data/Desafios.csv`, janela entre passos, eco,
  progresso, conquista "Mestre do Treino". 2390 conferências. Ponte: `APDSSalaDeTreino` com um ouvinte por monge.
  Conferidor: 0 erros em 89.

## 08/12/2026: PC-30 na nuvem (acessibilidade) e revisão da ponte do PC-23 ao PC-28
- Núcleo `Nucleo/PDSAcessibilidade.*`, testado: paleta para daltonismo conferida por simulação, forma de cada
  jogador, tamanho do texto, clarões, câmera lenta e vibração no progresso. 2286 conferências.
- Revisão da ponte do PC-23 ao PC-28 por um leitor: uma declaração faltando no subsistema, um include faltando no
  inimigo e a cena do começo que fazia os monges parecerem chegar atrasados; tudo corrigido, e duas regras novas no
  conferidor. Conferidor: 0 erros em 85.

## 08/12/2026: PC-29 na nuvem (modo Sobrevivência)
- Núcleo `Nucleo/PDSSobrevivencia.*`, testado: ondas sem fim por orçamento, `Data/Sobrevivencia.csv`, chefe de 5 em
  5 em rodízio, no máximo 8 vivos, recorde no progresso, conquista "Inabalável". 2263 conferências. O diretor roda o
  modo com `bSobrevivencia`; a arena é a linha 10 de `Data/Fases.csv`. Conferidor: 0 erros em 83.

## 08/12/2026: PC-28 na nuvem (resultado da fase)
- Núcleo `Nucleo/PDSResultado.*`, testado: ficha de cada monge, dez destaques em `Data/Destaques.csv` (um por monge,
  sem empate, só com 2 ou mais), tela que espera todos. 992 conferências. Ficha contada no combate e no diretor;
  a tela vem depois da cena do fim. Conferidor: 0 erros em 81.

## 08/12/2026: PC-27 na nuvem (cenas da história com legendas)
- Núcleo `Nucleo/PDSHistoria.*`, testado: `Data/Cenas.csv` (18 cenas) e `Data/Falas.csv` (rascunho das falas, para
  o Felipe aprovar), adiantar e pular. 965 conferências. O diretor toca as cenas no começo, no chefe, na
  transformação e no fim. Conferidor: 0 erros em 79.

## 08/12/2026: PC-26 na nuvem (pausa)
- Núcleo `Nucleo/PDSPausa.*`, testado: dono da pausa, menu, pergunta com o Não marcado, controle caído. 865
  conferências. Ponte no modo de luta e no controle do jogador. Conferidor: 0 erros em 77.

## 08/12/2026: PC-25 na nuvem (dicas que ensinam jogando)
- Núcleo `Nucleo/PDSDicas.*`, testado: 16 dicas em `Data/Dicas.csv`, fila com prioridade e respiro, vezes vistas no
  progresso, opção de desligar. 843 conferências. Quinze gatilhos ligados na ponte. Conferidor: 0 erros em 75.

## 08/12/2026: PC-24 na nuvem (conquistas) e revisão da ponte
- Núcleo `Nucleo/PDSConquistas.*`, testado: 20 conquistas em `Data/Conquistas.csv`, guardadas no progresso. 806
  conferências. Ponte na instância e medidas ligadas no combate, no diretor, no subsistema e no chefe.
- Revisão da ponte inteira por três leitores: dois includes faltando (UWorld no lutador, material no sangue), o mapa
  de entrar dos jogadores 2 a 4 e duas sombras de nome, tudo corrigido. Conferidor com regra nova (GetWorld()-> sem
  Engine/World.h): 0 erros em 73.

## 08/12/2026: PC-23 na nuvem (golpe final de cada chefe)
- Núcleo `Nucleo/PDSGolpeFinal.*`, testado: cena de botões no tempo no fim de cada chefe, cooperativa, com
  `Data/GolpesFinais.csv`. 782 conferências.
- O chefe roda a cena e os botões dos monges vão para ela. Conferidor: 0 erros em 71. PC-22 segue reservado para
  comparar fontes de animação.

## 08/12/2026: PC-21 na nuvem (juntos é melhor)
- Núcleo `Nucleo/PDSJuntos.*`, testado: levantar o companheiro caído sem vidas e a vida do chefe pelo número de
  monges. 742 conferências.
- Diretor levanta e escala o chefe; lutador registra o B segurado. Conferidor: 0 erros em 69 (e duas regras novas
  nele). Comparar fontes vira PC-22.

## 08/12/2026: PC-20 na nuvem (nota de estilo)
- Núcleo `Nucleo/PDSEstilo.*`, testado: valor das ações, perda na repetição, queda parado e ao apanhar, notas e
  bônus. 728 conferências.
- Medidor no combate, bônus pago pelo diretor no fim da fase. Conferidor: 0 erros em 67. Comparar fontes vira PC-21.

## 08/12/2026: PC-19 na nuvem (trilha e som do golpe)
- Núcleo `Nucleo/PDSSom.*`, testado: camadas da trilha pela situação da luta, camadas do som do golpe, kiai e
  sorteio sem repetir. 703 conferências.
- `UPDSComponenteSom` nos lutadores e `UPDSComponenteTrilha` no diretor. Conferidor: 0 erros em 65. Comparar fontes
  vira PC-20.

## 08/12/2026: PC-18 na nuvem (esquiva e golpe direcional)
- Núcleo `Nucleo/PDSEsquiva.*`, testado: passo com invulnerabilidade, esquiva perfeita com contra-ataque, peteleco
  no analógico e alvo no cone. 673 conferências.
- Estado `Esquivando`, esquiva no RB com direção, `AcaoDirecional` no lutador. Conferidor: 0 erros em 59. Comparar
  fontes vira PC-19.

## 08/12/2026: PC-17 na nuvem (os dois finais e o santuário)
- `Data/Melhorias.csv` e núcleo `Nucleo/PDSCaminho.*`, testado: finalizados e poupados, o final (empate dá
  Disciplina, até o Felipe decidir), experiência e melhorias por monge, gravadas no progresso. 644 conferências.
- Ponte na instância do jogo, no diretor e no combate. Conferidor: 0 erros em 56. Comparar fontes vira PC-18.

## 08/12/2026: PC-16 na nuvem (armadilhas do cenário)
- `Data/Armadilhas.csv` e núcleo `Nucleo/PDSArmadilha.*`, testado: voo e andando, recarga, sino, raio com aviso e
  estilo para quem jogou. 601 conferências.
- Ponte: `APDSArmadilhaDoCenario`, e no combate `Atordoar`, `Prender` e `GetQuemMeJogou`. Conferidor: 0 erros em 54.
  Comparar fontes vira PC-17.

## 08/12/2026: PC-15 na nuvem (inimigos das fases) e exportador aposentado
- Lobo-Raiz (floresta), Alma Presa (poço) e Guarda da Torre (torre) em `Lutadores.csv`, `Golpes.csv` e nas
  ondas. 574 conferências.
- As tabelas de `Data/` são a fonte desde hoje: o exportador do protótipo se aposentou e saiu do CI (CLAUDE.md).

## 08/12/2026: PC-14 na nuvem (poderes e Fúria)
- `Data/Poderes.csv` e `Data/GolpesDosPoderes.csv`; núcleo `Nucleo/PDSPoderes.*`, testado: três poderes por monge
  pela direção, liberados por capítulo, e a Fúria (LT + RT). Projétil que atravessa e que volta. 565 conferências.
- Ponte no combate, no projétil e no lutador (`AcaoFuria`). Conferidor: 0 erros em 49. Comparar fontes vira PC-15.

## 08/12/2026: PC-13 na nuvem (chefes das fases)
- `Data/Chefes.csv` e `Data/GolpesDosChefes.csv`; núcleo `Nucleo/PDSChefe.*`, testado: fúria aos 50% com grito,
  fim de cada chefe pela história (Mestre Sombra foge, Grão-Presa morre, Gigante se rende, Feiticeiro renasce e
  ergue a proteção), corpo de pedra e de sombra no sangue, e o Golpe Conjunto. 513 conferências.
- Ponte: etapas no `APDSInimigo`, piso de vida e proteção no combate, Conjunto no subsistema. Conferidor: 0 erros
  em 47. O Mestre Sombra agora foge em vez de ser finalizado. Comparar fontes vira PC-14.

## 08/12/2026: PC-12 na nuvem (finalizações)
- `Data/Finalizacoes.csv`: 4 finalizações por monge (parado, frente, trás, chi), cada uma um roteiro com cortes,
  morte e câmera lenta. Núcleo `Nucleo/PDSFinalizacao.*`, testado: leitura, comando pela direção, escolha (chefe só
  as marcadas), pontos e roteiro. 431 conferências.
- Componente de combate roda o roteiro, toca as montagens em par e liga a câmera lenta; o sangue arranca a parte que
  o roteiro manda e a de fogo queima. Conferidor: 0 erros em 44. Cartão PC-12; comparar fontes vira PC-13.

## 08/12/2026: PC-11 na nuvem (sangue e desmembramento)
- Núcleo `Nucleo/PDSSangue.*`, testado: natureza do golpe (pancada, corte, fogo), sangue por acerto, desmembramento
  de inimigo que morre (pé → perna, mão → braço, corte às vezes a cabeça, finalização sempre a cabeça, chefe só na
  finalização), limites de partes e manchas. `FAcertoEntrada` ganhou natureza, pé e especial. 384 conferências.
- `UPDSComponenteSangue` em todo lutador e inimigo: jatos, manchas, poça, roupa suja, queimado, osso escondido,
  parte voando, tampa e jorro no toco. Subsistema tira as partes e manchas mais antigas. Conferidor: 0 erros em 41.

## 08/12/2026: PC-10 na nuvem (até 4 na mesma tela)
- Decisões novas do Felipe em `CLAUDE.md`: até 4 jogadores na mesma tela; sensação de *Shaolin Monks* como
  referência (sem copiar nada de MK); muito realismo e efeito; bastante sangue e desmembramento, desligável.
- Núcleo: `Nucleo/PDSCamera.*` (câmera do grupo, grupo junto, entrada no meio da fase), escolha para 4, repartição
  dos controles, um inimigo a mais por jogador. 349 conferências, 0 falhas.
- Ponte: `APDSControleDoJogador`, modo de luta com 4 jogadores locais e entrada com Start, câmera única no diretor,
  teclado dividido no lutador; os mapas de controle passaram para `NotifyControllerChanged`. Conferidor: 0 erros em
  37 arquivos.

## 08/12/2026: PC-09 na nuvem (menu e escolha do monge)
- Núcleo `Nucleo/PDSProgresso.*`, testado: progresso em texto tolerante (qualquer arquivo vira progresso válido),
  fase alcançada, recorde, dificuldade, opções, estatísticas; itens do menu; escolha dos dois monges; o que passa
  de uma fase para a outra. `Data/Fases.csv` com a coluna `Mapa`. 305 conferências, 0 falhas.
- `UPDSInstanciaDoJogo` (GameInstance no `DefaultEngine.ini`), `APDSModoDeLuta` (monge escolhido em campo); o diretor
  passa de fase, guarda recorde e devolve vidas/chi/pontos na fase seguinte. Conferidor: 0 erros em 33 arquivos.
- Conserto: a vida dos inimigos agora segue a dificuldade (antes ignorava); o tremor respeita a opção.

## 08/12/2026: PC-08 na nuvem (a fase)
- Regras da fase no núcleo (`Nucleo/PDSFase.*`), testadas: ondas por distância, arena trancada centrada nos
  jogadores, inimigo a mais com dois jogadores, conclusão no fim; vidas, renascer, fim de jogo; itens (chá e
  pergaminho). Tabela nova `Data/Fases.csv` (comprimento das fases). Leitor de CSV comum (`LerCsv`).
  261 conferências, 0 falhas.
- `APDSDiretorDaFase`, `APDSItem`; componente com `Renascer`, `GanharPontos` e intocável. Pontos por inimigo
  derrotado (a finalização não paga duas vezes). Conferidor: 0 erros em 27 arquivos.
- `CLAUDE.md` regra 3: as tabelas são lidas na hora do Play (não são DataTable) e o empacotado leva `Data/`.

## 08/12/2026: PC-07 na nuvem (os chefes)
- Regras dos chefes no núcleo, testadas: teleporte depois de N golpes que passam (Mestre Sombra 3, Feiticeiro 2),
  invocação aos 66% e 33% (Feiticeiro), pausa depois de sumir. 190 conferências, 0 falhas.
- `APDSInimigo` com o poder de chefe antes do cérebro comum, eventos para fumaça e som, invocados por classe;
  subsistema anuncia o chefe para a barra de vida; `Recompor` no componente. Conferidor: 0 erros.
- Cartão PC-07: a luta contra o Mestre Sombra e um ensaio da invocação do Feiticeiro.

## 08/12/2026: PC-06 na nuvem (o agarrão)
- Regras do agarrão no núcleo, testadas: botão único (finaliza o tonto, agarra, ou soca no vazio), joelhada,
  arremesso que atropela, queda, finalização (pontos e chi cheio). 168 conferências, 0 falhas.
- Mudança em relação ao protótipo: a quarta joelhada vira arremesso (lá a joelhada repetia sem fim).
- Componente com 6 estados novos e `PDSComponenteCombateAgarrao.cpp`; `APDSLutador` com `AcaoAgarrar` e a mira do
  arremesso pelo analógico. `RegistrarAcertoDeProjetil` virou `RegistrarAcertoSemChi`. Conferidor: 0 erros.
- Finalização deste cartão é provisória; a de verdade terá cartão próprio.

## 08/12/2026: PC-05 na nuvem (o Sombra luta de volta)
- Cérebro do inimigo no núcleo (`Nucleo/PDSIa.*`), porta de `controlarInimigo` do protótipo: cerco pelos lados,
  fichas de ataque, pausa, troca de lado, defesa, atirador, arremesso do chefe, investida. Sorteio próprio
  (xorshift) para o teste repetir. `Data/Lutadores.csv` lido no núcleo; `Data/Golpes.csv` ganhou `IaPeso`.
  144 conferências, 0 falhas (g++ e clang).
- `APDSInimigo` e `UPDSSubsistemaLuta` escritos; módulo `AIModule`. Conferidor: 0 erros em 20 arquivos.
- Fica para o cartão dos chefes: teleporte e invocação. Sem NavMesh por ora (arena aberta).

## 08/12/2026: PC-04 na nuvem (o Sopro do Dragão)
- Regras do projétil no núcleo, testadas: vida 2,5 s, alcance = velocidade × vida, não enche chi, congela 0,04,
  defesa só pela frente. 106 conferências, 0 falhas.
- `APDSProjetil` escrito (esfera, movimento, Niagara, luz que tremeluz, sons). O componente dispara no início da
  fase ativa; `bChiInfinito` para ensaiar. Módulo `Niagara` no `Build.cs`. Conferidor: 0 erros.
- Cartão PC-04 na fila; a comparação de animações passou a ser o PC-05 (reserva).

## 08/12/2026: PC-03 na nuvem (o primeiro soco)
- C++ da ponte escrito, não compilado: `UPDSComponenteCombate`, `APDSLutador`, `APDSBonecoDeTreino`, tipos em
  `PDSTipos.h`. O componente lê `Data/Golpes.csv` direto com o leitor testado do núcleo (ajuste sem reimportar).
- Golpes guardados em `std::vector`, não em `TMap`: os contêineres da Unreal movem itens copiando bytes, e o
  `std::string` do `FGolpe` não aguenta.
- Conferidor do Detonauto copiado para `Tools/conferir-cpp/` (prefixo PDS, `Public/` e `Nucleo/` no caminho de
  include): 0 erros; confirmado que acusa um C4458 plantado.
- Ainda não feito: projétil (Sopro do Dragão), agarrão, finalização, golpe direcional, IA. Empacotar o jogo vai
  precisar levar `Data/` junto (anotar no cartão de empacotamento).
- A mensagem à central foi recusada duas vezes (dispositivo não confiável); o Felipe leva os cartões.

## 08/12/2026: arte no repositório privado e cartões à central
- Felipe decidiu: arte no repositório privado `PunhosDeShaolin-Arte`, clonado como `Content/`. O PC cria no PC-01.
- Felipe autorizou mandar PC-01 e PC-02 à central ("Documento de ferramentas e jogos") para a fila do PC.

## 08/12/2026: começo da pré-produção (nuvem)
- Decisões do Felipe: Unreal 5.8, só PC, repositório público. Sem resposta ainda: orçamento, violência e
  cooperativo online (padrões em `CLAUDE.md`).
- Protótipo web movido para `web/`. Tabelas `Data/Golpes.csv`, `Data/Lutadores.csv` e `Data/Ondas.csv`
  geradas dele (`Tools/exportar-dados-do-prototipo.js`, 1 px = 2,5 cm).
- Núcleo de regras em C++ puro (`Source/PunhosDeShaolin/Nucleo/`): fases do golpe, sequência, cancelar em
  especial, defesa, reações, dificuldade, combo, chi, finalização e fichas de ataque. 87 conferências, 0 falhas
  no g++ e no clang (`Tools/testar-nucleo.sh`). Ainda não compilado na Unreal: é o PC-01.
- Projeto Unreal 5.8 criado em texto (`.uproject`, alvos, módulo, `Config/`), ainda não aberto no editor.
- Documentos: bíblia, roteiro, animações, arte fora do Git. Cartões PC-01 e PC-02 na fila.
- Pendente do Felipe: aprovar bíblia e roteiro.
- Atenção às velocidades de `Data/Lutadores.csv`: a conversão do 2D dá 625 cm/s andando (rápido demais); quem
  manda na velocidade é a locomoção do Game Animation Sample, e a tabela será ajustada no PC.

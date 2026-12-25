# Glossário do inglês

Os nomes em inglês de personagens, lugares, golpes e sistemas, para que toda tradução diga o mesmo. As traduções
ficam em `Data/en/` (geradas e conferidas por `Tools/gerar-traducao.py`; o jogo troca os textos ao ler as tabelas,
`Nucleo/PDSTraducao.h`). Nenhum nome aqui imita nome, personagem ou golpe de outro jogo.

Tom: inglês simples e direto, frases curtas como no português; os monges falam de um jeito informal, o Mestre Wu de
um jeito calmo e antigo, o Feiticeiro com frieza. As marcas de botão (`{soco}`, `{mover}`...) ficam iguais.

## Personagens
| Português | Inglês |
|---|---|
| Long | Long |
| Shen | Shen |
| Mestre Wu | Master Wu |
| Kuro | Kuro |
| Mestre Sombra | Shadow Master |
| Sombra (a tropa do clã) | Shadow |
| Garra | Claw |
| Bruto | Brute |
| Arqueiro | Archer |
| Lobo-Raiz | Rootwolf |
| Alma Presa | Bound Soul |
| Guarda da Torre | Tower Guard |
| Grão-Presa | Great Fang |
| O Gigante da Cisterna | The Cistern Giant |
| O Feiticeiro | The Sorcerer |
| As almas | The souls |
| clã (do Mestre Sombra) | clan |
| discípulo, monge, mestre | disciple, monk, master |

## Lugares
| Português | Inglês |
|---|---|
| Sala de Treino | Training Hall |
| Pátio do Templo | Temple Courtyard |
| Bambuzal da Névoa | Misty Bamboo Grove |
| Cisterna dos Selos | Cistern of Seals |
| Torre do Feiticeiro | Sorcerer's Tower |
| Sobrevivência | Survival |
| Festival das Lanternas | Lantern Festival |
| Selo das Almas | Seal of Souls |

## Combate e sistemas
| Português | Inglês |
|---|---|
| soco, chute, pulo, agarrar, esquiva | punch, kick, jump, grab, dodge |
| defesa, aparar | block, parry |
| chi | chi |
| Fúria | Fury |
| poder (de chi) | chi power |
| finalização | finisher |
| poupar, finalizar (o tonto) | spare, finish |
| tonto | dazed |
| malabarismo | juggle |
| lançar, lançado | launch, launched |
| quique (na parede) | wall bounce |
| postura, guarda quebrada | stance, guard break |
| Golpe Conjunto | Joint Strike |
| Golpe Final (do chefe) | Final Blow |
| Nota de estilo: Noviço, Discípulo, Monge, Mestre, Dragão | Style rank: Novice, Disciple, Monk, Master, Dragon |
| Caminho do Mestre | Master's Path |
| Modo Aprendiz | Apprentice Mode |
| Desafio do Dia | Daily Challenge |
| Desafio dos Quatro | Challenge of Four |
| relíquia | relic |
| bestiário | bestiary |
| traje | outfit |
| melhoria | upgrade |
| elite | elite |
| armadilha | trap |
| chá (que cura), pergaminho | tea, scroll |
| fácil, normal, difícil | easy, normal, hard |

## Golpes dos monges
| Português | Inglês |
|---|---|
| Sopro do Dragão | Dragon's Breath |
| Garra Flamejante | Flaming Claw |
| Coluna de Brasa | Ember Pillar |
| Racha-Montanha | Mountain Splitter |
| Bastão Eco | Echo Staff |
| Voo do Dragão | Dragon Flight |
| Varrida | Sweep |
| Estocada | Thrust |

## Nomes criados na primeira tradução (18/12/2026)

Já estão em `Data/en/`. Mudar um deles pede trocar em todos os arquivos de `Data/en/` que o usam.

- Poderes: Tempestade do Bastão = Staff Storm; Chama das Almas = Soul Flame; Respiração do Dragão (melhoria) =
  Dragon Breathing, para não confundir com Dragon's Breath.
- Lugares: Templo da Montanha = Mountain Temple.
- Finais: Ending of Discipline (poupar) e Ending of Anger (finalizar).
- Destaques: O Melhor da Fase = Best of the Stage.
- Elites: Veteran, Swift, Armored, Furious.
- Gênero: Grão-Presa, Gigante da Cisterna e Alma Presa são "it"; os inimigos humanos são "he".

## Textos de tela do código (19/12/2026)

Os textos que nascem no código (anúncios, menu, estatísticas, modo foto, lista de golpes, nomes de botões e teclas)
são marcados com `PDS_TX` (`Nucleo/PDSTextosDaTela.h`) e traduzidos em `Data/en/Textos.csv` (coluna `Tela`), gerado e
conferido pelo mesmo `Tools/gerar-traducao.py`. As marcas `{n}`, `{total}`, `{pontos}`, `{m}` são números trocados
depois e ficam iguais na tradução.

- Anúncios: ARREMESSO! = THROW!; FINALIZE! = FINISH! (nunca uma frase de anúncio de outro jogo); INVOCAÇÃO =
  SUMMONING; CAMINHO LIVRE = PATH CLEAR.
- Avisos da fase (PC-08): ONDA {n}/{total} = WAVE {n}/{total}; SIGA = GO; PAUSA = PAUSED;
  FASE CONCLUÍDA = STAGE CLEAR; FIM DE JOGO = GAME OVER; Tentar de novo = Try again.
- Menu: Escolher fase = Select Stage; Placar = Scoreboard; Trajes = Outfits; Sair = Quit.
- Botões: nomes genéricos (Left Stick, D-Pad Up, Cross, Circle, Square, Triangle, Create, View, Space).

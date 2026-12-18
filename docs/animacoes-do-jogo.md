# Animações do jogo inteiro (gerado)

Gerado por `Tools/gerar-lista-de-animacoes.py` a partir de `Data/`: não editar à mão, rodar o script de novo.
A lista fina da fatia vertical e as regras técnicas estão em `docs/animacoes.md`; o inventário e as escolhas
de fonte, em `docs/inventario-de-producao.md`.

Cada golpe é uma montagem (`AM_`) posta no mapa `Montagens` do componente de combate pela coluna Golpe. Os
tempos são da tabela, em segundos desde o começo da montagem: **acerto** é quando o golpe passa a pegar,
**fim do acerto** é quando para de pegar, e **total** é quando o lutador fica livre. Num projétil, o acerto é
a hora em que ele sai da mão. A animação se ajusta a esses tempos (notificadores nessas marcas); se um tempo
não fica bonito, a tabela muda e isso se anota.

## Long (monge)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Long_Soco1` | soco1 | 0,06 | 0,14 | 0,26 | emenda em soco2 |
| `AM_Long_Soco2` | soco2 | 0,06 | 0,14 | 0,28 | emenda em soco3 |
| `AM_Long_Soco3` | soco3 | 0,10 | 0,20 | 0,46 | "LANÇOU!" |
| `AM_Long_Chute` | chute | 0,12 | 0,22 | 0,50 | derruba |
| `AM_Long_ChuteAereo` | chuteAereo | 0,05 | 0,33 | 0,45 | derruba |
| `AM_Long_Investida` | investida | 0,08 | 0,32 | 0,55 | derruba; "VOO DO DRAGÃO" |
| `AM_Long_Especial` | especial | 0,22 | — | 0,62 | solta fogo; derruba |
| `AM_Long_Joelhada` | joelhada | 0,08 | 0,14 | 0,32 |  |
| `AM_Long_Pisao` | pisao | 0,16 | 0,24 | 0,50 |  |
| `AM_Long_GarraFlamejante` | garraFlamejante | 0,10 | 0,45 | 0,70 | derruba |
| `AM_Long_ColunaDeBrasa` | colunaDeBrasa | 0,12 | 0,32 | 0,75 |  |
| `AM_Long_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar (frente e costas) |
| `AM_Long_Bloqueio` | (MontagemBloqueio) | — | — | — | o tranco na guarda |
| `AM_Long_Agarrar` | (MontagemAgarrar) | — | — | — | agarra e segura |
| `AM_Long_Arremessar` | (MontagemArremessar) | — | — | — | arremesso para a frente e para trás |
| `AM_Long_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo outro (par do Agarrar) |
| `AM_Long_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso (par do Arremessar) |
| `AM_Long_Provocacao` | (MontagemDaProvocacao) | — | — | — | chamar para a luta: um gesto de 1,2 s, sem sair do lugar |
| `AM_Long_Finalizar` | (MontagemFinalizar) | — | — | — | finalização genérica, quando a da tabela não tem montagem |

## Shen (monge)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Shen_Soco1` | soco1 | 0,07 | 0,16 | 0,30 | emenda em soco2 |
| `AM_Shen_Soco2` | soco2 | 0,07 | 0,16 | 0,30 | emenda em soco3 |
| `AM_Shen_Soco3` | soco3 | 0,12 | 0,22 | 0,50 | "LANÇOU!" |
| `AM_Shen_Chute` | chute | 0,14 | 0,26 | 0,55 | derruba; pega dos dois lados; "VARRIDA" |
| `AM_Shen_ChuteAereo` | chuteAereo | 0,06 | 0,32 | 0,45 | derruba |
| `AM_Shen_Investida` | investida | 0,08 | 0,30 | 0,55 | derruba; "ESTOCADA" |
| `AM_Shen_Especial` | especial | 0,10 | 0,60 | 0,75 | giro; derruba; pega dos dois lados |
| `AM_Shen_Joelhada` | joelhada | 0,08 | 0,14 | 0,32 |  |
| `AM_Shen_Pisao` | pisao | 0,18 | 0,26 | 0,55 |  |
| `AM_Shen_RachaMontanha` | rachaMontanha | 0,35 | — | 0,80 | solta ondaDePedra; derruba |
| `AM_Shen_BastaoEco` | bastaoEco | 0,25 | — | 0,90 | solta bastao |
| `AM_Shen_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar (frente e costas) |
| `AM_Shen_Bloqueio` | (MontagemBloqueio) | — | — | — | o tranco na guarda |
| `AM_Shen_Agarrar` | (MontagemAgarrar) | — | — | — | agarra e segura |
| `AM_Shen_Arremessar` | (MontagemArremessar) | — | — | — | arremesso para a frente e para trás |
| `AM_Shen_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo outro (par do Agarrar) |
| `AM_Shen_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso (par do Arremessar) |
| `AM_Shen_Provocacao` | (MontagemDaProvocacao) | — | — | — | chamar para a luta: um gesto de 1,2 s, sem sair do lugar |
| `AM_Shen_Finalizar` | (MontagemFinalizar) | — | — | — | finalização genérica, quando a da tabela não tem montagem |

## Sombra (inimigo)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Sombra_Soco1` | soco1 | 0,18 | 0,28 | 0,50 |  |
| `AM_Sombra_Chute` | chute | 0,26 | 0,36 | 0,68 | derruba |
| `AM_Sombra_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_Sombra_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_Sombra_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_Sombra_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_Sombra_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Garra (inimigo)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Garra_Soco1` | soco1 | 0,16 | 0,26 | 0,48 |  |
| `AM_Garra_Investida` | investida | 0,10 | 0,40 | 0,70 | derruba |
| `AM_Garra_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_Garra_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_Garra_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_Garra_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_Garra_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Bruto (inimigo)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Bruto_Soco1` | soco1 | 0,36 | 0,48 | 0,95 | derruba |
| `AM_Bruto_Pancada` | pancada | 0,50 | 0,64 | 1,20 | derruba; pega dos dois lados |
| `AM_Bruto_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_Bruto_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_Bruto_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_Bruto_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_Bruto_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Arqueiro (inimigo)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Arqueiro_Flecha` | flecha | 0,45 | — | 0,95 | solta flecha |
| `AM_Arqueiro_Soco1` | soco1 | 0,18 | 0,28 | 0,50 |  |
| `AM_Arqueiro_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_Arqueiro_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_Arqueiro_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_Arqueiro_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_Arqueiro_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Lobo-Raiz (inimigo)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_LoboRaiz_Soco1` | soco1 | 0,12 | 0,22 | 0,40 |  |
| `AM_LoboRaiz_Investida` | investida | 0,18 | 0,46 | 0,75 | derruba |
| `AM_LoboRaiz_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_LoboRaiz_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_LoboRaiz_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_LoboRaiz_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_LoboRaiz_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Alma Presa (inimigo)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_AlmaPresa_Soco1` | soco1 | 0,20 | 0,32 | 0,55 |  |
| `AM_AlmaPresa_Lamento` | lamento | 0,50 | — | 1,00 | solta lamento |
| `AM_AlmaPresa_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_AlmaPresa_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_AlmaPresa_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_AlmaPresa_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_AlmaPresa_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Guarda da Torre (inimigo)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_GuardaDaTorre_Soco1` | soco1 | 0,20 | 0,30 | 0,55 | emenda em soco2 |
| `AM_GuardaDaTorre_Soco2` | soco2 | 0,22 | 0,38 | 0,70 | derruba; pega dos dois lados |
| `AM_GuardaDaTorre_Investida` | investida | 0,25 | 0,45 | 0,75 | derruba |
| `AM_GuardaDaTorre_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_GuardaDaTorre_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_GuardaDaTorre_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_GuardaDaTorre_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_GuardaDaTorre_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Mestre Sombra (chefe)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_MestreSombra_Soco1` | soco1 | 0,12 | 0,21 | 0,36 | emenda em soco2 |
| `AM_MestreSombra_Soco2` | soco2 | 0,10 | 0,19 | 0,36 | emenda em soco3 |
| `AM_MestreSombra_Soco3` | soco3 | 0,14 | 0,24 | 0,55 |  |
| `AM_MestreSombra_Chute` | chute | 0,22 | 0,34 | 0,65 | derruba |
| `AM_MestreSombra_Shuriken` | shuriken | 0,30 | — | 0,70 | solta shuriken |
| `AM_MestreSombra_Rasteira` | rasteira | 0,12 | 0,24 | 0,55 | derruba; pega dos dois lados |
| `AM_MestreSombra_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_MestreSombra_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_MestreSombra_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_MestreSombra_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_MestreSombra_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Grão-Presa (chefe)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_GraoPresa_Soco1` | soco1 | 0,18 | 0,28 | 0,55 | emenda em soco2 |
| `AM_GraoPresa_Soco2` | soco2 | 0,16 | 0,28 | 0,65 | derruba |
| `AM_GraoPresa_Investida` | investida | 0,12 | 0,46 | 0,85 | derruba |
| `AM_GraoPresa_Pancada` | pancada | 0,55 | 0,69 | 1,30 | derruba; pega dos dois lados |
| `AM_GraoPresa_Salto` | salto | 0,50 | 0,64 | 1,30 | derruba; pega dos dois lados |
| `AM_GraoPresa_Retalho` | retalho | 0,10 | 0,22 | 0,45 | emenda em soco2 |
| `AM_GraoPresa_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_GraoPresa_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_GraoPresa_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_GraoPresa_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_GraoPresa_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## O Gigante da Cisterna (chefe)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Gigante_Soco1` | soco1 | 0,40 | 0,54 | 1,05 | derruba |
| `AM_Gigante_Pancada` | pancada | 0,60 | 0,76 | 1,45 | derruba; pega dos dois lados |
| `AM_Gigante_Pisada` | pisada | 0,70 | 0,86 | 1,60 | derruba; pega dos dois lados |
| `AM_Gigante_Pedra` | pedra | 0,60 | — | 1,20 | solta pedra; derruba |
| `AM_Gigante_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_Gigante_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_Gigante_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_Gigante_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_Gigante_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## O Feiticeiro (chefe)

| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |
|---|---|---|---|---|---|
| `AM_Feiticeiro_Soco1` | soco1 | 0,14 | 0,24 | 0,45 |  |
| `AM_Feiticeiro_Chama` | chama | 0,40 | 0,56 | 1,00 | derruba; pega dos dois lados; "CHAMA DAS ALMAS" |
| `AM_Feiticeiro_Caveira` | caveira | 0,35 | — | 0,80 | solta caveira; derruba |
| `AM_Feiticeiro_Raio` | raio | 0,45 | — | 0,90 | solta raio; derruba |
| `AM_Feiticeiro_Atingido` | (MontagemAtingido) | — | — | — | reação ao apanhar |
| `AM_Feiticeiro_Bloqueio` | (MontagemBloqueio) | — | — | — | só quem defende (Sombra, Guarda da Torre, chefes) |
| `AM_Feiticeiro_Agarrado` | (MontagemAgarrado) | — | — | — | preso pelo monge |
| `AM_Feiticeiro_Arremessado` | (MontagemArremessado) | — | — | — | voa do arremesso |
| `AM_Feiticeiro_Finalizado` | (MontagemFinalizado) | — | — | — | finalização genérica sofrida |

## Finalizações (em par: quem finaliza e quem é finalizado)

A montagem de quem finaliza vai em `MontagensDasFinalizacoes` pela coluna Id; a de quem é finalizado, em
`MontagensAoSerFinalizado` de cada esqueleto de inimigo, pela Chave. As duas têm a mesma duração. Os
cortes são os instantes em que a parte sai do corpo (a animação mostra o golpe que corta naquela hora).

| Monge | Finalização | Comando | Duração | Morte em | Cortes | Montagens |
|---|---|---|---|---|---|---|
| Long | Coice do Dragão | agarrar | 1,60 | 1,00 | 1,00 cabeca | `AM_Long_CoiceDoDragao` + `AM_<Inimigo>_Finalizado_CoiceDoDragao` |
| Long | Garras do Tigre | frente | 2,40 | 1,90 | 0,70 bracoDireito, 1,30 bracoEsquerdo, 1,90 cabeca | `AM_Long_GarrasDoTigre` + `AM_<Inimigo>_Finalizado_GarrasDoTigre` |
| Long | Raiz Arrancada | tras | 2,00 | 1,60 | 0,60 pernaDireita, 1,00 pernaEsquerda, 1,60 cabeca | `AM_Long_RaizArrancada` + `AM_<Inimigo>_Finalizado_RaizArrancada` |
| Long | Brasa Interior | especial | 2,20 | 1,20 |  | `AM_Long_BrasaInterior` + `AM_<Inimigo>_Finalizado_BrasaInterior` |
| Shen | Golpe do Pilão | agarrar | 1,60 | 1,00 | 1,00 cabeca | `AM_Shen_GolpeDoPilao` + `AM_<Inimigo>_Finalizado_GolpeDoPilao` |
| Shen | Moinho de Bambu | frente | 2,40 | 1,90 | 0,80 bracoEsquerdo, 1,20 bracoDireito, 1,90 cabeca | `AM_Shen_MoinhoDeBambu` + `AM_<Inimigo>_Finalizado_MoinhoDeBambu` |
| Shen | Quebra-Joelho | tras | 2,00 | 1,60 | 0,60 pernaEsquerda, 1,00 pernaDireita, 1,60 cabeca | `AM_Shen_QuebraJoelho` + `AM_<Inimigo>_Finalizado_QuebraJoelho` |
| Shen | A Montanha que Cai | especial | 2,40 | 1,40 | 1,40 cabeca, 1,40 bracoEsquerdo, 1,40 bracoDireito, 1,40 pernaEsquerda, 1,40 pernaDireita | `AM_Shen_MontanhaQueCai` + `AM_<Inimigo>_Finalizado_MontanhaQueCai` |

## Cenas finais dos chefes

Cinemáticas com os monges apertando os botões na hora: cada passo é o instante e o botão.

| Chefe | Cena | Duração | Passos |
|---|---|---|---|
| Mestre Sombra | Atrás da Fumaça | 2,60 | 0,80 soco, 1,40 chute, 2,00 agarrar |
| Grão-Presa | Quebra-Couraça | 3,40 | 0,70 agarrar, 1,30 soco, 1,90 soco, 2,70 chute |
| O Gigante da Cisterna | Acalmar o Guardião | 3,20 | 0,80 defesa, 1,60 defesa, 2,40 defesa |
| O Feiticeiro | O Último Sopro | 4,60 | 1,40 soco, 2,00 chute, 2,60 soco, 3,20 chute, 4,00 poder |

Montagens listadas: 144, fora locomoção (Game Animation Sample), as reações de
queda, chão, levantar, tonto e morte de cada esqueleto, e as cenas da história (`Data/Cenas.csv`).

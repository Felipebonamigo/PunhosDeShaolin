# Animações

O inventário do jogo inteiro (personagens, animação, cenário, efeitos, som), para decidir a fonte e o orçamento,
está em `docs/inventario-de-producao.md`; a lista de montagens do jogo inteiro, com os tempos de cada golpe, é gerada
das tabelas em `docs/animacoes-do-jogo.md`; aqui fica a lista fina da fatia vertical.

Num jogo de luta fotorrealista, animação ruim estraga o realismo mais do que qualquer textura. Por isso a
fonte das animações se decide na pré-produção e se prova na fatia vertical antes de seguir.

## 1. Fontes, da mais barata para a melhor

| Fonte | Custo | Bom para | Limite |
|---|---|---|---|
| **Game Animation Sample** (Epic) | Grátis | Andar, correr, parar, virar, com motion matching. Base de locomoção pronta para MetaHuman/UE5 | Não tem golpes |
| **Mixamo** (Adobe) | Grátis, uso comercial liberado | Socos, chutes, reações, quedas, para os inimigos e os primeiros testes | Qualidade média, esqueleto diferente (precisa de retarget), muito usado |
| **Pacotes grátis da Fab** | Grátis (os do mês e os permanentes) | Varia; vale procurar "martial arts", "kung fu", "melee" | Achados irregulares |
| **Captura por vídeo com IA** (Move.ai, Rokoko Vision, QuickMagic) | Grátis em teste, depois assinatura | Golpes **nossos**, gravados com uma pessoa que sabe lutar, com um ou dois celulares | Limpeza à mão (pés escorregando, mãos) |
| **Pacotes pagos de artes marciais da Fab** | Pago, por pacote | Combate profissional de captura de verdade | Custo; outros jogos usam os mesmos golpes |
| **Estúdio de captura** | O mais caro | Tudo sob medida, com dublês | Fora do orçamento por ora |

**Recomendação para a fatia vertical:** locomoção do Game Animation Sample, golpes do Mixamo com retarget para o
MetaHuman e os 3 golpes de destaque de Long (o terceiro soco, a investida e o Sopro do Dragão) testados por
captura por vídeo no período grátis. Comparar lado a lado na captura e então decidir o caminho pago, se o grátis
não chegar ao "parece filme". Nada pago sem o Felipe aprovar item e preço.

## 2. O que a fatia vertical precisa

Long, 3 tipos de inimigo (Sombra, Garra e Bruto) e o Mestre Sombra, num trecho do Pátio do Templo.

### Long

| Grupo | Animações |
|---|---|
| Locomoção | parado em guarda, andar, correr, parar, virar 180° (do Game Animation Sample) |
| Sequência de soco | soco1, soco2, soco3 (lança) |
| Chute | chute (derruba), chute aéreo |
| Investida | Voo do Dragão (avanço com voadora) |
| Poder | Sopro do Dragão (preparo, disparo, recuperação) |
| Defesa | entrar em guarda, guarda, bloqueio (tranco), esquiva (4 direções) |
| Pulo | impulso, no ar, queda |
| Agarrão | agarrar, segurar, joelhada, arremesso para frente, arremesso para trás |
| Reações | atingido (frente e costas), lançado, no ar (malabarismo), queda, no chão, levantar, morte |
| Finalização | 1 finalização genérica de Long (aplicar), em par com a do inimigo (sofrer) |

### Inimigos (Sombra, Garra, Bruto)

Cada um: parado, andar, correr, 2 ataques da tabela (`Data/Golpes.csv`), defesa (só Sombra), atingido, lançado,
queda, levantar, tonto, sofrer finalização, morte, e ser agarrado e arremessado. O Bruto tem pancada no chão e
reação de armadura.

### Mestre Sombra

Sequência de 3 socos, chute, arremesso de estrela, teleporte (sumir e aparecer), provocação, tonto, fuga com
bomba de fumaça (cena).

## 3. Regras técnicas

- Todo golpe vira uma **montagem de animação** (`AM_`) com notificadores nos tempos de `Data/Golpes.csv`: início
  do acerto, fim do acerto e janela de emenda. A tabela manda no tempo; a animação se ajusta a ela, ou a tabela é
  corrigida e isso é anotado.
- **Motion warping** para o golpe "grudar" no alvo (aproximar e virar para o inimigo durante o preparo).
- **Retarget** de tudo para o esqueleto do MetaHuman com o IK Retargeter.
- Pés sem escorregar e mãos acertando o corpo do outro: é o critério de aprovação, visto em câmera lenta na
  captura.

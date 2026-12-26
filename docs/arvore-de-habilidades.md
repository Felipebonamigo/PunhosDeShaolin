# Árvore de habilidades (aprovada pelo Felipe em 24/12/2026)

Pedido do Felipe em 24/12/2026: uma árvore pequena, com ideias na linha de Mortal Kombat e efeitos atuais e bonitos.
A escolha por jogador está no núcleo e em `Data/Habilidades.csv`; tela e efeitos são os cartões PC-96, PC-97 e PC-98. Imagem: `docs/img/arvore/proposta.png`.

**26/12/2026:** aprovada a história longa, a árvore cresce para sete santuários, com evoluções, Formas e os três monges novos
(`docs/historia-longa.md`, seção 6). As doze habilidades daqui ficam como estão; muda só o lado Vento do Shen, que vira **Bastão**.

## Como funciona
- O jogo de hoje tem 4 fases e 3 santuários. Em cada santuário, **cada jogador escolhe uma de duas habilidades** do seu monge.
  São 3 escolhas e 8 combinações por monge; misturar os lados pode.
- A escolha é **do jogador**, não do monge: dois Longs podem lutar diferente.
- É de graça. A experiência do grupo continua comprando as melhorias de hoje (vida, chi, força, Fúria).
- No santuário seguinte dá para trocar as escolhas antigas. Em "Escolher fase", escolhe-se antes de começar.
- Sobrevivência e desafios ficam sem árvore: o recorde mede a mão de quem joga (a Sobrevivência já entra sem as
  melhorias do santuário).
- Botões das que não mudam um golpe já existente (a conferir contra a lista de golpes): Palma do Silêncio e Pele de
  Jade, segurar o poder; Queda do Céu, o poder no ar. As três gastam chi.

## Long
| Santuário | Brasa (domina o chão) | Punhos (velocidade, um a um) |
|---|---|---|
| 1 | **Rastro de Brasa:** o Sopro do Dragão deixa um corredor em chamas por 3 s | **Passo de Cinza:** na esquiva perfeita, some em cinzas e reaparece atrás do inimigo |
| 2 | **Redemoinho:** a Garra Flamejante termina num vórtice que puxa todos para perto | **Chuva de Palmas:** depois do soco 3, segurar o soco solta uma rajada de palmas |
| 3 | **Coroa de Brasas:** a Coluna de Brasa vira um anel de colunas em volta dele | **Palma do Silêncio:** segurar e soltar; a onda atravessa a fila inteira |

## Shen
| Santuário | Montanha (segura e protege) | Bastão (alcance e movimento) |
|---|---|---|
| 1 | **Raiz de Pedra:** aparar no tempo certo prende os pés do inimigo na pedra | **Tempestade Viva:** anda durante o giro do bastão e devolve projéteis |
| 2 | **Muralha:** o Racha-Montanha ergue um muro por 4 s, e o inimigo quica nele | **Eco Triplo:** dois bastões de areia e poeira acompanham o Bastão Eco |
| 3 | **Pele de Jade:** placas aguentam 3 golpes e estouram em volta | **Queda do Céu:** salta para fora da tela e desce de bastão, abrindo uma cratera |

## Efeitos (a imagem que se busca)
- **Brasa:** fogo que ilumina o cenário e os rostos de verdade, ar tremendo de calor, brasas que o vento leva, chão que
  esfria do laranja ao preto.
- **Cinza e palmas:** o corpo se desfaz em cinza e se refaz; cada palma empurra o ar e a poeira. Na Palma do Silêncio o
  som some antes da onda.
- **Montanha:** pedra que quebra o piso, com pó e lascas que rolam; jade translúcido com luz por dentro.
- **Bastão:** areia, poeira e lascas que o giro levanta. Vento puro, não: o ar é o elemento do Yun.
- Limites: 60 fps com 8 inimigos, versão leve no Switch 2, e a opção "Clarões" desligada suaviza tudo.

## Originalidade
De Mortal Kombat vêm só ideias gerais do gênero: puxar o grupo, prender, sumir e reaparecer, devolver projétil.
Ficam de fora os golpes característicos: lança que puxa, congelar, raio, chapéu, chute de bicicleta, virar dragão e
câmera de raio X. O Long já é um monge de fogo, perto do Liu Kang; por isso o lado Punhos usa cinza e ar, não dragão.

## Caminhos considerados
1. **Escolher um lado por santuário (recomendado):** simples, sem preço para equilibrar, e cada escolha muda a luta.
2. **Comprar com a experiência:** usa a loja de hoje, mas o caixa é do grupo e os 4 disputariam o dinheiro.
3. **Árvore grande com pontos:** mais fundo, mas são 40 a 60 minutos de jogo, pouco para tantos pontos.

## O que muda no código
Regra nova no núcleo com teste, tabela `Data/Habilidades.csv`, escolha guardada por jogador (hoje as melhorias são por
monge) e tela do santuário. Depois, um cartão do PC por monge para animação e efeito. Os números (dano, chi, tempo) são
ponto de partida e se acertam jogando.

# PC-89: o cenário da Floresta com arte

**Objetivo:** trocar os blocos cinzas do PC-83 pelo cenário de verdade, na qualidade que o canto bonito (PC-86)
aprovou, sem mudar o ritmo: as ondas trancam nos mesmos pontos, o caminho continua claro e a câmera nunca perde um
monge. Bambuzal e floresta antiga à noite, com a energia do poço corrompendo plantas e bichos (roteiro, 2.1). A luz
final, o clima e o som de ambiente vêm no PC-90; aqui basta uma luz de trabalho.
**O que o Felipe vê:** um vídeo de 3 a 4 min jogando a fase inteira com o Long e uma captura parada por trecho, mais
uma do chefe, na câmera do jogo.
**Teto de tempo:** 10 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-83 (a Floresta em blocos cinzas, com o ritmo aprovado) e PC-88 (o Pátio inteiro com arte, a receita
aprovada na fatia vertical) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. A planta da fase (100 m: onde cada onda tranca, as armadilhas, as relíquias e as armas) está em
  `docs/plantas-das-fases.md`; o lugar e a luz, na `docs/biblia.md` (seções 8 e 9) e no capítulo 2 da
  `docs/roteiro.md`.

## Os trechos, da entrada ao fim
A tabela é uma proposta do cenário; quem manda nas distâncias é a planta.

| Onde | O que é | Onda e cena |
|---|---|---|
| 0 a 24 m | A entrada do bambuzal, a trilha do clã: pegadas, galhos quebrados, uma bandeira do clã largada | onda 1 (Lobo-Raiz); cenas 2.1 e 2.2 |
| 15,5 a 39,5 m | O bambuzal fechado, com as estacas de bambu cortadas em ponta; um barranco de onde os Arqueiros atiram | onda 2 |
| 33 a 57 m | A floresta antiga: árvores enormes, raízes do tamanho de muros, a corrupção começando em veias verdes na casca | onda 3 |
| 50,5 a 74,5 m | A encosta, com os troncos empilhados que rolam e o chão revirado | onda 4 |
| 68 a 92 m | O acampamento do clã: tendas, fogueira apagada, a jaula arrebentada da Grão-Presa | onda 5 e a Grão-Presa; cena 2.3 |
| 98 m | Uma clareira mais limpa, fora da corrupção, onde Shen faz o curativo | fim; cena 2.4 |

## Passos
1. **Kit:** pacotes grátis (Megascans e Fab) para bambu, troncos antigos com musgo, samambaias, folhas e galhos no
   chão, rocha musgosa; a corrupção como plantas retorcidas com veias verdes que brilham (material emissivo, nosso).
   Migrar para `Content/PunhosDeShaolin/Fases/Floresta/` só o que a fase usa, nunca o pacote inteiro.
2. **Chão e bordas:** o caminho de 0 a 100 m com o chão final. Nas arenas, pelo menos 9 m de largura e parede dos dois
   lados. As passagens por onde os inimigos entram andando ficam livres, dos dois lados de cada arena.
3. **Os trechos da tabela**, cada um com um marco que se vê de longe e diz "chegamos noutro lugar".
4. **Armadilhas:** as estacas, as raízes e os troncos (`docs/plantas-das-fases.md`): as estacas no bambuzal, as raízes
   saindo das árvores antigas, a pilha de troncos no alto da encosta, visível antes de rolar. O cenário em volta
   conversa com elas, e elas não tapam a entrada das ondas.
5. **Fora do caminho:** os cantos das relíquias (Diário do Batedor e Semente que Brilha), cada um pedindo um desvio
   curto, e os lugares das armas no chão (Bastão de Treino, Jarro de Barro e Galho Nodoso). Se a mudança C do plano
   (caminho com curva e desnível) já estiver no diretor da fase, o cenário segue as curvas dos blocos cinzas.
6. **Câmera:** a câmera lateral alta vê o grupo inteiro em todos os trechos. Objeto entre a câmera e os monges some ou
   fica transparente (material com esmaecimento pela distância da câmera), e nenhuma coluna tapa a luta.
7. **Colisão:** monge e inimigo arremessado não prendem em quina; o corpo solto (PC-86) cai no chão e não atravessa
   parede.
8. **Desempenho**, ainda com a luz de trabalho: Nanite nas malhas grandes, nada de malha pesada fora do Nanite. Anotar
   `stat unit` na onda maior com 4 jogadores.

## Regras
- **Nada pago.** Só o grátis; cada pacote ou malha com uma linha em `docs/licencas.csv`. Geração 3D por IA (Meshy) só
  para objetos pequenos de fundo, marcados `gerado_por_ia`.
- Assets só no repositório de arte, nunca no Git deste repositório.
- **Originalidade:** o visual é nosso (`docs/biblia.md`, seção 9); nada de cenário, símbolo ou letreiro de outro jogo.
- **O ritmo não muda aqui.** Se o cenário pedir outro ponto para uma onda, anotar no diário: a nuvem muda a tabela.

## Critério de pronto
- A fase inteira jogável com o cenário; as ondas trancam nos mesmos pontos dos blocos cinzas.
- Vídeo em `docs/img/pc-89/floresta-com-arte.mp4` (1920×1080, 60 fps) e as capturas.
- O `stat unit` da onda maior com 4 jogadores e as linhas novas em `docs/licencas.csv`.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

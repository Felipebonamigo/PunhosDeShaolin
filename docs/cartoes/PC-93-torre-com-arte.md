# PC-93: o cenário da Torre com arte

**Objetivo:** trocar os blocos cinzas do PC-85 pelo cenário de verdade, na qualidade que o canto bonito (PC-86)
aprovou, sem mudar o ritmo: as ondas trancam nos mesmos pontos, o caminho continua claro e a câmera nunca perde um
monge. A torre do Feiticeiro no topo da montanha, no meio da tempestade (roteiro, 4.1). A luz final, o clima e o som
de ambiente vêm no PC-94; aqui basta uma luz de trabalho.
**O que o Felipe vê:** um vídeo de 3 a 4 min jogando a fase inteira com o Long e uma captura parada por trecho, mais
uma do chefe, na câmera do jogo.
**Teto de tempo:** 10 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-85 (a Torre em blocos cinzas, com o ritmo aprovado) e PC-92 (a Cisterna pronta: uma fase fecha
antes de a próxima começar) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. A planta da fase (85 m: onde cada onda tranca, as armadilhas, as relíquias e as armas) está em
  `docs/plantas-das-fases.md`; o lugar e a luz, na `docs/biblia.md` (seções 8 e 9) e no capítulo 4 da
  `docs/roteiro.md`.

## Os trechos, da entrada ao fim
A tabela é uma proposta do cenário; quem manda nas distâncias é a planta.

| Onde | O que é | Onda e cena |
|---|---|---|
| 0 a 24 m | A saída do poço no topo e o caminho de pedra até a torre, com a beirada sobre o vazio | onda 1; cena 4.1 |
| 16,75 a 40,75 m | O portão e o átrio da torre; ameias de onde os Arqueiros atiram | onda 2 |
| 34,25 a 58,25 m | A galeria dos vitrais, que dão para a tempestade | onda 3 |
| 50,5 a 74,5 m | O alto da torre: o círculo do ritual com as três pedras, céu aberto, raios | onda 4 e o Feiticeiro; cenas 4.2 a 4.4 |
| 83 m | O círculo apagado, depois da luta | fim; os dois finais |

## Passos
1. **Kit:** pacotes grátis (Megascans e Fab) para pedra negra, ferro batido, vitrais (desenhos nossos: o Feiticeiro
   roubando as almas, os mestres selando o poço), chuva escorrendo, poças. Migrar para
   `Content/PunhosDeShaolin/Fases/Torre/` só o que a fase usa, nunca o pacote inteiro.
2. **Chão e bordas:** o caminho de 0 a 85 m com o chão final. Nas arenas, pelo menos 9 m de largura e parede dos dois
   lados. As passagens por onde os inimigos entram andando ficam livres, dos dois lados de cada arena.
3. **Os trechos da tabela**, cada um com um marco que se vê de longe e diz "chegamos noutro lugar".
4. **Armadilhas:** a beirada, o raio, o vitral e o círculo do ritual (`docs/plantas-das-fases.md`): a beirada sem
   proteção, as marcas no chão onde o raio cai, os vitrais inteiros até alguém ser jogado neles, o círculo gravado no
   chão do alto. O cenário em volta conversa com elas, e elas não tapam a entrada das ondas.
5. **Fora do caminho:** os cantos das relíquias (Pincel de Osso e Carta Nunca Mandada), cada um pedindo um desvio
   curto, e os lugares das armas no chão (Lança Quebrada, Jarro de Barro e Tocha da Torre). Se a mudança C do plano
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
- Vídeo em `docs/img/pc-93/torre-com-arte.mp4` (1920×1080, 60 fps) e as capturas.
- O `stat unit` da onda maior com 4 jogadores e as linhas novas em `docs/licencas.csv`.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

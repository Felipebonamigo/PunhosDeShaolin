# PC-91: o cenário da Cisterna com arte

**Objetivo:** trocar os blocos cinzas do PC-84 pelo cenário de verdade, na qualidade que o canto bonito (PC-86)
aprovou, sem mudar o ritmo: as ondas trancam nos mesmos pontos, o caminho continua claro e a câmera nunca perde um
monge. A descida pela garganta da montanha até o fundo do poço, com ossos e almas presas nas paredes (roteiro, 3.1). A
luz final, o clima e o som de ambiente vêm no PC-92; aqui basta uma luz de trabalho.
**O que o Felipe vê:** um vídeo de 3 a 4 min jogando a fase inteira com o Long e uma captura parada por trecho, mais
uma do chefe, na câmera do jogo.
**Teto de tempo:** 10 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-84 (a Cisterna em blocos cinzas, com o ritmo aprovado) e PC-90 (a Floresta pronta: uma fase fecha
antes de a próxima começar) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. A planta da fase (105 m: onde cada onda tranca, as armadilhas, as relíquias e as armas) está em
  `docs/plantas-das-fases.md`; o lugar e a luz, na `docs/biblia.md` (seções 8 e 9) e no capítulo 3 da
  `docs/roteiro.md`.

## Os trechos, da entrada ao fim
A tabela é uma proposta do cenário; quem manda nas distâncias é a planta.

| Onde | O que é | Onda e cena |
|---|---|---|
| 0 a 24 m | A garganta: degraus escavados na rocha, cordas e correntes antigas, o abismo de um lado | onda 1; cenas 3.1 e 3.2 |
| 16,75 a 40,75 m | A galeria das almas: as paredes com as almas presas, ossos no chão | onda 2 |
| 35,5 a 59,5 m | A ponte de pedra sobre o abismo, com os espetos de ferro no chão da caverna | onda 3 |
| 54,25 a 78,25 m | O salão das correntes, penduradas do teto; a placa antiga dos mestres numa parede | onda 4 |
| 73 a 97 m | O salão do guardião: estátuas dos mestres, o lugar de onde o Gigante de pedra e osso se levanta | onda 5 e o Gigante; cena 3.3 |
| 103 m | A passagem que o Gigante abre, com ar frio descendo do topo | fim |

## Passos
1. **Kit:** pacotes grátis (Megascans e Fab) para rocha escura e úmida, calcário com escorrimentos, ossos, ferro
   enferrujado (espetos, correntes, argolas), água pingando e poças. Migrar para `Content/PunhosDeShaolin/Fases/Poco/`
   só o que a fase usa, nunca o pacote inteiro.
2. **Chão e bordas:** o caminho de 0 a 105 m com o chão final. Nas arenas, pelo menos 9 m de largura e parede dos dois
   lados. As passagens por onde os inimigos entram andando ficam livres, dos dois lados de cada arena.
3. **Os trechos da tabela**, cada um com um marco que se vê de longe e diz "chegamos noutro lugar".
4. **Armadilhas:** o abismo, os espetos e as correntes (`docs/plantas-das-fases.md`): a borda do abismo legível (pedra
   quebrada, nada de corrimão), os espetos enferrujados, as correntes penduradas na altura do corpo. O cenário em
   volta conversa com elas, e elas não tapam a entrada das ondas.
5. **Fora do caminho:** os cantos das relíquias (Placa dos Doze Mestres e Elo Gasto), cada um pedindo um desvio curto,
   e os lugares das armas no chão (Lança Quebrada, Jarro de Barro e Corrente da Cisterna). Se a mudança C do plano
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
- Vídeo em `docs/img/pc-91/poco-com-arte.mp4` (1920×1080, 60 fps) e as capturas.
- O `stat unit` da onda maior com 4 jogadores e as linhas novas em `docs/licencas.csv`.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

# PC-87: o cenário do Pátio com arte

**Objetivo:** trocar o Pátio do PC-08 (hoje com arte só nos 20 m do PC-02 e nos 10 m acabados do canto bonito) pelo
cenário de verdade, na qualidade que o canto bonito (PC-86) aprovou, sem mudar o ritmo: as ondas trancam nos mesmos
pontos, o caminho continua claro e a câmera nunca perde um monge. Templo de pedra no alto da montanha, noite de
festival interrompida pela invasão (roteiro, 0.2 e 1.1). A luz final, o clima e o som de ambiente vêm no PC-88; aqui
basta uma luz de trabalho.
**O que o Felipe vê:** um vídeo de 3 a 4 min jogando a fase inteira com o Long e uma captura parada por trecho, mais
uma do chefe, na câmera do jogo.
**Teto de tempo:** 10 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (o Pátio jogável, com as ondas) e PC-86 (o canto bonito aprovado: a receita da imagem) fechados.
O PC-16 ajuda (as armadilhas já no lugar), mas não é obrigatório.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo. A planta da fase (90 m: onde cada onda tranca, as armadilhas, as relíquias e as armas) está em
  `docs/plantas-das-fases.md`; o lugar e a luz, na `docs/biblia.md` (seções 8 e 9) e no capítulo 1 da
  `docs/roteiro.md`.

## Os trechos, da entrada ao fim
A tabela é uma proposta do cenário; quem manda nas distâncias é a planta.

| Onde | O que é | Onda e cena |
|---|---|---|
| 0 a 10 m | O portão do templo, arrombado; lanternas do festival caídas e queimando no chão | cena 1.1 "A invasão" |
| 0,5 a 24,5 m | O pátio das lanternas: cordas de lanternas de papel cruzando o alto, barracas do festival viradas, braseiro | onda 1 |
| 16,75 a 40,75 m | O pátio de treino: postes de madeira, suporte de armas de treino (o Bastão de Treino sai daqui) | onda 2 |
| 34,25 a 58,25 m | A escadaria do templo e o sino de bronze no pórtico, o marco que se vê de longe | onda 3 |
| 54,25 a 78,25 m | A frente do salão das pedras: colunas, portas pesadas, o fogo pegando no telhado ao fundo | onda 4 e o Mestre Sombra; cena 1.2 |
| 88 m | A porta do salão, onde Wu entrega a última pedra | fim; cena 1.3 |

## Passos
1. **Kit:** pacotes grátis (Megascans e Fab) para granito gasto, telha cerâmica escura com beiral curvo, madeira
   laqueada de vermelho descascando, papel das lanternas, bandeiras de pano; ao fundo, pinheiros, rocha e o vale
   coberto de névoa. Migrar para `Content/PunhosDeShaolin/Fases/Patio/` só o que a fase usa, nunca o pacote inteiro.
2. **Chão e bordas:** o caminho de 0 a 90 m com o chão final. Nas arenas, pelo menos 9 m de largura e parede dos dois
   lados. As passagens por onde os inimigos entram andando ficam livres, dos dois lados de cada arena.
3. **Os trechos da tabela**, cada um com um marco que se vê de longe e diz "chegamos noutro lugar".
4. **Armadilhas:** o braseiro, o sino e a escadaria (`docs/plantas-das-fases.md`): o braseiro entre as barracas, o
   sino no pórtico, a escadaria de pedra de verdade, com degraus que o corpo arremessado desce rolando. O cenário em
   volta conversa com elas, e elas não tapam a entrada das ondas.
5. **Fora do caminho:** os cantos das relíquias (Lanterna do Festival e Faixa de Discípulo), cada um pedindo um desvio
   curto, e os lugares das armas no chão (Bastão de Treino, Lança Quebrada e Jarro de Barro). Se a mudança C do plano
   (caminho com curva e desnível) já estiver no diretor da fase, o cenário segue as curvas dos blocos cinzas.
6. **Câmera:** a câmera lateral alta vê o grupo inteiro em todos os trechos. Objeto entre a câmera e os monges some ou
   fica transparente (material com esmaecimento pela distância da câmera), e nenhuma coluna tapa a luta.
7. **Colisão:** monge e inimigo arremessado não prendem em quina; o corpo solto (PC-86) cai no chão e não atravessa
   parede.
8. **Desempenho**, ainda com a luz de trabalho: Nanite nas malhas grandes, nada de malha pesada fora do Nanite. Anotar
   `stat unit` na onda maior com 4 jogadores.
9. **Os outros mapas:** o `L_Treino` e o `L_Sobrevivencia` usam um pedaço deste cenário (uma arena de 24 m): deixar o
   pátio de treino montado de modo que dê para copiar.

## Regras
- **Nada pago.** Só o grátis; cada pacote ou malha com uma linha em `docs/licencas.csv`. Geração 3D por IA (Meshy) só
  para objetos pequenos de fundo, marcados `gerado_por_ia`.
- Assets só no repositório de arte, nunca no Git deste repositório.
- **Originalidade:** o visual é nosso (`docs/biblia.md`, seção 9); nada de cenário, símbolo ou letreiro de outro jogo.
- **O ritmo não muda aqui.** Se o cenário pedir outro ponto para uma onda, anotar no diário: a nuvem muda a tabela.

## Critério de pronto
- A fase inteira jogável com o cenário; as ondas trancam nos mesmos pontos de antes.
- Vídeo em `docs/img/pc-87/patio-com-arte.mp4` (1920×1080, 60 fps) e as capturas.
- O `stat unit` da onda maior com 4 jogadores e as linhas novas em `docs/licencas.csv`.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

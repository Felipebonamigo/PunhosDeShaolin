# PC-52: câmera da arena e trechos de câmera

**Objetivo:** a câmera do grupo como a bíblia pede (seção 3): nas arenas ela recua e olha mais de cima para mostrar
o cerco, e ao longo da fase segue "trilhos por trecho" (um corredor aperta, um pátio abre, uma ponte mostra o
abismo). Até aqui ela só se afastava quando o grupo se espalhava, e com um monge cercado ficava colada nele.
**O que o Felipe vê:** vídeo de 60 s na fase 1: o caminho com dois trechos diferentes (a câmera muda sem tranco) e
uma arena trancando (a câmera recua e sobe, os 6 inimigos do cerco visíveis, inclusive os de trás do monge).
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-10 (câmera do grupo) e PC-49 (cerco de 360°) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSCamera.*`: com a arena trancada a distância vai de 1250 a 1900 cm (antes 900 a 1600) e a
  inclinação desce 10°; os inimigos da arena entram no quadro com peso 0,6 (os que ainda vêm de longe, não).
  `FTrechoDaCamera`, `PesoDoTrecho` e `AplicarTrechos`: os trechos somam distância, inclinação e lado, misturando
  400 cm na borda; dois encostados fazem a média. 3903 conferências.
- `APDSTrechoDaCamera`: uma caixa azul no editor (some no jogo) com `DistanciaExtra`, `InclinacaoExtra` e
  `LadoExtra`. O diretor lê todas no BeginPlay pela extensão da caixa no eixo da fase (por isso os trechos ficam no
  mapa da fase, não num subnível carregado depois). Sem ninguém vivo, a câmera fica parada.
- A distância conta com o campo de visão (55°): na arena, quem foi até a parede cabe porque a câmera recua, e o
  inimigo encostado na parede entra no cerco. Um trecho que aproxima não passa da distância em que todos cabem.
- Revisão de 17/12/2026, já no código: o monge caído sem vidas, à espera de ser levantado, ficava fora do quadro e da
  coleira: o grupo andava, ele sumia da tela e ninguém o achava. Agora ele conta no enquadramento e nos limites do
  grupo (`FicaNoQuadro`). A altura do olhar seguia a do diretor no mapa: segue a média dos pés de quem está no chão,
  suavizada (quem pula não leva o olhar), e a escada e a rampa não tiram mais o grupo da tela. Com a arena trancada,
  um trecho que aproxima não aproxima (cortaria o cerco); afastar, inclinar e o lado continuam (`AplicarTrechos` com
  `NaArena`). Em tela mais larga que 16:9 (ultrawide), o campo de visão horizontal abre para a altura vista ser a do
  16:9 (`CampoDeVisaoNaTela`; 21:9 dá 68,7°); 16:10 e 4:3 ficam nos 55°. 5545 conferências.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Na fase 1, pôr 2 ou 3 trechos onde o cenário pede (por exemplo, o corredor do mosteiro com −200 de distância e o
   pátio com +300 e −8°). Ajustar olhando, não pela conta. A câmera fica à direita da seta do diretor, olhando para
   a esquerda: `LadoExtra` negativo mostra mais o fundo (o lado esquerdo da seta), positivo mais a frente.
3. Conferir a arena com 1 jogador e 6 Sombras: ninguém do cerco fica fora da tela; com 4 jogadores espalhados, a
   câmera não passa de 1900 cm e ninguém some. Se ficar longe demais ou perto demais, anotar o número que pareceu
   certo no diário (a nuvem acerta as constantes).
4. Conferir que a câmera não atravessa parede nos trechos (se atravessar, anotar onde; o recurso é um trecho com
   distância negativa ali; com o grupo espalhado ela não aproxima além de todos caberem, e aí o recurso é a parede
   da frente sumir para a câmera, anotando onde).
5. Conferir também: com 2 jogadores, o que caiu sem vidas fica na tela até ser levantado; numa escada ou rampa o
   olhar sobe junto, sem pular a cada degrau; numa janela 2560×1080 a altura vista é a mesma da 1920×1080. O trecho
   vale a partir de uns 4 m antes da caixa (a mistura da borda). Com World Partition, os `APDSTrechoDaCamera` com
   "Is Spatially Loaded" desligado (o diretor os lê no BeginPlay). A câmera do diretor sem override de FOV no
   Blueprint (a ponte põe o campo). A câmera de perto da finalização passa pelo diretor, não por outra câmera.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-52/camera.mp4`.

## Regras
- Nada pago. A sensação é aprovada olhando: o número é ponto de partida.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências dos passos 3 e 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

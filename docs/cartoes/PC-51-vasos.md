# PC-51: vasos quebráveis

**Objetivo:** os vasos do protótipo voltam: postos no caminho de cada fase, um golpe do monge quebra e o vaso solta
chá ou pergaminho. No 3D também a urna grande, que aguenta alguns golpes e trinca antes de quebrar, e o poder de chi
que quebra o vaso no caminho e segue voando.
**O que o Felipe vê:** vídeo de 30 s na fase 1: o Long quebra um vaso com um soco (cacos, som, o chá caindo), trinca
uma urna duas vezes e quebra na terceira, e uma bola de chi quebra um vaso de longe.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-03 (o golpe acerta) fechado. A arte: malha de vaso gratuita (Fab ou Megascans), com linha em
`docs/licencas.csv`. Nada pago.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSVasos.*`: quantos golpes o vaso aguenta (1 a 5), golpe de inimigo não conta, e o que sai
  (chá, pergaminho, nada, ou sorteado: chá se alguém tem menos de 60% de vida, senão pergaminho). 3883 conferências.
- `APDSVaso` (`Corpo`, `Malha`, `Conteudo`, `Resistencia`, `SomDeQuebrar`, `TempoDosCacos`, `AoQuebrar`,
  `AoTrincar`). Não bloqueia quem anda (a IA anda reto até a vaga e empacaria) e não puxa a câmera.
- O golpe do monge (a caixa do golpe agora procura também `WorldDynamic`) e o poder de chi quebram; o inimigo não.
- O diretor solta o item com os mesmos Blueprints do item que cai de inimigo (`ClasseDoCha`, `ClasseDoPergaminho`).
- A conquista Oleiro Desastrado (quebre 30 vasos; medida `vasos`), a trigésima.
- Revisão de 17/12/2026, já no código: o `Corpo` do vaso só consulta e ignora todos os canais, menos WorldDynamic e
  Pawn (sobrepõe): antes bloqueava Visibility e o resto, e o boneco de pano, os corpos, os membros e a poça de sangue
  paravam em cima de uma caixa invisível quando alguém morria perto. A caixa do golpe acha o vaso pelo tipo; o poder
  de chi, pelo overlap. E o giro, que zera os atingidos a cada tique, contava três golpes na urna numa passada só:
  agora cada vaso conta uma vez por golpe (`VasosNoGolpe`, zerado no começo e no fim do golpe). 5545 conferências.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `BP_Vaso` (filho de `APDSVaso`, resistência 1) e `BP_Urna` (resistência 3, malha maior). Os cacos: Geometry
   Collection (Chaos) ou Niagara de cacos, disparados no `AoQuebrar`; a trinca (decal ou troca de malha) no
   `AoTrincar`, com um som curto. O pivô da caixa (35×35×50) é o centro: a base da malha fica em Z −50. Componente
   que o Blueprint somar (malha extra, luz) com colisão NoCollision. Os cacos somem com fade, não de uma vez;
   `TempoDosCacos` 0 ou menos vira 0,1 s. `ClasseDoCha` e `ClasseDoPergaminho` preenchidos em todo diretor, também
   no da sala de treino (fase 0). Decidido: acertar o vaso não emenda combo; arremesso, golpe Conjunto, armadilha e
   joelhada não quebram; o Recomeçar devolve os vasos (o mapa abre de novo).
3. Pôr os vasos nas fases como no protótipo (`web/js/motor.js`, os `objetos` de cada fase): 3 ou 4 por fase, um
   com pergaminho e os outros com chá, no caminho e não dentro das armadilhas. Uma urna por fase, sorteada.
4. Conferir: golpe de inimigo não quebra; o giro (golpe dos dois lados) quebra; o item que cai é o certo mesmo com o
   monge colado no vaso (o pergaminho enche o chi, não cura); ninguém empaca no vaso.
5. Ícones da conquista nova, Oleiro Desastrado (30 vasos), no mesmo estilo das outras (256×256, desbloqueado e
   bloqueado), e o cadastro dela no Steamworks pela lista de `docs/steam/conquistas.md`.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-51/vasos.mp4`.

## Regras
- Nada pago. Toda malha e som com linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

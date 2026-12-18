# PC-60: aviso de golpe pelas costas

**Objetivo:** no cerco de 360° (PC-49), o inimigo de trás prepara o golpe onde o jogador não vê. Enquanto um inimigo
prepara um golpe contra um monge, de costas para ele (fora do cone de 100° para cada lado da frente) e perto o
bastante para acertar, aparece uma marca no chão em volta do monge, na cor do jogador, apontando para o inimigo,
que enche até a hora do acerto. Dá para esquivar ou defender o que não se vê. Até 3 marcas por monge.
**O que o Felipe vê:** vídeo de 20 s: um monge cercado por quatro Sombras, as marcas aparecendo atrás dele e a
esquiva na hora certa.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-49 (cerco) e PC-18 (esquiva) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSAvisoDeGolpe.*`: quem conta como pelas costas, a distância (alcance do golpe + 150 cm), o
  ângulo na tela pela câmera, a urgência (0 a 1) e os 3 mais urgentes. 4247 conferências.
- `UPDSComponenteCombate::LerPreparo`: o que falta do preparo, o preparo inteiro e o alcance do golpe atual.
- `APDSControleDoJogador::GetAvisosDeGolpe` (`FPDSAvisoDeGolpe`: ângulo na tela, urgência e a direção no mundo),
  calculado no `PlayerTick` com os inimigos cujo golpe pega o meu monge (a faixa do golpe, `MongeNaFaixaDoGolpe`)
  e os projéteis de inimigo vindo nele; vazio pausado ou com o monge caído.
- Revisão: o alcance do projétil é o quanto ele voa (o arqueiro de longe também avisa) e o da investida soma o
  avanço durante o acerto.
- Revisão de 18/12/2026, já no código: a marca some na pausa (ficava congelada na tela); o aviso segue a faixa do
  golpe, não o alvo do inimigo: o golpe largo dos dois lados avisa quem está atrás dele, e a provocação no meio do
  preparo não apaga o aviso de quem continua na frente do golpe; o projétil já em voo avisa até chegar no monge, não
  até o disparo (`APDSProjetil::LerAmeaca`); o preparo do arqueiro soma o voo.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. A marca: um decal (ou Niagara) no chão em volta do monge, um arco na direção de `Direcao`, na cor do jogador
   (pelo índice dele), que enche com `Urgencia`. Sem asset novo pago; desenhar no material. Visível mas discreta:
   não pode brigar com a luta na tela de quatro. Os avisos se leem do controle de cada monge (no teclado dividido,
   o jogador 2 tem controle próprio): a marca vai no mundo, presa ao monge, ou um widget do jogador 1 percorre os
   quatro controles. Guardar o `GetAvisosDeGolpe` numa variável antes do ForEach (não chamar a cada volta).
3. Conferir com quatro Sombras em volta: só os de trás marcam; o da frente não. Com o chefe também. Pausar com a
   marca acesa: ela some. Um golpe largo dos dois lados marca quem está atrás do inimigo. Os preparos curtos quase
   não aparecem: para o vídeo, o chute do Sombra e o golpe do Bruto.
4. Se o aviso tirar o desafio, considerar ligá-lo só na dificuldade fácil e no Modo Aprendiz (anotar aqui para o
   Felipe decidir; padrão: ligado sempre).
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-60/aviso.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- A conferência do passo 3 passa.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

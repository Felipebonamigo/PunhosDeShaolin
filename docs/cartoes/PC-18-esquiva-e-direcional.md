# PC-18: esquiva e golpe direcional

**Objetivo:** lutar no cerco de 360° (bíblia, seção 3). RB com direção é esquiva: um passo rápido, invulnerável no
meio. Escapar de um golpe no meio do passo é a ESQUIVA PERFEITA: câmera lenta curta, chi e um contra-ataque que
tira 1,5× no próximo golpe. O analógico direito ataca na direção apontada, mirando o inimigo que estiver no cone.
**O que o Felipe vê:** vídeo de 60 s: o Long cercado por 5 Sombras, esquivando entre eles, uma esquiva perfeita com
contra-ataque, e socos para todos os lados pelo analógico direito.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 (inimigos que lutam) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSEsquiva.*`, testado (673 conferências): o passo (0,4 s, 380 cm, invulnerável de 0,03 a 0,28 s,
  recarga de 0,3 s), a esquiva perfeita (15 de chi, janela de contra de 1,2 s, 1,5× de dano, uma por esquiva), o
  peteleco no analógico e a escolha do alvo no cone (50° para cada lado, 450 cm; o mais perto, o mais alinhado
  desempata).
- Estado novo `Esquivando` (no fim do `EPDSEstado`). No combate: `Esquivar`, `GolpeNaDirecao`, `EstaNoContra`, o
  evento `AoEsquivar(bPerfeita)` e 4 montagens (`MontagemEsquivaFrente`, `Tras`, `Esquerda`, `Direita`). RB com o
  analógico empurrado esquiva em vez de defender; defendendo, empurrar o analógico esquiva.
- No lutador: `AcaoDirecional` (Valor 2D, analógico direito).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `IA_Direcional` (Axis2D) no analógico direito, com zona morta de 0,25, no `IMC_Luta`; ligar no `BP_Long` e no
   `BP_Shen`. No teclado inteiro, sem direcional por ora (o mouse fica para depois).
3. Montagens das 4 esquivas (curtas, 0,4 s, raiz parada: quem anda é o código). Fonte: Mixamo ou captura por vídeo
   (PC-19 compara as duas).
4. Efeitos no `AoEsquivar`: rastro fantasma do monge e o som do pano; na perfeita, um brilho dourado no monge
   enquanto `EstaNoContra`, e o som grave de "tempo parando".
5. Conferir jogando:
   - RB com direção esquiva; RB parado defende; segurando RB, empurrar o analógico esquiva;
   - o Sombra acerta no começo da esquiva, mas não no meio (a perfeita fica fácil de sentir, sem ser de graça);
   - depois da perfeita, o soco seguinte tira mais e o brilho apaga;
   - o analógico direito soca para os 8 lados e vira para o Sombra que estiver perto da direção (o caído e o que
     levanta ficam de fora);
   - depois de socar com o analógico direito, com o esquerdo solto: RB defende (não esquiva), RT dá o poder parado e
     o pulo sai reto;
   - esquivar por cima do braseiro ou dos espetos (PC-16) não dá a perfeita (sem câmera lenta, chi nem contra): no
     meio do passo, só não machuca;
   - esquivar descendo a escadaria do pátio ou uma rampa: se o monge voar degraus, anotar no diário (a nuvem troca o
     impulso da esquiva por velocidade no chão);
   - 4 monges esquivando juntos não deixam o mundo lento para sempre (a câmera lenta volta a 1).
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-18/esquiva.mp4`.

## Regras
- **Originalidade:** esquiva e contra-ataque são do gênero; nada de nome, efeito ou "modo" copiado de outro jogo.
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando.
- Vídeo e diário com os números ajustados (duração, invulnerabilidade, janela do contra).
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
- **25/12/2026, manhã, sem a Unreal (o PC estava com o Detonauto). Nada foi montado nem jogado ainda; o C++ compilou à tarde, às 16:36.**
  - Núcleo, com teste: quanto resta da janela do contra-ataque (`FracaoDoContra`) e quantas sombras o passo deixa
    (4 no perfil completo, 2 no portátil). 5815 conferências, 0 falhas.
  - C++ novo: `UPDSComponenteRastro` deixa as sombras do corpo no passo, a de ouro na perfeita e o brilho no monge (e no
    bastão) enquanto vale o contra-ataque. O som do passo e o do tempo parando entraram no `UPDSComponenteSom`.
  - Animações: quatro do Long e quatro do Shen, feitas por conta e vistas no Blender com os corpos vestidos.
  - Sons: passo (dois) e tempo parando, conferidos só pelo espectro; ninguém ouviu.
  - `Tools/montar-pc18.py` ensaiado fora da Unreal: sobram 4 falhas, todas de propriedades do C++ que ainda não foi compilado.
  - `Tools/testar-pc18-no-play.py` escrito (partes `esquiva`, `esquivaDoShen` e `quatro`), nunca rodado no jogo.
  - As animações, os sons e os efeitos já têm linha em `docs/licencas.csv`.
  - **Falta:** montar depois do PC-12 e do PC-82; rodar as três partes sem falha; escrever o `Tools/gravar-pc18.py` e gravar; descer a escadaria
    esquivando; o braseiro e os espetos esperam o PC-16; a linha sobre diversão e visual.
- **26/12/2026, no PC:** montado, testado e gravado (`docs/img/pc-18/esquiva.mp4`, 59 s, enviado ao Felipe).
  - Teste no jogo: `esquiva` 41, `esquivaDoShen` 26, `quatro` 5 conferências, 0 falhas. O contra vale 1,5 vez, com o dano arredondado.
  - Diversão e visual: a câmera lenta deixa ver o golpe que não pegou. No cerco apertado, as sombras do passo cobrem o Long.
  - Falta: a escadaria, o braseiro e os espetos (PC-16), o executável e o Felipe aprovar.

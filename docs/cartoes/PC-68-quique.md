# PC-68: quique na parede e no chão

**Objetivo:** o que o plano prometeu na seção 5 ("lançamento e combos no ar, quique na parede e no chão") e ainda não
existia. Duas regras:
- **Parede:** o inimigo lançado que bate numa parede a 3 m/s ou mais leva 6 de dano, sobe como no malabarismo e volta para o
  meio da luta, ainda no ar, para emendar o malabarismo. Uma vez por voo; o estilo é de quem o lançou.
- **Chão:** o monge no ar que acerta um inimigo no ar com o chute aéreo o **crava**: ele desce rápido (14 m/s), bate
  no chão, leva 4 e quica para o alto, pronto para mais. Uma vez por voo.
**O que o Felipe vê:** vídeo de 20 s, com trechos em câmera lenta: o terceiro soco joga um inimigo contra a parede do
Pátio, ele quica e volta para o combo; Shen pula, crava um inimigo no ar e o pega de novo no quique.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-03 (combate e lançamento) e PC-05 (inimigos que lutam) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSQuique.*` (quando quica na parede, a volta, o golpe da parede; cravar, quicar no chão, o golpe
  do quique) e `FAcertoEntrada::Crava`/`FAcertoResultado::Cravado` no `ResolverAcerto`. 4423 conferências.
- Ponte (`UPDSComponenteCombate`): `QuicarNaParedeSePrecisar` no voo (`AtualizarCorpo`, estado Lançado): um
  traço curto na direção do voo, canal `WorldStatic`, normal quase horizontal; o baque é um `ReceberGolpe` de quem
  lançou (estilo de malabarismo e a medida `quiquesNaParede` para ele) e a volta é um `LaunchCharacter`. Só o
  inimigo quica. O chute do monge no ar num inimigo no ar crava (`Entrada.Crava`); ao tocar o chão, o cravado leva
  `AcertoDoQuiqueNoChao` e sobe. `AoQuicar(bParede)` para os efeitos; os quiques zeram ao cair, levantar ou morrer.
- Revisão de 18/12/2026, já no código: o `AoQuicar` passa onde bateu e para que lado a superfície está virada (`Onde`,
  `Normal`), para o decalque da rachadura; o baque na parede joga o sangue e o corpo para fora dela, não para dentro;
  um malabarismo que rebate o inimigo para longe da parede não o faz quicar com a velocidade do voo de antes.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `AoQuicar(bParede, Onde, Normal)`, no componente de combate do `BP_` do inimigo (não no ator): poeira e
   rachadura na parede (decalque que some, em `Onde`, virado para `Normal`), baque surdo; no chão, poeira em anel.
   Anotar aqui os `NS_`/`SW_` usados.
3. Conferir que a parede é achada: o traço vai na direção do voo, no canal `WorldStatic`; paredes de malha que não
   são `WorldStatic` (portões que se mexem) não quicam. Anotar quais paredes de cada fase quicam. Os limites da arena
   não são paredes (só seguram os monges): o inimigo só quica em parede de verdade. Um `BlockingVolume` na beira de
   um vão faz quicar em vez de cair no vão: evitar.
4. Sentir: 3 m/s contra a parede é o começo (o terceiro soco lança a 3,5 m/s com Long e 4 com Shen). Se quicar demais ou de menos,
   mudar `VelocidadeParaQuicar` em `Nucleo/PDSQuique.h` (e o teste) e anotar.
5. Conferir: uma vez por voo em cada; quem morre na parede cai ali; o chefe com `PisoDeVida` não morre na parede.
   Depois da parede ele volta só uns 60 a 70 cm: ver se quem bateu consegue emendar (passo 4).
6. Vídeo em `docs/img/pc-68/quique.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- A conferência do passo 5 passa.
- Vídeo e diário.

## Notas da revisão (09/12/2026)
- 23/12/2026: os inimigos agora voam com gravidade 3, não 5 (PC-03). O quique sobe mais e dura mais: conferir a altura.
- O terceiro soco não chegava aos 4,5 m/s: o limite caiu para 3 m/s; a volta subia só 15 cm (gravidade do voo é 5
  g) e virava Caído na hora: agora sobe 750 cm/s, como o malabarismo, e volta com 60%.
- A parede é achada por uma esfera do tamanho do lutador (pega a batida de lado) e com a velocidade do quadro
  anterior (encostando, o movimento zera a parte contra a parede).
- Quem morre no baque cai ali; o chefe intocável ou protegido não quica; os quiques dão pontos, combo e estilo a
  quem lançou (o Sopro do Dragão também, pelo `Instigator`); só o chute aéreo crava (giro e poderes no ar, não); um
  malabarismo para cima desfaz o cravado.
- Paredes invisíveis (`BlockingVolume`) e espelhos de degrau alto também quicam: anotar no passo 3 se incomodar.

## Diário
(o PC escreve aqui)

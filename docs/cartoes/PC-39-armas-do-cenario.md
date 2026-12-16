# PC-39: armas do cenário

**Objetivo:** pegar do chão um bastão, uma lança ou um jarro e bater com ele até quebrar, ou arremessar. Variedade
na pancadaria sem golpe novo para aprender: o mesmo soco e chute, com o alcance e o peso da arma.
**O que o Felipe vê:** vídeo de 40 s: o monge pega um bastão no chão, acerta uns golpes até ele lascar e quebrar;
pega um jarro e arremessa (ele se espatifa e derruba); um inimigo larga uma lança ao morrer; um monge derrubado
larga a arma e o parceiro pega.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-03 (combate), PC-06 (agarrão) e PC-10 (o parceiro que pega a arma) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSArmas.*` e `Data/Armas.csv` (6 armas: bastão de treino, lança quebrada, jarro de barro, galho
  nodoso, corrente do poço, tocha da torre), com as fases em que cada uma aparece. 3232 conferências.
- `APDSArmaNoChao`: a arma posta no nível ou caída (`IdDaArma`, `Usos`; 0 = nova). Desce até o chão ao nascer.
- `UPDSComponenteCombate`:
  - o agarrar pega a arma mais perto (`RaioDePegarArma`, 130 cm) quando não há ninguém que dê para segurar;
  - com arma na mão, o agarrar arremessa (projétil que derruba; a arma que não quebra cai onde ele parar), menos
    perto de um tonto: aí finaliza e a arma cai no chão;
  - soco e chute com a arma usam o dano, o alcance e a natureza dela, e gastam um uso por golpe que acerta;
  - quem cai, é agarrado ou morre larga a arma com os usos que sobraram;
  - `TemArma`, `GetArma`, `GetUsosDaArma` e os eventos `AoMudarArma` e `AoQuebrarArma`.
- `APDSDiretorDaFase`: mapa `Armas` (id → Blueprint). O inimigo comum larga uma arma da fase 8% das vezes.
- Arma quebrada conta para a conquista "Tudo Serve" (20 armas).
- Revisão de 16/12/2026, já no código:
  - com a arma, o golpe que lança ainda lança (o terceiro soco abre o malabarismo, como sem ela);
  - a arma que se espatifa no arremesso não chama `AoQuebrarArma` na mão (os cacos saem no impacto do projétil); o
    arremesso tem o evento `AoArremessarArma` (a animação), antes do `AoMudarArma` vazio;
  - arma caída sem chão em 10 m (o abismo) some, e o agarrar não pega arma com mais de 150 cm de desnível (a do fundo
    do vão não vem para quem está na beirada);
  - no máximo 8 armas caídas no mapa ao mesmo tempo (a mais velha que ninguém pegou some); as postas no nível não
    entram na conta.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Um Blueprint por arma (`BP_Arma_Bastao`, `BP_Arma_Lanca`, `BP_Arma_Jarro`, `BP_Arma_Galho`, `BP_Arma_Corrente`,
   `BP_Arma_Tocha`) filho de `APDSArmaNoChao`, com a malha deitada e o `IdDaArma`. Malhas de pacote gratuito ou
   feitas no PC, cada uma com linha em `docs/licencas.csv`.
3. Pôr os seis Blueprints no mapa `Armas` do diretor de cada fase e da arena (a arma sem Blueprint gasta o sorteio
   dos 8% e não cai), e algumas armas postas à mão nos níveis (o bastão já na sala de treino).
4. No monge: em `AoMudarArma`, prender a malha da arma no osso da mão (ou tirar, com `NAME_None`); o Shen já tem
   bastão: esconder o dele enquanto segura outra arma. Em `AoQuebrarArma`, lascas ou cacos em Niagara e som. Em
   `AoArremessarArma`, a animação do arremesso. Em `Projeteis` do combate, um Blueprint de projétil por id de arma,
   com a malha girando num componente filho (o projétil vira com a velocidade) e a luz zerada (menos na tocha; sem
   ele voa o projétil puro, sem malha e brilhando como fogo). No do jarro, do galho e da tocha, os cacos e o som no
   `EfeitoDeImpacto` e no `SomDeImpacto` (eles se espatifam onde batem).
   A malha de cada `BP_Arma_*` com o pivô embaixo (o ator fica 5 cm acima do chão). O chão dos níveis é
   `WorldStatic`: a arma caída procura só ele, e sem chão em 10 m some. A arma fica na mão no Golpe Conjunto e nas
   cenas: conferir se as animações aceitam.
5. HUD: um ícone pequeno da arma com os usos ao lado da vida.
6. Conferir jogando:
   - o agarrar ainda agarra e finaliza quando há inimigo perto; a arma é pega quando não há ninguém que dê para
     segurar (nem o chefe na frente impede);
   - com arma na mão, perto de um tonto, o agarrar finaliza (a arma cai); longe, arremessa;
   - o bastão quebra no oitavo golpe que acerta; a investida que pega dois inimigos gasta um uso só (os golpes de
     vários acertos dos monges custam chi e saem sem a arma);
   - com o bastão, soco, soco, soco ainda lança e o chute aéreo emenda;
   - o inimigo que morre no vão não deixa arma flutuando;
   - o especial (custa chi) sai sem a arma e não gasta;
   - o jarro arremessado quebra; o bastão arremessado volta ao chão com os usos que tinha;
   - derrubado, o monge larga a arma e o parceiro pode pegar;
   - chefe não larga arma.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-39/armas.mp4`.

## Regras
- Nada pago. Armas do mesmo tipo de qualquer jogo de briga de rua (bastão, jarro, corrente) podem; nada que lembre
  arma característica de outro jogo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 6 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

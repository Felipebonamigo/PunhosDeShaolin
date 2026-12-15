# PC-86: o canto bonito

**Objetivo:** 10 m do Pátio na qualidade final, antes da fatia vertical (mudança B do
`docs/plano-de-producao.md`). O Long contra os Sombras, com a sequência de socos e a finalização, a camada do
corpo ligada (o golpe chega ao alvo, o corpo cede onde apanhou, o morto cai solto), luz e som finais. Se 30
segundos não ficarem lindos, 4 fases também não ficarão; melhor saber agora. Este cartão também mede duas coisas
que hoje são chute: quantas horas custa um pedaço de jogo nesta qualidade e se 12 personagens em tela cabem em
60 fps.
**O que o Felipe vê:**
- um vídeo de 30 a 60 s, jogado (não sequência), que poderia entrar no trailer;
- 10 s do mesmo trecho com a camada do corpo desligada e ligada, lado a lado;
- 2 min de jogo gravados sem corte;
- os tempos de quadro com 2 e com 12 personagens em tela.

Com isso ele decide o portão 1: é este o visual? Qual fonte de animação (PC-22)? Há orçamento?
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-02 (o Long e o Pátio), PC-06 (a sequência, o Sombra que luta e a finalização provisória) e
PC-22 (a fonte de animação) fechados. O PC-10 ajuda (4 monges de verdade na medida do passo 8), mas não é
obrigatório.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- **Ponte (C++ escrito, não compilado):** `UPDSComponenteCorpo` (`Public/PDSComponenteCorpo.h`) já está no
  `APDSLutador` e no `APDSInimigo` (`Corpo`), com o `UMotionWarpingComponent` (`AjusteDoGolpe`) e o
  `UPhysicalAnimationComponent` (`AnimacaoFisica`). O `Build.cs` ganhou o módulo `MotionWarping`.
- **Núcleo (testado):** as regras estão em `Nucleo/PDSCorpo.h`:
  - quanto o golpe anda: até 1,5 m, nunca para trás, parando a 70 cm do centro do outro;
  - para onde gira: o adversário mais perto dentro de 45° da frente;
  - onde pega: cabeça, peito, barriga ou pernas (coluna opcional `Parte` em `Data/Golpes.csv`);
  - quanto o corpo cede e por quanto tempo: de 0,25 a 0,5 s;
  - o empurrão do morto.
- **Desligar para comparar:** no console, `pds.Corpo 0` desliga tudo e `pds.Corpo 1` liga. Por lutador, no
  componente Corpo do Blueprint: `bAjustarGolpe`, `bReagirComFisica`, `bBonecoDePanoNaMorte`.
- O monge não cai solto ao morrer (ele renasce); o chefe também não (tem cena final), nem quem morre na
  finalização (a animação em par já termina no chão).

## Passos
1. **Compilar** com o editor fechado. É a primeira compilação desta ponte: erro vai para o diário, com a
   mensagem inteira, e a nuvem corrige no mesmo dia. No pátio, o Long entra como no `L_Treino` do PC-03: posto
   no mapa com `Auto Possess Player` = `Player 0` (o modo de jogo das fases só chega no PC-09).
2. **Physics Asset** do Long e do Sombra:
   - corpos (cápsulas simples) em `neck_01`, `spine_03`, `spine_01`, `thigh_l` e `thigh_r`, e nos ossos abaixo
     deles;
   - limites de junta que não dobram o corpo ao contrário;
   - se o esqueleto usar outros nomes, mudar os ossos no componente Corpo do Blueprint, não no C++.

   O log avisa uma vez por lutador se o osso não tiver corpo.
3. **Janela "Alvo" nas montagens** dos golpes de perto (`soco1`, `soco2`, `soco3`, `chute`, `joelhada`,
   `investida`, `pisao`): Motion Warping com Skew Warp e Ignore Z Axis, do começo do preparo até um pouco antes
   do acerto (coluna `Inicio` da `Golpes.csv`). Conferir:
   - o soco dado a 1,2 m chega ao Sombra sem escorregar;
   - de frente para a parede, não atravessa;
   - o golpe que já anda sozinho (`investida`) só gira para o alvo: na montagem dela, a janela vai com "Warp
     Translation" desligado (ligado, o passo do preparo some);
   - sem ninguém na frente, o golpe sai como antes.
4. **O corpo que cede:** bater em cada parte e ver a parte ceder e voltar. O `soco3` pega na cabeça, o `chute` na
   barriga, o `pisao` nas pernas e o resto no peito.
   - Ajustar `MolasDaReacao`, `MultiplicadorDoPeso` e `MultiplicadorDoImpulso` no `BP_Sombra` até parecer
     pancada, e não boneco mole nem estátua.
   - Anotar os valores finais no diário; se mudarem muito, a nuvem leva ao núcleo.
5. **O morto que cai solto:**
   - o Sombra morto cai como um corpo e voa um pouco com o último golpe, mole, sem ficar duro nem meio em pé
     depois de ter cedido a outros golpes; ele só solta depois do congelamento do golpe (não voa no meio dele);
   - morto pelo pisão, amolece onde está, sem voar;
   - não atravessa chão nem parede, não empurra os lutadores nem a câmera, e nada bate no lugar invisível onde ele
     morreu;
   - a poça de sangue nasce embaixo do corpo, não onde ele morreu;
   - para de se mexer uns 5 s depois de parar (caído de um degrau, não congela no ar);
   - o morto que sai da tela some; com mais de 8 mortos na tela (9 Sombras postos no mapa servem), o mais velho
     some de uma vez. Se for rápido, dar ao material do Sombra um parâmetro escalar que o dissolve (0 a 1) e pôr
     o nome dele em `ParametroDeSumir` no componente Corpo: o mais velho passa a se desfazer em 1,5 s. Senão,
     anotar no diário;
   - o finalizado no chão não segura o monge que passa por cima;
   - na finalização, segue a animação dela, sem cair solto.
6. **Luz e som finais** em 10 m do Pátio do PC-02:
   - luz: lanternas e braseiro com Lumen, névoa, poças no chão de pedra e a câmera do jogo;
   - som: o golpe em camadas do `UPDSComponenteSom`, com os sons grátis provisórios;
   - um material ou som novo só se for grátis, com linha em `docs/licencas.csv`.
7. **Gravar jogando** (1920×1080, 60 fps): o Long contra 1 Sombra e depois contra 3, com aproximação, sequência,
   chute, Sombras reagindo, a finalização e corpos caindo. Depois, o mesmo trecho de 10 s com `pds.Corpo 0` e com
   `pds.Corpo 1`.
8. **Medir** com `stat unit` e `stat gpu`, nesta cena:
   - 2 personagens;
   - 12 personagens: 4 monges e 8 Sombras lutando, com 8 corpos soltos no chão. Sem o PC-10, servem 4 monges
     parados postos no mapa;
   - os 12 de novo com `pds.Corpo 0`, para saber quanto a camada custa.

   A meta é 16,6 ms no PC do Felipe.
9. **Contar as horas:** quanto levou cada parte (personagem, animação, luz, som, ajuste do corpo), para a nuvem
   estimar quanto custa um minuto de jogo nesta qualidade.

## Regras
- **Nada pago.** Só o grátis: MetaHuman, Megascans, Game Animation Sample, gratuitos da Fab e a fonte que o
  PC-22 escolheu.
- Assets só no repositório de arte, nunca no Git deste repositório; cada um com uma linha em `docs/licencas.csv`.
- **Originalidade:** o visual é nosso (`docs/biblia.md`). Nada de golpe característico, símbolo ou cenário de
  outro jogo.
- Sem truque que não vá para o jogo: a cena roda no jogo, com a câmera do jogo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- Vídeos em `docs/img/pc-86/`: `canto-bonito.mp4` (30 a 60 s), `corpo-desligado-e-ligado.mp4` (10 s, lado a lado)
  e `dois-minutos.mp4`, mais 3 capturas paradas.
- Os tempos de quadro do passo 8 e as horas do passo 9 no diário.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)

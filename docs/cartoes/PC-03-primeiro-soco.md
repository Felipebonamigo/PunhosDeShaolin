# PC-03: o primeiro soco

**Objetivo:** sentir o golpe. Long dá a sequência de 3 socos e o chute num boneco de treino, com o peso do
protótipo: congelamento de acerto, tremor, empurrão, lançamento no terceiro soco.
**O que o Felipe vê:** um vídeo de 30 s jogando no controle (velocidade normal e um trecho em câmera lenta) e,
se quiser, o executável de teste para jogar.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-01 fechado. O PC-02 ajuda (Long como MetaHuman) mas não é obrigatório: sem ele, usar o Manny.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `UPDSComponenteCombate`: lê `Data/Golpes.csv` direto (editar o CSV e dar Play de novo já vale), toca as
  montagens no tempo da tabela, procura acerto numa caixa na frente do lutador, aplica as regras do núcleo.
  Os CSVs se editam num editor de texto (VS Code, Bloco de Notas), não no Excel: aberto no Excel, o arquivo fica
  travado e o Play pode não ler; e o Excel em português salva com ";" e vírgula decimal, que a leitura recusa.
- `APDSLutador`: andar relativo à câmera, câmera alta de lado, soco, chute, especial, defesa, pulo.
- `APDSBonecoDeTreino`: o Sombra parado, que escreve o dano e a reação e volta à vida em 2 s.
- Antes do commit de qualquer mudança no C++: `python3 Tools/conferir-cpp/conferir_cpp.py --todos` e
  `Tools/testar-nucleo.sh`. Erro de compilação que escapou do conferidor vira regra nova nele.

## Regras
- A tabela manda no tempo do golpe. Se a animação não couber, mude a tabela e anote no diário o valor antigo.
- Animação só grátis: Mixamo (precisa de conta da Adobe; sem login no PC, isso vira decisão do Felipe pela
  central e o cartão segue com o Manny e montagens provisórias). Linha em `docs/licencas.csv` para cada uma.
- Nada licenciado no repositório público: assets só no repositório de arte (`Content/`).

## Passos
1. Compilar `PunhosDeShaolinEditor`. Erros: consertar, anotar no diário e acrescentar a regra ao conferidor.
2. Controles em `Content/PunhosDeShaolin/Entrada/`: `IMC_Luta` e as ações `IA_Mover` (2D), `IA_Soco` (X),
   `IA_Chute` (Y), `IA_Especial` (RT), `IA_Defender` (RB), `IA_Pular` (A), também no teclado (WASD, J, K, L,
   Shift, espaço).
   `IA_Defender` fica sem gatilho (ou com Down): com o Pressed, o Completed chega no quadro seguinte e a defesa solta.
3. Animações: do Mixamo, soco de jab, direto, gancho (lança), chute frontal e uma reação de "atingido", com
   retarget para o esqueleto do Long (MetaHuman) ou do Manny. Uma montagem por golpe (`AM_Long_Soco1`...).
   Chute aéreo, investida e pisão podem sair provisórios, repetindo a montagem do chute.
4. `BP_Long` (filho de `APDSLutador`): malha, ABP, `MapaDeControles` e as ações, e no componente Combate as
   `Montagens` (soco1, soco2, soco3, chute, chuteAereo, investida, pisao), a `MontagemAtingido` e um
   `TremorDeAcerto` (`BP_TremorAcerto`, onda curta de 0,15 s).
   No ABP, as poses pelo estado do combate (`GetEstado`): no ar (Lancado), deitado (Caido), levantando, tonto, morto
   e a guarda (Defendendo). Sem isso o caído fica 1,15 s de pé e o soco parece atravessá-lo (a caixa ignora caídos
   de propósito), e o boneco que morre fica em pé. Ler o estado no Event Blueprint Update Animation é o caminho
   simples; com o Use Multi Threaded Animation Update, `GetEstado` e `EstaVivo` já são thread-safe.
5. `BP_Boneco` (filho de `APDSBonecoDeTreino`) com o Manny e a `MontagemAtingido`. Mapa `L_Treino`: o pátio do
   PC-02, se existir, ou um chão simples com luz, com 3 bonecos, um deles com `bSempreDefendendo`, e o `BP_Long`
   posto no mapa com `Auto Possess Player` = `Player 0` (o modo de jogo do projeto ainda é o padrão da Unreal, que
   sem isso faz nascer um `DefaultPawn` voador e o Long fica parado). O log avisa se faltar o `MapaDeControles`.
6. Jogar no controle com `bMostrarAcerto` ligado e conferir (soltar o analógico antes do X: com ele no fim por
   0,3 s o monge corre, e o X vira a investida):
   - errar o soco1 não deixa emendar; acertar deixa (a sequência sai X, X, X no ritmo);
   - o soco3 lança e um chute aéreo logo depois quica o boneco no ar (malabarismo);
   - o boneco defendendo leva 20% pela frente e o dano inteiro pelas costas;
   - o congelamento e o tremor se sentem sem parecer travamento;
   - martelar o chute no meio da sequência não corta o soco (golpeando, o chute só sai como o segundo pisão);
   - na sequência X, X, X só o soco3 lança: o soco2 não vira malabarismo;
   - correndo (analógico no fim), o X sai como a investida.
7. Ajustar `TempoNoCongelamento`, `GravidadeNoAr`, `LarguraDoAcerto` e as colunas da tabela até ficar gostoso.
   Anotar cada valor mudado (antes e depois) no diário. Se o chute aéreo não alcançar o soco3 (o boneco fica uns
   0,57 s no ar; o pulo do monge, a 700 cm/s com gravidade 1, leva uns 1,4 s e parece flutuar), aproximar o pulo do
   protótipo (×2,5: `JumpZVelocity` 1600 e `GravityScale` 5) ou baixar o `Recuo` do soco3. O pulo já sai na
   velocidade do analógico, como no protótipo.
8. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-03/primeiro-soco.mp4`, com um trecho em câmera lenta
   (`slomo 0.25`) mostrando o congelamento.

## Notas da revisão (15/12/2026)
- O boneco com `bSempreDefendendo` quebra a guarda depois de uns 6 socos (postura do PC-67) e passa a levar o dano
  inteiro: é o esperado, não é erro.
- "No ar" agora é caindo e longe do chão (mais de 10 cm): o empurrão de chão e a esquiva põem o boneco em queda por
  uns quadros, e o golpe seguinte virava malabarismo, o soco virava chute aéreo e a Fúria caía.
- O golpe que acerta quem está esquivando, intocável ou protegido passa sem pegar: não congela, não conta combo.
- A montagem de atingido e a de bloqueio param quando o lutador volta a ficar livre (antes deslizava na pose).
- A caixa do acerto conta só a cápsula de quem apanha (a malha com Physics Asset também respondia).
- Dois congelamentos juntos: vale o que acaba depois. A caixa de `bMostrarAcerto` fica vermelha o golpe todo que
  acertou.
- O soco apertado até 0,15 s antes da recuperação fica guardado e emenda se o golpe acertar (`GuardaOSoco`, 23/12/2026).
- Se incomodar no controle, anotar no diário e a nuvem faz: virar o monge para o analógico no começo do golpe.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 6 passam, jogando.
- Vídeo e diário com os valores ajustados; o que mudou em `Data/Golpes.csv` vai num commit separado.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
### 22/12/2026 (o Claude no PC do Felipe, pelo Remote Control)
- Passo 1: a ponte já compilava desde o PC-01 (Succeeded).
- Mixamo pede conta da Adobe, que o PC não tem. Mas a Unreal 5.8 traz no modelo de terceira pessoa o Manny com três
  ataques desarmados (`MM_Attack_01` a `03`), um ataque carregado, a investida (`MM_Dash`), reações de atingido e
  de morte, o `ABP_Unarmed` e o Physics Asset. Copiado para `Content/Characters/Mannequins` (linha em
  `docs/licencas.csv`). Provisório até o monge.
- `Tools/montar-pc03.py` (editor sem janela) montou tudo e foi conferido lendo os assets de volta:
  - passo 2: `IMC_Luta` e `IA_Mover` (2D), `IA_Soco`, `IA_Chute`, `IA_Especial`, `IA_Defender` (sem gatilho),
    `IA_Pular`, no controle (X, Y, RT, RB, A, analógico com zona morta) e no teclado (WASD, J, K, L, Shift, espaço);
  - passo 3: `AM_Long_Soco1..3` (os três ataques), `AM_Long_Chute` (ataque carregado, também no chute aéreo e no
    pisão), `AM_Long_Investida` (Dash) e `AM_Atingido` (reação leve de frente);
  - passos 4 e 5: `BP_Long` (Manny, `ABP_Unarmed`, controles, montagens, `bMostrarAcerto`) e `BP_Boneco` (Quinn,
    atingido); `L_Treino` com o Long no Jogador 0 e 3 bonecos, o do meio com `bSempreDefendendo`.
- O jogo abre no `L_Treino` sem erro do projeto: "BP_Long_C_0: 11 golpes de 'long'", os bonecos com os do Sombra.
  Os erros do log são dos toolsets experimentais da engine (Python no modo jogo) e um ensure do
  `LocalizableMessage` ao fechar à força; nenhum é do projeto.
- Achado: o log dizia "Idioma dos textos: en (sistema: en)" com o Windows em português. A Unreal só aceita como
  idioma atual uma cultura que o projeto tenha traduzida; corrigido na nuvem (bb3bffd) lendo o idioma do sistema.
- No Git Bash, um caminho `/Game/...` na linha de comando vira caminho do Windows: usar `MSYS_NO_PATHCONV=1`.
- **Falta:**
  - as poses do ABP pelo `GetEstado` (no ar, deitado, levantando, tonto, guarda): o `ABP_Unarmed` não tem; precisa
    de um ABP nosso, filho dele, com o grafo de estados, feito no editor com janela;
  - conferir que o `ABP_Unarmed` tem o slot `DefaultSlot` (sem ele as montagens não aparecem);
  - o `BP_TremorAcerto`;
  - os passos 6 a 8: jogar no controle, ajustar os valores e gravar o vídeo. Isso pede o Felipe no PC (a tela
    estava bloqueada) ou uma gravação automática.

### 22 e 23/12/2026: a sequência jogada por script (`Tools/testar-pc03-no-play.py`, ainda só na cópia do PC)
- O script dá Play no `L_Treino`, em câmera lenta, chama as funções do combate e anota estado e vida. Confere:
  - soco 1, 2 e 3 tiram 5, 6 e 10; só o soco 3 lança; o soco no vazio não emenda;
  - o boneco que defende leva 1 de 5 pela frente (20%) e 5 pelas costas;
  - o chute aéreo **não** alcança o boneco lançado pelo soco 3: ele fica uns 0,66 s no ar e o Long só se solta uns
    0,25 s antes da queda. Falhou com o pulo de fábrica (700 e gravidade 1), com o do protótipo (1600 e 5) e com o
    `Recuo` do soco 3 em 150 (a tabela voltou a 350).
- O soco apertado no congelamento ou na fase ativa se perdia. Corrigido na nuvem (`GuardaOSoco`); falta compilar e
  repetir o teste no PC.
- Em aberto: baixar o `GravidadeNoAr` do `BP_Boneco` de 5 para 3. O comando foi interrompido no meio e o PC não
  reconectou: conferir o valor gravado no `BP_Boneco` e no `BP_Long` (pulo 1600 e gravidade 5) antes de seguir.
- As fotos ainda não provam que as montagens aparecem (o `DefaultSlot` do ABP): olhar de perto.

### 23/12/2026: poses, tempo do punho, tremor e vídeo (o Claude no PC, sessão local)
- Nenhum editor tinha sobrado aberto. Valores salvos: `BP_Long` com pulo 1600 e gravidade 5; `BP_Boneco` com
  `GravidadeNoAr` 3 (o comando interrompido tinha gravado).
- `GuardaOSoco` compilado e conferido: a sequência emenda com o aperto cedo.
- `Tools/testar-pc03-no-play.py` agora aperta as ações do `IMC_Luta` (o caminho do controle), roda em passo fixo de
  60 fps e dá o veredito sozinho: 17 conferências, 0 falhas, uns 40 s. As medidas de 22/12 saíram com o editor a 3
  quadros por segundo e sem o analógico.
- Chute aéreo depois do soco 3, medido com o Long pulando 0,05, 0,15 e 0,25 s depois de ficar livre:
  - `GravidadeNoAr` 5: não pega. Com 3 e o analógico para o boneco: pega nos três atrasos, e ainda crava no chão;
  - com 3 e sem o analógico: não pega;
  - `Recuo` do soco 3 em 250 pegava até sem o analógico, mas ficaria abaixo dos 300 cm/s do quique na parede
    (`VelocidadeParaQuicar`) e o soco 3 deixaria de quicar. Ficou em 350: `Data/Golpes.csv` não mudou.
- Valores mudados (antes → depois): `BP_Long` pulo 700 → 1600 e gravidade 1 → 5; `BP_Boneco` `GravidadeNoAr` 5 → 3;
  entrada das montagens dos golpes 0,25 → 0,03 s e saída 0,25 → 0,12 s.
- O soco não aparecia: a mistura de entrada era quase o golpe inteiro, e o punho estava a 21 cm do corpo quando o
  dano entrava. O ritmo da montagem agora muda no acerto (`InstanteDoAcerto` no combate, `RitmoDaMontagem` no núcleo):
  89, 63 e 120 cm nos três socos.
- Poses por estado: em vez do grafo no ABP, o mapa `Poses` do combate toca uma montagem por estado (serve a qualquer
  ABP com o `DefaultSlot`, que o `ABP_Unarmed` tem). O modelo da Unreal não tem ninguém deitado, então
  `Tools/montar-pc03-poses.py` gera no ar, caído, levantando e tonto; a guarda é a mira do fuzil. Tudo provisório.
- `BP_TremorAcerto`: onda de 0,15 s. Na engine o multiplicador de rotação nasce em 0; precisa ligar.
- Os ataques do modelo têm movimento de raiz: o Long anda no soco mesmo com `Avanco` 0 na tabela. Rever com as
  animações do monge. O IK dos pés do ABP também segura no chão qualquer chute dado em pé.
- Núcleo no `cl` (o PC não tem `g++`): 5600 conferências, 0 falhas. Conferidor da ponte: 0 erros.
- Vídeo: `docs/img/pc-03/primeiro-soco.mp4` (28 s, 1920×1080, 60 fps), gravado com `Tools/gravar-pc03.py`; o fim é em
  câmera lenta.
- Na diversão e no visual: o soco agora se vê acertar, e quem cai fica no chão em vez de em pé.
- **Falta para fechar:** o Felipe jogar no controle e dizer se o congelamento, o tremor e o pulo estão gostosos (o
  script não sente isso). Se aprovar a gravidade 3, levar o valor aos inimigos: o padrão do C++ ainda é 5, e com ele o
  chute aéreo não alcança.

### 23/12/2026: aprovado pelo Felipe
- O Felipe aprovou o peso do golpe e o pulo.
- `GravidadeNoAr` 5 → 3 em `APDSInimigo` e `APDSBonecoDeTreino` (no construtor); o monge lançado continua com 5.
  O teste no Play ganhou essa conferência: 2 falhas antes da mudança, 0 depois, em 20 conferências.
- Fica para as animações do monge: o movimento de raiz dos ataques e o IK dos pés; as poses são provisórias.

FECHADO

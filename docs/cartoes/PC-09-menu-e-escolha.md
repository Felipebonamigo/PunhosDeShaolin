# PC-09: o menu e a escolha do monge

**Objetivo:** o jogo começa como um jogo. Abre no título, o menu leva a "Novo jogo" (com a dificuldade), "Continuar"
(depois de passar da fase 1), "Opções" e "Sair"; na escolha, Long e Shen lado a lado, o jogador escolhe e confirma, e a
fase abre com o monge escolhido. Vencer a fase leva à próxima com vidas, chi, pontos e vida; o progresso fica guardado
quando o jogo fecha.
**O que o Felipe vê:** o executável de teste abrindo no menu e um vídeo de 60 a 90 s: título, menu, dificuldade,
escolha do Shen, o começo da fase com o Shen dando a Tempestade do Bastão, e "Continuar" aparecendo depois de reabrir.
**Teto de tempo:** 5 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 fechado (a fase 1 jogável e empacotada).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo (`Nucleo/PDSProgresso.h`), testado: progresso em texto "chave=valor" que aceita qualquer arquivo (velho,
  truncado, editado à mão) e devolve sempre um progresso válido; fase alcançada (nunca volta para trás), recorde,
  dificuldade, opções (música, efeitos, tremor, tela cheia, qualidade, sangue) e estatísticas. Apagar o progresso
  guarda as opções. Itens do menu ("Continuar" só depois da fase 1). Escolha: o jogador 1 escolhe e confirma; o 2
  entra com o próprio botão, já no outro monge; "Voltar" desfaz um passo de cada vez. Entre fases, cada jogador leva
  vidas, chi, pontos e pelo menos metade da vida.
- `Data/Fases.csv` ganhou a coluna `Mapa` (L_Treino, L_Fase1_Patio, L_Fase2_Floresta, L_Fase3_Poco, L_Fase4_Torre).
- `UPDSInstanciaDoJogo` (já em `Config/DefaultEngine.ini` como `GameInstanceClass`): lê e grava o salvo
  (`Saved/SaveGames/Progresso.sav`, com a cópia `ProgressoReserva.sav`); `GetItensDoMenu`, `NovoJogo(dificuldade)`,
  `Continuar`, `Sair`, `ApagarProgresso`;
  escolha (`MudarMonge`, `ConfirmarMonge`, `EntrarJogador`, `VoltarNaEscolha`, `EscolhaPronta`, `ComecarLuta`,
  `GetMonge`, `GetNomeDoLutador`, `GetTituloDoLutador`, eventos `AoMudarEscolha` e `AoSairDaEscolha`); `AbrirFase`,
  `IrParaMenu`, `IrParaProximaFase`, `ConsumirVitoria`; `GetOpcoes`/`DefinirOpcoes` (aplica tela cheia e qualidade
  só quando mudam, o volume sempre, e grava). Jogadores 0 a 3.
- A escolha ouve cada aparelho por conta própria (o menu não tem um jogador da Unreal para cada controle): de
  `NovoJogo`, `Continuar` ou `EscolherFase` até `ComecarLuta`, a instância lê as teclas antes da interface. Enter,
  espaço, Start ou o botão de confirmar fazem entrar quem está fora e confirmam quem está dentro; Esc, Backspace ou
  o de voltar desfazem; setas, direcional e analógico trocam o monge, cima e baixo o traje; no teclado dividido, o
  jogador 2 usa J, K e WASD. Com o jogador 1 no teclado, quem confirma no controle 0 entra como jogador 2.
- O "Novo jogo" só vale no `ComecarLuta`: voltar da escolha ao menu não apaga a volta salva nem a dificuldade.
  Apagar o progresso guarda as opções e as teclas trocadas.
- Recomeçar pela pausa a fase que acabou de vencer (na espera da próxima) volta ao que se tinha ao entrar nela.
- Sem tela de falas ligada (antes do PC-27), as cenas da fase passam direto, sem parar os monges.
- O controle de jogador põe a entrada em "só jogo" ao abrir a fase (o menu costuma deixar em "só interface").
- `APDSModoDeLuta`: põe em campo o monge escolhido pela tabela `Monges` (long → BP_Long, shen → BP_Shen).
- Diretor da fase: ao concluir, guarda o que cada jogador leva e, depois de `TempoAteAProximaFase` (4 s), abre a
  próxima fase (ou, depois da 4, volta ao menu com a vitória); no fim de jogo guarda o recorde; `IrParaMenu`.
  Quem entra numa fase vindo da anterior começa com o que trouxe (`CarregarEstado` no componente).
- Dificuldade de verdade: a escolhida no menu vale para todos os componentes (dano nos jogadores 0,65× / 1× / 1,4×)
  e a vida dos inimigos da tabela muda (0,7× / 1× / 1,3×). Antes, a vida dos inimigos ignorava a dificuldade.
- O tremor de câmera respeita a opção.

## Regras
- Fundo do menu e da escolha: o pátio do PC-02 à noite, com os dois monges em pedestais (MetaHuman do PC-02 e o Shen),
  câmera lenta passeando. Nada de tela chapada.
- Fontes livres (OFL) com linha em `docs/licencas.csv`. Nada pago.
- Navegação toda pelo controle e pelo teclado (sem depender do mouse): é jogo de sofá.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. `BP_Shen` (filho de `APDSLutador`): MetaHuman monge com bastão, `Lutador` = shen no componente, montagens dos golpes
   (a Tempestade do Bastão é o especial: giro com o bastão, Niagara de vento e poeira). Se não houver tempo para a
   arte do Shen, usar a malha do Long com um bastão e anotar no diário.
3. `BP_ModoDeLuta` (filho de `APDSModoDeLuta`): `Monges` long → BP_Long, shen → BP_Shen; posto como modo de jogo dos
   mapas das fases.
4. `BP_InstanciaDoJogo` (filho de `UPDSInstanciaDoJogo`): `SC_Musica`, `SC_Efeitos` e `SM_Opcoes` ligados;
   trocar `GameInstanceClass` em `Config/DefaultEngine.ini` para ele.
5. Mapa `L_Menu` (vira o `GameDefaultMap` no `DefaultEngine.ini`) com as telas:
   - `WBP_Titulo`: nome do jogo e "aperte qualquer botão";
   - `WBP_Menu`: dos itens de `GetItensDoMenu`, só Novo jogo, Continuar, Opções e Sair (os outros modos entram
     com as telas deles, no PC-48); mostra o recorde; se `ConsumirVitoria`, primeiro a tela de vitória;
   - `WBP_Dificuldade`: Fácil, Normal, Difícil → `NovoJogo`, e logo em seguida a `WBP_Selecao`;
   - `WBP_Selecao`: os dois monges, nome e título (`GetNomeDoLutador`, `GetTituloDoLutador`), quem confirmou,
     "Jogador 2, 3, 4: aperte Start" no lugar de quem está fora; redesenha em `AoMudarEscolha`; em
     `AoSairDaEscolha`, volta ao menu; com `EscolhaPronta`, `ComecarLuta`. A tela não lê teclas (a instância lê e
     avisa); botões de mouse, se houver, chamam as mesmas funções com o jogador 0;
   - `WBP_Opcoes`: barras de música e efeitos, tremor, tela cheia, qualidade, sangue: `GetOpcoes`, mudar o campo
     (Set Members) e `DefinirOpcoes` com a struct inteira; e "Apagar progresso" com confirmação.
6. Na fase: `WBP_FimDeJogo` ganha "Voltar ao menu" (`IrParaMenu` do diretor); `WBP_Luta` mostra "FASE CONCLUÍDA"
   durante os 4 s antes da próxima fase.
7. Conferir jogando:
   - primeira vez: sem "Continuar" (antes, "Apagar progresso" nas Opções, ou apagar `Progresso.sav` e
     `ProgressoReserva.sav` em `Saved/SaveGames` com o jogo fechado); depois de vencer a fase 1 e fechar o jogo,
     "Continuar" aparece e abre a fase 2 (sem L_Fase2_Floresta ainda, conferir pelo log que pediu esse mapa; um mapa
     provisório da fase 2 leva um `BP_DiretorDaFase` com Fase = 2, senão o log avisa e o que se trouxe não vale);
   - na escolha, Esc ou B do jogador 1 sem nada a desfazer volta ao menu, e "Continuar" e a dificuldade de antes
     continuam lá;
   - escolher o Shen põe o Shen na fase; o Long continua padrão sem escolha (mapa aberto direto no editor);
   - Fácil: o Sombra cai mais rápido e bate menos; Difícil: o contrário;
   - desligar o tremor tira o tremor; o volume muda na hora; tela cheia e qualidade valem no executável;
   - entrar na fase 2 vindo da 1 traz os pontos, o chi e as vidas.
8. Empacotar (Development, Win64, com `Data/`) e gravar o vídeo em `docs/img/pc-09/menu-e-escolha.mp4`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 7 passam, jogando, no executável.
- Vídeo, linhas em `docs/licencas.csv` e diário.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- O segundo jogador em campo (a escolha já guarda o monge dele; falta a câmera que segue os dois e o segundo
  controle entrando na fase): cartão próprio.
- O sangue: a opção já existe (`QuerSangue`); os efeitos de sangue vêm com a finalização de verdade.
- Estatísticas na tela, vasos que quebram e soltam item.

## Diário
### 24/12/2026: a tela do menu escrita, sem a Unreal (o PC estava com o Detonauto)
- `UPDSTelaDoMenu` e `UPDSLinhaDoMenu`: uma tela só com título, menu, dificuldade, escolha, opções, apagar e vitória, em vez
  dos cinco WBP do passo 5. O desenho fica no `WBP_Menu` e no `WBP_LinhaDoMenu`, com as peças de `BindWidget`.
- Cima e baixo são a navegação da própria Unreal; esquerda e direita mudam a opção. Entre o último "PRONTO" e a luta há
  0,8 s, para ver e para desistir. Em "Apagar o progresso?", o foco nasce no "Não".
- Textos traduzidos em `Data/en/Textos.csv`.
- Falta: compilar, montar os WBP, o `L_Menu`, o `BP_InstanciaDoJogo` e o `BP_Shen` com o bastão, e testar jogando.

### 25/12/2026, madrugada: o Shen, o palco do menu e os roteiros, ainda sem a Unreal
Nada disto foi compilado nem visto no jogo: sintaxe do C++ conferida arquivo por arquivo, poses olhadas num boneco de cápsulas com
o esqueleto do Manny e os scripts ensaiados contra os cabeçalhos da engine.
- `Tools/montar-pc09.py` monta tudo: bastão, golpes e passos do Shen, efeitos, telas, `L_Menu` e `BP_InstanciaDoJogo`. Roda depois do
  `montar-pc08.py`. Quem rodar de novo o 07 ou o 08 roda este em seguida: eles refazem o `BP_ModoDeLuta` só com o Long e o
  `WBP_FimDeJogo` sem o "Voltar ao menu".
- **Shen:** o corpo ainda é o Manny, com a Túnica da Montanha por cor. Bastão (`SM_Bastao`, 181 cm) feito no Blender; porte, oito golpes,
  defesa, agarrão, finalização, quedas, andar, correr e pular com ele na mão, com as mãos medidas em cima da madeira. O alcance de cada
  golpe na pose bate com o de `Data/Golpes.csv`.
- **Tempestade do Bastão:** três voltas em 0,58 s, com fitas de vento na ponta, poeira e lascas. A cor do Shen é terra clara, porque o
  fogo é do Long.
- **Menu:** os dois monges em pedestais no pátio do PC-02, à noite. No menu a câmera os põe à direita, e as palavras ficam à esquerda; na
  escolha, eles vão para o meio, a luz de quem foi escolhido cresce e quem é confirmado saúda. A escolha pinta cada vaga com a cor do
  jogador.
- **Sons** do menu e do bastão em `Tools/gerar-sons.py`: provisórios, ninguém os ouviu.
- **Teste** em `Tools/testar-pc09-no-play.py`: joga pelo teclado de verdade, na janela do jogo, com o progresso numa pasta à parte
  (`-UserDir=.../Saved/Teste`), para não tocar no de quem joga. Vídeo em `Tools/gravar-pc09.py`, em dois trechos.
- `Config/DefaultEngine.ini`: `RenderFocusRule=Never`, para a Unreal não desenhar o contorno tracejado em volta da linha com foco (a
  pincelada já mostra). Falta trocar `GameInstanceClass` e `GameDefaultMap`, depois de o `BP_InstanciaDoJogo` e o `L_Menu` existirem.
- Sem a fase 2, vencer a fase 1 deve cair no menu, já com o "Continuar": o teste confere.
- Falta: rodar na Unreal, o controle de verdade na mão (o teste só aperta o teclado), a tela cheia no executável e ouvir o volume.

### 25/12/2026, tarde: montado na Unreal, testado jogando
- **Compilado e montado** (`montar-pc07`, `montar-pc08`, trajes, `montar-pc09`, trajes de novo). O Shen já entra vestido (`SK_Shen`,
  191 mil triângulos, 4 níveis de detalhe). `GameInstanceClass`, `GameDefaultMap` e `MapsToCook` trocados: o jogo abre no `L_Menu`.
- **Defeitos do jogo que o teste achou:**
  - o Shen entrava com 100 de vida: nenhum código lia a linha do monge em `Data/Lutadores.csv` (só o inimigo lia a dele). Agora o
    `APDSLutador` lê antes de encher a vida, e são 120;
  - o Shen andava na mesma velocidade do Long. O andar do Long é o afinado no PC-03 (450 cm/s) e fica; o do Shen passa a guardar a
    proporção da tabela (550 para 625): 396 cm/s;
  - a Tempestade do Bastão não levantava vento nenhum: a engine não tem `smoothstep` nas partículas de CPU, e o efeito inteiro deixa de
    ligar sem avisar. A conta foi escrita por extenso (`degrau`, no `montar-pc04.py`), e o `fechar` agora para a montagem se um efeito
    não compilar;
  - o bastão da varrida passava por trás do Shen na hora do acerto. Ela gira para o outro lado: a ponta cruza a frente aos 0,15 s.
- **Luz da escolha:** a de quem foi escolhido estourava o rosto (260 lúmens); ficou em 115, com 48 em quem não foi. O título da escolha
  diminuiu, para caber entre as lanternas. O recorde embaixo do título ganhou o ponto do milhar.
- **O recorde** só é anotado no fim de jogo ou no fim da história: vencer a fase 1 não o anota, e o menu não mostra nada até lá.
- **Qualidade:** a opção só vale no executável, como a tela cheia. No jogo aberto pelo editor ela é guardada, mas nada muda.
- **Pele:** na escolha, a beira de cada sombra do rosto virava uma mancha vermelha. Era a luz que entra na pele no raio inteiro do
  perfil da engine; a Opacidade do `M_Pele` (`Entra`) desceu de 1 para 0,12, e o rosto ficou natural.
- **Som do menu:** o título não tinha som nenhum, nem no botão. Agora se ouvem o vento e os grilos do pátio, o botão do título toca o
  sininho e o Esc, o peixe de madeira. O teste mede a saída do motor.
- **Teste jogado por script, sem falha:** `menu` 27 conferências, `shen` 24, `niveis` 4, `fase` 84 e `volta` 4. Regressão: o pátio (112) e
  o agarrão (26), também sem falha.
- **Vídeo** com som em `docs/img/pc-09/menu-e-escolha.mp4` (47 s, menos que os 60 pedidos: tudo o que o cartão pede coube): título, menu,
  dificuldade, escolha do Shen, duas ondas com ele e o jogo reaberto já no "Continuar".
- **No executável** (`Saved/Pacote`, 1,7 GB, 6 min para fazer), por teclas mandadas à janela: abre no título em 4 s, Opções, Novo jogo,
  escolha do Shen, luta, pausa e volta; e, reaberto com o progresso, o "Continuar" vem aceso. A qualidade troca de verdade (Média e Alta,
  lidas no log) e a tela cheia também (2560 x 1440 sem borda, ou janela de 1280 x 720). Nenhum erro no log.
- **Achado nos quadros do executável:** no primeiro terço de segundo da fase aparecia "Text Block" no canto: o contador do combo nascia
  como se um combo tivesse acabado de acabar. Corrigido no `PDSPainelDoJogador.h`, com conferência no teste. O executável é de antes disso.
- Falta: o controle de verdade na mão (o teste só aperta o teclado) e o volume no ouvido de alguém.
- **Diversão e visual:** o jogo ganhou porta de entrada, com os dois monges de corpo inteiro no pátio; e o Shen joga diferente do Long:
  alcança mais longe, anda mais devagar e limpa a volta com o bastão.

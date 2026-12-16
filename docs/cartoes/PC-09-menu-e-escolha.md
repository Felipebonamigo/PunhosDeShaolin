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
(o PC escreve aqui)

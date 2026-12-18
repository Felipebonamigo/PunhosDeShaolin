# PC-72: pronto para console (o que dá para fazer sem o cadastro)

**Objetivo:** o Felipe decidiu (09/12/2026) lançar em PC e consoles. Sem o cadastro nas plataformas ainda não há
kit nem código de console da Unreal; este cartão confere, no PC, o que já muda para os consoles (ver
`docs/consoles.md`):
- o progresso vai no salvo da plataforma (`SaveDataToSlot`), e o `Saved/Progresso.txt` antigo é trazido uma vez;
- `Data/*.csv` vai dentro do pacote (`RuntimeDependencies` no `PunhosDeShaolin.Build.cs`);
- o menu do console não tem "Sair" (`ItensDoMenu` com `EPlataforma::Console`);
- as conquistas têm gamerscore e troféu (`docs/consoles/conquistas.md`).
**O que o Felipe vê:** o jogo empacotado para Windows rodando numa pasta sem `Data/` ao lado, com o progresso de
antes aparecendo.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** nada além do projeto compilando.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `EPlataforma` e `ItensDoMenu(Progresso, Plataforma)` em `PDSProgresso.*`; `Pontos`, `ETrofeu`,
  `ConferirConquistasParaConsoles` e `PontosDeTrofeuDoPlayStation` em `PDSConquistas.*`. 4473 conferências.
- Ponte: `UPDSInstanciaDoJogo::Salvar`/`LerTextoSalvo` (salvo `Progresso`, usuário 0), `Sair` só no PC, o menu pela
  plataforma (`PLATFORM_DESKTOP`). `Build.cs`: os CSVs nas `RuntimeDependencies` (UFS).
- Revisão de 18/12/2026, já no código: o salvo termina com a linha `fim=1` e só vale inteiro (`ProgressoInteiro`, com
  teste): o pedaço de uma gravação cortada no meio não passa mais no lugar da reserva.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado; o `Build.cs` mudou).
2. Com um `Progresso.txt` de antes: abrir o jogo, conferir que o progresso veio, jogar um pouco, fechar e conferir
   `Progresso.sav` e `ProgressoReserva.sav` em `Saved/SaveGames`, e o `.txt` renomeado para `Progresso.txt.migrado`.
   No jogo empacotado a pasta `Saved` fica em `%LOCALAPPDATA%\PunhosDeShaolin\Saved`, não ao lado do executável.
3. Empacotar para Windows (Development). Conferir que o pacote **não** tem pasta `Data/` solta e que o jogo lê as
   tabelas (golpes, ondas, falas) de dentro do `.pak`, e que cada CSV de `Data/` está nele (`UnrealPak -List`). Se
   não ler, anotar o caminho que ele tentou (log `Não consegui ler`).
4. Abrir o menu e conferir que "Sair" continua no PC e que o `WBP_Menu` não tem botão "Sair" fixo (monta pelo
   `GetItensDoMenu`). Abrir com `-SimularConsole`: sem "Sair", e o `WBP_Opcoes` sem tela cheia e qualidade (pelo
   `EhPC`; ligar no WBP se ainda não estiver).
5. Anotar aqui o tempo de carga do pacote e o tamanho.

## Regras
- Nada pago. **Nenhum arquivo de SDK ou de código de console neste repositório** (é público).

## Critério de pronto
- Compila; `Tools/testar-nucleo.sh` com 0 falhas.
- Os passos 2 a 4 conferidos.
- Diário.

## Notas da revisão (09/12/2026)
- Salvo vazio ou cortado não apaga mais o progresso: há uma reserva, e o `.txt` antigo é renomeado depois da
  primeira gravação. O dono do salvo é o usuário que abriu o jogo (`GetPrimaryPlatformUser`), não o índice 0.
- Tela cheia e qualidade só no PC; `EhPC` para o WBP; `-SimularConsole` para ver o console no PC.
- CSV novo em `Data/` pede tocar o `Build.cs` antes de empacotar (a lista fica guardada pelo UBT).
- Textos de `docs/consoles.md` que eram hipótese viraram "a medir" ou "a conferir" (Lumen a 60 fps, cadastro com
  CNPJ, IARC fora da PlayStation Store, platina).

## Notas da montagem (revisão de 18/12/2026)
- O progresso de antes está no `Saved/` do projeto (editor); o empacotado lê de
  `%LOCALAPPDATA%\PunhosDeShaolin\Saved`, e o passo 2 feito no editor já renomeia o `.txt` para `.migrado`: para o
  teste no pacote, copiar o `Progresso.txt` antigo para lá antes de abrir.
- Passo 3: procurar no log sem diferenciar maiúsculas ("não consegui ler"); a mensagem mostra `Data/X.csv`, não o
  caminho inteiro.
- Passo 4: com `-SimularConsole` as opções somem, mas a tela cheia e a qualidade gravadas continuam valendo (certo no
  PC). No Standalone pelo binário do editor as opções não se aplicam.
- A conferir no kit: o aviso de ir para o fundo chega na thread do jogo?; troca do usuário principal no console (o
  salvo e as conquistas seguem o primeiro); com 4 jogadores as conquistas vão para a conta de um usuário só.

## Diário
(o PC escreve aqui)

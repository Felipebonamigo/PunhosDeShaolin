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
- Núcleo: `EPlataforma` e `ItensDoMenu(Progresso, Plataforma)` em `PDSProgresso.*`; `Pontos`, `ETrofeu` e
  `ConferirConquistasParaConsoles` em `PDSConquistas.*`. 4472 conferências.
- Ponte: `UPDSInstanciaDoJogo::Salvar`/`LerTextoSalvo` (salvo `Progresso`, usuário 0), `Sair` só no PC, o menu pela
  plataforma (`PLATFORM_DESKTOP`). `Build.cs`: os CSVs nas `RuntimeDependencies` (UFS).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado; o `Build.cs` mudou).
2. Com um `Saved/Progresso.txt` de antes: abrir o jogo, conferir que o progresso veio, jogar um pouco, fechar e
   conferir `Saved/SaveGames/Progresso.sav` (o `.txt` pode ficar; não é mais gravado).
3. Empacotar para Windows (Development). Conferir que o pacote **não** tem pasta `Data/` solta e que o jogo lê as
   tabelas (golpes, ondas, falas) de dentro do `.pak`. Se não ler, anotar o caminho que ele tentou (log
   `Não consegui ler`).
4. Abrir o menu e conferir que "Sair" continua no PC.
5. Anotar aqui o tempo de carga do pacote e o tamanho.

## Regras
- Nada pago. **Nenhum arquivo de SDK ou de código de console neste repositório** (é público).

## Critério de pronto
- Compila; `Tools/testar-nucleo.sh` com 0 falhas.
- Os passos 2 a 4 conferidos.
- Diário.

## Diário
(o PC escreve aqui)

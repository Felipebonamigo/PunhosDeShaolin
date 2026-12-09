# PC-73: conquistas na plataforma e o jogo suspenso

**Objetivo:** as conquistas ganhas no jogo vão para a plataforma (Steam no PC; nos consoles, a mesma interface, depois
do cadastro), e o jogo que o console suspende volta pausado e com o progresso gravado (ver `docs/consoles.md`).
**O que o Felipe vê:** nada novo na tela por enquanto; no log, a conquista indo para a plataforma. Com a Steam ligada
(depois do AppID), o aviso da Steam aparecendo ao ganhar "Primeiro Passo".
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-72 compilado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `NomeDeApiDaConquista` (`primeiroPasso` -> `PRIMEIRO_PASSO`, o mesmo do `docs/steam/conquistas.csv`).
  4512 conferências.
- Ponte: `UPDSInstanciaDoJogo` entra no Online Subsystem (`AutoLogin` se precisar), consulta as conquistas e grava
  as ganhas (`WriteAchievements`, 100%); ao ficar pronta, regrava todas as ganhas. `QuandoForParaOFundo` grava; o
  `APDSModoDeLuta` pausa a luta. Plugins `OnlineSubsystem`, `OnlineSubsystemNull` e `OnlineSubsystemUtils` no
  `.uproject`; `DefaultPlatformService=Null` no `DefaultEngine.ini`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado; o `.uproject` e o `Build.cs`
   mudaram).
2. Jogo empacotado com o Null: abrir, ganhar "Primeiro Passo" e ver que nada quebra. O Null só devolve conquistas
   cadastradas no ini dele; sem elas o log diz "Plataforma Null: sem conquistas cadastradas" e elas ficam só no
   jogo (é o esperado até a Steam).
3. Só depois do AppID da Steam (página e taxa esperam o Felipe): ligar o `OnlineSubsystemSteam` no `.uproject`
   com `"PlatformAllowList": ["Win64"]`, `DefaultPlatformService=Steam`, o `[OnlineSubsystemSteam]` com
   `bEnabled=true` e o `SteamDevAppId`; cadastrar as conquistas do `docs/steam/conquistas.md`; ganhar uma e ver o
   aviso da Steam e a linha "Conquistas na plataforma: PRIMEIRO_PASSO" no log. A Steam não sobe no PIE: fazer em
   Standalone ou no empacotado. O AppID não é segredo, mas só entra aqui quando existir.
4. Suspender: no PC, conferir só que nada quebra (o aviso do fundo é de console e celular). No console, quando
   houver kit: conferir que o aviso chega no fio do jogo e que as duas gravações (salvo e reserva) cabem no tempo
   que o console dá antes de dormir.

## Regras
- Nada pago. Nenhum plugin ou configuração de console neste repositório.

## Critério de pronto
- Compila; `Tools/testar-nucleo.sh` com 0 falhas.
- O passo 2 conferido (o 3 quando houver AppID).
- Diário.

## Notas da revisão (09/12/2026)
- O Null não aceita conquista que não está no ini dele: o passo 2 só confere que nada quebra.
- O subsistema é o do mundo (`Online::GetSubsystem`: cada janela de PIE tem o seu); o usuário fica guardado; a
  gravação tem resposta (falhou, volta para a fila); entrada ou consulta que falham tentam de novo na próxima
  conquista; respostas depois do `Shutdown` não fazem nada.
- A pausa do fundo é de quem ainda tem monge na luta (o jogador 1 pode ter saído, e só o dono despausa).

## Diário
(o PC escreve aqui)

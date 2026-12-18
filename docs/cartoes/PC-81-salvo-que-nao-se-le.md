# PC-81: o salvo que existe e não se deixa ler

**Objetivo:** um salvo que existe e a plataforma não entrega ao abrir (erro de leitura, às vezes passageiro no
console) não é mais tratado como "primeira vez": o jogo tenta 3 vezes e, falhando, roda com o padrão **sem gravar
por cima** nesta vez, com um aviso no menu. Um salvo que vem estragado (o principal e a reserva cortados) ganha uma
cópia antes de o jogo começar do padrão, com outro aviso.
**O que o Felipe vê:** jogando normal, nada. Com o salvo estragado à mão (passo 3), o aviso no menu e o progresso
do início; a cópia fica guardada.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-72 (o salvo da plataforma) e PC-75 (a gravação em segundo plano).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSGravacao.*`: `AvaliarLeitura` (novo, lido, estragado, falhou), `LerDeNovo` e
  `PodeGravarPorCima`. 4945 conferências.
- Ponte: `LerTextoSalvo` diz o que deu, tenta 3 vezes (0,2 s entre elas) quando a plataforma não entrega, e guarda
  a cópia do estragado em `Progresso_Estragado` (o nome do salvo mais `_Estragado`). `Salvar` e
  `SalvarNaHora` não gravam depois de uma leitura que falhou. `SalvoNaoFoiLido()` e `SalvoEstavaEstragado()` para o
  menu. O arquivo de texto antigo do PC só é lido quando não há salvo nenhum.
- Revisão de 18/12/2026, já no código: a cópia guarda o primeiro arquivo que veio com bytes (o principal, senão a
  reserva) e não apaga a de um estrago anterior (`Progresso_Estragado2` e assim por diante, até 9); se a cópia não
  grava, é como "não foi lido" (nada se grava por cima); `AvisoDeEstragadoVisto()` para o aviso sair uma vez só.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_MenuPrincipal`: com `SalvoNaoFoiLido()`, uma faixa fixa "Não foi possível ler o progresso salvo. Nada será
   gravado até o jogo ser aberto de novo."; com `SalvoEstavaEstragado()`, um aviso de uma vez "O progresso salvo
   estava danificado e o jogo começou do início." (rascunhos de texto; o Felipe aprova).
3. No PC, com uma cópia do salvo guardada fora da pasta: trocar o conteúdo dos dois arquivos de
   `Saved/SaveGames` (`Progresso.sav` e `ProgressoReserva.sav`) por um texto sem a última linha `fim=1` (por exemplo
   "xxx"), abrir: o aviso de estragado aparece, o jogo começa do padrão e `Progresso_Estragado.sav` existe. O menu
   chama `AvisoDeEstragadoVisto()` ao mostrar o aviso: voltar ao menu não o mostra de novo. Devolver a cópia no fim.
4. O caso "não foi lido": tentar provocar no PC negando a leitura dos dois `.sav` (por exemplo
   `icacls Progresso.sav /deny %USERNAME%:R`, e devolver depois). Se der, aparece a faixa e a data dos arquivos não
   muda (nada gravado por cima). Se não der, fica para o kit do console (anotar no `docs/consoles.md`).

## Regras
- Nunca apagar um salvo do jogador; a cópia do estragado não é apagada pelo jogo.
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- O passo 3 dá o esperado; capturas dos dois avisos em `docs/img/pc-81/`.

## Notas da montagem (revisão de 18/12/2026)
- No jogo empacotado os arquivos ficam em `%LOCALAPPDATA%\PunhosDeShaolin\Saved\SaveGames`.
- Um `.sav` de teste gravado antes da linha `fim=1` conta como estragado (aparece o aviso na primeira abertura).
- A conferir no kit: a cópia do estragado é gravada no `Init` (cota de salvos, usuário já pronto).

## Diário

# PC-75: gravar sem travar e o aviso de "salvando"

**Objetivo:** o progresso grava numa thread de trabalho, sem travar a imagem, e um aviso pequeno no canto mostra
que o jogo está salvando (as plataformas costumam pedir; ver `docs/consoles.md`). Se gravar falhar 3 vezes seguidas,
o aviso vira "Não foi possível salvar o progresso".
**O que o Felipe vê:** o ícone de salvando no canto ao fim de uma fase, ao comprar uma melhoria e ao mudar as opções;
nenhum tranco na imagem nessa hora.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-72 e PC-74 compilados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSGravacao.*`: a fila (uma gravação de cada vez, só o texto mais novo esperando), nova tentativa
  depois de um respiro (0,5 s, 1 s) até 3 falhas seguidas, a gravação na hora que fecha a fila antes, e o aviso com
  no mínimo 1,5 s, que dá lugar ao de erro. 4809 conferências.
- Ponte: `Salvar()` grava as duas cópias (`Progresso` e `ProgressoReserva`) pelo `ISaveGameSystem::SaveGameAsync`
  da plataforma (o mesmo caminho do `AsyncSaveGameToSlot`: no PC, uma tarefa de trabalho; nos consoles, a API
  nativa), uma depois da outra, e a resposta volta à thread do jogo; o log mostra quanto tempo levou. Um relógio
  (`FTSTicker`, a cada 0,1 s) puxa a nova tentativa. `SalvarNaHora` (jogo indo para o fundo e fechando) fecha a
  fila, espera a em curso por até 1 s atendendo as tarefas da thread do jogo (`ProcessThreadUntilIdle`) e grava na
  hora; se ela não terminou, não grava por cima. `MostrandoAvisoDeSalvando()` e `MostrandoErroAoSalvar()` para o
  HUD (os dois nunca juntos).
- Revisão de 18/12/2026, já no código: o `SalvarNaHora` atende também o relógio central (`FTSTicker`), por onde volta
  a resposta do `SaveGameAsync` no PC; a gravação que não responde em 10 s é dada como falha (o aviso não fica para
  sempre na tela).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_AvisoDeSalvar`: ícone pequeno (um pergaminho ou o símbolo do jogo girando devagar) no canto de baixo à
   direita, por cima de tudo, nas telas de menu e na luta; visível quando `MostrandoAvisoDeSalvando()`. Com
   `MostrandoErroAoSalvar()`, o texto "Não foi possível salvar o progresso." no mesmo canto. Texto em rascunho, a
   aprovar pelo Felipe.
3. Conferir:
   - terminar uma fase: o ícone aparece e some depois de 1,5 s, sem tranco (olhar `stat unit` na hora);
   - comprar três melhorias seguidas bem rápido: o ícone não pisca, e o progresso gravado tem as três (fechar e abrir);
   - fechar o jogo pela janela logo depois de comprar uma melhoria: ao abrir, ela está lá;
   - com os arquivos `Progresso.sav` e `ProgressoReserva.sav` marcados só de leitura (na pasta não adianta, no
     Windows): em uns 2 s, o aviso de erro, e o log com "Não consegui gravar"; tirar a marca e mudar uma opção:
     grava de novo e o erro some;
   - ir para o fundo (minimizar no PC não dispara; no console, o botão de início) logo depois de comprar: sem trava
     nem aviso de "ProcessThreadUntilIdle" recursivo no log. Se houver, anotar e trocar a espera por só não gravar
     por cima.
4. Captura do ícone na tela de resultado em `docs/img/pc-75/`.

## Regras
- Ícone nosso, com linha em `docs/licencas.csv`. Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam.
- Diário: quanto tempo a gravação leva no PC (o log mostra), e se o aviso de 1,5 s parece certo.

## Notas da revisão (09/12/2026)
- Trocada a thread de trabalho com `SaveDataToSlot` pelo `SaveGameAsync` da plataforma: é o caminho que os consoles
  implementam, e o usuário é resolvido na thread do jogo.
- No fechamento nada novo começa (a fila fica fechada); a na hora não grava por cima de uma em curso.
- A nova tentativa espera um respiro; uma boa depois do erro apaga o erro; o aviso de erro toma o lugar do outro.

## Notas da montagem (revisão de 18/12/2026)
- Criar o `WBP_AvisoDeSalvar` em cada mapa (ou no HUD comum). O mínimo de 1,5 s na tela pode se gastar durante o
  carregamento: conferir que se vê o ícone.
- Conferir que o `OnAsyncComplete` da 5.8 responde pelo `FTSTicker` (se não, anotar por onde).

## Diário

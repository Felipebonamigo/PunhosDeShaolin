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
  até 3 falhas seguidas, a gravação na hora que não deixa a velha por cima, e o aviso com no mínimo 1,5 s.
  4779 conferências.
- Ponte: `Salvar()` grava as duas cópias (`Progresso` e `ProgressoReserva`) numa thread de trabalho, com o
  `SaveDataToSlot` (como o `AsyncSaveGameToSlot` da própria Unreal faz), e volta à thread do jogo para a próxima.
  `SalvarNaHora()` (jogo indo para o fundo e fechando) espera a de segundo plano por até 2 s e grava na hora.
  `MostrandoAvisoDeSalvando()` e `MostrandoErroAoSalvar()` para o HUD.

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
   - com a pasta `Saved/SaveGames` só de leitura: depois de alguns segundos, o aviso de erro, e o log com
     "Não consegui gravar"; devolver a escrita e mudar uma opção: grava de novo.
4. Captura do ícone na tela de resultado em `docs/img/pc-75/`.

## Regras
- Ícone nosso, com linha em `docs/licencas.csv`. Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam.
- Diário: quanto tempo a gravação leva no PC (o log mostra), e se o aviso de 1,5 s parece certo.

## Diário

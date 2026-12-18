# PC-80: o texto maior no portátil (Switch 2)

**Objetivo:** quem joga pela primeira vez no Switch 2 (tela pequena, na mão) começa com o texto maior (1,3 em vez
de 1). Depois a escolha é do jogador e fica no salvo. Nas outras plataformas nada muda.
**O que o Felipe vê:** no PC, nada. Com `-Perfil=portatil` e sem salvo, as dicas, as legendas e os menus já abrem
maiores, e a opção de tamanho do texto mostra o valor maior.
**Teto de tempo:** 30 min. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-78 e PC-30 fechados (no PC-30, a fonte das legendas, das dicas e dos menus passa a multiplicar
por `GetTamanhoDoTexto`; sem isso o texto não muda na tela).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDesempenho.*`: `OpcoesPadraoDoPerfil` (no portátil, `TamanhoDoTexto` 1,3; o resto igual) e
  `ProgressoAoAbrir` (sem salvo, o padrão com as opções do perfil; com salvo, o que ele diz). 4932 conferências.
- Ponte: `UPDSInstanciaDoJogo::PerfilDeDesempenho()` escolhe o perfil uma vez (e o põe no log); o `Init` lê o
  progresso com `ProgressoAoAbrir`; `LimitesDeEfeitos()` usa o mesmo perfil. `GetOpcoesPadrao()` dá as opções
  padrão da plataforma, para um "Restaurar padrão" no `WBP_Opcoes` (se houver: usar esta, não um `FPDSOpcoes`
  montado no Blueprint, que perde o 1,3).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Tirar o salvo de lado, sem apagar: renomear `Saved/SaveGames` e, se existir, `Saved/Progresso.txt` (o salvo
   antigo, que o jogo ainda lê no PC; o `.txt.migrado` não atrapalha). No editor é a `Saved` do projeto; no jogo
   empacotado, `%LOCALAPPDATA%\PunhosDeShaolin\Saved`. Abrir com `-Perfil=portatil`: o texto abre maior; nas opções,
   o tamanho mostra 1,3. Mudar para 1, fechar e abrir de novo, de novo com `-Perfil=portatil`: fica 1.
3. Apagar a `Saved/SaveGames` criada no passo 2 (é de teste) e abrir sem `-Perfil=portatil`: o texto abre em 1. No
   fim, apagar a de teste outra vez e devolver os nomes originais do passo 2.
4. Captura da tela de carregamento com uma dica, no portátil e no completo, em `docs/img/pc-80/`.

## Regras
- Só o padrão muda; nenhum valor do jogador é trocado depois do primeiro salvo.
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- Os passos 2 e 3 dão o esperado, com as capturas do passo 4.

## Notas da revisão (10/12/2026)
- Depende do PC-30 fechado; os passos 2 e 3 agora tiram o salvo de teste entre um e outro e contam o
  `Progresso.txt` antigo.
- `GetOpcoesPadrao()` para um "Restaurar padrão". Fica para outro cartão: um salvo que existe mas não se deixa ler
  (erro passageiro do console) hoje vale como primeira vez, e o primeiro `Salvar` grava o padrão por cima.

## Notas da montagem (revisão de 18/12/2026)
- A tela de carregamento não aparece no editor: a captura do passo 4 é no jogo empacotado ou com `-game`. O WBP da
  tela de carregamento (PC-55) multiplica a fonte por `GetTamanhoDoTexto`, senão a captura sai igual.
- O perfil fica fixo até fechar o editor: o passo 3 pede reiniciar. Conferir que o controle do tamanho do texto
  (PC-30) mostra 1,3 sem encaixar em outro passo.
- O Switch 2 na TV também abre em 1,3 (o perfil não distingue): o Felipe decide.

## Diário

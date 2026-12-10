# PC-80: o texto maior no portátil (Switch 2)

**Objetivo:** quem joga pela primeira vez no Switch 2 (tela pequena, na mão) começa com o texto maior (1,3 em vez
de 1). Depois a escolha é do jogador e fica no salvo. Nas outras plataformas nada muda.
**O que o Felipe vê:** no PC, nada. Com `-Perfil=portatil` e sem salvo, as dicas, as legendas e os menus já abrem
maiores, e a opção de tamanho do texto mostra o valor maior.
**Teto de tempo:** 30 min. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-78 (o perfil portátil) e a opção de tamanho do texto já ligada às telas.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDesempenho.*`: `OpcoesPadraoDoPerfil` (no portátil, `TamanhoDoTexto` 1,3; o resto igual) e
  `ProgressoAoAbrir` (sem salvo, o padrão com as opções do perfil; com salvo, o que ele diz). 4932 conferências.
- Ponte: `UPDSInstanciaDoJogo::PerfilDeDesempenho()` escolhe o perfil uma vez (e o põe no log); o `Init` lê o
  progresso com `ProgressoAoAbrir`; `LimitesDeEfeitos()` usa o mesmo perfil.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Tirar o salvo do PC de lado (renomear a pasta `Saved/SaveGames`, sem apagar) e abrir com `-Perfil=portatil`: o
   texto abre maior; nas opções, o tamanho mostra 1,3. Mudar para 1, fechar e abrir de novo: fica 1.
3. Abrir sem `-Perfil=portatil` e sem salvo: o texto abre em 1. Devolver o salvo do PC ao lugar.
4. Captura da tela de carregamento com uma dica, no portátil e no completo, em `docs/img/pc-80/`.

## Regras
- Só o padrão muda; nenhum valor do jogador é trocado depois do primeiro salvo.
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- Os passos 2 e 3 dão o esperado, com as capturas do passo 4.

## Diário

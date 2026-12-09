# PC-46: lista de golpes

**Objetivo:** na pausa, cada jogador vê o que o seu monge sabe fazer e com que botões: os básicos, o agarrão, os
três poderes (os trancados com o cadeado e o capítulo), as quatro finalizações e o que se faz junto.
**O que o Felipe vê:** vídeo de 30 s: na fase 2, pausa, "Lista de golpes"; a do Long com o Dragão Ascendente
trancado ("capítulo 3"); trocar o soco de botão (PC-35) e ver o ícone mudar na lista.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-26 (pausa) e PC-35 (trocar os botões) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSListaDeGolpes.*`: lê `Data/ListaDeGolpes.csv` (básicos, agarrão e juntos, escritos à mão) e
  junta os poderes (`Poderes.csv`, com o nome da tabela de golpes e o custo de chi) e as finalizações
  (`Finalizacoes.csv`, com a descrição de lá). O comando vem em passos e peças: `agarrar chute`, `frente+especial`.
  Peças: `soco`, `chute`, `especial`, `defender`, `pular`, `agarrar`, `furia`, `frente`, `tras`, `direcao`, `mira`,
  `segurar`, `correr`. Na sala de treino (fase 0) tudo vem liberado, como no jogo. 3599 conferências.
- `UPDSComponenteCombate::GetListaDeGolpes()`: a lista do monge, cada item com grupo, nome, passos, descrição,
  `bLiberado` e `Capitulo`. Não é Pure: lê a tabela do disco; chamar ao abrir a tela e guardar.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_ListaDeGolpes`, aberta pelo item novo da pausa: abas ou cabeçalhos por grupo (Básicos, Agarrão, Poderes,
   Finalizações, Juntos). Cada linha: nome, os passos (ícones separados por uma seta; peças do mesmo passo com "+"),
   e a descrição em letra menor. Trancado: cinza, com cadeado e "capítulo N".
3. Ícones: as peças de botão seguem `GetTecla` do perfil de quem pausou (PC-35); `frente`, `tras` e `direcao` são o
   analógico esquerdo com a seta; `mira` é o analógico direito; `segurar` é o ícone do botão com um anel.
4. Com vários monges, quem pausou vê a do seu monge; o direcional para os lados troca para a dos outros.
5. Conferir: a lista do Shen não mostra nada do Long; na fase 1 dois poderes trancados, na 3 nenhum; um erro de
   propósito na `ListaDeGolpes.csv` (peça "voadora") aparece no log e a linha some, sem derrubar a tela.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-46/lista-de-golpes.mp4`.

## Regras
- Nada pago. Os textos da `ListaDeGolpes.csv` são **rascunho**: o Felipe aprova antes de sair.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

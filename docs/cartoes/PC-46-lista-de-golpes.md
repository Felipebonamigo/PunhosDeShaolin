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
- Revisão de 16/12/2026, já no código: a lista esconde o golpe direcional de quem não tem o analógico direito (o
  teclado inteiro e o dividido, por ora: `TemGolpeDirecional(Jogador)` na instância). O texto e os botões saem do
  aparelho do jogador dono do monge (com as trocas dele), não de quem pausou: a lista do Shen do jogador 2 mostra os
  botões do jogador 2. Textos corrigidos na `ListaDeGolpes.csv`: o chute é uma linha por monge (o do Long derruba e
  empurra; a varrida do Shen pega os dois lados) e o golpe aéreo derruba quem está no chão e crava quem está no alto.
  18 linhas, 5507 conferências.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_ListaDeGolpes`, aberta pelo item novo da pausa: abas ou cabeçalhos por grupo (Básicos, Agarrão, Poderes,
   Finalizações, Juntos). Cada linha: nome, os passos (ícones separados por uma seta; peças do mesmo passo com "+"),
   e a descrição em letra menor. Trancado: cinza, com cadeado e "capítulo N".
3. Ícones: o mais simples é pôr o `ComandoNoAparelho` num `URichTextBlock` com `DT_DesenhosDeBotao` (já sai no
   aparelho do dono do monge, com as trocas do PC-35). Montando peça a peça, usar o perfil e a família do dono do
   monge (não de quem pausou) e um switch de FName para os 7 botões (não há função que converta a peça); `frente`,
   `tras` e `direcao` são o analógico esquerdo com a seta; `mira` é o analógico direito; `segurar` é o ícone do botão
   com um anel; `correr` é o analógico até o fim. Chamar `GetListaDeGolpes` de novo em `AoMudarTeclas` e em
   `AoMudarFamiliaDeBotoes` (sem isso, o ícone não muda depois da troca do vídeo).
4. Com vários monges, quem pausou (`GetDonoDaPausa`) vê a do seu monge; o direcional para os lados troca para a dos
   outros, cada uma com os botões do dono dela.
5. Conferir com um salvo novo (os poderes liberam pela maior fase entre a jogada e a alcançada: um salvo que já
   passou da 3 mostra tudo liberado, inclusive no vídeo): a lista do Shen não mostra nada do Long; na fase 1 dois
   poderes trancados, na 3 nenhum; no teclado não aparece o golpe direcional; um erro de propósito na
   `ListaDeGolpes.csv` (peça "voadora") aparece no log e a linha some, sem derrubar a tela. A sala de treino precisa
   do diretor com `Fase=0` (o padrão é 1), senão tranca poderes ali.
   `ListaDeGolpes.csv` é CSV novo: tocar o `PunhosDeShaolin.Build.cs` antes de empacotar.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-46/lista-de-golpes.mp4`.

## Regras
- Nada pago. Os textos da `ListaDeGolpes.csv` são **rascunho**: o Felipe aprova antes de sair.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

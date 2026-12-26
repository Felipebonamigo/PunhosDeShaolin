# PC-53: anúncios, clarões e tremores

**Objetivo:** o que o protótipo mostrava na tela e o 3D ainda não: o texto que salta do golpe ("LANÇOU!",
"VARRIDA", "VOO DO DRAGÃO"), o nome do especial, "COMBO ×5/×10...", "ARREMESSO!", "FINALIZAÇÃO", "FINALIZE!" em cima
do inimigo tonto, "INVOCAÇÃO", "CHEFE DERROTADO" e "CAMINHO LIVRE"; o clarão da tela (branco no golpe forte e na
fase concluída, preto na finalização, vermelho na morte por finalização); o tremor na chegada e na queda do chefe e
no arremessado batendo no chão; e o aviso do especial sem chi. Achados na varredura do protótipo contra o 3D.
**O que o Felipe vê:** vídeo de 40 s na fase 1 com o Long: um combo de 10 com o "LANÇOU!" e o "COMBO ×10", um
arremesso, um inimigo tonto com o "FINALIZE!" e a finalização com o clarão preto e depois o vermelho; o especial
apertado sem chi (o som de negado). E 10 s da chegada de um chefe (o tremor).
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-07 (HUD) e PC-12 (finalizações) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSAnuncios.*`: os textos fixos, o marco do combo (a cada 5, mesmo pulando de 9 para 11 no giro),
  as cores e durações dos clarões e a opacidade (como no protótipo: começa na duração e cai a zero, no máximo 0,85,
  vezes a intensidade da opção "clarões"), os tremores dos eventos. 3933 conferências.
- `UPDSSubsistemaLuta`: `AoAnunciar(Texto, Tipo, Sobre, Onde)` (Sobre nulo: no meio da tela), `AoClarear(Cor,
  Duracao)` e `GetOpacidadeDoClarao(Duracao, Tempo)`. Quem chama já está ligado: o acerto, o especial, o combo, o
  arremesso, a finalização, o tonto, a invocação, o chefe, o caminho livre e a fase concluída.
- `UPDSComponenteCombate`: `AoEspecialNegado` e o `SomDoNegado`.
- 25/12/2026 (PC-12): o anúncio do tipo `Finalizacao` traz o nome do golpe ("GARRAS DO TIGRE") e a `WBP_Luta` já o desenha grande,
  embaixo, no meio. O `WBP_Anuncios` pula esse tipo, para não escrever duas vezes.
- Revisão de 17/12/2026, já no código: com a opção "clarões" desligada, o clarão da tela inteira não aparece
  (`GetIntensidadeDoClaraoDeTela` = 0: a tela piscando é o que a opção evita, por fotossensibilidade); os efeitos
  (Niagara, luz do golpe) continuam a 0,35 com `GetIntensidadeDosClaroes`. O acerto forte clareia no máximo uma vez a
  cada 0,35 s em tempo real (`IntervaloDoAcertoForte`): a quatro, a tela piscava sem parar. O texto do golpe
  ("LANÇOU!") não sai em quem defendeu, e sai uma vez por golpe (o giro que pega três escrevia três). 5545
  conferências.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Anuncios` no HUD: no `AoAnunciar`, um texto que nasce em cima do ator (projetar a posição na tela a cada
   quadro), sobe um pouco e some em 0,8 s; uma cor por tipo (golpe amarelo, combo laranja, especial azul,
   finalização vermelha, chefe dourado). "CAMINHO LIVRE" no meio da tela, maior. Até 6 textos ao mesmo tempo; o mais
   velho sai.
3. No mesmo widget, uma imagem cobrindo a tela: no `AoClarear`, guarda a cor e a hora e, a cada quadro, a opacidade
   de `GetOpacidadeDoClarao`.
4. `SomDoNegado` no `BP_Long` e no `BP_Shen` (um som curto e seco, gratuito, com linha em `docs/licencas.csv`).
5. Conferir: com "clarões" desligado nas Opções, a tela inteira não clareia (os efeitos ficam fracos); com 4
   jogadores, os textos não tapam o meio da tela.
   Montagem: o texto checa `IsValid` do Sobre a cada quadro (o ator pode sumir) e sobe a partir da altura da
   cabeça; a animação corre em tempo real (a câmera lenta não segura os textos); um clarão novo só troca o que está
   na tela se for mais forte; o widget é criado uma vez, no `WBP_Luta` do jogador 1. O "CAMINHO LIVRE" é o mesmo do
   PC-08 (um só desenho). O combo na cor do dono. A fonte com ×, Ç e Ã. Tremor de Blueprint pelo `TremerCamera`.
   O "FINALIZE!" fica como o Felipe decidir (ligado ou não).
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-53/anuncios.mp4`.

## Regras
- Nada pago. Fonte e som gratuitos, com licença anotada.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
- 26/12/2026: o anúncio `Estilo` ("+500 ESTILO") já é desenhado pela WBP_Luta desde o PC-16 (`Estilo1` a `Estilo4`): não desenhar de novo aqui.

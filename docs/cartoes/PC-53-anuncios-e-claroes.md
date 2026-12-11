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

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Anuncios` no HUD: no `AoAnunciar`, um texto que nasce em cima do ator (projetar a posição na tela a cada
   quadro), sobe um pouco e some em 0,8 s; uma cor por tipo (golpe amarelo, combo laranja, especial azul,
   finalização vermelha, chefe dourado). "CAMINHO LIVRE" no meio da tela, maior. Até 6 textos ao mesmo tempo; o mais
   velho sai.
3. No mesmo widget, uma imagem cobrindo a tela: no `AoClarear`, guarda a cor e a hora e, a cada quadro, a opacidade
   de `GetOpacidadeDoClarao`.
4. `SomDoNegado` no `BP_Long` e no `BP_Shen` (um som curto e seco, gratuito, com linha em `docs/licencas.csv`).
5. Conferir: com "clarões" desligado nas Opções, o clarão fica bem mais fraco; com 4 jogadores, os textos não tapam
   o meio da tela.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-53/anuncios.mp4`.

## Regras
- Nada pago. Fonte e som gratuitos, com licença anotada.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

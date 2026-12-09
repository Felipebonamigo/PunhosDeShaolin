# PC-74: o desenho dos botões de cada aparelho

**Objetivo:** as dicas, a tela de carregamento e as opções mostram o botão do aparelho que o jogador tem na mão:
tecla no teclado, A/B/X/Y no controle do Xbox, cruz/círculo/quadrado/triângulo no do PlayStation, e o da Nintendo.
No console, sempre o do console (as plataformas exigem; ver `docs/consoles.md`).
**O que o Felipe vê:** a dica "{mover} anda. {soco} soca..." com os desenhos dos botões; trocando do teclado para o
controle no meio da fase, a dica seguinte já vem com o desenho do controle.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-25 (a faixa das dicas) e PC-73 compilados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDesenhosDeBotao.*`: a família de botões (a do console manda; no PC, a do último aparelho), a
  posição de cada tecla do controle (`Baixo`, `OmbroDireito`, `AnalogicoEsquerdo`... 18 posições), o nome escrito
  ("Cruz", "RB", "Espaço") e a troca das marcas em texto rico. 4742 conferências; as tabelas `Dicas.csv` e
  `Carregamento.csv` só usam marcas conhecidas.
- Ponte: `UPDSInstanciaDoJogo::TrocarMarcasDeBotao(Texto, Jogador)` devolve `<img id="Xbox_Baixo"/>` (desenho) ou
  `<tecla>Z</>` (teclado); `TrocarMarcasPorNomes` devolve só os nomes; `GetFamiliaDeBotoes(Jogador)`; o evento
  `AoMudarFamiliaDeBotoes(Jogador, Familia)`. A família no PC sai do `UInputDeviceSubsystem` (o último aparelho do
  usuário de cada jogador). O lutador anota as teclas de andar, do golpe direcional e de provocar dos mapas.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `DT_DesenhosDeBotao` (linhas do tipo `FRichImageRow`): uma linha `<Família>_<Posição>` para cada família de
   controle (`Xbox`, `PlayStation`, `Nintendo`) e cada uma das 18 posições de `PosicoesComDesenho()` (54 linhas).
   Desenhos: os kits oficiais de cada plataforma só depois do cadastro (licença do kit); até lá, desenhos nossos,
   simples (círculo com a letra, a forma), sem copiar arte de ninguém. Uma linha em `docs/licencas.csv` para o
   conjunto.
3. `WBP_Dica` e `WBP_Carregamento`: trocar o texto por um `URichTextBlock` com o decorador de imagem apontando para
   `DT_DesenhosDeBotao` e um estilo `tecla` (letra branca numa tecla escura arredondada) na tabela de estilos. O texto
   passa por `TrocarMarcasDeBotao` antes de ir para a tela; ao receber `AoMudarFamiliaDeBotoes` do jogador 0, refazer
   o texto da dica que está na tela.
4. Conferir que o `UInputDeviceSubsystem` acompanha o último aparelho (se `GetMostRecentlyUsedHardwareDevice` vier
   sempre `Unspecified`, ver a configuração de aparelhos em Project Settings > Input e anotar no diário o que foi
   preciso ligar). Anotar no diário o `HardwareDeviceIdentifier` do teclado, de um controle de Xbox e de um DualSense,
   se houver: o núcleo reconhece "DualSense", "DualShock", "Switch", "Nintendo" e trata o resto como Xbox.
5. Conferir jogando, com o progresso apagado:
   - a primeira dica com o teclado mostra as teclas (W A S D, J...);
   - apertar um botão do controle e esperar a próxima dica: desenho do controle;
   - com o `-SimularConsole` ainda vale o aparelho (a família só é imposta pelo nome da plataforma do console);
   - trocar o soco nas opções: a dica seguinte já mostra a tecla nova;
   - teclado dividido: a dica do jogador 1 mostra as setas.
6. Captura (1920×1080) de uma dica com teclado e com controle em `docs/img/pc-74/`.

## Regras
- **Originalidade e marcas:** nada de desenho tirado de outro jogo. Os desenhos oficiais das plataformas só com o kit
  e a licença delas (depois do cadastro); no repositório público, nenhum desenho de plataforma.
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando; nenhuma chave `{...}` aparece na tela.
- Diário: os identificadores dos aparelhos e se o desenho troca rápido o bastante.

## Diário

# PC-74: o desenho dos botões de cada aparelho

**Objetivo:** as dicas e a tela de carregamento mostram o botão do aparelho que o jogador tem na mão:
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
  `AoMudarFamiliaDeBotoes(Jogador, Familia)` (também quando a distribuição dos controles muda). A família no PC sai
  da distribuição dos controles (só teclado, só controle, os dois) e do `UInputDeviceSubsystem` (o último aparelho do
  usuário da plataforma do controle do jogador; o teclado é do usuário 0). O lutador anota as teclas de andar, do golpe direcional e de provocar dos mapas.
- Revisão de 18/12/2026, já no código: a dica do golpe direcional (gatilho `cercado`) não sai para quem não tem o
  botão (o WASD do teclado dividido): antes saía "[direcional]".

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `DT_DesenhosDeBotao` (linhas do tipo `FRichImageRow`): uma linha `<Família>_<Posição>` para cada família de
   controle (`Xbox`, `PlayStation`, `Nintendo`) e cada uma das 18 posições de `PosicoesComDesenho()` (54 linhas).
   Desenhos: os kits oficiais de cada plataforma só depois do cadastro (licença do kit); até lá, desenhos nossos,
   simples (círculo com a letra, a forma), sem copiar arte de ninguém. Uma linha em `docs/licencas.csv` para o
   conjunto.
3. `WBP_Dica` e `WBP_Carregamento`: trocar o texto por um `URichTextBlock` com o decorador de imagem apontando para
   `DT_DesenhosDeBotao` e um estilo `tecla` (letra branca numa tecla escura arredondada) na tabela de estilos. O texto
   passa por `TrocarMarcasDeBotao` antes de ir para a tela; ao receber `AoMudarFamiliaDeBotoes` do jogador 1 (índice
   0), refazer o texto da dica que está na tela. A fonte do estilo `tecla` precisa ter as setas ↑ ↓ ← →.
4. Conferir que o `UInputDeviceSubsystem` acompanha o último aparelho (se `GetMostRecentlyUsedHardwareDevice` vier
   sempre `Unspecified`, ver a configuração de aparelhos em Project Settings > Input e anotar no diário o que foi
   preciso ligar). Anotar no diário o `HardwareDeviceIdentifier` do teclado, de um controle de Xbox e de um DualSense,
   se houver: o núcleo reconhece "DualSense", "DualShock", "Switch", "Nintendo" e trata o resto como Xbox.
5. Conferir jogando, com o progresso apagado:
   - a primeira dica com o teclado mostra as teclas: as setas sem controle ligado (sozinho, sem controle, o jogador
     fica no perfil Setas), W A S D com um controle ligado;
   - apertar um botão do controle e esperar a próxima dica: desenho do controle;
   - com o `-SimularConsole` ainda vale o aparelho (a família só é imposta pelo nome da plataforma do console);
   - trocar o soco nas opções: a dica seguinte já mostra a tecla nova;
   - teclado dividido: a dica do jogador 1 (índice 0) mostra as setas (o WASD do jogador 2 não tem golpe direcional:
     a dica do direcional não sai para ele);
   - dois jogadores, teclado e um controle ("controles depois do teclado"): apertar o controle do jogador 2 não muda
     as dicas do jogador 1 para o desenho de controle. O núcleo supõe que o controle N da distribuição é o usuário N
     da plataforma: anotar no diário se não for.
6. Captura (1920×1080) de uma dica com teclado e com controle em `docs/img/pc-74/`.

## Regras
- **Originalidade e marcas:** nada de desenho tirado de outro jogo. Os desenhos oficiais das plataformas só com o kit
  e a licença delas (depois do cadastro); no repositório público, nenhum desenho de plataforma.
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando; nenhuma chave `{...}` aparece na tela.
- Diário: os identificadores dos aparelhos e se o desenho troca rápido o bastante.

## Notas da revisão (09/12/2026)
- A família de cada jogador vem da distribuição dos controles, não do usuário do `LocalPlayer` (o "controles depois
  do teclado" só desloca o ControllerId do viewport). Quem só tem controle e ainda não apertou nada vê Xbox.
- A WinGDK (PC pela loja da Microsoft) segue o aparelho, como qualquer PC.
- O texto rico sai com `&`, `<`, `>` e `"` escapados; os botões do mouse têm nome escrito.
- A conferir no PC: `GetMostRecentlyUsedHardwareDevice` ser `const` e `HardwareDeviceIdentifier` ser `FName`.

## Notas da montagem (revisão de 18/12/2026)
- O `WBP_Dica` ouve também o `AoMudarTeclas` e refaz a dica pelo jogador dela (−1 vira o jogador 0).
- Perfis com 8 teclas e nomes crus das teclas: conferir que cabem na caixa da dica.
- A Steam (Steam Input) mostra o DualSense como controle de Xbox: anotar no diário. Conferir a "Platform Input Device
  Mapping Policy" (como os aparelhos são distribuídos entre os usuários).
- Desligar e religar um controle no meio da fase: a dica seguinte segue o aparelho certo.

## Diário

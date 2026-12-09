# PC-79: o desenho dos botões na tela de trocar os botões

**Objetivo:** a aba Controles do `WBP_Opcoes` (PC-35) mostra cada botão com o desenho do aparelho do jogador, como
as dicas (PC-74): a coluna do controle no desenho do controle que ele tem na mão, as do teclado em forma de tecla. No
console, só a coluna do controle, com o desenho do console.
**O que o Felipe vê:** nas opções, com um DualSense no PC, o soco aparece como o quadrado; com o controle do Xbox,
como o X. Trocar o soco muda o desenho na hora.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-35 (trocar os botões) e PC-74 (a tabela `DT_DesenhosDeBotao` e o estilo `tecla`).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `FamiliaDoPerfil`, `DesenhoDaTecla`, `DesenhoDoBotao` e `NomeDoBotaoNoAparelho`
  (`Nucleo/PDSDesenhosDeBotao.*`); `PerfisNasOpcoes` (`Nucleo/PDSControles.*`). Também corrigido: o texto antes de
  uma marca agora sai escapado no texto rico (um `<` ou `&` antes de `{soco}` quebrava a linha). 4917 conferências.
- Ponte: `UPDSInstanciaDoJogo::GetPerfisNasOpcoes()`, `GetDesenhoDoBotao(Perfil, Botao, Jogador)` e
  `GetNomeDoBotao(Perfil, Botao, Jogador)`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Opcoes`, aba Controles: as colunas vêm de `GetPerfisNasOpcoes()` (no PC, as quatro; com `-SimularConsole`
   continuam as quatro, porque o teclado ainda vale no PC). Em cada linha, ao lado do `InputKeySelector`, um
   `URichTextBlock` com `GetDesenhoDoBotao`, a mesma tabela de desenhos e a mesma tabela de estilos das dicas; texto
   vazio mostra um traço. O nome acessível da linha usa `GetNomeDoBotao`.
3. Redesenhar a aba quando chegar `AoMudarTeclas` (troca ou "Voltar ao padrão") e `AoMudarFamiliaDeBotoes` (o
   jogador pegou outro aparelho).
4. Conferir no PC: com o controle do Xbox, depois com um DualSense, a coluna do controle muda de desenho; no
   teclado, a coluna do controle mostra o do Xbox; trocar o soco muda o desenho na hora.
5. Captura da aba com cada aparelho em `docs/img/pc-79/`.

## Regras
- Os desenhos são os nossos, até o cadastro nas plataformas (PC-74): nada de desenho oficial neste repositório.
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam e as capturas do passo 5 estão em `docs/img/pc-79/`.

## Diário

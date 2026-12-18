# PC-76: a lista de golpes com o desenho dos botões, e os controles sem teclado no console

**Objetivo:** a lista de golpes da pausa mostra o comando com o desenho dos botões do aparelho do jogador que abriu
(o mesmo das dicas, PC-74). E, fora do PC, a distribuição dos controles não conta com teclado: cada jogador joga
com o controle do usuário da plataforma dele (ver `docs/consoles.md`).
**O que o Felipe vê:** na pausa, "Golpe aéreo: [A], [X]" no controle do Xbox e "[Espaço], [J]" no teclado.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-74 (a tabela de desenhos e o estilo `tecla`).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `ComandoComMarcas` (`Nucleo/PDSListaDeGolpes.*`) troca as peças do comando pelas marcas das dicas
  ("frente+especial" → "{mover} para a frente + {poder}", "segurar+agarrar" → "segure {agarrar}"). Toda linha de
  `ListaDeGolpes.csv`, todo poder e toda finalização viram marcas conhecidas. `DistribuirControlesNoConsole`: o
  jogador i pode jogar se o usuário da plataforma dele tem controle, mesmo com buraco nos ids (o 2 caiu, o 3 segue).
  4868 conferências.
- Ponte: `FPDSGolpeDaLista::ComandoNoAparelho` (texto rico, do jogador dono do monge, pelo `ControllerId` como no
  resto do jogo); `UPDSInstanciaDoJogo::TemTecladoParaJogar()` (só `PLATFORM_DESKTOP`; o `-SimularConsole` não
  simula os controles) e `JogadoresComControle()` (algum aparelho conectado no usuário da plataforma de cada
  jogador, pelo `IPlatformInputDeviceMapper`).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_ListaDeGolpes`: a coluna do comando vira um `URichTextBlock` com o mesmo decorador e estilos do `WBP_Dica`,
   lendo `ComandoNoAparelho` (os `Passos` continuam lá para quem preferir montar à mão). A lista é a do monge do dono
   da pausa (`Pausa.Dono`), para o desenho ser o do aparelho de quem abriu.
3. Conferir:
   - pausa com o teclado: as teclas; pausa com um controle de Xbox (e um DualSense, se houver): os desenhos dele;
   - com dois jogadores, teclado e controle: a lista que o jogador 2 abre mostra o controle dele;
   - a finalização e os poderes trancados mostram o comando também.
4. No PC nada muda nos controles (rodar uma partida a dois no teclado dividido e uma com controle; conferir no log
   que um controle conta 1, e não 0, em `GetControlesConectados`). O caso do console só se confere no kit (depois do
   cadastro): se o mapa de aparelhos põe cada controle no usuário certo, e se um teclado USB ligado no console conta.
   Conhecido: a distribuição só é refeita quando alguém entra ou sai, não quando um controle conecta.
5. Captura da lista com teclado e com controle em `docs/img/pc-76/`.

## Regras
- Nada pago. Nada de desenho de plataforma no repositório.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam; nenhuma chave `{...}` na lista.

## Notas da revisão (09/12/2026)
- No console, quem pode jogar é decidido pelo usuário da plataforma de cada jogador, e não por um número de
  controles (ids com buraco são comuns lá); saiu o `bComTeclado` de `DistribuirControles` e de `JogadoresPossiveis`.
- A lista usa o `ControllerId` do jogador, como o resto do jogo.

## Notas da montagem (revisão de 18/12/2026)
- Passo 2: refazer a lista (`GetListaDeGolpes`) em `AoMudarFamiliaDeBotoes`, quando o jogador do evento for o dono da
  pausa, e em `AoMudarTeclas`: o comando e a linha do golpe direcional mudam com o aparelho.
- Passo 2: `Pausa.Dono` é o `ControllerId`: achar o monge por "Get Player Controller from ID" → Pawn → Combate, não
  por "Get Player Pawn(índice)". Conferir o que a lista mostra se o dono ficou sem monge (pausa por foco).
- Passo 3: no teclado, `{mover} para a frente` mostra as quatro teclas coladas, como nas dicas: conferir na captura. O
  "Ataque em dupla" tem o comando vazio.
- A conferir no kit: se quem abriu o jogo não for o usuário de índice 0, `JogadoresComControle` e `JogadorDoAparelho`
  podem discordar.

## Diário

# PC-76: a lista de golpes com o desenho dos botões, e os controles sem teclado no console

**Objetivo:** a lista de golpes da pausa mostra o comando com o desenho dos botões do aparelho do jogador que abriu
(o mesmo das dicas, PC-74). E, fora do PC, a distribuição dos controles não conta com teclado: cada jogador tem o
seu controle (ver `docs/consoles.md`).
**O que o Felipe vê:** na pausa, "Golpe aéreo: [A], [X]" no controle do Xbox e "[Espaço], [J]" no teclado.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-74 (a tabela de desenhos e o estilo `tecla`).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `ComandoComMarcas` (`Nucleo/PDSListaDeGolpes.*`) troca as peças do comando pelas marcas das dicas
  ("frente+especial" → "{mover} para a frente + {poder}", "segurar+agarrar" → "segure {agarrar}"). Toda linha de
  `ListaDeGolpes.csv`, todo poder e toda finalização viram marcas conhecidas. `DistribuirControles` e
  `JogadoresPossiveis` com `bComTeclado` (falso no console: um controle por jogador, em ordem). 4867 conferências.
- Ponte: `FPDSGolpeDaLista::ComandoNoAparelho` (texto rico, do jogador dono do monge, pela posição do
  `LocalPlayer`); `UPDSInstanciaDoJogo::TemTecladoParaJogar()` (só `PLATFORM_DESKTOP`): fora do PC, todo aparelho
  conectado conta como controle e ninguém recebe o teclado.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_ListaDeGolpes`: a coluna do comando vira um `URichTextBlock` com o mesmo decorador e estilos do `WBP_Dica`,
   lendo `ComandoNoAparelho` (os `Passos` continuam lá para quem preferir montar à mão).
3. Conferir:
   - pausa com o teclado: as teclas; pausa com um controle de Xbox (e um DualSense, se houver): os desenhos dele;
   - com dois jogadores, teclado e controle: a lista que o jogador 2 abre mostra o controle dele;
   - a finalização e os poderes trancados mostram o comando também.
4. No PC nada muda nos controles (rodar uma partida a dois no teclado dividido e uma com controle). O caso do console
   só se confere no kit (depois do cadastro): anotar no `docs/consoles.md` que lá todo aparelho conta como controle.
5. Captura da lista com teclado e com controle em `docs/img/pc-76/`.

## Regras
- Nada pago. Nada de desenho de plataforma no repositório.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 3 passam; nenhuma chave `{...}` na lista.

## Diário

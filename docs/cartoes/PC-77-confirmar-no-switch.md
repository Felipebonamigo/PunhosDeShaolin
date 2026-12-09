# PC-77: confirmar e voltar onde a plataforma manda (Switch 2)

**Objetivo:** nos menus da luta (pausa, foto), confirmar e voltar ficam onde cada plataforma espera. No Xbox, no
PlayStation e no PC, confirmar é o botão de baixo. No Switch 2, confirmar é o A, que fica à direita, e voltar é o B,
embaixo. Os golpes não mudam: o pulo fica embaixo em todo lugar. As marcas `{confirmar}` e `{voltar}` mostram o
botão certo nos textos de ajuda dos menus.
**O que o Felipe vê:** no PC, nada muda. No Switch 2 (só com o kit), o A confirma na pausa.
**Teto de tempo:** 45 min. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-74 compilado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `ConfirmarFicaADireita` e `TeclaDoMenuNaPlataforma` (`Nucleo/PDSControles.*`); as marcas `{confirmar}` e
  `{voltar}` (`Nucleo/PDSDesenhosDeBotao.*`; no teclado, Enter e Esc). 4883 conferências.
- Ponte: `APDSLutador::MapaComTeclas` troca, na cópia do mapa do monge, as teclas de controle das ações de confirmar
  e voltar da pausa (as do `APDSControleDoJogador`) quando `FPlatformInput::GetGamepadAcceptKey()` é o botão da
  direita. A instância anota isso em `TeclasFixas.ConfirmarADireita`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. No PC, com controle: pausar, descer, confirmar com o botão de baixo e voltar com o da direita, como antes.
3. Os textos de ajuda dos menus (`WBP_Pausa`, `WBP_Foto`, a escolha dos monges, o santuário): onde houver
   "confirmar" e "voltar", usar `{confirmar}` e `{voltar}` passando por `TrocarMarcasDeBotao`.
4. Os menus em UMG com navegação da Unreal (foco) já seguem a tecla de confirmar da plataforma: só conferir que nenhum
   deles liga confirmar a `Gamepad_FaceButton_Bottom` à mão. Anotar no diário os que ligarem.
5. Switch 2: só com o kit (depois do cadastro). Anotar no `docs/consoles.md` o que foi conferido.

## Regras
- Nada pago. Nada do kit da Nintendo neste repositório.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- O passo 2 passa; nenhum menu ligado à mão ao botão de baixo (passo 4).

## Diário

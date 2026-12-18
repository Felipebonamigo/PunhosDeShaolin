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
  `{voltar}` (`Nucleo/PDSDesenhosDeBotao.*`; no teclado, Enter e Backspace). 4883 conferências.
- Ponte: `UPDSInstanciaDoJogo::ConfirmarADireitaNaPlataforma()` (a tecla de confirmar da plataforma,
  `FPlatformInput::GetGamepadAcceptKey()`, é o botão da direita; ou `-ConfirmarADireita` na linha de comando, para
  testar no PC). `APDSLutador::MapaComTeclas` troca, na cópia do mapa do monge, as teclas de controle das ações de
  confirmar e voltar da pausa (as do `APDSControleDoJogador`), copiando a ligação inteira. A instância anota isso em
  `TeclasFixas.ConfirmarADireita` para as marcas.
- Revisão de 18/12/2026, já no código: `{voltar}` no teclado é o Backspace (`IA_VoltarNaPausa`), não o Esc: o Esc é a
  pausa e a fecharia inteira.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. No PC, com controle: pausar, descer, confirmar com o botão de baixo e voltar com o da direita, como antes.
3. No PC com `-ConfirmarADireita`: na pausa, o botão da direita confirma e o de baixo volta; na luta, o pulo continua
   no de baixo; o texto de ajuda mostra o desenho da direita para `{confirmar}`.
4. Os textos de ajuda da pausa e da foto (`WBP_Pausa`, `WBP_Foto`): onde houver "confirmar" e "voltar", usar
   `{confirmar}` e `{voltar}` passando por `TrocarMarcasDeBotao`. Também no `WBP_Selecao` (a escolha dos monges) e
   na tela das iniciais do placar: lá o confirmar e o voltar trocam com `ConfirmarADireita` (`TeclaNaEscolha`), então
   a ajuda usa `{confirmar}` e `{voltar}`, nunca um desenho fixo. Só o santuário confirma com os botões de golpe
   (soco ou pulo; agarrar segue ou volta, PC-50), e lá a ajuda usa as marcas desses botões.
5. Conferir que o `IMC_Foto` não liga as ações de confirmar e voltar da pausa nem botões frontais (se ligar, elas
   escapam da troca).
6. A conferir no Switch 2, com o kit (depois do cadastro): se os menus em UMG com foco (menu principal, opções)
   aceitam com o A; se usarem uma configuração de navegação própria, ela precisa seguir a tecla da plataforma.
   Anotar no `docs/consoles.md`.
7. Opcional, com um controle Pro da Nintendo no PC: conferir na Steam Input se os botões vêm pela posição ou pelo
   rótulo (o núcleo supõe pela posição: no PC, `{confirmar}` mostra o B, de baixo).

## Regras
- Nada pago. Nada do kit da Nintendo neste repositório.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- O passo 2 passa; nenhum menu ligado à mão ao botão de baixo (passo 4).

## Notas da revisão (09/12/2026)
- `-ConfirmarADireita` exercita no PC o caminho do Switch 2; o lutador e as marcas leem a mesma função.
- A troca copia a ligação inteira. O santuário e a escolha dos monges não usam as ações da pausa (a escolha troca
  pelo `TeclaNaEscolha`; ver o passo 4).

## Notas da montagem (revisão de 18/12/2026)
- Fazer o passo 4 antes de conferir o desenho do `{confirmar}` do passo 3 (a ajuda é feita no passo 4).
- Com `-ConfirmarADireita` no PC, os menus UMG com foco (opções, fim de jogo) seguem confirmando com o de baixo (o
  Slate usa a tecla da plataforma): não é erro; conferir só a pausa, a foto e a escolha.
- Teclado dividido: a pausa e a lista são do jogador 1 (o Esc é do controle 0).

## Diário

# Punhos de Shaolin

Beat-em-up cooperativo de monges guerreiros. A versão nova, fotorrealista, está em pré-produção em Unreal
Engine 5.8: plano em [`docs/PLANO.md`](docs/PLANO.md), design em [`docs/biblia.md`](docs/biblia.md), história em
[`docs/roteiro.md`](docs/roteiro.md) e o que está acontecendo em [`docs/estado-atual.md`](docs/estado-atual.md).

A arte do jogo não fica neste repositório público (ver [`docs/arte-fora-do-git.md`](docs/arte-fora-do-git.md)).

## Testes das regras de combate

```bash
Tools/testar-nucleo.sh
```

## O protótipo 2D (pasta `web/`)

O jogo original, em HTML5 Canvas e JavaScript puro, sem dependências. Ele é a referência de design da versão
nova. Para jogar, sirva a pasta `web/`:

```bash
python3 -m http.server 8000 --directory web
```

Depois acesse http://localhost:8000.

- **Teclado:** menus com setas, Enter e Esc; `F` alterna tela cheia.
- **Toque:** joystick à esquerda; botões SOCO, CHUTE, PULO, DEF, AGARRA e CHI à direita. Jogue com o celular na horizontal.

## Estrutura

| Arquivo | Papel |
|---|---|
| `web/index.html` | Página, estilos e controles de toque |
| `web/js/motor.js` | Regras da luta: física, golpes, dano e inimigos |
| `web/js/principal.js` | Laço principal, telas e menus |
| `web/js/figura.js` | Desenho dos lutadores |
| `web/js/cenario.js` | Cenários e parallax |
| `web/js/desenho.js` | HUD, título, menus e seleção |
| `web/js/entrada.js` | Teclado, controle e toque |
| `web/js/som.js` | Sons sintetizados |
| `web/js/progresso.js` | Recorde, dificuldade e salvamento local |
| `web/js/conquistas.js` | Conquistas |
| `web/js/plataforma.js` | Detecção de plataforma (toque, desktop, Steam) |

Origem: artefato "Punhos de Shaolin" no claude.ai, versão de 25/09/2026.

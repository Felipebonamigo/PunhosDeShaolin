# Punhos de Shaolin

Jogo de luta e pancadaria em HTML5 Canvas e JavaScript puro, sem dependências nem etapa de build.

## Como jogar

Abra o `index.html` no navegador. Para evitar bloqueios de arquivo local, sirva a pasta:

```bash
python3 -m http.server 8000
```

Depois acesse http://localhost:8000.

- **Teclado:** menus com setas, Enter e Esc; `F` alterna tela cheia.
- **Toque:** joystick à esquerda; botões SOCO, CHUTE, PULO, DEF, AGARRA e CHI à direita. Jogue com o celular na horizontal.

## Estrutura

| Arquivo | Papel |
|---|---|
| `index.html` | Página, estilos e controles de toque |
| `js/motor.js` | Regras da luta: física, golpes, dano e inimigos |
| `js/principal.js` | Laço principal, telas e menus |
| `js/figura.js` | Desenho dos lutadores |
| `js/cenario.js` | Cenários e parallax |
| `js/desenho.js` | HUD, título, menus e seleção |
| `js/entrada.js` | Teclado, controle e toque |
| `js/som.js` | Sons sintetizados |
| `js/progresso.js` | Recorde, dificuldade e salvamento local |
| `js/conquistas.js` | Conquistas |
| `js/plataforma.js` | Detecção de plataforma (toque, desktop, Steam) |

Origem: artefato "Punhos de Shaolin" no claude.ai, versão de 25/09/2026.

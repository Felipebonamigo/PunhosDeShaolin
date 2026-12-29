---
name: modelo-3d
description: Procurar, registrar e reaproveitar modelos 3D entre os jogos do estúdio. Use antes de baixar, gerar (TRELLIS, Meshy) ou trocar qualquer modelo, textura ou animação deste jogo, e sempre que um modelo novo entrar nele.
---
# Modelo 3D: procurar antes, registrar depois

> Rotina comum do estúdio: é igual em todos os jogos e se muda no `estudio-personagem` (`Fabrica/rotinas/`), nunca aqui.
> **Antes de começar, leia a seção `## modelo-3d` do `.claude/jogo.md`.** Onde ela e este texto falarem da mesma coisa, vale a dela.

Os jogos do Felipe dividem um acervo de modelos. Esta rotina evita baixar duas vezes, gastar crédito à toa e perder a licença de um arquivo.

## Antes de baixar ou gerar

1. Procure na aba "Modelos 3D" do doc do estúdio (https://claude.ai/artifact/72KXW2Tve5gB65BHD1CDp6). Leia pelo conector do Claude Docs (`read` do doc e depois da aba "Modelos 3D"); nunca por WebFetch.
2. Procure no repositório `Felipebonamigo/acervo-3d`, no `catalogo.csv` (colunas `arquivo`, `categoria`, `titulo`, `fonte`, `autor`, `licenca`, `url`, `usado_em`). Se ele não estiver na sessão, anexe com `add_repo` ou leia pelo conector do GitHub.
3. Confira se o estilo serve: está na seção do jogo.
4. Se nada servir, procure pronto nesta ordem: Poly Haven, Fab grátis (só em jogo Unreal, licença item a item), Sketchfab (a chave já vem pelo proxy em `api.sketchfab.com`), galeria CC0 do Meshy, Kenney, Quaternius.
5. Gerar só se não existir pronto: imagem no Gemini e malha no TRELLIS 1, no PC. O Meshy é o último caso, **sempre perguntando ao Felipe antes**, com o número de créditos (~30 por modelo com textura). Aceitar EULA, logar em conta ou comprar: só o Felipe autoriza.
6. Criatura realista começa por um corpo pronto, com ossos e movimentos. No Lobo-Raiz do Shaolin, a malha gerada perdeu para o corpo da Fab.

## Licença

- Aceita: CC0, CC BY 4.0 com crédito, gerado na conta do Meshy (com crédito "3D models generated with Meshy (meshy.ai)." enquanto o plano da data não for confirmado), conteúdo da Epic só em jogo Unreal, o que o Felipe criar.
- Recusa: NC, ND, CC BY-SA, "uso pessoal", "from <jogo>", reupload sem autor, origem não comprovada.
- Item da Fab com "Allows usage with AI: No": não mande imagem nem arquivo dele a uma IA de imagem.
- Conteúdo de IA que o jogador vê é declarado na Steam: marque no registro do jogo.

## Depois que o modelo entrou (no mesmo dia)

1. No jogo: o registro de licença, no mesmo commit. Onde e como está na seção do jogo.
2. No acervo (`Felipebonamigo/acervo-3d`, público), se a licença deixar redistribuir: o arquivo em `<categoria>/<fonte>/`, a linha no `catalogo.csv` e, se for CC BY ou da conta do Meshy, a linha em `CREDITOS.md`. Nada acima de 50 MB, nada da Epic, da Fab nem do Mixamo.
3. No doc do estúdio: a linha na tabela da categoria certa da aba "Modelos 3D", com o menu "Licença" preenchido.
4. Se o modelo veio de outro jogo, acrescente este jogo em `usado_em` no `catalogo.csv` e na coluna "Usado em" da aba.

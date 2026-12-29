---
name: triar-playtest
description: Ler, organizar e resolver os problemas de playtest deste jogo que chegam como Issues "[Playtest]" no GitHub. Use quando o Felipe disser que jogou, mandar uma lista de problemas do jogo ou pedir para ver as Issues.
---
# Triar o playtest

> Rotina comum do estúdio: é igual em todos os jogos e se muda no `estudio-personagem` (`Fabrica/rotinas/`), nunca aqui.
> **Antes de começar, leia a seção `## triar-playtest` do `.claude/jogo.md`.** Onde ela e este texto falarem da mesma coisa, vale a dela.

Os problemas de playtest chegam como Issues com o título "[Playtest] ..." e o rótulo `bug`, pelo modelo `.github/ISSUE_TEMPLATE/playtest.yml`. Se o Felipe mandar a lista pelo chat, abra uma Issue por item com esse mesmo modelo antes de começar.

## Passos

1. Liste as Issues abertas com "[Playtest]" no título, neste repositório, pelo conector do GitHub (`search_issues` ou `list_issues`) ou pelo `gh`.
2. Ordene pela gravidade do formulário: trava, quebra a partida ou progresso, atrapalha, incômodo, sugestão. Sugestão não é defeito: vira item de plano, não correção.
3. Reproduza antes de mexer, do jeito que a seção do jogo diz. Se não reproduzir, comente na Issue o que tentou e pergunte o que falta.
4. Corrija com teste: o defeito vira teste visto falhar antes da correção, quando a regra for testável.
5. Verifique com a skill de verificação do jogo.
6. Commit pequeno em português, citando a Issue: `Corrige <o quê> (fecha #N)`, no ramo de trabalho do jogo.
7. Comente na Issue o commit e o que mudou, numa frase, terminando com o rodapé do Claude Code. Se a correção depende de o Felipe jogar de novo, diga isso e deixe aberta: nesse caso o commit cita a Issue sem o "fecha".
8. Ao fim, resuma para o Felipe: o que fechou, o que ficou aberto e por quê.

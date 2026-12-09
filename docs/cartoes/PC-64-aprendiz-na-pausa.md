# PC-64: Modo Aprendiz na pausa

**Objetivo:** quem está apanhando demais não precisa sair da fase para pedir ajuda. A pausa ganha o item "Modo
Aprendiz" (entre Opções e Modo foto), que liga ou desliga o Aprendiz de quem abriu a pausa na hora, sem sair dela,
e continua valendo nas fases seguintes. Quem cai 3 vezes na mesma fase sem o Aprendiz recebe, uma vez por fase (no
máximo 3 vezes no jogo todo), a dica "Está difícil? Na pausa, o Modo Aprendiz…".
**O que o Felipe vê:** captura da pausa com o item marcado mostrando LIGADO, e vídeo de 15 s: o jogador cai pela
terceira vez, a dica aparece, ele pausa, liga e volta a lutar.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-30 (acessibilidade) e a pausa (PC da pausa) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `EItemDaPausa::ModoAprendiz` e `EAcaoDaPausa::AlternarAprendiz` (`Nucleo/PDSPausa.*`, a pausa segue
  aberta); `AlternarAprendizNaLuta` e `FOfertaDoAprendiz`/`ContarQuedaParaAjuda` (`Nucleo/PDSProgresso.*`).
  4338 conferências.
- `Data/Dicas.csv`: a dica `aprendizNaPausa` (gatilho `quedasSeguidas`). **Texto é rascunho à espera do Felipe.**
- Ponte: `EPDSItemDaPausa::ModoAprendiz` (no fim do enum; a ordem na tela vem de `GetItemDaPausa`),
  `APDSModoDeLuta::DonoDaPausaEhAprendiz`, o caso no `Executar` (liga no monge do dono na hora e avisa
  `AoMudarPausa`), `UPDSInstanciaDoJogo::AlternarAprendizNaLuta` e a contagem de quedas no diretor.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Pausa`: a linha "Modo Aprendiz" com LIGADO/DESLIGADO por `DonoDaPausaEhAprendiz`, redesenhada em
   `AoMudarPausa`. Conferir que o menu tem 6 linhas e a navegação passa por todas.
3. Conferir na luta: ligar pela pausa e apanhar menos na hora (o dano do mesmo golpe cai); desligar e voltar ao normal.
4. Conferir que a escolha da fase seguinte já vem com o Aprendiz ligado.
5. Cair 3 vezes na fase 1 (só 1 jogador): a dica aparece na terceira; na quarta, não.
6. Captura em `docs/img/pc-64/pausa.png` e vídeo em `docs/img/pc-64/ajuda.mp4`.

## Regras
- Nada pago.
- O Aprendiz não tira conquista nem recorde (como na escolha); se o Felipe quiser outra regra, vira pendência.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- Passos 3 a 5 conferidos.
- Captura, vídeo e diário.

## Notas da revisão (09/12/2026)
- O controle do dono é achado por `GetPlayerControllerFromID`, como no resto do modo de luta; sem instância ou com o
  dono fora da escolha, o item não muda nada (antes desligava o monge).
- Quedas com o Aprendiz ligado não contam para a oferta. 4339 conferências.

## Diário
(o PC escreve aqui)

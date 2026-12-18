# PC-64: Modo Aprendiz na pausa

**Objetivo:** quem está apanhando demais não precisa sair da fase para pedir ajuda. A pausa ganha o item "Modo
Aprendiz" (entre Opções e Modo foto), que liga ou desliga o Aprendiz de quem abriu a pausa na hora, sem sair dela,
e continua valendo nas fases seguintes. Quem cai 3 vezes na mesma fase sem o Aprendiz recebe, uma vez por fase (no
máximo 3 vezes no jogo todo), a dica "Está difícil? Na pausa, o Modo Aprendiz…".
**O que o Felipe vê:** captura da pausa com o item marcado mostrando LIGADO, e vídeo de 15 s: o jogador cai pela
terceira vez, a dica aparece, ele pausa, liga e volta a lutar.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-30 (acessibilidade) e PC-26 (pausa) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo: `EItemDaPausa::ModoAprendiz` e `EAcaoDaPausa::AlternarAprendiz` (`Nucleo/PDSPausa.*`, a pausa segue
  aberta); `AlternarAprendizNaLuta` e `FOfertaDoAprendiz`/`ContarQuedaParaAjuda` (`Nucleo/PDSProgresso.*`).
  4338 conferências.
- `Data/Dicas.csv`: a dica `aprendizNaPausa` (gatilho `quedasSeguidas`). **Texto é rascunho à espera do Felipe.**
- Ponte: `EPDSItemDaPausa::ModoAprendiz` (no fim do enum; a ordem na tela vem de `GetItemDaPausa`),
  `APDSModoDeLuta::DonoDaPausaEhAprendiz`, o caso no `Executar` (liga no monge do dono na hora e avisa
  `AoMudarPausa`), `UPDSInstanciaDoJogo::AlternarAprendizNaLuta` e a contagem de quedas no diretor.
- Revisão de 18/12/2026, já no código: a dica da terceira queda espera a luta seguir (no solo a terceira queda encerra
  o jogo, o "Continuar?" esvaziava a fila e a dica sumia sem aparecer; agora sai depois do Continuar, se ele ainda não
  ligou o Aprendiz); as quedas da sala de treino não contam; no teclado dividido o jogador do WASD não recebe a dica
  (o Esc é do jogador 1, e ele ligaria o Aprendiz do outro); a pausa não é redesenhada duas vezes ao alternar o
  Aprendiz.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Pausa`: a linha "Modo Aprendiz" com LIGADO/DESLIGADO por `DonoDaPausaEhAprendiz`, redesenhada em
   `AoMudarPausa`. Conferir que o menu tem 6 linhas e a navegação passa por todas. As 6 linhas são fixas no WBP,
   nesta ordem: Continuar, Opções, Modo Aprendiz, Modo foto, Recomeçar, Menu. Marcar a linha pelo
   `GetItemDaPausa()`, nunca pelo número do enum (`ModoAprendiz` é o último dele, mas o 3º na tela). A pausa aberta
   por perda de foco é do jogador 1.
3. Conferir na luta: ligar pela pausa e apanhar menos na hora (o dano do mesmo golpe cai); desligar e voltar ao normal.
4. Conferir que a escolha da fase seguinte já vem com o Aprendiz ligado.
5. Cair 3 vezes na fase 1 (só 1 jogador): a terceira queda abre o "Continuar?"; depois de continuar, a dica
   aparece; na queda seguinte, não. Com 2 jogadores, a dica sai na hora da terceira queda. O texto da dica não diz
   para quem é: com 4 jogadores, o `WBP_Dica` mostra o jogador (4º parâmetro do `AoMostrarDica`).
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

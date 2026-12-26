# PC-50: santuário entre as fases

**Objetivo:** entre uma fase da história e a próxima, o santuário que a bíblia pede: uma pausa para gastar os
pontos nas melhorias do Caminho do Monge (PC-17) antes de seguir. Hoje a próxima fase abre 4 s depois do resultado,
sem lugar para comprar.
**O que o Felipe vê:** vídeo de 40 s com 2 jogadores: fim da fase 1, resultado, santuário; cada um compra uma
melhoria e aperta "Seguir"; um volta atrás para comprar mais; quando os dois seguem, a fase 2 abre.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-17 (Caminho do Monge, a loja de melhorias) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSSantuario.*`: quando há santuário (fase da história vencida com próxima; não na última, na
  avulsa nem na sobrevivência), quem segue, quem volta atrás e o tempo (no mínimo 1 s, no máximo 120 s: passou
  disso, todos seguem). 3826 conferências.
- `APDSDiretorDaFase`: `AoAbrirSantuario`, `AoSeguirNoSantuario(Jogador, bSeguiu)`, `AoFecharSantuario`,
  `SeguirDoSantuario`, `VoltarAoSantuario`, `JaSeguiuDoSantuario`, `GetTempoQueFaltaNoSantuario`. Fechar o
  resultado abre o santuário quando há; a luta fica parada (como numa cena) até ele fechar. Desde 16/12/2026 ela
  segue parada depois dele, e a próxima fase abre 0,5 s depois (não mais 4 s com os monges soltos).
- Os botões de cada monge chegam ao santuário (a história rodando engole os botões do lutador): agarrar segue ou
  volta atrás (no C++); soco ou pulo dispara `AoConfirmarNoSantuario(Jogador)` e o direcional (ou um peteleco no
  analógico de andar, para o vizinho do teclado) `AoEscolherNoSantuario(Jogador, Direcao)`, para a coluna de cada um
  andar sem disputar o foco da interface.
- `UPDSInstanciaDoJogo::GetProximaFase`. As compras já existem: `GetMelhorias`, `GetCustoDaMelhoria`,
  `ComprarMelhoria`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Santuario`: aberto no `AoAbrirSantuario`, fechado no `AoFecharSantuario`. Uma coluna por jogador presente
   (a cor dele), com as melhorias, o custo, o nível e o aviso "Seguir" (agarrar) que vira "Voltar" depois de
   apertado. O direcional de cada um anda na sua coluna e o soco compra (`ComprarMelhoria`). Mostra o tempo que
   falta.
3. Ensaiar com 2 controles: comprar, seguir, voltar, seguir; a fase 2 abre só quando os dois seguem. Esperar os
   120 s uma vez: segue sozinho.
4. Conferir que na fase avulsa (Escolher fase), na sobrevivência e depois da última fase não há santuário.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-50/santuario.mp4`.

## Regras
- Nada pago. O cenário do santuário pode ser a própria arena da fase com a luz baixada; um mapa próprio fica para
  depois.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências dos passos 3 e 4 passam.
- Vídeo e diário.

## Diário
- 26/12/2026: a tela foi escrita junto com a do PC-17 (ver o diário dele), sem compilar ainda. O ensaio dos passos 3 e 4 é o
  `Tools/testar-pc17-no-play.py`; faltam nele a fase avulsa, a sobrevivência e a última fase. A fase 2 ainda não existe: depois do
  santuário o jogo volta ao menu.
- **26/12/2026:** tela montada junto com o PC-17, testada e gravada: `docs/img/pc-50/santuario.mp4` (30 s, dois no mesmo teclado; os 40 s
  do pedido contavam com a fase 2). Cada um anda na sua coluna, compra, volta atrás, e só fecha quando os dois seguem ou aos 120 s.
  **Falta:** abrir a fase 2, que ainda não existe (hoje volta ao menu), três e quatro colunas jogadas, e o Felipe aprovar.

# PC-15: os inimigos novos das fases 2 a 4

**Objetivo:** cada fase ganha o seu inimigo, para as fases não serem só o pátio com outra luz. Bambuzal da Névoa: o
Lobo-Raiz, lobo tomado por raízes e musgo, que vem em bando, rápido, mordendo e saltando. Cisterna dos Selos: a Alma
Presa, de fumaça azul, que some depois de dois golpes, volta atrás e lamenta de longe. Torre do Feiticeiro: o Guarda
da Torre, de lança, com alcance longo, que defende muito e varre dos dois lados.
**O que o Felipe vê:** vídeo de 60 a 90 s, 20 a 30 s de cada inimigo no `L_Treino` contra o Long e o Shen.
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 (inimigos que lutam) e PC-11 (sangue) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Linhas novas em `Data/Lutadores.csv` (`loboRaiz`, `almaPresa`, `guardaDaTorre`) e os golpes em `Data/Golpes.csv`:
  mordida e salto (`investida`) do lobo; toque e `lamento` (projétil lento) da alma; estocada, varrida (dos dois
  lados, derruba) e estocada longa do guarda, que emenda estocada e varrida quando acerta.
- `Data/Ondas.csv`: o lobo nas ondas 1, 3 e 5 da floresta; a alma nas ondas 1, 3 e 5 do poço; o guarda nas ondas 1
  e 3 da torre (os testes conferem que todo inimigo das ondas existe e tem golpe).
- A Alma Presa some e volta como o Mestre Sombra (coluna `Teleporta` = 2): o C++ já faz isso para qualquer inimigo.
  Desde 16/12/2026, o sumiço de quem não é chefe ganha a legenda própria (`inimigoSome`, "inimigo sumindo na
  fumaça", prioridade 1), e não a do chefe.
- **Desde hoje as tabelas são a fonte:** o exportador do protótipo se aposentou (CLAUDE.md, regra 3) e o CI não
  compara mais com o protótipo.

## Passos
1. Compilar (nada de C++ novo neste cartão; só conferir que as tabelas carregam sem erro no log).
2. `BP_LoboRaiz` (filho de `APDSInimigo`, `loboRaiz`): lobo quadrúpede com raízes e musgo crescendo do corpo, olhos
   verdes da corrupção. Malha e animação de lobo de fonte grátis com licença anotada (ou feitas no Blender) com
   raízes por cima. Montagens `soco1` (mordida) e `investida` (salto). No `Sangue`, o mapa `Ossos` com os ossos do
   esqueleto do lobo (cabeça, patas da frente, patas de trás); sangue escuro misturado com seiva.
3. `BP_AlmaPresa` (`almaPresa`): figura de monge translúcida, azul, com fumaça subindo; `Sangue.TipoDeCorpo` =
   Sombra e `EfeitoDaFumaca` azul; `Projeteis["lamento"]` → `BP_Lamento` (onda azul lenta com som de voz). Fumaça no
   `AoTeleportar`. O acerto do lamento usa o som `fogo` da tabela (não há som de voz entre os de acerto): se soar
   errado, a voz do `BP_Lamento` cobre, e anotar no diário.
4. `BP_GuardaDaTorre` (`guardaDaTorre`): MetaHuman de armadura escura e lança longa; montagens `soco1` (estocada),
   `soco2` (varrida), `investida`, bloqueio com a lança.
5. Ligar os três no mapa `Inimigos` do `BP_DiretorDaFase` de cada fase (e do `L_Treino`).
6. Conferir jogando:
   - o lobo chega rápido e em bando, salta de meia distância, morre fácil;
   - a alma some depois de 2 golpes e volta atrás, lamenta de longe, solta fumaça e não sangra;
   - o guarda alcança de longe, defende muito, emenda estocada e varrida e derruba dos dois lados;
   - 60 fps com 8 lobos e 4 monges.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-15/inimigos.mp4`.

## Regras
- **Originalidade:** nada de inimigos de outro jogo (nem tarkatanos, nem ninjas coloridos, nem o "lobisomem" de
  lá). Lobo de raiz, alma de monge e guarda de lança são nossos.
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas; o log não mostra erro de tabela.
- As conferências do passo 6 passam, jogando.
- Vídeo e diário com os números ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
- **25/12/2026, noite, sem a Unreal (o PC estava com o Detonauto).** Os corpos de dois dos três, feitos e vistos só no Blender:
  - Guarda da Torre (`vestir.py quem=guarda`): couraça e ombreiras de laca verde-negra, chapéu de ferro de aba larga com penacho vinho.
  - Alma Presa (`quem=alma`): monge em farrapos com grilhões partidos nos punhos; as correntes não balançam (seguem o antebraço).
  - `Tools/montar-trajes.py` já conhece os dois; a linha está em `docs/licencas.csv`.
  - Lobo-Raiz (`Tools/blender/esculpir-lobo.py`, trocado em 28/12/2026 pelo corpo do PC-106; ossos e movimentos no `Tools/lobo.py`): 83 mil triângulos no nível mais perto, com pelo em
    mechas, raízes que o abraçam e quebram nas costas, musgo e olhos verdes. Ele usa os nomes de osso do Manny, com a coluna deitada e
    os braços como patas da frente, para herdar o Blueprint de animação, o sangue e o desmembramento.
  - Movimentos dele vistos em foto: parado, andar, galope, mordida, salto, atingido, lançado, caído, levantar, morto, tonto e no ar.
  - Atalho: a boca fica sempre entreaberta e a cauda não balança; o Manny não tem osso para isso.
  - **Falta:** provar na Unreal que o lobo anda com o cérebro de animação do Manny (o ajuste dos pés pode atrapalhar), a cápsula dele, o
    material de fumaça azul, as animações do Guarda e da Alma, os Blueprints, testar com 8 lobos e gravar.
  - Lança do Guarda modelada (`SM_Lanca`, `Tools/blender/armadilhas.py`), com a pegada no mesmo ponto do bastão do Shen.
  - Partes cortadas do Guarda e do lobo prontas (`cortar-corpo.py`, com `SO_QUEM`), vistas em 40 fotos; as da coxa do lobo saem tortas, mas aceitáveis.
  - Estocada, varrida, estocada longa e defesa do Guarda, toque e lamento da Alma, e o lobo agarrado: poses vistas no `ver-golpes.py`.
  - Sete sons novos no `gerar-sons.py` (rosnado, mordida, salto, ganido, lamento, acerto do lamento e sumiço), conferidos só no espectro, não de ouvido.
  - `Tools/montar-pc15.py` escrito e ensaiado com uma Unreal de mentira (pega nome errado e conta quebrada, não o resultado). O
    `Tools/testar-pc15-no-play.py` e o `Tools/gravar-pc15.py` só foram conferidos no papel: **nenhum dos três rodou na Unreal ainda**.
  - Ordem no PC: a montagem do PC-13, o `montar-trajes.py` com `-Quem=GuardaDaTorre,AlmaPresa`, o `montar-pc15.py`, o teste (`lobo`,
    `alma`, `guarda` e `bando`) e o vídeo.
  - Fica de fora: a seiva no sangue do lobo (ele usa o sangue de todos).
- **26/12/2026, com a Unreal.** Montado, testado e gravado: `docs/img/pc-15/inimigos.mp4` (1 min 11 s).
  - `lobo` 23/0, `alma` 20/0, `guarda` 26/0, `bando` 4/0, `aperto` 3/0; núcleo 6311/0. O lobo anda de quatro com o cérebro de animação do Manny.
  - **8 lobos e quatro monges, em 1080p:** 8,2 ms por quadro em média, 8,9 ms em 95% deles, 16,3 ms no pior.
  - **Defeito achado no vídeo:** dois lobos se revezando davam 52 golpes seguidos no monge, que nunca voltava a agir. Regra nova
    (`Nucleo/PDSReacao.h`), só para os monges: o quarto golpe seguido derruba, a queda não é rebatida no ar, e quem levanta tem 0,6 s
    sem apanhar. Vale contra qualquer inimigo. Depois dela, no máximo 4 seguidos.
  - A lâmina na Alma soa como pano rasgando o ar: o som de corte vinha com as partes, e ela não perde nenhuma.
  - **O que mudou:** o bando cerca de verdade, a Alma obriga a virar, o Guarda pede agarrão; três silhuetas que se reconhecem de longe.
  - **Falta:** o executável, ouvir os sons, a seiva no sangue do lobo e o Felipe aprovar.

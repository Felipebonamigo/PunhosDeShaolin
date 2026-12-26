# PC-16: as armadilhas do cenário

**Objetivo:** jogar o inimigo no cenário vale mais do que bater até ele cair (bíblia, princípio 3: estilo é
recompensa). Cada fase tem as suas (bíblia, seção 8; 13 linhas em `Data/Armadilhas.csv`): braseiro, sino e
escadaria no Pátio; estacas, raízes e troncos rolando na Floresta; abismo, espetos e correntes na Cisterna; beirada,
raio, vitral e o círculo do ritual na Torre. Inimigo comum arremessado nas estacas, no abismo ou nos espetos morre
na hora; chefe só leva o dano. O sino deixa tonto quem está em volta, pronto para a finalização. Quem jogou ganha
pontos e chi.
**O que o Felipe vê:** vídeo de 90 a 120 s no `L_Treino`, com as 13 armadilhas, e o texto de estilo subindo.
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-06 (agarrão e arremesso) e PC-11 (sangue) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `Data/Armadilhas.csv`: uma linha por armadilha (dano no voo, se mata no voo, dano andando, quanto prende,
  recarga, raio e tempo do tonto do sino, ciclo e aviso do raio, pontos e chi de estilo, se pega os monges).
- Núcleo `Nucleo/PDSArmadilha.*`, testado (601 conferências): o que acontece com quem chega voando (arremessado ou
  lançado) e andando, a recarga, o estilo com o multiplicador do combo e o relógio do raio (a marca acende antes).
- `APDSArmadilhaDoCenario` (`Public/PDSArmadilhaDoCenario.h`): caixa `Area`, `Malha`, `Tronco`, `IdDaArmadilha`,
  `Desfase` (raios fora de compasso), `PontoDeVolta`, `InicioDoTronco`, `FimDoTronco`, `RaioDoTronco`, as legendas
  `LegendaDoAviso` e `LegendaDoGolpe`, efeitos e sons (parado, toque, sangue do toque, badalada, marca, raio, aviso,
  quebra) e os eventos `AoCairNaArmadilha` (só quando o golpe pegou) e `AoEstilo`.
- No combate: `Atordoar` (o sino; chefe nenhum fica tonto, nem a Grão-Presa: só cambaleia), `Prender` (as raízes;
  não tira o tonto de quem já está tonto), `Enroscar` (as correntes), `GetQuemMeJogou` (arremesso e lançamento por
  golpe) e `GanharEstilo` (o boneco do treino dá o estilo, mas não conta para a conquista). O subsistema lê a tabela.
- Revisão de 16/12/2026, já no código:
  - caído e levantando não queimam no braseiro nem nos espetos (bíblia, seção 48); o agarrão na beira do fogo não se
    desfaz com a queimadura; quem passa voando por cima das raízes não fica marcado;
  - a queimadura de andar não segura o golpe do voo: o inimigo parado nos espetos e lançado neles morre na hora;
  - abismo e beirada: quem está caindo na caixa sai do vão, chegue como chegar (andando, empurrado pelo grito, de
    novo antes da recarga). O monge e o chefe voltam pelo `PontoDeVolta`, parados (tenta em volta se estiver
    ocupado); o inimigo comum morre ali, com os pontos para quem o empurrou. Quem está de pé na terra, na beira da
    caixa, não é tirado;
  - o golpe do cenário em quem chega voando segue o voo: quem morre no abismo cai no vão, não volta para a beirada;
  - nas cenas da história e na cena final do chefe, as armadilhas esperam (o relógio para, ninguém queima);
  - o sino não pega chefe intocável ou protegido; o primeiro raio sempre tem o aviso inteiro, qualquer `Desfase`;
  - a marca se destrói sozinha ao apagar (antes sobrava um componente por ciclo); som, legenda e clarão do relógio
    só tocam a até 40 m da câmera; o tronco só para em parede (outro lutador ou um corpo não protege ninguém).
- Os pontos do inimigo que o cenário mata (armadilha, raio, tronco) vão para quem o empurrou: o último monge que o
  acertou ou arremessou, até 3 s antes (`GetQuemMeEmpurrou`; decisão do Felipe, 15/12/2026). O estilo continua só
  de quem o jogou na armadilha.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Um `BP_Armadilha_<id>` para cada linha, filho de `APDSArmadilhaDoCenario`, com malha e Niagara:
   - `braseiro`: bacia de ferro com brasas e fogo vivo (`EfeitoParado`), faíscas e fumaça no toque;
   - `sino`: sino de bronze grande num pórtico de madeira; onda de ar e poeira na badalada, som grave e longo;
   - `estacas`: bambus cortados em ponta; lascas no `EfeitoDoToque` e o sangue no `EfeitoDeSangueDoToque` (só ele
     respeita a opção de sangue do menu: nada de sangue no `EfeitoDoToque`);
   - `raizes`: raízes que saem do chão e se fecham no pé (sem dano);
   - `abismo` e `beirada`: a caixa toda no vão, abaixo da borda (quem pisa na terra não pode estar dentro), névoa
     subindo, `PontoDeVolta` em terra firme, longe da parede; o `KillZ` do mapa (World Settings) logo abaixo do vão;
   - `espetos`: espetos de ferro enferrujado no chão da caverna, com o sangue no `EfeitoDeSangueDoToque`;
   - `raio`: marca no chão acendendo (`EfeitoDaMarca`) e o raio caindo (`EfeitoDoRaio`), luz forte de um quadro;
     `LegendaDoGolpe` = `trovao`;
   - `escadaria`: a seta do ator (frente) escada abaixo; a caixa cobre os degraus; poeira no toque;
   - `troncos`: a caixa é a encosta inteira; `Tronco` com a malha do tronco; arrastar `InicioDoTronco` e
     `FimDoTronco`; `SomDoAviso` com o ronco, `LegendaDoAviso` = `tronco` e `LegendaDoGolpe` trocada (None ou uma
     legenda de tronco: a padrão `trovao` dá aviso no log);
   - `correntes`: correntes penduradas balançando; o enroscado para no ar e cai ali;
   - `vitral`: o vidro colorido; `EfeitoDaQuebra` e `SomDaQuebra` com os cacos;
   - `ritual`: o círculo no chão pulsando; `SomDoAviso` com o cântico, `LegendaDoAviso` = `ritual` e `LegendaDoGolpe`
     trocada (como nos troncos).
   - A caixa alta o bastante para pegar quem chega voando antes de pousar (uns 150 cm acima do chão), senão quem
     pousa no mesmo quadro em que entra vira caído e as estacas não fazem nada.
3. Pôr as armadilhas no `L_Treino` e nas fases (bíblia, seção 8), sem tapar o caminho das ondas.
4. `WBP_Luta`: escutar `AoEstilo` de cada armadilha do mapa (no `Construct`, `Get All Actors Of Class`
   `APDSArmadilhaDoCenario` e ligar o evento de cada uma) e subir o texto "+500 ESTILO" sobre quem jogou.
5. Conferir jogando:
   - arremesso nas estacas mata o Sombra na hora; o Mestre Sombra lançado nelas por um golpe forte (chefe não se
     agarra) só leva o dano;
   - quem arremessou ganha o estilo e também os pontos do Sombra (os pontos sobem na barra dele); o Sombra que
     morre no cenário sem ninguém o ter acertado há mais de 3 s não dá pontos a ninguém (mais fácil de montar com o
     raio ou o tronco que com o braseiro: a IA sai do fogo);
   - o monge passa pelas estacas sem se ferir e se queima no braseiro; caído no braseiro, não queima;
   - o sino badala e os inimigos em volta ficam tontos (finalização liberada); o chefe só cambaleia, até a
     Grão-Presa na Sobrevivência;
   - as raízes prendem por pouco mais de 1 s e não pegam de novo antes de 4 s;
   - o monge que cai no abismo (lançado, andando ou empurrado pelo grito) volta pela beirada; o inimigo comum
     empurrado no vão morre e dá os pontos; o Sombra morto no abismo cai no vão, não volta para a borda;
   - a marca do raio acende pouco mais de 1 s antes; quem sai a tempo não leva;
   - os troncos rolam de ponta a ponta e atropelam uma vez por passada; as correntes enroscam; o vitral quebra uma
     vez; o ritual pulsa e queima quem está no círculo;
   - na cena do chefe na Torre, o raio e o ritual param;
   - com o sangue desligado, as estacas só soltam lascas;
   - 60 fps com 8 inimigos, 4 monges e as armadilhas acesas.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-16/armadilhas.mp4`.
7. Anotar no diário, para o Felipe decidir: a escadaria tira 5 × dificuldade por degrau, até 8 degraus (40 no
   Normal, 56 no Difícil numa queda só), e quem morre nos últimos degraus pode passar da janela de 3 s dos pontos.

## Regras
- **Originalidade:** armadilhas do gênero (fogo, espeto, abismo) podem; nada de cenário copiado de outro jogo
  (nem a ponte com espetos embaixo, nem o poço de ácido de lá). As nossas têm a cara do templo, da floresta, do poço
  e da torre.
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas; o log não mostra erro de tabela.
- As conferências do passo 5 passam, jogando.
- Vídeo e diário com os números ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
- 25/12/2026, noite, sem a Unreal (PC com o Detonauto): peças modeladas no Blender (`Tools/blender/armadilhas.py`) e vistas em foto:
  estacas de bambu, espetos, tronco, corrente com gancho, raízes, vitral (inteiro, quebrado e um caco) e a lança do PC-15. O sino e o
  braseiro já existem do PC-08. Ainda não importadas. **Falta:** tudo o que é da Unreal (passos 1 a 7).
- 25/12/2026, fim da noite, ainda sem a Unreal: escritos os 14 sons (`Tools/gerar-sons.py`), a planta (`Tools/planta_das_armadilhas.py`),
  a montagem (`Tools/montar-pc16.py`), o teste (`Tools/testar-pc16-no-play.py`) e a gravação (`Tools/gravar-pc16.py`). A montagem passou
  num ensaio sem o editor, que só pega erro de escrita. No C++: o anúncio de estilo já é desenhado pela WBP_Luta (`Estilo1` a `Estilo4`) e
  as raízes ganharam a malha que sai do chão e se fecha no pé (`MalhaNoPe`); **não compilado ainda**.
  **Decisão do Claude:** as 13 ficam numa galeria à parte (`L_Armadilhas`), e não no `L_Treino`, porque o abismo e a beirada pedem um vão
  no piso. Na fase 1 entram os dois braseiros, o sino e a escadaria, colados na beira da luta. **Falta:** compilar, montar, testar, gravar.
  O teste ainda não cobre: parar na cena do chefe, o monge caído no braseiro e as raízes com um inimigo.
- **Para o Felipe decidir:** a escadaria tira 5 × dificuldade por degrau, até 8 degraus (40 no Normal e 56 no Difícil numa queda só), e
  quem morre nos últimos degraus pode passar da janela de 3 s dos pontos.
- **26/12/2026, com a Unreal.** Compilado, montado, testado e gravado: `docs/img/pc-16/armadilhas.mp4` (1 min 1 s, com o escuro entre as
  armadilhas encurtado depois da gravação). As 13 estão na galeria e 4 no Pátio.
  - `quemCai` 38/0, `noMonge` 10/0, `relogio` 7/0, `naFase` 7/0, `cheio` 3/0; núcleo 6313/0.
  - **Oito inimigos e quatro monges, em 1080p:** 7,7 ms por quadro em média, 8,6 ms em 95% deles; um quadro isolado de 51 ms, sem causa achada.
  - **Defeito achado:** quem morria no ar por cima do abismo levava o impulso da morte e caía do outro lado do vão. Agora, morto no vão
    cai reto (`NoVao` no golpe, `CaiReto` em `Nucleo/PDSCorpo.h`).
  - Do teste, e não do jogo: gente posta longe demais do sino, a cápsula medida no lugar do corpo, e a arena ainda trancada no Pátio.
  - **O que mudou:** o cenário virou arma: jogar alguém nas estacas mata, o sino deixa a roda tonta, o vitral estoura.
  - **Falta:** o executável, ouvir os sons, o quadro de 51 ms, e o Felipe aprovar. O teste ainda não cobre a cena do chefe, o monge
    caído no braseiro nem as raízes com um inimigo.

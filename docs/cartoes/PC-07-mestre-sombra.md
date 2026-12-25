# PC-07: o Mestre Sombra

**Objetivo:** a primeira luta de chefe. O Mestre Sombra é rápido, emenda socos, defende, atira estrelas de longe e,
quando o Long encaixa três golpes, some numa fumaça e reaparece atrás dele. A barra de vida grande aparece com o nome.
**O que o Felipe vê:** um vídeo de 60 s da luta inteira contra o Mestre Sombra (com dois Sombras no começo), da
entrada com o nome na tela até a finalização dele tonto com 10% de vida.
**Teto de tempo:** 5 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 fechado (inimigos que lutam). PC-04 e PC-06 ajudam (Sopro e finalização).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Regras dos chefes no núcleo (`Nucleo/PDSIa.h`, seção Chefes), testadas: o Mestre Sombra some depois de 3 golpes
  que passam (defendido não conta), só no chão e livre ou cambaleando, e volta 2,2 m atrás do alvo com uma pausa
  curta; o Feiticeiro chama 2 Sombras aos 66% e aos 33% da vida e some para longe. Chefe fica tonto só com 10%.
- `APDSInimigo`: o poder de chefe roda antes do cérebro comum. Eventos `AoTeleportar(De, Para)` e
  `AoInvocar(Invocados)` para fumaça e som; `ClasseDosInvocados` (BP_Sombra); `GetNomeNaTela`.
- `UPDSSubsistemaLuta`: `AoChefeAparecer`, `AoChefeCair` e `GetChefe` para a barra de vida do chefe.
- O inimigo agora emenda a sequência da tabela quando acerta (`bEmendaSequencia`), com a regra do jogador. No
  protótipo isso não existia: o soco2 e o soco3 do Mestre Sombra nunca saíam. Se ficar cruel, desligar e anotar.
- `UPDSComponenteCombate::Recompor`: volta a livre sem mexer na vida (o chefe sai do combo ao sumir).

## Mudou depois
- PC-13: o Mestre Sombra não fica tonto nem é finalizado; com a vida no fim ele foge numa bomba de fumaça
  (capítulo 1 da história). No passo 5, conferir a fuga no lugar da finalização.
- Revisão de 16/12/2026: o teleporte só aceita um ponto com chão e sem parede entre ele e o alvo (atrás, ou de um
  lado ou do outro); sem lugar, desiste desta vez. A queda do chefe (anúncio, barra, câmera lenta) sai no golpe que
  o leva a 1 de vida; o grito, a cena e a fuga esperam ele tocar o chão (antes ele parava no ar).

## Regras
- O Mestre Sombra é nosso: monge de capuz preto, faixa dourada, sem máscara, sem símbolo, sem golpe característico
  de outro jogo. As estrelas são de metal simples, sem desenho de outro jogo.
- Efeitos, sons e animações só grátis; linha em `docs/licencas.csv` para cada um. Assets só no repositório de arte.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. `BP_MestreSombra` (filho de `APDSInimigo`, `IdDoLutador` = `mestreSombra`): MetaHuman de capuz, montagens
   `soco1`, `soco2`, `soco3`, `chute`, `shuriken`, atingido e bloqueio; `Projeteis["shuriken"]` → `BP_Estrela`
   (filho de `APDSProjetil`, uma estrela de metal girando, sem luz própria: `IntensidadeDaLuz` 0).
3. `NS_FumacaDeSombra` (sumir e aparecer): ligar no `AoTeleportar` do `BP_MestreSombra`, nos dois pontos, com som.
4. `WBP_BarraDoChefe`: barra larga embaixo, nome (`GetNomeNaTela`) e vida; aparece no `AoChefeAparecer` do
   subsistema da luta e some no `AoChefeCair`. Anúncio do nome grande na entrada por 2 s. Ao ser criada, a barra
   também lê `GetChefe` (o chefe posto no mapa pode nascer antes do HUD e o evento passar antes).
5. Mapa `L_Treino`: dois `BP_Sombra` e o `BP_MestreSombra` entrando depois. Jogar e conferir:
   - 3 golpes que passam e ele some, reaparecendo atrás; defendido não conta; de costas para uma parede, ele
     aparece de lado, nunca dentro dela nem do outro lado;
   - de longe ele atira estrelas; de perto emenda os 3 socos quando acerta (o terceiro lança) e às vezes defende;
   - não dá para agarrá-lo; ele fica tonto só com 10% e a finalização funciona;
   - a barra aparece com o nome e some quando ele cai;
   - o golpe que cruza os 50% o lança, e ele grita só depois de cair (nada de grito flutuando); o golpe que o leva
     ao fim dispara a câmera lenta na hora, e a cena e a fuga vêm quando ele cai. Se a cena abrir ainda na
     lentidão e incomodar, anotar.
6. Ensaio do Feiticeiro, sem arte final: `BP_Feiticeiro` com o Manny (`IdDoLutador` = `feiticeiro`,
   `ClasseDosInvocados` = `BP_Sombra`). Conferir que chama 2 Sombras aos 66% e aos 33% e some para longe.
7. Ajustar na tabela, se a luta ficar fácil ou injusta no Normal: `IaAgressividade`, `IaDefende`, `IaArremessa`,
   `Teleporta`, `Vida`. Anotar cada valor (antes e depois).
8. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-07/mestre-sombra.mp4`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências dos passos 5 e 6 passam, jogando; 60 fps na luta inteira.
- Vídeo, linhas em `docs/licencas.csv` e diário com os valores ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- Grão-Presa e o Gigante (só tabela: investida, pancada dos dois lados, armadura) entram com as fases deles.
- Música e câmera própria da luta de chefe.

## Diário
### 25/12/2026: a luta do Mestre Sombra jogada (o Claude no PC, sem o Felipe)
- Passo 1: compila sem erro na 5.8.4.
- Passos 2 a 4 e 6: `Tools/montar-pc07.py` monta o Mestre, a estrela, a fumaça, a barra com o nome, o ensaio do
  Feiticeiro e o mapa `L_PatioMestre` (cópia do pátio do PC-02, no lugar do `L_Treino`). O Mestre ainda é o Manny, com
  capuz, mantelete e faixa modelados por script no Blender. O MetaHuman de capuz fica para depois do PC-02.
- Mudou do passo 2 em diante: a fumaça, o som e o gesto de cada etapa saem do C++ (`EfeitoDeSumir`, `SomDeSumir`,
  `MontagensDasEtapas`), e não de Blueprint, para o Blueprint continuar só como cola.
- Passos 5 e 6: `Tools/testar-pc07-no-play.py`, jogado por script: 39 conferências, 0 falhas. A lista do passo 5 está
  toda lá, com a fuga no lugar da finalização (PC-13).
- Defeitos achados jogando e corrigidos:
  - a roupa caía no chão: a peça só se prendia ao osso quando a fase entrava inteira no mundo; agora, sempre que nasce;
  - a estrela parava no ar, nos cartões de fogo dos braseiros;
  - o grito só fazia o Long escorregar: a subida do empurrão foi de 300 para 550, e agora ele voa;
  - encostado no muro do lado, metade da tela ficava preta: dois limites invisíveis seguram a luta a 4 m dele;
  - o nome do chefe sumia sobre o reflexo do fogo: a letra ganhou contorno escuro (depois deste vídeo).
- Ensaio com outra janela na frente: a propriedade `bPausarSemFoco` do modo de luta virou o comando
  `pds.PausarSemFoco 0`, porque trocar o valor do Blueprint por script não chega ao jogo já aberto.
- Valores da tabela: nenhum mudou. O robô do vídeo defende pouco e precisou de 1 a 5 socorros de vida por luta (3
  gravações): quem só ataca perde. Falta o Felipe jogar para dizer se está cruel no Normal.
- O grito alcança 2,5 m e o chute joga o Mestre a uns 5,4 m: jogando sozinho, quem o empurrou para os 50% com um chute
  quase nunca leva o empurrão. Não mudei; decidir jogando.
- 60 fps: quatro medidas de 8 s, sem teto, no ensaio em janela: média de 9,1 a 10,4 ms; o 1% mais lento, de 12,3 a 20,8
  ms. Na última, 7 quadros de 744 passaram de 17,5 ms, seis deles juntos em meio segundo. Não achei a causa: medir de novo
  no executável do PC-08.
- Repetidos depois das mudanças: PC-03 (20 conferências), PC-04 (18), PC-05 (14) e PC-06 (26), 0 falhas. Núcleo: 5656, 0 falhas.
- Vídeo: `docs/img/pc-07/mestre-sombra.mp4` (105 s), com o Long jogado por um robô (`Tools/gravar-pc07.py`). Neste mapa de
  ensaio, a câmera da cena final é do roteiro, copiada da câmera da fase.
- Os ensaios regravaram o progresso salvo desta cópia de desenvolvimento (`Saved/SaveGames`).
- Na diversão e no visual: a luta ganhou um rosto. O sumiço obriga a virar de costas no meio do combo, a barra e o nome
  dão peso de chefe, e a fuga na fumaça deixa a história aberta.
- Falta o Felipe ver o vídeo e aprovar.

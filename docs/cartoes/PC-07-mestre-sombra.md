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
(o PC escreve aqui)

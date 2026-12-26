# PC-13: os chefes das fases

**Objetivo:** os quatro chefes lutam em etapas e cada luta termina como a história manda. Aos 50% da vida cada um
grita (intocável, joga longe quem está perto), fica mais rápido e ganha golpes novos. O Mestre Sombra foge numa bomba
de fumaça; a Grão-Presa morre e pode ser finalizada; o Gigante da Cisterna, de pedra, não sangra e se rende; o
Feiticeiro se transforma no Feiticeiro liberto, que no fim ergue uma proteção que só o Golpe Conjunto quebra.
**O que o Felipe vê:** vídeo de 3 a 4 min com as quatro lutas encurtadas (ensaio no `L_Treino`, vida baixa): a fúria
de cada um, a fuga, a finalização da Grão-Presa, a rendição do Gigante, a transformação e o Golpe Conjunto com dois
monges, e o mesmo Conjunto no solo (o outro monge entra).
**Teto de tempo:** 10 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-07 (Mestre Sombra) e PC-12 (finalizações) fechados. As arenas de cada fase ficam para os cartões
das fases (o Pátio e as outras três em blocos cinzas); aqui basta o `L_Treino`.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `Data/Chefes.csv` (lida no Play): quando muda (`FuriaEm`), grito (tempo, raio, empurrão), rapidez, investida e
  arremesso na fúria, golpes da fúria, corpo (`carne`, `pedra`, `sombra`) e fim (`morre`, `foge`, `rende`,
  `renasce`), com os tempos de fuga e transformação, a segunda vida e onde sobe a proteção.
- `Data/GolpesDosChefes.csv` (mesmas colunas da `Golpes.csv`, lida junto): rasteira do Mestre Sombra; salto e
  retalho da Grão-Presa; pisada e pedra arremessada do Gigante; raio do Feiticeiro.
- Núcleo `Nucleo/PDSChefe.*`, testado (513 conferências): leitura conferida, etapas (normal, gritando, fúria,
  transformando, protegido, fugindo, rendido, vencido), piso de vida (quem não morre por golpe fica em 1; a proteção
  em 15%), perfil e golpes da fúria, corpo por etapa (o liberto vira carne) e o Golpe Conjunto (dois monges de chi
  cheio a até 9 m, apertando o poder com até 0,4 s de diferença; sozinho, só contra a proteção).
- Núcleo `Nucleo/PDSSangue.*`: pedra solta lascas sem mancha e nunca perde parte; sombra solta fumaça sem mancha.
- `APDSInimigo`: roda as etapas (mesmo com a IA desligada, para ensaiar), evento `AoMudarEtapa(Etapa)` e
  `GetEtapaDoChefe` para animação, som e interface; grito joga os monges longe; fuga some com o chefe; rendição o
  deixa ajoelhado (sai da luta sem morrer); a proteção enche o chi dos monges.
- `UPDSComponenteCombate`: piso de vida (o golpe que mataria derruba), proteção (golpe bate e não tira, `AoReceber`
  com dano 0 e "aguentou"), `bPodeFicarTonto`, `MontagemDoConjunto`. Apertar o poder com o chi cheio tenta o Conjunto.
- `UPDSSubsistemaLuta`: lê `Chefes.csv`, junta os pedidos do Conjunto, evento `AoGolpeConjunto(A, B, bSolo, Centro)`
  e a explosão 1,2 s depois em todos os inimigos a até 25 m.
- `UPDSComponenteSangue`: `TipoDeCorpo`, `EfeitoDasLascas` e `EfeitoDaFumaca`.
- **Mudou do PC-07:** o Mestre Sombra não fica mais tonto nem é finalizado: com a vida no fim, ele foge (a história
  do capítulo 1). Conferir isso no lugar do passo de finalização do PC-07.

## Passos
1. Compilar com o editor fechado. Erro: corrigir no C++ e anotar o que o conferidor deixou passar.
2. Blueprints (filhos de `APDSInimigo`): `BP_GraoPresa` (`graoPresa`), `BP_Gigante` (`gigante`), `BP_Feiticeiro`
   (`feiticeiro`, `ClasseDosInvocados` = `BP_Sombra`). Malhas: MetaHuman com armadura para a Grão-Presa (fera de
   armadura com lâminas e presas, olhos acesos); o Gigante é pedra e osso (escultura no Blender sobre o esqueleto da
   Epic, escala 1,75); o Feiticeiro de manto, com o corpo de sombra (material translúcido com fumaça) na etapa 1 e o
   corpo inteiro na 2.
3. Montagens de cada golpe da tabela e da fúria, grito, transformação, fuga (bomba de fumaça), rendição (ajoelhar e
   abrir o caminho), proteção (mãos erguidas, esfera de energia). Ligar as de etapa no `AoMudarEtapa`; a `ABP` lê
   `GetEtapaDoChefe` (rendido: ajoelhado; não tocar a morte). Com a cena final, o `AoMudarEtapa` da fuga e o da
   rendição só saem quando a cena acaba (a fumaça e o ajoelhar não atropelam a montagem da cena); a etapa já muda
   antes, então a `ABP` não deve trocar de pose pela etapa enquanto `EstaNaCenaFinal`. O rendido não segura os
   monges (a cápsula deixa passar).
4. Projéteis: `Projeteis["pedra"]` → `BP_Pedra` (pedra que gira, poeira ao bater); `Projeteis["raio"]` → `BP_Raio`
   (raio rápido, luz forte e curta).
5. Efeitos: `NS_Grito` (onda de ar e poeira), `NS_Lascas` (Gigante), `NS_FumacaDoFeiticeiro`, `NS_Protecao`
   (acende quando um golpe bate nela), `NS_Transformacao`, `NS_GolpeConjunto` (Shen ergue a coluna de pedra, Long a
   incendeia, a explosão toma a arena). Som para cada um; tremor de câmera no grito, na pisada e no Conjunto.
6. Golpe Conjunto: `MontagemDoConjunto` no `BP_Long` e no `BP_Shen`. A câmera do diretor já fecha nos dois enquanto
   o Conjunto dura (2 s) e volta ao grupo (código, 16/12/2026); o Blueprint só põe o tremor. No solo (`bSolo` no
   `AoGolpeConjunto` do subsistema), o Blueprint põe ao lado do monge um ator só de cena com a malha do outro monge
   (o que ninguém escolheu), sem controle e sem combate, toca nele a `MontagemDoConjunto` e o tira no fim (2 s).
7. Interface: a barra do chefe troca de cor na fúria; "PROTEGIDO" na barra quando a proteção sobe, com a dica "Golpe
   Conjunto!" e o chi dos monges cheio. Com a proteção de pé, o chi de todos volta a encher a cada 3 s (código).
8. Conferir jogando no `L_Treino` (vida dos chefes baixa para ensaiar):
   - aos 50% cada um grita, empurra quem está perto, fica mais rápido e usa os golpes novos (o empurrão é só um
     impulso, sem reação de golpe: se o monge voar parado ou socando no ar, anotar no diário: a nuvem faz a reação);
   - o Mestre Sombra foge na fumaça e conta como vencido (sem tonto, sem finalização);
   - a Grão-Presa fica tonta com 10%; agarrá-la tonta abre o Quebra-Couraça (PC-23) no lugar da finalização, e os
     pontos da finalização vão para quem agarrou;
   - o Gigante solta lascas (com o sangue desligado também), não perde parte e se ajoelha no fim; a fase continua;
   - o Feiticeiro some e chama Sombras, transforma-se (6 s, intocável), volta com a vida cheia e sangrando, chama
     de novo, ergue a proteção aos 15%; golpe nenhum passa; o Conjunto com dois monges o derruba e queima;
   - sozinho, o Conjunto só sai contra a proteção;
   - com a proteção de pé, gastar o chi (Fúria ou poder) e ver o chi voltar cheio em até 3 s;
   - 60 fps no pior momento (Feiticeiro, 4 Sombras invocadas, 4 monges).
9. Vídeo (1920×1080, 60 fps) em `docs/img/pc-13/chefes.mp4`.

## Regras
- **Originalidade:** os chefes são nossos (bíblia, seção 7). Nada de feiticeiro, fera ou gigante de Mortal Kombat
  (nem quatro braços, nem chifres, nem nomes de lá). O Golpe Conjunto é Dragão e Montanha, nosso.
- Realismo: o grito é ar e poeira, não desenho; o Gigante pesa (passo que treme, poeira que cai do teto).
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 8 passam, jogando.
- Vídeo e diário com os números ajustados (`Chefes.csv` e `GolpesDosChefes.csv`).
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- Arenas de cada chefe nos mapas das fases 2 a 4 (com as armadilhas da bíblia), finalização própria de cada chefe,
  Fúria de um jogador só (LT + RT), cenas da história entre as etapas.

## Diário
- **25/12/2026, noite, sem a Unreal (o PC estava com o Detonauto).** Só os corpos dos três chefes que faltavam, feitos e vistos no Blender;
  nada entrou na Unreal.
  - Grão-Presa (`vestir.py quem=presa`): couraça, ombreiras, lâminas nos punhos e máscara de fera em ferro, com quatro presas de osso.
  - Gigante da Cisterna (`quem=gigante`): umas 200 pedras soltas, cada uma presa a um osso só, com limo por cima, costelas de osso e o
    selo dos mestres aceso no peito.
  - Feiticeiro (`quem=feiticeiro`): alto, túnica em farrapos até a canela, mantelete comprido e um leque de ossos atrás da cabeça.
  - `Tools/montar-trajes.py` já conhece os três; a linha está em `docs/licencas.csv`.
  - **Falta:** as animações dos golpes e das etapas, os efeitos e sons, a pedra e o raio, o corpo de sombra da etapa 1 do Feiticeiro, a
    barra que muda de cor, a montagem do Golpe Conjunto; montar, testar e gravar.
- **25/12/2026, mais tarde, ainda sem a Unreal.** Escrito o resto do cartão; nada foi compilado, montado nem jogado.
  - Poses dos golpes, das etapas e do Golpe Conjunto (22 movimentos, vistos em foto no Blender), nove sons, a pedra e a coluna
    (`Tools/blender/pedras.py`) e as partes cortadas da Grão-Presa e do Feiticeiro (o Gigante não perde parte).
  - C++: a coluna do Conjunto (`APDSColunaDoConjunto`), o monge só de cena no solo, a esfera da proteção que acende e soa quando um golpe
    bate nela, o corpo de sombra do Feiticeiro, o aviso PROTEGIDO e as cores da barra, o tremor no grito e no Conjunto.
  - O empurrão do grito agora espera o gesto se abrir (`EstouroDoGrito`): antes o monge voava no primeiro quadro, com a boca fechada.
  - `Tools/montar-pc13.py`, `Tools/testar-pc13-no-play.py` (`graoPresa`, `gigante`, `feiticeiro`, `conjunto`) e `Tools/gravar-pc13.py`.
  - **Falta:** compilar, montar os trajes dos três e o resto, testar, ajustar o que não ficar bom e gravar. Os 60 quadros por segundo com
    quatro monges e o Feiticeiro ainda não têm teste.
- **26/12/2026, com a Unreal.** Montado, testado e gravado: `docs/img/pc-13/chefes.mp4` (3 min 23 s, os quatro chefes).
  - `graoPresa` 34/0, `gigante` 29/0, `feiticeiro` 41/0, `conjunto` 6/0; núcleo 6294/0.
  - **Tiro do inimigo:** a pedra do Gigante saía da mão dele, a 238 cm, e passava por cima de todos. Agora o tiro converge para a frente
    de quem atira, na altura do monge que está ali (`SubidaDoTiro`, teto de uns 35 graus). Não persegue: quem sai da frente escapa. Vale
    também para a caveira e a flecha.
  - **Fumaça do Feiticeiro:** nascida junto com ele, não ligava. Agora liga no primeiro quadro.
  - **Som:** lâmina no Gigante bate como pedra.
  - No teste: o salto da Grão-Presa só avança na janela do acerto; com 1 de vida o Feiticeiro se transformava antes do soco.
  - O gravador espera cada etapa em vez de contar segundos. A vida dos chefes é encurtada só para o vídeo.
  - **O que mudou:** cada chefe pede uma luta diferente e o Conjunto fecha a última; as almas verdes e as pedras soltas dão a cara de cada um.
  - **Falta:** 60 quadros por segundo com quatro monges e o Feiticeiro, o executável, ouvir os sons e o Felipe aprovar.

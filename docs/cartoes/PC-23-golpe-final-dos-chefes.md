# PC-23: o golpe final de cada chefe

**Objetivo:** cada chefe acabar com uma cena curta, bonita e jogada, do jeito que a história manda. A câmera fecha,
um botão acende sobre o monge pouco antes do tempo, e apertar na janela faz o monge fazer aquele pedaço da cena.
Errar não trava nada: sai o pedaço de falha e a cena segue. O que muda são os pontos, a nota de estilo e a beleza.
- **Mestre Sombra, Atrás da Fumaça:** soco, chute, agarrar. Os monges quase o alcançam; ele foge do mesmo jeito.
- **Grão-Presa, Quebra-Couraça:** agarrar, soco, soco, chute. Entra no lugar da finalização do monge quando ela fica
  tonta, e conta como finalizada para os finais.
- **Gigante da Cisterna, Acalmar o Guardião:** só defesa, três vezes. Os monges seguram as pancadas até ele ajoelhar.
- **Feiticeiro liberto, O Último Sopro:** depois que o Conjunto quebra a proteção. Soco, chute, soco, chute e poder,
  com os passos alternando entre os monges.

**O que o Felipe vê:** vídeo de 90 s com as quatro cenas, uma perfeita e uma com erros.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-13 (chefes por etapas) e PC-12 (finalizações) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSGolpeFinal.*`, testado (782 conferências): leitura de `Data/GolpesFinais.csv` (recusa passos
  fora de ordem, janelas encostadas e passo fora da cena), o aviso 0,5 s antes, a janela, o vacilo por monge no
  cooperativo (botão errado ou cedo demais perde aquele passo, os outros ainda podem acertar), os passos que alternam
  e os pontos (por passo e o bônus da cena perfeita).
- `APDSInimigo`: abre a cena na fuga, na rendição, quando o Conjunto quebra a proteção e no lugar da finalização da
  Grão-Presa; a montagem `MontagemDaCenaFinal` com seções `Acerto1`, `Falha1`, `Acerto2`...; os eventos
  `AoCenaFinal`, `AoBotaoDaCena`, `AoPassoDaCena` e `AoVacilarNaCena`; `GetNomeDaCenaFinal`.
- Subsistema da luta: lê a tabela e repassa os botões dos monges para a cena (`CenaFinalRodando`). Com a cena
  rodando, nenhum botão vira golpe e ninguém anda.
- Combate: `EntrarNaCena` (para, larga o golpe, fica intocável).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_BotaoDaCena`: o ícone do botão sobre o monge no `AoBotaoDaCena` (Monge nulo: sobre todos), anel que fecha
   até o centro da janela, verde no acerto, vermelho no vacilo. O nome da cena no alto (`GetNomeDaCenaFinal`).
   Antes do `WBP_BotaoDaCena` e das montagens, a cena é 3 a 4 s com todos parados e sem aviso: é o esperado, não erro.
3. Câmera: o diretor já fecha entre o chefe e os monges enquanto a cena roda e volta ao grupo no fim (código,
   16/12/2026; `AproximarNoFoco` 0,55 em 0,4 s, no `PDSDiretorDaFase.cpp`). Conferir se fica bonito e anotar o
   ajuste no diário. Câmera lenta leve só no último passo, se ficar bonito (anotar no diário: a nuvem faz).
4. Montagens dos quatro chefes com as seções de acerto e de falha (pode começar com poses-chave e melhorar depois),
   e nos monges, no `AoPassoDaCena`, o golpe do passo (soco, chute, agarrar, defesa, poder).
5. Conferir jogando:
   - solo e com 2 monges, cada uma das quatro cenas, uma perfeita e uma errando tudo: a história segue igual;
   - a Grão-Presa tonta agarrada abre a cena em vez da finalização comum, e conta como finalizada;
   - no Feiticeiro com 2 monges, só o dono do passo consegue acertar; no solo, o único monge faz todos os passos;
   - a cena abre com todos de pé (quem estava caído, no ar ou defendendo levanta), e os pontos do Quebra-Couraça
     vão para quem agarrou;
   - no Acalmar o Guardião, quem já segurava a defesa quando a cena abriu solta e aperta no tempo (só o aperto
     conta);
   - um monge que entra ou volta com a cena rodando fica parado e intocável até ela acabar;
   - apertar o botão errado deixa o colega ainda acertar;
   - nenhum inimigo comum acerta os monges durante a cena;
   - as janelas (0,3 s antes e depois da marca; 0,35 s no Gigante) estão justas mas possíveis no controle e no
     teclado;
   - no Feiticeiro, o primeiro botão só acende depois que o Conjunto acaba (o primeiro passo é em 1,4 s da cena).
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-23/golpes-finais.mp4`.

## Regras
- **Originalidade:** cenas, nomes e formas são nossos; nada de sequência de botões, golpe ou visual de outro jogo.
- Nada pago. Animação feita por IA só com a aprovação do Felipe e a marca `gerado_por_ia`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando.
- Vídeo e diário com os números ajustados (tempos dos passos, janelas, pontos).
- Em uma linha no diário: as cenas dão vontade de acertar tudo, ou atrapalham o ritmo?

## Diário
(o PC escreve aqui)

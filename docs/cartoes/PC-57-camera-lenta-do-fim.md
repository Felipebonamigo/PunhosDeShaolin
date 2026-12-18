# PC-57: câmera lenta do fim

**Objetivo:** o golpe que derruba o chefe merece ser visto. Quando o chefe cai (morto, rendido ou fugindo), o mundo
fica quatro vezes mais lento, a câmera sai do grupo, chega perto dele e dá uma volta de 70° em torno, e volta ao
grupo em 2,4 s; só então a fase segue (resultado, cena). O último inimigo de cada arena ganha uma câmera lenta curta
(0,9 s), sem mexer a câmera. Tudo entra e sai suave. Com "câmera lenta" desligada nas Opções, a câmera ainda dá a
volta, mas o mundo não fica lento.
**O que o Felipe vê:** vídeo de 40 s: a última Sombra de uma arena da fase 1 caindo devagar, e o Mestre Sombra
derrotado com a volta da câmera, até a tela de resultado.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-52 (câmera da arena) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSCameraLenta.*`: os dois tipos com os tempos, o ritmo do mundo, a volta e a aproximação; o peso
  que sobe e desce suave; a do chefe passa por cima da curta, a curta não interrompe a do chefe. 4189 conferências.
- `APDSDiretorDaFase`: `bCameraLentaNoFim`, `QuandoChefeCair` (ligado no `AoChefeCair` do subsistema), a curta no
  "caminho livre", a mistura da câmera do grupo com a volta em `MoverCamera`, o relógio em tempo real
  (`FApp::GetDeltaTime`), a fase segurada durante a do chefe, e o mundo devolvido ao ritmo normal no fim e no
  `EndPlay`. Não briga com a câmera lenta da esquiva nem da finalização: se outra já deixou o mundo lento, esta só
  mexe a câmera.
- Revisão: o relógio dela anda também com o resultado e o santuário abertos (o mundo não fica lento neles), e a
  curta do "caminho livre" não vem logo depois da do chefe.
- Revisão de 18/12/2026, já no código: a lenta de um lutador (aparo, esquiva perfeita, Sombra finalizada) que acaba
  antes da do chefe devolve o mundo ao diretor, e o resto da volta segue lento (antes, ficava em ritmo normal);
  durante a volta os monges continuam presos à arena e ao grupo (sem a lenta nas Opções, saíam por 2,4 s e voltavam
  num tranco); a volta para antes da parede (varredura no canal Camera, do chefe para fora); o centro dela é o chão
  embaixo do chefe, não o do grupo.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Jogar a fase 1 até o chefe: conferir que a volta não entra em parede (ela para antes de bater; se ficar colada
   demais no chefe, diminuir a volta ou aproximar menos em `DadosDaCameraLenta` e anotar aqui); que a tela de
   resultado só vem depois; que o som também fica lento (se não ficar, é a classe de som sem "Apply Time
   Dilation"? anotar). No Mestre Sombra, a cena final "Atrás da Fumaça" abre quando ele toca o chão, com a volta
   ainda rodando: ver se a mistura da volta com o foco da cena fica boa no vídeo (vale o mesmo para o Gigante).
3. A finalização no chefe não acontece com os dados de hoje (a Grão-Presa troca pela cena dela; os outros chefes
   não ficam tontos). Conferir em vez disso: um aparo ou uma esquiva perfeita no golpe que derruba o chefe, e um
   companheiro finalizando uma Sombra no mesmo instante: o resto da volta segue lento, e no fim o mundo sempre
   volta ao normal. Nenhum Blueprint chama `Set Global Time Dilation` (o diretor reescreve o ritmo a cada quadro,
   e essa lenta não entraria na conta das outras).
4. Conferir com "câmera lenta" desligada: a volta acontece, o mundo não fica lento.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-57/camera-lenta.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências dos passos 2 a 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

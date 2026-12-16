# PC-27: cenas da história com legendas

**Objetivo:** as cenas do roteiro tocam na hora certa de cada fase, com legenda em baixo e quem fala. As cenas do
começo, da entrada do chefe e do fim param a luta; a da transformação do Feiticeiro (4.4) só põe legendas, e a luta
segue. Qualquer botão adianta a fala; segurar o agarrar (B) por 1 s pula a cena (um círculo enche). A cena 4.5 é a do
final da história (Disciplina ou Raiva).
**O que o Felipe vê:** vídeo de 90 s: a fase 1 com a 1.1 no começo, a 1.2 antes do Mestre Sombra e a 1.3 no fim; uma
fala adiantada com o soco e uma cena pulada segurando B. Animação de cena pode ser provisória (câmera parada nos
monges): o que se aprova aqui é a hora, o ritmo e a legenda.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (diretor da fase) e PC-09 (menu e fases) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSHistoria.*`, testado (965 conferências): leitura das tabelas, que cena toca em cada momento,
  tempo de leitura por letra, adiantar com mínimo na tela, pular segurando.
- `Data/Cenas.csv` (18 cenas, do prólogo aos dois finais) e `Data/Falas.csv` (as falas, **rascunho**: o Felipe
  aprova o texto; mudar a tabela não pede compilar).
- `APDSDiretorDaFase`: `bTocarCenas`, `AoComecarCena(Cena, Titulo)`, `AoFala(Quem, Texto, Duracao)`,
  `AoFimDaCena(Cena, bPulou)`, `EstaNaHistoria`, `GetFracaoDoPular`. A onda do chefe espera a cena; a próxima fase
  espera a cena do fim.
- `UPDSSubsistemaLuta::HistoriaRodando` e `ApertarNaHistoria`; o lutador não anda nem golpeia durante a cena.
- Revisão de 16/12/2026, já no código: cada cena começa com `bCenaComCameraPropria` desligado (numa sequência de
  cenas do mesmo momento, a câmera própria de uma não vale para a seguinte); a pose de levantar o companheiro não
  fica congelada na cena; a Fúria não se gasta na cena; nenhuma dica aparece por cima da cena (a da tela some).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Legenda`: faixa embaixo, nome de quem fala (`GetNomeDeQuemFala(Quem)`, de `Data/QuemFala.csv`) na cor do
   personagem (Long, Shen, Wu, Kuro, Feiticeiro, almas),
   texto em até duas linhas, e o círculo de "segure B para pular" quando `GetFracaoDoPular` > 0. Escuta `AoFala` e
   `AoFimDaCena` do diretor. Respeita o tamanho de texto das opções, se houver. Sem pegar foco nem usar o modo
   UIOnly: os botões chegam pelo lutador.
3. No `BP_DiretorDaFase`, `AoComecarCena`: tocar o Level Sequence `L_Cena_<id>` (ponto vira traço baixo: "1.2" →
   `L_Cena_1_2`) se existir; sem ele, uma câmera lenta e próxima nos monges. `AoFimDaCena` para a sequência.
   Quando a cena tem câmera própria (a sequência ou a câmera próxima), ligar `bCenaComCameraPropria` no diretor ao
   começar: sem isso, o diretor leva a câmera do grupo para o lugar da cena a cada quadro e briga com a sequência.
   O C++ o desliga no começo de cada cena e no fim da história. Tocar câmera só se
   `UPDSSubsistemaLuta::HistoriaRodando()` (na 4.4 é falso: a luta segue e a câmera do diretor manda; a sequência
   brigaria com ela). Para esconder o HUD, o mesmo `HistoriaRodando()`, não o `EstaNaHistoria` (verdadeiro na 4.4).
   Ligar `AoComecarCena`, `AoFala` e `AoFimDaCena` no `BeginPlay`, sem Delay: o diretor toca a primeira cena no
   primeiro quadro, e quem ligar depois perde a 1.1. A duração da cena é a soma das falas: a sequência mais curta
   fica parada no último quadro ("pausar no fim") até a legenda acabar. A conferir: a sequência para com o jogo
   pausado (senão a imagem anda e a legenda fica).
4. Sequências provisórias só para 1.1, 1.2 e 1.3 (as outras ficam com a câmera padrão até a etapa de cenas).
5. Conferir jogando:
   - a 1.1 toca ao abrir a fase 1, e a dica do começo só aparece depois dela;
   - a 1.2 toca quando a onda do chefe começa, e os inimigos só entram quando ela acaba;
   - a 1.3 toca no fim, e a fase 2 só abre depois dela;
   - um botão na primeira fração de segundo não pula a fala; depois, adianta;
   - segurar B por 1 s pula a cena e as seguintes do mesmo momento (2.1 e 2.2, por exemplo; no prólogo, pular a 0.1
     leva a 0.2 e a 1.1 junto: anotar no diário se isso incomodar);
   - durante a cena, nenhum monge anda, pula ou golpeia; o agarrar segurado não agarra ninguém depois;
   - na fase 4, a 4.4 aparece durante a transformação com a luta seguindo, e a 4.5 é a do final certo;
   - `bTocarCenas` desligado: a fase roda sem cena nenhuma (e o resultado sai sem destaques: a tabela deles é lida
     junto com as cenas);
   - numa fase com duas cenas seguidas (2.1 e 2.2), a câmera volta ao grupo na segunda quando ela não tem câmera.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-27/cenas.mp4`.

## Regras
- Nada pago. As falas são rascunho: não gravar voz antes de o Felipe aprovar o texto.
- Sem nome, personagem ou cena copiados de outro jogo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

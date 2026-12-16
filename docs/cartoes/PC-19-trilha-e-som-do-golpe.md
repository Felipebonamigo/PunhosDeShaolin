# PC-19: a trilha que acompanha a luta e o som do golpe

**Objetivo:** o jogo soar tão bem quanto parece (bíblia, seção 10). A trilha é uma peça em 5 camadas que tocam
juntas: a base sempre; a percussão entra quando a luta esquenta; a tensão no cerco ou com um monge quase morto; o
chefe tem a sua; a Fúria a sua. Sobem rápido e descem devagar. O golpe soa em camadas (impacto, pano, osso, voz) com
volume e tom pelo peso, sem repetir a mesma variação duas vezes seguidas, e quem bate grita (kiai).
**O que o Felipe vê:** vídeo de 90 s com som, no Pátio do Templo: a música crescendo da calma para a luta, a tensão
no cerco, a Fúria, e a luta contra o Mestre Sombra; os golpes leves e pesados soando diferentes.
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (fase inteira) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSSom.*`, testado (703 conferências): o volume-alvo de cada camada pela situação da luta, a
  subida (0,5 s) e a descida (3 s), as camadas do som do golpe, o kiai (especial sempre, comum 1 a cada 3) e o
  sorteio sem repetir.
- `UPDSComponenteSom` (componente `Som` no `APDSLutador` e no `APDSInimigo`): listas de sons por camada
  (`ImpactoDePancada`, `ImpactoDeCorte`, `ImpactoDeFogo`, `Bloqueio`, `Pano`, `Osso`, `VozDeDor`, `VozDeMorte`,
  `Grito`) e `TomDaVoz`.
- `UPDSComponenteTrilha` (componente `Trilha` no `APDSDiretorDaFase`): as 5 camadas (`Base`, `Percussao`, `Tensao`,
  `Chefe`, `Furia`), lendo a luta a cada quadro; `TocarVitoria` ao concluir a fase.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Sons do golpe, de fonte grátis com licença anotada em `docs/licencas.csv` (por exemplo, os pacotes gratuitos da
   Sonniss e o Freesound em CC0), no repositório de arte: 4 a 6 variações por lista. Ligar as listas no `BP_Long`,
   `BP_Shen` e nos inimigos; vozes de cada lutador com `TomDaVoz` próprio.
3. A trilha do Pátio em 5 camadas do mesmo tamanho (2 a 3 min, em laço): base (cordas e flauta), percussão (taiko e
   tambores do templo), tensão (cordas graves), chefe (metais e coro) e Fúria (percussão rápida). Fonte grátis com
   licença, ou feita por IA **só com o Felipe aprovando** (marcar `gerado_por_ia`). Nada pago sem aprovação.
4. Cada camada em laço, na `ClasseDaMusica` (o volume das opções vale), com Virtualization Mode: Play When Silent,
   Priority 4 e "Bypass Volume Scale for Priority" (a camada quase muda não é a primeira cortada quando faltam vozes,
   e o jogo não a recomeça: ela voltaria fora do compasso).
   Ligar no `BP_DiretorDaFase` do Pátio. Os sons do golpe na `ClasseDosEfeitos`, com uma concorrência
   (`SC_Golpe`: até 16 vozes, parar a mais baixa) para a trilha e as vozes não serem cortadas. O jogo já toca no
   máximo um som por lista a cada quadro e não repete a variação nem entre inimigos diferentes.
5. Conferir jogando:
   - sem inimigo, só a base; inimigo na tela traz meia percussão, e o golpe a completa em meio segundo; 6 s sem
     golpe, ela volta à metade;
   - 5 Sombras na tela, ou um monge com menos de 30% de vida, trazem a tensão;
   - a Fúria e o chefe trazem as camadas deles (a do chefe sai no golpe que o vence); vencer a fase deixa só a base;
   - soco leve e chute forte soam diferentes (osso e tom mais grave no forte); defesa só faz o tranco;
   - a mesma variação nunca toca duas vezes seguidas; o grito não cansa (1 a cada 3 golpes);
   - 60 fps com 4 monges e 8 inimigos lutando.
6. Vídeo (1920×1080, 60 fps, com som) em `docs/img/pc-19/trilha.mp4`.

## Regras
- **Originalidade:** nenhuma música, tema ou grito de outro jogo ou filme, nem "parecido de propósito".
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando e ouvindo.
- Vídeo e diário com os números ajustados (tempos de subida e descida, limiares).
- Em uma linha no diário: o que isto mudou na diversão.

## Diário
(o PC escreve aqui)

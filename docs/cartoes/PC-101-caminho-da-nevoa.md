# PC-101: o puzzle do Bambuzal, o caminho da névoa

**Objetivo:** o segundo puzzle da campanha (`docs/historia-longa.md`, seção 9). Três trilhas iguais; só numa as lanternas balançam contra o
vento. A trilha errada dá num bando de lobos e devolve o grupo ao começo.
**O que o Felipe vê:** vídeo de 45 s: o grupo erra uma vez, luta com os lobos, repara nas lanternas e acerta.
**Teto de tempo:** 5 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-83 (o Bambuzal) e PC-99 (o portão, que já tem a dica e o tempo).

## Passos
1. Regra no núcleo, com teste visto falhar: qual trilha é a certa (sorteio de `GetAleatorio()`), errar, acertar, a dica aos 40 s e a
   abertura aos 90 s. O tempo e a dica são os mesmos dos sinos (`Nucleo/PDSSinos.h`): separar o que for comum, sem copiar.
2. Na ponte: três bocas de trilha numa clareira, as lanternas balançando com o vento e contra ele.
3. Com quatro jogadores, vale a trilha onde entrar o primeiro; o limite do grupo já segura os outros.
4. Testar com 1 e 4 jogadores, gravar.

## Critério de pronto
- Um jogador sozinho resolve; sem ninguém resolver, o caminho abre aos 90 s, sem o prêmio.
- A diferença das lanternas se vê parado, na tela inteira com quatro jogadores, e também com as opções de acessibilidade ligadas.
- Errar chama no máximo dois bandos; o terceiro erro só devolve ao começo.

## Diário
26/12/2026: passo 1 feito com o PC ocupado: `Nucleo/PDSNevoa.h`, com teste visto falhar. Os tempos são os do `PDSSinos.h`.
27/12/2026: passo 2 escrito com o PC ocupado, sem compilar. O ator é o `PDSCaminhoDaNevoa`; as três bocas ficam a 23,5 m, entre os lobos que comem
(14 m) e a guarda do riacho (30 m). Lugar mudado: o de antes (50 a 62 m) cairia dentro da corrida dos troncos. Duas falas novas (cena 2.1c) dão a
pista. Teste em `Tools/testar-pc101-no-play.py`.
27/12/2026, com a Unreal: compilado, montado e jogado. As quatro partes do teste passaram com 0 falhas na primeira vez: a trilha certa abre com
prêmio, a errada devolve ao começo com dois lobos, o terceiro erro só devolve, o tempo abre sozinho e, com quatro, vale quem entra primeiro.
Falta o vídeo de 45 s e a conferência com as opções de acessibilidade.
27/12/2026, revisão pela imagem: com a câmera próxima do PC-100, só duas das três lanternas cabiam na tela, então não havia o que comparar.
- Um trecho de câmera mostra as três bocas de frente (giro de 82 graus, com o grupo junto e sem luta). O teste do núcleo mostrou que, em qualquer
  trecho virado, o grupo espalhado podia sair da imagem: a distância agora é refeita para o giro novo.
- Lanternas 1,6 vez maiores e com mais inclinação (14 a 32 graus, contra 9 a 23).
- A dica dos 40 s, além do brilho, faz a névoa da trilha certa rarear: não depende de cor nem de claridade.
- A névoa saltava para cinco vezes a densidade na hora de abrir (a constante não era a do componente). Corrigido.
- Nos testes, o analógico era convertido duas vezes pela câmera desde o `testar-pc12-no-play.py` de 27/12; com a câmera de frente, o monge do teste
  entrava na trilha vizinha. O jogo estava certo.
27/12/2026, fecho: acessibilidade conferida com os quatro (texto no maior tamanho, sem clarões, cores para daltonismo): as três lanternas ficam
na tela, entre as barras de vida e a legenda. Vídeo em `docs/img/pc-101/caminho-da-nevoa.mp4` (29 s). Falta só o Felipe ver.
- 27/12/2026: a acertar na arte, visto com a câmera nova: a margem de lá do riacho (3150) aparece como uma faixa branca com recorte em degraus,
  e às vezes uma folha de bambu passa diante da lente.

# PC-55: tela de carregamento

**Objetivo:** entre o menu e a fase (e de uma fase para a outra), em vez de a imagem congelar enquanto o mapa
carrega, uma tela com o nome da fase e uma frase de `Data/Carregamento.csv`: um pedaço da história que o jogador já
viu (nada do capítulo que vai começar) ou um conselho de jogo. A frase não repete a última e fica no mínimo o tempo
de ler (2,5 s a 7 s), mesmo que o mapa carregue antes. O menu carrega sem a tela.
**O que o Felipe vê:** vídeo de 30 s no jogo empacotado (no editor o MoviePlayer não roda): Novo jogo, a tela da
fase 1 com uma frase da história; depois Escolher fase → fase 3 duas vezes seguidas, com frases diferentes.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-44 (escolher fase) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSCarregamento.*`: lê a tabela (fase por número ou "todas", tipo "historia" ou "conselho"),
  sorteia entre as frases da fase e as de todas sem repetir a última, e dá o tempo mínimo (o tempo de ler das
  legendas, de 2,5 s a 7 s). O teste confere que toda fase de `Fases.csv` tem frase sua e que as marcas de botão são
  as das dicas. 4143 conferências.
- `Data/Carregamento.csv`: 28 frases, **rascunho** à espera do Felipe (as da história seguem o roteiro e só contam o
  que veio antes da fase).
- `UPDSInstanciaDoJogo`: `TelaDeCarregamento` (a classe do widget), `GetFraseDoCarregamento`,
  `FraseDoCarregamentoEDaHistoria` e `GetNomeDaFaseDoCarregamento`. Sorteia em `AbrirFase` e põe o widget no
  MoviePlayer no `PreLoadMap`. `Build.cs` ganhou MoviePlayer, UMG, Slate e SlateCore.
- Revisão de 17/12/2026, já no código: as frases da fase 1 que contam o começo da invasão saíam antes do prólogo
  mostrar: com o prólogo ainda por ver (Novo jogo, fora da fase avulsa), só saem as frases de todas as fases. O
  Desafio do Dia e o dos Quatro abrem o mapa da Sobrevivência e mostravam a frase dela: a frase é sorteada de novo com
  a bandeira do desafio ligada, só entre as de todas, e o Recomeçar do desafio também olha as bandeiras
  (`EscolherFraseDeCarregamento` com `SoAsDeTodas`). 5545 conferências.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado). O MoviePlayer é módulo do motor
   (está no `Build.cs`), não plugin: não há nada a ligar no `.uproject`.
2. `WBP_Carregamento`: fundo escuro com uma imagem do cenário da fase (pode ser uma captura do próprio mapa), o
   nome da fase em cima, a frase embaixo (história em itálico, conselho com o ícone do monge), e um `Throbber` no
   canto. **Ler os getters uma vez no Event Construct** e guardar nos textos: o widget é desenhado fora da linha do
   jogo durante o carregamento, então nada de *binding* nem de animação que dependa do Tick. As marcas de botão
   ({poder}, {agarrar}...) trocam pelo desenho como na `WBP_Dica`.
3. No `BP_InstanciaDoJogo`, `TelaDeCarregamento` = `WBP_Carregamento`. O widget é da instância (Get Game
   Instance), não guarda mundo nem ator, e usa textura importada (não render target). A imagem sai de
   `GetFaseAtual` e das bandeiras do modo; as marcas de botão usam o jogador 0. O Recomeçar da sala de treino não
   tem tela. Todos os mapas `L_` entram na lista dos mapas empacotados.
4. Empacotar (Development) e conferir: a tela aparece ao abrir cada fase e na Sobrevivência; não aparece ao voltar
   ao menu; a frase muda de uma vez para a outra; com o mapa já em cache, a tela ainda fica o tempo de ler.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-55/carregamento.mp4`.

## Regras
- Nada pago. A imagem de fundo sai do próprio jogo (captura), sem asset novo.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam no jogo empacotado.
- Vídeo e diário.

## Diário
**25/12/2026, visto no executável do PC-08.** Na primeira abertura num PC, a placa prepara os shaders no meio do jogo: 250 nos 8
primeiros quadros, que levaram uns 5 s. A tela de carregamento é o lugar de esconder isso. Experimentar
`r.PSOPrecache.GlobalShaders=1` (prepara antes os de cálculo, que eram 211 dos 250) e só abrir a fase quando acabarem. Para medir
de novo como primeira vez: apagar o cache de shaders da placa, ou outro PC.

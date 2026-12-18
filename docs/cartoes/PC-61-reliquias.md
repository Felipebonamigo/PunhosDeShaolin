# PC-61: relíquias escondidas

**Objetivo:** dar motivo para olhar o cenário e contar a história que as cenas não contam. Duas relíquias em cada
fase da história, fora do caminho (atrás de um biombo, no alto de um telhado, no fundo de um beco): uma lanterna, uma
faixa, um diário, uma carta. Quem passa por cima guarda para o grupo; o HUD avisa o nome; fica no progresso (o novo
jogo não zera) e se lê no bestiário, numa aba "Relíquias", com "???" até achar. Achar as 8 dá a conquista "Guardião
da Memória" (agora são 35).
**O que o Felipe vê:** captura da aba "Relíquias" com 3 achadas e o resto "???"; vídeo de 15 s achando uma na fase 1.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-40 (bestiário), PC-08 (o Pátio) e PC-83, PC-84 e PC-85 (os mapas das outras fases, mesmo em blocos cinzas) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSReliquias.*`: a tabela, guardar sem repetir, contar por fase, a linha `reliquia.<id>=1` no
  progresso e a medida `reliquias` para a conquista. 4267 conferências.
- `Data/Reliquias.csv`: 8 relíquias, duas por fase. **Os nomes e os textos são rascunho à espera do Felipe**
  (cada um conta um pedaço do roteiro sem adiantar o capítulo seguinte).
- `UPDSInstanciaDoJogo`: `GuardarReliquiaAchada` (grava na hora), `TemReliquiaAchada`, `GetReliquias`,
  `GetReliquiasAchadas`, `GetTotalDeReliquias` e `AoAcharReliquia`.
- Ator `APDSReliquia` (`Id`, `SomDeAchar`, `Giro`, `bJaAchada`, o evento `AoSerAchada`): pega quando um monge vivo
  encosta; já achada num jogo anterior, fica apagada no lugar e não conta.
- Revisão: o `bJaAchada` já vale no BeginPlay do Blueprint; quem está em cima quando a fase começa pega na hora;
  o `Id` não diferencia maiúsculas, e um `Id` fora da tabela dá um Error no log e deixa a relíquia parada
  (`ReliquiaExiste`); um id que saiu da tabela sai do progresso. O "Elo Partido" virou "Elo Gasto" (não adianta
  a fuga do Feiticeiro).
- Revisão de 18/12/2026, já no código: a relíquia já achada (ou de Id fora da tabela) não gira mais (o tique era
  religado pelo BeginPlay do ator); quem reviveu ou levantou em cima dela pega (o tique tenta de novo a cada 0,25 s
  com quem está dentro).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Um `BP_Reliquia` filho de `APDSReliquia`, com uma malha simples para cada uma (da biblioteca gratuita já usada;
   linha em `docs/licencas.csv` se entrar algo novo), um brilho dourado e o material apagado para `bJaAchada`.
3. Pôr as 8 nos mapas (`Id` igual à tabela), duas por fase, fora do caminho mas dentro da câmera: o jogador tem que
   poder vê-la de relance. Anotar aqui onde ficou cada uma.
4. HUD: "Relíquia encontrada: <nome>" no `AoAcharReliquia`. Bestiário: a aba "Relíquias" com `GetReliquias` e
   "N de 8". Resultado da fase: "Relíquias 1 de 2" com `GetReliquiasAchadas(Fase)` e `GetTotalDeReliquias(Fase)`.
5. Conferir: achar, sair do jogo pelo menu e voltar (continua achada); novo jogo (continua achada, aparece apagada).
6. Captura e vídeo em `docs/img/pc-61/`.

## Regras
- Nada pago.
- Textos só entram como definitivos com o OK do Felipe.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As 8 no lugar e a conferência do passo 5 passa.
- Captura, vídeo e diário.

## Notas da montagem (revisão de 18/12/2026)
- Ids: `lanternaDoFestival`, `faixaDeKuro` (fase 1); `diarioDoBatedor`, `sementeVerde` (2); `placaDosMestres`,
  `correnteQuebrada` (3); `pincelDoFeiticeiro`, `cartaDeKuro` (4).
- Onde não pôr: depois da distância "fim" da fase (88, 98, 103 e 83 m: a fase conclui antes), fora das paredes das
  arenas e só dentro da arena do chefe (ela tranca na luta).
- Na tela de resultado, `GetReliquiasAchadas(GetFaseAtual())` conta as de sempre, não as desta partida: escrever
  "Relíquias 1 de 2 (no total)".

## Diário
(o PC escreve aqui)

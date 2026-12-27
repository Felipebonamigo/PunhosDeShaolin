# PC-104: finalizar usando o cenário

**Objetivo:** o pedido do Felipe de 26/12/2026: "Permita em alguns pontos usar o cenário para fazer uma finalização ou jogar os inimigos".
Jogar já existia (PC-07 e PC-16); entra a finalização no cenário e mais lugares para usar as duas coisas.
**O que o Felipe vê:** no vídeo do Bambuzal (`docs/img/pc-83/fase-2.mp4`), o Long finalizando nas estacas, nas raízes e no braseiro.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-12 (finalizações) e PC-16 (armadilhas) fechados.

## Como funciona
- Com o tonto a até 3,3 m da beira de uma armadilha que tenha linha na `Data/Finalizacoes.csv` (coluna `Lugar`), o botão de agarrar, parado
  ou para a frente, leva os dois até ela e o joga nela. Para trás e a de chi continuam as do monge, mesmo ali.
- Cinco lugares, cada um com a sua: Espeto de Bambu (estacas), Cara na Brasa (braseiro), Última Badalada (sino, que deixa tonto quem está em
  volta), Adubo Novo (raízes) e Fundo do Poço (espetos). Valem para qualquer monge (`Lutador` = `todos`); uma linha com o monge vence a de todos.
- Não vale em chefe: ele tem a cena dele.
- Nas estacas, nas raízes e nos espetos o corpo fica preso pelo peito. Os pontos, a câmera lenta e os cortes são os da tabela.
- Uma dica ensina na primeira vez que alguém fica tonto perto de um desses lugares.
- Onde: no Pátio, dois braseiros, o sino e duas estacas novas (ondas 3 e 4, que não tinham nada para usar); no Bambuzal, três estacas, três
  raízes e dois braseiros do acampamento.

## Critério de pronto
- `Tools/testar-nucleo.sh` com 0 falhas; `Tools/testar-pc104-no-play.py` (noLugar, regrasDoLugar, noBambuzal) sem falhas.
- Vídeo com pelo menos três finalizações diferentes no cenário, numa luta de verdade.

## Diário
**26/12/2026, noite.** Feito: a regra no núcleo (`EscolherNoLugar`, `PassoNoLugar`), a tabela com as cinco, a ponte, os pontos nas armadilhas
(`Tools/montar-pc104.py`, depois do `montar-pc16.py`), a dica e as duas estacas do Pátio. Não há animação nova: o par usa a do agarrão até
soltar e a do arremesso depois. Perto da beira do cenário os dois chegam de viés, para o monge não tapar o golpe.
- `regrasDoLugar`: 5 de 5. `noBambuzal`: 11 de 11, antes da última recompilação. `noLugar`: as 44 conferências das cinco passaram, mas a última
  rodada não chegou a escrever o veredito. `naFase` do PC-16, com as estacas novas: 7 de 7.
- Prender o corpo só tirando o peito da física não funciona: ele seguia a malha, que segue o quadril. Quem segura é um `UPhysicsHandleComponent`.
- Falta: repetir `noLugar`, `noBambuzal` e `quemCai` até o veredito; ver a dica na tela; o vídeo.

**26/12/2026, mais tarde.** Repetidos até o veredito: `noLugar` 44 de 44, `noBambuzal` 11 de 11 e `quemCai` (PC-16) 38 de 38. O vídeo é o
do PC-83, com três destas finalizações feitas no meio da luta. Falta ver a dica na tela e o Felipe aprovar.

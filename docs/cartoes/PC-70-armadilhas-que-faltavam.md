# PC-70: as armadilhas que faltavam

**Objetivo:** a bíblia (seção 8) deixava para depois cinco ideias de cenário. Agora estão nas regras e na ponte; falta
pô-las nos mapas, com malha, efeito e som, e sentir:
- **Escadaria do Templo** (fase 1): quem é jogado ou lançado nela rola escada abaixo, levando 5 a cada degrau. Andando,
  nada. O estilo é só do primeiro degrau (de quem jogou).
- **Troncos Rolando** (fase 2): de 9 em 9 s a encosta ronca (1,5 s de aviso) e um tronco rola de ponta a ponta em 2,5 s,
  derrubando quem estiver no caminho (22, monge ou inimigo).
- **Correntes Penduradas** (fase 3): o inimigo jogado nelas fica enroscado e tonto 2 s, pronto para a finalização (o
  chefe e o monge só ficam presos; o chefe, 1 s).
- **Vitral da Torre** (fase 4): quem é jogado nele leva um corte de 25 e o vitral se quebra (não volta).
- **Círculo do Ritual** (fase 4, arena do chefe final): de 10 em 10 s o círculo pulsa (2 s de aviso) e queima 25 quem
  estiver dentro, monge ou inimigo.
**O que o Felipe vê:** vídeo de 30 s com as cinco: um inimigo rolando a escadaria, o tronco atropelando três, um
inimigo enroscado nas correntes e finalizado, o vitral estourando, e o ritual pulsando na luta do chefe.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (o Pátio), PC-83, PC-84 e PC-85 (os mapas das outras fases, em blocos cinzas bastam; os blocos laranja marcam onde vão estas armadilhas) e PC-68 (quique) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSArmadilha.*`: colunas novas em `Data/Armadilhas.csv` (`PrendeNoVoo`, `Desce`, `Quebra`, `Rola`),
  `FracaoDoTronco`/`TroncoRolando`, e o golpe do relógio (`AcertoDoRaio`) com a natureza da linha. 4455 conferências.
- Ponte `APDSArmadilhaDoCenario`: a escadaria empurra para a **frente do ator** (`Rolar`), as correntes chamam
  `UPDSComponenteCombate::Enroscar`, o vitral chama `Quebrar` (esconde a malha, desliga a caixa e o tique), o tronco
  é o componente `Tronco` que anda de `InicioDoTronco` a `FimDoTronco` (esfera `RaioDoTronco`, um golpe por passada).
  O aviso do relógio toca `SomDoAviso` e a legenda `LegendaDoAviso`; o golpe, `SomDoRaio` e `LegendaDoGolpe`.
- Legendas novas em `Data/LegendasDeSom.csv`: `tronco`, `vidro`, `ritual`.
- Revisão de 18/12/2026, já no código: o tronco atropela numa caixa do tamanho dele, atravessada no caminho
  (`LarguraDoTronco`, meia-largura, 200 cm), e não mais num círculo de 1,8 m; quem morre no tronco também voa no
  sentido em que ele rola; a malha deita atravessada no caminho e gira no sentido certo, seja qual for o sentido de
  Início a Fim; `MontagemEnroscado` no combate (vazia: a de atingido); o pulinho da escada é `SubidaNaEscada`,
  ajustável no BP; som, legenda e `AoCairNaArmadilha` da escadaria só no primeiro degrau da queda.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Um `BP_Armadilha_<id>` para cada (escadaria, troncos, correntes, vitral, ritual), filho de
   `APDSArmadilhaDoCenario`, com malha, efeitos e sons. Legendas: troncos `LegendaDoAviso = tronco` e
   `LegendaDoGolpe = None`; ritual `LegendaDoAviso = ritual` e `LegendaDoGolpe = fogo`; anotar os `NS_`/`SW_` aqui.
3. Escadaria: a seta do ator aponta escada abaixo e a caixa cobre os degraus. Quem cai nela segue rolando (caído
   conta como rolando, até 8 degraus por queda). Sentir se 900 cm/s e o pulinho de 250 cm/s (`SubidaNaEscada` no
   `.cpp`) fazem rolar até o pé, sem voar longe. Ajustar `Desce` e `Recarga` na tabela.
4. Troncos: arrastar `InicioDoTronco` e `FimDoTronco` no mapa; a malha do tronco deita no eixo Y do componente (o giro
   é em torno dele). Conferir que quem está no caminho leva um golpe só por passada, voa no sentido em que o tronco
   rola, e que atrás de parede (`WorldStatic`) ninguém é atropelado.
5. Correntes: quem é jogado para no ar e cai ali, enroscado 2 s (animação de enroscado, se houver; senão a de
   atingido). O inimigo enroscado fica tonto: conferir que o monge pode finalizá-lo, que o chefe (que não fica tonto)
   só fica preso 1 s e que a gravidade volta ao normal (ele não anda "pesado" depois).
6. Vitral: quebra uma vez só; depois some a malha e não acerta mais ninguém. Cacos e som de vidro.
7. Ritual: só na arena do chefe final; conferir que a marca do aviso cobre o círculo todo.
8. Vídeo em `docs/img/pc-70/armadilhas.mp4`.

## Regras
- Nada pago. Malhas e efeitos de kits já licenciados (linha em `docs/licencas.csv` para cada asset novo).

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As cinco funcionam como acima, em mapa.
- Vídeo e diário.

## Notas da revisão (09/12/2026)
- As raízes não enroscam quem chega voando (o núcleo diz `Enroscou` só nas correntes); o enroscar zera o lançamento
  pendente do golpe e devolve a gravidade normal; o monge enroscado não fica tonto.
- A escadaria rolava um degrau só (o pulinho dura 0,1 s com a gravidade do voo): caído agora conta como rolando, com
  teto de 8 degraus por queda (a caixa virada contra a parede não prende ninguém).
- Intocável ou protegido não é enroscado, nem empurrado, nem dá estilo a quem jogou.
- O tronco joga no sentido em que rola e não pega atrás de parede; a correntes tem recarga de 3 s (maior que os 2 s
  preso: ninguém fica enroscado para sempre); o vitral quebrado apaga o efeito parado; legendas do relógio só com
  som, como o raio já fazia.

## Notas da montagem (revisão de 18/12/2026)
- Reaproveitar os `BP_Armadilha_<id>` do PC-16 (passo 2), se já existirem; a coluna `Fases` tem 0, então as cinco
  também vão na `L_Treino`.
- Escadaria: o ator não tem seta; pôr um `ArrowComponent` só de editor no BP. Cada "degrau" é um toque a cada 0,35 s:
  uma escada curta dá 2 ou 3 (10 a 15 de dano), não 8. Não pôr parede logo no pé (o corpo quica e volta escada acima).
  Qualquer derrubada em cima dela faz rolar, até a do soco comum.
- Troncos: aumentar a caixa pela `BoxExtent`, não pela escala do ator (a escala estica a malha e os pontos); caminho
  numa encosta plana, uns 60 cm acima do chão (um calombo `WorldStatic` protege quem está atrás dele). O
  `EfeitoDaMarca` nasce no centro da caixa: vazio, ou um efeito do tamanho do caminho. Sem `SomDoRaio`, sem legenda.
- Ritual: a área é uma caixa (os cantos queimam): a marca cobre a caixa. Pela escala do ator o Niagara acompanha, pela
  `BoxExtent` não. Pôr dentro da arena do chefe (50,5 a 74,5 m), depois de 58,25 m (fim da onda 3).
- Vitral: só a `Malha` some (ela é o vidro; a moldura é outro componente). Parede `WorldStatic` atrás: o inimigo quica
  e leva o baque; um vão: ele atravessa. `SomDoToque` vazio (o som é o de vidro).
- Caixas a uns 150 cm do chão (regra do PC-16). As correntes também dão 10 de dano (`DanoNoVoo`).
- Sentir e anotar: o tronco e o ritual lançam o Feiticeiro a cada 10 s; o tronco não se pula (só a esquiva salva); a
  finalização pega o enroscado ainda no ar?; o monge em Fúria também fica preso 2 s nas correntes.

## Diário
(o PC escreve aqui)

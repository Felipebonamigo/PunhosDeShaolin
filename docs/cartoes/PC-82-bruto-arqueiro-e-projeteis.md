# PC-82: o Bruto, o Arqueiro e os projéteis que faltavam

**Objetivo:** montar os dois inimigos que as ondas já chamam e nenhum cartão montava. O Bruto entra em 6 ondas
(da terceira do Pátio em diante, PC-71) e o Arqueiro em 4 (duas no Bambuzal, uma na Cisterna e uma na Torre, com 2);
a Sobrevivência também os chama. Sem Blueprint, o diretor da fase faz nascer o corpo do Sombra (só um aviso no log), e
a flecha e a caveira do Feiticeiro saem como o
`APDSProjetil` puro, sem efeito. Achado pela conferência dos cartões (`Tools/conferir-cartoes.py`), que agora
reprova inimigo ou projétil das tabelas sem Blueprint em algum cartão.
- **Bruto:** grandalhão lento (escala 1,38), de armadura: golpe leve machuca mas não interrompe o ataque dele
  (coluna `Armadura`). Soco pesado e a pancada que derruba. Pede 7 sequências de socos do Long no Normal.
- **Arqueiro:** fica longe (6 a 10,5 m), atira flechas e foge de quem chega perto; de perto, um soco fraco.
- **Caveira do Feiticeiro:** o projétil `caveira` (crânio de fumaça verde-escura com brasa) da tabela de golpes.
**O que o Felipe vê:** vídeo de 60 s no `L_Treino`: o Long contra um Bruto (os socos leves não o param, a pancada
derruba) e contra dois Arqueiros (as flechas vindo de longe, o Long correndo até eles); 10 s do Feiticeiro
lançando a caveira.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 (inimigos que lutam) e PC-08 (o `BP_Garra` como modelo e o diretor da fase) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Nada de C++ novo: `bruto` e `arqueiro` já estão em `Data/Lutadores.csv`, com golpes em `Data/Golpes.csv`
  (`bruto.soco1`, `bruto.pancada`, `arqueiro.flecha`, `arqueiro.soco1`); `feiticeiro.caveira` também.
- A IA do arqueiro (pelas distâncias mínima e máxima; a coluna `Arma` = `arco` é só anotação) e a armadura do Bruto já
  são do núcleo.
- As montagens estão em `docs/animacoes-do-jogo.md` (`AM_Bruto_*`, `AM_Arqueiro_*`), com os tempos de acerto.
- Revisão de 18/12/2026, já no código: os golpes de frente crescem com o tamanho do lutador (`EscalaDoAlcance`, posta
  pelo inimigo a partir da coluna `Escala`), como a distância em que a IA ataca: antes, o soco do Bruto (1,38) e os da
  Grão-Presa (1,5) não chegavam ao monge. A pancada e a pisada (em volta) ficam com o raio da tabela.

## Passos
1. `BP_Bruto` (filho de `APDSInimigo`, `bruto`): sem arte própria ainda, a malha do Sombra maior e mais pesada
   (escala da tabela), com outra cor, como o `BP_Garra` do PC-08. Montagens `soco1` e `pancada` (lenta, com o
   peso do corpo). A `MontagemAtingido` é uma reação normal, com cambalear: a armadura só segura no meio do golpe
   dele, e aí não toca montagem; a reação de armadura vai no `AoReceber` com `Reacao == Aguentou`, num slot da
   parte de cima ou aditivo (sem cortar o golpe). A queda vem do ABP pelo `GetEstado`, como no PC-03.
2. `BP_Arqueiro` (`arqueiro`): malha do Sombra com arco nas costas e capuz claro. Montagens `flecha` (puxar e
   soltar), `soco1`, atingido; `OssoDoProjetil` na mão da corda.
3. `BP_Flecha` (filho de `APDSProjetil`): flecha de madeira com rastro curto; `IntensidadeDaLuz` 0 (a flecha não
   brilha: sem isso ela leva a luz de fogo do padrão); `Projeteis["flecha"]` → `BP_Flecha` no `BP_Arqueiro`. Ao
   acertar, some (não fica cravada: menos objetos em tela).
4. `BP_Caveira` (filho de `APDSProjetil`): luz verde fraca, sem sombra;
   `Projeteis["caveira"]` → `BP_Caveira` no `BP_Feiticeiro` (do PC-13;
   se o PC-13 ainda não fechou, deixar o `BP_Caveira` pronto e anotar no diário para ligar lá).
5. Ligar `bruto` → `BP_Bruto` e `arqueiro` → `BP_Arqueiro` no mapa `Inimigos` do `BP_DiretorDaFase` de cada fase
   (e do `L_Treino`).
6. Conferir jogando:
   - o log não mostra mais "sem Blueprint para 'bruto'", "'arqueiro'", "'flecha'" nem "'caveira'";
   - os socos leves do Long não interrompem o Bruto no meio do golpe dele (fora dele, interrompem); a pancada derruba;
   - o Arqueiro mantém a distância e atira; correndo até ele, ele recua;
   - esquivando no meio do voo, a flecha passa pelo Long e segue (não estoura nele);
   - um portão que se mexe, fechado entre os dois, segura a flecha; se o Arqueiro ficar atirando no portão (a IA
     não olha a linha de visão), anotar no diário;
   - 60 fps com 2 Brutos, 2 Arqueiros e 4 Sombras.
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-82/bruto-e-arqueiro.mp4`.

## Regras
- **Originalidade:** brutamontes e arqueiro são tipos genéricos; o visual é nosso (monges corrompidos do Mestre
  Sombra), nada de inimigo de outro jogo.
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas; o log sem os avisos do passo 6.
- As conferências do passo 6 passam, jogando.
- Vídeo e diário.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Notas da montagem (revisão de 18/12/2026)
- A `Escala` da tabela não muda o ator: pôr 1,38 à mão no `BP_Bruto`.
- O Bruto não pode ser agarrado (armadura) e o Bruto e o Arqueiro não defendem: `AM_Bruto_Agarrado`,
  `AM_Bruto_Arremessado` e os `*_Bloqueio` dos dois nunca tocariam; não gastar tempo com eles.
- A flecha que erra some no ar depois de 2,5 s (35 m) com o `EfeitoDeImpacto`: um efeito discreto. `SomDeDisparo` e
  `SomDeImpacto` ficam no `BP_Flecha`. A luz da caveira: cor no componente `Luz` do `BP_Caveira`, e baixar a
  intensidade padrão (20000) para ficar fraca.
- Não existe ator de portão: montar no `L_Treino` um bloco que se mexe (WorldStatic ou WorldDynamic segura a flecha).
- O passo 5 vale também para o `L_Sobrevivencia` (PC-29). Se o mapa `Inimigos` estiver no padrão do
  `BP_DiretorDaFase`, basta uma vez.

## Diário
### 25/12/2026, manhã: o Arqueiro feito sem a Unreal (o PC estava com o Detonauto)
Nada disto foi montado nem visto no jogo. O corpo, as poses e as peças foram olhados no Blender; o script de montagem, o teste e a
gravação foram ensaiados contra os cabeçalhos da engine. O Bruto já existe desde o PC-08.
- **Corpo:** um monge do clã de túnica cinza-esverdeada, capuz, faixas nos braços, aljava nas costas e o arco na mão esquerda
  (62.700 triângulos, `Tools/blender/vestir.py`, `quem=arqueiro`). A verga dobra e a corda estica com a mão direita: os dois são
  da malha dele e seguem os ossos das armas do esqueleto da Epic (`weapon_l` e `weapon_r`).
- **Animações** (`Tools/montar-pc82.py`, contas nossas sobre o Manny): porte, passos, tiro (solta aos 0,45 s da tabela e tira outra
  flecha da aljava aos 0,65), pancada com o arco, apanhar, agarrão, voo, queda, levantar, tonto e as oito mortes das finalizações.
  Nas contas, o arco passa sempre a 14 cm ou mais do capuz e não entra mais que 4 cm no piso.
- **Flecha:** 80 cm, haste escura com pena clara e um fio curto atrás, sem luz. Onde bate, some com umas lascas.
- **Caveira:** osso com a beira verde, brasa nos olhos e na boca, fumaça verde-escura; luz verde de 6.000, sem sombra; estoura em
  cacos e deixa o chão queimado. Entra no `BP_Feiticeiro` de ensaio do PC-07, que ainda não tem arte (PC-13).
- **Sangue e partes:** cortados do corpo dele como nos outros (`Tools/blender/cortar-corpo.py`): o braço esquerdo leva o arco.
- **Mapa de inimigos:** não existe `BP_DiretorDaFase`; o diretor é um ator do `L_Fase1_Patio`, e é nele que o Arqueiro entra. Cada fase
  nova (PC-83 a 85) e a Sobrevivência (PC-29) têm de o pôr no seu.
- **Ordem de montagem:** 08, trajes, 09, 10, 11, 12 e então este. Rodar o 07 ou o 08 de novo tira daqui a caveira e o Arqueiro.
- Falta: montar, rodar `Tools/testar-pc82-no-play.py` (partes `arqueiro`, `mortesDoLong`, `mortesDoShen`, `chefe` e `muitos`), gravar com
  `Tools/gravar-pc82.py` e escrever aqui o que mudou na diversão e no visual.
- **26/12/2026, no PC:** montado, testado e gravado (`docs/img/pc-82/bruto-e-arqueiro.mp4`, 45 s, enviado ao Felipe).
  - Teste no jogo: 154 conferências, 0 falhas (`arqueiro` 20, `chefe` 9, `muitos` 3, `mortesDoLong` 60, `mortesDoShen` 62).
  - **Portão ou bloco que se mexe:** só segura a flecha com `GenerateOverlapEvents` ligado. O `AStaticMeshActor` nasce com ele desligado; o
    componente dentro de um Blueprint nasce ligado.
  - No meio do tiro o Arqueiro não sai do lugar: é a hora de o alcançar.
  - Falta: ver no executável e o Felipe aprovar. O corpo do Feiticeiro no vídeo é provisório (PC-13).

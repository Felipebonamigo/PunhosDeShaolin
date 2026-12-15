# PC-08: o Pátio do Templo, do começo ao fim

**Objetivo:** a primeira fase jogável inteira. O Long anda pelo pátio, a arena tranca em cada uma das 4 ondas, os
inimigos entram pelos dois lados, cai chá e pergaminho, e no fim o Mestre Sombra. Dá para morrer, renascer, perder
tudo e tentar de novo, e para vencer e ver "fase concluída".
**O que o Felipe vê:** o executável de teste com a fase 1 e um vídeo de 2 a 3 min jogando ela do começo ao fim.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-02 (o pátio), PC-05 (Sombras que lutam) e PC-07 (Mestre Sombra) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Regras da fase no núcleo (`Nucleo/PDSFase.h`), testadas: as ondas de `Data/Ondas.csv` disparam pela distância do
  jogador mais adiantado; a arena (24 m, a tela do protótipo) tranca centrada nos jogadores e só abre quando todos os
  inimigos do mapa caem (invocados também); com dois jogadores nasce um inimigo a mais; a fase conclui no fim do
  comprimento de `Data/Fases.csv` (tabela nova). 3 vidas, renasce em 1,6 s com vida cheia, chi de pelo menos 30 e
  2,5 s intocável; fim de jogo quando ninguém está vivo nem tem vida. Itens: 14% de chance por inimigo comum, chá
  (+35 de vida) se alguém está abaixo de 60%, senão pergaminho (+60 de chi), 50 pontos.
- `APDSDiretorDaFase`: posto no chão no começo da fase, com a seta apontando para onde a fase anda. Faz nascer cada
  inimigo pelo Blueprint do mapa `Inimigos` (sombra → BP_Sombra...), segura os jogadores na arena, cuida das vidas e
  dos pontos, solta os itens. Eventos para a interface: `AoOndaComecar`, `AoOndaVencida` ("siga"), `AoCaminhoLivre`,
  `AoFaseConcluida`, `AoFimDeJogo`, `AoJogadorRenascer`; `RecomecarFase` reabre o mapa.
- `APDSItem`: chá e pergaminho no chão; o jogador pega passando por cima.
- Componente: `Renascer`, `GanharPontos`, intocável depois de renascer.

## Regras
- Arte do pátio: a do PC-02. Para a Garra e o Bruto, sem arte própria ainda, o `BP_Garra` e o `BP_Bruto` usam a
  malha do Sombra com outra cor (o Bruto um pouco maior). Tipo sem Blueprint no mapa nasce como o `sombra`, com um
  aviso no log: se aparecer o aviso, falta a linha no mapa.
- Itens com arte nossa simples: um bule de chá de barro e um pergaminho enrolado (Megascans ou malha simples).
- Nada pago; linha em `docs/licencas.csv` para cada asset. Assets só no repositório de arte.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. Mapa `L_Fase1_Patio`: o pátio do PC-02 esticado ao longo de 90 m (comprimento da tabela) e com pelo menos 9 m de
   largura de chão; paredes ou muros dos lados. `APDSDiretorDaFase` no começo, `Fase` = 1, seta para o fim,
   `bMostrarArena` ligado no ensaio. `Inimigos`: sombra → BP_Sombra, garra → BP_Garra, bruto → BP_Bruto,
   mestreSombra → BP_MestreSombra. A câmera fica à direita da seta, olhando para a esquerda: o fundo do cenário
   (os prédios do templo) vai do lado esquerdo da seta, e a frente (o lado da câmera) fica livre de parede alta.
3. `BP_Cha` e `BP_Pergaminho` (filhos de `APDSItem`) com malha e som; ligar no diretor. A base da malha no pivô
   (o diretor põe o item com o pivô no chão): se o bule afundar ou flutuar, acertar o pivô, não o código.
4. Interface (`WBP_Luta`): vida, chi, combo, pontos e vidas do jogador; aviso de onda ("Onda 2/4"), "SIGA" com seta,
   "CAMINHO LIVRE", "FASE CONCLUÍDA"; e `WBP_FimDeJogo` com "Tentar de novo" (chama `RecomecarFase`). A barra do chefe
   é a do PC-07.
5. Jogar a fase inteira e conferir:
   - cada onda tranca a arena e só libera quando o último cai; os inimigos entram andando pelos dois lados;
   - morrer tira uma vida e renasce na arena, piscando (intocável); sem vidas, aparece o fim de jogo e
     "Tentar de novo" recomeça a fase;
   - o chá cura e o pergaminho enche o chi;
   - a fase conclui só depois do Mestre Sombra, no fim do pátio;
   - 60 fps com a onda maior (2 Sombras, Garra e Bruto) e o Sopro;
   - pular num buraco do cenário (se houver) traz o monge de volta perto do grupo, piscando, sem perder a vida.
6. Ajustar `Data/Ondas.csv` (distâncias e quantidades) e `Data/Fases.csv` (comprimento) ao mapa real; anotar cada
   valor. A partir daqui as tabelas de fase passam a ser a fonte (o protótipo não manda mais nelas): anotar a data em
   `CLAUDE.md`, regra 3.
7. Empacotar um executável de teste (Development, Win64) com `Data/` junto ("Additional Non-Asset Directories to
   Copy") e confirmar que ele abre e joga a fase fora do editor.
8. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-08/patio-do-templo.mp4`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando; o executável roda fora do editor.
- Vídeo, linhas em `docs/licencas.csv` e diário com os valores ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- Vasos que quebram e soltam item (os do protótipo), passar vida e chi de uma fase para a outra, salvar o progresso,
  menu e escolha de monge, o segundo jogador.

## Diário
(o PC escreve aqui)

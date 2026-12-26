# PC-14: os três poderes de cada monge e a Fúria

**Objetivo:** cada monge passa a ter os três poderes de chi da bíblia, escolhidos pela direção na hora do RT, e eles
liberam capítulo a capítulo. E a Fúria (LT + RT com o chi cheio): por 8 s o monge bate 1,5× mais forte, anda mais
rápido e aguenta golpe sem parar o seu.
**O que o Felipe vê:** vídeo de 60 a 90 s no `L_Treino`: o Long soltando Sopro do Dragão, Garra Flamejante
(atravessando três Sombras) e Coluna de Brasa (lançando para o malabarismo); o Shen com Tempestade do Bastão,
Racha-Montanha (a onda de pedra passando por todos) e Bastão Eco (vai e volta para a mão); e a Fúria de cada um.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-04 (Sopro do Dragão) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `Data/Poderes.csv`: qual golpe sai em cada direção (parado, frente, trás) e em que capítulo libera (1, 2, 3; na
  sala de treino, fase 0, todos valem).
- `Data/GolpesDosPoderes.csv` (mesmas colunas da `Golpes.csv`, mais `Atravessa` e `Volta`): Garra Flamejante,
  Coluna de Brasa, Racha-Montanha, Bastão Eco.
- Núcleo `Nucleo/PDSPoderes.*`, testado (565 conferências): leitura, comando pela direção em relação a para onde o
  monge olha, liberação por capítulo (trancado sai o primeiro), Fúria (chi cheio, 8 s, dano 1,5×, rapidez 1,15×,
  armadura, chi não enche). Projétil que atravessa (acerta cada um uma vez) e que volta na metade do alcance.
- `UPDSComponenteCombate`: o RT escolhe o poder; `DefinirFuria` (segurando LT), `EstaNaFuria`, `GetFuriaRestante`,
  `AoMudarFuria`, `GetPoderesLiberados`; golpe com `Atravessa` faz a cápsula passar pelos lutadores.
- `APDSProjetil`: o que atravessa não some no acerto; o que volta segue o dono e some na mão dele.
- `APDSLutador`: `AcaoFuria` (segurar) e `Furia` nas ações do WASD.

## Mudou depois
- Revisão de 16/12/2026: o chi não enche na Fúria venha de onde vier (esquiva perfeita, aparar, finalização,
  pergaminho, armadilha, provocação); quem morre ou é finalizado sai dela (`AoMudarFuria(false)`) e renasce fora;
  `GetFracaoDaFuria` (1 a 0, já com a Fúria mais longa) é o que a barra mostra; no Golpe Conjunto os dois monges
  somam o acerto no combo e nos pontos (as mortes ficam com o primeiro).

## Passos
1. Compilar com o editor fechado. Erro: corrigir no C++ e anotar o que o conferidor deixou passar.
2. Controles: `IA_Furia` (booleano, segurar, sem gatilho Pressed) no `IMC_Luta` com LT e U (o Shift é a defesa,
   PC-03); no `IMC_Setas` do teclado dividido (PC-10), N; no mapa do WASD, Q. Ligar em `AcaoFuria` do `BP_Long` e do
   `BP_Shen` e em `AcoesDoWasd.Furia`. Sem o N, o jogador das setas fica sem Fúria e a dica `{furia}` sai vazia.
3. Montagens pela coluna Golpe em `Montagens`: `garraFlamejante`, `colunaDeBrasa` (Long), `rachaMontanha`,
   `bastaoEco` (Shen). A Garra avança 14 m/s por 0,35 s (uns 4,9 m, atravessando o grupo) com os punhos em chamas;
   o Dragão sobe em espiral.
4. Projéteis: `Projeteis["ondaDePedra"]` → `BP_OndaDePedra` (lascas rasgando o chão, sem luz própria:
   `IntensidadeDaLuz` 0). A esfera voa na altura de saída do Shen: descer o `Efeito` até o chão no BP; numa rampa,
   se a onda estourar na subida, anotar no diário (a nuvem dá a altura de saída por golpe);
   `Projeteis["bastao"]` → `BP_BastaoEco` (o bastão girando). O bastão da mão do Shen some enquanto
   `EstaComOBastaoNoAr` for verdade (consultar no Tick do `BP_Shen` ou no Blueprint de animação); com ele no ar,
   outro Bastão Eco dá o "negado".
5. Efeitos: fogo nos punhos da Garra, espiral do Dragão, poeira da onda, rastro do bastão. Fúria: aura (calor no ar,
   brasas no Long, poeira e pedrinhas no Shen), olhos acesos, batida grave na música; some no `AoMudarFuria(false)`.
6. Interface: os ícones dos poderes liberados (`GetPoderesLiberados`) ao lado da barra de chi; barra da Fúria
   esvaziando (`GetFracaoDaFuria`, de 1 a 0; com a Fúria mais longa ela dura até 12 s).
7. Conferir jogando no `L_Treino` (fase 0: todos liberados) e na fase 1 (só o primeiro; abrindo o mapa direto no
   editor vale a `Fase` do diretor do mapa; pelo menu, a maior entre a fase jogada e a alcançada no jogo salvo, então
   apagar o jogo salvo antes):
   - parado, frente e trás dão os três poderes; na fase 1 frente e trás dão o primeiro;
   - trás + RT: o poder sai para onde o monge olhava antes de virar (no inimigo da frente), não de costas para ele;
     frente + RT sai para a mira;
   - a Garra atravessa o grupo e acerta cada um algumas vezes; o Dragão lança alto para o malabarismo;
   - a onda de pedra passa por todos; o bastão acerta na ida e na volta e volta para a mão, também com o Shen andando
     para trás ou de lado (se não alcançar a mão em 3 s, some sem explodir);
   - Fúria só com o chi cheio (LT + RT sem o chi cheio dá o "negado"); 8 s mais forte e mais rápido; golpe fraco não
     interrompe; o chi não enche nela, nem com esquiva perfeita ou pergaminho; morrendo nela, a aura some e ele
     renasce fora da Fúria;
   - com dois monges de chi cheio, RT juntos ainda dá o Golpe Conjunto (LT não segurado).
8. Vídeo (1920×1080, 60 fps) em `docs/img/pc-14/poderes-e-furia.mp4`.

## Regras
- **Originalidade:** os poderes são os da bíblia, com forma nossa. Nada de golpe característico de outro jogo (nem
  bastão de três partes, nem gancho com nome de outro jogo).
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 7 passam, jogando.
- Vídeo e diário com os números ajustados (`GolpesDosPoderes.csv`, constantes da Fúria).
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
(o PC escreve aqui)
- **25/12/2026, sem a Unreal (o PC estava com o Detonauto).** O C++ compilou no pacote das 17:26, menos o giro do bastão, que é de depois.
  Nada foi montado nem jogado ainda.
  - C++ novo: a onda corre rente ao chão, sobe rampa e degrau e deixa a pedra rachada no caminho; o bastão da mão some enquanto o outro
    voa, e o que voa roda em volta do meio dele; aura, brilho no corpo, olhos acesos e coração na Fúria; os três desenhos e a barra dela
    no canto do jogador.
  - `Data/GolpesDosPoderes.csv`: o Bastão Eco vai a 7 m e volta (1600 cm/s, golpe de 1,1 s).
  - Quatro animações feitas por conta e vistas no Blender com os corpos vestidos; 11 sons que ninguém ouviu; seis desenhos.
  - `Tools/montar-pc14.py` ensaiado fora da Unreal até o fim; `Tools/testar-pc14-no-play.py` (partes `poderesDoLong`, `poderesDoShen`,
    `furia` e `fase1`) e `Tools/gravar-pc14.py` escritos, nunca rodados no jogo.
  - O teste joga no Pátio com tudo liberado, e não no `L_Treino`, que tem o Long posto no mapa e não recebe o Shen.
  - **Falta:** montar depois do PC-12, do PC-82 e do PC-18; refazer os olhos (`montar-trajes.py -SoTinta -Quem=Long,Shen`); testar, gravar,
    e a linha sobre diversão e visual.
- **26/12/2026, no PC:** montado, testado e gravado (`docs/img/pc-14/poderes-e-furia.mp4`, 54 s, enviado ao Felipe).
  - Teste no jogo: 52 conferências, 0 falhas (`poderesDoLong` 12, `poderesDoShen` 20, `furia` 14, `fase1` 6).
  - Consertado: o poder para trás saía 15° torto (1,1 m de erro num alvo a 4,2 m), porque o olhar guardado era o do quadro em que o monge
    já virava. Vale agora o do quadro anterior (`AnotarOlharDaMira`).
  - Falta: os 11 sons ouvidos por alguém, o executável e o Felipe aprovar. O vídeo tem 54 s; o cartão pede 60 a 90.

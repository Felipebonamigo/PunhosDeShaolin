# PC-47: correr e investida

**Objetivo:** o monge corre quando o analógico vai até o fim e, correndo, o soco ou o chute viram a investida (o Voo
do Dragão do Long, a Estocada do Shen). Estava na bíblia e no protótipo, mas o 3D não tinha: o andar era fixo, a
coluna Corrida de `Lutadores.csv` ninguém lia e a investida dos monges não tinha botão.
**O que o Felipe vê:** vídeo de 30 s: o Long andando, empurrando até o fim e correndo (poeira nos pés), a investida
derrubando duas Sombras; o Shen fazendo a Estocada; na Fúria, correndo ainda mais rápido.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-03 (primeiro soco) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSCorrida.*`: analógico acima de 0,9 por 0,3 s corre; soltar, golpear, apanhar ou sair do chão
  para. Correr = andar × (Corrida / Velocidade da linha do monge): 1,72× no Long, 1,77× no Shen. Na Fúria, tudo ×
  1,15. Correndo, soco ou chute é a investida. A investida entrou na lista de golpes (PC-46). 3622 conferências.
- `APDSLutador::Mover` passa o tamanho do analógico (`DefinirEmpurrao`); soltar passa 0.
- `UPDSComponenteCombate`: `EstaCorrendo()`, evento `AoMudarCorrida(bCorrendo)`; acerta o `MaxWalkSpeed` do monge a
  cada quadro, partindo do valor que o Blueprint tem no primeiro quadro (o andar afinado continua valendo). A Fúria
  não multiplica e divide mais a velocidade à parte.
- Revisão de 16/12/2026, já no código: empurrando contra o limite da arena ou do grupo (o diretor devolve o monge com
  `SetActorLocation` e a velocidade do movimento fica), o monge não corre mais parado: mais de 0,15 s sem andar um
  quarto do andar e a corrida para (sem poeira, sem ciclo de correr no lugar, sem investida saindo parada); a
  arrancada normal não atrasa. Voltar da pausa zera o empurrão (o analógico solto na pausa deixava o monge "correndo"
  parado até ser tocado). Decisão: correndo, o soco direcional (analógico direito) também vira a investida, para o
  lado mirado.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `ABP` dos monges: o ciclo de correr quando `EstaCorrendo` (o blend pela velocidade já ajuda; se o Mixamo tiver
   "Running", usar). Ler `EstaCorrendo` no Event Blueprint Update Animation (não é thread-safe: nada de Property
   Access nem função thread-safe). O eixo de velocidade do blend cobre o andar do BP × 1,77 × 1,15 (o Shen na
   Fúria). Montagem de investida em `Montagens` (chave `investida`) para o Long e o Shen, se ainda não houver, sem
   root motion (no Mixamo, baixar "In Place"): o `Avanco` da tabela já move o monge.
   `IA_Mover`: zona morta do tipo Radial, com o limiar de cima em 1,0 (com Axial, a diagonal fica em ~0,897, abaixo
   dos 0,9 de correr, e o monge nunca corre na diagonal).
3. `AoMudarCorrida`: poeira nos pés ao começar a correr (Niagara que já exista) e um som curto de passos.
4. Conferir jogando:
   - com controle, meio empurrado anda; até o fim, corre depois de um instante;
   - no teclado, segurar a direção corre (o teclado é sempre "até o fim": anotar no diário se isso incomoda; se
     incomodar, a nuvem troca por dois toques, como no protótipo);
   - correndo, soco e chute dão a investida; parado, o golpe de sempre;
   - a Fúria e a corrida juntas não deixam o monge mais rápido depois que a Fúria acaba (a velocidade volta certa);
   - com a arena travada numa onda, segurar o analógico contra a parede invisível não corre (sem poeira, o soco é o
     de sempre); o mesmo para o jogador da frente preso ao grupo;
   - soltar o analógico com o jogo pausado e voltar: o monge não fica correndo;
   - inimigos não mudam de velocidade.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-47/correr-e-investida.mp4`.

## Regras
- Nada pago. Animações do Mixamo (gratuito), com a linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

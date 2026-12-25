# PC-06: o agarrão

**Objetivo:** segurar, castigar e jogar. O Long agarra um Sombra, dá joelhadas, arremessa o Sombra em cima dos
outros e finaliza quem levanta tonto.
**O que o Felipe vê:** um vídeo de 40 s: agarrão com 3 joelhadas, um arremesso que derruba dois Sombras de uma vez,
um agarrão que se solta sozinho e uma finalização (provisória) num Sombra tonto.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 fechado (Sombras que lutam).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Regras no núcleo, testadas (seção Agarrão de `Nucleo/PDSRegras.h`):
  - um botão só: no tonto é finalização, em quem dá para segurar é agarrão, no vazio é soco;
  - chefe não se agarra, armadura só tonta, ninguém no ar nem caído;
  - segurando: chute é joelhada (dano da linha `joelhada`), soco ou agarrar de novo arremessa; a quarta joelhada
    vira arremesso (mudança em relação ao protótipo, que repetia sem fim); solta sozinho em 2,2 s, cada joelhada
    devolve 0,4 s;
  - arremesso: 18 m/s para onde o analógico aponta, atropela os companheiros do preso (10, derruba), a queda tira 12;
    nada disso enche chi, mas conta no combo;
  - finalização: 1,4 s intocável, o alvo morre em 1 s, 500 pontos + o dobro do inimigo, chi cheio.
- Componente: estados novos (`Agarrando`, `Agarrado`, `Arremessando`, `Arremessado`, `Finalizando`,
  `Finalizado`), o comando `Agarrar`, a mira do arremesso, as montagens de agarrão e de finalização e os eventos
  `AoAgarrar`, `AoArremessar`, `AoFinalizar` (para som, câmera e texto). Código em `PDSComponenteCombateAgarrao.cpp`.
- `APDSLutador` tem a ação `AcaoAgarrar`. Apanhar solta quem você segura; o preso que apanha do parceiro se solta.

## Regras
- Animações só grátis (Mixamo), linha em `docs/licencas.csv`. Agarrão, joelhada e arremesso são golpes comuns do
  gênero; a finalização deste cartão é provisória (um golpe forte de frente) e a de verdade, nossa, tem cartão
  próprio. Nada de finalização copiada de outro jogo.
- Assets só no repositório de arte.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. `IA_Agarrar` em `IMC_Luta`: B no controle, I no teclado. Ligar em `BP_Long`.
3. Montagens (Mixamo, retarget para o Long e para o Sombra): `AM_Long_Agarrar`, `AM_Long_Joelhada`
   (em `Montagens["joelhada"]`), `AM_Long_Arremessar`, `AM_Sombra_Agarrado`, `AM_Sombra_Arremessado`,
   `AM_Long_Finalizar` e `AM_Sombra_Finalizado` (um par, mesma duração).
   No ABP do Long e do Sombra, a pose de segurar e a de preso pelo estado (`Agarrando`, `Agarrado`): sem isso, depois
   da joelhada os dois voltam à pose parada enquanto o agarrão continua.
4. No `BP_Sombra`, conferir que `Pontos` veio da tabela (100) e as montagens de preso.
5. Jogar em `L_Treino` com 3 Sombras e conferir:
   - agarrar no vazio dá soco; agarrar o Sombra prende na frente, sem atravessar a cápsula;
   - 3 joelhadas e a quarta arremessa; sem fazer nada, solta em uns 2 s;
   - o arremesso vai para onde o analógico aponta e derruba quem estiver no caminho;
   - um Sombra que bate no Long enquanto ele segura faz o Long soltar;
   - o Sombra levanta tonto com pouca vida (22%) e agarrar nele finaliza; ninguém bate no Long durante a finalização;
   - o chi enche com joelhadas, não com arremesso; a finalização enche o chi todo;
   - com um Sombra caído na frente e outro de pé logo atrás, agarrar pega o de pé (o tonto vem antes de todos);
   - jogado para trás, o preso passa para trás do Long antes de voar; voando, atravessa os outros e os derruba;
   - martelar o chute segurando não encavala joelhadas (cada uma espera a anterior acabar);
   - o Sombra que morre atropelado dá os pontos ao Long; o preso não entra na parede.
6. Ajustar `DistanciaDoAgarrao` e `AlcanceDoAgarrao` (núcleo) se a pegada ficar estranha com a animação; anotar.
7. Gravar o vídeo (1920×1080, 60 fps) em `docs/img/pc-06/agarrao.mp4`.


## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando.
- Vídeo, linhas em `docs/licencas.csv` e diário com os valores ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Nota (23/12/2026)
- Os inimigos agora voam com gravidade 3, não 5 (PC-03): o arremesso vai mais longe. Conferir a distância jogando.

## Fica para depois
- A finalização de verdade (câmera, câmera lenta, golpe próprio de cada monge, opção de desligar o sangue).
- O inimigo agarrando o jogador (no protótipo não existe).

## Diário
### 24/12/2026: o agarrão jogado (o Claude no PC, sem o Felipe)
- Passo 1: compila sem erro na 5.8.4.
- `Tools/montar-pc06.py`: `IA_Agarrar` no `IMC_Luta` (B no controle, I no teclado) e as poses e gestos provisórios,
  feitos por conta sobre o Manny, sem Mixamo. As poses de segurar e de preso entram pelo estado (`Poses`), não pelo ABP.
- Passo 5: `Tools/testar-pc06-no-play.py`, jogado por script no `L_PatioSombras`: 27 conferências, 0 falhas. Todas as do
  passo 5 estão lá, e mais: a presa não entra na parede e as teclas estão ligadas.
- Dois defeitos achados pelo teste e corrigidos:
  - depois da joelhada, quem segura e quem está preso ficavam parados em pé; agora as duas poses voltam;
  - o B e o I não chegavam ao disco (o `map_key` não marca o asset como mudado); a montagem agora força a gravação.
- Repetidos: PC-03, PC-04 e PC-05, 0 falhas. Núcleo: 5656 conferências, 0 falhas.
- Nenhum valor das tabelas nem do núcleo mudou (85 cm entre os dois, 135 cm de alcance).
- Medida: o arremessado cai a 9,3 m de onde saiu. A câmera mostra uns 4,7 m para cada lado do Long: quem fica parado
  depois de arremessar vê a queda fora do quadro. Decidir com o Felipe entre jogar mais perto e abrir a câmera.
- Vídeo: `docs/img/pc-06/agarrao.mp4` (34 s), com o Long jogado por um robô (`Tools/gravar-pc06.py`) que só usa os botões.
  Na última finalização o roteiro acerta a vida da Sombra, para ela levantar tonta.
- Não medido: o tempo de quadro com o agarrão.
- Na diversão e no visual: a presa virou arma contra o grupo, e a finalização dá um ponto final à briga.
- Falta o Felipe ver o vídeo e aprovar.

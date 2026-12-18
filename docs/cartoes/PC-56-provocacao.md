# PC-56: provocação

**Objetivo:** a ferramenta do cooperativo para proteger quem está caído. O monge aperta Provocar (direcional para
baixo; T no teclado), para por 1,2 s com um gesto de "venham", e os até 4 inimigos mais perto (num raio de 10 m)
largam quem caçavam e vêm nele. Enquanto isso, o companheiro levanta o caído sem o cerco em cima. Aguentar o gesto
até o fim sem apanhar, tendo puxado alguém, rende 12 de chi; apanhar no meio corta. Os chefes não caem nisso. Uma
recarga de 8 s impede de provocar sem parar.
**O que o Felipe vê:** vídeo de 40 s com 3 monges na fase 1: o jogador 3 cai sem vidas com 3 Sombras em volta, o 2
provoca e as Sombras viram para ele, o 1 levanta o 3 sem apanhar. Depois o 2 provoca sozinho, aguenta o gesto e a
barra de chi sobe; provoca de novo e é cortado por um soco.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-10 (4 na mesma tela) e o levantar o companheiro (PC-21) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSProvocacao.*`: quem puxa (os mais perto primeiro, sem chefe, sem quem está preso, dentro do
  raio, até 4), a recarga, e o chi só para quem aguentou até o fim e puxou alguém (provocar o vento não enche).
  4164 conferências.
- `UPDSComponenteCombate::Provocar`, o estado novo `EPDSEstado::Provocando` (no fim do enum), a
  `MontagemDaProvocacao`, `GetRecargaDaProvocacao`; sair do estado antes do fim (apanhar, ser agarrado) não paga.
- `APDSInimigo::SerProvocado`: troca o alvo e reage na hora.
- `APDSLutador::AcaoProvocar`, e `Provocar` nas `AcoesDoWasd` do teclado dividido.
- A medida `provocacoes` e a conquista "Isca de Sombras" (25 provocações que puxaram alguém): agora são 31; a dica
  `provocar` aparece junto com a de levantar o companheiro (marca `{provocar}`), e uma frase de carregamento.
- Revisão de 18/12/2026, já no código: só provoca no chão (o pulo também é Livre, e o gesto parava o monge no ar: por
  cima do vão, caía reto no abismo); o grito do chefe, que joga o monge longe sem passar pelo golpe, corta o gesto
  (`CortarProvocacao`: seguia no ar e pagava o chi).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `IA_Provocar` (botão), no `IMC_Luta`: direcional para baixo e T; no `IMC_Setas`, T. O WASD do teclado dividido
   tem ação própria, `IA_Wasd_Provocar`, com G no `IMC_Wasd`, ligada em `AcoesDoWasd.Provocar` (com a mesma
   `IA_Provocar` nos dois, as duas ligações disparam e um T faz os dois jogadores provocarem). Conferir que o
   direcional para baixo não está no `IA_Mover` nem faz mais nada na luta.
3. `AM_Long_Provocar` e `AM_Shen_Provocar`: um gesto de 1,2 s parado, chamando com a mão (Long) e girando o bastão e
   batendo no chão (Shen). Mixamo tem gestos de "taunt" gratuitos; anotar em `docs/licencas.csv`. Nada de gesto de
   outro jogo.
4. No `ABP` dos monges, `Provocando` toca só a montagem (sem andar).
5. HUD: um ícone pequeno da provocação ao lado do chi, apagado enquanto `GetRecargaDaProvocacao` > 0. A interface
   das dicas troca `{provocar}` pelo desenho do botão (PC-25).
6. Conferir na fase 1, não na sala de treino (lá o boneco não é inimigo: não vira nem rende chi): o chefe não
   vira; um Arremessado não muda de alvo; quem segura o agarrar para levantar e aperta Provocar larga o levantar
   (é escolha: um provoca, o outro levanta); com a recarga, ou no meio do pulo, o botão não faz nada; o grito do
   chefe corta o gesto. Por escolha: logo depois de renascer (intocável) o gesto sempre paga, e o raio não olha
   parede (as arenas são abertas).
7. Vídeo (1920×1080, 60 fps) em `docs/img/pc-56/provocacao.mp4`.

## Regras
- Nada pago. Animação gratuita, com licença anotada.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 6 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

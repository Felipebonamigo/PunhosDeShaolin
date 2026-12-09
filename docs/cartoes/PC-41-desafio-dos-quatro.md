# PC-41: Desafio dos Quatro

**Objetivo:** um motivo para jogar de novo depois do final. Liberado ao vencer a história: os quatro chefes em
sequência na arena (Mestre Sombra, Grão-Presa, Gigante do Poço, Feiticeiro), com um descanso curto que devolve parte
da vida entre um e outro. Vale o tempo de luta; o melhor tempo fica no menu.
**O que o Felipe vê:** vídeo de 60 s, cortado: o item "Desafio dos Quatro" aparecendo no menu depois do final; o
anúncio "1 de 4: Mestre Sombra" e a luta; o descanso com a vida subindo; o anúncio do Gigante; a tela de fim com o
tempo e "melhor tempo!".
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-13 (chefes das fases) e PC-29 (Sobrevivência) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDesafioDosQuatro.*`: ordem dos chefes, entrada (2 s), descanso (6 s, devolve 35% da vida máxima
  a quem está de pé), tempo só de luta, recorde (melhor tempo, vitórias, mais longe). 3395 conferências.
- `UPDSInstanciaDoJogo`: `AbrirDesafioDosQuatro` (abre `L_Sobrevivencia`; recusa antes de vencer a história),
  `DesafioDosQuatroLiberado`, `GetMelhorTempoDosQuatro`, `GetVitoriasNosQuatro`, `GetMaisLongeNosQuatro`.
- `APDSDiretorDaFase` da arena: liga o modo sozinho; `AoChefeDoDesafio(Numero, Chefe)`, `AoFimDosQuatro(bVenceu,
  Chefes, Tempo, bRecorde)`, `GetTempoDosQuatro`, `GetDescansoDosQuatro`. Sem vidas, conta até onde chegou.
- Conquista "Os Quatro Mestres".

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Menu: item "Desafio dos Quatro" visível só com `DesafioDosQuatroLiberado`; ao lado, o melhor tempo (ou "chegou
   ao Gigante" com `GetMaisLongeNosQuatro`). Entra pela escolha dos monges, como a Sobrevivência.
3. HUD da arena: no `AoChefeDoDesafio`, o anúncio grande "2 de 4" com o nome; o relógio de `GetTempoDosQuatro`; no
   descanso, a contagem de `GetDescansoDosQuatro`.
4. `WBP_FimDosQuatro` no `AoFimDosQuatro`: vitória ou "caiu no 3º", o tempo, "melhor tempo!" se for; botões "de novo"
   (`AbrirDesafioDosQuatro`) e menu.
5. Conferir jogando:
   - a fuga do Mestre Sombra conta como vencido e chama o próximo;
   - o Feiticeiro faz as duas etapas e a proteção final ainda pede o Golpe Conjunto;
   - o descanso cura quem está de pé e não levanta quem caiu;
   - o tempo não corre no descanso; o recorde só muda vencendo e com tempo menor;
   - nada de elites, ondas ou chá da Sobrevivência no meio.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-41/desafio-dos-quatro.mp4`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

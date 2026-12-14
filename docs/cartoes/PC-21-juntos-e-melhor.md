# PC-21: juntos é melhor (levantar o companheiro e o chefe do tamanho do grupo)

**Objetivo:** o cooperativo de até 4 ter decisões de grupo (bíblia, pilar 4). O monge que cai sem vidas não sai de
vez: um companheiro fica ao lado dele segurando B e, em 2,5 s, ele levanta com 40% da vida (dois ajudando, mais
rápido). Quem ajuda fica parado e exposto. E o chefe cresce com o grupo: 1×, 1,5×, 2× e 2,5× a vida com 1 a 4 monges.
**O que o Felipe vê:** vídeo de 60 s com 3 monges: um cai sem vidas, outro segura B ao lado (o círculo enchendo sobre
o caído), ele levanta; depois o Mestre Sombra com a barra maior.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-10 (4 na mesma tela) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSJuntos.*`, testado (742 conferências): o progresso de levantar (2,5 s com um; +50% por ajudante
  a mais; volta 1 s por s sem ajuda), 40% da vida e o multiplicador da vida do chefe.
- Diretor: o progresso por monge caído sem vidas, `GetProgressoParaLevantar` (0 a 1) e o evento
  `AoJogadorLevantado`; o chefe nasce com `MultiplicadorDeVida` (propriedade nova do `APDSInimigo`).
- Lutador e combate: segurar o agarrar (B) fica registrado (`EstaSegurandoAgarrar`), também no WASD.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Luta`: sobre o monge caído sem vidas, um círculo de pincel enchendo com `GetProgressoParaLevantar` e o
   ícone do botão B; no `AoJogadorLevantado`, um brilho de chi subindo do chão e um gongo curto.
3. Animação de levantar (o caído se ergue apoiado) e, em quem ajuda, a pose de estender a mão (montagem em laço
   enquanto segura B perto de um caído; pode ficar para depois, anotado no diário, se apertar o tempo).
4. Conferir jogando:
   - com 2 monges, um cai sem vidas e o outro o levanta em 2,5 s; soltar B faz o círculo voltar;
   - com 3, dois ajudando levantam mais rápido;
   - todos sem vidas e caídos: fim de jogo, como antes;
   - a barra do Mestre Sombra é maior com mais monges (e a luta continua justa);
   - apertar B perto do caído dá um soco no vazio no começo (aceitável; se incomodar, anotar no diário).
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-21/juntos.mp4`.

## Regras
- **Originalidade:** nada de ícone, som ou frase de outro jogo para o "reviver".
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam, jogando.
- Vídeo e diário com os números ajustados (tempo para levantar, vida ao levantar, crescimento do chefe).
- Em uma linha no diário: o que isto mudou na diversão do cooperativo.

## Diário
(o PC escreve aqui)

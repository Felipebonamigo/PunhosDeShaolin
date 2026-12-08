# PC-20: a nota de estilo

**Objetivo:** mostrar na tela que estilo é recompensa (bíblia, princípio 3). Cada monge tem uma nota ao lado da
barra de vida: Noviço, Discípulo, Monge, Mestre, Dragão. Ela sobe com o que é bonito (variar soco e chute, malabarismo,
arremesso, armadilha, poder, finalização, esquiva perfeita, contra-ataque), cai parado e cai ao apanhar. Repetir a
mesma coisa rende cada vez menos. Enquanto a nota está alta, o monge junta pontos de estilo, pagos no fim da fase (e
que viram experiência no santuário).
**O que o Felipe vê:** vídeo de 60 s: o Long só socando fica em Noviço; variando, jogando no braseiro e finalizando,
chega a Dragão; leva um golpe e cai uma nota; no fim da fase, o bônus de estilo somando nos pontos.
**Teto de tempo:** 5 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-10 (interface de 4 jogadores) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSEstilo.*`, testado (728 conferências): valor de cada ação (soco 3, chute 4, malabarismo 8,
  arremesso 10, armadilha 18, poder 10, finalização 25, esquiva perfeita 15, contra 12), a perda na repetição (a
  terceira seguida vale a metade), a queda parado (8 por s depois de 2 s), a perda ao apanhar (25), as notas (a cada
  20) e o bônus por segundo em cada nota (0, 5, 10, 20, 40).
- No combate: o medidor conta sozinho os acertos, o arremesso, a armadilha, a finalização e a esquiva perfeita;
  `GetNotaDeEstilo`, `GetNomeDaNotaDeEstilo`, `GetFracaoDaNota` e o evento `AoMudarNota`. O diretor paga o bônus
  ao concluir a fase. UENUM `EPDSNotaDeEstilo`.
- Ainda não conta: o acerto do projétil (o poder conta quando acerta de perto).

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Luta`: ao lado da barra de vida de cada jogador, o nome da nota em pincelada (cor por nota: cinza, branco,
   bronze, ouro, vermelho-fogo no Dragão) e a barrinha da `GetFracaoDaNota`. No `AoMudarNota`, o nome entra com um
   golpe de pincel e um som curto (gongo pequeno subindo, abafado descendo).
3. Na tela do santuário (PC-17), mostrar o bônus de estilo de cada monge antes da experiência.
4. Conferir jogando:
   - só soco: fica em Noviço; soco, chute, arremesso e armadilha: sobe rápido;
   - finalização e esquiva perfeita sobem muito; apanhar derruba uma nota;
   - parado 2 s, a nota começa a cair;
   - com 4 monges, cada um tem a sua nota;
   - o bônus aparece somado nos pontos ao concluir a fase.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-20/estilo.mp4`.

## Regras
- **Originalidade:** nada de letras de nota de outro jogo (D, C, B, A, S com o visual de lá) nem frases de lá. Os
  nomes são do templo (Noviço a Dragão).
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam, jogando.
- Vídeo e diário com os números ajustados.
- Em uma linha no diário: o que isto mudou na diversão.

## Diário
(o PC escreve aqui)

# PC-24: conquistas

**Objetivo:** o jogo ter 20 conquistas dentro dele (etapa 5 do plano), com aviso na hora e uma tela no menu. Cada uma
é uma medida e uma meta em `Data/Conquistas.csv`: vencer cada chefe, os dois finais (ocultos até ganhar), 100 e 1000
inimigos, combo de 30, 50 finalizações, nota Dragão, 25 esquivas perfeitas, 20 inimigos nas armadilhas, levantar o
companheiro 10 vezes, o Golpe Conjunto, cenas finais perfeitas, fase sem perder vida e vencer no difícil. Ficam no
arquivo do progresso; o novo jogo não as tira, apagar o progresso tira. A Steam fica para quando existir a página
(precisa do número do jogo na Steam); aí ela só espelha estas.
**O que o Felipe vê:** vídeo de 45 s: o aviso de uma conquista no meio da luta e a tela de conquistas no menu.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu e progresso) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSConquistas.*`, testado (806 conferências): a tabela, os contadores (soma e maior valor), as
  medidas que o progresso já guarda, a conferência (cada uma uma vez só), a barra de 0 a 1 e as linhas no progresso.
- Instância do jogo: lê a tabela, `Medir`, `AnotarMedidaMaxima`, o evento `AoGanharConquista` (grava na hora) e,
  para a tela: `GetConquistas`, `GetNomeDaConquista` ("???" se oculta), `GetDescricaoDaConquista`, `EstaGanha`,
  `GetFracaoDaConquista`, `GetConquistasGanhas`.
- Medidas já ligadas no código: chefe vencido, maior combo, nota de estilo, esquiva perfeita, armadilha, levantar,
  Golpe Conjunto, cena final perfeita, fase sem perder vida, o final da história e a vitória no difícil.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_AvisoDeConquista`: no `AoGanharConquista`, um selo de pincel no canto (nome da conquista, um gongo leve),
   3 s, sem tapar a vida dos monges. Várias seguidas entram em fila.
3. `WBP_Conquistas` no menu (item novo "Conquistas" ao lado de Opções, feito no Blueprint do menu): lista com nome,
   descrição, barra e selo apagado ou aceso; no alto "N de 20".
4. Conferir jogando (dá para adiantar editando `Saved/Progresso.txt`, que aceita `medida.inimigos=99`):
   - derrotar o 100º inimigo mostra Cem Sombras uma vez só, e ela continua ganha depois de fechar e abrir o jogo;
   - Novo Jogo mantém as conquistas; Apagar progresso as tira;
   - os finais aparecem como "???" até serem ganhos;
   - o aviso não aparece para os inimigos (só monges contam).
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-24/conquistas.mp4`.

## Regras
- **Originalidade:** nomes e textos nossos; nenhum nome de conquista de outro jogo.
- Nada pago. A taxa da Steam para ter a página é decisão do Felipe, fora deste cartão.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam, jogando.
- Vídeo e diário (alguma meta ficou fácil ou difícil demais?).

## Diário
(o PC escreve aqui)

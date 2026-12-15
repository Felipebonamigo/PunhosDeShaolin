# PC-66: pisão

**Objetivo:** fechar o combo com brutalidade. Hoje quem está caído não apanha. Com o pisão, o monge parado e com um
inimigo caído à frente (até 1,7 m, 35° e 90 cm para cada lado) aperta chute e pisa: só pega quem ainda está no chão (não
quem já levanta), tira 9 (Long) ou 10 (Shen), não levanta nem empurra, e quem morre fica no chão, sem voar. Cada
queda aguenta 2 pisões, somando os monges.
**O que o Felipe vê:** vídeo de 15 s: Long lança um inimigo, pisa duas vezes, o terceiro chute sai como chute
normal; depois um pisão que mata, com o sangue (se ligado).
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 (combate básico) e PC-11 (sangue) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSPisao.*`: quando o chute vira pisão, o limite por queda, `ResolverPisao` (o acerto no chão);
  `FAcertoEntrada::NoChao`; o pisão conta como chute no estilo. 4385 conferências.
- `Data/Golpes.csv`: `long.pisao` e `shen.pisao` (a IA não usa); linha "Pisão" na lista de golpes (**texto é
  rascunho à espera do Felipe**).
- Ponte: `UPDSComponenteCombate::GolpeDoBotao` troca o chute pelo pisão (`CaidosPerto`, uma esfera de 1,7 m);
  `ProcurarAcertos` deixa o pisão pegar só o caído e conta os pisões; `ReceberGolpe` resolve com `ResolverPisao`,
  mantém o caído no chão e não joga o corpo de quem morre.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Animação do pisão para Long e Shen (`AM_Long_Pisao`, `AM_Shen_Pisao`): da biblioteca que já usamos (Mixamo é
   grátis; uma linha em `docs/licencas.csv`). O pé desce no tempo do `Inicio` da tabela (0,16 s Long, 0,18 s Shen):
   se a animação pedir outro tempo, mudar a tabela e anotar aqui.
3. Conferir que a caixa do acerto pega o caído (ele está deitado: se a `Altura` ou o `Alcance` da tabela não
   alcançarem, ajustar e anotar).
4. Conferir: 2 pisões por queda; o terceiro chute sai normal; quem levanta não leva pisão; o pisão que mata deixa o
   corpo no chão; o chefe caído também leva.
5. O sangue no pisão: é golpe do pé (`ComOPe`), então o pisão que mata pode arrancar perna, como o chute. Conferir que
   fica bonito com o corpo no chão.
6. Vídeo em `docs/img/pc-66/pisao.mp4`.

## Regras
- Nada pago.
- Nada de copiar o golpe no chão de outro jogo (nome, pose característica): é um pisão seco de monge.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- A conferência do passo 4 passa.
- Vídeo e diário.

## Notas da revisão (09/12/2026)
- Martelar o chute não troca mais o pisão que ainda não desceu por um chute comum, e o segundo pisão sai emendando
  do primeiro. Desde 15/12/2026 o chute não cancela outro golpe (como no protótipo e na bíblia): golpeando, ele só
  sai como o segundo pisão, na recuperação do primeiro.
- O cone ficou de 35° e no máximo 90 cm para o lado: antes o chute virava pisão num caído que a caixa do acerto não
  alcançava.
- Em dupla, o pisão não lança nem anuncia lançamento; com arma na mão, o pisão é do pé (não gasta a arma); o caído
  pisado não é empurrado; o pisão é sempre acerto forte (tremor e clarão de forte; a coluna `Tremor` ficou 0).

## Diário
(o PC escreve aqui)

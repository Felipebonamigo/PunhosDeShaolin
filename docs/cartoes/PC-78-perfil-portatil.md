# PC-78: o perfil portátil (Switch 2) para os efeitos

**Objetivo:** o jogo escolhe um perfil de desempenho pela plataforma. O perfil completo vale no PC, no PS5 e no
Xbox Series X|S. O perfil portátil vale no Switch 2 e tem menos efeito na tela, com a mesma jogabilidade. No PC,
`-Perfil=portatil` simula o do Switch 2, para medir antes de ter o kit.
**O que o Felipe vê:** no PC, nada muda. Com `-Perfil=portatil`, menos sangue no chão e jatos mais leves, e o
golpe com a mesma força.
**Teto de tempo:** 1 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** nada novo (o sangue do PC-09 em diante).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDesempenho.*`: o perfil pela plataforma e os limites de cada um. No portátil: 12 partes e 30
  manchas no chão (o completo: 24 e 60), que somem em 20 s e 45 s (o completo: 30 s e 90 s), até 4 jatos (o
  completo: 7) e metade das partículas. 4899 conferências.
- Ponte: `UPDSInstanciaDoJogo::LimitesDeEfeitos()` e `GetEscalaDeEfeitos()`; o sangue e o subsistema da luta usam
  os limites; o jato recebe o parâmetro `EscalaDeEfeitos`. O log diz o perfil escolhido.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Nos Niagara de sangue, lascas e fumaça: um parâmetro de usuário `EscalaDeEfeitos` (float, padrão 1) que
   multiplica a quantidade de partículas. Nos outros efeitos grandes (poderes, Fúria, raio), ler
   `GetEscalaDeEfeitos()` ao criar e passar o mesmo parâmetro.
3. Medir no PC, no Pátio com 8 inimigos e 4 jogadores, o tempo de quadro com e sem `-Perfil=portatil` (`stat unit`
   e `stat gpu`). Anotar no diário. Isso não substitui medir no Switch 2, que só vem com o kit.
4. Captura lado a lado (completo e portátil) de uma finalização em `docs/img/pc-78/`: o Felipe aprova se o portátil
   continua forte o bastante.

## Regras
- A jogabilidade não muda entre os perfis: nada de número de combate aqui. A luz e a resolução do Switch 2 são da
  configuração de aparelho da plataforma, que vem com o kit (confidencial, fora deste repositório).
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- O log mostra "Perfil de desempenho: portatil" com o parâmetro, e a captura do passo 4 está aprovada.

## Diário

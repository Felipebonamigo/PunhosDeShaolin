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
2. Nos Niagara: um parâmetro de usuário `EscalaDeEfeitos` (float, padrão 1) que multiplica a quantidade de
   partículas. Todo efeito que o C++ cria já recebe o parâmetro (`UPDSInstanciaDoJogo::EscalarEfeito`): sangue,
   lascas, fumaça, o jorro do toco (`EfeitoDoToco`), a queima, os impactos dos projéteis e os efeitos das
   armadilhas (raio, toque, badalada, quebra, marca, parado). Basta criar o parâmetro nesses Niagara. Os efeitos
   criados em Blueprint (se houver, por exemplo a Fúria) leem `GetEscalaDeEfeitos()` ao criar e passam o mesmo
   parâmetro.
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

## Notas da revisão (09/12/2026)
- O jorro do desmembramento, a queima, os projéteis e as armadilhas também passam a escala (antes era só o jato).
- O log do perfil sai na abertura do jogo (`Init`); `-Perfil=` com nome errado avisa no log.
- O nome da plataforma do Switch 2 é um palpite ("switch" no nome): conferir com o kit.
- Os limites padrão do núcleo vêm das constantes do sangue (não repetem os números). 4920 conferências.

## Diário

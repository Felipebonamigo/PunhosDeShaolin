# PC-34: inimigos de elite

**Objetivo:** dar variedade às ondas. Um inimigo comum pode vir marcado como elite (Veterano, Veloz, Couraçado,
Furioso): mais vida, mais dano ou mais pressa, valendo mais pontos, e com um brilho de cor que mostra de longe que
ele é diferente. O jogador aprende a escolher em quem bater primeiro.
**O que o Felipe vê:** vídeo de 40 s: uma onda com duas elites de tipos diferentes (por exemplo, a onda 4 da fase
2, a única com Sombra e Bruto juntos) entre os comuns; o nome da elite na barra de vida; a elite aguentando mais
golpes. Para gravar, `pds.ChanceDeElite 1` no console (só no editor e no jogo de desenvolvimento).
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 (inimigos que lutam) e PC-08 (ondas) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSElites.*` e a tabela `Data/Elites.csv` (multiplicadores de vida, dano, velocidade e pontos,
  armadura, cor RRGGBB, fase mínima, peso no sorteio). Conquista "Caçador de Elites". 2468 conferências.
- `APDSDiretorDaFase` sorteia as elites ao soltar cada onda (e a cada entrada na Sobrevivência).
- `APDSInimigo`: `EhElite`, `GetIdDaElite`, `GetNomeDaElite`, `GetCorDaElite` (já em cor linear); vida, armadura,
  pontos e velocidade já saem com a elite; `UPDSComponenteCombate::DefinirMultiplicadorDeDano` cuida do dano.
- Revisão de 16/12/2026, já no código: o comando de console `pds.ChanceDeElite` (0 a 1; -1 volta à conta) força a
  chance de cada inimigo comum vir elite, para ensaiar e gravar (sem ele, a combinação do vídeo saía uma vez em
  mais de 70 tentativas). Continua no máximo duas por onda, com a fase mínima de cada elite e nunca no chefe; o
  tipo segue o peso da tabela. Não existe no jogo de loja.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Material dos inimigos: um parâmetro de brilho (contorno de Fresnel suave e os olhos), desligado por padrão. No
   BeginPlay do Blueprint base dos inimigos, se `EhElite`, ligar com `GetCorDaElite` (a elite já foi aplicada antes
   do `Super::BeginPlay`; sem elite a cor é branca, por isso testar `EhElite` antes). A cor vem linear e até 1: no
   emissivo, multiplicar pela intensidade. Uma partícula leve (brasa ou névoa da cor) nos pés, que não esconda o
   golpe.
3. Barra de vida do inimigo: o nome da elite em cima ("Veterano", "Couraçado"...), na cor dela. O nome é um só
   (masculino): mostrar só o nome da elite, não "Sombra Veterana".
4. Conferir jogando:
   - na fase 1, as duas primeiras ondas nunca têm elite; o chefe nunca é elite;
   - nunca mais de duas elites na mesma onda;
   - o Couraçado tem a armadura do Bruto: não cambaleia com soco comum, não é agarrado (o botão vira soco, menos
     tonto) e não voa no ataque em dupla; o Veloz chega primeiro; o Furioso tira mais;
   - matar uma elite dá mais pontos; a medida `elites` sobe (conquista com 25);
   - no Difícil aparecem mais; no Fácil, menos;
   - na Sobrevivência com a "Noite das Elites" do desafio do dia, elas vêm desde a onda 1 (a chance do dia soma à da
     arena, que é 0 antes da onda 3): é o combinado.
5. Ajustar `Data/Elites.csv` jogando, se alguma elite for chata em vez de desafiadora. Anotar no diário.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-34/elites.mp4`.

## Regras
- Nada pago. O brilho é do nosso estilo; nada de aura ou cor que lembre personagem de outro jogo.
- A cor da elite não pode ser a única pista: o nome na barra e a partícula também contam (ver acessibilidade).

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Vídeo e diário.

## Diário
(o PC escreve aqui)

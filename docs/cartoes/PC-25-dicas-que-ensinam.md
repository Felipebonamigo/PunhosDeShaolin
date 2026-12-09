# PC-25: dicas que ensinam jogando

**Objetivo:** quem nunca jogou descobrir a esquiva perfeita, a finalização, a Fúria, o Golpe Conjunto e o levantar do
companheiro sem tutorial. Uma faixa curta aparece na hora em que a dica serve (um inimigo ficou tonto: "agarre para
finalizar") e some sozinha. Uma de cada vez, com 4 s de respiro, a mais importante primeiro; a que esperou mais de
12 s perdeu a hora. Cada dica aparece poucas vezes no total (fica gravado), e há a opção de desligar no menu.
**O que o Felipe vê:** vídeo de 90 s da fase 1 com o progresso apagado: as dicas aparecendo na hora certa, no
controle e no teclado.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-05 (menu e opções) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDicas.*`, testado (843 conferências): a tabela `Data/Dicas.csv` (16 dicas), a fila com
  prioridade, o respiro, a espera máxima, as vezes vistas no progresso e a opção `dicas=sim|nao`.
- Instância: `AvisarDica(Gatilho)`, os eventos `AoMostrarDica` (id, texto, duração) e `AoEsconderDica`; a opção
  `bDicas` em `FPDSOpcoes`. O diretor passa o tempo das dicas.
- Gatilhos ligados: `comecouAFase`, `primeiroGolpeLevado`, `primeiraEsquiva`, `inimigoTonto`, `inimigoPoupado`,
  `cercado` (3 inimigos a 3,5 m), `comboDe5`, `chiCheio`, `notaSubiu`, `segurandoInimigo`, `companheiroCaido`,
  `doisChiCheio`, `chefeProtegido`, `cenaFinal`, `itemNoChao`.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Dica`: faixa de pincel no terço de baixo da tela, sem tapar as barras. (Desde o PC-74, a troca das marcas é
   da `UPDSInstanciaDoJogo::TrocarMarcasDeBotao`: ver aquele cartão.) Trocar as marcas `{soco}`, `{chute}`,
   `{agarrar}`, `{defesa}`, `{poder}`, `{furia}`, `{direcional}`, `{mover}`, `{provocar}` (PC-56) pelo desenho do botão do aparelho que o
   jogador 1 está usando (controle ou teclado). Entra e sai com um fade de 0,2 s.
3. No menu de opções, a caixa "Dicas" (`bDicas`).
4. Conferir jogando, com o progresso apagado:
   - a primeira dica sai pouco depois de a fase começar;
   - o primeiro inimigo tonto traz a dica da finalização, e não some antes de dar para ler;
   - duas dicas ao mesmo tempo saem uma depois da outra, nunca juntas;
   - fechar e abrir o jogo não repete as dicas já esgotadas;
   - desligar as dicas no menu apaga a faixa na hora;
   - com 2 monges, um caído sem vidas traz a dica de levantar.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-25/dicas.mp4`.

## Regras
- **Originalidade:** textos nossos, curtos (menos de 140 letras), sem nome de botão de outro jogo.
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam, jogando.
- Vídeo e diário: alguma dica veio na hora errada, ou atrapalhou a luta?

## Diário
(o PC escreve aqui)

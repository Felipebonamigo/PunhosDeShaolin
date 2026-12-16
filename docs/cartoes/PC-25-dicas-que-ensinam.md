# PC-25: dicas que ensinam jogando

**Objetivo:** quem nunca jogou descobrir a esquiva perfeita, a finalização, a Fúria, o Golpe Conjunto e o levantar do
companheiro sem tutorial. Uma faixa curta aparece na hora em que a dica serve (um inimigo ficou tonto: "agarre para
finalizar") e some sozinha. Uma de cada vez, com 4 s de respiro, a mais importante primeiro; a que esperou mais de
12 s perdeu a hora. Cada dica aparece poucas vezes no total (fica gravado), e há a opção de desligar no menu.
**O que o Felipe vê:** vídeo de 90 s da fase 1 com o progresso apagado: as dicas aparecendo na hora certa, no
controle e no teclado.
**Teto de tempo:** 3 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-09 (menu e opções) fechado.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSDicas.*`, testado (843 conferências): a tabela `Data/Dicas.csv` (20 dicas hoje), a fila com
  prioridade, o respiro, a espera máxima, as vezes vistas no progresso e a opção `dicas=sim|nao`.
- Instância: `AvisarDica(Gatilho, Jogador, bUrgente)`, os eventos `AoMostrarDica` (id, texto, duração, jogador) e
  `AoEsconderDica`; a opção `bDicas` em `FPDSOpcoes`. O diretor passa o tempo das dicas.
- Gatilhos ligados: `comecouAFase`, `primeiroGolpeLevado`, `primeiraEsquiva`, `inimigoTonto`, `inimigoPoupado`,
  `cercado` (3 inimigos a 3,5 m), `comboDe5`, `chiCheio`, `notaSubiu`, `segurandoInimigo`, `companheiroCaido`,
  `doisChiCheio`, `chefeProtegido`, `cenaFinal`, `itemNoChao`.
- Revisão de 16/12/2026, já no código:
  - a dica sabe quem a disparou (`Jogador` no `AoMostrarDica`; -1 é do grupo): "Segure {defesa}" do jogador 2 no
    controle mostra o botão do controle, mesmo com o jogador 1 no teclado;
  - `cercado`, `companheiroCaido` e `doisChiCheio` saem quando a situação começa (uma vez por queda, por cerco, por
    encher), não a cada quadro (antes a mesma situação gastava todas as vezes da dica seguidas);
  - a da cena final é urgente: tira a da tela e aparece na hora (a cena dura uns 2 s);
  - nas cenas que param a luta, no resultado e no santuário a da tela some e nenhuma aparece por cima;
  - desligar as dicas (pela pausa) apaga a faixa na hora;
  - sem ninguém ouvindo o `AoMostrarDica` (antes deste cartão, ou num mapa sem a faixa), nenhuma conta como vista.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Dica`: faixa de pincel no terço de baixo da tela, sem tapar as barras. (Desde o PC-74, a troca das marcas é
   da `UPDSInstanciaDoJogo::TrocarMarcasDeBotao`: ver aquele cartão.) Trocar as marcas `{soco}`, `{chute}`,
   `{agarrar}`, `{defesa}`, `{poder}`, `{furia}`, `{direcional}`, `{mover}`, `{provocar}` (PC-56) pelo desenho do
   botão do aparelho do `Jogador` que veio no `AoMostrarDica` (o do jogador 1 quando vier -1). Entra e sai com um fade
   de 0,2 s. Um só `WBP_Dica` (do jogador 1), não um por controle. Some no `AoEsconderDica`, não num relógio próprio
   (o tempo do C++ anda com a câmera lenta); se a faixa viver fora do mapa, esconder também ao carregar outro mapa.
3. No menu de opções, a caixa "Dicas" (`bDicas`).
4. Conferir jogando, com o progresso apagado:
   - a primeira dica sai pouco depois de a fase começar;
   - o primeiro inimigo tonto traz a dica da finalização, e não some antes de dar para ler;
   - duas dicas ao mesmo tempo saem uma depois da outra, nunca juntas;
   - fechar e abrir o jogo não repete as dicas já esgotadas;
   - desligar as dicas no menu apaga a faixa na hora;
   - com 2 monges, um caído sem vidas traz a dica de levantar uma vez (não de novo enquanto ele está caído);
   - nenhuma dica aparece por cima de uma cena, do resultado ou do santuário;
   - a dica da cena final aparece durante a cena, não depois.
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

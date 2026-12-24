# Online depois: como deixar o caminho aberto

Decisão do Felipe em 24/12/2026: o jogo sai com cooperativo **só local**, mas o código fica **preparado para um online
futuro**. Preparar não é fazer: nada de replicação, servidor ou tela de sala agora. São regras baratas para o código
novo não fechar a porta. O online em si continua sendo um projeto grande, com design aprovado antes.

## O desenho provável
Um jogador é o anfitrião: o jogo dele decide golpe, dano, inimigo e onda, e manda o resultado aos outros. Os outros
mandam só botões e direção. Combina com a Unreal e com o núcleo, onde as regras já vivem. É hipótese, não decisão:
atraso de rede em jogo de luta (defesa, aparar, esquiva perfeita) pede um protótipo medido antes de escolher.

## Regras para o código novo
1. **Regra de jogo no núcleo**, sem Unreal, tela ou som (já é a regra 1 do `CLAUDE.md`).
2. **Botão vira pedido:** a entrada só chama o componente de combate (`Soco()`, `DefinirDefesa()`...). Ela nunca muda
   vida, chi ou posição de outro lutador.
3. **Sorteio que muda a luta** sai de `UPDSSubsistemaLuta::GetAleatorio()`. `FMath::Rand` só para enfeite.
4. **Efeito separado de resultado:** som, sangue, tremor e texto reagem aos eventos do combate e nunca decidem nada.
5. **Jogador não é controle local:** não supor que todo monge tem um controle neste aparelho, nem que o jogador 1 é o
   dono da câmera. Código novo que dependa disso entra na lista abaixo.
6. **Tempo da luta** é o tempo do mundo, não o relógio do computador.

## O que já ajuda (lido no código em 24/12/2026)
- Regras e números no núcleo e nos CSVs; soco, chute, especial e defesa passam pelo componente de combate.
- Os sorteios da luta (IA, elites, itens, ondas) usam um gerador só, com semente, no subsistema de luta. O
  `FMath` só aparece em sangue e na frase do carregamento.

## O que teria de mudar no dia
| Onde | Por que é só local |
|---|---|
| `PDSControleDoJogador.cpp` e `PDSLutador.cpp`, `GetAuthGameMode` | O modo de jogo só existe no anfitrião; entrar, pausar e afins virariam pedidos a ele |
| `PDSModoDeLuta.cpp`, `CreatePlayer` | Cria jogadores deste aparelho; falta o caminho de quem chega pela rede |
| `PDSLutador.cpp`, `Vizinho()` | O teclado dividido supõe que o segundo jogador está no mesmo teclado |
| `PDSComponenteCombate.cpp`, tremor; `PDSSubsistemaLuta.cpp`, legendas de som | Usam a vista do jogador 1 deste aparelho |
| `PDSInimigo.cpp`, direção da tela | Fora do trilho, lê a câmera do primeiro controle: a IA dependeria da tela de alguém |
| Congelamento, câmera lenta e pausa | Mudam o tempo do ator ou do mundo inteiro; teriam de valer igual para todos |
| Pulo e movimento em `PDSLutador.cpp` | Mexem direto no corpo, sem passar por um pedido ao anfitrião |

A lista saiu de busca no código, não de um teste em rede. Pode faltar coisa.

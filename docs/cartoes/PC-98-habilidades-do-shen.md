# PC-98: as seis habilidades do Shen

**Objetivo:** as seis habilidades do Shen funcionando e bonitas, cada uma mudando de verdade como se luta.
**O que o Felipe vê:** vídeo de 60 a 90 s no `L_Treino`, uma habilidade por vez contra um grupo de inimigos, e uma
luta curta com cada lado inteiro.
**Teto de tempo:** 12 h (2 h por habilidade). Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-96 (a tela da árvore) e PC-14 (os poderes de cada monge) fechados.

## As habilidades
| Id | O que faz | Imagem que se busca |
|---|---|---|
| `raizDePedra` | Aparar no tempo certo prende os pés do inimigo | O piso quebra e a pedra fecha no tornozelo, com pó e lascas |
| `tempestadeViva` | Anda durante a Tempestade do Bastão e devolve projéteis | Areia e poeira sobem com o giro, e o que ele devolve sai coberto de pó |
| `muralha` | O Racha-Montanha ergue um muro por 4 s; o inimigo quica nele | Laje que rasga o chão e depois desmorona |
| `ecoTriplo` | Dois bastões de areia e poeira acompanham o Bastão Eco | Silhuetas de areia que se desfazem no fim da volta |
| `peleDeJade` | Segurar o poder: aguenta 3 golpes e estoura em volta | Jade translúcido com luz por dentro, trincando a cada golpe |
| `quedaDoCeu` | O poder no ar: some no alto e desce de bastão | Sombra no chão antes, cratera e onda de pó depois |

O lado se chamava Vento e agora é **Bastão** (26/12/2026: o ar é do Yun). Trocar também o id `vento` de `Data/Habilidades.csv` e a cor da
coluna no santuário (`PDSColunaDoSantuario.cpp`).

## Passos
1. Uma habilidade de cada vez, até o fim: regra no núcleo, ponte, animação, efeito, som, captura.
2. Ordem: `raizDePedra`, `tempestadeViva`, `muralha` (usa o quique na parede), `ecoTriplo`, `peleDeJade`, `quedaDoCeu`.
3. Mostrar a primeira ao Felipe antes de fazer as outras: ela acerta o nível do visual.
4. Medir o quadro com 8 inimigos e a habilidade mais pesada na tela.
5. Atualizar a lista de golpes da pausa e o vídeo em `docs/img/pc-98/`.

## Regras
- Os números (dano, chi, tempo, alcance) entram em `Data/`, junto com o efeito que os usa, e se acertam jogando.
- Regra nova vai para o núcleo com teste visto falhar antes; a ponte só chama (`docs/online-depois.md`).
- Sempre pelo `UPDSInstanciaDoJogo::TemHabilidade(Jogador, Habilidade)`: sem a habilidade, o golpe fica como é hoje.
- 60 fps com 8 inimigos; a opção "Clarões" desligada suaviza; versão leve no Switch 2.
- Nada de forma ou nome de golpe de outro jogo (`docs/arvore-de-habilidades.md`, "Originalidade"). Nada pago.

## Critério de pronto
- As seis funcionam e somem quando a escolha é outra; 16,6 ms por quadro com 8 inimigos; o Felipe aprovou o vídeo.

## Diário
(o PC escreve aqui)

---
name: aprovar-visual
description: 'Confere o visual de uma cena, modelo, material ou efeito deste jogo contra a régua do estúdio: referência real, captura nas mesmas condições, olhar a imagem, pontuar luz, materiais, escala, assentamento, profundidade, variação, coerência e desempenho, e registrar a aprovação. Use quando o Felipe perguntar "ficou bonito?", "está realista?" ou "aprova o visual", antes de dizer que um efeito, um modelo ou um material está pronto, e ao fechar qualquer lote visual.'
---
# Aprovar o visual

> Rotina comum do estúdio: é igual em todos os jogos e se muda no `estudio-personagem` (`Fabrica/rotinas/`), nunca aqui.
> **Antes de começar, leia a seção `## aprovar-visual` do `.claude/jogo.md`.** Onde ela e este texto falarem da mesma coisa, vale a dela.

**Sem captura olhada, não há aprovação.** Teste verde não aprova imagem. A régua abaixo ajuda a olhar; quem aprova é o Felipe, jogando.

## Passo a passo

1. **Diga o que se aprova**: uma cena, um modelo, um material ou um efeito. Fixe ângulo, hora do dia, resolução e câmera, para a captura de depois ser comparável com a de antes.
2. **Pegue uma referência real** do mesmo assunto: foto do Felipe ou de fonte livre (Poly Haven, Wikimedia Commons CC0 ou CC BY). Guarde só o link e a licença no registro de aprovações, não a imagem no git. Nada de marca real nem silhueta famosa copiada.
3. **Capture antes e depois**, com o mesmo roteiro. Os comandos e a pasta das capturas estão na seção do jogo.
4. **Olhe as imagens com a ferramenta Read**, a de referência e as duas capturas, lado a lado. Descreva em uma frase o que vê antes de pontuar.
5. **Pontue na régua** (abaixo).
6. **Meça o desempenho** no mesmo quadro, com a ferramenta do jogo.
7. **Registre** uma linha no registro de aprovações do jogo (data, o que, caminho das capturas, notas por linha, média, veredito, link da referência).
8. **Diga o veredito em uma linha** e feche com a linha do princípio do estúdio: o que isto mudou na diversão e no visual.

## A régua (nota 0, 1 ou 2 em cada linha)

| # | Pergunta | 0 | 2 |
|---|---|---|---|
| 1 | **Luz e exposição.** Sol, céu e sombras contam a mesma hora do dia? | céu estourado ou preto, luz chapada, sombra sem direção | direção e cor coerentes, sombra com forma, exposição que não esmaga nem estoura |
| 2 | **Materiais.** Parece plástico ou parece o material? | rugosidade uniforme, brilho de brinquedo | rugosidade que varia, desgaste nas bordas, reflexo certo para o material |
| 3 | **Escala e proporção.** Tudo tem o tamanho real? | porta de 3 m, carro de 3 m, textura gigante num prop | medidas reais (porta ~2 m, carro ~4,5 m) e densidade de textura parecida entre assets |
| 4 | **Assentamento.** Os objetos pisam no chão? | flutuando, sem sombra de contato, costura aparente | contato com oclusão, pivô no chão, sem costura |
| 5 | **Profundidade.** Há primeiro plano, meio e fundo? | tudo na mesma distância, sem atmosfera | névoa ou atmosfera leve, planos legíveis |
| 6 | **Variação.** Parece repetido? | o mesmo modelo ou a mesma textura em fila | mistura de modelos, sujeira, textura sem repetição visível |
| 7 | **Coerência.** Tudo parece do mesmo mundo? | modelo do Meshy com sombra queimada ao lado de material físico, paletas brigando | cor, desgaste e nível de detalhe combinando |
| 8 | **Movimento** (só se mexer). Tem peso? | desliza, pé fora do chão, sem inércia | peso, apoio, inércia |
| 9 | **Desempenho.** O quadro aguenta? | abaixo da meta ou sem medida | meta atingida, medida no mesmo quadro da captura |

Linha que não se aplica à captura (por exemplo, movimento numa imagem parada) fica fora da conta.
**Pronto para o Felipe ver** = nenhuma linha com 0 e média de 1,5 ou mais. Senão, liste as 3 correções que mais mudam a imagem e volte a capturar.

### Se o modelo foi gerado por IA (Meshy, TRELLIS)

Antes de pontuar, confira o arquivo: triângulos dentro do teto do jogo, UV sem esticar, mapa de cor **sem sombra queimada** (a luz do jogo é que faz a sombra), rugosidade e normal presentes, escala em metros, pivô no chão, linha no registro de licenças do jogo, `gerado_por_ia` marcado e, se gastou crédito, o gasto no livro-caixa. Modelo que falha aqui volta para o Blender, não para a régua.

## Na nuvem

A nuvem não abre o Unreal. Peça a captura ao PC ou leia as imagens que o Felipe mandar. Nunca afirme nada visual sem ter olhado a imagem.

# Modelos 3D bem feitos com o que já temos (Gemini, Claude e fontes grátis)

Pesquisa de 28/12/2026 para o cartão PC-106. Nada foi baixado, instalado, comprado ou testado: isto é leitura de páginas, dos nossos
arquivos e da Unreal instalada no PC. O TRELLIS e o Meshy ficaram de fora, porque a sessão principal já cuida deles.
Os números entre colchetes levam às fontes, no fim.

## Recomendação

1. **O Gemini não faz modelo 3D.** Ele faz imagem e vídeo. Serve para o desenho e para a pintura, não para a forma.
2. **O Claude faz bem objeto, arma e construção no Blender. Bicho e rosto realistas, não.** Foi por isso que o lobo ficou ruim.
3. **Lobo:** partir de um lobo pronto e grátis da loja da Epic (Animal Variety Pack), já com ossos e pelo pintado. O Claude põe as raízes, o
   musgo e as cores da folha do Gemini e o prende nos ossos do jogo. Custo: R$ 0.
4. **Gente:** ficar no MetaHuman, que já é o corpo do Long. Faltam a pele em alta e o rosto que mexe, que pedem a entrada do Felipe na conta da
   Epic, e a roupa pintada com as fotos do Gemini. Custo: R$ 0.
5. **Objetos, armas e cenário:** folha de quatro lados no Gemini e o Claude modela no Blender. Custo: R$ 0.

**O que o Felipe faz:** (a) na Fab, com a conta dele, "Adicionar à Biblioteca" no Animal Variety Pack; (b) entrar na conta da Epic quando o editor
pedir; (c) dizer se gostou do lobo e do Long vistos no jogo.

Se o TRELLIS der um lobo melhor, ele troca de lugar com o da Fab; o resto do caminho (pintura, ossos, jogo) é o mesmo.

## Comparação dos caminhos

A qualidade esperada é julgamento meu, a partir das fontes e das imagens que vi, para a câmera do nosso jogo (corpo inteiro, de longe).
"Já pago" quer dizer: dentro das assinaturas que o Felipe já tem.

| Caminho | Bicho | Gente | Objeto | Custo | O que o Felipe faz | Licença para vender o jogo | Esforço | Risco |
|---|---|---|---|---|---|---|---|---|
| **Lobo grátis da Fab + raízes e pintura nossas** | Boa | não serve | não serve | R$ 0 | Pegar na Fab | Sim, Licença Padrão da Fab [1][2] | Médio | Lobo de 2018, conhecido de outros jogos; a ficha só cita a Unreal até a 5.5 |
| **MetaHuman completo + roupa pintada com o Gemini** | não serve | Muito boa no corpo e no rosto; boa na roupa | não serve | R$ 0 | Entrar na conta da Epic | Sim, grátis até US$ 1 milhão por ano [3] | Médio | Peso com 8 na tela, a medir |
| **Gemini desenha 4 lados, Claude modela no Blender** | Fraca | Média de longe, fraca de perto | Boa | R$ 0 (já pago) | Escolher o desenho | Sim, é nosso [4] | Baixo em objeto, alto em gente | Os lados do desenho não combinam entre si |
| Claude sozinho por script (o de hoje) | Fraca | Fraca | Boa | R$ 0 (já pago) | Aprovar | Sim | Alto em bicho | Repetir o que já não agradou |
| Malha gerada por IA (TRELLIS ou outra) virando MetaHuman | não serve | Boa no corpo; roupa larga estraga | não serve | R$ 0 | Entrar na conta da Epic | Sim, se a IA da malha permitir | Médio | A roupa vira pele inchada [5] |
| Outras IAs abertas no PC (TripoSG, Hunyuan3D-2mv) | Média a boa, só a forma | Média | Boa | R$ 0 | Nada | TripoSG: MIT, com ressalvas. Hunyuan: **não** (veja abaixo) | Médio | Ossos, pintura e redução por nossa conta |
| Vídeo girando + fotogrametria ou Gaussian Splatting | Fraca a média | Fraca a média | Média | R$ 0 (já pago) | Gerar os vídeos | Depende do programa | Alto | Vídeo de IA muda a forma no meio do giro |
| Corpo base grátis (Blender Studio, MakeHuman) | não achei bicho | Média | não serve | R$ 0 | Nada | CC0 | Alto | O MetaHuman já faz melhor |
| Lobo pago da Fab (só para saber) | RetroStyle: não avaliei. Animalia: muito boa | não serve | não serve | R$ 118,59 ou R$ 564,92 [6][7] | Aprovar a compra | Licença a conferir na compra | Baixo | Gasto; **não recomendo antes de ver o grátis** |

## 1. O que o Gemini entrega em 3D

**Não existe saída de malha (GLB, OBJ ou STL) em nenhum lugar que eu tenha achado.**

- A lista oficial de modelos do Google não tem nenhum que devolva 3D [8, lida em 28/12/2026, sem data na página].
- Nas novidades do Gemini de 2026 a única menção a 3D é de 13/10/2026: "criar um modelo 3D interativo", que é uma cena para girar dentro da
  conversa, não um arquivo de jogo [9]. Ele também escreve código para o Blender, o que o Claude já faz aqui.
- Sites como "gemini3d" vendem GLB, mas **não são do Google**. Ficar longe.
- O Genie 4 gera um mundo em vídeo, não malha, e é cobrado à parte (US$ 0,10 por segundo) [10].

**Incluído na assinatura Pro**

- Imagens com o Nano Banana 3, lançado no aplicativo em 08/12/2026 [11]: até 10 por pedido, baixadas em 2K, com fundo transparente em PNG e
  aceitando imagens de referência [12].
- Vídeo com o Gemini Omni 1.2 Flash: de 3 a 10 segundos, aceitando até 5 imagens e 1 vídeo de referência [13].
- O limite não é um número: a página diz "4 vezes o padrão", renovado a cada 5 horas, até um teto semanal. Vídeo é o que mais gasta [14].
- Google Flow (site de vídeo): 1.000 créditos por mês. Um vídeo de 10 segundos em 720p gasta 30 [15].

**Cobrado à parte, pela API** [10] (dólar a cerca de R$ 5,65 em 27/12/2026 [16], sem imposto)

- Imagem 2K do Nano Banana 3: US$ 0,0504, cerca de R$ 0,28. Em 4K: US$ 0,113, cerca de R$ 0,64.
- Vídeo de 10 segundos em 720p: cerca de US$ 0,70, ou R$ 3,95.
- Os dois não têm faixa grátis na API.
- **Mapas de profundidade e de normais** alinhados com a imagem existem no Nano Banana 3, documentados só para a API [17]. Não achei prova de
  que o aplicativo os entregue com a mesma precisão. Um mapa desses descreve um lado só: ajuda no relevo da roupa e do pelo, não faz o corpo.

**De quem é a imagem:** o Google diz que não reivindica a posse do que geramos [4, termos em vigor desde 30/07/2026]. Os termos não falam de
venda diretamente. Proíbem dizer que foi feito por gente e usar o resultado para treinar outra IA.

## 2. O que o Claude consegue no Blender

- **Conector oficial:** a Anthropic anunciou em 28/04/2026 um conector para o Blender, feito pelos desenvolvedores do Blender [18]. Ele deixa o
  Claude mexer no Blender aberto. Pede o Blender 5.1 ou mais novo [19]. **Para nós muda pouco:** já rodamos o Blender por script, e o conector usa
  os mesmos comandos. Ganha-se em ver a cena ao vivo, não em qualidade de forma.
- **Funciona bem:** objetos duros, ferramentas, máquinas, móveis, veículos, arrumação de cena, luz, material [20][21].
- **Não funciona bem:** formas orgânicas, rosto, cabelo, peso de osso e animação [21][22].

Exemplos reais:

- **`nano-banana-3d`** (código aberto, licença MIT, última mudança em 22/12/2026) [20]. É o nosso caso: uma folha de quatro lados do Nano Banana 3 e o
  Claude modelando no Blender. Uma lanterna saiu com 4.636 triângulos, pronta para jogo. Um mago realista, feito pelo Claude Opus 5.6, tem
  117.902 triângulos. Vi as fotos: de longe convence, de perto o rosto é borrado e o cabelo vira cordão. A versão caprichada tem rosto bom, mas
  1,86 milhão de triângulos, e o autor avisa que é para filme, não para jogo. Nada disso vem com ossos.
- **3DCodeBench** (02/06/2026) [23]: 212 objetos, incluindo bichos. O Claude Opus 4.7 fez o código rodar quase sempre, mas a forma tendia a
  peças simples soltas no ar. Deixar a IA tentar de novo consertou erro de código e **não melhorou a forma**. O modelo é anterior ao atual.
- **Teste de um iniciante japonês** (30/04/2026) [22]: uma rosca ficou pronta para jogo; um boneco de anime saiu com cabelo e silhueta errados.

**Conclusão:** insistir em esculpir o lobo por conta não é falta de capricho, é a ferramenta errada.

## 3. Combinações com o Gemini fazendo a imagem

**Vistas de vários lados: útil, com conferência.** O próprio Google ensina a girar o personagem pedindo um ângulo por vez e devolvendo as imagens
já feitas como referência [17]. Mesmo assim os lados podem discordar: na lanterna acima, as barras apareciam em lugares diferentes na frente e
no lado [20], e um estudo de 2026 avisa que imagens de vários lados do Nano Banana Pro podem discordar entre si [24]. As nossas três folhas estão boas. Falta o quarto
lado, e uma imagem grande por lado em vez de três numa folha só, para a pintura não sair borrada.

**Pintar a malha com as imagens: é o melhor uso do Gemini.** Cada imagem é projetada como um slide sobre o modelo, e as partes que nenhuma foto vê
são completadas. O `nano-banana-3d` faz isso por script, e o código pode ser lido e aproveitado [20]. Dois cuidados: pedir luz chapada, sem
sombra, senão a sombra fica pintada para sempre; e esperar emenda nos lados e no meio das pernas.

**Vídeo girando + reconstrução: não recomendo.** O exemplo mais próximo que achei usou outro gerador de vídeo (MiniMax): as 94 imagens encaixaram
e saiu um personagem reconhecível, com sujeira flutuando na cabeça e nos ombros [25]. O autor avisa que encaixar não garante forma certa. O
resultado é uma nuvem de pontos, não malha limpa com ossos. Licenças: COLMAP é livre (BSD) [26]; Brush é livre (Apache 2.0) e só entrega a nuvem [27];
RealityScan é grátis para quem fatura menos de US$ 1 milhão [28]; o Gaussian Splatting original (Inria) **proíbe uso comercial** [29].

**Malha de IA virando MetaHuman: a surpresa boa da pesquisa.** A Unreal tem a ferramenta "From Custom Mesh", que aceita malha gerada por IA e
devolve um MetaHuman com ossos e rosto prontos [5]. **Conferi no nosso PC:** a 5.8.4 já a traz, com exemplo em Python
(`example_conform_from_custom_mesh.py`, no plugin MetaHumanCharacter), então dá para rodar por script. O limite: a roupa larga é lida como se fosse
corpo. Por isso a malha precisa ser de uma pessoa de roupa justa, em pose A, e a roupa é feita à parte.

**Outras IAs abertas, se o TRELLIS não servir**

- **TripoSG:** código e pesos MIT, a partir de 8 GB de placa, só a forma [30]. O removedor de fundo que vem junto não é comercial: usar imagem já
  recortada. O aplicativo do Gemini já baixa com fundo transparente.
- **Hunyuan3D-2mv:** aceita várias vistas, que é o que temos. Mas a licença **não vale na União Europeia, no Reino Unido e na Coreia do Sul**, nem
  para o que ele gera [31]. Um jogo vendido no mundo todo pela Steam esbarra nisso. **Descartado.**

## 4. Fontes grátis e licenças

| Fonte | O que tem | Pode vender o jogo? | Serve para nós? |
|---|---|---|---|
| **Animal Variety Pack** (PROTOFACTOR, na Fab) [1] | Lobo, raposa, cervos, porco e corvo. Lobo: 10.110 triângulos, 33 ossos, pintura 4096, 26 animações | Sim: Licença Padrão da Fab. Pode modificar e guardar em repositório privado; não pode repassar o arquivo solto [2] | **Sim, para o lobo.** Vi a foto: três lobos realistas, boca aberta com dentes. Os outros bichos servem à floresta |
| **MetaHuman** [3] | Gente realista com ossos e rosto | Sim: grátis até US$ 1 milhão por ano. Pode usar junto com IA, não pode treinar IA com ele | **Sim, já usamos** |
| **Human Base Meshes** (Blender Studio) [32] | Corpos e cabeças lisos | Sim: CC0 | Reserva |
| **MakeHuman / MPFB** [33] | Corpos ajustáveis | Sim: a parte principal é CC0; pacotes de terceiros, conferir um a um | Reserva |
| **Poly Haven** [34] | Objetos, texturas e luz de ambiente fotorrealistas | Sim: CC0 | **Sim, para o cenário** |
| **Quaternius** [35] | 12 bichos animados | Sim: CC0 | Não: estilo desenho |
| Lobo do BlendSwap [36] | Lobo com 318 vértices | Sim: CC0 | Não: simples demais |
| Lobos "demo" da WildMesh no Sketchfab [37] | Lobos realistas | **Não:** a versão grátis é só para uso pessoal | Não |

Não achei nenhum lobo realista, com ossos e CC0.

**Cuidado com o lobo da Fab:** a ficha diz "Permite uso com IA: Não". O contrato proíbe usá-lo para **treinar** IA [2]. Trabalhar nele no Blender e
pintar por cima com imagem nossa não é isso. Por segurança, **não mandar foto nem arquivo dele ao Gemini ou a outra IA de imagem**: a folha do
Lobo-Raiz já existe e basta.

**Steam:** arte feita com IA que o jogador vê precisa ser declarada na ficha do jogo [38]. Na `licencas.csv`, o lobo da Fab entra com `gerado_por_ia` = não, e a
pintura e as raízes numa linha própria, com sim.

## Passo a passo: Lobo-Raiz

1. **Felipe:** na Fab, "Adicionar à Biblioteca" no [Animal Variety Pack](https://www.fab.com/listings/2dd7964c-a601-4264-a53d-465dcae1644c). É grátis.
   Conferir se ainda aparece "Grátis" e "Licença padrão".
2. **Trazer para a Unreal.** A ficha cita até a versão 5.5. Se a 5.8 não aparecer, colocar num projeto à parte e migrar só a pasta do lobo.
   Guardar só no repositório privado da arte. Escrever a linha na `docs/licencas.csv`.
3. **Olhar antes de trabalhar.** Uma foto do lobo no pátio, com a câmera do jogo, ao lado do atual e do melhor do TRELLIS. O Felipe escolhe aqui.
   Se não gostar, para: gastou-se pouco.
4. **Levar ao Blender** (exportar em FBX) e ajustar tamanho e pose às medidas de `Tools/lobo.py`.
5. **Prender nos nossos ossos.** O lobo já vem com o peso de cada osso. Em vez de refazer, trocar os nomes: a perna da frente dele vira `upperarm`,
   `lowerarm` e `hand`; a de trás, `thigh`, `calf`, `foot` e `ball`; a coluna e o pescoço, `spine_01` a `spine_05`, `neck_01`, `neck_02` e
   `head`. Osso sem par (cauda, orelha, mandíbula) soma o peso no pai. Assim continuam valendo as animações, o sangue e os cortes.
   A mandíbula e a cauda ficam paradas, como hoje. Mexer nelas pediria ossos novos e é outro trabalho.
6. **Fazer dele o Lobo-Raiz.** Aproveitar do `esculpir-lobo.py` só as raízes, o musgo e os olhos verdes, que são o que o script faz bem. Alargar o
   pescoço e a cernelha para a silhueta da folha.
7. **Pintar.** Pedir ao Gemini, numa conversa nova, uma imagem por lado (os dois lados, frente, costas e de cima), partindo da folha aprovada:
   "Crie uma imagem deste mesmo lobo, vista exatamente de lado, sem perspectiva, luz chapada sem sombra, fundo cinza liso, corpo inteiro, 2K".
   Projetar no Blender misturando com a pintura original, que segura o que as fotos não veem.
8. **Pelo.** Começar com a pintura e poucas mechas em tiras no pescoço, no dorso e na cauda. Pelo de fios fica fora: pesa com 8 na tela e no Switch 2.
9. **Provar no jogo:** cortes refeitos com `cortar-corpo.py`, os testes do PC-15, 60 fps com 8 lobos e vídeo ao lado do antigo.

O teto continua o do cartão: 6 horas. A forma vem pronta; o risco está nos passos 5 e 7.

## Passo a passo: personagem humano (Long)

O corpo do Long **já é MetaHuman**. A foto `docs/img/pc-02/long-traje-ensaio.jpg` mostra que o mais fraco não é a forma: é a pele lisa de boneco e o pano
sem detalhe. O PC-02 anota que o rosto que mexe, as texturas altas e a montagem final esperam a entrada na conta da Epic.

1. **Felipe:** entrar na conta da Epic quando o editor abrir a página.
2. **Montar o MetaHuman completo** com o script do PC-02 (`-NuvemDaEpic`): pele em alta, sobrancelha, olhos e rosto que mexe. É provável que seja o
   maior ganho pelo menor trabalho.
3. **Rosto.** Aproximar da folha com os controles do MetaHuman. Se não chegar, gerar no Gemini a mesma pessoa **de roupa justa, em pose A, olhos
   abertos**, passar pela IA de malha e usar o "From Custom Mesh". O rosto tem de ser inventado, nunca de pessoa real.
4. **Roupa.** Manter a do `vestir.py`, que já segue os ossos e já tem cortes, e corrigir a silhueta pela folha: tecido mais pesado, barra desfiada,
   faixa mais larga.
5. **Pintar a roupa** com uma imagem do Gemini por lado (frente, costas e os dois lados), luz chapada, e uma de perto do tecido para o detalhe fino.
   Corpo e rosto ficam com a pele do MetaHuman.
6. **Peso.** O Long de hoje tem 134.928 triângulos. Medir com quatro monges e 8 inimigos antes de passar aos outros.
7. **Ver no jogo** ao lado do antigo. Aprovado o Long, repetir com o Sombra, em que o capuz e a máscara dispensam o rosto.

**Armas e objetos:** folha 2 x 2 no Gemini (frente, direita, costas, esquerda, sem perspectiva), o Claude mede, modela e compara com a folha. Peças
finas, como corda e corrente, são feitas à parte. O texto do pedido está pronto no `nano-banana-3d` [20].

## O que não deu para confirmar

- **Qualidade do lobo da Fab no nosso jogo.** Só vi a foto da loja. Também não abri o pacote para ver o nome dos ossos nem testei na 5.8.
- **Se o aplicativo do Gemini faz bons mapas de profundidade e de normais.** A documentação fala só da API.
- **Quantas imagens e vídeos por dia o Pro dá.** O Google não publica o número.
- **Vídeo do Gemini em reconstrução 3D.** Não achei teste com Veo nem Omni; o exemplo usado é de outro gerador.
- **O Claude Opus 5.6 em bicho realista.** Os testes medidos são de modelos anteriores; do 5.6 só achei o mago.
- **Licença do conector do Blender e a etiqueta CC0 dos corpos no blender.org.** O site bloqueou a leitura; usei buscas e o CG Channel.
- **O texto completo do contrato da Unreal.** Li a página de licença do MetaHuman, não o contrato inteiro.
- **Preços das lojas** mudam: valem para 28/12/2026.
- Várias páginas do Google, da Epic e do GitHub não mostram data. Onde falta data, vale o dia da leitura.

## Fontes

Lidas em 28/12/2026. "Sem data" quer dizer que a página não mostra uma. "Pela busca" quer dizer que li o resumo da busca, não a página.

1. [Animal Variety Pack, Fab](https://www.fab.com/listings/2dd7964c-a601-4264-a53d-465dcae1644c): publicado em 30/10/2018, atualizado em 31/07/2024
2. [Contrato da Fab](https://www.fab.com/eula): 01/10/2024 (seções 5, 6 e 16-l)
3. [Licença do MetaHuman](https://www.metahuman.com/license): sem data
4. [Termos do Google](https://policies.google.com/terms?hl=en): em vigor desde 30/07/2026
5. [From Custom Mesh, documentação do MetaHuman](https://dev.epicgames.com/documentation/metahuman/metahuman-creator-from-custom-mesh-tool-in-unreal-engine?lang=en-US): sem data; ferramenta e exemplo conferidos na Unreal 5.8.4 do PC
6. [Realistic Grey Wolf, RetroStyle, Fab](https://www.fab.com/listings/f397c884-8617-4159-ae52-ba237ec19aa7): sem data
7. [Animalia Gray Wolf, Fab](https://www.fab.com/listings/82365785-fa5a-43ee-8c30-0f70607ee22a): sem data
8. [Modelos da API do Gemini](https://aistudio.google.com/docs/models): sem data
9. [Novidades do Gemini](https://gemini.google/release-notes/): última entrada em 15/12/2026
10. [Preços da API do Gemini](https://aistudio.google.com/docs/pricing): sem data
11. [Lançamento do Nano Banana 3, SmartScope](https://smartscope.blog/en/blog/nano-banana-3-rolling-out-gemini-december-8-2026/): 08/12/2026, pela busca
12. [Imagens no Gemini, ajuda do Google](https://support.google.com/gemini/answer/14286560?hl=en): sem data
13. [Vídeos no Gemini, ajuda do Google](https://support.google.com/gemini/answer/16126339?hl=en): sem data
14. [Limites do Gemini, ajuda do Google](https://support.google.com/gemini/answer/16275805?hl=en): sem data
15. [Créditos do Google Flow](https://support.google.com/flow/answer/16526234?hl=en): sem data
16. [Dólar hoje](https://www.dolarhoje.net.br/): 27/12/2026, pela busca
17. [Geração de imagens, API do Gemini](https://aistudio.google.com/docs/image-generation): sem data
18. [Claude for Creative Work, Anthropic](https://www.anthropic.com/news/claude-for-creative-work): 28/04/2026, atualizada em 01/05/2026
19. [Servidor MCP do Blender Lab](https://www.blender.org/lab/mcp-server/): pela busca
20. [nano-banana-3d, GitHub](https://github.com/MateuszJuszczyk/nano-banana-3d): 22/12/2026
21. [Claude e Blender MCP, MindStudio](https://www.mindstudio.ai/blog/claude-blender-mcp-real-world-performance): 06/05/2026; blog comercial, sem método de teste
22. [Teste no note.com](https://note.com/mbbs/n/nd26b9fb906bd?hl=en): 30/04/2026
23. [3DCodeBench, arXiv](https://arxiv.org/pdf/2606.01057): 02/06/2026
24. [ROAR-3D, arXiv](https://arxiv.org/pdf/2605.21121v1): 20/05/2026 (trecho sobre o conjunto Anyview-200)
25. [video-to-gaussian-splat, GitHub](https://github.com/Grigoriy-V/video-to-gaussian-splat): sem data
26. [Licença do COLMAP](https://colmap.github.io/license.html): 26/12/2026
27. [Brush, GitHub](https://github.com/ArthurBrussee/brush): sem data
28. [Licença do RealityScan](https://www.realityscan.com/en-US/license): sem data
29. [Licença do Gaussian Splatting da Inria](https://github.com/graphdeco-inria/gaussian-splatting/blob/main/LICENSE.md): sem data
30. [TripoSG, GitHub](https://github.com/VAST-AI-Research/TripoSG): sem data
31. [Licença do Hunyuan3D 2.0](https://github.com/Tencent-Hunyuan/Hunyuan3D-2/blob/main/LICENSE): 21/01/2025
32. [Human Base Meshes, CG Channel](https://www.cgchannel.com/2023/06/download-blender-studios-free-human-base-meshes/): junho de 2023, pela busca
33. [Posso vender modelos do MPFB?, MakeHuman](https://static.makehumancommunity.org/mpfb/faq/can_i_sell_models.html): sem data
34. [Licença do Poly Haven](https://polyhaven.com/license): sem data
35. [Bichos animados do Quaternius](https://quaternius.com/packs/ultimateanimatedanimals.html): julho de 2021
36. [Wolf Low Poly, BlendSwap](https://blendswap.com/blend/17384): há mais de 10 anos
37. [Lobo da WildMesh, Sketchfab](https://sketchfab.com/3d-models/wolf-realistic-3d-model-demo-free-10201872236f49ff97a676eb61318a61): pela busca
38. [Questionário de conteúdo da Steam](https://partner.steamgames.com/doc/gettingstarted/contentsurvey): sem data

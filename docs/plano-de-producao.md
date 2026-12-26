# Plano de produção: do código ao jogo que se vê

**Proposta de 13/12/2026. Em 14/12 o Felipe respondeu "Siga": seguimos com as mudanças A e B e com o caminho
recomendado da C ("linear com respiro") até ele dizer outra coisa.** O `docs/PLANO.md` diz o que é o jogo; este diz como seguir daqui
até um jogo muito bem feito e fotorrealista: o que *Shaolin Monks* foi no seu tempo, feito com a qualidade de hoje.
A referência é o gênero e a sensação. Personagens, nomes, golpes, história e visual continuam nossos (CLAUDE.md,
"Licenças e originalidade").

## 1. Em poucas linhas

- As regras do jogo estão escritas e testadas, mas **nada rodou em 3D ainda**. O que falta não é mais regra: é
  ver, sentir e embelezar.
- Três mudanças de rumo: **parar de criar sistema novo** e compilar o que existe; **provar a qualidade num "canto
  bonito"** de 30 a 60 segundos antes de construir o resto; **dar forma às fases**, que hoje são corredores retos.
- Sete etapas, cada uma com um portão: o Felipe vê, joga e decide se segue.
- Dinheiro só entra em discussão no portão 1, com a prova na tela do que o grátis alcança.

## 2. Onde estamos, sem enfeite

| Pronto (na nuvem) | Não existe ainda |
|---|---|
| Regras de combate, IA, fases, chefes, cooperativo, progressão e modos: 60 arquivos de C++ puro, 5027 conferências | Uma única compilação na Unreal: a ponte (cerca de 17 mil linhas) nunca foi compilada |
| 32 tabelas de dados (golpes, lutadores, ondas, armadilhas, falas...) | Qualquer coisa vista em 3D: personagem, cenário, luz, efeito |
| 84 cartões para o PC, até 250 h de trabalho | Qualquer animação de luta |
| Bíblia, roteiro com 18 cenas e 52 falas, planta das 4 fases | A camada que faz a luta parecer real (seção 5, item 1) |

Consequência: o risco saiu do código e foi para quatro lugares. A **primeira compilação** (84 cartões escritos sem
compilar vão dar erro; quanto mais se escreve assim, maior a conta). A **animação** (luta fotorrealista com
animação fraca fica pior do que desenho). O **visual** (ninguém viu ainda se o fotorrealismo fica bom com o que
temos). E o **tempo de PC**, que é dividido com o Detonauto.

## 3. O alvo: o que fazia aquele tipo de jogo ser bom, e o nosso hoje

| O que fazia o gênero brilhar | O nosso hoje | O que falta |
|---|---|---|
| Luta contra muitos, em qualquer direção, com lançamento e combo no ar | Regras prontas (cerco de 360°, malabarismo, quique na parede e no chão) | Sentir: animação, golpe que alcança o alvo, corpo que reage |
| Brutalidade com espetáculo: finalizações e cenário que mata | Regras prontas (8 finalizações, 13 armadilhas, desmembramento) | Animação em par (dois corpos casados) e ver o sangue funcionando |
| Cooperativo de sofá com golpes em dupla | Pronto nas regras, e até 4 jogadores (o original tinha 2) | Ver a câmera e a tela com 4 |
| Um mundo com cantos para explorar, segredos e poderes que abrem caminhos | **Não temos.** Cada fase é um corredor reto e plano de 85 a 105 m com 4 ou 5 arenas | Decidir a forma das fases (seção 4, mudança C) |
| Evoluir o lutador comprando golpes e melhorias | Pronto nas regras (santuário, melhorias, Caminho do Mestre) | Ver |
| Chefes em etapas, com fim marcante | Pronto nas regras (4 chefes, fúria, cena final jogada) | Criaturas e animação própria |
| Duração de campanha de várias horas | Perto de 40 a 60 minutos, pelos números das ondas (estimativa) | Decidir depois do portão 2 (seção 6) |

O que uma versão de hoje acrescenta, e já está nas regras: 60 fps, até 4 jogadores, câmera que enquadra o cerco,
acessibilidade, troca de botões, modo foto, Sobrevivência e desafios. Jogar pela internet pode sair de graça no PC
pelo Remote Play Together da Steam, que serve para jogos de cooperativo local (a confirmar quando houver página).

## 4. Três mudanças de rumo

**A. Parar de alargar, começar a aprofundar.** Nenhum sistema de jogo novo até a fatia vertical estar aprovada.
A nuvem passa a servir o PC: corrigir o que a compilação achar, escrever só o que a etapa da vez pede e manter os
cartões certos. A lista do que a nuvem faz está na seção 7.

**B. O canto bonito antes de tudo.** Antes da fatia vertical, um pedaço de 10 m do Pátio, o Long e um Sombra na
qualidade final, com a sequência de socos e uma finalização: 30 a 60 segundos que poderiam entrar no trailer. Se
não conseguirmos deixar 30 segundos lindos, não vamos conseguir 4 fases; e descobrimos isso em perto de 30 h de
PC, não em 250. O canto bonito também mede duas coisas que hoje são chute: quanto custa um minuto de jogo na
qualidade final, e se 12 personagens em tela cabem em 60 fps.

**C. Fases com forma.** Hoje o diretor da fase mede tudo numa linha reta, na altura em que foi posto: não há
curva, subida, nem sala ao lado. Para um jogo deste tipo é pouco. Três caminhos:

| Caminho | O que é | Custo |
|---|---|---|
| Corredor | Fica como está | Nenhum; fases com cara de protótipo |
| **Linear com respiro (recomendado)** | O caminho faz curva, sobe e desce; cada fase ganha 2 ou 3 cantos fora do caminho, com relíquia, arma ou desafio, alguns abertos só por um poder (o Racha-Montanha quebra a parede, a Garra Flamejante queima as raízes) | Médio: uma regra nova de caminho (pura, testável na nuvem) e mais montagem de mapa |
| Mundo interligado | Um mapa só, com ida e volta entre as áreas | Alto: muda câmera, diretor, salvamento e a arte; não recomendo para o nosso tamanho |

Adotado em 14/12 (o "Siga" do Felipe): linear com respiro. A regra do caminho está no núcleo, com teste
(`Nucleo/PDSCaminhoDaFase.h`): o diretor continua medindo por eixo e lado, e só a conta com o mapa muda. Ela também
confere o que o mapa não pode ter (quina, curva fechada, ladeira, arena torta ou em ladeira). Falta a ponte, uma
spline no diretor, que entra quando o PC estiver compilando e antes dos blocos cinzas das fases 2 a 4. Os cantos
abertos só por um poder são uma mecânica nova: ficam para depois da fatia vertical (mudança A).

## 5. A receita do "parece real", por ordem de peso

1. **O corpo e o contato.** É o que mais pesa e é o que a ponte ainda não tem. Quatro peças, todas da Unreal:
   o golpe se ajusta para alcançar o alvo, sem escorregar e sem socar o ar (Motion Warping); o corpo atingido cede
   no lugar do impacto e cai com peso (animação física misturada com a animação); os dois corpos da finalização
   ficam casados no mesmo ponto; os pés ficam firmes no chão (locomoção por motion matching do Game Animation
   Sample, e IK). Sem isso, modelo bonito com animação boa ainda parece boneco.
2. **A fonte da animação.** Captura de gente que sabe lutar nos 80 a 100 clipes de destaque; o grátis no resto
   (`docs/inventario-de-producao.md`). Decide-se no portão 1, vendo as fontes lado a lado.
3. **A luz.** Um clima forte por fase (fogo e lanternas contra a noite; névoa verde; azul das almas; tempestade),
   com Lumen, névoa, e o fogo dos golpes iluminando de verdade. É o que mais dá "cara de filme" por hora gasta.
4. **Os personagens.** MetaHuman para os monges (carecas: sem o custo do cabelo), roupa com pano simulado, e a
   luta ficando no corpo: suor, poeira, sangue e marcas que aumentam ao longo da fase. Inimigos de capuz ou
   máscara, mais leves que os heróis, porque são 8 em tela.
5. **O cenário.** Kits de fotogrametria (Megascans, Fab), montados com composição, e coisas que quebram: vasos,
   madeira, pedra lascando, sangue que fica no chão.
6. **O som.** Metade do peso do golpe é som: camadas de impacto, pano, osso e voz, já nas regras (`PDSSom`).
7. **A câmera.** Aproximar no golpe forte, câmera lenta na finalização, nunca perder um jogador de vista.

## 6. As etapas e os portões

Cada etapa fecha com o Felipe vendo e jogando. O teto de horas é o dos cartões; arte e polimento vão além (ver a
nota no fim da seção).

| Etapa | O que entra | Portão: o que o Felipe vê e decide |
|---|---|---|
| **0. Ligar** | PC-01 e PC-03: a ponte compila inteira, o primeiro soco no boneco. A nuvem corrige os erros no mesmo dia | Compilou e o soco sai. Sem decisão; é a base |
| **1. Canto bonito** | PC-02; o PC-86 (a camada do corpo da seção 5, item 1, luz e som finais em 10 m do Pátio e o teste de 12 em tela); as fontes de animação lado a lado (PC-22) | Vídeo de 30 a 60 s e 2 min jogando. **Decide: é este o visual? Qual fonte de animação? Há orçamento?** |
| **2. Fatia vertical** | Os cartões da etapa 2 do `docs/cartoes/CAMINHO.md`, com sangue (PC-11), som (PC-19) e o Pátio inteiro com arte, luz e som de ambiente (PC-87 e PC-88), tudo na qualidade do canto bonito | 5 min do Pátio que parecem jogo de verdade, a 60 fps. **Decide: seguir, ajustar ou mudar o rumo.** E o tamanho da campanha, já sabendo quanto custa um minuto |
| **3. O jogo inteiro numa fase** | Todos os cartões de sistema, provados no Pátio e na Sala de Treino: 4 jogadores, finalizações, poderes, chefes, armadilhas, menus, progressão | O Pátio completo, do menu ao resultado, de 1 a 4 jogadores. Vira a demonstração do jogo; é quando a página da Steam faz sentido |
| **4. As outras fases** | Uma de cada vez: blocos cinzas (PC-83 a PC-85), ritmo aprovado, depois cenário, luz e som (PC-89 a PC-94). Uma fecha antes de a próxima começar | Cada fase jogada do começo ao fim |
| **5. História** | As 18 cenas, rostos, vozes, os dois finais | A campanha inteira com história |
| **6. Acabamento** | Desempenho, perfis dos consoles, inglês, gente de fora jogando, correção de defeitos | Versão de teste fechada |
| **7. Lançamento** | PC primeiro; consoles em seguida (recomendação: cadastro, kits e certificação levam meses e pedem empresa) | Loja |

**26/12/2026:** aprovada a história longa (oito fases, cinco monges). A etapa 4 passa a ser: as quatro fases que já existem, depois a Lian com a
Vila do Rio (PC-102 e PC-103). As horas medidas nas duas refazem os prazos abaixo, que são de antes e só contam quatro fases.

Sobre prazos: os cartões somam até 326 h de PC (`docs/cartoes/CAMINHO.md`): os sistemas e, desde 14/12, o cenário,
a luz e o som de ambiente das 4 fases. As animações de destaque, os personagens finais, as cenas da história e o
polimento ainda não estão em cartão; pela minha estimativa, o jogo inteiro fica perto de 525 h. Só o canto bonito
transforma isso em número de verdade.

**Calendário.** Em 14/12 o Felipe deixou comigo as horas de PC por semana. A premissa é **8 h por semana** (duas
sessões de 4 h), sem tirar tempo do Detonauto, que tem prioridade: dá um ou dois cartões por semana e deixa a
nuvem corrigir a compilação entre uma sessão e outra. As semanas contam de quando a central liberar o PC:

| Horas por semana | Canto bonito (até 29 h 30) | Fatia vertical (até 77 h 30) | Todos os cartões (até 326 h) | O jogo inteiro (perto de 525 h, estimativa) |
|---|---|---|---|---|
| 4 h | 8 semanas | 20 semanas (4 meses e meio) | 82 semanas (19 meses) | 2 anos e meio |
| **8 h (premissa)** | **4 semanas** | **10 semanas (2 meses e meio)** | **41 semanas (9 meses e meio)** | **15 meses** |
| 16 h | 2 semanas | 5 semanas (pouco mais de 1 mês) | 21 semanas (5 meses) | quase 8 meses |

Os tetos são o máximo de cada cartão, não a previsão, mas o PC-01 é a primeira compilação de tudo o que a nuvem
escreveu e pode passar do teto. O cadastro e a certificação dos consoles ficam fora da conta. No fim do canto
bonito, o PC-86 anota as horas de verdade de cada parte, e este calendário é refeito com elas.

## 7. O que a nuvem faz daqui em diante

1. **Plantão de compilação** na etapa 0: cada erro do PC corrigido no mesmo dia e virando regra no conferidor.
2. **Cartões que faltam:** as animações de destaque, os personagens finais e as cenas da história, que dependem do
   que o portão 1 decidir (a fonte de animação e o orçamento). Escritos em 14/12: o canto bonito (PC-86), as fontes
   de animação (PC-22) e o cenário, a luz e o som de ambiente de cada fase (PC-87 a PC-94).
3. **A camada do corpo**, só o que o canto bonito pede, em peças pequenas que se desligam; de preferência com o PC
   livre para compilar no mesmo dia, para não aumentar a conta do que nunca compilou. Escrita em 14/12 (regras no
   `Nucleo/PDSCorpo.h`, com teste; a ponte no `UPDSComponenteCorpo`, não compilada): o golpe chega ao alvo, o
   corpo cede onde apanhou, o morto cai solto. Faltam, para depois do canto bonito, os dois corpos casados da
   finalização e os pés firmes (IK).
4. **O caminho com curva e desnível** (mudança C, adotada): a regra pura foi escrita em 14/12, com teste. A ponte
   (a spline no diretor da fase, trocando a reta em `NoEixo`, `NoLado`, `NoMundo` e no rumo da câmera) entra
   quando o PC estiver compilando, antes do PC-83.
5. **Não faz:** sistema de jogo novo, modo novo, ou tabela nova que nenhuma etapa pede.

## 8. O que não sai bem sem gente ou sem compra

O PC monta muito bem com peças prontas (MetaHuman, kits, luz, efeitos). Cinco coisas não saem de peça pronta:

| O quê | Caminho grátis | Melhor caminho |
|---|---|---|
| Golpes de destaque e finalizações em par | Mixamo e captura por vídeo no período de teste | Captura com alguém que luta, ou pacotes pagos de artes marciais; para as finalizações, um animador |
| Criaturas (Lobo-Raiz, Grão-Presa, Gigante) | Modelos grátis com licença, ou geração por IA marcada `gerado_por_ia` | Um escultor para os três |
| Rostos falando nas cenas | MetaHuman Animator com um celular e gente próxima | Atores |
| Vozes (52 falas) | Gente próxima, ou voz sintética declarada | Dubladores |
| Música (perto de 8 faixas) | Bibliotecas livres | Um compositor |

Se houver dinheiro, ele rende mais nesta ordem: animação de luta, finalizações, criaturas, voz e música, kits de
cenário. Preço se cota em reais quando o Felipe pedir; nada é pago sem ele aprovar item e preço.

## 9. O que só o Felipe decide

| Quando | Decisão |
|---|---|
| Agora | Aprova as mudanças A e B? Qual caminho da mudança C? (14/12: "Siga"; adotados A, B e "linear com respiro" até ele mudar) |
| Agora | Quantas horas por semana este jogo tem do PC (14/12: o Felipe deixou comigo; premissa de 8 h, seção 6) |
| Portão 1 | O visual, a fonte de animação e o orçamento |
| Portão 2 | Seguir, ajustar ou mudar; o tamanho da campanha |
| Etapa 3 | Página da Steam (a taxa é paga); PC primeiro e consoles depois? |
| Etapa 5 | Vozes: gente próxima, dubladores ou voz sintética |
| Etapa 6 | Cadastro nas plataformas de console (pede empresa) |

## 10. Como medimos "muito bem feito"

- 60 fps firmes com 4 monges e 8 inimigos, no PC do Felipe e no perfil de cada console.
- O golpe sai no tempo da tabela, e a mão ou o pé sempre encosta no alvo.
- Nenhum pé deslizando; nenhum corpo atravessando outro na finalização.
- Uma captura sem a interface parece fotografia de filme.
- Com 4 jogadores, cada um sabe onde está o seu monge.
- Cinco pessoas de fora jogam sem explicação, entendem e pedem para jogar de novo.

## 11. Riscos

| Risco | Como tratamos |
|---|---|
| A primeira compilação dá muito erro | Etapa 0 só para isso, com a nuvem de plantão; nada novo entra antes |
| A animação grátis não chega ao "parece filme" | O portão 1 mostra lado a lado, antes de gastar o tempo do jogo inteiro |
| 12 MetaHumans em tela não cabem em 60 fps | Medir no canto bonito; inimigos mais leves que os heróis; perfis por plataforma |
| O PC não tem tempo para este jogo | Decisão do Felipe (seção 9); o plano não anda sem PC |
| O jogo cresce e não fecha | Uma fase fecha antes de a próxima começar; campanha decidida no portão 2 |
| Ficar parecido demais com a referência | Regra de originalidade do CLAUDE.md em cada cartão; revisar nomes e visual antes da página da loja |

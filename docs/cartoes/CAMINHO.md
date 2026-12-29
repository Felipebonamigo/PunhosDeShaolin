# Caminho do PC (gerado)

Gerado por `Tools/conferir-cartoes.py` a partir da linha "Depende de" e do teto de tempo de cada cartão.
Não editar à mão: mude os cartões e gere de novo (o CI confere que está em dia).

- 106 cartões; somando os tetos, **448 h 15** de PC. O teto é o máximo, não a previsão.
- Todo cartão depende do PC-01 (o projeto abrindo e compilando), mesmo quando não diz.

## Até o canto bonito (etapa 1 do plano de produção)

10 m do Pátio na qualidade final: o Long contra os Sombras, a sequência de socos e a finalização, com a
camada do corpo, luz e som finais, e as fontes de animação lado a lado. Decide: é este o visual? Qual fonte
de animação? Há orçamento? Alvos: PC-86, PC-22.
São 7 cartões e até **29 h 30** de PC, nesta ordem:

| Cartão | O que é | Teto | Acumulado |
|---|---|---|---|
| [PC-01](PC-01-abrir-o-projeto.md) | abrir o projeto | 1 h 30 | 1 h 30 |
| [PC-02](PC-02-prova-do-monge.md) | prova do monge | 4 h | 5 h 30 |
| [PC-03](PC-03-primeiro-soco.md) | o primeiro soco | 4 h | 9 h 30 |
| [PC-05](PC-05-o-sombra-luta-de-volta.md) | o Sombra luta de volta | 4 h | 13 h 30 |
| [PC-06](PC-06-agarrao.md) | o agarrão | 4 h | 17 h 30 |
| [PC-22](PC-22-fontes-de-animacao.md) | as fontes de animação lado a lado | 4 h | 21 h 30 |
| [PC-86](PC-86-canto-bonito.md) | o canto bonito | 8 h | 29 h 30 |

## Depois, até a fatia vertical (etapa 2)

O Long no Pátio inteiro com arte, 3 tipos de inimigo, combate completo, 1 poder, 1 finalização, sangue, som e
o Mestre Sombra, tudo na qualidade do canto bonito; é o ponto de decisão do plano (seguir, ajustar ou mudar o
rumo).
Alvos: PC-04, PC-06, PC-08, PC-82, PC-11, PC-19, PC-88.
Mais 8 cartões e até **48 h** de PC (desde o começo, até **77 h 30**), nesta ordem:

| Cartão | O que é | Teto | Acumulado |
|---|---|---|---|
| [PC-04](PC-04-sopro-do-dragao.md) | o Sopro do Dragão | 4 h | 33 h 30 |
| [PC-07](PC-07-mestre-sombra.md) | o Mestre Sombra | 5 h | 38 h 30 |
| [PC-08](PC-08-patio-do-templo.md) | o Pátio do Templo, do começo ao fim | 6 h | 44 h 30 |
| [PC-11](PC-11-sangue-e-desmembramento.md) | sangue e desmembramento | 6 h | 50 h 30 |
| [PC-19](PC-19-trilha-e-som-do-golpe.md) | a trilha que acompanha a luta e o som do golpe | 8 h | 58 h 30 |
| [PC-82](PC-82-bruto-arqueiro-e-projeteis.md) | o Bruto, o Arqueiro e os projéteis que faltavam | 3 h | 61 h 30 |
| [PC-87](PC-87-patio-com-arte.md) | o cenário do Pátio com arte | 10 h | 71 h 30 |
| [PC-88](PC-88-luz-e-som-do-patio.md) | a luz, o clima e o som de ambiente do Pátio | 6 h | 77 h 30 |

## Todos, na ordem

Cada cartão vem depois das suas dependências; entre os que já podem, primeiro os do canto bonito, depois os
da fatia vertical, depois o de menor número.

| # | Cartão | O que é | Depende de | Teto | Acumulado | Estado |
|---|---|---|---|---|---|---|
| 1 | [PC-01](PC-01-abrir-o-projeto.md) | abrir o projeto | — | 1 h 30 | 1 h 30 | compilou (falta a captura do editor) |
| 2 | [PC-02](PC-02-prova-do-monge.md) | prova do monge | PC-01 | 4 h | 5 h 30 | fazendo (pátio e rosto do Long prontos; falta o login da Epic para montar o Long) |
| 3 | [PC-03](PC-03-primeiro-soco.md) | o primeiro soco | PC-01 | 4 h | 9 h 30 | FECHADO |
| 4 | [PC-05](PC-05-o-sombra-luta-de-volta.md) | o Sombra luta de volta | PC-03 | 4 h | 13 h 30 | FECHADO |
| 5 | [PC-06](PC-06-agarrao.md) | o agarrão | PC-05 | 4 h | 17 h 30 | visto (vídeo enviado; falta o Felipe aprovar) |
| 6 | [PC-22](PC-22-fontes-de-animacao.md) | as fontes de animação lado a lado | PC-02, PC-03 | 4 h | 21 h 30 | a fazer (só animação, sem C++ novo) |
| 7 | [PC-86](PC-86-canto-bonito.md) | o canto bonito | PC-02, PC-06, PC-22 | 8 h | 29 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 8 | [PC-04](PC-04-sopro-do-dragao.md) | o Sopro do Dragão | PC-03 | 4 h | 33 h 30 | FECHADO |
| 9 | [PC-07](PC-07-mestre-sombra.md) | o Mestre Sombra | PC-05 | 5 h | 38 h 30 | visto (vídeo enviado; falta o Felipe aprovar) |
| 10 | [PC-08](PC-08-patio-do-templo.md) | o Pátio do Templo, do começo ao fim | PC-02, PC-05, PC-07 | 6 h | 44 h 30 | visto (vídeo enviado; falta o Felipe aprovar) |
| 11 | [PC-11](PC-11-sangue-e-desmembramento.md) | sangue e desmembramento | PC-06, PC-08 | 6 h | 50 h 30 | visto (vídeo enviado; falta o executável e o Felipe aprovar) |
| 12 | [PC-19](PC-19-trilha-e-som-do-golpe.md) | a trilha que acompanha a luta e o som do golpe | PC-08 | 8 h | 58 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 13 | [PC-82](PC-82-bruto-arqueiro-e-projeteis.md) | o Bruto, o Arqueiro e os projéteis que faltavam | PC-05, PC-08 | 3 h | 61 h 30 | visto (vídeo enviado; falta o executável e o Felipe aprovar) |
| 14 | [PC-87](PC-87-patio-com-arte.md) | o cenário do Pátio com arte | PC-08, PC-86 | 10 h | 71 h 30 | a fazer (só arte, sem C++ novo) |
| 15 | [PC-88](PC-88-luz-e-som-do-patio.md) | a luz, o clima e o som de ambiente do Pátio | PC-87 | 6 h | 77 h 30 | a fazer (só arte, sem C++ novo) |
| 16 | [PC-09](PC-09-menu-e-escolha.md) | o menu e a escolha do monge | PC-08 | 5 h | 82 h 30 | visto (vídeo enviado; falta o Felipe aprovar) |
| 17 | [PC-10](PC-10-quatro-na-mesma-tela.md) | até 4 monges na mesma tela | PC-09 | 5 h | 87 h 30 | visto (vídeo enviado; falta o executável, controles de verdade e o Felipe aprovar) |
| 18 | [PC-12](PC-12-finalizacoes.md) | finalizações | PC-06, PC-11 | 8 h | 95 h 30 | visto (vídeo enviado; falta o executável e o Felipe aprovar) |
| 19 | [PC-13](PC-13-chefes-das-fases.md) | os chefes das fases | PC-07, PC-12 | 10 h | 105 h 30 | visto (vídeo enviado; falta medir com quatro monges, o executável e o Felipe aprovar) |
| 20 | [PC-14](PC-14-poderes-e-furia.md) | os três poderes de cada monge e a Fúria | PC-04 | 6 h | 111 h 30 | visto (vídeo enviado; falta o executável e o Felipe aprovar) |
| 21 | [PC-15](PC-15-inimigos-das-fases.md) | os inimigos novos das fases 2 a 4 | PC-05, PC-11 | 8 h | 119 h 30 | visto (vídeo enviado; falta o executável e o Felipe aprovar) |
| 22 | [PC-16](PC-16-armadilhas.md) | as armadilhas do cenário | PC-06, PC-11 | 8 h | 127 h 30 | visto (vídeo enviado; falta o executável e o Felipe aprovar) |
| 23 | [PC-17](PC-17-caminho-do-monge.md) | o caminho do monge (os dois finais e o santuário) | PC-08, PC-09, PC-12 | 8 h | 135 h 30 | santuário visto; falta o que pede a fase 2 e a 4 |
| 24 | [PC-18](PC-18-esquiva-e-direcional.md) | esquiva e golpe direcional | PC-05 | 6 h | 141 h 30 | visto (vídeo enviado; falta o executável e o Felipe aprovar) |
| 25 | [PC-20](PC-20-nota-de-estilo.md) | a nota de estilo | PC-10 | 5 h | 146 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 26 | [PC-21](PC-21-juntos-e-melhor.md) | juntos é melhor (levantar o companheiro e o chefe do tamanho do grupo) | PC-10 | 4 h | 150 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 27 | [PC-23](PC-23-golpe-final-dos-chefes.md) | o golpe final de cada chefe | PC-13, PC-12 | 6 h | 156 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 28 | [PC-24](PC-24-conquistas.md) | conquistas | PC-09 | 3 h | 159 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 29 | [PC-25](PC-25-dicas-que-ensinam.md) | dicas que ensinam jogando | PC-09 | 3 h | 162 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 30 | [PC-26](PC-26-pausa.md) | pausa com até 4 jogadores | PC-09, PC-10 | 3 h | 165 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 31 | [PC-27](PC-27-cenas-da-historia.md) | cenas da história com legendas | PC-08, PC-09 | 4 h | 169 h 30 | nuvem pronta (C++ escrito, não compilado; falas são rascunho) |
| 32 | [PC-28](PC-28-resultado-da-fase.md) | resultado da fase | PC-08, PC-10, PC-27 | 3 h | 172 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 33 | [PC-29](PC-29-sobrevivencia.md) | modo Sobrevivência | PC-08, PC-09, PC-13, PC-15 | 4 h | 176 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 34 | [PC-30](PC-30-acessibilidade.md) | acessibilidade | PC-09, PC-10, PC-27 | 3 h | 179 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 35 | [PC-31](PC-31-desafios-de-combo.md) | desafios de combo na sala de treino | PC-03, PC-06, PC-12 | 3 h | 182 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 36 | [PC-32](PC-32-modo-aprendiz.md) | modo Aprendiz por jogador | PC-09, PC-18 | 2 h | 184 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 37 | [PC-33](PC-33-tempo-e-medalhas.md) | tempo e medalhas por fase | PC-28 | 2 h | 186 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 38 | [PC-34](PC-34-inimigos-de-elite.md) | inimigos de elite | PC-05, PC-08 | 2 h | 188 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 39 | [PC-35](PC-35-trocar-os-botoes.md) | trocar os botões | PC-09, PC-10 | 2 h | 190 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 40 | [PC-36](PC-36-trajes.md) | trajes dos monges | PC-02, PC-09 | 3 h | 193 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 41 | [PC-37](PC-37-placar-local.md) | placar local com iniciais | PC-09, PC-28 | 2 h | 195 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 42 | [PC-38](PC-38-desafio-do-dia.md) | desafio do dia | PC-29, PC-34 | 2 h | 197 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 43 | [PC-39](PC-39-armas-do-cenario.md) | armas do cenário | PC-03, PC-06, PC-10 | 3 h | 200 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 44 | [PC-40](PC-40-bestiario.md) | bestiário | PC-09 | 2 h | 202 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 45 | [PC-41](PC-41-desafio-dos-quatro.md) | Desafio dos Quatro | PC-13, PC-29 | 2 h | 204 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 46 | [PC-42](PC-42-creditos.md) | créditos | PC-09, PC-27 | 1 h 30 | 206 h | nuvem pronta (C++ escrito, não compilado) |
| 47 | [PC-43](PC-43-estatisticas.md) | estatísticas | PC-09 | 1 h | 207 h | nuvem pronta (C++ escrito, não compilado) |
| 48 | [PC-44](PC-44-escolher-fase.md) | escolher fase | PC-09, PC-33 | 1 h 30 | 208 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 49 | [PC-45](PC-45-ataque-em-dupla.md) | ataque em dupla | PC-21, PC-28 | 1 h 30 | 210 h | nuvem pronta (C++ escrito, não compilado) |
| 50 | [PC-46](PC-46-lista-de-golpes.md) | lista de golpes | PC-26, PC-35 | 1 h 30 | 211 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 51 | [PC-47](PC-47-correr-e-investida.md) | correr e investida | PC-03 | 1 h 30 | 213 h | nuvem pronta (C++ escrito, não compilado) |
| 52 | [PC-48](PC-48-menu-completo.md) | menu principal completo | PC-09 | 1 h | 214 h | nuvem pronta (C++ escrito, não compilado) |
| 53 | [PC-49](PC-49-cerco-de-360.md) | cerco de 360° | PC-05, PC-18 | 1 h 30 | 215 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 54 | [PC-50](PC-50-santuario.md) | santuário entre as fases | PC-17 | 1 h 30 | 217 h | visto (vídeo enviado; falta a fase 2 e o Felipe aprovar) |
| 55 | [PC-51](PC-51-vasos.md) | vasos quebráveis | PC-03 | 1 h 30 | 218 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 56 | [PC-52](PC-52-camera-da-arena.md) | câmera da arena e trechos de câmera | PC-10, PC-49 | 1 h 30 | 220 h | nuvem pronta (C++ escrito, não compilado) |
| 57 | [PC-53](PC-53-anuncios-e-claroes.md) | anúncios, clarões e tremores | PC-07, PC-12 | 2 h | 222 h | nuvem pronta (C++ escrito, não compilado) |
| 58 | [PC-54](PC-54-modo-foto.md) | modo foto | PC-26 | 2 h | 224 h | nuvem pronta (C++ escrito, não compilado) |
| 59 | [PC-55](PC-55-tela-de-carregamento.md) | tela de carregamento | PC-44 | 1 h 30 | 225 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 60 | [PC-56](PC-56-provocacao.md) | provocação | PC-10, PC-21 | 2 h | 227 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 61 | [PC-57](PC-57-camera-lenta-do-fim.md) | câmera lenta do fim | PC-52 | 1 h 30 | 229 h | nuvem pronta (C++ escrito, não compilado) |
| 62 | [PC-58](PC-58-continuar.md) | "Continuar?" | PC-26 | 1 h 30 | 230 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 63 | [PC-59](PC-59-vibracao-do-controle.md) | vibração do controle | PC-30 | 1 h | 231 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 64 | [PC-60](PC-60-aviso-pelas-costas.md) | aviso de golpe pelas costas | PC-49, PC-18 | 2 h | 233 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 65 | [PC-62](PC-62-caminho-do-mestre.md) | Caminho do Mestre (novo jogo +) | PC-48, PC-17 | 1 h 30 | 235 h | nuvem pronta (C++ escrito, não compilado) |
| 66 | [PC-63](PC-63-legendas-de-som.md) | legendas de som | PC-30 | 1 h 30 | 236 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 67 | [PC-64](PC-64-aprendiz-na-pausa.md) | Modo Aprendiz na pausa | PC-30, PC-26 | 1 h | 237 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 68 | [PC-65](PC-65-aparar.md) | aparar | PC-05, PC-18 | 2 h | 239 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 69 | [PC-66](PC-66-pisao.md) | pisão | PC-05, PC-11 | 2 h | 241 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 70 | [PC-67](PC-67-guarda-quebrada.md) | postura e guarda quebrada | PC-65 | 1 h 30 | 243 h | nuvem pronta (C++ escrito, não compilado) |
| 71 | [PC-68](PC-68-quique.md) | quique na parede e no chão | PC-03, PC-05 | 2 h | 245 h | nuvem pronta (C++ escrito, não compilado) |
| 72 | [PC-71](PC-71-prologo-e-bruto-no-patio.md) | o prólogo no Novo jogo e o Bruto no Pátio | PC-27, PC-82 | 1 h | 246 h | nuvem pronta (C++ escrito, não compilado) |
| 73 | [PC-72](PC-72-pronto-para-console.md) | pronto para console (o que dá para fazer sem o cadastro) | PC-01 | 1 h 30 | 247 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 74 | [PC-73](PC-73-conquistas-na-plataforma.md) | conquistas na plataforma e o jogo suspenso | PC-72 | 1 h | 248 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 75 | [PC-74](PC-74-desenho-dos-botoes.md) | o desenho dos botões de cada aparelho | PC-25, PC-73 | 1 h 30 | 250 h | nuvem pronta (C++ escrito, não compilado) |
| 76 | [PC-75](PC-75-aviso-de-salvando.md) | gravar sem travar e o aviso de "salvando" | PC-72, PC-74 | 1 h | 251 h | nuvem pronta (C++ escrito, não compilado) |
| 77 | [PC-76](PC-76-lista-de-golpes-e-controles-no-console.md) | a lista de golpes com o desenho dos botões, e os controles sem teclado no console | PC-74 | 1 h | 252 h | nuvem pronta (C++ escrito, não compilado) |
| 78 | [PC-77](PC-77-confirmar-no-switch.md) | confirmar e voltar onde a plataforma manda (Switch 2) | PC-74 | 45 min | 252 h 45 | nuvem pronta (C++ escrito, não compilado) |
| 79 | [PC-78](PC-78-perfil-portatil.md) | o perfil portátil (Switch 2) para os efeitos | PC-11 | 1 h | 253 h 45 | nuvem pronta (C++ escrito, não compilado) |
| 80 | [PC-79](PC-79-desenhos-nas-opcoes.md) | o desenho dos botões na tela de trocar os botões | PC-35, PC-74 | 1 h | 254 h 45 | nuvem pronta (C++ escrito, não compilado) |
| 81 | [PC-80](PC-80-texto-do-portatil.md) | o texto maior no portátil (Switch 2) | PC-78, PC-30 | 30 min | 255 h 15 | nuvem pronta (C++ escrito, não compilado) |
| 82 | [PC-81](PC-81-salvo-que-nao-se-le.md) | o salvo que existe e não se deixa ler | PC-72, PC-75 | 1 h | 256 h 15 | nuvem pronta (C++ escrito, não compilado) |
| 83 | [PC-83](PC-83-floresta-em-blocos-cinzas.md) | o Bambuzal da Névoa em blocos cinzas | PC-08, PC-13, PC-15, PC-16, PC-82 | 4 h | 260 h 15 | feito, à espera do Felipe (vídeo de 26/12) |
| 84 | [PC-84](PC-84-poco-em-blocos-cinzas.md) | a Cisterna dos Selos em blocos cinzas | PC-08, PC-13, PC-15, PC-16, PC-82 | 4 h | 264 h 15 | em andamento (27/12: jogada do começo ao Gigante, com vídeo; à espera do Felipe) |
| 85 | [PC-85](PC-85-torre-em-blocos-cinzas.md) | a Torre do Feiticeiro em blocos cinzas | PC-08, PC-13, PC-15, PC-16, PC-82 | 4 h | 268 h 15 | **fechado em 27/12/2026**: jogada do começo ao Feiticeiro, com um e com quatro, com vídeo; o Felipe aprovou |
| 86 | [PC-61](PC-61-reliquias.md) | relíquias escondidas | PC-40, PC-08, PC-83, PC-84, PC-85 | 3 h | 271 h 15 | nuvem pronta (C++ escrito, não compilado) |
| 87 | [PC-70](PC-70-armadilhas-que-faltavam.md) | as armadilhas que faltavam | PC-08, PC-83, PC-84, PC-85, PC-68 | 3 h | 274 h 15 | nuvem pronta (C++ escrito, não compilado) |
| 88 | [PC-89](PC-89-floresta-com-arte.md) | o cenário da Floresta com arte | PC-83, PC-88 | 10 h | 284 h 15 | a fazer (só arte, sem C++ novo) |
| 89 | [PC-90](PC-90-luz-e-som-da-floresta.md) | a luz, o clima e o som de ambiente da Floresta | PC-89 | 6 h | 290 h 15 | a fazer (só arte, sem C++ novo) |
| 90 | [PC-91](PC-91-poco-com-arte.md) | o cenário da Cisterna com arte | PC-84, PC-90 | 10 h | 300 h 15 | a fazer (só arte, sem C++ novo) |
| 91 | [PC-92](PC-92-luz-e-som-do-poco.md) | a luz, o clima e o som de ambiente da Cisterna | PC-91 | 6 h | 306 h 15 | a fazer (só arte, sem C++ novo) |
| 92 | [PC-93](PC-93-torre-com-arte.md) | o cenário da Torre com arte | PC-85, PC-92 | 10 h | 316 h 15 | a fazer (só arte, sem C++ novo) |
| 93 | [PC-94](PC-94-luz-e-som-da-torre.md) | a luz, o clima e o som de ambiente da Torre | PC-93 | 6 h | 322 h 15 | a fazer (só arte, sem C++ novo) |
| 94 | [PC-69](PC-69-pagina-da-steam.md) | capturas, trailer e requisitos para a página da Steam | PC-65, PC-66, PC-67, PC-68, PC-88, PC-90, PC-92, PC-94 | 4 h | 326 h 15 | nuvem pronta (textos em rascunho) |
| 95 | [PC-95](PC-95-textos-em-ingles.md) | o jogo inteiro em inglês | PC-48, PC-81 | 4 h | 330 h 15 | nuvem pronta |
| 96 | [PC-96](PC-96-tela-da-arvore.md) | a tela da árvore de habilidades no santuário | PC-50 | 2 h | 332 h 15 | tela funcionando; falta o ensaio com dois Longs |
| 97 | [PC-97](PC-97-habilidades-do-long.md) | as seis habilidades do Long | PC-96, PC-14 | 12 h | 344 h 15 | a fazer |
| 98 | [PC-98](PC-98-habilidades-do-shen.md) | as seis habilidades do Shen | PC-96, PC-14 | 12 h | 356 h 15 | a fazer |
| 99 | [PC-99](PC-99-caminho-continuo.md) | a prova do caminho contínuo, com o puzzle dos sinos | PC-08, PC-10, PC-16 | 6 h | 362 h 15 | aprovado (falta o executável) |
| 100 | [PC-100](PC-100-emendar-as-fases.md) | do Pátio ao Bambuzal sem tela de carregamento | PC-83, PC-99 | 8 h | 370 h 15 | feito, à espera do Felipe (vídeos de 27/12; falta medir no executável) |
| 101 | [PC-101](PC-101-caminho-da-nevoa.md) | o puzzle do Bambuzal, o caminho da névoa | PC-83, PC-99 | 5 h | 375 h 15 | feito, à espera do Felipe (vídeo de 27/12) |
| 102 | [PC-102](PC-102-lian.md) | Lian, água e gelo | PC-83, PC-84, PC-85, PC-97, PC-98 | 24 h | 399 h 15 | a fazer |
| 103 | [PC-103](PC-103-vila-do-rio-parado.md) | a Vila do Rio Parado | PC-100, PC-102 | 30 h | 429 h 15 | a fazer |
| 104 | [PC-104](PC-104-finalizar-usando-o-cenario.md) | finalizar usando o cenário | PC-12, PC-16 | 3 h | 432 h 15 | feito, à espera do Felipe |
| 105 | [PC-105](PC-105-caminho-vivo-no-bambuzal.md) | o caminho vivo no Bambuzal | PC-83, PC-104 | 10 h | 442 h 15 | feito, à espera do Felipe (vídeo de 27/12) |
| 106 | [PC-106](PC-106-personagens-novos.md) | personagens e inimigos refeitos a partir de imagem | PC-01 | 6 h | 448 h 15 | em andamento (Lobo-Raiz e Sombra prontos; Garra no jogo, à espera do Felipe) |

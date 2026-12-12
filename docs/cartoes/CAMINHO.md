# Caminho do PC (gerado)

Gerado por `Tools/conferir-cartoes.py` a partir da linha "Depende de" e do teto de tempo de cada cartão.
Não editar à mão: mude os cartões e gere de novo (o CI confere que está em dia).

- 84 cartões; somando os tetos, **250 h 15** de PC. O teto é o máximo, não a previsão.
- Todo cartão depende do PC-01 (o projeto abrindo e compilando), mesmo quando não diz.

## Até a fatia vertical (etapa 1 do plano)

O Long no Pátio com 3 tipos de inimigo, combate completo, 1 poder, 1 finalização e o Mestre Sombra; é o
ponto de decisão do plano (seguir, ajustar ou mudar o rumo). Alvos: PC-04, PC-06, PC-08, PC-82.
São 9 cartões e até **35 h 30** de PC, nesta ordem:

| Cartão | O que é | Teto | Acumulado |
|---|---|---|---|
| [PC-01](PC-01-abrir-o-projeto.md) | abrir o projeto | 1 h 30 | 1 h 30 |
| [PC-02](PC-02-prova-do-monge.md) | prova do monge | 4 h | 5 h 30 |
| [PC-03](PC-03-primeiro-soco.md) | o primeiro soco | 4 h | 9 h 30 |
| [PC-04](PC-04-sopro-do-dragao.md) | o Sopro do Dragão | 4 h | 13 h 30 |
| [PC-05](PC-05-o-sombra-luta-de-volta.md) | o Sombra luta de volta | 4 h | 17 h 30 |
| [PC-06](PC-06-agarrao.md) | o agarrão | 4 h | 21 h 30 |
| [PC-07](PC-07-mestre-sombra.md) | o Mestre Sombra | 5 h | 26 h 30 |
| [PC-08](PC-08-patio-do-templo.md) | o Pátio do Templo, do começo ao fim | 6 h | 32 h 30 |
| [PC-82](PC-82-bruto-arqueiro-e-projeteis.md) | o Bruto, o Arqueiro e os projéteis que faltavam | 3 h | 35 h 30 |

## Todos, na ordem

Cada cartão vem depois das suas dependências; entre os que já podem, primeiro os da fatia vertical, depois o de
menor número. "Externa" é o que não é cartão (as fases com arte da etapa 3).

| # | Cartão | O que é | Depende de | Teto | Acumulado | Estado |
|---|---|---|---|---|---|---|
| 1 | [PC-01](PC-01-abrir-o-projeto.md) | abrir o projeto | — | 1 h 30 | 1 h 30 | a fazer |
| 2 | [PC-02](PC-02-prova-do-monge.md) | prova do monge | PC-01 | 4 h | 5 h 30 | a fazer |
| 3 | [PC-03](PC-03-primeiro-soco.md) | o primeiro soco | PC-01 | 4 h | 9 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 4 | [PC-04](PC-04-sopro-do-dragao.md) | o Sopro do Dragão | PC-03 | 4 h | 13 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 5 | [PC-05](PC-05-o-sombra-luta-de-volta.md) | o Sombra luta de volta | PC-03 | 4 h | 17 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 6 | [PC-06](PC-06-agarrao.md) | o agarrão | PC-05 | 4 h | 21 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 7 | [PC-07](PC-07-mestre-sombra.md) | o Mestre Sombra | PC-05 | 5 h | 26 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 8 | [PC-08](PC-08-patio-do-templo.md) | o Pátio do Templo, do começo ao fim | PC-02, PC-05, PC-07 | 6 h | 32 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 9 | [PC-82](PC-82-bruto-arqueiro-e-projeteis.md) | o Bruto, o Arqueiro e os projéteis que faltavam | PC-05, PC-08 | 3 h | 35 h 30 | a fazer (só Blueprint e arte, sem C++ novo) |
| 10 | [PC-09](PC-09-menu-e-escolha.md) | o menu e a escolha do monge | PC-08 | 5 h | 40 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 11 | [PC-10](PC-10-quatro-na-mesma-tela.md) | até 4 monges na mesma tela | PC-09 | 5 h | 45 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 12 | [PC-11](PC-11-sangue-e-desmembramento.md) | sangue e desmembramento | PC-06, PC-08 | 6 h | 51 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 13 | [PC-12](PC-12-finalizacoes.md) | finalizações | PC-06, PC-11 | 8 h | 59 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 14 | [PC-13](PC-13-chefes-das-fases.md) | os chefes das fases | PC-07, PC-12 | 10 h | 69 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 15 | [PC-14](PC-14-poderes-e-furia.md) | os três poderes de cada monge e a Fúria | PC-04 | 6 h | 75 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 16 | [PC-15](PC-15-inimigos-das-fases.md) | os inimigos novos das fases 2 a 4 | PC-05, PC-11 | 8 h | 83 h 30 | nuvem pronta (tabelas prontas, sem C++ novo) |
| 17 | [PC-16](PC-16-armadilhas.md) | as armadilhas do cenário | PC-06, PC-11 | 8 h | 91 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 18 | [PC-17](PC-17-caminho-do-monge.md) | o caminho do monge (os dois finais e o santuário) | PC-08, PC-09, PC-12 | 8 h | 99 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 19 | [PC-18](PC-18-esquiva-e-direcional.md) | esquiva e golpe direcional | PC-05 | 6 h | 105 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 20 | [PC-19](PC-19-trilha-e-som-do-golpe.md) | a trilha que acompanha a luta e o som do golpe | PC-08 | 8 h | 113 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 21 | [PC-20](PC-20-nota-de-estilo.md) | a nota de estilo | PC-10 | 5 h | 118 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 22 | [PC-21](PC-21-juntos-e-melhor.md) | juntos é melhor (levantar o companheiro e o chefe do tamanho do grupo) | PC-10 | 4 h | 122 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 23 | [PC-23](PC-23-golpe-final-dos-chefes.md) | o golpe final de cada chefe | PC-13, PC-12 | 6 h | 128 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 24 | [PC-24](PC-24-conquistas.md) | conquistas | PC-09 | 3 h | 131 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 25 | [PC-25](PC-25-dicas-que-ensinam.md) | dicas que ensinam jogando | PC-09 | 3 h | 134 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 26 | [PC-26](PC-26-pausa.md) | pausa com até 4 jogadores | PC-09, PC-10 | 3 h | 137 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 27 | [PC-27](PC-27-cenas-da-historia.md) | cenas da história com legendas | PC-08, PC-09 | 4 h | 141 h 30 | nuvem pronta (C++ escrito, não compilado; falas são rascunho) |
| 28 | [PC-28](PC-28-resultado-da-fase.md) | resultado da fase | PC-08, PC-10, PC-27 | 3 h | 144 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 29 | [PC-29](PC-29-sobrevivencia.md) | modo Sobrevivência | PC-08, PC-09, PC-13, PC-15 | 4 h | 148 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 30 | [PC-30](PC-30-acessibilidade.md) | acessibilidade | PC-09, PC-10, PC-27 | 3 h | 151 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 31 | [PC-31](PC-31-desafios-de-combo.md) | desafios de combo na sala de treino | PC-03, PC-06, PC-12 | 3 h | 154 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 32 | [PC-32](PC-32-modo-aprendiz.md) | modo Aprendiz por jogador | PC-09, PC-18 | 2 h | 156 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 33 | [PC-33](PC-33-tempo-e-medalhas.md) | tempo e medalhas por fase | PC-28 | 2 h | 158 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 34 | [PC-34](PC-34-inimigos-de-elite.md) | inimigos de elite | PC-05, PC-08 | 2 h | 160 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 35 | [PC-35](PC-35-trocar-os-botoes.md) | trocar os botões | PC-09, PC-10 | 2 h | 162 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 36 | [PC-36](PC-36-trajes.md) | trajes dos monges | PC-02, PC-09 | 3 h | 165 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 37 | [PC-37](PC-37-placar-local.md) | placar local com iniciais | PC-09, PC-28 | 2 h | 167 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 38 | [PC-38](PC-38-desafio-do-dia.md) | desafio do dia | PC-29, PC-34 | 2 h | 169 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 39 | [PC-39](PC-39-armas-do-cenario.md) | armas do cenário | PC-03, PC-06, PC-10 | 3 h | 172 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 40 | [PC-40](PC-40-bestiario.md) | bestiário | PC-09 | 2 h | 174 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 41 | [PC-41](PC-41-desafio-dos-quatro.md) | Desafio dos Quatro | PC-13, PC-29 | 2 h | 176 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 42 | [PC-42](PC-42-creditos.md) | créditos | PC-09, PC-27 | 1 h 30 | 178 h | nuvem pronta (C++ escrito, não compilado) |
| 43 | [PC-43](PC-43-estatisticas.md) | estatísticas | PC-09 | 1 h | 179 h | nuvem pronta (C++ escrito, não compilado) |
| 44 | [PC-44](PC-44-escolher-fase.md) | escolher fase | PC-09, PC-33 | 1 h 30 | 180 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 45 | [PC-45](PC-45-ataque-em-dupla.md) | ataque em dupla | PC-21, PC-28 | 1 h 30 | 182 h | nuvem pronta (C++ escrito, não compilado) |
| 46 | [PC-46](PC-46-lista-de-golpes.md) | lista de golpes | PC-26, PC-35 | 1 h 30 | 183 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 47 | [PC-47](PC-47-correr-e-investida.md) | correr e investida | PC-03 | 1 h 30 | 185 h | nuvem pronta (C++ escrito, não compilado) |
| 48 | [PC-48](PC-48-menu-completo.md) | menu principal completo | PC-09 | 1 h | 186 h | nuvem pronta (C++ escrito, não compilado) |
| 49 | [PC-49](PC-49-cerco-de-360.md) | cerco de 360° | PC-05, PC-18 | 1 h 30 | 187 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 50 | [PC-50](PC-50-santuario.md) | santuário entre as fases | PC-17 | 1 h 30 | 189 h | nuvem pronta (C++ escrito, não compilado) |
| 51 | [PC-51](PC-51-vasos.md) | vasos quebráveis | PC-03 | 1 h 30 | 190 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 52 | [PC-52](PC-52-camera-da-arena.md) | câmera da arena e trechos de câmera | PC-10, PC-49 | 1 h 30 | 192 h | nuvem pronta (C++ escrito, não compilado) |
| 53 | [PC-53](PC-53-anuncios-e-claroes.md) | anúncios, clarões e tremores | PC-07, PC-12 | 2 h | 194 h | nuvem pronta (C++ escrito, não compilado) |
| 54 | [PC-54](PC-54-modo-foto.md) | modo foto | PC-26 | 2 h | 196 h | nuvem pronta (C++ escrito, não compilado) |
| 55 | [PC-55](PC-55-tela-de-carregamento.md) | tela de carregamento | PC-44 | 1 h 30 | 197 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 56 | [PC-56](PC-56-provocacao.md) | provocação | PC-10, PC-21 | 2 h | 199 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 57 | [PC-57](PC-57-camera-lenta-do-fim.md) | câmera lenta do fim | PC-52 | 1 h 30 | 201 h | nuvem pronta (C++ escrito, não compilado) |
| 58 | [PC-58](PC-58-continuar.md) | "Continuar?" | PC-26 | 1 h 30 | 202 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 59 | [PC-59](PC-59-vibracao-do-controle.md) | vibração do controle | PC-30 | 1 h | 203 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 60 | [PC-60](PC-60-aviso-pelas-costas.md) | aviso de golpe pelas costas | PC-49, PC-18 | 2 h | 205 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 61 | [PC-62](PC-62-caminho-do-mestre.md) | Caminho do Mestre (novo jogo +) | PC-48, PC-17 | 1 h 30 | 207 h | nuvem pronta (C++ escrito, não compilado) |
| 62 | [PC-63](PC-63-legendas-de-som.md) | legendas de som | PC-30 | 1 h 30 | 208 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 63 | [PC-64](PC-64-aprendiz-na-pausa.md) | Modo Aprendiz na pausa | PC-30, PC-26 | 1 h | 209 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 64 | [PC-65](PC-65-aparar.md) | aparar | PC-05, PC-18 | 2 h | 211 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 65 | [PC-66](PC-66-pisao.md) | pisão | PC-05, PC-11 | 2 h | 213 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 66 | [PC-67](PC-67-guarda-quebrada.md) | postura e guarda quebrada | PC-65 | 1 h 30 | 215 h | nuvem pronta (C++ escrito, não compilado) |
| 67 | [PC-68](PC-68-quique.md) | quique na parede e no chão | PC-03, PC-05 | 2 h | 217 h | nuvem pronta (C++ escrito, não compilado) |
| 68 | [PC-69](PC-69-pagina-da-steam.md) | capturas, trailer e requisitos para a página da Steam | PC-65, PC-66, PC-67, PC-68 + externa | 4 h | 221 h | nuvem pronta (textos em rascunho) |
| 69 | [PC-71](PC-71-prologo-e-bruto-no-patio.md) | o prólogo no Novo jogo e o Bruto no Pátio | PC-27, PC-82 | 1 h | 222 h | nuvem pronta (C++ escrito, não compilado) |
| 70 | [PC-72](PC-72-pronto-para-console.md) | pronto para console (o que dá para fazer sem o cadastro) | PC-01 | 1 h 30 | 223 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 71 | [PC-73](PC-73-conquistas-na-plataforma.md) | conquistas na plataforma e o jogo suspenso | PC-72 | 1 h | 224 h 30 | nuvem pronta (C++ escrito, não compilado) |
| 72 | [PC-74](PC-74-desenho-dos-botoes.md) | o desenho dos botões de cada aparelho | PC-25, PC-73 | 1 h 30 | 226 h | nuvem pronta (C++ escrito, não compilado) |
| 73 | [PC-75](PC-75-aviso-de-salvando.md) | gravar sem travar e o aviso de "salvando" | PC-72, PC-74 | 1 h | 227 h | nuvem pronta (C++ escrito, não compilado) |
| 74 | [PC-76](PC-76-lista-de-golpes-e-controles-no-console.md) | a lista de golpes com o desenho dos botões, e os controles sem teclado no console | PC-74 | 1 h | 228 h | nuvem pronta (C++ escrito, não compilado) |
| 75 | [PC-77](PC-77-confirmar-no-switch.md) | confirmar e voltar onde a plataforma manda (Switch 2) | PC-74 | 45 min | 228 h 45 | nuvem pronta (C++ escrito, não compilado) |
| 76 | [PC-78](PC-78-perfil-portatil.md) | o perfil portátil (Switch 2) para os efeitos | PC-11 | 1 h | 229 h 45 | nuvem pronta (C++ escrito, não compilado) |
| 77 | [PC-79](PC-79-desenhos-nas-opcoes.md) | o desenho dos botões na tela de trocar os botões | PC-35, PC-74 | 1 h | 230 h 45 | nuvem pronta (C++ escrito, não compilado) |
| 78 | [PC-80](PC-80-texto-do-portatil.md) | o texto maior no portátil (Switch 2) | PC-78, PC-30 | 30 min | 231 h 15 | nuvem pronta (C++ escrito, não compilado) |
| 79 | [PC-81](PC-81-salvo-que-nao-se-le.md) | o salvo que existe e não se deixa ler | PC-72, PC-75 | 1 h | 232 h 15 | nuvem pronta (C++ escrito, não compilado) |
| 80 | [PC-83](PC-83-floresta-em-blocos-cinzas.md) | a Floresta Viva em blocos cinzas | PC-08, PC-13, PC-15, PC-16, PC-82 | 4 h | 236 h 15 | a fazer (só mapa, sem C++ novo) |
| 81 | [PC-84](PC-84-poco-em-blocos-cinzas.md) | o Poço das Almas em blocos cinzas | PC-08, PC-13, PC-15, PC-16, PC-82 | 4 h | 240 h 15 | a fazer (só mapa, sem C++ novo) |
| 82 | [PC-85](PC-85-torre-em-blocos-cinzas.md) | a Torre do Feiticeiro em blocos cinzas | PC-08, PC-13, PC-15, PC-16, PC-82 | 4 h | 244 h 15 | a fazer (só mapa, sem C++ novo) |
| 83 | [PC-61](PC-61-reliquias.md) | relíquias escondidas | PC-40, PC-08, PC-83, PC-84, PC-85 | 3 h | 247 h 15 | nuvem pronta (C++ escrito, não compilado) |
| 84 | [PC-70](PC-70-armadilhas-que-faltavam.md) | as armadilhas que faltavam | PC-08, PC-83, PC-84, PC-85, PC-68 | 3 h | 250 h 15 | nuvem pronta (C++ escrito, não compilado) |

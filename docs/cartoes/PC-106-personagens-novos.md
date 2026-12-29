# PC-106: personagens e inimigos refeitos a partir de imagem

**Objetivo:** trocar os corpos feitos por script (o Lobo-Raiz primeiro, depois os inimigos e os monges) por modelos bem feitos.
**O que o Felipe vê:** o lobo novo andando, mordendo e caindo ao lado do antigo; depois, um personagem por vez.
**Teto de tempo:** 6 h para o lobo. Passou disso, para e mostra o que tiver.
**Depende de:** o Felipe escolher como a imagem vira modelo 3D.

## De onde veio
Felipe, 27/12/2026: os personagens ainda não estão bons e os cachorros estão horríveis; usar o Gemini, que é bom com imagens.

## Passos
1. Folha de referência no Gemini (frente, lado e costas, fundo liso, pose A nas pessoas). O pedido começa com "Crie uma imagem"; numa conversa nova.
2. Imagem para modelo 3D (ferramenta a decidir pelo Felipe).
3. No Blender: conferir a forma, reduzir a malha e prender nos ossos que já usamos (os do Manny; no lobo, os de `Tools/lobo.py`), para as
   animações, o sangue e os cortes continuarem valendo.
4. No jogo: material, medida de quadro com 8 na tela, testes do personagem e vídeo ao lado do antigo.
5. Uma linha em `docs/licencas.csv`, com `gerado_por_ia` = sim.

## Regras
- Nada pago nem conta nova sem o Felipe aprovar. Desenho nosso: nada que lembre personagem de outro jogo, e nenhum rosto de pessoa real.
- Modelo e textura ficam no repositório privado da arte.

## Critério de pronto
- O Felipe aprovou o lobo no jogo, a 60 fps com 8 na tela; os outros personagens seguem o mesmo caminho.

## Diário
- 27/12/2026: três folhas geradas no Gemini (Lobo-Raiz, Long e Sombra), em `docs/img/pc-106/referencias.jpg`. Falta a etapa do modelo 3D.

- 28/12/2026: o Felipe aprovou testar o lobo no Meshy grátis; a conta e a entrada são dele. Conferido na ajuda do Meshy: no plano grátis só
  se baixa a forma sem pintura (modelo Meshy 6 Lite, 10 por mês, 100 créditos por mês) e sem usar várias vistas; com pintura, só pago. Sem conta,
  as páginas do TRELLIS.2 (360 s de GPU por pedido) e do TRELLIS recusaram por limite de uso. Se a forma grátis servir, a pintura sai das
  folhas do Gemini, projetada no Blender.
- 28/12/2026: o TRELLIS da Microsoft (a primeira versão, MIT) roda no PC: perto de 1 minuto por modelo e 6,5 GB de placa. Quatro lobos gerados; o melhor
  usou as três vistas do Gemini (`docs/img/pc-106/lobo-trellis.jpg`, 115.658 vértices antes de reduzir). Falta reduzir a malha, assar a textura,
  prender nos ossos e ver no jogo. Como se faz: `Tools/trellis/LEIAME.md`. O TRELLIS.2 não foi tentado no PC: pede 24 GB.
- 28/12/2026: pesquisa das alternativas em `docs/pesquisa-modelos-3d.md`. O Gemini não gera malha; reserva para o lobo: o Animal Variety Pack,
  grátis na Fab. Gente: completar o MetaHuman, que espera a entrada do Felipe na conta da Epic.
- 28/12/2026: o Felipe mandou levar o lobo do TRELLIS ao jogo ("Pode levar"). Está no jogo com ossos, movimentos, cortes e pintura tirada dos desenhos:
  73.410 triângulos no nível mais perto (o antigo tinha perto de 83 mil). Vídeo do antigo ao lado do novo: `docs/img/pc-106/lobo-antigo-e-novo.mp4`.
  - **8 lobos e quatro monges, em 1080p:** 8,5 e 9,5 ms por quadro em média (duas medidas), 9,7 e 10,8 ms em 95% deles; o antigo, no mesmo dia e na
    mesma cena, 10,6 ms. Medidas com outro programa na placa deram de 12 a 15 ms e não valem: antes de medir, ver o `nvidia-smi pmon`.
  - De noite a pintura sumia no preto: o material ganhou clareada, luz fraca na sombra e um contorno frio.
  - O lombo do corpo novo é mais baixo: a conferência do galope passou de 45 para 38 cm no mínimo (o novo faz 43).
  - **Queda do jogo achada no caminho, antiga e de todos os lutadores:** o primeiro golpe de projétil num osso podia derrubar o jogo, porque a animação
    física da engine lia a pose enquanto ela estava na mistura com a física. Vista na parte `alma` do PC-15 e de novo no teste novo
    (`primeiros`, uma de duas corridas). Corrigida em `UPDSAnimacaoFisica`; depois, seis corridas sem queda, e numa delas a pose faltou e o jogo seguiu.
  - Falta: a aprovação do Felipe. Em aberto: o bando se amontoa em cima do monge e um lobo entra no outro (já era assim), e o fim do vídeo antigo
    parou aos 17 s por um erro do roteiro de gravação.
- 28/12/2026: o Felipe viu o vídeo e não aprovou: "o lobo ficou comprido, com movimentação feia". O que mudou, ainda fora da Unreal:
  - **Corpo:** malha nova do TRELLIS, mais curta (do ombro à bacia, 0,98 da altura; era 1,26), repintada, com ossos e cortes refeitos.
  - **Movimento:** as patas patinavam. O jogo toca o andar a 300 cm/s, e a pata pisava a 53; no galope, a 500 com o corpo a 600 ou 700. O andar
    virou um trote e o galope foi refeito; a duração do passo agora sai da velocidade. `Tools/conferir-lobo.py` acusa se voltar a patinar.
  - **Bando:** o lobo rodeia de frente, e não de lado, e sai de cima dos outros corpos (`EmpurraoEntreCorpos`, em `Nucleo/PDSCerco.h`).
  - Falta: compilar, `montar-pc106.py`, a parte `ronda` do teste do PC-15, medir com 8 lobos e gravar. O rabo ainda não balança: não tem osso.
- 28/12/2026: o Felipe decidiu usar os movimentos do Animal Variety Pack da Fab (grátis, licença padrão, já na biblioteca dele). A sessão da pesquisa
  baixa o pacote e passa os movimentos para os nossos ossos; o corpo, a separação do bando e a entrada no jogo ficam na sessão do PC. O trote e o
  galope calculados valem até lá e ficam de reserva.
- 28/12/2026: os movimentos da Fab estão nos nossos ossos (parado, andar, correr, mordida, salto, atingido, caído, levantar e morto), lidos de
  `Art/LoboRaiz/Movimentos`, que não vai ao Git; sem a pasta, valem as contas do `Tools/lobo.py`. No galope do pacote a pata patinava (de 170 a 580 cm/s,
  com o corpo a 650): `firmar` prende cada pata no apoio (agora de 541 a 639). O rabo ganhou três ossos e balança. Visto no Blender.
- 28/12/2026, na Unreal: quatro lobos em volta do Long por 14 s (`ronda`, no teste do PC-15). Com o lobo de antes, um entrava no corpo do outro em
  163 de 1349 medidas e andava de lado em 57 de 322; agora, 0 de 3440 e 44 de 1476. A pata no apoio escorrega 0,29 da velocidade no passo firme; na
  arrancada escorrega mais, porque o parado ainda se mistura ao andar. O bando escondia o monge: agora quem está sem ficha espera a 3,8 m
  (coluna `IaEspera` da `Lutadores.csv`), e quem mordeu recua de 1 a 1,7 s e dá a vez a outro. Ficam em média 1,9 de 4 lobos colados.
  Na arena aberta do Bambuzal, o lobo que recuava ia para fora do limite, onde o monge não chega, e a luta não acabava: a vaga agora fica dentro
  da arena (parte `beirada` do teste do PC-99: 329 cm além do limite antes, 140 depois). Testes: PC-15 inteiro, PC-83 (chão e quatro), PC-105 (cerco,
  guarda, emboscada e quatro monges), PC-101, PC-99, PC-14 e PC-11, sem falha. Oito lobos e quatro monges a 1080p: 9,2 ms por quadro em média e
  10,1 no pior de cada vinte. Vídeo em `docs/img/pc-106/bando-de-lobos.mp4`. Falta o Felipe aprovar.
- 28/12/2026: o Felipe ainda acha o lobo esticado ("o lobo ainda esta esticado", pela sessão da pesquisa). O corpo mais curto está em prova fora do
  repositório; boca, orelhas e pelo que se mexem já estão prontos lá e entram junto com ele. Provado sem salvar: o `SkeletonModifier.add_bone`
  aceita um osso novo filho de `head` (`mandibula`), o esqueleto do Manny ganha o osso sem perder nem trocar a ordem dos outros, e uma animação o
  gira. A mandíbula e as orelhas vão ser ossos novos.
- 28/12/2026: **o "esticado" era defeito da montagem, e não do corpo.** A Unreal acerta o comprimento de quase todos os ossos pela razão entre o corpo e o
  Manny; as animações levavam o comprimento do lobo, e a conta entrava duas vezes. No jogo o pescoço tinha 30 cm no lugar de 12, o lombo quase o dobro, e
  as pernas de trás saíam encolhidas. No Blender estava certo, e por isso não se via. Valia para todo lobo desde o corpo antigo. Agora
  a animação leva o comprimento do Manny, e o teste do lobo no PC-15 mede osso por osso (`do_tamanho_certo`): nenhum fora por mais de 2 cm.
  O corpo mais curto foi descartado: o Felipe preferiu o de antes ("No video tava melhor antes", pela sessão da pesquisa).
  - **Entrou junto:** a boca abre na mordida (39 graus) e no salto, as orelhas mexem, o pelo balança com a brisa e com a corrida, e o rabo dobra
    repartido nos três ossos, sem vinco. A malha com boca tinha as faces viradas para dentro e saía cinza no jogo; a montagem desvira.
  - **Medido:** oito lobos e quatro monges a 1080p, 8,5 ms por quadro em média e 9,4 em 95% deles.
  - **Testes sem falha:** PC-15 (lobo, ronda, bando, alma, aperto, guarda, primeiros), PC-105 (cerco, luta1, emboscada, quietos), PC-99 (beirada),
    PC-83 (chão) e PC-11 (partes arrancadas).
  - Vídeo, com o antes ao lado e a luta depois: `docs/img/pc-106/lobo-do-tamanho-certo.mp4`. Falta o Felipe aprovar. Em aberto: a pose do lobo morto,
    que perto de 0,75 s fica com as pernas de trás e o rabo esticados no ar.
- 28/12/2026: o Felipe pediu um modelo novo, bem feito ("ainda esta muito feio, queria que nós criassemos um modelo novo"), e escolheu: "Sim, o lobo
  novo". **O corpo, os ossos e os movimentos do Animal Variety Pack da Fab estão no jogo**, com pelo, cipós e olhos nossos; o corpo do TRELLIS saiu.
  - **Como entra:** `Tools/blender/vestir-lobo.py` lê o lobo pronto, fora do repositório, e o escreve em `Art/LoboRaiz` com os nomes de osso do Manny. O
    esqueleto ganhou dez ossos (`pescoco_3`, `dedos_*`, `rabo_1` a `rabo_6` e a `mandibula`, que já havia). O Blueprint, os golpes, o sangue e o
    corte são os de antes. Quatro níveis de detalhe feitos à mão: 71, 33, 17 e 11 mil triângulos. O corpo antigo ficou em `Art/LoboRaiz-antigo`.
  - **Ossos:** o teste agora compara o lugar de cada junta, e não só o comprimento; visto falhar com o corpo antigo. A Unreal só estica o osso, sem virá-lo.
  - **Patas:** no galope do pacote elas patinavam (0,45 da velocidade, no teste `ronda`). `firmar`, no `Tools/lobo.py`, as prende no apoio: 0,17.
    O lobo antigo dava 0,29.
  - **Cor:** o pelo foi clareado na sombra; contra a luz do Pátio o bando virava um vulto preto.
  - **Medido:** oito lobos e quatro monges a 1080p, 9,3 ms por quadro em média, 11,1 em 95% deles e 20,9 no pior (o antigo dava 8,5, 9,4 e 16,5). Medido
    antes de clarear o pelo, que só muda dois números do material.
  - **Testes sem falha:** PC-15 inteiro, PC-105 (cerco, emboscada, quietos e a fase inteira na `luta1`), PC-99 (beirada), PC-83 (chão), PC-14 (fúria e
    poderes do Long) e PC-11 (partes, poça, finalização e pedaços). Depois de clarear, de novo `lobo` e `ronda`.
  - Vídeo: `docs/img/pc-106/lobo-novo.mp4`. Falta o Felipe aprovar. Em aberto: as orelhas não têm osso e só andam com a cabeça; no primeiro sangue
    da sessão as gotas saem pretas por um instante, enquanto a Unreal compila o material (ver se acontece no executável).
- 28/12/2026: o Felipe viu o vídeo e respondeu, pela sessão da pesquisa: "o visual ficou ok, falta ajustar o som tambem". Os quatro sons do lobo
  (`S_Lobo_*`) são sintetizados e têm uma versão só. A sessão da pesquisa prepara os novos; o lobo só fecha quando ele aprovar o som.
- 28/12/2026: o Felipe mandou começar o **Sombra** enquanto o som do lobo é preparado. A prova saiu da folha do Gemini que já tínhamos: o TRELLIS fez
  a forma com as três vistas (semente 1; a 2 saiu com uma tira solta) e o `Tools/trellis/pintar-gente.py` projetou a pintura. Ele serve bem porque o
  rosto é coberto, a parte em que a malha por imagem falha. Comparação em `docs/img/pc-106/sombra-prova.jpg`. Nada mudou no jogo.
  - Falta, se ele aprovar: folha em tamanho cheio, uma foto por lado; reduzir a malha, abrir o mapa e assar a textura; separar a saia e a faixa das
    pernas; prender nos ossos do Manny; cortes, testes, medida com oito na tela e vídeo. A conferir de perto: as mãos e um buraco preto acima da faixa.
- 28/12/2026: **os sons novos do lobo estão no jogo.** O Felipe ouviu a comparação na sessão da pesquisa e respondeu: "Pode colocar". São 26 versões de sete
  sons, feitas de cinco gravações de cachorro (CC0, em `docs/licencas.csv`); os quatro sons sintéticos antigos saíram.
  - **Como toca:** o aviso novo `UPDSAvisoDeSom` sorteia uma versão a cada vez, sem repetir a última nem entre lobos. O ganido e a morte são do componente de
    som (`VozDeDor`, `VozDeMorte`). Rondando, só um lobo rosna por vez, a cada 3 a 6 s (`VozDeRonda`), e se cala ao bater ou apanhar. As patas soam ao
    pisar; com muitos lobos, cada uma fica mais baixa. As regras estão em `Nucleo/PDSSom.h`.
  - **Achado:** tirar os avisos de uma montagem não a marcava como mudada, e ela não era salva: o ganido antigo tocaria junto do novo. `avisos`, no
    `Tools/montar-pc09.py`, agora salva sempre.
  - **Testes sem falha:** PC-15 (`som`, novo, visto falhar antes; `lobo` e `bando`), PC-99 (`beirada`) e PC-105 (`cerco`). Medido a 1080p com oito lobos e quatro
    monges, já com o pelo clareado: 8,8 ms por quadro em média, 9,8 em 95% deles e 23,0 no pior.
  - Vídeo com som: `docs/img/pc-106/lobo-com-som.mp4`. Falta o Felipe ouvir na mistura do jogo, com a música e os golpes; o lobo fecha com isso.
- 28/12/2026: o Felipe ouviu o vídeo do jogo e respondeu: "Aprovo os sons". **O Lobo-Raiz está pronto**, no visual e no som. O próximo é o Sombra, que espera a
  resposta dele sobre a prova (`docs/img/pc-106/sombra-prova.jpg`).
- 28/12/2026: o Felipe viu a prova e respondeu: "Aprovo o Sombra". Começa a versão final.
- 28/12/2026: **o Sombra novo está no jogo**, no lugar do antigo em todas as fases. Falta o Felipe ver o vídeo.
  - **Como foi feito:** o caminho está no `Tools/trellis/LEIAME.md`. Os ossos, os golpes, as regras e a altura (177 cm) são os de antes; as mãos são as do
    MetaHuman. 29,8 mil triângulos, quatro níveis de detalhe, textura de 2048.
  - **Consertado olhando no jogo:** escuro demais de noite (pintura mais clara); pontinhos de luz no colete (pano com aspereza baixa demais); mancha roxa na saia
    (o contorno valia no avesso do pano). O golpe que a tabela chama de `chute` é um gancho: a perna não sobe, e a saia não estica.
  - **Testes sem falha:** PC-11 inteiro (duas conferências novas, vistas falhar antes), PC-05, PC-06, PC-82 (mortes do Long e do Shen e o Arqueiro) e PC-14 (poderes
    do Long). Depois do último ajuste do contorno, de novo as partes, a poça e o fogo do PC-11.
  - **Medido** a 1080p com oito inimigos e quatro monges: 9,3 ms por quadro em média, 10,0 em 95% deles e 19,5 no pior.
  - Vídeo: `docs/img/pc-106/sombra-novo-lutando.mp4`. Em aberto: todos os Sombras são iguais; o rosto e a saia não têm movimento próprio; no
    primeiro golpe da sessão aparece um quadrado claro no chão, provavelmente material compilando (ver no executável).
- 29/12/2026: o Felipe viu o vídeo do Sombra no jogo e respondeu: "Aprovo, siga". **O Sombra está pronto.** O próximo é a Garra.
- 29/12/2026: **prova da Garra**, em `docs/img/pc-106/garra-prova.jpg`. Folha nova do Gemini: caçador de cabeça enrolada em linho, gola de pele, túnica
  vermelho-tijolo sem mangas e braçadeiras de couro; sem capuz, para não se confundir com o Sombra. No acervo do estúdio não havia pessoa que servisse. O TRELLIS
  fez três versões; ficou a semente 1 (a 2 tem um furo no alto da cabeça, e a 3, um nariz pontudo). Nada mudou no jogo.
  - Falta, se ele aprovar: as lâminas dos punhos, que são as nossas de hoje e ficaram fora do desenho de propósito, porque peça fina sai ruim no TRELLIS; o
    alto da cabeça e o dos ombros, que nenhuma das três vistas mostra; lascas soltas nas braçadeiras e um furo no peito; uma mancha cor de pele
    na lateral da saia; ossos, cortes, testes, medida com oito na tela e vídeo. No `Tools/montar-pc11.py`, trocar a trama da Garra, que serve de base ao pano.
- 29/12/2026: o Felipe viu a prova e respondeu: "Aprovo a Garra". **A Garra nova está no jogo**, no lugar da antiga em todas as fases. Falta o Felipe ver o vídeo.
  - **Como foi feito:** o mesmo caminho do Sombra (`Tools/trellis/LEIAME.md`). Os ossos, os golpes e as regras são os de antes; as mãos são as do MetaHuman e as
    lâminas, as nossas. 30,9 mil triângulos, quatro níveis de detalhe, textura de 2048, 175 cm (a antiga tinha 177).
  - **Consertado olhando no jogo:** braços brancos demais (o material clareia a pintura 2,2 vezes, e a pele da foto já era clara); riscos pretos no braço (dois
    pedaços do corpo no mesmo lugar do mapa); uma dobra da saia acesa em laranja (o contorno valia em face virada para trás, e o da Garra era o mais forte
    do clã); lâminas que só espelhavam o céu azul.
  - **Testes sem falha:** PC-11 inteiro (três conferências novas da Garra, duas vistas falhar com a antiga), PC-05, PC-06, PC-82 (mortes do Long e do Shen e o Arqueiro),
    PC-14 (poderes do Long) e PC-100 (`guardas`, `telhado` e `aviso`).
  - **Medido** a 1080p com oito Garras e quatro monges: 9,7 ms por quadro em média, 11,5 em 95% deles e 17,5 no pior (o limite é 16,7).
  - **A vigiar:** às 12:30 o driver de vídeo caiu uma vez (`GPU crash detected`, nvlddmkm 153), com dois editores abrindo ao mesmo tempo. A mesma fila,
    repetida, passou inteira, e a queda não voltou no resto do dia. Causa não achada.
  - Vídeo: `docs/img/pc-106/garra-nova-lutando.mp4`. Em aberto: todas as Garras são iguais; o rosto e a saia não têm movimento próprio; no lado da saia sobram
    faixas vermelhas.
- 29/12/2026: o Felipe viu o vídeo da Garra no jogo e respondeu: "Aprovo, siga". **A Garra está pronta.** O próximo é o Bruto.
- 29/12/2026: **prova do Bruto**, em `docs/img/pc-106/bruto-prova.jpg`. Ele é o Quebra-Portão, e a armadura é feita dos portões que arrombou: tábuas de laca
  vermelha com tachões, ombreiras de tábua, elmo liso, pano no rosto e corda na cintura. A primeira folha do Gemini parecia cavaleiro europeu com saia
  romana; a segunda, na mesma conversa, corrigiu. No acervo do estúdio não havia nada que servisse. O TRELLIS fez três versões; ficou a semente 1 (a 3 tem
  furos nas mangas e na saia). Nada mudou no jogo.
  - Falta, se ele aprovar: um furo pequeno na manga, a ponta quebrada das ombreiras, a saia borrada atrás dos braços, ossos, cortes, testes, medida com
    oito na tela e vídeo.
- 29/12/2026: **a luz dos lutadores não chega aos inimigos, em nenhuma fase.** A linha que liga o canal 1 está no `BeginPlay` de `APDSLutador`, e o
  `APDSInimigo` não herda dele. Medido na Cisterna, com a luz da frente mais forte e outras duas por trás: o Long passa de 67,7 para 81,9 de brilho médio, e o Bruto
  fica em 31,4 e 31,6. O conserto muda a cara de todas as fases, então o Felipe vê as fotos antes.
  - Confirmado no motor: todos os inimigos estão com o canal 1 desligado. Ligando o canal só no teste, eles deixam de ser silhuetas:
    `docs/img/pc-84/luz-antes-depois.jpg`. As três luzes de contorno testadas (fria, forte e quente) acrescentam pouco; a proposta é só o conserto.
    A Garra fica clara demais com ele, porque a pintura dela e a do Sombra foram clareadas 2,2 vezes para compensar a luz que faltava: ajustar junto.
    O conserto pede teste no jogo, medida de quadro com oito e olhar as quatro fases.

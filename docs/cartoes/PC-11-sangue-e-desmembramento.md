# PC-11: sangue e desmembramento

**Objetivo:** a luta fica brutal e bonita de ver. Cada golpe espirra sangue do tamanho dele; lâmina corta e sangra
mais; a roupa e a pele vão escurecendo; o chão fica manchado e o corpo deixa poça. Golpe forte que mata arranca braço,
perna ou cabeça, que voam com física enquanto o toco jorra; a finalização sempre leva a cabeça. O Sopro do Dragão
queima em vez de sangrar. Tudo some com "Sangue: desligado" no menu.
**O que o Felipe vê:** um vídeo de 60 s em câmera normal e lenta: socos e chutes no Sombra com jatos e manchas, um
chute forte arrancando a perna, a Garra cortando, uma finalização arrancando a cabeça, o Sopro queimando, e a mesma
cena com o sangue desligado.
**Teto de tempo:** 6 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-06 (finalização) e PC-08 (a fase) fechados. Não precisa do PC-09 e do PC-10.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSSangue.h`, testado (384 conferências):
  - natureza de cada golpe pela tabela (coluna Som e Projetil): pancada, corte (lâmina, flecha, shuriken) ou fogo;
    chute, investida e joelhada batem com o pé;
  - sangue por acerto: intensidade pelo dano (o mais forte a partir de 20), corte sangra 1,5×, até 7 jatos, mancha
    no chão a partir de 0,3, poça na morte, a roupa escurece a cada acerto; defesa e "sangue desligado" não sangram;
    fogo queima;
  - desmembramento só de inimigo que morre: corte 70%, pancada forte (14+) 40%, média (10+) 20%, fraca 8%, especial
    +30%; pé arranca perna, mão arranca braço, do lado de onde veio o golpe (o outro lado se já foi); corte leva a
    cabeça 1 vez em 4; finalização sempre a cabeça, voando mais alto; chefe só perde parte na finalização;
  - limites: até 24 partes no chão (30 s cada) e 60 manchas (90 s); as mais antigas somem primeiro.
- `UPDSComponenteSangue`, já criado em todo `APDSLutador` e `APDSInimigo` (componente `Sangue`): jatos de Niagara com
  os parâmetros `Jatos`, `Intensidade` e `Direcao`; manchas e poça (decal no chão); parâmetros de material `Sangue`
  e `Queimado` em todas as malhas do lutador; esconde o osso (`head`, `upperarm_l/r`, `thigh_l/r`) em todas as
  malhas que o tenham; faz voar a parte (`Partes`), prende a tampa do corte no toco (`Tampas`) e o jorro
  (`EfeitoDoToco`, 3 s); evento `AoArrancar` para o som; `Arrancar` para ensaio. A câmera lenta da finalização
  já vem do roteiro (PC-12): não pôr outra no `AoArrancar`.
- O componente de combate guarda o último golpe recebido (natureza, pé, especial, direção).

## Regras
- **Realismo, não desenho animado:** sangue escuro e viscoso, que gruda e escorre; nada de vermelho vivo de tinta.
  Referência: cinema de artes marciais com efeito prático. Câmera lenta só na finalização (0,3 s).
- **Originalidade:** nada de copiar fatality, nome ou animação de Mortal Kombat. Nossas finalizações têm forma nossa.
- Nada pago. Niagara e materiais feitos aqui; partes cortadas da malha do próprio MetaHuman (a licença do MetaHuman
  permite usar na Unreal); decal de sangue feito no Substance/Blender ou de fonte grátis com licença anotada em
  `docs/licencas.csv`. Assets só no repositório de arte.
- 60 fps com 8 inimigos e 4 jogadores no pior momento (todos sangrando). Se não segurar, baixar a contagem de
  partículas por jato no Niagara, não as regras.

## Passos
1. Compilar `PunhosDeShaolinEditor` com o editor fechado. Erros: consertar, anotar e virar regra no conferidor.
2. `NS_Sangue_Jato`: jatos em leque na `Direcao`, gotas com gravidade que viram respingo ao bater no chão (colisão de
   partícula barata), névoa fina; escala por `Intensidade`, contagem por `Jatos`. `NS_Sangue_Toco`: jorro pulsando,
   mais forte no começo. `NS_Queima`: brasa, faísca e fumaça no corpo.
3. Materiais: `M_Sangue_Respingo` e `M_Sangue_Poca` (decal com brilho molhado; a poça cresce em 2 s e escurece);
   nas roupas e pele do Sombra, do Long e do Shen, o parâmetro `Sangue` (máscara de manchas que se espalha) e
   `Queimado` (carvão e brasa).
4. Partes: no Blender, cortar da malha do Sombra a cabeça, os braços e as pernas no osso certo, fechar o corte com
   carne e osso e importar como `SM_Sombra_Cabeca`, `SM_Sombra_Braco_E` etc.; `BP_Parte_*` com física e colisão
   simples; tampas do toco (`SM_Toco_*`). Ligar em `Partes` e `Tampas` do `BP_Sombra` (e da Garra).
5. Conferir que esconder o osso some também no rosto e na roupa do MetaHuman (malhas que seguem o corpo). O cabelo,
   a barba, as sobrancelhas e os cílios (Groom) não são malha com esqueleto: pôr a etiqueta `Cabeca` (Component
   Tags) em cada um, e eles somem com a cabeça. A tampa do toco (`SM_Toco_*`) tem o pivô na junta do corte (ombro,
   quadril, pescoço), na direção do osso cortado; a parte que voa (`BP_Parte_*`) não bate nas cápsulas, só no
   chão, nas paredes e nos corpos.
6. Som no `AoArrancar`: carne rasgando e osso quebrando, sem exagero.
7. Conferir jogando no `L_Fase1_Patio`:
   - soco fraco espirra pouco, chute forte espirra muito, a Garra corta e sangra mais;
   - defesa não sangra; o Sopro queima e não arranca;
   - morte por golpe forte às vezes arranca, do lado certo; finalização sempre leva a cabeça (o Mestre Sombra não
     morre na fase 1: foge, e nunca fica tonto);
   - o jato sai do lugar do golpe no corpo (no peito, mesmo ajoelhado ou deitado; no toco, no corte), não no ar;
   - a poça nasce embaixo de onde o corpo parou, não no meio do voo;
   - o chão vai ficando manchado e as manchas velhas somem sem piscar; partes somem afundando depois de 30 s;
   - "Sangue: desligado" no menu tira tudo isso (fica o golpe, o som e a faísca da defesa); desligado pela pausa
     no meio da luta, o que já estava na tela some (partes, manchas, sujeira, tocos) e os corpos voltam inteiros;
   - 60 fps no pior momento com 4 jogadores.
8. Vídeo (1920×1080, 60 fps) em `docs/img/pc-11/sangue-e-desmembramento.mp4`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 7 passam, jogando.
- Vídeo, linhas em `docs/licencas.csv` e diário com os números ajustados (chances, intensidades).
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- Finalizações próprias de cada monge (animações nossas, com corte de câmera), sangue na lente da câmera, partes
  arrancadas em vivos (chefe ferido), corte ao meio.

## Diário
**25/12/2026, na Unreal.** Montado, testado no editor e filmado (`docs/img/pc-11/sangue-e-desmembramento.mp4`).
- **O que se arranca:** a cabeça, os braços e as pernas dos quatro do clã, já vestidos (Sombra, Garra, Bruto e Mestre), cada
  parte com o pano dela e a tampa de carne e osso no corpo. São 20 partes e 20 tampas, cortadas no Blender.
- **O que mudou depois de ver no jogo:**
  - com a cor de sangue de verdade, nada se via: preto no piso molhado, à noite, com a câmera a 9 m. O vermelho subiu, as
    gotas dobraram de tamanho e o jato leva perto de 40% mais delas. No chão, o meio é escuro e só a beira é viva;
  - respingo com 1,3 m de meia largura (era 0,9) e poça com 1,2 m (era 1,6);
  - quem apanhava muito virava uma estátua vermelha. Agora a sujeira cheia cobre perto de metade do pano, e o traje e a
    cor do jogador continuam à vista;
  - chance de arrancar na morte: pancada fraca 15% (era 8%), média 35% (era 20%), forte 55% (era 40%). O corte segue em 70%.
- **O teste dizia "0 falhas" sem rodar tudo:** com várias cenas pedidas, só a primeira rodava. Corrigido. Dois prazos dele
  também eram curtos (a fumaça da queima e o sumiço das manchas).
- **Diversão e visual, em uma linha:** o golpe que mata agora tem consequência que se vê, e o chão conta onde a luta foi.
- **Falta conferir:** no executável, com quatro monges ao mesmo tempo, e a aprovação do Felipe (quanto sangue é o certo).

# PC-02: prova do monge

**Objetivo:** provar que dá para chegar ao visual fotorrealista com ferramentas grátis, antes de qualquer combate.
**O que o Felipe vê:** um vídeo de 20 s, em 1920×1080 a 60 fps, de Long andando, correndo e parando em guarda num
pedaço de pátio de templo à noite, com luz de lanterna e fogo.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-01 fechado.

## Regras
- Só conteúdo grátis: MetaHuman, Megascans, Game Animation Sample, gratuitos da Fab. Cada asset que entrar ganha
  uma linha em `docs/licencas.csv`.
- Nada licenciado no Git; migrar para `Content/` só o que a cena usa, nunca o pacote inteiro.
- Imagem no alvo do projeto: SM6, Lumen, sombras virtuais. Sem truque que não vá para o jogo.

## Prioridade (23/12/2026, aprovada pelo Felipe)
Luz, névoa e pedra molhada primeiro: é o que mais muda a imagem, e é grátis. Se o tempo apertar, o que se corta é
a variedade do cenário, não a luz. Nenhum sistema de luta novo passa na frente deste cartão.

## O que a nuvem já escreveu (rodar e ajustar, não refazer)
- `Tools/montar-pc02-patio.py` monta o `L_PatioNoite`: lua em contraluz, névoa volumétrica, duas lanternas na escada,
  quatro na varanda, braseiro, exposição quase travada, chão de lajes com poças, escadaria e templo em blocos, e o
  `BP_Long` com a câmera mais baixa. **Nunca rodou na Unreal:** foi escrito sem ela. Cada propriedade que a 5.8
  recusar vira um aviso `[PC-02]` no log; corrigir no script.
- Os blocos (etiqueta `PC02_Trocar`) só dão escala e composição, e saem quando entrar o kit. As luzes (`PC02_Luz`)
  ficam.
- **Ordem sugerida:** rodar o script e acertar a luz com os blocos e o Manny (1 h); kit escaneado no lugar dos
  blocos (1 h); Long em MetaHuman (1 h 30); vídeo e medida (30 min).
- **Fotografar a cada etapa** com a câmera do jogo e comparar com a anterior. O que olhar:
  - o corpo se separa do fundo pela contraluz, mesmo parado no escuro;
  - o fogo aparece refletido nas poças, e só nelas (chão todo espelhado parece plástico);
  - há preto de verdade na imagem, e a chama não vira mancha branca;
  - a névoa mostra o facho das lanternas sem lavar o templo.
- **MetaHuman por script:** a 5.8 traz exemplos em
  `Engine/Plugins/MetaHuman/MetaHumanCharacter/Content/Python/examples/` (`example_create_asset.py`,
  `example_auto_rig.py`, `example_download_textures.py`, `example_add_clothing.py`, `example_assembly.py`). O rig e as
  texturas saem da nuvem da Epic: o editor precisa estar com a conta da Epic aberta, e só o Felipe pode entrar nela.
  Pedir isso no começo e seguir na luz enquanto espera.
- As texturas do kit chegam secas: nas pedras do chão, repetir a ideia do `M_PC02_PedraMolhada` (nas poças,
  escurecer a cor e baixar a aspereza para perto de 0,06).

## Passos
1. **Long:** criar no MetaHuman Creator um homem jovem do leste asiático, magro e atlético, cabeça raspada, rosto
   marcado de treino (ver `docs/biblia.md`, seção 5). Roupa provisória de monge: a mais próxima do kit de roupas
   do MetaHuman, em vermelho com faixa amarela. Exportar para `Content/PunhosDeShaolin/Personagens/Long/`.
2. **Locomoção:** do Game Animation Sample, migrar só o necessário para andar, correr, parar e virar com motion
   matching, e ligar no MetaHuman de Long. Controle por gamepad: analógico esquerdo.
3. **Pátio:** um pedaço de 20 × 20 m com chão de pedra gasta, uma escadaria, duas lanternas acesas, um braseiro
   e uma parede de templo ao fundo, com Megascans. Noite, lua fraca, céu com névoa.
4. **Câmera:** fixa em trilho lateral alta, a do gênero (ver `docs/biblia.md`, seção 3), seguindo Long.
5. Gravar o vídeo jogando (não por sequência): andar, correr, parar, virar, parar em guarda perto do braseiro.
6. Medir o tempo de quadro na cena (`stat unit`) e anotar.

## Critério de pronto
- Vídeo em `docs/img/pc-02/long-patio.mp4` (até 20 s; é captura nossa, pode ir ao Git) e 3 capturas paradas.
- Tempo de quadro anotado; meta de 16,6 ms.
- Diário com a lista dos assets usados e as linhas novas em `docs/licencas.csv`.
- O Felipe olha o vídeo e diz se o caminho grátis serve. Se não servir, a lista do que pesou (pele, roupa,
  animação, luz) vira a proposta do que comprar, com preço em reais.

## Diário
### 23/12/2026: a luz e o pátio (o Claude no PC)
- `Tools/montar-pc02-patio.py` rodou. Corrigido: pinos do ruído; texturas virtuais; lua de 1,5 para 5 lux; lanternas de
  900 para 320 lm, varanda de 350 para 90, braseiro de 2600 para 750; papel e brasa bem menos brilhantes.
- Pedra escaneada do City Sample da Epic, que já estava no PC, no acervo do Detonauto: chão de laje rachada com
  poças e calcário nas paredes, medida pelo mundo (os blocos esticados não esticam a textura).
- O templo ganhou forma por script: degraus em pedras soltas, fiadas, porta de almofadas com cravos, janelas de
  treliça acesas, colunas com base, lanternas de papel e muros dos lados. A labareda é um material próprio.
- Tempo de quadro a 1920×1080 na RTX 4070 Ti, com o Manny: média 5,9 ms, 1% pior 8,0 ms (meta 16,6).
- `Tools/gravar-pc02.py` mede e joga o roteiro. Vídeo da etapa: `docs/img/pc-02/patio-noite.mp4` (ainda com o Manny).
- Duas sessões não abrem a Unreal ao mesmo tempo que uma compila: o editor espera calado no começo do log.
- **Falta:** o Long em MetaHuman. O PC não tem o "MetaHuman Creator Core Data" (opção da UE 5.8 no Epic Games
  Launcher), sem o qual não há textura de pele nem roupa. Depois: guarda de verdade e o vídeo final `long-patio.mp4`.
- O Launcher só instala o Core Data (4,967 GB) junto com a Unreal 5.8.4. O Felipe aprovou; está pausado em 4% até a
  sessão do Detonauto fechar a Unreal. Depois: recompilar, `Tools/testar-pc03-no-play.py` de novo e o Long.
- **Unreal 5.8.4 e o pacote do MetaHuman instalados** (23/12, 22:10). Recompilado do zero (`Succeeded`);
  `Tools/testar-pc03-no-play.py` de novo: 20 conferências, 0 falhas. O Launcher atualizou junto o plugin Fab.
- `Tools/montar-pc02-long.py` cria o `MHC_Long`: parte do modelo pronto Kelvin, com corpo magro e atlético, cabeça
  raspada, sem barba, roupa vermelha com costura amarela. Retrato: `docs/img/pc-02/long-retrato.jpg`.
- O pacote grátis só tem **uma roupa** (camiseta e bermuda). Serve para a prova; o traje de monge é outro trabalho.
  Na prévia há furinhos de pele na barriga e no ombro da camisa: ver se a montagem final os esconde.
- **Parado aqui:** o esqueleto do rosto, as texturas altas e a montagem vêm da nuvem da Epic. O editor abre a página de
  login no navegador do PC e espera (o log repete `authorization_pending`). Só o Felipe entra na conta. Com ele no
  PC, rodar o mesmo script com `-NuvemDaEpic`. Depois: ligar ao `BP_Long`, guarda de verdade, vídeo e medida.

### 25/12/2026: o Long de monge no jogo, sem a nuvem da Epic (o Claude no PC)
- O Long do jogo já não é o Manny. `Tools/tirar-monges.py` tira do `MHC_Long` o corpo, a cabeça, a pele e os olhos, o que o editor
  faz sem login; `Tools/blender/vestir.py` costura no Blender a calça, a túnica, a faixa, as caneleiras e os sapatos por cima dele;
  `Tools/montar-trajes.py` monta o `SK_Long` com os ossos do Manny, para as animações servirem sem ajuste. São 134.928 triângulos.
  Ensaio: `docs/img/pc-02/long-traje-ensaio.jpg`; no jogo, o vídeo do PC-08.
- A sobrancelha é pintada na pele: a de fios vem da nuvem. O rosto ainda **não mexe**: expressão, texturas altas e a montagem
  definitiva continuam esperando o login.
- Pelo mesmo caminho saíram a Sombra, a Garra, o Bruto e o Mestre, cada um com o seu corpo e o seu traje.
- O Shen veio no mesmo dia, um pouco depois: `MHC_Shen` a partir do modelo pronto Bo, mais largo e mais velho que o Long, com a
  Túnica da Montanha (cor de terra, gasta, manga comprida e a faixa de pano atravessada no ombro). São 191.203 triângulos. A mão no
  bastão se confere no PC-09.
- Defeito achado ampliando a foto do chute: a pele da planta do pé furava a sola, no Long e no Shen. O pé dentro da sapatilha agora
  sai da malha, e o `vestir.py` se recusa a gravar se sobrar.
- `Tools/montar-pc02-long.py` virou `Tools/montar-pc02-monges.py`: agora cria os dois monges (`-Monges=Shen` escolhe um).

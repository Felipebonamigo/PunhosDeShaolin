# PC-100: do Pátio ao Bambuzal sem tela de carregamento

**Objetivo:** a fase seguinte começa no mesmo mundo, sem tela preta, com o resultado e o santuário no meio. É o "caminho só" aprovado em
26/12/2026 (`docs/historia-longa.md`, seção 9), agora na campanha, e não na prova do PC-99.
**O que o Felipe vê:** vídeo de 90 s: o Mestre Sombra foge, o resultado, o santuário, os três sinos, a escadaria e a primeira onda do
Bambuzal, sem corte.
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-83 (o Bambuzal) e PC-99 (a prova).

## Como (decisão de 26/12/2026)
- **Cada fase continua um mapa próprio**, que abre sozinho em "Escolher fase" e no "Continuar". Na campanha, o mapa seguinte entra por
  carregamento em segundo plano, no lugar certo do mundo.
- **Um diretor acordado por vez.** Muito código procura "o" diretor do mundo (cerca de vinte lugares). O da fase seguinte nasce dormindo se
  já houver outro acordado, e todos passam a perguntar por `APDSDiretorDaFase::Acordado(Mundo)`. Na passagem, o antigo sai e o novo acorda
  com o estado limpo. Zerar o estado de um diretor só, à mão, deixaria sobra de uma fase na outra.
- **O carregamento começa na vitória**, atrás do resultado e do santuário, com a luta parada: um engasgo ali não se nota.
- **Se o mapa seguinte falhar**, vale o caminho de hoje (`OpenLevel`): nunca a partida presa.

## Passos
1. No diretor: dormir, acordar, passar a vez; trocar as buscas soltas por `Acordado`. Regra que der para o núcleo, com teste.
2. Na instância: a próxima fase vira a atual sem `OpenLevel`, com o progresso gravado e vida, chi, vidas e pontos como hoje.
3. HUD, trilha, câmera e som de ambiente seguem de um diretor para o outro sem piscar.
4. O portão dos três sinos no fim do Pátio; abre depois do santuário e só com o Bambuzal pronto.
5. Limpar o Pátio quando o grupo já não pode voltar, para a memória não somar oito fases.
6. Testar com 1 e 4 jogadores, com a troca durante uma queda, com "Continuar" e com "Escolher fase". Medir quadro e memória. Gravar.

## Critério de pronto
- Compila sem erro; núcleo com 0 falhas; os testes do PC-08, 09, 10, 17 e 99 seguem verdes.
- Do Mestre Sombra à primeira onda do Bambuzal sem `OpenLevel` nem tela preta.
- Nenhum quadro acima de 33 ms fora das telas de resultado e santuário; a memória volta ao que era depois de limpar o Pátio.
- "Continuar" e "Escolher fase" abrem o Bambuzal sozinho, como hoje.

## Diário
**27/12/2026, sem a Unreal (o PC estava com o Detonauto).** Escrito e conferido fora do motor; nada compilado ainda.
- **Mudança no desenho:** a descida dos três sinos virou um mapa próprio, a **passagem** (`L_Passagem1`, planta em `Tools/planta_da_passagem.py`),
  com um diretor sem lutas nem medalha. O jogo troca duas vezes: Pátio, passagem, Bambuzal. A segunda troca só acontece quando o **último** do
  grupo chega, e sem inimigo de pé (`AvancoNaPassagem`, no núcleo).
- **A passagem carrega logo no começo do Pátio**, e não na vitória: é leve, e do meio do Pátio já se vê o portão adiante. O portão carrega o
  Bambuzal durante o puzzle.
- **Câmera:** `PassarEnquadramento` (núcleo) leva a câmera de um diretor para o outro no mesmo ponto do mundo.
- **A noite:** a passagem usa a lua, a névoa e o fundo do Bambuzal, no mesmo lugar do mundo. A do Pátio se troca atrás da tela do santuário.
- **Fundo em volta** (`Tools/fundo_em_volta.py`): a câmera nova olha para a frente, onde só havia céu liso. O fundo pintado agora fecha os lados
  que ela vê, com um céu sem a segunda lua (`T_NoiteSemLua`), e há mata também do lado direito.
- **Memória:** vencida a primeira luta do Bambuzal, o cenário do Pátio e a passagem saem.
- **Teste:** `emenda` e `emendaDosQuatro` em `Tools/testar-pc100-no-play.py`.

**27/12/2026, com a Unreal.** Compilado, montado, jogado e gravado (`docs/img/pc-100/`).
- **O Pátio é refeito por `Tools/refazer-patio.py`**, e não mais pelo `montar-pc08.py` inteiro, que apagava o santuário, a pausa e o resultado do
  HUD. Ordem quando o Pátio muda: refazer-patio, montar-pc16, montar-pc104, montar-pc100, montar-passagem.
- **Consertos que só a Unreal mostrou:** o portão carregava a própria passagem (salvar um mapa com outro nome troca as referências a ele: o destino
  se liga depois de salvar e reabrir); a parede do começo do Bambuzal barrava quem chega da passagem (sai quando se chega por ela); o nome do
  Bambuzal aparecia duas vezes; a Garra que avisa fazia ronda e não via o grupo (agora fica olhando para o portão).
- **Medido nas trocas:** a câmera anda 26 cm no quadro da troca, com 0° de giro. Vencidos os primeiros lobos, saem o Pátio e a passagem:
  de 2130 para 1138 peças.
- **Câmera com quatro:** perto e quase por trás com o grupo junto (a uns 6 m), aberta com ele espalhado (a uns 15 m), todos na tela. Quem é lançado
  na beira pode sair da tela um instante, até ela alcançar; mais de 0,5 s, o teste reprova.
- **Testes adaptados às cinco lutas do Pátio novo:** PC-08, 09, 10, 11, 12, 14, 15, 16, 17, 18, 82, 83 e 99. Vários ainda jogavam durante a cena de
  abertura, que prende o monge, ou com os guardas novos no meio da prova.
- **Quadro nas trocas** (1280 x 720, no editor, sem foto): média de 8 a 9 ms, 95% abaixo de 9,5 ms. Sobra um quadro de 134 ms durante os sinos. O
  rastro da Unreal mostra a causa: a malha-fonte do Grão-Presa (`FSkeletalMeshModel`), dado que só existe no editor. **Falta confirmar no executável.**
  A limpeza do Pátio custa um quadro de 43 a 46 ms, depois da primeira luta: acima do critério de 33 ms, também a medir no executável.
- **"Continuar"** abre o Bambuzal sozinho, com um diretor só (teste `volta`, do PC-09). "Escolher fase" ainda não existe no menu: é o PC-44.
- **Troca com o monge no ar:** teste `emendaNaQueda`; a câmera não pula.
- **A carne e os ossos das peças do Bambuzal** podiam sair no cinza padrão: faltava a marca de Nanite nos dois materiais.
- **Legenda:** o nome de quem fala saía por cima da fala no quadro em que ela aparecia. Agora ela acende no quadro seguinte (teste `falas`, do PC-105).
- **`montar-pc83.py`** tira o mapa velho do disco antes de montar (com cópia): com a passagem apontando para ele, a Unreal não salvava por cima.

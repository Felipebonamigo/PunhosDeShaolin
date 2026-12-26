# PC-12: finalizações

**Objetivo:** cada monge tem quatro finalizações próprias, escolhidas pela direção na hora de agarrar o tonto: parado
(B), para frente (direção + B), para trás (direção para longe + B) e a de chi (especial com 50 de chi). Cada uma é um
roteiro: as partes saem na hora certa, o alvo morre no momento do golpe final, a câmera fica lenta no instante mais
forte e o nome da finalização aparece na tela. A de fogo queima em vez de cortar.
**O que o Felipe vê:** vídeo de 60 a 90 s com as 8 finalizações (4 do Long, 4 do Shen) no Sombra, uma na Garra e
uma com "Sangue: desligado".
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-06 (agarrão) e PC-11 (sangue) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Tabela `Data/Finalizacoes.csv` (lida no Play): lutador, id, nome, comando, natureza, duração, hora da morte, cortes
  com hora e parte (`0.7:bracoDireito 1.9:cabeca`), custo de chi, pontos extras, câmera lenta (quando e quanto
  tempo) e se vale contra chefe.
  - Long: Coice do Dragão (parado), Garras do Tigre (frente), Raiz Arrancada (trás), Brasa Interior (chi, fogo).
  - Shen: Golpe do Pilão (parado), Moinho de Bambu (frente), Quebra-Joelho (trás), Montanha que Cai (chi).
- Núcleo `Nucleo/PDSFinalizacao.*`, testado (431 conferências): leitura com conferência de cada linha, comando pela
  direção do controle (mais de 30% de inclinação; frente até 60° do alvo), escolha (frente/trás sem linha caem na
  parada; chefe só aceita as marcadas; chi sem chi não sai), pontos (500 + 2× o inimigo + extra; a de chi gasta o chi,
  as outras enchem) e o roteiro, que solta os eventos em ordem: corte, morte, começa e termina a câmera lenta, fim.
- Componente de combate (`PDSComponenteCombateFinalizacao.cpp`): escolhe pela direção, põe o alvo a 1 m de frente,
  toca a montagem da finalização em quem finaliza (`MontagensDasFinalizacoes`, chave = id) e no alvo
  (`MontagensAoSerFinalizado`, chave = `lutador.id`), roda o roteiro, liga a câmera lenta global
  (`EscalaDaCameraLenta` 0,3) e garante desligar no fim e no `EndPlay`. Evento `AoComecarFinalizacao(alvo, id, nome)`
  para o nome na tela, o som e a câmera; `AoCameraLentaDaFinalizacao(ligada)` no instante mais forte e
  `AoTerminarFinalizacao` quando o monge volta a lutar. Especial perto de um tonto com chi suficiente vira a
  finalização de chi.
- `UPDSComponenteSangue::ArrancarNoRoteiro`: arranca a parte que o roteiro manda (com jato forte); a finalização com
  roteiro não sorteia outro corte; a de fogo queima o corpo.

## Passos
1. Compilar com o editor fechado. Erro de compilação: corrigir no C++ e anotar no diário o que o conferidor deixou
   passar.
2. Animações em par (quem finaliza e quem morre), uma por linha da tabela, com o tempo do roteiro: a parte sai no
   instante do golpe e a morte no golpe final. Fonte: a mesma do PC-02/PC-03 (Mixamo limpo ou captura por vídeo);
   ajustar o tempo da tabela à animação, não o contrário, e anotar os números novos no diário.
   - Montagens `AM_Long_CoiceDoDragao`, `AM_Sombra_CoiceDoDragao` etc. Ligar em `MontagensDasFinalizacoes` do
     `BP_Long`/`BP_Shen` e em `MontagensAoSerFinalizado` do `BP_Sombra` e da Garra.
   - As duas montagens do par se esticam para durar a `Duracao` da tabela; se diferirem dela mais de 10%, o log
     avisa: ajustar a `Duracao` (e os tempos do roteiro) à animação.
3. Câmera: no `AoComecarFinalizacao`, aproximar a câmera do par (corte ou trilho curto) e voltar no
   `AoTerminarFinalizacao`; com 4 jogadores, a câmera volta a enquadrar o grupo no fim. Nome da finalização em
   `WBP_Luta`, grande, 1,5 s.
4. Som: golpe pesado e osso no corte; fôlego do monge; silêncio curto na câmera lenta (no
   `AoCameraLentaDaFinalizacao`, que avisa ligar e desligar).
5. Conferir jogando no `L_Fase1_Patio`:
   - parado, frente e trás dão as três finalizações diferentes; especial com 50 de chi dá a de chi e gasta o chi;
   - sem chi, o especial perto do tonto é o especial normal;
   - as partes saem na hora do golpe, do lado certo; a morte vem no golpe final; Brasa Interior queima e não corta;
   - nenhum chefe da história é finalizado assim: o Mestre Sombra foge sem ficar tonto (PC-13) e a Grão-Presa
     tonta troca a finalização pela cena dela; a regra `NoChefe` da tabela fica coberta no teste do núcleo;
   - perto de parede ou pilar, o par não entra na parede: o alvo para no muro e o monge recua;
   - a câmera lenta sempre volta ao normal (inclusive saindo da fase no meio da finalização);
   - "Sangue: desligado": a finalização acontece, sem partes e sem sangue.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-12/finalizacoes.mp4`.

## Regras
- **Originalidade:** nada de fatality, nome, frase, forma ou animação de Mortal Kombat (nem de outro jogo). Golpes de
  kung fu reais (garra do tigre, chute de mula, quebra de base) com a nossa forma. Nada de arrancar braço com as mãos
  ou coluna; nada de "FINISH HIM" nem parecido.
- Realismo: peso, contato e reação de verdade; câmera lenta curta, só no golpe mais forte.
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam, jogando.
- Vídeo e diário com os tempos ajustados da tabela.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Fica para depois
- Finalização própria de cada chefe contra os monges (derrota do jogador), finalização em dupla (dois monges no mesmo
  tonto), finalização usando o cenário (parede, pilar, sino).

## Diário
### 25/12/2026, manhã: poses, efeitos, sons e roteiros escritos sem a Unreal (o PC estava com o Detonauto)
Nada disto foi montado nem visto no jogo. As poses foram olhadas no Blender com os corpos vestidos, as contas dos materiais
compilaram no `dxc` e os scripts foram ensaiados contra os cabeçalhos da engine.
- **Os oito pares** estão em `Tools/montar-pc12.py`: contas nossas sobre o Manny, com cada parte do corpo no seu trilho. São vistos
  quadro a quadro por `Tools/blender/ver-golpes.py`, sem a Unreal (lê as poses da Epic que `Tools/tirar-poses.py` tira do projeto).
- **Tempos da tabela**, ajustados às animações: Garras do Tigre 2,4 → 2,8 s; Raiz Arrancada 2,0 → 2,2; Brasa Interior 2,2 → 2,6;
  Moinho de Bambu 2,4 → 2,6; Quebra-Joelho 2,0 → 2,2. As horas dos cortes, da morte e da câmera lenta ficaram as mesmas.
- **Câmera:** no `AoComecarFinalizacao` ela vai a 5,8 m do par, de lado, e volta no fim (`FocarNoPar`, no núcleo, com teste). Com
  mais de um monge na luta, ela volta a enquadrar o grupo.
- **Na tela:** o nome entra carimbado embaixo, no meio, por 1,8 s, com uma pincelada vermelho-escura atrás.
- **Som:** o golpe de cada parte, o fôlego do monge e o corpo que cai (`Tools/gerar-sons.py`). Na câmera lenta a música e o ambiente
  baixam e voltam sozinhos (`SM_Silencio`).
- **Efeitos:** fogo nas mãos do Long, por dentro do peito e pela boca do inimigo na Brasa Interior; na Montanha que Cai, a laje do pátio
  quebra em placas (`UPDSAvisoDeMarca`: o decalque de partícula da engine só tem 50 cm).
- **Falha de jogo achada nas contas:** a finalização para trás quase nunca sairia. O monge gira 900° por segundo e a mão só acha quem
  está a até 60° da frente: segurar para trás por mais de 0,07 s já perdia o tonto. O agarrão agora aceita também quem estava na
  frente antes da virada, só para finalizar (`AMaoAcha`, no núcleo, com teste visto falhar antes).
- **A conferir no jogo:** o Bruto é grande (escala 1,38) e os golpes na cabeça podem passar por baixo dela. Ideia, se ficar feio: o
  Bruto tonto de joelhos, que põe o pescoço a uns 149 cm.
- Falta: compilar, montar, rodar `Tools/testar-pc12-no-play.py` (partes `long`, `shen` e `limites`), gravar com `Tools/gravar-pc12.py` e
  escrever aqui o que mudou na diversão e no visual.
- 26/12, no PC: compilado e montado. `Tools/testar-pc12-no-play.py`: `long` 70, `shen` 72, `limites` 41 e `arena` 6 conferências, 0
  falhas; a fase inteira (PC-09, parte `fase`) 85, 0 falhas.
- **Falha de jogo achada na gravação:** a arena trancada só segurava os monges. O terceiro golpe jogava o inimigo a 15,2 m do meio (a
  parede fica a 12 m) e ele levantava tonto onde ninguém chegava: a finalização se perdia. Agora quem é jogado para na parede
  (`EixoDoJogado`, no núcleo, e `SegurarOsJogados`, no diretor; testes vistos falhar antes, no núcleo e no jogo).
- A gravação corre na primeira arena, trancada por uma Sombra parada e invisível: no caminho livre a luta anda mais de 8 m por
  finalização e a onda entrava no meio do roteiro.
- Vídeo: `docs/img/pc-12/finalizacoes.mp4`, 99 s (o cartão pede de 60 a 90): cinco do Long, com a Garra, e cinco do Shen, a última com
  o sangue desligado. Enviado ao Felipe em 26/12.
- **Diversão e visual:** a câmera aproxima, o nome entra e o corpo cai em pedaços na hora do golpe; é o momento mais forte da luta até
  aqui. Fora da finalização, a câmera da arena deixa os dois pequenos quando há só um inimigo.
- Falta: a aprovação do Felipe e ver no executável.

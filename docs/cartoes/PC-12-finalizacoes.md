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
(o PC escreve aqui)

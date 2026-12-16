# PC-36: trajes dos monges

**Objetivo:** recompensa para as conquistas. Cada monge tem sete trajes (o padrão e seis liberados por conquistas);
cada jogador escolhe o seu na tela de escolha. Com quatro jogadores e dois monges, o traje ajuda a separar quem é
quem (junto com a cor do jogador).
**O que o Felipe vê:** vídeo de 30 s: na escolha, o Long passa do Manto do Templo para a Seda do Dragão (as setas
pulam os trancados) e entra na fase vestido com ela; a galeria mostrando os trancados e como ganhar.
**Teto de tempo:** 3 h (é arte: um traje novo por vez, começando pelos dois de cada monge mais fáceis de ganhar).
Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-02 (o monge MetaHuman) e PC-09 (escolha) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSTrajes.*` e `Data/Trajes.csv` (14 trajes, com nome, descrição e a conquista que libera).
  2698 conferências.
- `UPDSInstanciaDoJogo`: `MudarTraje(Jogador, Passo)`, `GetTrajeDoJogador`, `GetNomeDoTrajeDoJogador` e
  `GetTrajesDoMonge` (para a galeria: liberado ou não, e como liberar; o de final escondido sai "???").
- `APDSLutador`: `VestirTraje`, `GetTraje` e o evento `AoVestirTraje(Traje)`, que o diretor chama no começo da fase.
- Revisão de 16/12/2026, já no código: na galeria, o "como liberar" traz a conquista e o que fazer ("Cem Sombras:
  Derrote 100 inimigos."), não só o nome; as ocultas continuam "???".
- `Data/Trajes.csv` é CSV novo: tocar `PunhosDeShaolin.Build.cs` (ou compilar com `-NoUBTMakefiles`) antes de
  empacotar; sem isso, no jogo empacotado ninguém troca de traje e a galeria fica vazia.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `BP_Long` e `BP_Shen`: no `AoVestirTraje`, um `Switch on Name` que troca as malhas de roupa e os materiais (uma
   variação de cor e tecido do mesmo corte já conta como traje). Primeiro os de ordem 2 e 3 de cada monge; os
   outros podem ficar com uma variação de cor provisória, anotada no diário.
   - Só as malhas de roupa (componentes filhos com Leader Pose) e os materiais: nada de trocar a malha do corpo nem
     o Physics Asset (o corpo, a animação com física e o sangue dependem deles).
   - A cor do jogador (PC-10) é posta antes, ao ganhar o controle; o `AoVestirTraje` vem depois e troca os
     materiais. No fim do `AoVestirTraje`, recriar os materiais dinâmicos e pôr de novo `GetCorDoJogador` (o mesmo
     parâmetro de cor nos materiais novos); também no `AoMudarOpcoes`.
3. `WBP_Selecao`: o nome do traje embaixo do monge. Trocar o traje já é do C++, por aparelho: cima e baixo no
   direcional, setas ↑/↓ e W/S do lado do WASD (LB/RB só chegariam pelo aparelho 0 e trocariam o traje do jogador
   errado). Redesenhar no `AoMudarEscolha`.
4. Menu Extras: galeria com `GetTrajesDoMonge`, trancados em silhueta com "como liberar".
5. Conferir jogando:
   - sem conquistas, as setas não saem do padrão;
   - com "Cem Sombras", o traje de ordem 2 aparece; trocar de monge volta ao padrão;
   - os trajes dos finais ficam "???" na galeria até o final sair;
   - quem entra no meio da fase vem com o padrão.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-36/trajes.mp4`, e uma captura da galeria.

## Regras
- Nada pago sem o Felipe aprovar item e preço em reais (roupas da Fab, se precisar, passam pela aprovação).
- Licença de cada malha ou textura nova em `docs/licencas.csv`; nada de roupa que lembre personagem de outro jogo.
- Conteúdo gerado por IA marcado `gerado_por_ia`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 5 passam.
- Vídeo, captura e diário.

## Diário
(o PC escreve aqui)

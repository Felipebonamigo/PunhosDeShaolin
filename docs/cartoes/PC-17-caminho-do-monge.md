# PC-17: o caminho do monge (os dois finais e o santuário)

**Objetivo:** as escolhas do jogador pesam. Cada inimigo tonto finalizado puxa para o Final da Raiva; cada tonto
que cai sem finalização (poupado) puxa para o Final da Disciplina (roteiro, "Os dois finais"). E os pontos de cada
fase viram experiência, gasta entre as fases no santuário em melhorias para o Long e o Shen (bíblia, seção 4).
**O que o Felipe vê:** vídeo de 60 a 90 s: o santuário entre a fase 1 e a 2 (comprar vida e força para o Long), a
fase 2 com o Long mais forte, e as duas versões da cena 4.5 (pode ser o esboço em storyboard animado).
**Teto de tempo:** 8 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-08 (fase inteira), PC-09 (menu) e PC-12 (finalizações) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `Data/Melhorias.csv`: Corpo de Ferro (vida), Respiração do Dragão (chi por acerto), Fúria Longa e Punho de Pedra
  (força), com níveis e custo (o nível n custa n × Custo).
- Núcleo `Nucleo/PDSCaminho.*`, testado (644 conferências): quem conta como finalizado ou poupado, o final (empate
  dá Disciplina), a experiência (pontos da fase ÷ 10), comprar melhoria, o bônus do monge e a gravação no progresso
  (`finalizados=`, `poupados=`, `experiencia=`, `melhoria.long.vida=2`). Novo jogo zera o caminho.
- Ponte: `UPDSInstanciaDoJogo` lê a tabela, conta os destinos, ganha a experiência ao concluir a fase e expõe
  `GetFinalDaHistoria`, `GetExperiencia`, `GetExperienciaDaUltimaFase`, `GetMelhorias`, `GetNomeDaMelhoria`,
  `GetNivelDaMelhoria`, `GetNiveisDaMelhoria`, `GetCustoDaMelhoria` e `ComprarMelhoria`. O diretor aplica as
  melhorias a cada monge que nasce; o combate soma o chi extra, a força e a Fúria mais longa e lembra se o inimigo
  já ficou tonto.
- Revisão de 16/12/2026, já no código:
  - recomeçar a mesma fase (vencida ou não, pela pausa ou no fim de jogo) volta o caminho ao da entrada, e sair para
    o menu no meio de uma fase não vencida também: a experiência da vitória e os destinos da tentativa largada não
    contam duas vezes;
  - o "Continuar" segue a volta atual (`faseDaVolta=` no progresso; o `FaseDaVolta` do núcleo): depois do Novo
    jogo, recomeça da fase 1 (não da mais longe de sempre, com o caminho zerado); depois de vencer a última fase,
    some até o próximo Novo jogo. O progresso antigo, sem essa linha, segue como era;
  - o tonto do sino e das correntes não conta como chance de poupar; a dica de poupar só aparece onde o destino
    conta (não na fase avulsa);
  - os ids das tabelas (melhoria, monge) são comparados sem olhar maiúsculas: no jogo empacotado o FName pode voltar
    "Vida" ou "Long", e a compra seguia valendo só no editor.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Santuario`: é o do PC-50 (aberto no `AoAbrirSantuario` do diretor, fechado no `AoFecharSantuario`, com o
   "Seguir" de cada jogador): não ligar no `AoFaseConcluida` nem chamar `IrParaProximaFase` daqui (quem abre a
   próxima fase é o diretor, quando todos seguem). Aqui, só o visual das melhorias: o altar do templo à luz de
   velas, a experiência do grupo subindo (um caixa só, bíblia, seção 33), as 4 melhorias com nível em contas de
   rosário e o custo; cada jogador compra para o monge dele. Som de gongo na compra.
3. Cena 4.5 em duas versões (Sequencer): o diretor já escolhe a linha (4.5d ou 4.5r) por `GetFinalDaHistoria` e
   avisa no `AoComecarCena` com o id; o Sequencer de cada uma toca nesse evento. Disciplina (Long estende a mão para
   Kuro; Wu se recupera no templo) e Raiva (Long deixa Kuro cair; Long sozinho no pátio com o brilho de sombra nos
   olhos). Sem placar na tela.
4. Conferir jogando:
   - finalizar 3 tontos e poupar 1 dá Raiva; o contrário dá Disciplina (o `Saved/SaveGames/Progresso.sav`, em
     texto, mostra a conta);
   - a experiência da fase aparece no santuário e o que sobra fica para a próxima;
   - Corpo de Ferro aumenta a barra de vida do Long, e não a do Shen; Punho de Pedra derruba mais rápido;
   - Novo jogo zera finalizados, poupados, experiência e melhorias; Continuar mantém;
   - vencer a fase 2, recomeçá-la pela pausa e vencer de novo: a experiência entra uma vez só;
   - depois do Novo jogo, o "Continuar" só aparece ao passar da fase 1; depois do final, ele some.
5. Vídeo (1920×1080, 60 fps) em `docs/img/pc-17/caminho.mp4`.

## Regras
- **Originalidade:** nada de "karma" com o visual ou o nome de outro jogo. As contas de rosário e o altar são nossos.
- Nada pago. Assets só no repositório de arte; linha em `docs/licencas.csv`.
- Pendente com o Felipe: empate dá Disciplina (padrão adotado), e os custos da tabela.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas; o log não mostra erro de tabela.
- As conferências do passo 4 passam, jogando.
- Vídeo e diário com os números ajustados.
- Em uma linha no diário: o que isto mudou na diversão e no visual.

## Diário
- 26/12/2026, madrugada, sem a Unreal (PC com o Detonauto): escrita a tela do santuário, que serve ao PC-17, ao PC-50 e ao PC-96.
  - Imagem: o altar à luz de velas, com o gongo, é uma foto do Cycles (`Tools/blender/altar.py`), em duas versões: velas baixas e altas.
    A tela mistura as duas e a chama treme.
  - C++: `UPDSTelaDoSantuario` (altar, experiência contando, tempo) e `UPDSColunaDoSantuario` (uma coluna por jogador, com o cursor dele).
    O cursor, o aviso de "Seguir" sem escolher e o texto do que cada nível dá estão no núcleo, com teste (5863 conferências, 0 falhas).
  - Montagem `Tools/montar-pc17.py`, teste `Tools/testar-pc17-no-play.py` (partes `sozinho`, `dois`, `espera`), gravação
    `Tools/gravar-pc17.py`. Som `S_Gongo`, ainda não ouvido.
  - **Nada compilado nem montado na Unreal.** Falta: compilar, montar, testar, gravar; a cena 4.5 nas duas versões (passo 3) e as
    conferências do passo 4 que pedem a fase 2 e as seguintes, que ainda não existem.
- **26/12/2026, com a Unreal.** Compilado, montado e testado: `sozinho` 101/0, `dois` 92/0, `espera` 86/0. O vídeo do santuário está no
  PC-50 (`docs/img/pc-50/santuario.mp4`).
  - As falhas da primeira rodada eram do teste: com um controle ligado, o teclado inteiro é de um jogador só (WASD, J e I), e ele apertava
    as teclas do teclado dividido. A tela já pedia a tecla certa.
  - **O que mudou:** a vitória tem um respiro, e o que se ganhou lutando vira escolha.
  - **Falta:** o Long mais forte na fase 2 e a cena 4.5 nas duas versões, que pedem fases que ainda não existem; ouvir o gongo.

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

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. `WBP_Santuario`: entra no lugar da tela de "fase concluída" (antes do `IrParaProximaFase`). Fundo: o altar do
   templo à luz de velas, a experiência ganha subindo, as 4 melhorias com nível em contas de rosário e o custo; cada
   jogador escolhe para o monge dele; "Seguir" chama `IrParaProximaFase`. Som de gongo na compra.
3. Cena 4.5 em duas versões (Sequencer), escolhida por `GetFinalDaHistoria` na vitória: Disciplina (Long estende a
   mão para Kuro; Wu se recupera no templo) e Raiva (Long deixa Kuro cair; Long sozinho no pátio com o brilho de
   sombra nos olhos). Sem placar na tela.
4. Conferir jogando:
   - finalizar 3 tontos e poupar 1 dá Raiva; o contrário dá Disciplina (o `Saved/SaveGames/Progresso.sav`, em
     texto, mostra a conta);
   - a experiência da fase aparece no santuário e o que sobra fica para a próxima;
   - Corpo de Ferro aumenta a barra de vida do Long, e não a do Shen; Punho de Pedra derruba mais rápido;
   - Novo jogo zera finalizados, poupados, experiência e melhorias; Continuar mantém.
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
(o PC escreve aqui)

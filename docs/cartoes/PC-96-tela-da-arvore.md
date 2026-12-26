# PC-96: a tela da árvore de habilidades no santuário

**Objetivo:** no santuário, antes das melhorias, cada jogador escolhe uma de duas habilidades do seu monge. O Felipe
aprovou o desenho em 24/12/2026 (`docs/arvore-de-habilidades.md`).
**O que o Felipe vê:** vídeo de 30 s com 2 jogadores, os dois de Long: cada um escolhe um lado diferente depois da
fase 1, um troca de ideia, e os dois seguem.
**Teto de tempo:** 2 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-50 (santuário) fechado.

## O que já está escrito (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSHabilidades.*` e `Data/Habilidades.csv` (12 habilidades), testados. A escolha é por jogador e por
  monge, fica no progresso e volta ao da entrada quando a fase recomeça.
- `UPDSInstanciaDoJogo`: `GetHabilidadesDoSantuario`, `GetNomeDaHabilidade`, `GetDescricaoDaHabilidade`,
  `GetLadoDaHabilidade`, `GetHabilidadeEscolhida`, `GetSantuariosAbertos`, `EscolherHabilidade`, `TemHabilidade`.
  Compilado na Unreal 5.8.4 em 24/12/2026, sem erro; ainda não foi chamado em jogo.

## Passos
1. Compilar com o editor fechado.
2. No `WBP_Santuario`, em cada coluna: as duas opções do santuário que abriu, lado a lado, com nome, descrição e a cor
   do lado. Direcional escolhe, soco confirma. As dos santuários anteriores ficam acima, menores, e podem ser trocadas.
3. "Seguir" sem escolher: avisa uma vez; apertando de novo, segue sem habilidade.
4. Ensaiar com 2 Longs, escolhas diferentes; sair pelo menu e continuar: as escolhas estão lá. Recomeçar a fase
   vencida: a escolha feita depois dela volta atrás, como a experiência.
5. Em "Escolher fase", mostrar as escolhas dos santuários anteriores à fase, antes de começar. Hoje
   `EscolherHabilidade` só aceita os santuários abertos pela partida: falta abrir os da fase escolhida.
6. Vídeo (1920×1080, 60 fps) em `docs/img/pc-96/arvore.mp4`.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas; as conferências do passo 4 passam; vídeo e diário.

## Diário
- 26/12/2026: as duas habilidades de cada santuário já estão na tela do PC-17 (ver o diário dele), sem compilar ainda. "Seguir" sem
  escolher avisa uma vez (regra no núcleo, com teste). **Atenção:** os efeitos são dos cartões PC-97 e PC-98; até eles fecharem, a
  escolha fica guardada e não muda a luta. Falta o passo 5 ("Escolher fase").
- **26/12/2026:** a escolha entre duas habilidades funciona na tela do santuário (testes do PC-17, vídeo do PC-50), com Long e Shen.
  Seguir sem escolher avisa. **Falta:** o ensaio com dois Longs, sair e continuar, recomeçar a fase vencida, o "Escolher fase"
  (passo 5) e o vídeo próprio.

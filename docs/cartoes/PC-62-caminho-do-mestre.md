# PC-62: Caminho do Mestre (novo jogo +)

**Objetivo:** quem venceu a história tem por que voltar. Depois da primeira vitória, o "Novo jogo" oferece o
**Caminho do Mestre**: a história de novo com as melhorias compradas e a experiência guardada, mas com os inimigos
mais duros (35% mais vida e 25% mais dano, por cima da dificuldade escolhida) e elites mais frequentes (+15% em cada
onda que já tem chance de elite). O placar do final (finalizar ou poupar) recomeça: o final é da nova volta. Vale só
nas fases da história (não na avulsa, na Sobrevivência nem nos desafios). Vencer dá a conquista "Mestre do Templo"
(agora são 33).
**O que o Felipe vê:** captura do Novo jogo com a opção "Caminho do Mestre" e vídeo de 30 s da fase 2 nele.
**Teto de tempo:** 1 h 30. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-48 (menu completo) e PC-17 (Caminho do Monge) fechados.

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- Núcleo `Nucleo/PDSCaminhoDoMestre.*`: liberado com uma vitória, a dificuldade por cima, a chance de elite e o
  começo da volta (guarda melhorias e experiência, zera finalizados e poupados); `caminhoDoMestre=sim` no progresso.
  4283 conferências.
- `UPDSInstanciaDoJogo`: `NovoJogo(Nivel, bCaminhoDoMestre)`, `CaminhoDoMestreLiberado`, `EstaNoCaminhoDoMestre`,
  `MestreNestaFase` (a medida `vitoria.mestre` na vitória). O inimigo nasce com a vida do Mestre, o monge apanha
  com o dano do Mestre (`UPDSComponenteCombate::bCaminhoDoMestre`) e o diretor sorteia mais elites.
- Revisão: o "Continuar" da volta do Mestre abre na fase aonde ela chegou, não na mais longe de sempre (senão um
  Mestre interrompido pularia para a Torre). Desde 16/12/2026 isso vale para toda volta, comum ou do Mestre
  (`FaseDaVolta` no núcleo, `faseDaVolta=` no progresso; o `faseDoMestre=` antigo é lido como migração).
  Inimigo com `bUsarTabela` desligado não recebe nem a dificuldade nem o Mestre (como já era): só os de teste
  usam isso.

## Passos
1. Compilar com o editor fechado (o conferidor deu 0 erros, mas não foi compilado).
2. Menu: no Novo jogo, depois da dificuldade, a escolha "Caminho comum / Caminho do Mestre" só quando
   `CaminhoDoMestreLiberado`; uma marca discreta (um selo) no "Continuar" quando `EstaNoCaminhoDoMestre` e no HUD
   quando `MestreNestaFase` (na Sobrevivência e na fase avulsa o Mestre não vale, então o HUD não mostra).
3. Jogar a fase 2 no normal com o Mestre: deve ser duro mas justo para quem tem melhorias. Se ficar injusto, baixar
   `VidaNoMestre`/`DanoNoMestre` e anotar aqui.
4. Conferir: a fase avulsa e a Sobrevivência não mudam com o Mestre ligado; o "Novo jogo" comum desliga.
5. Captura e vídeo em `docs/img/pc-62/`.

## Regras
- Nada pago.

## Critério de pronto
- Compila sem erro; `Tools/testar-nucleo.sh` com 0 falhas.
- As conferências do passo 4 passam.
- Captura, vídeo e diário.

## Diário
(o PC escreve aqui)

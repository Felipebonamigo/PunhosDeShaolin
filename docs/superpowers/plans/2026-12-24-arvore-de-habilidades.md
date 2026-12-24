# Árvore de habilidades: plano de implementação

**Objetivo:** guardar e consultar a habilidade que cada jogador escolhe em cada santuário, e deixar os efeitos prontos
para o PC fazer um a um.

**Desenho aprovado:** `docs/arvore-de-habilidades.md` (Felipe, 24/12/2026). **Execução:** direto nesta sessão.

**Arquitetura:** regra no núcleo (`PDSHabilidades.*`), tabela `Data/Habilidades.csv`, escolha dentro de `FCaminho`.
Ficar no `FCaminho` dá de graça o que já vale para as melhorias: novo jogo zera, recomeçar a fase volta ao da entrada.

## Regras que valem em todas as tarefas
- 3 santuários; 2 habilidades por monge em cada um; a escolha é por jogador (1 a 4) e por monge.
- De graça; trocar uma escolha antiga pode; escolher de um santuário que ainda não abriu, não.
- A habilidade do santuário N vale da fase N + 1 em diante. Sobrevivência e desafios ficam sem árvore.
- Ids comparados com `MesmoId`. Sem exceções, sem RTTI. Teste visto falhar antes.

## Onde é fácil errar (cada item tem teste na tarefa 1)
1. Dois jogadores com o mesmo monge: a escolha de um não muda a do outro.
2. O jogador troca de monge e volta: as escolhas do primeiro monge continuam lá.
3. Arquivo salvo torto, ou com habilidade que saiu da tabela: ignora, sem derrubar o jogo.
4. Fase 1 jogada de novo por "Escolher fase": nenhuma habilidade vale nela.
5. Id com a maiúscula trocada pela Unreal no jogo empacotado.

## Tarefa 1: núcleo e tabela
Arquivos: criar `Nucleo/PDSHabilidades.{h,cpp}` e `Data/Habilidades.csv`; mudar `Nucleo/PDSCaminho.{h,cpp}`; teste
`ArvoreDeHabilidades()` em `Tests/Nucleo/testes.cpp`.
- [x] Teste, visto falhar por falta de `PDSHabilidades.h`.
- [x] `LerHabilidades(Csv, Erros)`, `AcharHabilidade(Todas, Id)`, `HabilidadesDoSantuario(Todas, Monge, Santuario)`.
- [x] `EscolherHabilidade(Caminho, Todas, Jogador, Id, SantuariosAbertos)`,
      `HabilidadeEscolhida(Caminho, Todas, Jogador, Monge, Santuario)`,
      `TemHabilidade(Caminho, Todas, Jogador, Monge, Id, Fase)`.
- [x] Progresso: `habilidade.<jogador>.<monge>.<santuario>=<id>`.
- [x] Teste verde e tradução em `Data/en/Habilidades.csv`.

## Tarefa 2: ponte
Arquivos: `PDSInstanciaDoJogo.{h,cpp}`, `PunhosDeShaolin.Build.cs` (CSV novo).
- [x] Ler a tabela; expor ao Blueprint as habilidades de um santuário, nome, texto, lado, escolhida e escolher.
- [x] `TemHabilidade(Jogador, Habilidade)` para o combate: falso nas arenas e nos desafios.
- [ ] Conferidor (feito) e compilação na Unreal sem erro (espera o PC livre).

## Tarefa 3: cartões do PC
- [x] Um cartão para a tela, um para as 6 do Long, um para as 6 do Shen. Os números de cada efeito entram na tabela
      junto com o efeito que os usa.

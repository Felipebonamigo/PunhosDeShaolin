# Estado atual

Diário curto, a entrada mais nova em cima. Leia só as 30 primeiras linhas.

## 08/12/2026: arte no repositório privado e cartões à central
- Felipe decidiu: arte no repositório privado `PunhosDeShaolin-Arte`, clonado como `Content/`. O PC cria no PC-01.
- Felipe autorizou mandar PC-01 e PC-02 à central ("Documento de ferramentas e jogos") para a fila do PC.

## 08/12/2026: começo da pré-produção (nuvem)
- Decisões do Felipe: Unreal 5.8, só PC, repositório público. Sem resposta ainda: orçamento, violência e
  cooperativo online (padrões em `CLAUDE.md`).
- Protótipo web movido para `web/`. Tabelas `Data/Golpes.csv`, `Data/Lutadores.csv` e `Data/Ondas.csv`
  geradas dele (`Tools/exportar-dados-do-prototipo.js`, 1 px = 2,5 cm).
- Núcleo de regras em C++ puro (`Source/PunhosDeShaolin/Nucleo/`): fases do golpe, sequência, cancelar em
  especial, defesa, reações, dificuldade, combo, chi, finalização e fichas de ataque. 87 conferências, 0 falhas
  no g++ e no clang (`Tools/testar-nucleo.sh`). Ainda não compilado na Unreal: é o PC-01.
- Projeto Unreal 5.8 criado em texto (`.uproject`, alvos, módulo, `Config/`), ainda não aberto no editor.
- Documentos: bíblia, roteiro, animações, arte fora do Git. Cartões PC-01 e PC-02 na fila.
- Pendente do Felipe: aprovar bíblia e roteiro.
- Atenção às velocidades de `Data/Lutadores.csv`: a conversão do 2D dá 625 cm/s andando (rápido demais); quem
  manda na velocidade é a locomoção do Game Animation Sample, e a tabela será ajustada no PC.

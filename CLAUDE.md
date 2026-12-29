# Punhos de Shaolin

Beat-em-up em 3D, cooperativo local para até 4 jogadores na mesma tela, fotorrealista, em Unreal Engine 5.8, para PC (Steam), PlayStation 5, Xbox Series X|S e Nintendo Switch 2.
Long e Shen perseguem o Mestre Sombra para impedir a volta do Feiticeiro; no caminho juntam-se a eles Lian, Yun e Jin.
Feito pelo Felipe com o Claude.

O plano geral está em `docs/PLANO.md` (e o de produção, proposto em 13/12/2026 e seguido desde o "Siga" do Felipe em 14/12, em
`docs/plano-de-producao.md`), o design em `docs/biblia.md` e a história em `docs/roteiro.md`.
O protótipo jogável em 2D, que deu origem às regras e aos números, está em `web/`.

## Idioma

Responda sempre em português do Brasil, inclusive em commits, comentários e documentos. Nomes de código do Unreal
(classes, funções, variáveis) seguem o padrão do Unreal; nas regras puras (`Nucleo/`), os nomes são em português,
como no protótipo.

## Decisões do Felipe (08/12/2026)

- Unreal Engine 5.8. Plataformas: **PC (Steam), PlayStation 5, Xbox Series X|S e Nintendo Switch 2** (decisão do
  Felipe, 09/12/2026; antes era só PC). A geração anterior (PS4, Xbox One, Switch 1) fica de fora. O Switch 2 pede
  um perfil de qualidade próprio (ver `docs/consoles.md`). Código de console da
  Unreal e das plataformas é confidencial: **nunca entra neste repositório público**.
- **Repositório público**, para as Actions do GitHub não custarem. Consequência: **nenhum asset licenciado entra
  aqui** (ver "Arte fora do Git").
- **Até 4 jogadores na mesma tela**, cooperativo local, jogando as fases (decisão do Felipe, 08/12/2026). Uma câmera
  só, sem tela dividida. Os monges se repetem; cada jogador tem a sua cor.
- **Referência de sensação: *Shaolin Monks*** (o gênero, o ritmo e a brutalidade). Nada de copiar nome, personagem,
  golpe característico ou visual de Mortal Kombat (ver "Licenças e originalidade").
- **Muito realismo visual e muito efeito**, jogo bonito de ver e de jogar.
- **Violência forte:** bastante sangue e desmembramento (membros e cabeça), com opção de desligar no menu (padrão
  ligado). Isto resolve a pendência de violência.
- **Cooperativo só local, sem online próprio** (decisão do Felipe, 24/12/2026). No PC, jogar pela internet fica para o
  Remote Play Together da Steam (a confirmar quando houver página). O código fica **preparado para um online futuro**:
  seguir as regras de `docs/online-depois.md`, sem escrever rede nem replicação agora.
- **História longa e caminho contínuo** (aprovados pelo Felipe, 26/12/2026): cinco monges por elemento, oito fases, oito chefes, árvore de
  evolução, e um caminho só, sem tela de carregamento, com um puzzle por lugar (`docs/historia-longa.md` e `docs/roteiro.md`). Ordem: fechar
  as quatro fases que já existem com Long e Shen; depois a Lian com a Vila do Rio; só então os outros.
- Ainda sem resposta, com o padrão adotado até ele decidir: orçamento (zero; nada pago sem aprovação).
- Calendário (14/12/2026, o Felipe deixou a escolha com o Claude): premissa de 8 h de PC por semana para este jogo,
  sem tirar do Detonauto; refazer com as horas medidas no canto bonito (PC-86). Isso não muda a regra de compras.

## Como trabalhamos (o mesmo modelo do Detonauto)

- **Nuvem:** regras puras em C++ com teste, tabelas em `Data/`, documentos, roteiro, cartões do PC.
- **PC:** abrir o editor, compilar, montar cena, animar, jogar, capturar. O que se aprova olhando ou sentindo
  (imagem, animação, sensação do golpe, câmera) é feito e visto no PC.
- O que precisa do PC vai num **cartão** em `docs/cartoes/` (objetivo, passos, critério de pronto, teto de tempo,
  diário; fecha com `FECHADO`). A fila está em `docs/cartoes/FILA.md`.
- **Nunca peça ao Felipe** para rodar script, colar prompt ou mexer no PC. A central leva os cartões ao PC.
- O Detonauto tem prioridade no PC (decisão do estúdio, 06/11/2026); este jogo pega o PC quando a central liberar.
- **Rotinas do Claude** em `.claude/skills/`, comuns a todos os jogos do estúdio: `modelo-3d`, `som-livre`, `gerar-som`, `aprovar-visual` e
  `triar-playtest`. O que é só daqui fica em `.claude/jogo.md`; o texto comum se muda no `estudio-personagem`
  (`Fabrica/rotinas/`), nunca aqui.
- "Pronto" é o que o Felipe vê rodando, não teste verde. **Divertido e bonito, sempre**: aprovado por captura e jogando.

## Regras de código

1. **Regra de jogo em C++ puro** em `Source/PunhosDeShaolin/Nucleo/`, sem incluir a Unreal, compilada sem exceções
   e sem RTTI. Teste em `Tests/Nucleo/` e rodar `Tools/testar-nucleo.sh` antes de todo commit que mexe nela.
2. **A ponte com a Unreal** (personagem, componente de combate, IA, câmera) fica em `Public/` e `Private/` e só
   chama o núcleo. Blueprint só como cola fina.
3. **Dados em texto:** golpes, lutadores, fases e ondas em `Data/*.csv`, lidos pelo jogo na hora do Play com os leitores
   testados do núcleo (ajustar sem reimportar). O jogo empacotado leva `Data/` dentro do pacote
   (o `PunhosDeShaolin.Build.cs` põe cada CSV nas `RuntimeDependencies`; CSV novo pede tocar o `Build.cs` antes de
   empacotar). Ajustar sem reimportar vale no editor; no jogo empacotado, mudar um CSV pede empacotar de novo. Desde 08/12/2026 os
   CSVs são a fonte: o jogo 3D divergiu do protótipo e `Tools/exportar-dados-do-prototipo.js` se aposentou (não
   rodar para gerar). Golpes novos do 3D podem ficar em tabelas à parte (`GolpesDosChefes.csv`,
   `GolpesDosPoderes.csv`), lidas junto com a `Golpes.csv`.
4. **Desempenho:** 60 fps no PC do Felipe e nos consoles com o alvo de imagem (SM6, Lumen), até 8 inimigos em tela;
   o Xbox Series S é o piso nos consoles da Sony e da Microsoft; o Switch 2 tem o seu perfil (sem Lumen, menos
   efeitos, a medir), com a mesma jogabilidade.
5. **C++ da Unreal sem compilar:** antes de todo commit, `python3 Tools/conferir-cpp/conferir_cpp.py --todos`. Ele não substitui a
   compilação: a palavra final é do PC. **Não edite esse arquivo aqui:** é cópia do conferidor único do estúdio, no repositório privado
   `estudio-personagem` (`Fabrica/codigo/`). Erro que escapar vira regra nova lá, com teste, e `python Fabrica/codigo/distribuir.py --copiar`
   leva a versão nova aos jogos. Sessão da nuvem sem aquele repositório anota o erro que escapou em `docs/estado-atual.md`.
6. Nada de `std::string` (nem struct que o contenha) dentro de `TArray`/`TMap`: os contêineres da Unreal movem itens
   copiando bytes. Use `std::vector` para os tipos do núcleo.
7. Commits pequenos, mensagem em português no imperativo.

## Arte fora do Git

Este repositório é público e o `.gitignore` deixa de fora `Content/`, `Art/`, `Fab/` e `Downloads/`. A arte vive no
repositório **privado** `Felipebonamigo/PunhosDeShaolin-Arte` (decisão do Felipe, 08/12/2026), clonado como
`Content/` no PC, com LFS. Detalhes em `docs/arte-fora-do-git.md`. Nunca force (`git add -f`) arquivo dessas pastas.

## Licenças e originalidade

- Nenhum asset entra no jogo sem uma linha em `docs/licencas.csv`.
- **Nada pago sem o Felipe aprovar o item e o preço, em reais.** Economizar primeiro; quando ele perguntar qual é a
  melhor forma, dizer a melhor de verdade, paga ou não.
- **Originalidade:** o gênero e a sensação de jogo são a referência, mas personagens, nomes, golpes, história e
  visual são nossos. Nunca usar personagens, nomes, golpes característicos, símbolos ou o universo de Mortal Kombat
  (ou de outro jogo), nem em texto de loja. Poder "do mesmo tipo" (bola de fogo, giro, voadora) pode; cópia de um
  golpe característico, com a mesma forma e o mesmo nome, não.
- Conteúdo gerado por IA que o jogador vê é marcado `gerado_por_ia` na tabela de licenças (declaração da Steam).

## Convenções de nomes

Prefixos de assets: `BP_` Blueprint, `SM_` malha estática, `SK_` malha com esqueleto, `M_`/`MI_` material,
`T_` textura, `NS_` Niagara, `SW_`/`MS_` som, `DT_` DataTable, `WBP_` interface, `L_` mapa, `AM_` montagem de
animação, `ABP_` Blueprint de animação. Classes C++ com o prefixo `PDS`, por exemplo `APDSLutador` e
`UPDSComponenteCombate`.

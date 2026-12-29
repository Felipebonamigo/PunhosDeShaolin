# Punhos de Shaolin: o que as rotinas precisam saber

A parte deste jogo nas rotinas comuns do estúdio (`.claude/skills/`). A rotina é igual em todos os jogos e se muda no `estudio-personagem`
(`Fabrica/rotinas/`); o que é só daqui se muda aqui. Cada título `##` tem o nome da rotina, e o que está nele vence o texto comum.

Vale para todas: **este repositório é público**. Modelo, textura e som vão para o repositório privado de arte (`Content/`), nunca para este
(`docs/arte-fora-do-git.md`). O PC é dividido com o Detonauto, que tem prioridade: abrir a Unreal só na vez deste jogo.

## modelo-3d

- Estilo: fotorrealista, artes marciais de época (`docs/biblia.md`, seção 9). Gente em destaque é MetaHuman; criatura começa por corpo pronto, com ossos.
- Originalidade: nada com nome, silhueta ou traje de personagem de outro jogo, nem de Mortal Kombat.
- Registro: uma linha em `docs/licencas.csv` (`asset,origem,licenca,link,credito,gerado_por_ia,onde_fica,observacao`) no mesmo commit. Com crédito
  preenchido, rode também `python Tools/gerar-creditos.py`, que atualiza a tela de créditos, e ponha a tradução em `Data/en/CreditosDeTerceiros.csv`.
- Gerar por imagem: `Tools/trellis/LEIAME.md`. O TRELLIS serve bem para quem tem o rosto coberto, como o Sombra.
- Limite: 60 quadros por segundo com 8 inimigos e 4 monges.

## som-livre

- O que o jogo já tem: os sons nossos feitos por conta (`Tools/gerar-sons.py`), as vozes gravadas do Lobo-Raiz e o que está em `docs/licencas.csv`. Os
  arquivos ficam em `Content/PunhosDeShaolin/Sons`, com o nome `S_<Nome>`.
- Direção (`docs/biblia.md`, seção 10): golpe em camadas (impacto, pano, osso, voz), com volume e tom pelo peso, sem repetir a mesma variação; trilha com
  percussão tradicional e orquestra, em 5 camadas que tocam juntas (`Nucleo/PDSSom.*`, cartão PC-19).
- Som que se repete usa o aviso `UPDSAvisoDeSom`, que sorteia a versão.
- Baixar do Freesound: só com o Felipe autorizando os itens.
- Formato: WAV 48 kHz importado pela sessão do PC.
- Registro: como na `modelo-3d`, uma linha por grupo de versões, com a gravação e o autor na coluna `origem`.

## gerar-som

- Vozes das cinemáticas: atores ou IA, e quem decide é o Felipe. Sem essa decisão, não gere fala.
- Voz de bicho e grito de luta: gravação real primeiro. Os sons sintéticos do lobo foram recusados e trocados por gravação de cachorro.
- Os scripts ficam em `Tools/`; o resultado do teste de ouvido vai no diário do cartão. Registro: como na `som-livre`, com `gerado_por_ia` = `sim`.

## aprovar-visual

- Direção de arte: `docs/biblia.md`, seção 9. Luz quente de fogo contra o azul da noite, poeira e fumaça, pano pesado e pele suada. Fotografia, não desenho.
- Captura: no PC, pelo `Tools/gravar-pc<cartão>.py` da cena, sempre com a câmera do jogo e ao lado do modelo antigo. Imagens e vídeos feitos por nós
  vão em `docs/img/pc-<cartão>/`.
- Também conta aqui: o inimigo se lê contra o fundo escuro, e não vira vulto preto? O golpe tem peso? Dá para achar cada monge com 4 na tela?
- Sangue e corte de membro: veja com a opção ligada e desligada.
- Desempenho: 1920 x 1080, 8 inimigos e 4 monges, no PC. Anote a média, o valor em 95% dos quadros e o pior; o limite é 16,7 ms.
- Registro de aprovações: o diário do cartão, em `docs/cartoes/`, com a frase do Felipe. Licenças: `docs/licencas.csv`.

## triar-playtest

- **Aqui não se usam Issues.** O problema que o Felipe contar vai para o diário do cartão que cuida daquela parte, em `docs/cartoes/`; se nenhum cuidar,
  cartão novo na `FILA.md`. Onde a rotina diz "Issue", leia "cartão".
- Reproduzir: regra de jogo, num teste em `Tests/Nucleo/`; o resto, no PC, com o `Tools/testar-pc<cartão>-no-play.py`.
- Verificar: `Tools/testar-nucleo.sh` e, se mexeu em C++, `python Tools/conferir-cpp/conferir_cpp.py --todos`. Ramo: `main`.
- O cartão só fecha quando o Felipe vê rodando e aprova.

# PC-01: abrir o projeto

**Objetivo:** o projeto Punhos de Shaolin abre na Unreal 5.8 do PC, compila e tem a pasta de arte pronta.
**O que o Felipe vê:** o editor aberto num mapa vazio, sem erro, e a linha dos testes passando.
**Teto de tempo:** 1 h 30. Passou disso, para e escreve no diário onde travou.

## Regras
- Não mexer no Detonauto nem em nada fora da pasta deste projeto.
- Nenhum asset licenciado vai para o Git (ver `docs/arte-fora-do-git.md`); nunca `git add -f` em `Content/`.
- Nada pago. Nada de instalar engine nova: usar a 5.8 que já está no PC.

## Passos
1. Clonar `Felipebonamigo/PunhosDeShaolin` ao lado do Detonauto, por exemplo em `D:\PunhosDeShaolin`.
2. Rodar os testes do núcleo: `Tools/testar-nucleo.sh` (Git Bash ou WSL). Se não houver g++ ou clang, compilar
   `Tests/Nucleo/testes.cpp` com `Source/PunhosDeShaolin/Nucleo/PDSRegras.cpp` no `cl` do Visual Studio
   (`/std:c++17 /EHs-c- /GR- /W4 /WX`) e rodar a partir da raiz do projeto. Tem que dar `0 falhas`.
3. Gerar os arquivos do Visual Studio pelo `.uproject` e compilar o alvo `PunhosDeShaolinEditor` (Development
   Editor). Qualquer aviso tratado como erro no `Nucleo/` é defeito do núcleo: anotar no diário a mensagem inteira.
4. Abrir o editor. Conferir que os plugins do `.uproject` (PoseSearch, MotionWarping, Chooser, AnimationWarping,
   Metasound, ModelContextProtocol e AllToolsets) carregam. Se algum não existir na 5.8, desligar e anotar.
5. **Repositório de arte** (decisão do Felipe, 08/12/2026; ver `docs/arte-fora-do-git.md`): se ainda não existir,
   criar com o `gh` do PC o repositório **privado** `Felipebonamigo/PunhosDeShaolin-Arte`
   (`gh repo create Felipebonamigo/PunhosDeShaolin-Arte --private`). Clonar dentro do projeto como `Content/`.
   Copiar o `.gitattributes` do Detonauto (só as linhas de LFS e de texto) para a raiz dele, rodar `git lfs install`
   e fazer o primeiro commit só com o `.gitattributes` e um `LEIA-ME.md` de uma linha apontando para este documento.
6. Criar `Content/PunhosDeShaolin/` e o mapa vazio `Content/PunhosDeShaolin/Mapas/L_Teste` com o céu e a luz
   padrão, e definir como mapa inicial do editor e do jogo em `Config/DefaultEngine.ini`.
7. Conferir que o `git status` do repositório de código não lista nada de `Content/`. Commit e push do mapa no
   repositório de arte ("PC-01: mapa de teste").
8. Commit e push de `Config/` no repositório de código (só se mudou) com a mensagem "PC-01: abre o projeto na 5.8".

## Critério de pronto
- Testes do núcleo com 0 falhas no PC.
- Repositório privado `PunhosDeShaolin-Arte` criado, clonado como `Content/`, com o mapa de teste enviado.
- `PunhosDeShaolinEditor` compila sem erro e o editor abre no `L_Teste`.
- Captura de tela do editor aberto em `docs/img/pc-01/editor.png`.

## Diário
(o PC escreve aqui: data, o que fez, o que deu errado, versão do compilador)

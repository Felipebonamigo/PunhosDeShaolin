# Arte fora do Git

Este repositório é **público** (decisão do Felipe, 08/12/2026, para as Actions do GitHub não custarem). As
licenças do MetaHuman, dos Megascans, do Game Animation Sample, da Fab e do Mixamo permitem usar os arquivos no
jogo, mas **proíbem redistribuir os arquivos-fonte**. Um repositório público com eles seria redistribuição. Por
isso o `.gitignore` deixa de fora `Content/`, `Art/`, `Fab/` e `Downloads/`.

## Onde a arte fica

**Decisão do Felipe (08/12/2026): repositório privado só de arte**, `Felipebonamigo/PunhosDeShaolin-Arte`, com Git
LFS. No PC ele é clonado **dentro** deste projeto, como a pasta `Content/`. O repositório de código ignora
`Content/`, então os dois não se misturam: o código continua público, com as Actions grátis, e a arte fica privada,
com histórico e cópia de segurança.

- Quem cria o repositório de arte é o PC, no cartão PC-01, com o login do GitHub que já está lá.
- O repositório de arte tem o seu próprio `.gitattributes`, com `.uasset`, `.umap`, imagens, áudio e vídeo no LFS,
  igual ao do Detonauto.
- **Cota:** os 10 GiB de armazenamento e 10 GiB de download por mês de LFS gratuito são da conta inteira e já são
  usados pelo Detonauto. Migrar só o que o jogo usa, nunca o pacote inteiro; antes de um commit grande, conferir
  o uso. Se a cota apertar, a mesma saída do Detonauto: arquivos grandes para outro serviço.
- Fontes de arte (`.blend`, `.psd`, pacotes baixados) não ficam dentro de `Content/`, porque o Unreal tentaria
  importá-las. Por ora ficam fora de qualquer repositório, anotadas no diário do cartão que as usou. Se crescerem,
  ganham uma pasta própria no repositório de arte, decidida num cartão.

## O que pode entrar aqui

- Código, configuração (`Config/`), tabelas (`Data/`), documentos e scripts.
- Capturas e vídeos curtos de aprovação **feitos por nós** em `docs/img/` (uma captura do jogo é nossa obra).
- Arte **nossa**, criada pelo Felipe ou por nós, desde que não seja derivada de um asset com licença restrita.

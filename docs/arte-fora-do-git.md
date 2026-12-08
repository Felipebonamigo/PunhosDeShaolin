# Arte fora do Git

Este repositório é **público** (decisão do Felipe, 08/12/2026, para as Actions do GitHub não custarem). As
licenças do MetaHuman, dos Megascans, do Game Animation Sample, da Fab e do Mixamo permitem usar os arquivos no
jogo, mas **proíbem redistribuir os arquivos-fonte**. Um repositório público com eles seria redistribuição. Por
isso o `.gitignore` deixa de fora `Content/`, `Art/`, `Fab/` e `Downloads/`.

## Onde a arte fica

**Proposta (aguarda o Felipe):** um segundo repositório, **privado**, só para a arte: `PunhosDeShaolin-Arte`,
com Git LFS, montado dentro deste como `Content/` no PC.

- Vantagens: histórico e cópia de segurança da arte; o código continua público e com as Actions grátis.
- Atenção: a cota gratuita de LFS do GitHub (10 GiB de armazenamento e 10 GiB de download por mês) é da conta
  inteira e já é usada pelo Detonauto. Migrar só o que o jogo usa, nunca o pacote inteiro.
- Alternativa sem GitHub: cópia de segurança da pasta `Content/` num bucket privado do Backblaze B2, que já está
  conectado.

**Até a decisão:** a arte fica só no PC, na pasta do projeto, e cada cartão do PC que criar arte anota no diário o
que criou. O cartão PC-01 cria a pasta; nenhum asset licenciado vai para este repositório.

## O que pode entrar aqui

- Código, configuração (`Config/`), tabelas (`Data/`), documentos e scripts.
- Capturas e vídeos curtos de aprovação **feitos por nós** em `docs/img/` (uma captura do jogo é nossa obra).
- Arte **nossa**, criada pelo Felipe ou por nós, desde que não seja derivada de um asset com licença restrita.

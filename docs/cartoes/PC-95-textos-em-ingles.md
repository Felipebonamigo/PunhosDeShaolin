# PC-95: o jogo inteiro em inglês

**Objetivo:** o jogo abre em inglês quando o sistema não está em português (PC, PS5, Xbox e Switch 2 pedem isso na
certificação) e em português no Brasil. É a parte "inglês" da etapa 6 do `docs/plano-de-producao.md`.
**O que o Felipe vê:** um vídeo de 3 min com `-Idioma=en`: menu, escolha, a primeira fase com falas, dicas, anúncios,
a pausa com a lista de golpes, o resultado e os créditos, tudo em inglês. Depois 30 s com `-Idioma=pt`, igual a hoje.
**Teto de tempo:** 4 h. Passou disso, para e entrega o que tiver com a lista do que faltou.
**Depende de:** PC-48 e PC-81 (as telas prontas).

## O que a nuvem já escreveu (compilar e conferir, não reescrever)
- `Data/en/*.csv`: a tradução de todas as tabelas (falas, dicas, nomes, conquistas, créditos...), conferida pela CI
  com `Tools/gerar-traducao.py --conferir`. O glossário dos nomes está em `docs/glossario-ingles.md`.
- `Public/PDSTabelas.h`: toda tabela é lida por `PDSCarregarTabela`, que no inglês já troca os textos. O idioma vem
  do sistema; `-Idioma=en` ou `-Idioma=pt` na linha de comando passa por cima. O log diz o idioma escolhido.
- `Nucleo/PDSTextosDaTela.h` e `Data/en/Textos.csv`: os textos escritos no C++ (anúncios, menu, estatísticas, modo
  foto, lista de golpes, nomes de botões e teclas). `PDSTextoDaTela` traduz o que a ponte mostra.
- O `Build.cs` põe `Data/en/` no pacote. CSV novo pede tocar o `Build.cs` antes de empacotar.

## Passos
1. Compilar. Abrir com `-Idioma=en` e procurar no log `Idioma dos textos: en`.
2. **Textos dos WBP:** todo texto fixo escrito à mão nos Widget Blueprints (títulos, botões, "Pressione Start"...)
   vai para uma String Table `ST_Interface` (pasta `Content/UI/Textos/`), com a chave em português sem acento
   (`menu.jogar`) e o texto em português. Os textos que vêm do C++ (as funções `Get...` da instância, do diretor e
   do subsistema) já chegam traduzidos: não copiar para a String Table.
3. **Inglês da String Table:** Localization Dashboard, alvo `Game`, cultura nativa `pt-BR`, mais `en`. Juntar só a
   `ST_Interface`, traduzir no próprio painel seguindo `docs/glossario-ingles.md`, compilar os textos. Em Project
   Settings > Packaging, "Localizations to Package" com `pt-BR` e `en`.
4. **Medir o espaço:** o inglês costuma caber, mas os botões do menu, a pausa e a lista de golpes precisam caber
   também no perfil portátil (`-Perfil=portatil`, PC-80). Texto cortado vira linha no diário.
5. Jogar a primeira fase e o treino com `-Idioma=en` e anotar no diário cada texto que ficou em português (o log
   mostra `sem tradução` para o que vem das tabelas e do C++).
6. Gravar o vídeo do "O que o Felipe vê".

## Regras
- Nenhuma tradução por serviço pago. Texto em inglês que precisar mudar, o PC anota no diário e a nuvem troca em
  `Data/en/` (a CI confere).
- Nada de arte oficial de botão de console: os nomes dos botões já vêm do C++ em texto.
- Assets (a String Table) só no repositório de arte, nunca no Git deste repositório.

## Critério de pronto
- O vídeo em `docs/img/pc-95/ingles.mp4`.
- No diário: a lista do que ficou em português ou cortado (ou "nada").

## Diário
(o PC escreve aqui)

---
name: som-livre
description: 'Procura, confere a licença, trata e registra efeito sonoro e música deste jogo, na mesma linha da skill modelo-3d. Use antes de baixar, gravar ou gerar qualquer som, quando o Felipe pedir "põe um som de...", "troca a música" ou "falta áudio", e sempre que um som novo entrar no jogo.'
---
# Som livre: procurar, conferir, registrar

> Rotina comum do estúdio: é igual em todos os jogos e se muda no `estudio-personagem` (`Fabrica/rotinas/`), nunca aqui.
> **Antes de começar, leia a seção `## som-livre` do `.claude/jogo.md`.** Onde ela e este texto falarem da mesma coisa, vale a dela.

O Claude não ouve: quem aprova o som e a mixagem é o Felipe, de fone.

## Onde procurar, nesta ordem

1. O que o jogo já tem.
2. **Sonniss GDC Game Audio Bundle** (https://sonniss.com/gameaudiogdc/): milhares de efeitos gravados por estúdios, livres para jogo comercial, sem crédito obrigatório. A licença **proíbe redistribuir o som solto e treinar IA com ele**: nunca vai para repositório público nem para jogo web servido aberto; o WAV original fica no PC. São muitos GB: só o PC baixa, por partes.
3. **Kenney** (pacotes de áudio CC0, https://kenney.nl/assets/category:Audio): bom para interface, fraco para batalha.
4. **Freesound** filtrado por **CC0** (ou CC BY, com crédito). A qualidade original exige login, que é do Felipe. Item antigo pode ser Sampling+, que não serve.
5. **OpenGameArt**: só CC0 ou CC BY, conferido **item a item**, não pelo pacote. Desconfie de "extraído de", "baseado em", "a partir de" e de upload recente com descrição de uma linha.
6. Música CC BY de autor humano: confira se está no **Content ID** do YouTube; se estiver, quem transmite o jogo leva reivindicação. Prefira faixa sem Content ID.
7. Gerar por IA: skill `gerar-som`.

A nuvem recebe 403 do Freesound, do Kenney e da Sonniss (30/10/2026): a busca e o download ficam para a sessão do PC. Guarde a cópia da página da licença na data, não só o endereço.

Recusa: NC, ND, SA, "uso pessoal", som de outro jogo ou filme, música com letra ou melodia conhecida, BBC Sound Effects (não comercial), som de marca (vinheta, buzina registrada), Suno e Udio. Dúvida, não entra. Nunca imitar voz de pessoa real.

## Tratar antes de entrar

- Corte o silêncio do começo e do fim e confira se não estala no corte; laço sem degrau nas pontas (meça o volume das duas).
- Som que se repete (passo, golpe, voz de bicho) pede quatro ou mais versões, sorteadas.
- Volume, quando o jogo não diz outro alvo: −23 LUFS integrado e pico real ≤ −1 dBTP.
  - Música e ambiente:
    ```bash
    ffmpeg -i entrada.wav -af loudnorm=I=-23:TP=-1:LRA=11 -ar 48000 saida.wav
    ```
  - Efeito curto: pico ≤ −1 dBTP e o RMS da categoria, **nunca `loudnorm`** (o medidor usa blocos de 400 ms).
  - Medir: `ffmpeg -i arquivo -af ebur128=peak=true -f null -`.
- O formato está na seção do jogo.

## Registrar (no mesmo commit)

No registro de licenças do jogo: origem, endereço, autor, licença, crédito, `gerado_por_ia` e data. Som gerado por IA entra marcado e vai para a declaração (skill `declaracao-ia`, onde houver).

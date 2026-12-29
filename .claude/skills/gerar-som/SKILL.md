---
name: gerar-som
description: 'Gera voz, efeito sonoro e música por IA neste jogo, com modelos locais gratuitos de licença comercial, testados antes de entrar: escolhe o modelo por teste de ouvido do Felipe, gera em lote, trata o volume e registra licença e gerado_por_ia. Use quando o Felipe pedir "gera a voz do...", "faz um som de...", "música por IA", "testa os modelos de voz" ou quando faltar áudio e não houver biblioteca livre que sirva.'
---
# Gerar som por IA (voz, efeitos, música)

> Rotina comum do estúdio: é igual em todos os jogos e se muda no `estudio-personagem` (`Fabrica/rotinas/`), nunca aqui.
> **Antes de começar, leia a seção `## gerar-som` do `.claude/jogo.md`.** Onde ela e este texto falarem da mesma coisa, vale a dela.

Esta rotina vem **depois** da `som-livre`: biblioteca livre primeiro para tiro, batida, passo, ambiente e voz de bicho, que costuma soar melhor que IA; IA para o que não existe pronto.

## Regras

- Só modelo cuja licença **dos pesos** (não só do código) permite uso comercial. **Nunca NC, ND nem SA. Família Hunyuan proibida.** Copie a licença dos pesos, com a data e o endereço, para o registro do jogo.
- Nunca clonar voz de pessoa real, nem de ator sem contrato escrito. Voz nova nasce **por descrição de texto**. Pedido de música sem nome de artista, banda, música ou trilha.
- **Voz de IA no idioma do jogador é o conteúdo mais punido** na Steam (pesquisa de 13/11/2026): voz de personagem falando só com decisão do Felipe naquele jogo.
- Todo som de IA que o jogador ouve é marcado `gerado_por_ia` e vai para a declaração da Steam (skill `declaracao-ia`, onde houver). Esconder pode tirar o jogo da loja.
- Aceitar termo de modelo, logar ou pagar (ElevenLabs e afins): **só o Felipe**. Nada pago sem ele aprovar o item e o preço.

## Modelos em 13/11/2026 (confira a página na data antes de usar; licença muda)

| Para quê | Modelo | Licença dos pesos | Notas |
| --- | --- | --- | --- |
| Voz pt-BR | Chatterbox Multilingual V3 + pacote `Chatterbox-Multilingual-pt-br` (04/2026) | MIT | único com sotaque do Brasil declarado além do Kokoro; tem grego; marca-d'água inaudível em toda saída |
| Voz por descrição | VoxCPM2 (04/2026) | Apache-2.0 | ~8 GB; 48 kHz; tem grego; não diz Brasil |
| Voz por descrição | Qwen3-TTS 1.7B VoiceDesign (01/2026) | Apache-2.0 | sem grego; não diz Brasil |
| Voz por descrição | ZONOS3-Mini (09/11/2026) | Apache-2.0 | 43 línguas, tem grego; sem histórico |
| Voz (base de comparação) | Kokoro-82M v1.0 (01/2025) | Apache-2.0 | só 3 vozes pt-BR; fraco em fala curta |
| Voz de reserva | Piper (`OHF-Voice/piper1-gpl`) | código GPL-3.0; licença por voz | só ferramenta fora do jogo, nunca embutido |
| Efeito | Stable Audio 3 Small SFX (05/2026) | comunitária Stability: comercial abaixo de US$ 1 mi/ano, revogável | aceite do Felipe (inclui termos do Gemma) |
| Efeito | MOSS-SoundEffect v2.0 (05/2026) | Apache-2.0 | até 30 s; dados de treino não declarados |
| Música | ACE-Step 1.5 2B (turbo, sft, base; 01/2026) | MIT | menos de 4 GB; o *base* faz camadas por instrumento (não testado) |
| Música | ACE-Step 1.5 XL 4B (04/2026) | MIT | ≥ 12 GB com descarga + INT8: testar depois do 2B |
| Música | Stable Audio 3 Medium (05/2026) | comunitária Stability | até 6 min 20 s |
| Pago (só o Felipe) | ElevenLabs Starter | comercial, US$ 6/mês | um mês, só para efeito difícil; ler os termos antes |

A testar: criar a voz por descrição (VoxCPM2 ou Qwen3) e usar o clipe sintético como referência do Chatterbox pt-BR.

**Proibidos**: OmniVoice (motor padrão do VoiceStudio, pesos CC BY-NC), F5-TTS, XTTS-v2/Coqui, Higgs TTS 3, fishaudio/drama-3, OpenAudio S1, `phonon-40m`, ChatTTS; TangoFlux, Tango 2, MMAudio, AudioX, AudioGen, **HunyuanVideo-Foley**; MusicGen, YuE2, MiniMax-Music3 (obriga o nome do modelo na interface); plano gratuito do ElevenLabs; Suno e Udio.

## Passos (a nuvem escreve, o PC instala e roda)

1. **Teste de ouvido, antes de tudo.** Use `frases_teste.csv` (20 falas em português do Brasil, de calma a grito) e `efeitos_teste.csv` (10 efeitos e 5 músicas) desta pasta. Rode cada candidato nos mesmos textos, com o mesmo nome de arquivo por linha, em `Fontes/audio-teste/<modelo>/` (fora do git). Um modelo por vez na placa de vídeo, com o editor do Unreal fechado.
2. O Felipe ouve **às cegas** (arquivos A/B/C/D por linha) e marca: serve, serve só para falas curtas, não serve. O Claude não ouve: não afirme qualidade. Anote o resultado no documento que a seção do jogo diz.
3. Se nenhum modelo de voz servir, pare e diga. Não troque para serviço pago por conta própria.
4. **Gerar em lote** por script, na pasta de ferramentas do jogo: CSV de entrada (`id`, `texto` ou `pedido`, `modelo`, `semente`), saída WAV 48 kHz, semente fixa e guardada. O CSV vai para o git: é a receita do som.
5. **Tratar** como na `som-livre`. Voz: por LUFS (fala de 1 s ou mais) ou RMS, com o narrador ~4 LU acima da música.
6. **Registrar no mesmo commit**, no registro de licenças do jogo: `gerado_por_ia`, modelo, versão, licença dos pesos, semente e data.
7. O Felipe ouve dentro do jogo, com a mixagem, antes de aprovar. A declaração de IA é atualizada junto.

## Armadilhas

- Emoção forte (grito, choro, riso) é onde a voz de IA mais falha; para rugido e criatura, gravação real ou efeito por IA.
- "Portuguese" no cartão do modelo não garante sotaque do Brasil; a clonagem herda o sotaque da referência; os modelos falam grego **moderno**.
- Licença aberta não é dado limpo: MOSS-SoundEffect, VoxCPM2 e Qwen3-TTS não dizem de onde vêm os dados de treino.
- A marca-d'água do Chatterbox não é problema para quem declara; é para quem esconderia.
- Modelo e licença mudam: anote a versão. Se a licença mudar depois, o som já gerado continua valendo, mas o arquivo da licença daquela data tem que estar no registro.

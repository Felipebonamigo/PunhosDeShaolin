# TRELLIS no PC: de imagem para malha

Fica fora do repositório, em `C:\Users\Felip\source\ferramentas\trellis` (cerca de 10 GB). Os scripts desta pasta são cópias dos que rodam lá.

1. Ambiente: Python 3.11 em `amb`; `torch==2.6.0`, `torchvision==0.21.0` e `xformers==0.0.29.post3` do índice `cu124` do PyTorch; `spconv-cu124`,
   `easydict`, `plyfile`, `scipy`, `tqdm`, `safetensors`, `huggingface_hub`, `trimesh`, `rembg`, `onnxruntime`, `opencv-python-headless`, `einops`.
2. Código: `git clone --recurse-submodules https://github.com/microsoft/TRELLIS` em `TRELLIS`. Pesos de `microsoft/TRELLIS-image-large` em `pesos`.
3. `gerar.py saida semente lado.png frente.png costas.png` gera `saida.ply`, com cor por vértice: perto de 1 minuto e 6,5 GB de placa. Pegar a vez no PC.
4. `pintar.py entrada.ply saida.ply` projeta as fotos na malha (os nomes das fotos do lobo estão no script).
5. `fotos.py`, no Blender, fotografa de cinco ângulos. O caminho das fotos tem de ser absoluto.

## Da malha ao jogo (o caminho do Lobo-Raiz antigo, PC-106)

O lobo do jogo não usa mais este caminho: desde 28/12/2026 o corpo é o do Animal Variety Pack da Fab, trazido pelo `Tools/blender/vestir-lobo.py`.
Os passos ficam escritos para a próxima malha do TRELLIS; o `vestir-lobo.py` deles é o do commit 33746b6.

1. `casca.py malha.ply casca.ply` (Python do `amb`): a malha sai oca, com parede dupla e um furo na barriga; fecha, deixa só a pele de fora e tira as
   lascas finas do traseiro.
2. `Tools/blender/malha-do-lobo.py -- casca.ply pasta 26000` (Blender): reduz, abre a UV e assa o relevo.
3. `textura.py pasta desenhos` (Python do `amb`): projeta os três desenhos em 2048 x 2048, com pares de pontos marcados à mão no script (malha nova
   pede pares novos). Não há desenho visto de cima: o lombo recebe o pelo do flanco.
4. `Tools/blender/vestir-lobo.py` (Blender): pesos nos ossos do `Tools/lobo.py` (conferir com `Tools/conferir-lobo.py`), mechas de pelo, galhos e olhos; grava `Art/LoboRaiz/Traje`.
5. `SO_QUEM=LoboRaiz Tools/blender/cortar-corpo.py` (Blender): a cabeça e as pernas que o golpe arranca.
6. `Tools/montar-pc106.py` (Unreal): refaz só o lobo; os trechos são do `Tools/montar-pc15.py`.

## Da folha ao jogo, para gente (o caminho do Sombra, PC-106)

1. A folha de frente, lado e costas, em tamanho cheio (na conversa do Gemini, menu da imagem, Baixar), recortada em `frente.png`, `lado.png` e `costas.png`
   na pasta de trabalho. O rosto coberto ajuda: é onde a malha por imagem falha.
2. `gerar.py` com três sementes; escolher a mais fiel e sem tira solta.
3. `casca.py malha.ply casca.ply gente` (Python do `amb`).
4. `Tools/blender/vestir-gente.py -- quem=Sombra de=<pasta>` (Blender): prende nos ossos do corpo antigo (cópia em `Art/<quem>-antigo`), troca as mãos pelas
   do MetaHuman, reduz a 28 mil triângulos, abre o mapa e assa o relevo. As juntas de cada pessoa são medidas à mão, em `JUNTAS`. `TAPAR` fecha
   covinhas e farrapos da malha, e `GUARDA` mantém as peças finas do corpo antigo, como as lâminas da Garra.
5. `textura-gente.py Sombra <pasta>` (Python do `amb`): pinta em 2048 x 2048, com a aspereza no alfa. Recusa mapa com partes sobrepostas: foi isso que
   desenhou um braço no lado do tronco. Pessoa nova pede o lugar do braço na foto de lado (`BRACO`) e a cor da pele (`PELE`); `DE_CIMA` enche o alto da
   cabeça e dos ombros, que nenhuma das três fotos mostra.
6. `SO_QUEM=Sombra Tools/blender/cortar-corpo.py` (Blender) e `Tools/montar-pc106-gente.py -Quem=Sombra` (Unreal).

Licenças: TRELLIS (código e pesos) MIT; FlexiCubes e DINOv2 Apache 2.0. **De fora, de propósito:** nvdiffrast, diffoctreerast e o rasterizador da
Inria, que não permitem uso comercial. Por isso a cor sai por vértice, e a textura é assada no Blender.

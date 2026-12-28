# TRELLIS no PC: de imagem para malha

Fica fora do repositório, em `C:\Users\Felip\source\ferramentas\trellis` (cerca de 10 GB). Estes três scripts são cópias dos que rodam lá.

1. Ambiente: Python 3.11 em `amb`; `torch==2.6.0`, `torchvision==0.21.0` e `xformers==0.0.29.post3` do índice `cu124` do PyTorch; `spconv-cu124`,
   `easydict`, `plyfile`, `scipy`, `tqdm`, `safetensors`, `huggingface_hub`, `trimesh`, `rembg`, `onnxruntime`, `opencv-python-headless`, `einops`.
2. Código: `git clone --recurse-submodules https://github.com/microsoft/TRELLIS` em `TRELLIS`. Pesos de `microsoft/TRELLIS-image-large` em `pesos`.
3. `gerar.py saida semente lado.png frente.png costas.png` gera `saida.ply`, com cor por vértice: perto de 1 minuto e 6,5 GB de placa. Pegar a vez no PC.
4. `pintar.py entrada.ply saida.ply` projeta as fotos na malha (os nomes das fotos do lobo estão no script).
5. `fotos.py`, no Blender, fotografa de cinco ângulos.

Licenças: TRELLIS (código e pesos) MIT; FlexiCubes e DINOv2 Apache 2.0. **De fora, de propósito:** nvdiffrast, diffoctreerast e o rasterizador da
Inria, que não permitem uso comercial. Por isso a cor sai por vértice, e a textura é assada no Blender.

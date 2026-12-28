# Gera a malha colorida de um personagem a partir das vistas dele, só com as partes livres do TRELLIS (MIT) e do FlexiCubes
# (Apache 2.0): nada de nvdiffrast, diffoctreerast nem do rasterizador do Inria. Um modelo por vez na placa.
# uso: python gerar.py saida semente vista1.png [vista2.png ...]
import json, os, sys, time, types
AQUI = os.path.dirname(os.path.abspath(__file__))
os.environ.update(TORCH_HOME=os.path.join(AQUI, 'cache'), U2NET_HOME=os.path.join(AQUI, 'cache', 'u2net'),
                  SPCONV_ALGO='native', ATTN_BACKEND='xformers')
sys.path.insert(0, os.path.join(AQUI, 'TRELLIS'))
for nome in ('kaolin', 'kaolin.utils', 'kaolin.utils.testing', 'open3d', 'transformers'):
    sys.modules.setdefault(nome, types.ModuleType(nome))
sys.modules['kaolin.utils.testing'].check_tensor = lambda *a, **k: True
sys.modules['transformers'].CLIPTextModel = sys.modules['transformers'].AutoTokenizer = None
sys.modules['open3d'].geometry = types.SimpleNamespace(TriangleMesh=object)
from unittest.mock import MagicMock
for nome in ('utils3d', 'igraph', 'pyvista', 'pymeshfix', 'xatlas', 'imageio', 'lpips'): sys.modules.setdefault(nome, MagicMock())
import numpy as np, torch
from PIL import Image
from plyfile import PlyData, PlyElement
from trellis.pipelines import TrellisImageTo3DPipeline
from trellis import models
from trellis.pipelines import samplers

saida, semente, vistas = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
t0 = time.time()
def diz(*a): print(f'[{time.time() - t0:5.0f}s, pico {torch.cuda.max_memory_allocated() / 1e9:.1f} GB]', *a, flush=True)

args = json.load(open(os.path.join(AQUI, 'pesos', 'pipeline.json')))['args']
P = TrellisImageTo3DPipeline()
P.models = {}
P._device = torch.device('cuda')
TrellisImageTo3DPipeline.device = property(lambda s: torch.device('cuda'))
for q in ('sparse_structure_sampler', 'slat_sampler'):
    setattr(P, q, getattr(samplers, args[q]['name'])(**args[q]['args']))
    setattr(P, q + '_params', args[q]['params'])
P.slat_normalization = args['slat_normalization']

def usar(*nomes):
    P.models.clear()
    torch.cuda.empty_cache()
    for n in nomes:
        P.models[n] = models.from_pretrained(os.path.join(AQUI, 'pesos', args['models'][n])).eval().cuda()

with torch.no_grad():
    imagens = [P.preprocess_image(Image.open(v)) for v in vistas]
    for i, im in enumerate(imagens): im.save(f'{saida}_vista{i}.png')
    P._init_image_cond_model(args['image_cond_model'])
    P.models['image_cond_model'].cuda()
    cond = P.get_cond(imagens)
    cond['neg_cond'] = cond['neg_cond'][:1]
    diz('imagens lidas')
    torch.manual_seed(semente)
    def amostrar(q, f):
        if len(imagens) == 1: return f()
        with P.inject_sampler_multi_image(q, len(imagens), getattr(P, q + '_params')['steps'], mode='multidiffusion'): return f()
    usar('sparse_structure_flow_model', 'sparse_structure_decoder')
    coords = amostrar('sparse_structure_sampler', lambda: P.sample_sparse_structure(cond))
    diz('forma grossa', tuple(coords.shape))
    usar('slat_flow_model')
    slat = amostrar('slat_sampler', lambda: P.sample_slat(cond, coords))
    diz('detalhe')
    usar('slat_decoder_mesh')
    m = P.decode_slat(slat, ['mesh'])['mesh'][0]
v = m.vertices.float().cpu().numpy(); f = m.faces.cpu().numpy()
c = (m.vertex_attrs[:, :3].float().clamp(0, 1).cpu().numpy() * 255).astype('u1')
V = np.empty(len(v), dtype=[('x', 'f4'), ('y', 'f4'), ('z', 'f4'), ('red', 'u1'), ('green', 'u1'), ('blue', 'u1')])
for k, a in zip(('x', 'y', 'z'), v.T): V[k] = a
for k, a in zip(('red', 'green', 'blue'), c.T): V[k] = a
F = np.empty(len(f), dtype=[('vertex_indices', 'i4', (3,))]); F['vertex_indices'] = f
PlyData([PlyElement.describe(V, 'vertex'), PlyElement.describe(F, 'face')]).write(saida + '.ply')
diz('pronto:', len(v), 'vértices,', len(f), 'triângulos')

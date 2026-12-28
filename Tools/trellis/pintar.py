# Primeira pintura, por vértice: projeta as fotos (lado, frente, costas) na malha. Prova de forma; a versão do jogo assa textura.
import sys, numpy as np, rembg
from PIL import Image
from plyfile import PlyData
from scipy.ndimage import distance_transform_edt as dist, gaussian_filter as borra, map_coordinates
ent, sai = sys.argv[1:3]
p = PlyData.read(ent); V = p['vertex']; X = np.stack([V[k] for k in 'xyz'], 1).astype(float); T = np.stack(p['face']['vertex_indices'])
base = np.stack([V[k] for k in ('red', 'green', 'blue')], 1) / 255.
n = np.cross(X[T[:, 1]] - X[T[:, 0]], X[T[:, 2]] - X[T[:, 0]]); N = np.zeros_like(X)
for i in range(3): np.add.at(N, T[:, i], n)
N /= np.linalg.norm(N, axis=1, keepdims=True) + 1e-9
s = rembg.new_session('u2net'); cor = np.zeros_like(X); peso = np.zeros(len(X))
C = (X.min(0) + X.max(0)) / 2
for nome, u, d in (('lado', X[:, 1], np.abs(N[:, 0])), ('frente', X[:, 0], -N[:, 1]), ('costas', -X[:, 0], N[:, 1])):
    im = np.array(rembg.remove(Image.open(f'lobo/{nome}.png').convert('RGB'), session=s)).astype(float) / 255
    a = im[..., 3] > .6; ys, xs = np.nonzero(a); foto = im[..., :3]
    # fora da silhueta, a cor do pelo mais próximo: a borda não puxa o fundo cinza
    dentro = dist(a) > 6; idx = dist(~dentro, return_distances=False, return_indices=True); foto = foto[idx[0], idx[1]]
    cx = xs.min() + (u - u.min()) / np.ptp(u) * np.ptp(xs); cy = ys.max() - (X[:, 2] - X[:, 2].min()) / np.ptp(X[:, 2]) * np.ptp(ys)
    c = np.stack([map_coordinates(foto[..., k], [cy, cx], order=1, mode='nearest') for k in range(3)], 1)
    falta = map_coordinates(np.minimum(dist(~a), 60.), [cy, cx], order=1, mode='nearest')
    w = np.clip(d, 0, 1) ** 3 * np.exp(-falta / 15)
    cor += c * w[:, None]; peso += w
m = cor / (peso[:, None] + 1e-6); k = np.clip(peso * 4, 0, 1)[:, None]
base = base * (m[peso > .3].mean(0) / base[peso > .3].mean(0))
f = np.clip(m * k + base * (1 - k), 0, 1)
for i, q in enumerate(('red', 'green', 'blue')): V[q] = (f[:, i] * 255).astype('u1')
p.write(sai)

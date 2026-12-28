# PUNHOS DE SHAOLIN — a malha do TRELLIS vem oca, com uma parede por dentro e furinhos que ligam as duas. Guarda só a pele de fora, fechada.
#   python casca.py <malha.ply> <saída.ply> [gente]
# Com `gente` pula os dois consertos que são só do lobo (a barriga e as lascas de trás).
# Tapa o rombo da barriga (o desenho não mostra o bicho por baixo, e a IA não fechou ali), enche o corpo num volume (0,2 % do comprimento por casa), acha o que o ar de fora alcança sem passar por fresta estreita e refaz a pele ali.
import sys

import numpy as np
import trimesh
from plyfile import PlyData
from scipy.interpolate import griddata
from scipy.ndimage import binary_dilation, binary_opening, distance_transform_edt as dist, gaussian_filter, label
from scipy.spatial import cKDTree
from skimage.measure import marching_cubes

CASA, FRESTA, LOBO = 0.002, 0.0036, "gente" not in sys.argv[3:]
p = PlyData.read(sys.argv[1])
V = p["vertex"]
X, C = np.stack([V[k] for k in "xyz"], 1).astype(float), np.stack([V[k] for k in ("red", "green", "blue")], 1)
T = np.stack(p["face"]["vertex_indices"])
a, b, c = X[T[:, 0]], X[T[:, 1]], X[T[:, 2]]
S = np.concatenate([X, (a + b) / 2, (b + c) / 2, (a + c) / 2, (a + b + c) / 3])
canto = X.min(0) - 10 * CASA
grade = np.ones(np.ceil(np.ptp(X, axis=0) / CASA).astype(int) + 21, bool)
grade[tuple(((S - canto) / CASA).round().astype(int).T)] = False
longe = dist(grade) * CASA
# visto por baixo, entre as patas: onde a parede sobe de repente é o rombo; a barriga ali é a emenda reta das beiras
meio, chao = (X.min(0) + X.max(0)) / 2, X[:, 2].min()
altura = np.where(grade.all(2), np.nan, (~grade).argmax(2) * CASA + canto[2] - chao)
xs, ys = (canto[i] + np.arange(grade.shape[i]) * CASA - meio[i] for i in (0, 1))
ali = (np.abs(xs)[:, None] < 0.055) & (np.abs(ys + 0.02)[None] < 0.17)
rombo, beira = ali & (altura > 0.36), ali & (altura > 0.15) & (altura <= 0.30)
if LOBO:
    print("[CASCA] rombo na barriga: %.0f cm2" % (rombo.sum() * CASA ** 2 * 1e4))
if LOBO and rombo.any():
    tapa = griddata(np.argwhere(beira), altura[beira], np.argwhere(rombo), method="linear")
    junto = griddata(np.argwhere(beira), altura[beira], np.argwhere(rombo), method="nearest")
    tapa = np.where(np.isnan(tapa), junto, tapa)
    i, j = np.argwhere(rombo).T
    k = ((tapa + chao - canto[2]) / CASA).round().astype(int)
    for mais in (-1, 0, 1):
        grade[i, j, k + mais] = False
    longe = dist(grade) * CASA
ar, _ = label(longe > FRESTA)
fora = ar == ar[0, 0, 0]
# sobra furo que não se vê: o que tem parede nos seis lados é de dentro, mesmo que o ar chegue lá
lados = np.zeros(grade.shape, np.uint8)
for e in range(3):
    lados += np.logical_or.accumulate(~grade, axis=e)
    lados += np.flip(np.logical_or.accumulate(np.flip(~grade, e), axis=e), e)
dentro, _ = label(binary_opening((lados == 6) & fora, iterations=2))
maior = np.bincount(dentro.ravel())[1:].argmax() + 1 if dentro.any() else -1
fora &= ~binary_dilation(dentro == maior, iterations=6, mask=lados >= 5)
# as lascas do traseiro, da coxa e do jarrete: ali não há galho nem orelha, e o que é mais fino que uma bola de 1,3 % do comprimento sai
if LOBO:
    corpo = ~fora
    bola = 0.013
    miolo = dist(corpo) * CASA > bola
    aberto = dist(~miolo) * CASA <= bola
    _, yy, zz = np.ogrid[tuple(slice(0, s) for s in grade.shape)]
    atras = (yy * CASA + canto[1] - meio[1] > 0.20) & (zz * CASA + canto[2] - chao > 0.09)
    print("[CASCA] lascas de trás: %.1f cm3 fora" % ((corpo & ~aberto & atras).sum() * CASA ** 3 * 1e6))
    fora |= corpo & ~aberto & atras
campo = gaussian_filter(dist(~fora) * CASA - dist(fora) * CASA, 0.7) - FRESTA + 0.4 * CASA
v, f, _, _ = marching_cubes(campo, 0.0)
m = trimesh.Trimesh(v * CASA + canto, f, process=True)
m = max(m.split(only_watertight=False), key=lambda x: len(x.vertices))
if m.volume < 0:
    m.invert()
# a pele volta para cima da malha original, que tem o detalhe
casa = tuple(((S - canto) / CASA).round().astype(int).T)
S = S[(dist(~fora) * CASA)[casa] < FRESTA + 1.6 * CASA]            # só a parede de fora: a de dentro puxaria a pele para o fundo
d, q = cKDTree(S).query(m.vertices)
perto = d < 0.004
v = m.vertices.view(np.ndarray).copy()
v[perto] += (S[q[perto]] - v[perto]) * 0.6
print("[CASCA] %d%% da pele voltou para cima da original" % (perto.mean() * 100))
m.vertices = v
trimesh.smoothing.filter_taubin(m, lamb=0.5, nu=0.53, iterations=20)
_, q = cKDTree(X).query(m.vertices)
m.visual.vertex_colors = np.column_stack([C[q], np.full(len(q), 255)]).astype("u1")
m.export(sys.argv[2])
print("[CASCA] %d triângulos (eram %d), fechada: %s, genus %d, volume %.4f" % (len(m.faces), len(T), m.is_watertight, (2 - m.euler_number) // 2, m.volume))

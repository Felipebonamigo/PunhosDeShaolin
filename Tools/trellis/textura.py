# PUNHOS DE SHAOLIN — pinta a textura do lobo com os desenhos (lado, frente, costas), texel a texel (PC-106, passo 2 de 3; roda no Python do TRELLIS).
#   python textura.py <pasta do malha-do-lobo.py> <pasta com lado.png, frente.png e costas.png>
# Escreve <pasta>/cor.png e <pasta>/relevo_final.png (o relevo da malha cheia mais o fio do pelo, tirado do desenho).
# O desenho e a malha não têm a mesma pose exata: PARES diz que ponto do desenho cai em que ponto da malha, e o resto se estica entre eles.
import sys

import numpy as np
from PIL import Image
from scipy.interpolate import RBFInterpolator
from scipy.ndimage import distance_transform_edt as dist, gaussian_filter as borra, map_coordinates
from scipy.spatial import cKDTree

pasta, fotos = sys.argv[1:3]
LADO = 2048
m = np.load(pasta + "/malha.npz")
v, tri, uv, n, V, C = (m[k].astype(float) if k != "tri" else m[k] for k in ("v", "tri", "uv", "n", "V", "C"))

# desenho (pixel) -> malha (pixel de uma foto de 1400x800, 1,04 m de largura, centrada no comprimento e a 0,27 m do chão)
DE_LADO = [((68, 332), (33, 215)), ((110, 295), (75, 203)), ((130, 262), (113, 180)), ((158, 215), (125, 125)), ((272, 137), (192, 42)), ((245, 205), (207, 112)), ((312, 250), (262, 170)),
           ((188, 272), (138, 172)), ((200, 352), (150, 242)), ((112, 385), (78, 272)), ((125, 410), (90, 300)), ((195, 395), (170, 283)), ((290, 520), (272, 385)), ((428, 610), (424, 480)),
           ((512, 610), (500, 470)), ((425, 830), (410, 690)), ((475, 820), (478, 690)), ((375, 893), (328, 758)), ((462, 895), (415, 758)), ((530, 600), (520, 470)), ((640, 570), (700, 455)),
           ((700, 520), (838, 430)), ((770, 630), (890, 525)), ((848, 735), (990, 600)), ((853, 800), (995, 670)), ((906, 722), (1077, 605)), ((898, 800), (1040, 700)), ((818, 872), (915, 757)),
           ((893, 876), (1005, 760)), ((882, 660), (1022, 490)), ((860, 385), (1110, 260)), ((800, 335), (1030, 210)), ((957, 705), (1365, 640)), ((895, 690), (1290, 645)), ((870, 600), (1085, 455)),
           ((905, 510), (1200, 390)), ((600, 300), (640, 170)), ((700, 305), (860, 185)), ((430, 215), (450, 130)), ((320, 190), (290, 78)), ((470, 290), (575, 235)), ((470, 430), (450, 330))]
# e de uma foto de 1000x1000, 0,60 m de largura
DE_FRENTE = [((514, 325), (499, 275)), ((462, 240), (455, 215)), ((563, 240), (548, 215)), ((408, 78), (393, 55)), ((625, 78), (610, 53)), ((462, 350), (455, 310)), ((566, 350), (548, 310)),
             ((515, 408), (502, 372)), ((352, 970), (340, 945)), ((445, 970), (442, 945)), ((580, 970), (560, 945)), ((675, 970), (660, 945)), ((355, 500), (345, 500)), ((672, 500), (655, 500)),
             ((455, 625), (447, 590)), ((570, 625), (560, 590)), ((514, 120), (502, 98)), ((380, 760), (378, 740)), ((645, 760), (625, 740))]
CX, CY, CHAO = (V[:, 0].min() + V[:, 0].max()) / 2, (V[:, 1].min() + V[:, 1].max()) / 2, V[:, 2].min()


def da_foto(nome):
    """O desenho sem o fundo cinza: fora do bicho vale a cor do pelo mais próximo, para a borda não puxar o fundo."""
    im = np.array(Image.open("%s/%s.png" % (fotos, nome)).convert("RGB")).astype(float) / 255
    claro, cinza = im.min(2), np.ptp(im, axis=2)
    fundo = (claro > 0.60) & (cinza < 0.05)
    dentro = dist(borra((~fundo).astype(float), 1.5) > 0.6) > 5
    i = dist(~dentro, return_distances=False, return_indices=True)
    return im[i[0], i[1]], dist(~dentro)


def lugar(pares, x, y):
    de, para = np.array([p[0] for p in pares], float), np.array([p[1] for p in pares], float)
    return RBFInterpolator(para, de, kernel="thin_plate_spline", smoothing=4.0, neighbors=None)(np.stack([x, y], 1)).T


# 1. que ponto do corpo cada texel mostra
onde, normal, tem = np.zeros((LADO, LADO, 3)), np.zeros((LADO, LADO, 3)), np.zeros((LADO, LADO), bool)
for t, u in zip(tri, uv):
    q = np.column_stack([u[:, 0] * LADO - 0.5, (1 - u[:, 1]) * LADO - 0.5])
    a, b = np.floor(q.min(0)).astype(int).clip(0), (np.ceil(q.max(0)).astype(int) + 1).clip(max=LADO)
    gx, gy = np.meshgrid(np.arange(a[0], b[0]), np.arange(a[1], b[1]))
    d = (q[1, 1] - q[2, 1]) * (q[0, 0] - q[2, 0]) + (q[2, 0] - q[1, 0]) * (q[0, 1] - q[2, 1])
    if abs(d) < 1e-9 or not gx.size:
        continue
    w0 = ((q[1, 1] - q[2, 1]) * (gx - q[2, 0]) + (q[2, 0] - q[1, 0]) * (gy - q[2, 1])) / d
    w1 = ((q[2, 1] - q[0, 1]) * (gx - q[2, 0]) + (q[0, 0] - q[2, 0]) * (gy - q[2, 1])) / d
    w = np.stack([w0, w1, 1 - w0 - w1], -1)
    ok = (w > -0.02).all(-1)
    onde[gy[ok], gx[ok]], normal[gy[ok], gx[ok]], tem[gy[ok], gx[ok]] = w[ok] @ v[t], w[ok] @ n[t], True
P, N = onde[tem], normal[tem]
N /= np.linalg.norm(N, axis=1, keepdims=True) + 1e-9
print("[TEXTURA] %d%% do mapa usado" % (tem.mean() * 100))

# 2. a cor: cada desenho pesa onde a pele olha para ele
perto, quem = cKDTree(V).query(P, k=3)
base = (C[quem] / (perto[..., None] + 1e-4)).sum(1) / (1 / (perto + 1e-4)).sum(1)[:, None]
cor, peso = np.zeros_like(P), np.zeros(len(P))
frente, tras = P[:, 1] - CY < -0.13, P[:, 1] - CY > 0.24
for nome in ("lado", "frente", "costas"):
    foto, falta = da_foto(nome)
    alto = 400 - (P[:, 2] - CHAO - 0.27) * 1400 / 1.04
    if nome == "lado":
        x, y = lugar(DE_LADO, 700 + (P[:, 1] - CY) * 1400 / 1.04, alto)
        w = np.abs(N[:, 0]) ** 1.5 + 0.10
    elif nome == "frente":
        x, y = lugar(DE_FRENTE, 500 + (P[:, 0] - CX) * 1000 / 0.6, 500 - (P[:, 2] - CHAO - 0.27) * 1000 / 0.6)
        w = np.clip(-N[:, 1], 0, 1) ** 2 * 1.6 * frente
        # o rosto inteiro é o do desenho de frente, que tem os dois olhos
        w += 1.2 * np.exp(-((P[:, 1] - CY + 0.42) / 0.05) ** 2) * (np.abs(P[:, 0] - CX) < 0.05) * (P[:, 2] - CHAO > 0.40) * np.clip(-N[:, 1] + 0.4, 0, 1)
    else:
        x, y = 525 - (P[:, 0] - CX) * 185 / 0.105, 970 - (P[:, 2] - CHAO) * (970 - 95) / (V[:, 2].max() - CHAO)
        w = np.clip(N[:, 1], 0, 1) ** 2 * 1.3 * tras
    w = w * np.exp(-map_coordinates(falta, [y, x], order=1, mode="nearest") / 12) + 1e-9
    cor += np.stack([map_coordinates(foto[..., k], [y, x], order=1, mode="nearest") for k in range(3)], 1) * w[:, None]
    peso += w
cor /= peso[:, None]
base *= cor[peso > 0.4].mean(0) / base[peso > 0.4].mean(0)
k = np.clip(peso * 5, 0, 1)[:, None]
# os galhos são finos e o desenho não cai certo neles: vale a cor da malha, sem o cinza do fundo
galho = ((np.abs(P[:, 0] - CX) > 0.082) & (P[:, 2] - CHAO > 0.38))[:, None]
seco = np.array([0.30, 0.22, 0.15]) * (0.6 + 0.8 * np.clip(base.mean(1), 0.2, 0.6))[:, None]
k, base = np.where(galho, 0, k), np.where(galho, seco, base)
cor = cor * k + base * (1 - k)
# o cinza do fundo que vazou entre os galhos e o lombo vira pelo; no rosto o claro é dente e focinho
vazou = np.clip((cor.min(1) - 0.36) / 0.10, 0, 1) * (np.ptp(cor, axis=1) < 0.12) * (P[:, 1] - CY > -0.33)
cor += (np.median(cor, axis=0) * (0.8 + 0.4 * np.random.default_rng(3).random(len(P)))[:, None] - cor) * vazou[:, None]


def cheio(a, largura=16):
    """A cor passa da beira de cada ilha, para os níveis menores da textura não puxarem o vazio."""
    i = dist(~tem, return_distances=False, return_indices=True)
    return a[i[0], i[1]]


mapa = np.zeros((LADO, LADO, 3))
mapa[tem] = np.clip(cor, 0, 1) ** 2.2
mapa = cheio(mapa)
# a luz grande do desenho sai em parte: quem ilumina é o jogo
claro = mapa @ [0.2126, 0.7152, 0.0722]
i_ = tem.astype(float)
grande = borra(claro * i_, 60) / borra(i_, 60).clip(1e-3)
mapa *= (np.median(claro[tem]) / grande.clip(0.01))[..., None].clip(0.5, 2.0) ** 0.45
fio = claro ** 0.45
fio = borra(fio, 0.8) - borra(fio, 6)
Image.fromarray((np.clip(mapa, 0, 1) ** (1 / 2.2) * 255).round().astype("u1")).save(pasta + "/cor.png")

# 3. o fio do pelo entra no relevo: claro é alto
r = np.array(Image.open(pasta + "/relevo.png").convert("RGB")).astype(float) / 127.5 - 1
r[~tem] = (0, 0, 1)
r[..., 0] -= np.gradient(fio, axis=1) * 9 * tem
r[..., 1] += np.gradient(fio, axis=0) * 9 * tem
r = cheio(r / np.linalg.norm(r, axis=2, keepdims=True).clip(1e-6))
Image.fromarray(((r + 1) * 127.5).clip(0, 255).round().astype("u1")).save(pasta + "/relevo_final.png")
print("[TEXTURA] pronta")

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

# desenho (pixel) -> malha (pixel de uma foto de 1400x1000, 1,04 m de largura, centrada no comprimento e a 0,34 m do chão)
DE_LADO = [((128, 490), (28, 300)), ((205, 425), (125, 235)), ((310, 520), (195, 315)), ((200, 600), (85, 385)), ((300, 575), (205, 365)), ((292, 408), (195, 212)), ((265, 300), (180, 145)),
           ((415, 212), (237, 42)), ((370, 300), (228, 110)), ((490, 350), (320, 130)), ((600, 330), (470, 118)), ((780, 430), (690, 240)), ((950, 450), (850, 262)), ((1130, 480), (1000, 265)),
           ((1210, 530), (1140, 292)), ((1270, 600), (1220, 360)), ((1310, 760), (1290, 500)), ((1378, 1030), (1345, 785)), ((1255, 930), (1215, 680)), ((380, 680), (290, 500)), ((440, 770), (345, 550)),
           ((632, 900), (438, 640)), ((755, 885), (552, 610)), ((638, 1060), (435, 780)), ((722, 1060), (518, 780)), ((625, 1180), (425, 860)), ((712, 1170), (512, 858)), ((555, 1285), (340, 945)),
           ((685, 1285), (460, 945)), ((820, 875), (620, 612)), ((900, 840), (760, 590)), ((490, 740), (420, 465)), ((650, 500), (590, 290)), ((700, 750), (600, 470)), ((1060, 760), (925, 565)),
           ((1110, 920), (1000, 670)), ((1200, 1010), (1080, 740)), ((1305, 1030), (1192, 745)), ((1240, 1100), (1113, 800)), ((1300, 1120), (1182, 820)), ((1182, 1250), (1025, 940)),
           ((1290, 1250), (1135, 945)), ((1200, 1200), (1045, 900)), ((1250, 900), (1160, 600)), ((400, 500), (300, 310))]
# e de uma foto de 1000x1000, 0,75 m de largura, também a 0,34 m do chão
DE_FRENTE = [((620, 212), (370, 45)), ((885, 212), (632, 45)), ((602, 350), (362, 180)), ((903, 350), (640, 180)), ((700, 290), (450, 98)), ((805, 290), (550, 98)), ((691, 410), (443, 213)),
             ((813, 410), (558, 213)), ((750, 515), (500, 303)), ((752, 600), (502, 385)), ((690, 520), (448, 308)), ((812, 520), (553, 308)), ((750, 270), (500, 102)), ((750, 750), (500, 500)),
             ((750, 880), (500, 590)), ((600, 1000), (350, 740)), ((668, 1000), (433, 740)), ((835, 1000), (572, 740)), ((905, 1000), (650, 740)), ((557, 1285), (315, 945)), ((675, 1285), (445, 940)),
             ((828, 1285), (560, 940)), ((945, 1285), (690, 945)), ((562, 750), (338, 550)), ((940, 750), (668, 550)), ((590, 450), (355, 260)), ((915, 450), (645, 260))]
DE_COSTAS = [((630, 235), (370, 45)), ((870, 235), (632, 45)), ((750, 285), (500, 103)), ((615, 360), (362, 180)), ((885, 360), (640, 180)), ((560, 600), (322, 370)), ((945, 600), (678, 370)),
             ((558, 800), (336, 560)), ((940, 800), (664, 560)), ((750, 600), (500, 330)), ((690, 900), (432, 650)), ((815, 900), (568, 650)), ((748, 1070), (500, 785)), ((580, 1000), (342, 680)),
             ((925, 1000), (658, 680)), ((620, 1080), (372, 745)), ((885, 1080), (628, 745)), ((528, 1285), (308, 945)), ((632, 1285), (392, 945)), ((868, 1285), (606, 945)), ((972, 1285), (690, 945))]
MEIO, LARGA, ESTREITA = 0.34, 1400 / 1.04, 1000 / 0.75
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
alto = P[:, 2] - CHAO - MEIO
for nome in ("lado", "dorso", "frente", "costas"):
    foto, falta = da_foto("lado" if nome == "dorso" else nome)
    if nome == "lado":
        x, y = lugar(DE_LADO, 700 + (P[:, 1] - CY) * LARGA, 500 - alto * LARGA)
        w = np.abs(N[:, 0]) ** 1.5 + 0.10
    elif nome == "dorso":
        # não há desenho visto de cima: o lombo recebe o pelo do flanco, desdobrado a partir da linha das costas
        x, y = lugar(DE_LADO, 700 + (P[:, 1] - CY) * LARGA, 500 - alto * LARGA + 25 + np.abs(P[:, 0] - CX) * LARGA)
        w = np.clip(N[:, 2], 0, 1) ** 2 * 1.2 * (P[:, 1] - CY > -0.33) * (P[:, 2] - CHAO > 0.30)
    elif nome == "frente":
        x, y = lugar(DE_FRENTE, 500 + (P[:, 0] - CX) * ESTREITA, 500 - alto * ESTREITA)
        w = np.clip(-N[:, 1], 0, 1) ** 2 * 1.6 * frente
        # o rosto inteiro é o do desenho de frente, que tem os dois olhos
        w += 1.2 * np.exp(-((P[:, 1] - CY + 0.40) / 0.06) ** 2) * (np.abs(P[:, 0] - CX) < 0.075) * (P[:, 2] - CHAO > 0.47) * np.clip(-N[:, 1] + 0.4, 0, 1)
    else:
        x, y = lugar(DE_COSTAS, 500 - (P[:, 0] - CX) * ESTREITA, 500 - alto * ESTREITA)
        w = np.clip(N[:, 1], 0, 1) ** 2 * 1.3 * tras
    w = w * np.exp(-map_coordinates(falta, [y, x], order=1, mode="nearest") / 12) + 1e-9
    cor += np.stack([map_coordinates(foto[..., k], [y, x], order=1, mode="nearest") for k in range(3)], 1) * w[:, None]
    peso += w
cor /= peso[:, None]
base *= cor[peso > 0.4].mean(0) / base[peso > 0.4].mean(0)
k = np.clip(peso * 5, 0, 1)[:, None]
# os galhos são finos e o desenho não cai certo neles: vale a cor da malha, sem o cinza do fundo
galho = ((np.abs(P[:, 0] - CX) > 0.132) & (P[:, 2] - CHAO > 0.38))[:, None]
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

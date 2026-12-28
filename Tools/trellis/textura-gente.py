# PUNHOS DE SHAOLIN — pinta a textura de uma pessoa com as três fotos do desenho, texel a texel (PC-106; roda no Python do TRELLIS).
#   python textura-gente.py <quem> <pasta do vestir-gente.py, com frente.png, lado.png e costas.png>
# Escreve Art/<quem>/Traje/T_<quem>_Cor.png (no alfa, a aspereza) e T_<quem>_Relevo.png (o da malha cheia mais o fio do pano, tirado da foto).
# A foto de lado serve aos dois lados. Onde nenhuma foto alcança vale a cor do TRELLIS, no tom do que há em volta.
import os
import sys

import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt as dist, gaussian_filter as borra, label, map_coordinates, maximum_filter
from scipy.spatial import cKDTree

quem, pasta = sys.argv[1:3]
RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SAIDA, LADO, CASA = "%s/Art/%s/Traje/T_%s_" % (RAIZ, quem, quem), 2048, 0.004
os.environ["U2NET_HOME"] = "C:/Users/Felip/source/ferramentas/trellis/cache/u2net"
import rembg

# O braço na foto de lado: altura, meio e meia largura, em pixels. Ele não tem a mesma dobra que o da malha
BRACO = np.array({"Sombra": [(330, 122, 66), (400, 120, 72), (500, 115, 52), (560, 128, 50), (620, 158, 50), (680, 188, 50), (740, 210, 47), (800, 222, 44), (850, 228, 44)]}[quem], float).T
sessao = rembg.new_session("u2net")
m = np.load(pasta + "/malha.npz")
v, tri, uv, n, V, C, limites = (m[k] for k in ("v", "tri", "uv", "n", "V", "C", "limites"))

# 1. que ponto do corpo cada texel mostra
extra = np.column_stack([m["mao"], m["dedo"], m["braco"]]).astype(float)
vezes = np.zeros((LADO, LADO), np.uint8)
P, N, X, tem = np.zeros((LADO, LADO, 3)), np.zeros((LADO, LADO, 3)), np.zeros((LADO, LADO, 3)), np.zeros((LADO, LADO), bool)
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
    aqui = gy[ok], gx[ok]
    vezes[gy[(w > 0.03).all(-1)], gx[(w > 0.03).all(-1)]] += 1
    P[aqui], N[aqui], X[aqui], tem[aqui] = w[ok] @ v[t], w[ok] @ n[t], w[ok] @ extra[t], True
P, N, mao, dedo, braco = P[tem], N[tem], X[tem][:, 0] > 0.5, X[tem][:, 1], X[tem][:, 2]
N /= np.linalg.norm(N, axis=1, keepdims=True) + 1e-9
dobro = (vezes > 1).sum() / tem.sum() * 100
print("[PINTURA] %d%% do mapa usado, %.2f%% com dois pedaços no mesmo lugar" % (tem.mean() * 100, dobro))
if dobro > 0.5:
    raise SystemExit("dois pedaços do corpo caem no mesmo lugar do mapa: teriam a mesma pintura")

do_braco = extra[cKDTree(v).query(V, workers=-1)[1], 2] > 0.5

# 2. a cor: cada foto pesa onde a pele olha para ela e nada tapa
cor, peso = np.zeros_like(P), np.zeros(len(P))
for nome, direita, olha, forca in (("frente", (1, 0, 0), (0, -1, 0), 1.0), ("costas", (-1, 0, 0), (0, 1, 0), 1.0), ("lado", (0, -1, 0), (-1, 0, 0), 0.8), ("lado", (0, -1, 0), (1, 0, 0), 0.8)):
    im = Image.open("%s/%s.png" % (pasta, nome)).convert("RGB")
    l, _ = label(np.array(rembg.remove(im, session=sessao, only_mask=True)) > 128)
    dentro = l == np.bincount(l.ravel())[1:].argmax() + 1
    ys, xs = np.nonzero(dentro)
    miolo = dist(dentro) > 4
    i = dist(~miolo, return_distances=False, return_indices=True)
    foto = np.array(im).astype(float)[i[0], i[1]] / 255
    direita, olha = np.array(direita, float), np.array(olha, float)
    beiras = np.sort(limites @ direita)

    def na_foto(p):
        return xs.min() + (p @ direita - beiras[0]) / np.ptp(beiras) * np.ptp(xs), ys.max() - p[:, 2] / limites[1, 2] * np.ptp(ys)

    def casa(p):
        return ((p @ direita - beiras[0]) / CASA + 5).astype(int).clip(0), (p[:, 2] / CASA + 5).astype(int).clip(0)
    fundo = np.full((520, 520), -9.0)
    np.maximum.at(fundo, casa(V), V @ olha)
    fundo = maximum_filter(fundo, 3)
    x, y = na_foto(P)
    if nome == "lado":                          # o braço anda até o da foto, e o que ele tapa lá não se pinta com ele
        bx, by = na_foto(V[do_braco])
        faixa = np.arange(BRACO[0, 0], BRACO[0, -1], 10)
        meio = [np.mean(np.percentile(bx[np.abs(by - f) < 8], (3, 97))) if (np.abs(by - f) < 8).any() else np.nan for f in faixa]
        serve = ~np.isnan(meio)
        x = np.where(braco > 0.4, x + np.interp(y, BRACO[0], BRACO[1]) - np.interp(y, faixa[serve], np.array(meio)[serve]), x)
        tapado = (np.abs(x - np.interp(y, BRACO[0], BRACO[1])) < np.interp(y, BRACO[0], BRACO[2]) + 8) & (y > BRACO[0, 0]) & (y < BRACO[0, -1])
    achado = np.stack([map_coordinates(foto[..., k], [y, x], order=1, mode="nearest") for k in range(3)], 1)
    w = np.clip(N @ olha - 0.15, 0, 1) ** 2 * (P @ olha > fundo[casa(P)] - 0.022) * forca
    vermelho = (achado[:, 0] > 1.55 * achado[:, 1]) & (achado[:, 0] > 0.2)
    if nome == "lado":
        w *= np.where(braco > 0.4, ~vermelho, ~tapado)
    cor += achado * w[:, None]
    peso += w
    print("[PINTURA] %s: foto %.2f de largo por 1 de alto, malha %.2f" % (nome, np.ptp(xs) / np.ptp(ys), np.ptp(beiras) / limites[1, 2]))
cor /= peso[:, None].clip(1e-9)
perto, qual = cKDTree(V).query(P, k=3, workers=-1)
base = (C[qual] / (perto[..., None] + 1e-4)).sum(1) / (1 / (perto + 1e-4)).sum(1)[:, None]
sabe, sorte = np.flatnonzero((peso > 0.25) & ~mao), np.random.default_rng(5)
sabe = sorte.choice(sabe, min(len(sabe), 200000), replace=False)
falta = np.flatnonzero(peso < 0.06)
_, qual = cKDTree(P[sabe]).query(P[falta], k=48, workers=-1)
tom = cor[sabe][qual].mean(1) / base[sabe][qual].mean(1).clip(0.02)
base[falta] *= np.clip(tom, 0.4, 1.6)
k = np.clip(peso / 0.06, 0, 1)[:, None]
cor = cor * k + base * (1 - k)

# o lado do tronco, que o braço tapa na foto e o TRELLIS pintou de braço: copia o pano da frente e o das costas, na mesma altura
do_tronco = np.flatnonzero((peso < 0.25) & (braco < 0.4) & (np.abs(P[:, 0]) > 0.09) & (P[:, 2] > 0.70) & (P[:, 2] < 1.36))
la = np.flatnonzero((peso > 0.25) & (braco < 0.2) & ~mao)
arvore, copia = cKDTree(P[la]), np.zeros((2, len(do_tronco), 3))
for i, giro in enumerate((-0.75, 0.75)):                # radianos em volta do corpo, para a frente e para trás
    a = giro * np.sign(P[do_tronco, 0])
    c, s = np.cos(a), np.sin(a)
    x, y = P[do_tronco, 0], P[do_tronco, 1]
    copia[i] = cor[la][arvore.query(np.column_stack([c * x - s * y, s * x + c * y, P[do_tronco, 2]]), k=3, workers=-1)[1]].mean(1)
f = np.clip((P[do_tronco, 1] + 0.02) / 0.03 + 0.5, 0, 1)[:, None]      # a emenda das duas fica onde fica a costura do colete
nova, k = copia[0] * (1 - f) + copia[1] * f, np.clip((peso[do_tronco] - 0.06) / 0.19, 0, 1)[:, None]
cor[do_tronco] = cor[do_tronco] * k + nova * (1 - k)

# 3. as mãos: a pele nos dedos, a tira enrolada na palma, com as cores da foto
da_tira = np.median(cor[(braco > 0.8) & ~mao & (P[:, 2] < 1.04) & (peso > 0.3)], 0)
da_pele = np.array([0.56, 0.41, 0.33])
grao = lambda f: sum(np.sin(P @ d * f * (1 + j * 0.6) + j) for j, d in enumerate(sorte.normal(size=(7, 3)))) / 7
for punho in m["punhos"]:
    minha = mao & (P[:, 0] * punho[0] > 0)
    t = (P[minha] - punho[:3]) @ punho[3:] + 0.18 * (P[minha, 1] - punho[1]) + 0.0012 * grao(160)[minha]
    volta = (t / 0.017) % 1
    tira = da_tira * (0.62 + 0.62 * volta ** 0.6)[:, None] * np.where(volta < 0.10, 0.45, 1)[:, None]
    pele = da_pele * (1 + 0.16 * grao(90) + 0.08 * grao(420))[minha][:, None]
    nua = np.clip((dedo[minha] - 0.45) / 0.10, 0, 1)[:, None]
    cor[minha] = pele * nua + tira * (1 - nua)


def cheio(a):
    """A cor passa da beira de cada ilha, para os níveis menores da textura não puxarem o vazio."""
    i = dist(~tem, return_distances=False, return_indices=True)
    return a[i[0], i[1]]


mapa = np.zeros((LADO, LADO, 3))
mapa[tem] = np.clip(cor, 0, 1)
# o couro brilha um pouco mais que o pano, e a pele também
couro = np.clip((cor[:, 0] - cor[:, 2]) / cor.max(1).clip(0.05) - 0.18, 0, 0.3) / 0.3 * (cor[:, 0] < 1.55 * cor[:, 1])
aspero = np.zeros((LADO, LADO))
aspero[tem] = np.where(mao & (dedo > 0.5), 0.58, 0.90 - 0.28 * couro)
mapa, aspero = cheio(mapa), cheio(aspero)
Image.fromarray((np.dstack([mapa, aspero]) * 255).round().astype("u1")).save(SAIDA + "Cor.png")

# 4. o fio do pano entra no relevo: claro é alto
fio = mapa.mean(2)
fio = borra(fio, 0.8) - borra(fio, 5)
r = np.array(Image.open(pasta + "/relevo.png").convert("RGB")).astype(float) / 127.5 - 1
r[~tem] = (0, 0, 1)
# onde não há foto a cor é copiada ponto a ponto, e o fio dela seria um chuvisco que faísca com a luz
certo = np.zeros((LADO, LADO))
certo[tem] = np.where(mao, 1, np.clip((peso - 0.10) / 0.20, 0, 1))
certo = borra(certo, 3) * tem
r[..., 0] -= (np.gradient(fio, axis=1) * 6).clip(-0.35, 0.35) * certo
r[..., 1] += (np.gradient(fio, axis=0) * 6).clip(-0.35, 0.35) * certo
liso = np.dstack([borra(r[..., k], 2.0) for k in range(3)])
r = r * certo[..., None] + liso * (1 - certo[..., None])
r = cheio(r / np.linalg.norm(r, axis=2, keepdims=True).clip(1e-6))
Image.fromarray(((r + 1) * 127.5).clip(0, 255).round().astype("u1")).save(SAIDA + "Relevo.png")
print("[PINTURA] pronta; sem foto: %d%%" % ((peso < 0.06).mean() * 100))

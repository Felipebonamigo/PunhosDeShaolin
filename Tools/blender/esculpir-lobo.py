# PUNHOS DE SHAOLIN — esculpe o Lobo-Raiz (PC-15): o corpo, o pelo, as raízes que o tomaram e o musgo, tudo por contas, sem asset de ninguém.
#   blender -b --factory-startup -t 5 -P Tools/blender/esculpir-lobo.py -- [so=corpo] [pasta=<fotos>] [ver=Parado@0,Correr@0.2,...]
# Os ossos e os movimentos são os do Tools/lobo.py. Escreve em Art/LoboRaiz/Traje (fora do Git) o SK_LoboRaiz.bin e a ficha dele, no formato do
# vestir.py; quem lê na Unreal é o Tools/montar-pc15.py. As cores não têm desenho: o mapa (UV) de cada ponto traz dois números, u = o tom daquela
# mecha e v = da raiz (0) à ponta (1), e o material faz a cor com eles.
import json
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from alfaiate import *

sys.path.insert(0, os.path.join(RAIZ, "Tools"))
import lobo
from mathutils import noise

PEDIDO = dict(x.split("=", 1) for x in (sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []))
PASTA = RAIZ + "/Art/LoboRaiz/Traje/"
O = bpy.data.objects
for o in list(O):
    O.remove(o)
NOMES = [n for n in lobo.PAIS if n != "root"]
# no Blender a frente é -Y e a medida é o metro; as contas daqui ficam em cm, com a frente em +Y, e viram na hora de fazer a malha
VIRA = np.array([1, -1, 1]) / 100.0
sorte = np.random.default_rng(3)
J = {n: np.array(p, float) for n, p in lobo.JUNTAS.items()}
FIM = {n: J[lobo.DEPOIS[n]] if n in lobo.DEPOIS else np.array(lobo.PONTA[n], float) for n in NOMES}


def fazer(nome, v, f, liso=True):
    return para_fora(nova(nome, np.asarray(v) * VIRA, f, liso=liso))


def cano(nome, meios, larguras, alturas, voltas=20, lado=(1, 0, 0), partes=5):
    """Um corpo roliço ao longo dos pontos, com largura e altura em cada um, alisado entre eles."""
    meios, u = np.asarray(meios, float), np.arange(len(meios))
    fino = np.linspace(0, len(meios) - 1, (len(meios) - 1) * partes + 1)
    m = np.stack([np.interp(fino, u, meios[:, k]) for k in range(3)], 1)
    a, b = np.interp(fino, u, larguras), np.interp(fino, u, alturas)
    m, a, b = suave(m, 3), suave(a[:, None], 3)[:, 0], suave(b[:, None], 3)[:, 0]
    t = unidade(np.gradient(m, axis=0))
    l = unidade(np.asarray(lado, float) - t * (t @ np.asarray(lado, float))[:, None])
    c = np.cross(t, l)
    # as pontas arredondam
    m = np.concatenate([[m[0] - t[0] * b[0] * 0.55], [m[0] - t[0] * b[0] * 0.35], m, [m[-1] + t[-1] * b[-1] * 0.35], [m[-1] + t[-1] * b[-1] * 0.55]])
    a, b = (np.concatenate([[x[0] * 0.06, x[0] * 0.75], x, [x[-1] * 0.75, x[-1] * 0.06]]) for x in (a, b))
    l, c = (np.concatenate([x[:1], x[:1], x, x[-1:], x[-1:]]) for x in (l, c))
    ang = np.linspace(0, 2 * np.pi, voltas, endpoint=False)
    p = m[:, None] + np.cos(ang)[None, :, None] * (l * a[:, None])[:, None] + np.sin(ang)[None, :, None] * (c * b[:, None])[:, None]
    return fazer(nome, p.reshape(-1, 3), aneis(p))


# ── 1. O corpo ────────────────────────────────────────────────────────────────────────────────────────────
MANDIBULA = 21.0          # graus: a boca fica entreaberta, rosnando (atalho: ela não fecha na mordida; o Manny não tem osso para isso)


def corpo():
    p = [cano("tronco", [(0, -8, 71), (0, 4, 72), (0, 18, 70), (0, 32, 67.5), (0, 46, 66), (0, 58, 68), (0, 68, 73)], [8, 11.5, 9.5, 11.5, 14, 13.5, 9.5], [10, 12.5, 12, 15, 19, 19, 14]),
         cano("cernelha", [(0, 40, 80), (0, 54, 84), (0, 66, 87)], [6, 8, 7], [6, 9, 9]),
         cano("pescoco", [(0, 58, 78), (0, 70, 86), (0, 80, 94), (0, 90, 103)], [11, 10.5, 9.0, 7.5], [16, 14, 11.5, 9]),
         cano("cranio", [(0, 87, 105), (0, 93, 107), (0, 100, 105.5), (0, 105, 103)], [7.0, 8.8, 7.8, 5.6], [6.6, 7.6, 6.2, 4.6]),
         cano("focinho", [(0, 100, 102.6), (0, 106, 101.6), (0, 112, 100.7), (0, 117, 100.2)], [5.8, 4.7, 4.0, 3.4], [4.7, 3.9, 3.3, 2.9])]
    a = math.radians(MANDIBULA)
    dobradica = np.array([0, 97.0, 100.0])
    queixo = np.array([dobradica + np.array([0, math.cos(a) * d - math.sin(a) * h, -math.sin(a) * d + math.cos(a) * h - 1.5]) for d, h in ((0, -1), (6, -1.2), (12, -1.0), (17, -0.4))])
    p.append(cano("queixo", queixo, [4.8, 3.9, 3.1, 2.3], [2.8, 2.1, 1.7, 1.3]))
    p.append(cano("cauda", [(0, -8, 74), (0, -18, 68), (0, -27, 56), (0, -33, 42), (0, -36, 30)], [3.2, 3.4, 4.0, 3.6, 1.6], [3.2, 3.4, 4.0, 3.6, 1.6]))
    for s in (1, -1):
        x = lambda pts: [(q[0] * s, q[1], q[2]) for q in pts]
        p += [cano("ombro", x([(5, 58, 88), (8, 66, 78), (10, 74, 67), (10.5, 68, 57), (10, 62, 48)]), [4.5, 6.0, 6.2, 5.0, 3.5], [8, 10, 9, 7.0, 4.4]),
              cano("braco", x([(10, 62, 49), (10, 63.5, 40), (10, 65.3, 28), (10, 66, 21)]), [3.8, 3.3, 2.4, 2.4], [4.8, 3.9, 2.8, 2.7]),
              cano("canela", x([(10, 66, 21), (10, 68, 12), (10, 70, 5)]), [2.4, 2.2, 2.7], [2.6, 2.2, 2.6]),
              cano("coxa", x([(7, -2, 73), (9, 2, 64), (10.5, 8, 55), (11, 11, 48)]), [6.0, 7.4, 5.8, 4.2], [11, 12.5, 9, 5.6]),
              cano("perna", x([(11, 11, 48), (10.8, 2, 41), (10.3, -8, 33), (10, -15, 27)]), [4.0, 3.6, 2.5, 2.1], [6.0, 5.0, 3.2, 2.7]),
              cano("jarrete", x([(10, -15.5, 27), (10, -12, 15), (10, -8, 5)]), [2.1, 1.9, 2.5], [2.8, 2.1, 2.5]),
              cano("orelha", x([(4.6, 92, 111), (5.6, 91, 116), (6.4, 90, 121)]), [2.8, 2.2, 0.5], [1.3, 0.9, 0.4], lado=(1, 0.5, 0)),
              cano("sobrolho", x([(1.6, 104.5, 106.6), (4.6, 102.0, 108.6), (7.2, 97, 108.2)]), [1.5, 1.8, 1.4], [1.1, 1.4, 1.1])]
        for y, z in ((70, 4), (-7, 4)):         # quatro dedos em cada pata
            for k, (dx, dy) in enumerate(((-3.0, 4.6), (-1.05, 7.2), (1.05, 7.2), (3.0, 4.6))):
                p.append(cano("dedo", [(10 * s + dx * 0.5, y, z), (10 * s + dx, y + dy * 0.6, 2.9), (10 * s + dx * 1.05, y + dy, 1.7)], [1.9, 1.55, 1.1], [2.2, 1.7, 1.2], 10))
    for o in O:
        o.select_set(o in p)
    bpy.context.view_layer.objects.active = p[0]
    bpy.ops.object.join()
    c = bpy.context.object
    c.name = "Corpo"
    refazer(c, 0.0085, 1)
    alisar(c, 5)
    menos = c.modifiers.new("menos", "DECIMATE")        # quase tudo fica debaixo do pelo
    menos.ratio = 0.17
    assar(c)
    return c


# ── 2. Os pesos ───────────────────────────────────────────────────────────────────────────────────────────
GROSSO = {"pelvis": 13, "spine": 14, "neck_01": 13, "neck_02": 11, "head": 9, "clavicle": 9, "upperarm": 7, "lowerarm": 4.5, "hand": 4, "thigh": 9, "calf": 5.5, "foot": 4, "ball": 4}


def pesos(p):
    """De cada ponto (cm), quanto ele é de cada osso: conta a distância ao osso, na grossura que o corpo tem ali."""
    longe = np.full((len(p), len(NOMES)), 1e3)
    for j, n in enumerate(NOMES):
        a, b = J[n], FIM[n]
        u = np.clip(((p - a) @ (b - a)) / ((b - a) @ (b - a)), 0, 1)
        g = GROSSO.get(n) or GROSSO.get(n[:-2]) or GROSSO[n.split("_")[0]]
        longe[:, j] = np.linalg.norm(p - a - u[:, None] * (b - a), axis=1) / g
        if n.endswith(("_l", "_r")):
            longe[p[:, 0] * (1 if n.endswith("_l") else -1) < 0.8, j] = 1e3
    # a cabeça é dura, com a boca e as orelhas; a cauda é da bacia
    q = np.exp(-(longe - longe.min(1, keepdims=True)) * 5.5) * (longe < longe.min(1, keepdims=True) + 1.2)
    q[p[:, 1] < -13] *= np.array([n in ("pelvis",) or n.startswith(("calf", "foot", "ball", "thigh")) for n in NOMES])
    na_cauda = (p[:, 1] < -13) & (np.abs(p[:, 0]) < 6.0)
    q[na_cauda] = np.eye(len(NOMES))[NOMES.index("pelvis")]
    dura = np.clip((p[:, 1] - 90) / 6, 0, 1)[:, None] * (p[:, 2] > 84)[:, None]
    return q / q.sum(1, keepdims=True).clip(1e-9) * (1 - dura) + np.eye(len(NOMES))[NOMES.index("head")] * dura


# ── 3. Pelo, musgo e raízes ───────────────────────────────────────────────────────────────────────────────
def ruido(p, escala, muda=0.0):
    return np.array([noise.noise(Vector((q * escala + muda).tolist())) for q in p])


def pontos_na_pele(c, quantos):
    """Pontos ao acaso na pele, por área, com a normal, em cm."""
    v, tri, n = pontos(c) / VIRA, triangulos(c), normais(c) * [1, -1, 1]
    a, b, d = v[tri[:, 0]], v[tri[:, 1]], v[tri[:, 2]]
    area = np.linalg.norm(np.cross(b - a, d - a), axis=1)
    t = sorte.choice(len(tri), quantos, p=area / area.sum())
    r = sorte.random((quantos, 2))
    r[r.sum(1) > 1] = 1 - r[r.sum(1) > 1]
    w = np.column_stack([1 - r.sum(1), r])
    return np.einsum("ij,ijk->ik", w, v[tri[t]]), unidade(np.einsum("ij,ijk->ik", w, n[tri[t]]))


def deita(p, n):
    """Para onde o pelo corre em cada ponto: para trás no corpo, para baixo nas pernas, para trás e para fora na cabeça."""
    para = np.tile(np.array([0, -1.0, -0.35]), (len(p), 1))
    pernas = (p[:, 2] < 56) & (np.abs(p[:, 0]) > 4)
    para[pernas] = [0, -0.35, -1]
    para[(p[:, 1] < -10) & (np.abs(p[:, 0]) < 7)] = [0, -0.45, -1]
    peito = (p[:, 1] > 66) & (p[:, 2] < 92) & (np.abs(p[:, 0]) < 12)
    para[peito] = [0, -0.4, -1]
    return unidade(para - n * np.sum(para * n, 1, keepdims=True))


def comprimento(p):
    c = np.full(len(p), 6.0)
    c = np.where((p[:, 1] > 48) & (p[:, 1] < 90) & (p[:, 2] > 62), 9.5, c)          # a juba
    c = np.where(p[:, 2] < 52, 3.4, c)
    c = np.where(p[:, 2] < 28, 2.4, c)
    c = np.where((p[:, 1] < -10) & (np.abs(p[:, 0]) < 7) & (p[:, 2] > 22), 11.0, c)     # a cauda
    c = np.where(p[:, 1] > 91, 3.2, c)
    c = np.where(p[:, 1] > 102, 1.5, c)
    c = np.where((p[:, 2] > 113) & (p[:, 1] > 86), 1.4, c)          # as orelhas
    return c


def mechas(nome, p, n, para, longo, largo, ergue, tom):
    """Uma lâmina curva e pontuda por mecha: cinco pontos, três triângulos."""
    lado = unidade(np.cross(n, para))
    v, f, uv, dono = [], [], [], []
    for k in range(len(p)):
        a, b, e = p[k] - n[k] * 0.35, para[k], ergue[k]
        meio = a + (b * math.cos(e) + n[k] * math.sin(e)) * longo[k] * 0.5
        ponta = meio + (b * math.cos(e * 0.25) + n[k] * math.sin(e * 0.25)) * longo[k] * 0.5
        i = len(v)
        v += [a - lado[k] * largo[k] / 2, a + lado[k] * largo[k] / 2, meio + lado[k] * largo[k] * 0.42, meio - lado[k] * largo[k] * 0.42, ponta]
        f += [(i, i + 1, i + 2, i + 3), (i + 3, i + 2, i + 4)]
        uv += [(tom[k], 0), (tom[k], 0), (tom[k], 0.55), (tom[k], 0.55), (tom[k], 1)]
        dono += [k] * 5
    o = nova(nome, np.array(v) * VIRA, f)
    # a luz corre pelo pelo como se fosse a pele: a normal de cada mecha é a do corpo embaixo dela, um pouco virada para a ponta
    o["normais"] = json.dumps(np.round(unidade(n + para * 0.25)[dono], 4).tolist())
    return o, np.array(uv), p[dono]


def raiz(nome, meios, grosso, tom, voltas=7):
    """Uma raiz pelos pontos dados, nodosa, que afina até a ponta."""
    m = suave(np.asarray(meios, float), 2)
    u = np.linspace(0, 1, len(m))
    r = grosso * (1 - 0.82 * u ** 1.4) * (1 + 0.42 * ruido(m, 0.20, 7.0) + 0.28 * ruido(m, 0.55, 3.0))
    t = unidade(np.gradient(m, axis=0))
    l = unidade(np.cross(t, [0.31, 0.2, 0.93]))
    c = np.cross(t, l)
    ang = np.linspace(0, 2 * np.pi, voltas, endpoint=False)
    p = m[:, None] + (np.cos(ang)[None, :, None] * l[:, None] + np.sin(ang)[None, :, None] * c[:, None]) * (r[:, None] * (1 + 0.18 * np.cos(2 * ang + 9 * u[:, None])))[:, :, None]
    p = np.concatenate([m[:1, None].repeat(voltas, 1), p, m[-1:, None].repeat(voltas, 1)])
    o = fazer(nome, p.reshape(-1, 3), aneis(p))
    v = np.concatenate([[0], u, [1]])
    return o, np.column_stack([np.full(len(v) * voltas, tom), v.repeat(voltas)]), p.reshape(-1, 3)


def por_cima(arv, de, para, folga):
    """O ponto da pele que se vê do eixo do corpo para fora, com folga."""
    a, b = Vector((np.asarray(de) * VIRA).tolist()), Vector((np.asarray(para) * [1, -1, 1]).tolist())
    onde, normal, _, _ = arv.ray_cast(a, b)
    if onde is None:
        return None, None
    while True:             # sai de dentro das dobras: vale a última pele que o raio acha, a menos de 30 cm
        outra = arv.ray_cast(onde + b * 0.001, b)
        if outra[0] is None or (outra[0] - a).length > 0.30:
            break
        onde, normal = outra[0], outra[1]
    n = np.array(normal) * [1, -1, 1]
    n = n if n @ np.asarray(para) > 0 else -n
    return np.array(onde) / VIRA + n * folga, n


def raizes(arv):
    feitas = []
    eixo = np.array([J["pelvis"] + [0, -8, -4], J["spine_01"] - [0, 0, 6], J["spine_03"] - [0, 0, 8], J["spine_05"] - [0, 0, 8], J["neck_01"], J["neck_02"], J["head"] + [0, -2, -2]])
    #    de e até onde no eixo (0 a 1), ângulo de saída e quanto gira (graus; 0 = em cima), grossura
    for k, (de, ate, sai, anda, g) in enumerate(((0.62, 0.02, 10, 330, 2.7), (0.70, 0.12, -40, -300, 2.2), (0.55, 0.97, 25, 250, 2.3), (0.60, 0.90, -70, -210, 1.9),
                                                 (0.40, 0.05, 80, 160, 1.4), (0.66, 0.30, 140, 260, 1.3), (0.50, 0.84, 170, 220, 1.2))):
        pts = []
        for u in np.linspace(0, 1, 60):
            s = (de + (ate - de) * u) * (len(eixo) - 1)
            i = min(int(s), len(eixo) - 2)
            a = math.radians(sai + anda * u + 14 * math.sin(u * 11 + k))
            q, _ = por_cima(arv, eixo[i] + (eixo[i + 1] - eixo[i]) * (s - i), (math.sin(a), 0, math.cos(a)), g * 0.6 + 1.6 * min(1.0, 4 * u))
            if q is not None and abs(q[0]) < 22:
                pts.append(q)
        feitas.append(raiz("Raiz_%d" % k, passos(suave(np.array(pts), 3), 1.6), g, sorte.random()))
    # as que descem pelas patas, em espiral
    for k, (ossos_, g) in enumerate(((("clavicle_l", "upperarm_l", "lowerarm_l", "hand_l"), 1.25), (("clavicle_r", "upperarm_r", "lowerarm_r"), 1.1), (("thigh_r", "calf_r", "foot_r"), 1.25),
                                     (("thigh_l", "calf_l"), 1.0))):
        linha, pts = passos(np.array([J[n] for n in ossos_] + [FIM[ossos_[-1]]]), 1.0), []
        for i in range(1, len(linha) - 3):
            t = unidade(linha[min(i + 3, len(linha) - 1)] - linha[max(i - 3, 0)])
            l = unidade(np.cross(t, [1, 0, 0]))
            a = 0.24 * i + k
            fora = math.cos(a) * l + math.sin(a) * np.cross(t, l)
            fora = unidade(fora + np.array([0.5 if ossos_[0].endswith("l") else -0.5, 0, 0]) * (i < 26))      # em cima, pelo lado de fora
            q, _ = por_cima(arv, linha[i], fora, g * 0.4)
            if q is not None and np.linalg.norm(q - linha[i]) < 16:
                pts.append(q)
        feitas.append(raiz("Raiz_pata%d" % k, passos(suave(np.array(pts), 3), 1.3), g, sorte.random(), 6))
    # as que romperam das costas e quebraram: curtas, para trás, em leque
    for k in range(19):
        s, a = sorte.uniform(0.12, 0.74) * (len(eixo) - 1), math.radians(sorte.uniform(-42, 42))
        i = min(int(s), len(eixo) - 2)
        q, n = por_cima(arv, eixo[i] + (eixo[i + 1] - eixo[i]) * (s - i), (math.sin(a), 0, math.cos(a)), -1.0)
        longa, torto = sorte.uniform(8, 17) * (1.15 if s > 2.4 else 0.75), sorte.uniform(-0.5, 0.5, 2)
        u = np.linspace(0, 1, 14)[:, None]
        meios = q + n * longa * (u - 0.25 * u ** 2) + np.array([torto[0], -0.9, torto[1] * 0.4]) * longa * 0.75 * u ** 1.8 + np.array([0.9, 0.4, 0.5]) * np.sin(u * 13 + k) * 1.5 * u
        feitas.append(raiz("Raiz_solta%d" % k, meios, sorte.uniform(1.3, 2.5), sorte.random(), 6))
        for h in range(k % 3):          # os galhos
            m = meios[5 + 3 * h] + (n * 0.7 + np.array([sorte.choice((-1, 1)) * 0.7, -0.3, 0])) * longa * 0.42 * np.linspace(0, 1, 7)[:, None]
            feitas.append(raiz("Raiz_galho%d_%d" % (k, h), m, 1.0, sorte.random(), 5))
    return feitas


def dentes_e_olhos(arv):
    feitas, a = [], math.radians(MANDIBULA)

    def cone(nome, onde, para, alto, grosso, tom):
        v, f = [], []
        l = unidade(np.cross(para, [0.1, 1, 0.2]))
        c = np.cross(para, l)
        for k in range(6):
            b = 2 * math.pi * k / 6
            v.append(onde + (l * math.cos(b) + c * math.sin(b)) * grosso)
        v.append(onde + np.asarray(para) * alto + np.array([0, -0.18 * alto, 0]))
        f = [(k, (k + 1) % 6, 6) for k in range(6)] + [tuple(range(5, -1, -1))]
        return fazer(nome, v, f, liso=False), np.array([(tom, 0)] * 6 + [(tom, 1)]), np.array(v)
    dobradica = np.array([0, 97.0, 100.0])
    for s in (1, -1):
        for k, (y, x, alto) in enumerate(((117.2, 1.1, 1.2), (115.6, 2.4, 3.6), (112.6, 3.1, 1.2), (110.0, 3.4, 1.6), (107.2, 3.8, 2.0), (104.6, 4.2, 1.5))):
            feitas.append(cone("Dente", np.array([x * s, y, np.interp(y, [104, 117], [98.9, 98.2])]), np.array([0, 0, -1.0]), alto, 0.42 + alto * 0.12, 0.3))
        for k, (d, x, alto) in enumerate(((17.6, 1.0, 1.0), (16.2, 2.0, 3.0), (13.2, 2.6, 1.1), (10.6, 3.0, 1.5), (8.0, 3.4, 1.5))):
            onde = dobradica + np.array([x * s, math.cos(a) * d, -math.sin(a) * d - 0.8])
            feitas.append(cone("Dente", onde, np.array([0, math.sin(a), math.cos(a)]), alto, 0.36 + alto * 0.12, 0.3))
        for y0, z0 in ((79.5, 1.6), (2.4, 1.6)):        # as garras
            for dx, dy in ((-3.1, -2.6), (-1.1, 0), (1.1, 0), (3.1, -2.6)):
                feitas.append(cone("Garra", np.array([10 * s + dx, y0 - 1.8 + dy, z0]), unidade(np.array([0, 1.0, -0.42])), 2.5, 0.55, 0.0))
        e, f = esfera(np.zeros(3), 1.0, 2)
        v = np.array(e) * [1.75, 1.0, 0.85]
        t = math.radians(-24 * s)
        v = np.column_stack([v[:, 0] * math.cos(t) - v[:, 2] * math.sin(t), v[:, 1], v[:, 0] * math.sin(t) + v[:, 2] * math.cos(t)]) + np.array(arv.ray_cast(Vector((np.array([4.4 * s, 130, 104.9]) * VIRA).tolist()), Vector((0, 1, 0)))[0]) / VIRA - [0, 0.25, 0]
        feitas.append((fazer("Brilho", v, f), np.zeros((len(v), 2)), v))
    e, f = esfera(np.zeros(3), 1.0, 2)
    v = np.array(e) * [2.3, 1.5, 1.7] + [0, 119.2, 101.7]
    feitas.append((fazer("Focinho", v, f), np.zeros((len(v), 2)), v))
    return feitas


# ── 4. Juntar, fotografar e escrever ──────────────────────────────────────────────────────────────────────
MATERIAIS = {"Pele": ((0.022, 0.018, 0.014), (0.045, 0.037, 0.028), 0.85), "Pelo": ((0.012, 0.010, 0.008), (0.185, 0.150, 0.105), 0.72), "Raiz": ((0.050, 0.028, 0.014), (0.170, 0.105, 0.055), 0.86),
             "Musgo": ((0.018, 0.034, 0.008), (0.110, 0.175, 0.036), 0.95), "Osso": ((0.30, 0.24, 0.15), (0.56, 0.49, 0.36), 0.42), "Escuro": ((0.010, 0.009, 0.009), (0.016, 0.014, 0.014), 0.35),
             "Brilho": ((0.10, 1.0, 0.16), (0.10, 1.0, 0.16), 1.0)}
DE_QUE = {"Corpo": "Pele", "Pelo": "Pelo", "Raiz": "Raiz", "Musgo": "Musgo", "Dente": "Osso", "Garra": "Escuro", "Focinho": "Escuro", "Brilho": "Brilho"}


def tudo():
    c = corpo()
    v = pontos(c) / VIRA
    feitas = [(c, np.column_stack([0.5 + 0.5 * ruido(v, 0.07), np.clip((v[:, 2] - 40) / 60, 0, 1)]), v)]
    print("[LOBO] corpo: %d triângulos, %.0f x %.0f x %.0f cm" % (len(triangulos(c)), *(v.max(0) - v.min(0))), flush=True)
    if PEDIDO.get("so") != "corpo":
        arv = BVHTree.FromPolygons(pontos(c).tolist(), triangulos(c).tolist())
        p, n = pontos_na_pele(c, 17000)
        fica = ~((p[:, 1] > 97) & (p[:, 2] < 101.5) & (np.abs(p[:, 0]) < 3.4)) & (p[:, 2] > 5)      # nem dentro da boca nem debaixo da pata
        p, n = p[fica], n[fica]
        longo = comprimento(p) * sorte.uniform(0.7, 1.25, len(p))
        escuro = np.clip((p[:, 2] - 58) / 30, 0, 1)         # o lombo é mais escuro que a barriga
        tom = np.clip(0.62 - 0.42 * escuro + 0.30 * ruido(p, 0.05, 20.0) - 0.45 * (p[:, 2] < 45) + sorte.uniform(-0.18, 0.18, len(p)), 0, 1)
        feitas.append(mechas("Pelo", p, n, unidade(deita(p, n) + sorte.normal(0, 0.13, p.shape) + 0.35 * np.column_stack([ruido(p, 0.16, m) for m in (3.0, 11.0, 27.0)])), longo, np.clip(longo * 0.15, 0.55, 1.35), sorte.uniform(0.14, 0.50, len(p)), tom))
        feitas += raizes(arv)
        p, n = pontos_na_pele(c, 17000)
        musgo = (ruido(p, 0.085, 50.0) + 0.55 * np.clip(n[:, 2], -0.4, 1) + 0.004 * (p[:, 2] - 70) > 0.46) & (p[:, 1] < 96)
        p, n = p[musgo] + n[musgo] * 1.6, n[musgo]
        cai = np.tile([0.0, -0.4, -1.0], (len(p), 1)) + sorte.normal(0, 0.6, p.shape)
        feitas.append(mechas("Musgo", p, n, unidade(cai - n * np.sum(cai * n, 1, keepdims=True)), sorte.uniform(1.2, 3.4, len(p)), sorte.uniform(0.5, 1.0, len(p)), sorte.uniform(0.5, 1.1, len(p)),
                             sorte.random(len(p))))
        feitas += dentes_e_olhos(arv)
        # o que nasce do corpo anda com a pele que tem embaixo
    v, tri = pontos(c), triangulos(c)
    Q = espalhar(pesos(v / VIRA), lados(c), 6)
    prontas = []
    for o, uv, base in feitas:
        q = Q if o is c else mais_perto(np.asarray(base) * VIRA, v, tri, Q)
        if tipo(o) in ("Dente", "Focinho", "Brilho"):
            q = np.tile(np.eye(len(NOMES))[NOMES.index("head")], (len(uv), 1))
        prontas.append((o, uv, poucos(q)))
    return prontas


def tipo(o):
    return o.name.split("_")[0].split(".")[0]


def escrever(prontas):
    ficha, arquivo = [], open(PASTA + "SK_LoboRaiz.bin", "wb")
    for nome in MATERIAIS:
        P_, N_, U_, Q_, T_, soma_ = [], [], [], [], [], 0
        for o, uv, q in prontas:
            if DE_QUE[tipo(o)] != nome:
                continue
            v, n, tri = pontos(o) / VIRA, normais(o) * [1, -1, 1], triangulos(o)
            if "normais" in o:
                n = np.array(json.loads(o["normais"]))
            P_.append(v)
            N_.append(n)
            U_.append(uv)
            Q_.append(q)
            T_.append(tri + soma_)
            soma_ += len(v)
        v, n, uv, q, tri = (np.concatenate(x) for x in (P_, N_, U_, Q_, T_))
        a, b, c = v[tri[:, 0]], v[tri[:, 1]], v[tri[:, 2]]
        de_frente = (np.sum(np.cross(c - a, b - a) * n[tri].sum(1), 1) > 0).mean()
        if nome not in ("Pelo", "Musgo") and de_frente < 0.95:
            raise SystemExit("%s: só %.0f%% das faces olham para o lado da normal" % (nome, de_frente * 100))
        quais = np.argsort(-q, 1)[:, :8]
        for x, forma in ((v, "<f4"), (n, "<f4"), (uv, "<f4"), (quais, "u1"), (np.take_along_axis(q, quais, 1), "<f4"), (tri, "<i4")):
            arquivo.write(np.ascontiguousarray(x, forma).tobytes())
        ficha.append({"nome": nome, "pontos": len(v), "triangulos": len(tri)})
    arquivo.close()
    homem = corpo_de_prova("m_med_unw").esqueleto
    R = lobo.descanso(homem)
    json.dump({"ossos": NOMES, "metros": 1.0, "ossos_por_ponto": 8, "partes": ficha, "corpo": "lobo",
               "esqueleto": {n: {"pai": lobo.PAIS[n], "p": list(lobo.JUNTAS[n]), "r": list(R[n])} for n in lobo.PAIS}}, open(PASTA + "SK_LoboRaiz.json", "w", encoding="utf-8"), indent=1)
    print("[LOBO] SK_LoboRaiz: %s" % ", ".join("%s %d" % (x["nome"], x["triangulos"]) for x in ficha), "=", sum(x["triangulos"] for x in ficha), flush=True)


def fotografar(prontas):
    for o, uv, _ in prontas:
        nome = DE_QUE[tipo(o)]
        m = bpy.data.materials.get(nome)
        if not m:
            raiz_, ponta, aspero = MATERIAIS[nome]
            m = bpy.data.materials.new(nome)
            n = No(m)
            u, w = n.novo("SeparateXYZ", Vector=n.novo("TexCoord").outputs["UV"]).outputs[:2]
            mix = n.nt.nodes.new("ShaderNodeMix")
            mix.data_type = "RGBA"
            for i, x in ((0, n.vezes(w, n.mais(n.vezes(u, 0.75), 0.25))), (6, (*raiz_, 1)), (7, (*ponta, 1))):
                n.por(mix.inputs[i], x)
            p = n.novo("BsdfPrincipled", Base_Color=mix.outputs[2], Roughness=aspero)
            if nome == "Brilho":
                n.por(p.inputs["Emission Color"], (*raiz_, 1))
                n.por(p.inputs["Emission Strength"], 6.0)
            n.novo("OutputMaterial", Surface=p.outputs[0])
        o.data.materials.clear()
        o.data.materials.append(m)
        mapa = o.data.uv_layers.new(name="UV") if not o.data.uv_layers else o.data.uv_layers[0]
        de_quem = np.empty(len(o.data.loops), np.int32)
        o.data.loops.foreach_get("vertex_index", de_quem)
        mapa.data.foreach_set("uv", uv[de_quem].astype(np.float32).ravel())
    estudio(int(PEDIDO.get("amostras", 20)))
    base = [(o, pontos(o) / VIRA, q) for o, _, q in prontas]
    pasta = PEDIDO.get("pasta", PASTA)
    os.makedirs(pasta, exist_ok=True)
    for pedido in PEDIDO.get("ver", "Parado@0").split(","):
        nome, resto = pedido.split("@")
        t, lado = (resto.split(":") + ["perfil"])[:2]
        L, D = lobo.armar(lobo.quadro(nome, float(t)))
        for o, v, q in base:
            novo = np.zeros_like(v)
            for j, osso in enumerate(NOMES):
                w = q[:, j]
                quem = w > 0
                if quem.any():
                    M = np.array(Quaternion((D[osso][3], *D[osso][:3])).to_matrix())
                    novo[quem] += w[quem, None] * ((v[quem] - J[osso]) @ M.T + np.array(L[osso]))
            por_pontos(o, novo * VIRA)
        cena = bpy.context.scene
        cena.camera.data.lens = 60
        cena.render.resolution_x, cena.render.resolution_y = (900, 640) if lado != "cara" else (800, 640)
        onde, alvo = {"perfil": ((3.6, -0.55, 0.95), (0, -0.42, 0.58)), "quina": ((2.3, -3.1, 1.25), (0, -0.42, 0.60)), "costas": ((-2.2, 2.6, 1.9), (0, -0.42, 0.60)),
                      "cara": ((0.75, -2.35, 1.15), (0, -0.98, 0.95)), "jogo": ((4.6, -0.9, 1.9), (0, -0.42, 0.55))}[lado]
        cena.camera.location = onde
        cena.camera.rotation_euler = (Vector(alvo) - Vector(onde)).to_track_quat("-Z", "Y").to_euler()
        cena.render.filepath = os.path.join(pasta, "%s_%s_%s.png" % (nome, t, lado))
        bpy.ops.render.render(write_still=True)
        print("[LOBO] foto %s" % pedido, flush=True)


from mathutils import Quaternion
prontas = tudo()
if PEDIDO.get("so") != "corpo":
    escrever(prontas)
fotografar(prontas)

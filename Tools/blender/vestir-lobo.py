# PUNHOS DE SHAOLIN — veste os ossos do Lobo-Raiz com o corpo que o TRELLIS fez a partir dos desenhos (PC-106, passo 3 de 3).
#   blender -b --factory-startup -t 8 -P Tools/blender/vestir-lobo.py -- [malha=<pasta>] [pasta=<fotos>] [ver=Parado@0,Correr@0.2:quina,...]
# Antes (o caminho inteiro está em Tools/trellis/LEIAME.md): casca.py, malha-do-lobo.py e textura.py, que deixam na pasta da malha o malha.npz, a
# cor.png e o relevo_final.png. A malha do jogo é essa com a boca aberta por dentro e com quanto cada ponto é da mandíbula e de cada orelha.
# Os ossos e os movimentos são os do Tools/lobo.py. Escreve em Art/LoboRaiz/Traje (fora do Git) o SK_LoboRaiz.bin, a
# ficha dele e as duas texturas, no formato do vestir.py; quem lê na Unreal é o Tools/montar-pc15.py. O corpo e o pelo usam a mesma textura: cada
# mecha pega a cor da pele de onde nasce. Os galhos e os olhos não têm desenho: o mapa deles traz u = o tom e v = da raiz (0) à ponta (1).
import json
import math
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from alfaiate import *

sys.path.insert(0, os.path.join(RAIZ, "Tools"))
import lobo
from mathutils import Quaternion, noise

PEDIDO = dict(x.split("=", 1) for x in (sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []))
MALHA = PEDIDO.get("malha", "C:/Users/Felip/source/ferramentas/lobo-fab/malha")
PASTA = RAIZ + "/Art/LoboRaiz/Traje/"
O = bpy.data.objects
for o in list(O):
    O.remove(o)
NOMES = [n for n in lobo.PAIS if n != "root"]
DO_CORPO = [n for n in NOMES if n not in lobo.RABO and n not in lobo.SOLTOS]
# no Blender a frente é -Y e a medida é o metro; as contas daqui ficam em cm, com a frente em +Y, e viram na hora de fazer a malha
VIRA = np.array([1, -1, 1]) / 100.0
sorte = np.random.default_rng(3)
J = {n: np.array(p, float) for n, p in lobo.JUNTAS.items()}
FIM = {n: J[lobo.DEPOIS[n]] if n in lobo.DEPOIS else np.array(lobo.PONTA[n], float) for n in NOMES}
TAMANHO, AVANCA = 160.0, 35.0           # cm por unidade da malha do TRELLIS, e quanto o corpo anda para a bacia cair perto da origem


# ── 1. O corpo ────────────────────────────────────────────────────────────────────────────────────────────
def corpo():
    """A malha reduzida, em cm, com um lugar no mapa por canto de triângulo."""
    m = np.load(MALHA + "/malha.npz")
    v, tri = m["v"].astype(float), m["tri"]
    v = np.column_stack([v[:, 0] - (v[:, 0].min() + v[:, 0].max()) / 2, -v[:, 1], v[:, 2] - v[:, 2].min()]) * TAMANHO + [0, AVANCA, 0]
    uv, (a, b, d) = m["uv"].astype(float), ((v * VIRA)[tri[:, k]] for k in range(3))
    if np.einsum("ij,ij->", a, np.cross(b, d)) < 0:         # de dentro para fora: no Blender não se vê, mas na Unreal o corpo fica sem luz e o pelo nasce para dentro
        tri, uv = tri[:, [0, 2, 1]], uv[:, [0, 2, 1]]
    c = nova("Corpo", v * VIRA, tri)
    return c, uv, {n: m[n].astype(float) for n in lobo.SOLTOS}


# ── 2. Os pesos ───────────────────────────────────────────────────────────────────────────────────────────
GROSSO = {"pelvis": 19, "spine": 21, "neck_01": 20, "neck_02": 17, "head": 14, "clavicle": 13, "upperarm": 10, "lowerarm": 6, "hand": 6, "thigh": 13, "calf": 8, "foot": 5.5, "ball": 6}


def pesos(p):
    """De cada ponto (cm), quanto ele é de cada osso: conta a distância ao osso, na grossura que o corpo tem ali."""
    longe = np.full((len(p), len(NOMES)), 1e3)
    for j, n in enumerate(NOMES):
        if n not in DO_CORPO:
            continue
        a, b = J[n], FIM[n]
        u = np.clip(((p - a) @ (b - a)) / ((b - a) @ (b - a)), 0, 1)
        g = GROSSO.get(n) or GROSSO.get(n[:-2]) or GROSSO[n.split("_")[0]]
        longe[:, j] = np.linalg.norm(p - a - u[:, None] * (b - a), axis=1) / g
        if n.endswith(("_l", "_r")):
            longe[p[:, 0] * (1 if n.endswith("_l") else -1) < 0.8, j] = 1e3
    q = np.exp(-(longe - longe.min(1, keepdims=True)) * 5.5) * (longe < longe.min(1, keepdims=True) + 1.2)
    # o traseiro é da bacia e das pernas; a cauda, dos três ossos dela
    q[p[:, 1] < -18] *= np.array([n == "pelvis" or n.startswith(("calf", "foot", "ball", "thigh")) for n in NOMES])
    atras = (p[:, 1] < -21) & (np.abs(p[:, 0]) < 8.2)
    q[atras] = np.eye(len(NOMES))[NOMES.index("pelvis")]
    # ao longo da cauda (0 na raiz, 1 e 2 nas juntas, 3 na ponta), cada osso passa ao seguinte aos poucos
    linha = [J[n] for n in lobo.RABO] + [FIM[lobo.RABO[-1]]]
    perto, onde = np.full(len(p), 1e3), np.zeros(len(p))
    for k, (a, b) in enumerate(zip(linha, linha[1:])):
        u = np.clip(((p - a) @ (b - a)) / ((b - a) @ (b - a)), 0, 1)
        d = np.linalg.norm(p - a - u[:, None] * (b - a), axis=1)
        perto, onde = np.where(d < perto, d, perto), np.where(d < perto, k + u, onde)
    dela = atras * np.clip((13 - perto) / 4, 0, 1) * np.clip(onde / 0.5, 0, 1)
    dos_tres = np.stack([np.clip(1 - np.abs(np.clip(onde - 0.5, 0, 2) - k), 0, 1) for k in range(3)], 1)
    q *= (1 - dela)[:, None]
    for k, n in enumerate(lobo.RABO):
        q[:, NOMES.index(n)] += dela * dos_tres[:, k]
    # a cabeça é dura, com a boca e as orelhas
    dura = (np.clip((p[:, 1] - 78) / 9, 0, 1) * np.clip((p[:, 2] - 62) / 8, 0, 1))[:, None]
    return q / q.sum(1, keepdims=True).clip(1e-9) * (1 - dura) + np.eye(len(NOMES))[NOMES.index("head")] * dura


def soltar(Q, soltos):
    """A mandíbula e as orelhas tiram o seu tanto de cada ponto. Depois do espalhar: os lábios não podem colar um no outro."""
    Q = Q * (1 - np.clip(sum(soltos.values()), 0, 1))[:, None]
    for n, w in soltos.items():
        Q[:, NOMES.index(n)] += w
    return Q / Q.sum(1, keepdims=True)


# ── 3. Pelo, galhos e olhos ───────────────────────────────────────────────────────────────────────────────
def fazer(nome, v, f, liso=True):
    return para_fora(nova(nome, np.asarray(v) * VIRA, f, liso=liso))


def ruido(p, escala, muda=0.0):
    return np.array([noise.noise(Vector((q * escala + muda).tolist())) for q in p])


def deita(p, n):
    """Para onde o pelo corre em cada ponto: para trás no corpo, para baixo nas pernas e no peito, pela cauda abaixo."""
    para = np.tile(np.array([0, -1.0, -0.30]), (len(p), 1))
    para[(p[:, 2] < 44) & (np.abs(p[:, 0]) > 5)] = [0, -0.25, -1]
    para[(p[:, 1] < -21) & (np.abs(p[:, 0]) < 9)] = [0, -0.62, -1]
    para[(p[:, 1] > 62) & (p[:, 2] < 72) & (np.abs(p[:, 0]) < 14)] = [0, -0.45, -1]
    return unidade(para - n * np.sum(para * n, 1, keepdims=True))


def comprimento(p):
    x, y, z = np.abs(p[:, 0]), p[:, 1], p[:, 2]
    c = np.full(len(p), 5.0)
    c = np.where((y > 45) & (y < 84) & (z > 50), 8.0, c)            # a juba
    c = np.where((y > 5) & (y < 60) & (z < 50), 7.0, c)             # a barriga
    c = np.where((z < 40) & (x > 5), 2.4, c)
    c = np.where((y < -21) & (x < 9), 9.0, c)                       # a cauda
    c = np.where((y > 82) & (z > 66), 2.6, c)
    c = np.where((y > 91) & (z > 62), 1.2, c)
    return c


def mechas(nome, c, uv, quantas):
    """Uma lâmina curva e pontuda por mecha (cinco pontos, três triângulos), da cor da pele onde nasce."""
    v, tri, nv = pontos(c) / VIRA, triangulos(c), normais(c) * [1, -1, 1]
    a, b, d = v[tri[:, 0]], v[tri[:, 1]], v[tri[:, 2]]
    area = np.linalg.norm(np.cross(b - a, d - a), axis=1)
    t = sorte.choice(len(tri), quantas, p=area / area.sum())
    r = sorte.random((quantas, 2))
    r[r.sum(1) > 1] = 1 - r[r.sum(1) > 1]
    w = np.column_stack([1 - r.sum(1), r])
    p, n = np.einsum("ij,ijk->ik", w, v[tri[t]]), unidade(np.einsum("ij,ijk->ik", w, nv[tri[t]]))
    galho = (np.abs(p[:, 0]) > 21) & (p[:, 2] > 62) & (p[:, 1] > 30)
    boca = (p[:, 1] > 94) & (p[:, 2] < 78.5)
    fica = ~galho & ~boca & (p[:, 1] < 108) & (p[:, 2] > 5) & ~((p[:, 2] > 99) & (p[:, 1] > 78))         # nem nos galhos, na boca, no nariz, na sola ou na orelha
    p, n, t, w = p[fica], n[fica], t[fica], w[fica]
    longo = comprimento(p) * sorte.uniform(0.65, 1.25, len(p))
    largo, ergue = np.clip(longo * 0.17, 0.5, 1.25), sorte.uniform(0.10, 0.42, len(p))
    para = unidade(deita(p, n) + sorte.normal(0, 0.12, p.shape) + 0.30 * np.column_stack([ruido(p, 0.16, m) for m in (3.0, 11.0, 27.0)]))
    lado = unidade(np.cross(n, para))
    # quanto o mapa anda por cm de pele, para a mecha levar a pintura que tem embaixo
    e1, e2, d1, d2 = b[t] - a[t], d[t] - a[t], uv[t, 1] - uv[t, 0], uv[t, 2] - uv[t, 0]
    g = np.stack([np.sum(e1 * e1, 1), np.sum(e1 * e2, 1), np.sum(e2 * e2, 1)])
    det = (g[0] * g[2] - g[1] ** 2).clip(1e-6)

    def anda(q):
        x, y = np.sum(q * e1, 1), np.sum(q * e2, 1)
        s = d1 * ((g[2] * x - g[1] * y) / det)[:, None] + d2 * ((g[0] * y - g[1] * x) / det)[:, None]
        return s * np.minimum(1.0, 0.03 / np.linalg.norm(s, axis=1).clip(1e-9))[:, None]
    u0, ao_longo, ao_lado = np.einsum("ij,ijk->ik", w, uv[t]), anda(para * longo[:, None]), anda(lado * largo[:, None])
    L, la, k = longo[:, None], largo[:, None], np.arange(len(p))[:, None] * 5
    raiz_ = p - n * 0.35
    meio = raiz_ + (para * np.cos(ergue)[:, None] + n * np.sin(ergue)[:, None]) * L * 0.5
    ponta = meio + (para * np.cos(ergue * 0.25)[:, None] + n * np.sin(ergue * 0.25)[:, None]) * L * 0.5
    x = np.stack([raiz_ - lado * la / 2, raiz_ + lado * la / 2, meio + lado * la * 0.42, meio - lado * la * 0.42, ponta], 1).reshape(-1, 3)
    m = np.stack([u0 - ao_lado / 2, u0 + ao_lado / 2, u0 + ao_longo * 0.35 + ao_lado * 0.4, u0 + ao_longo * 0.35 - ao_lado * 0.4, u0 + ao_longo * 0.7], 1).reshape(-1, 2)
    f = np.concatenate([k + [0, 1, 2], k + [0, 2, 3], k + [3, 2, 4]])
    o = nova(nome, x * VIRA, f)
    # a luz corre pelo pelo como se fosse a pele: a normal de cada mecha é a do corpo embaixo dela, um pouco virada para a ponta
    return o, m[triangulos(o)], np.repeat(p, 5, 0), np.repeat(unidade(n + para * 0.25), 5, 0)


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
    u = np.column_stack([np.full(len(v) * voltas, tom), v.repeat(voltas)])
    return o, u[triangulos(o)], np.tile(m[0], (len(u), 1)), None


def galhos(arv):
    """Os que romperam das costas e dos ombros, finos e secos, por cima dos que o desenho já deu. Cada um anda inteiro com a pele de onde sai."""
    feitos = []
    for k in range(16):
        s = 1 if k % 2 else -1
        y, a = sorte.uniform(36, 72) if k < 10 else sorte.uniform(-2, 36), math.radians(sorte.uniform(12, 62)) * s
        fora = np.array([math.sin(a), 0, math.cos(a)])
        onde = arv.ray_cast(Vector(((np.array([0, y, 62.0]) + fora * 45) * VIRA).tolist()), Vector((-fora * [1, -1, 1]).tolist()))[0]
        if onde is None:
            continue
        q, longa = np.array(onde) / VIRA - fora * 1.5, sorte.uniform(9, 19) * (1.0 if k < 10 else 0.6)
        u, torto = np.linspace(0, 1, 14)[:, None], sorte.uniform(-0.5, 0.5, 2)
        meios = q + fora * longa * (u - 0.2 * u ** 2) + np.array([torto[0], -0.8, torto[1] * 0.4 + 0.2]) * longa * 0.7 * u ** 1.8 + np.array([0.9, 0.4, 0.5]) * np.sin(u * 13 + k) * 1.0 * u
        feitos.append(raiz("Raiz_%d" % k, meios, sorte.uniform(0.8, 1.35), sorte.random(), 6))
        for h in range(1 + k % 3):
            m = meios[4 + 3 * h] + (fora * 0.7 + np.array([sorte.choice((-1, 1)) * 0.6, -0.4, 0.2])) * longa * 0.42 * np.linspace(0, 1, 7)[:, None]
            o, uv, _, _ = raiz("Raiz_g%d_%d" % (k, h), m, 0.6, sorte.random(), 5)
            feitos.append((o, uv, np.tile(q, (len(o.data.vertices), 1)), None))
    return feitos


def olhos(arv):
    feitos = []
    for s in (1, -1):
        onde = arv.ray_cast(Vector((np.array([6.9 * s, 140, 88.6]) * VIRA).tolist()), Vector((0, 1, 0)))[0]
        e, f = esfera(np.zeros(3), 1.0, 2)
        v, t = np.array(e) * [1.45, 1.0, 0.62], math.radians(-20 * s)
        v = np.column_stack([v[:, 0] * math.cos(t) - v[:, 2] * math.sin(t), v[:, 1], v[:, 0] * math.sin(t) + v[:, 2] * math.cos(t)]) + np.array(onde) / VIRA - [0, 0.55, 0]
        o = fazer("Brilho", v, f)
        feitos.append((o, np.zeros((len(triangulos(o)), 3, 2)), v, None))
    return feitos


# ── 4. Juntar, fotografar e escrever ──────────────────────────────────────────────────────────────────────
MATERIAIS = {"Pele": None, "Pelo": None, "Raiz": ((0.050, 0.028, 0.014), (0.170, 0.105, 0.055), 0.86), "Brilho": ((0.10, 1.0, 0.16), (0.10, 1.0, 0.16), 1.0)}
DE_QUE = {"Corpo": "Pele", "Pelo": "Pelo", "Raiz": "Raiz", "Brilho": "Brilho"}


def tipo(o):
    return o.name.split("_")[0].split(".")[0]


def tudo():
    c, uv, soltos = corpo()
    v, tri = pontos(c), triangulos(c)
    print("[LOBO] corpo: %d triângulos, %.0f x %.0f x %.0f cm" % (len(tri), *np.ptp(v / VIRA, axis=0)), flush=True)
    arv = BVHTree.FromPolygons(v.tolist(), tri.tolist())
    feitas = [(c, uv, None, None)] + ([] if PEDIDO.get("so") == "corpo" else [mechas("Pelo", c, uv, int(PEDIDO.get("mechas", 17000))), *galhos(arv)]) + olhos(arv)
    Q = espalhar(pesos(v / VIRA), lados(c), 10)
    # a raiz do rabo dobra num trecho comprido: num curto, a pele de cima vinca quando ele sobe
    Q = soltar(espalhar(Q, lados(c), 40, np.linalg.norm(v / VIRA - J[lobo.RABO[0]], axis=1) < 24), soltos)
    prontas = []
    for o, uv, base, n in feitas:
        # o que nasce do corpo anda com a pele que tem embaixo
        q = Q if o is c else np.tile(np.eye(len(NOMES))[NOMES.index("head")], (len(base), 1)) if tipo(o) == "Brilho" else mais_perto(base * VIRA, v, tri, Q)
        prontas.append((o, uv, poucos(q), normais(o) * [1, -1, 1] if n is None else n))
    return prontas


def escrever(prontas):
    ficha, arquivo = [], open(PASTA + "SK_LoboRaiz.bin", "wb")
    balanca = open(PASTA + "SK_LoboRaiz_Balanco.bin", "wb")           # quanto o vento leva cada ponto do pelo: nada na raiz da mecha, tudo na ponta
    for nome in MATERIAIS:
        P_, N_, U_, Q_, T_, soma_ = [], [], [], [], [], 0
        for o, uv, q, n in prontas:
            if DE_QUE[tipo(o)] != nome:
                continue
            # o ponto que cai em dois lugares do mapa vira dois; na Unreal o mapa conta de cima para baixo
            tri = triangulos(o)
            chave, canto = np.unique(np.column_stack([tri.reshape(-1, 1), (uv.reshape(-1, 2) * 65536).round()]).astype(np.int64), axis=0, return_inverse=True)
            quem = chave[:, 0]
            if nome == "Pelo":
                balanca.write(np.array([0, 0, 0.42, 0.42, 1.0], "<f4")[quem % 5].tobytes())
            P_.append((pontos(o) / VIRA)[quem])
            N_.append(n[quem])
            U_.append(chave[:, 1:] / 65536.0 * [1, -1] + [0, 1] if nome in ("Pele", "Pelo") else chave[:, 1:] / 65536.0)
            Q_.append(q[quem])
            T_.append(canto.reshape(-1, 3) + soma_)
            soma_ += len(quem)
        v, n, uv, q, tri = (np.concatenate(x) for x in (P_, N_, U_, Q_, T_))
        a, b, c = v[tri[:, 0]], v[tri[:, 1]], v[tri[:, 2]]
        fora = np.cross(c - a, b - a)
        de_frente = (np.sum(fora * n[tri].sum(1), 1) > 0)[np.linalg.norm(fora, axis=1) > 1e-6].mean()
        if nome != "Pelo" and de_frente < 0.95:
            raise SystemExit("%s: só %.0f%% das faces olham para o lado da normal" % (nome, de_frente * 100))
        quais = np.argsort(-q, 1)[:, :8]
        for x, forma in ((v, "<f4"), (n, "<f4"), (uv, "<f4"), (quais, "u1"), (np.take_along_axis(q, quais, 1), "<f4"), (tri, "<i4")):
            arquivo.write(np.ascontiguousarray(x, forma).tobytes())
        ficha.append({"nome": nome, "pontos": len(v), "triangulos": len(tri)})
    arquivo.close()
    balanca.close()
    for de, para in (("cor", "T_LoboRaiz_Cor"), ("relevo_final", "T_LoboRaiz_Relevo")):
        shutil.copyfile("%s/%s.png" % (MALHA, de), PASTA + para + ".png")
    homem = corpo_de_prova("m_med_unw").esqueleto
    R = lobo.descanso(homem)
    json.dump({"ossos": NOMES, "metros": 1.0, "ossos_por_ponto": 8, "partes": ficha, "corpo": "lobo",
               "esqueleto": {n: {"pai": lobo.PAIS[n], "p": list(lobo.JUNTAS[n]), "r": list(R[n])} for n in lobo.PAIS}}, open(PASTA + "SK_LoboRaiz.json", "w", encoding="utf-8"), indent=1)
    print("[LOBO] SK_LoboRaiz: %s" % ", ".join("%s %d" % (x["nome"], x["triangulos"]) for x in ficha), "=", sum(x["triangulos"] for x in ficha), flush=True)


def fotografar(prontas):
    for o, uv, _, _ in prontas:
        nome = DE_QUE[tipo(o)]
        m = bpy.data.materials.get(nome)
        if not m and nome in ("Pele", "Pelo"):
            m = bpy.data.materials.new(nome)
            n = No(m)
            cor, relevo = n.novo("TexImage"), n.novo("TexImage")
            cor.image, relevo.image = (bpy.data.images.load("%s/%s.png" % (MALHA, x)) for x in ("cor", "relevo_final"))
            relevo.image.colorspace_settings.name = "Non-Color"
            p = n.novo("BsdfPrincipled", Base_Color=cor.outputs[0], Roughness=0.8, Normal=n.novo("NormalMap", Color=relevo.outputs[0]).outputs[0])
            n.novo("OutputMaterial", Surface=p.outputs[0])
        elif not m:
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
        mapa = o.data.uv_layers.new(name="UV")
        mapa.data.foreach_set("uv", uv.astype(np.float32).ravel())
    estudio(int(PEDIDO.get("amostras", 20)))
    base = [(o, pontos(o) / VIRA, q) for o, _, q, _ in prontas]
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
                      "cara": ((0.75, -2.75, 1.0), (0, -0.98, 0.72)), "jogo": ((4.6, -0.9, 1.9), (0, -0.42, 0.55))}[lado]
        cena.camera.location = onde
        cena.camera.rotation_euler = (Vector(alvo) - Vector(onde)).to_track_quat("-Z", "Y").to_euler()
        cena.render.filepath = os.path.join(pasta, "%s_%s_%s.png" % (nome, t, lado))
        bpy.ops.render.render(write_still=True)
        print("[LOBO] foto %s" % pedido, flush=True)


prontas = tudo()
if PEDIDO.get("so") != "corpo":
    escrever(prontas)
fotografar(prontas)

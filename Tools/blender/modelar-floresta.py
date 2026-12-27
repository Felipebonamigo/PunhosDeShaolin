# PUNHOS DE SHAOLIN — o Bambuzal da Névoa (fase 2), feito de contas no Blender (sem asset de ninguém): o terreno da planta_da_floresta.py, já no
# lugar do mapa, as folhas do chão, a água do riacho e as peças que só esta fase usa. Usa os materiais e a oficina do modelar-templo.py.
# Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/modelar-floresta.py -- [pasta das fotos [só estas]]
# Escreve os FBX em Art/Floresta/ (fora do Git). O nome de cada material é o que o montar-pc83.py troca pelo do jogo.
import importlib.util
import math
import os
import random
import sys

import bmesh
import bpy
from mathutils import Vector, noise

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [AQUI, os.path.dirname(AQUI)]
import planta_da_floresta as planta
from oficina import CM, SO_ESTAS, curva, entregar, tubo

spec = importlib.util.spec_from_file_location("templo", os.path.join(AQUI, "modelar-templo.py"))
templo = importlib.util.module_from_spec(spec)
spec.loader.exec_module(templo)
templo.CORES.update(Musgo=((0.022, 0.034, 0.010), 0.0, 0.95), Lama=((0.020, 0.015, 0.011), 0.0, 0.32), Casca=((0.055, 0.040, 0.028), 0.0, 0.95),
                    Veia=((0.10, 1.0, 0.22), 0.0, 0.8), Agua=((0.004, 0.010, 0.010), 0.0, 0.05), Lona=((0.16, 0.13, 0.095), 0.0, 0.9),
                    Pelo=((0.10, 0.060, 0.032), 0.0, 0.95), Carne=((0.16, 0.010, 0.008), 0.0, 0.35), Osso=((0.55, 0.47, 0.34), 0.0, 0.6),
                    Fogo=((1.0, 0.35, 0.05), 0.0, 1.0))
PARTES = 5
LONGO = (planta.DEPOIS - planta.ANTES) / PARTES


def no_blender(eixo, lado, z):
    x, y = planta.no_mapa(eixo, lado)
    return Vector((x, -y, z)) * CM


def _lados():
    """Fino na trilha, largo na mata."""
    lados, l = [], -2700.0
    while l < 1800:
        lados.append(l)
        l += 30 if -620 < l < 600 else 50 if -1300 < l < 1000 else 110
    return lados + [1800.0]


def para_cima(o):
    """Um pano aberto não tem lado de fora: o acerto das normais às vezes o vira para baixo, e aí ele não segura ninguém."""
    if sum(p.normal.z * p.area for p in o.data.polygons) < 0:
        o.data.flip_normals()
    return o


def terreno(n):
    bm, lados = bmesh.new(), _lados()
    passos = int(LONGO / 32)
    eixos = [planta.ANTES + LONGO * (n + k / passos) for k in range(passos + 1)]
    pontos = [[bm.verts.new(no_blender(e, l, planta.chao(e, l))) for l in lados] for e in eixos]
    for i in range(passos):
        for j in range(len(lados) - 1):
            f = bm.faces.new([pontos[i][j], pontos[i + 1][j], pontos[i + 1][j + 1], pontos[i][j + 1]])
            e, l = eixos[i], lados[j]
            mancha = noise.noise(Vector((e / 190, l / 150, 2.0))) + 0.5 * noise.noise(Vector((e / 60, l / 55, 7.0)))
            if planta.leito(e, l) > 0.08:
                f.material_index = 2
            elif abs(l) > 520 - 170 * mancha:
                f.material_index = 1
    return para_cima(templo.feito("SM_Terreno_%d" % n, bm, "Terra", "Musgo", "Lama", liso=50))


def folhas(n):
    """A folha seca de bambu, em montes, por cima do terreno; rareia onde se pisa e some na água."""
    bm, sorte = bmesh.new(), random.Random(300 + n)
    for _ in range(26000):
        e, l = planta.ANTES + LONGO * (n + sorte.random()), sorte.uniform(-1500, 1000)
        if planta.leito(e, l) > 0.3 or noise.noise(Vector((e / 75, l / 75, 9.0))) < sorte.uniform(-0.55, 0.45) - 0.25 * (abs(l) > 420):
            continue
        a, c, w = sorte.uniform(0, 2 * math.pi), sorte.uniform(9, 19), sorte.uniform(1.1, 2.0)
        f, lado = Vector((math.cos(a), math.sin(a), sorte.uniform(-0.05, 0.22))), Vector((-math.sin(a), math.cos(a), sorte.uniform(-0.5, 0.5)))
        base = no_blender(e, l, planta.chao(e, l) + sorte.uniform(0.4, 1.6)) / CM
        v = [bm.verts.new(q * CM) for q in (base, base + f * c * 0.4 - lado * w, base + f * c, base + f * c * 0.4 + lado * w)]
        bm.faces.new(v).material_index = sorte.choice((0, 0, 0, 1, 1, 2))
    return templo.feito("SM_Folhas_%d" % n, bm, "Madeira", "Corda", "Folha", liso=0)


def agua():
    bm, r = bmesh.new(), planta.LARGO_DO_RIACHO * 1.5
    linhas = []
    for k in range(121):
        lado = -2600 + 4300 * k / 120
        sobe = -0.02 * lado * (lado < -500)
        linhas.append([bm.verts.new(no_blender(planta.riacho(lado) + d, lado, planta.altura(planta.RIACHO) + planta.AGUA + sobe)) for d in (-r, -r / 3, r / 3, r)])
    for a, b in zip(linhas, linhas[1:]):
        for i in range(3):
            bm.faces.new([a[i], a[i + 1], b[i + 1], b[i]])
    return para_cima(templo.feito("SM_Riacho", bm, "Agua", liso=60))


def arvore_velha():
    """Um tronco de nove cordas torcidas, com raízes grossas; nas frestas, a corrupção acesa. Sobe para fora do quadro."""
    bm, sorte = bmesh.new(), random.Random(5)
    CASCA, VEIA = 0, 1

    def tronco(a, t, raio):
        torce = a + 0.9 * t
        barriga = raio * (1.0 - 0.42 * t + 0.10 * math.sin(6 * t + a))
        return Vector((barriga * math.cos(torce) + 60 * t * t, barriga * math.sin(torce) * 0.9, 1050 * t))
    for k in range(4):
        a = 2 * math.pi * k / 9 + sorte.uniform(-0.12, 0.12)
        sai = sorte.uniform(190, 330)
        raiz = [Vector((math.cos(a + g) * s, math.sin(a + g) * s * 0.9, z)) for s, z, g in (
            (sai + 95, -26, 0.32), (sai, 4, 0.24), (sai * 0.72, 22 + sorte.uniform(0, 14), 0.10), (125, 62, 0.02))]
        sobe = [tronco(a, t, 78) for t in (0.13, 0.22, 0.34, 0.48, 0.62, 0.78, 0.92, 1.0)]
        linha = curva(raiz + sobe, 5)
        n = len(linha)
        grossos = []
        for i, p in enumerate(linha):
            t = i / (n - 1)
            g = 10 + 32 * planta.macio(0, 0.28, t) - 15 * planta.macio(0.35, 1, t)
            grossos.append(g * (1 + 0.16 * noise.noise(p * 0.03 + Vector((k, 0, 0)))))
        tubo(bm, linha, grossos, 12, CASCA)
        fresta = [tronco(a + math.pi / 9, t, 97) for t in (0.05, 0.14, 0.24, 0.36, 0.50, 0.66, 0.84)]
        if k % 3 != 2:
            veia = curva(fresta, 6)
            tubo(bm, veia, [7.5 * math.sin(math.pi * (0.08 + 0.9 * i / (len(veia) - 1))) + 1 for i in range(len(veia))], 7, VEIA)
        # a raiz miúda que acende o chão em volta
        b = a + math.pi / 9
        fina = curva([Vector((math.cos(b + g) * s, math.sin(b + g) * s, z)) for s, g, z in ((110, 0, 30), (190, 0.2, 9), (280, 0.1, 4), (sorte.uniform(340, 430), 0.35, 1))], 6)
        tubo(bm, fina, [5.5 * (1 - i / len(fina)) + 1.2 for i in range(len(fina))], 6, VEIA if k % 2 else CASCA)
    for v in bm.verts:
        p = v.co / CM
        v.co += v.co.normalized() * CM * 5.0 * noise.fractal(Vector((p.x / 22, p.y / 22, p.z / 70)), 1.0, 2.0, 3)
    return templo.feito("SM_ArvoreVelha", bm, "Casca", "Veia", liso=40)


def bambu_caido():
    """Colmos quebrados: os tocos em pé, lascados, e o resto deitado."""
    bm, sorte = bmesh.new(), random.Random(23)
    for k in range(5):
        x, y, g, alto = sorte.uniform(-60, 60), sorte.uniform(-40, 30), sorte.uniform(3.4, 4.8), sorte.uniform(28, 85)
        tubo(bm, [(x, y, -5), (x + 1, y, alto * 0.6), (x + 2, y + 1, alto)], [g, g, g * 0.92], 9, 0)
        for q in range(4):
            a = q * 1.57 + k
            tubo(bm, [(x + 2 + g * 0.7 * math.cos(a), y + 1 + g * 0.7 * math.sin(a), alto - 2), (x + 2 + g * math.cos(a), y + 1 + g * math.sin(a), alto + sorte.uniform(6, 16))], [1.6, 0.2], 4, 1)
    for k in range(4):
        a, y0 = sorte.uniform(-0.35, 0.35), sorte.uniform(-55, 45)
        c, s = math.cos(a), math.sin(a)
        nos = 13
        pontos, raios = [], []
        for i in range(nos + 1):
            d = -170 + 31 * i
            z = 5 + 2.5 * k + 14 * max(0.0, i / nos - 0.6)
            for dd, rr in ((0, 5.0), (3, 4.2), (27, 4.1)):
                pontos.append((c * (d + dd), y0 + s * (d + dd), z))
                raios.append(rr * (1 - 0.45 * i / nos))
        tubo(bm, pontos, raios, 9, 0)
        for _ in range(26):
            d = sorte.uniform(60, 240)
            p, g = Vector((c * d, y0 + s * d, 8 + sorte.uniform(0, 22))), sorte.uniform(0, 6.28)
            f, lado = Vector((math.cos(g), math.sin(g), sorte.uniform(-0.3, 0.3))), Vector((-math.sin(g), math.cos(g), 0.3))
            L = sorte.uniform(12, 24)
            bm.faces.new([bm.verts.new(q * CM) for q in (p, p + f * L * 0.4 - lado * 1.9, p + f * L, p + f * L * 0.4 + lado * 1.9)]).material_index = 2
    return templo.feito("SM_BambuCaido", bm, "Bambu", "Corda", "Folha")


def tenda():
    """Lona sobre varas de bambu, aberta do lado da câmera, com a faixa vermelha do clã na beira."""
    bm = bmesh.new()
    VARA, LONA, PANO, CORDA = range(4)
    meio, fundo, alto = 170.0, 150.0, 205.0
    for x in (-meio, meio):
        for lado in (-1, 1):
            tubo(bm, [(x, lado * fundo, -8), (x, lado * 4, alto + 4), (x, -lado * 10, alto + 24)], [4.2, 3.6, 3.0], 8, VARA)
    tubo(bm, [(-meio - 28, 0, alto), (meio + 28, 0, alto)], [4.4, 4.0], 8, VARA)
    n, m = 22, 14
    for lado in (-1, 1):
        # a aba de trás vai ao chão; a da frente, erguida em toldo
        def p(i, j):
            u, t = i / n, j / m
            x = (meio + 22) * (2 * u - 1)
            cai = 13 * math.sin(math.pi * t) * (0.6 + 0.4 * math.cos(4 * math.pi * u)) + 3 * noise.noise(Vector((x / 30, t * 4, lado)))
            y, z = (fundo + 14) * t, alto + 5 - (alto - 4) * t - cai
            if lado < 0:
                y, z = (fundo + 70) * t, alto + 5 - 62 * t - cai
            return Vector((x, lado * y, max(2.0, z)))
        malha = [[bm.verts.new(p(i, j) * CM) for i in range(n + 1)] for j in range(m + 1)]
        for j in range(m):
            for i in range(n):
                bm.faces.new([malha[j][i], malha[j][i + 1], malha[j + 1][i + 1], malha[j + 1][i]]).material_index = PANO if j >= m - 2 else LONA
    for x in (-meio, meio):
        tubo(bm, [(x, -(fundo + 66), -6), (x, -(fundo + 66), alto - 58)], [3.4, 3.0], 8, VARA)
        tubo(bm, [(x, -(fundo + 66), alto - 60), (x * 1.25, -(fundo + 150), 0)], [0.8, 0.8], 5, CORDA)
    return templo.feito("SM_Tenda", bm, "Bambu", "Lona", "Pano", "Corda")


def barreira():
    """As raízes que fecham a trilha, de beira a beira: grossas, torcidas umas nas outras, com espinhos e a corrupção acesa no meio."""
    bm, sorte = bmesh.new(), random.Random(105)
    CASCA, VEIA = 0, 1
    for k in range(46):
        y0, aceso = -560 + 1120 * (k + sorte.random()) / 46, k % 5 == 1
        vai, alto, x0 = sorte.choice((-1, 1)) * sorte.uniform(90, 260), sorte.uniform(110, 235), sorte.uniform(-38, 38)
        linha = curva([Vector((x0 + sorte.uniform(-22, 22), y0 + vai * t, alto * math.sin(math.pi * min(1.0, t * 0.92 + 0.04)) - 14)) for t in (0, 0.18, 0.38, 0.6, 0.82, 1.0)], 6)
        n, g = len(linha), sorte.uniform(6, 9) if aceso else sorte.uniform(12, 25)
        grossos = [g * (1 - 0.45 * i / n) * (1 + 0.22 * noise.noise(p * 0.05 + Vector((k, 0, 0)))) for i, p in enumerate(linha)]
        tubo(bm, linha, grossos, 6 if aceso else 10, VEIA if aceso else CASCA)
        if aceso:
            continue
        for i in range(3, n - 2, 3):                                      # os espinhos
            a = sorte.uniform(0, 6.28)
            fora = Vector((math.cos(a), 0.35 * math.sin(a), abs(math.sin(a)) + 0.2)).normalized()
            tubo(bm, [linha[i], linha[i] + fora * (grossos[i] + sorte.uniform(9, 24))], [3.4, 0.3], 5, CASCA)
    for v in bm.verts:
        p = v.co / CM
        v.co += Vector((1, 0, 0.4)) * CM * 3.0 * noise.fractal(Vector((p.x / 18, p.y / 18, p.z / 18)), 1.0, 2.0, 2)
    return templo.feito("SM_BarreiraDeRaizes", bm, "Casca", "Veia", liso=40)


def cervo():
    """O cervo que os lobos abriram: deitado de lado, a barriga aberta e as costelas à mostra."""
    bm = bmesh.new()
    PELO, CARNE, OSSO = range(3)
    corpo = curva([Vector(p) for p in ((-62, 4, 14), (-44, 0, 20), (-12, -2, 22), (22, 0, 21), (42, 5, 18), (62, 16, 13), (78, 24, 10))], 5)
    n = len(corpo)
    tubo(bm, corpo, [6 + 17 * math.sin(math.pi * min(1.0, 0.12 + 0.95 * i / n)) ** 0.8 - 6 * planta.macio(0.7, 1, i / n) for i in range(n)], 14, PELO)
    tubo(bm, [(76, 24, 10), (90, 28, 9), (104, 34, 6)], [8.5, 7, 3.2], 10, PELO)                      # a cabeça
    for lado in (-1, 1):                                                  # a galhada
        tubo(bm, [(84, 27, 15), (80, 30 + 6 * lado, 30), (92, 36 + 12 * lado, 48)], [1.9, 1.5, 0.4], 6, OSSO)
        tubo(bm, [(80, 30 + 6 * lado, 30), (68, 28 + 11 * lado, 42)], [1.3, 0.4], 6, OSSO)
    for x, y, a in ((-46, -14, -0.5), (-34, -16, 0.1), (28, -14, -0.2), (40, -12, 0.45)):             # as pernas
        c, s = math.cos(a - 1.57), math.sin(a - 1.57)
        tubo(bm, [(x, y, 15), (x + 26 * c, y + 26 * s, 9), (x + 34 * c + 10, y + 44 * s, 5), (x + 34 * c + 13, y + 62 * s, 3)], [6.5, 4.0, 2.4, 2.2], 8, PELO)
    ferida = curva([Vector(p) for p in ((-26, -15, 19), (-10, -19, 22), (8, -18, 22), (22, -14, 19))], 5)
    tubo(bm, ferida, [1.5 + 8.5 * math.sin(math.pi * i / (len(ferida) - 1)) for i in range(len(ferida))], 9, CARNE)
    for k in range(6):
        x = -20 + 7.4 * k
        tubo(bm, [(x, -6, 43), (x + 1.5, -21, 39), (x + 2.5, -30, 28), (x + 2, -30, 18)], [1.5, 1.6, 1.3, 0.5], 6, OSSO)
    for v in bm.verts:
        p = v.co / CM
        v.co += v.co.normalized() * CM * 1.6 * noise.fractal(Vector((p.x / 9, p.y / 9, p.z / 9)), 1.0, 2.0, 2)
    # a poça, rente ao chão
    beira = [bm.verts.new(Vector((-6 + (52 + 13 * noise.noise(Vector((a_ / 9.0, 3, 0)))) * math.cos(a_ * 0.262), -26 + (38 + 12 * noise.noise(Vector((a_ / 5.0, 8, 0)))) * math.sin(a_ * 0.262), 1.2)) * CM)
             for a_ in range(24)]
    bm.faces.new(beira).material_index = CARNE
    return templo.feito("SM_Cervo", bm, "Pelo", "Carne", "Osso", liso=45)


def fogo_no_chao():
    """As labaredas do que a tenda derrubou: três fogueiras com as proporções do braseiro (três cartões cada, uns espelhados), de frente para a câmera."""
    bm = bmesh.new()
    uv = bm.loops.layers.uv.new("UV")
    for x0, y0, e in ((-58, 10, 0.72), (4, -22, 1.0), (62, 16, 0.6)):
        for k, (dx, dy, largo, alto) in enumerate(((-14, 6, 95, 120), (18, -8, 80, 95), (2, 14, 60, 70))):
            x, y, m, h = x0 + dx * e, y0 + dy * e, largo * e / 2, alto * e
            v = [bm.verts.new(Vector(p) * CM) for p in ((x - m, y, -4), (x + m, y, -4), (x + m, y, h), (x - m, y, h))]
            for l, (u, w) in zip(bm.faces.new(v).loops, ((0, 0), (1, 0), (1, 1), (0, 1))):
                l[uv].uv = (1 - u if k % 2 else u, w)
    return templo.feito("SM_FogoNoChao", bm, "Fogo", liso=0)


PECAS = {**{"SM_Terreno_%d" % n: ((lambda n=n: terreno(n)), ()) for n in range(PARTES)}, **{"SM_Folhas_%d" % n: ((lambda n=n: folhas(n)), ()) for n in range(PARTES)},
         "SM_Riacho": (agua, ()), "SM_ArvoreVelha": (arvore_velha, ((20, 6, 1.5),)), "SM_BambuCaido": (bambu_caido, ((20, 18, 1.8),)), "SM_Tenda": (tenda, ((25, 12, 1.8),)),
         "SM_BarreiraDeRaizes": (barreira, ((70, 12, 1.4),)), "SM_Cervo": (cervo, ((-30, 28, 1.5),)), "SM_FogoNoChao": (fogo_no_chao, ())}

if __name__ == "__main__":
    entregar([(faz(), vistas) for nome, (faz, vistas) in PECAS.items() if not SO_ESTAS or nome in SO_ESTAS], "Floresta")

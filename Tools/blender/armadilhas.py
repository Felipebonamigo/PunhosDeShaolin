# PUNHOS DE SHAOLIN — as peças das armadilhas (PC-16) e a lança do Guarda da Torre (PC-15), feitas de contas no Blender, sem asset de ninguém:
#   SM_Lanca       a lança, de 235 cm, com lâmina em folha e borla vermelha (o zero é onde a mão direita pega, como no SM_Bastao)
#   SM_Estacas     um feixe de bambus cortados em ponta, amarrado, de 200 cm de largura (a ponta olha para +X)
#   SM_Espetos     uma moita de espetos de ferro enferrujado saindo de uma laje partida, de 150 cm
#   SM_Tronco      o tronco que rola, de 320 cm, deitado no Y (o zero é o meio dele: gira no próprio Y, o eixo que o APDSArmadilhaDoCenario gira)
#   SM_Corrente    uma corrente pendurada, de 300 cm, com gancho (o zero é o teto: balança por ali)
#   SM_Raizes      as raízes que se fecham no pé (o zero é o chão, no meio)
#   SM_Vitral      a janela redonda da Torre: aro de pedra e chumbo, com o vidro; SM_VitralVazio é ela depois de quebrada
#   SM_Caco        um caco de vidro, para as partículas
# O sino e o braseiro já existem (modelar-templo.py). Uso, da raiz:  blender -b --factory-startup -P Tools/blender/armadilhas.py -- [pasta das fotos] [peças]
# Escreve os FBX em Art/Pecas/ (fora do Git). No cenário o material é medido no mundo, com os mesmos nomes do modelar-templo.py.
import math
import os
import random
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector, noise

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oficina import CM, caixa, curva, entregar, juntar, lugar, material, objeto, torno, tubo


def M(nome, cor, metal=0.0, aspero=0.6):
    return bpy.data.materials.get(nome) or material(nome, cor, metal, aspero)


def torcido(pontos, raio, fim, sorte, nos=0.2):
    """Raios de uma raiz: afinam até `fim`, com nós."""
    n = len(pontos) - 1
    s = sorte.uniform(0, 50)
    return [max(0.15, (raio + (fim - raio) * (i / n) ** 1.3) * (1 + nos * noise.noise(Vector((i * 0.45, s, 0))) * 2)) for i in range(n + 1)]


def lanca():
    bm = bmesh.new()
    pe, ponta = -62.0, 140.0
    tubo(bm, [(0.25 * math.sin(math.pi * i / 60), 0, pe + (ponta - pe) * i / 60) for i in range(61)], [1.65 - 0.25 * i / 60 for i in range(61)], 18)
    for z, r, alto in ((pe - 1, 1.95, 9.0), (ponta - 8, 1.85, 10.0), (28.0, 1.75, 2.0), (-20.0, 1.8, 2.0)):       # ponteira, luva e anéis
        tb = bmesh.new()
        torno(tb, [(0, 0), (r * 0.85, 0), (r, 0.5), (r, alto - 0.5), (r * 0.85, alto), (0, alto)], 20)
        juntar(bm, tb, lugar(z=z), 1)
    # A lâmina em folha: seção em losango, nervura no meio.
    aneis = []
    for u in [i / 22 for i in range(23)]:
        larga = 0.9 + 3.3 * math.sin(math.pi * min(1.0, u * 1.02) ** 0.62) if u < 1 else 0.0
        larga = max(0.05, larga * (1 - u ** 6))
        grossa = max(0.03, 0.75 * (1 - u) ** 0.7)
        z = ponta + 1.5 + 31.5 * u
        aneis.append([bm.verts.new(Vector(p) * CM) for p in ((larga, 0, z), (larga * 0.35, grossa * 0.75, z), (0, grossa, z), (-larga * 0.35, grossa * 0.75, z),
                                                                 (-larga, 0, z), (-larga * 0.35, -grossa * 0.75, z), (0, -grossa, z), (larga * 0.35, -grossa * 0.75, z))])
    for a, b in zip(aneis, aneis[1:]):
        for i in range(8):
            bm.faces.new([a[i], b[i], b[(i + 1) % 8], a[(i + 1) % 8]]).material_index = 2
    # A borla: fios de crina caindo debaixo da luva.
    sorte = random.Random(4)
    for k in range(46):
        a, r, c = 2 * math.pi * k / 46 + sorte.uniform(-0.1, 0.1), sorte.uniform(2.6, 5.2), sorte.uniform(11, 17)
        z0 = ponta - 7.0
        fio = curva([(1.5 * math.cos(a), 1.5 * math.sin(a), z0), (r * 0.8 * math.cos(a), r * 0.8 * math.sin(a), z0 - 2.5), (r * math.cos(a), r * math.sin(a), z0 - c * 0.6),
                     (r * 0.85 * math.cos(a + 0.2), r * 0.85 * math.sin(a + 0.2), z0 - c)], 3)
        tubo(bm, fio, [0.42 * (1 - 0.7 * i / (len(fio) - 1)) for i in range(len(fio))], 4, 3)
    return objeto("SM_Lanca", bm, [M("HasteEscura", (0.055, 0.020, 0.012), 0, 0.38), M("BronzeVelho", (0.42, 0.27, 0.11), 1, 0.4), M("Aco", (0.52, 0.53, 0.55), 1, 0.22),
                                   M("Crina", (0.34, 0.012, 0.010), 0, 0.75)], 35.0)


def bambu(bm, base, rumo, comprido, raio, sorte, mat=0, miolo=1):
    """Um bambu com nós, cortado em bisel na ponta; o miolo do corte é claro."""
    tb = bmesh.new()
    perfil, z, nos = [(0, 0), (raio, 0)], 0.0, []
    passo = raio * 6.5
    while z + passo < comprido:
        z += passo * sorte.uniform(0.85, 1.15)
        perfil += [(raio * 0.985, z - 0.9), (raio * 1.09, z - 0.35), (raio * 0.95, z), (raio * 1.05, z + 0.35), (raio * 0.98, z + 0.9)]
    fim = max(comprido, z) + raio * 3.2          # sobra para o bisel cortar
    perfil += [(raio * 0.97, fim), (0, fim)]
    torno(tb, perfil, 16)
    gira = sorte.uniform(0, 360)
    # corta em bisel: o que passa do plano vai embora e a tampa fica com o miolo claro
    n = (Matrix.Rotation(math.radians(gira), 3, "Z") @ Vector((0.92, 0, 0.39))).normalized()
    alto = Vector((0, 0, (comprido - raio * 1.2) * CM))
    r = bmesh.ops.bisect_plane(tb, geom=tb.verts[:] + tb.edges[:] + tb.faces[:], plane_co=alto, plane_no=n, clear_outer=True)
    for f in tb.faces:
        f.material_index = mat
    borda = [e for e in r["geom_cut"] if isinstance(e, bmesh.types.BMEdge)]
    if borda:
        for f in bmesh.ops.edgeloop_fill(tb, edges=borda)["faces"]:
            f.material_index = miolo
    q = Vector((0, 0, 1)).rotation_difference(Vector(rumo).normalized())
    juntar(bm, tb, Matrix.Translation(Vector(base) * CM) @ q.to_matrix().to_4x4())


def estacas():
    bm, sorte = bmesh.new(), random.Random(11)
    for k in range(17):
        y = -92 + 184 * k / 16 + sorte.uniform(-3, 3)
        alto = sorte.uniform(0.35, 0.95)
        bambu(bm, (sorte.uniform(-30, -14), y, -12), (1.0, sorte.uniform(-0.16, 0.16), alto), sorte.uniform(105, 150), sorte.uniform(3.4, 5.0), sorte)
    for k in range(9):          # as de trás, mais em pé, que seguram as da frente
        bambu(bm, (-6 + sorte.uniform(-5, 5), -84 + 21 * k, -14), (-0.28, sorte.uniform(-0.1, 0.1), 1.0), sorte.uniform(70, 105), sorte.uniform(3.0, 4.2), sorte)
    for z, x in ((22, 2), (45, 14)):        # as travessas
        tb = bmesh.new()
        torno(tb, [(0, -104), (3.4, -104), (3.7, -50), (3.4, 0), (3.7, 52), (3.4, 104), (0, 104)], 12)
        juntar(bm, tb, lugar(x, 0, z, rx=90), 0)
        for k in range(8):      # as amarras
            y = -88 + 25 * k + sorte.uniform(-3, 3)
            for v in range(4):
                n = 14
                volta = [(x + 5.2 * math.cos(2 * math.pi * i / n), y + v * 1.3 + 0.5 * math.sin(4 * math.pi * i / n), z + 5.0 * math.sin(2 * math.pi * i / n)) for i in range(n + 1)]
                tubo(bm, volta, [0.62] * (n + 1), 5, 2)
    return objeto("SM_Estacas", bm, [M("Bambu", (0.30, 0.26, 0.09), 0, 0.5), M("BambuCortado", (0.62, 0.50, 0.28), 0, 0.7), M("Corda", (0.25, 0.17, 0.09), 0, 0.9)], 35.0, cenario=True)


def espetos():
    bm, sorte = bmesh.new(), random.Random(23)
    for ix in range(3):         # a laje partida de onde saem
        for iy in range(3):
            caixa(bm, (47 + sorte.uniform(-2, 2), 47 + sorte.uniform(-2, 2), 14), lugar(-49 + 49 * ix, -49 + 49 * iy, -10 + sorte.uniform(-1.6, 1.6), rz=sorte.uniform(-3, 3), rx=sorte.uniform(-3, 3),
                                                                                  ry=sorte.uniform(-3, 3)), 1.8, 1, 2)
    for k in range(27):
        a, r = k * 2.39996, 64 * math.sqrt((k + 0.5) / 27)
        x, y, alto, grosso = r * math.cos(a), r * math.sin(a), sorte.uniform(52, 98), sorte.uniform(1.9, 2.9)
        dx, dy = sorte.uniform(-0.17, 0.17), sorte.uniform(-0.17, 0.17)
        tb = bmesh.new()
        # quatro quinas batidas na forja, com o pé mais grosso e a ponta comprida
        torno(tb, [(0, -8), (grosso * 1.5, -8), (grosso * 1.55, 5), (grosso * 1.1, 8), (grosso, alto * 0.45), (grosso * 1.18, alto * 0.62), (grosso * 0.7, alto * 0.82), (0, alto)], 4)
        s = sorte.uniform(0, 50)
        for v in tb.verts:
            v.co += Vector((noise.noise(v.co * 14 + Vector((s, 0, 0))), noise.noise(v.co * 14 + Vector((0, s, 0))), 0)) * 0.006
        juntar(bm, tb, Matrix.Translation(Vector((x, y, 0)) * CM) @ Vector((0, 0, 1)).rotation_difference(Vector((dx, dy, 1))).to_matrix().to_4x4() @ Matrix.Rotation(sorte.uniform(0, 1.5), 4, "Z"), 0)
    return objeto("SM_Espetos", bm, [M("FerroVelho", (0.16, 0.055, 0.025), 0.55, 0.72), M("Pedra", (0.16, 0.155, 0.15), 0, 0.85)], 25.0, cenario=True)


def tronco():
    bm, sorte = bmesh.new(), random.Random(31)
    comprido, raio, voltas, partes = 320.0, 34.0, 56, 72
    aneis = []
    for i in range(partes + 1):
        u, linha = i / partes, []
        for k in range(voltas):
            a = 2 * math.pi * k / voltas
            d = Vector((math.cos(a), math.sin(a), 0))
            casca = abs(noise.noise(Vector((d.x * 5.5, d.y * 5.5, u * 5.0))))           # sulcos que correm no comprido
            r = raio * (1.05 - 0.10 * u) * (1 + 0.05 * noise.noise(d * 1.3 + Vector((0, 0, u * 3)))) - 3.6 * (1 - min(1.0, casca * 5.5)) + 0.9 * noise.noise(Vector((d.x * 14, d.y * 14, u * 40)))
            linha.append(bm.verts.new(Vector((comprido * (u - 0.5), r * d.x, r * d.y)) * CM))
        aneis.append(linha)
    for a, b in zip(aneis, aneis[1:]):
        for k in range(voltas):
            j = (k + 1) % voltas
            bm.faces.new([a[k], a[j], b[j], b[k]]).material_index = 0
    for anel, fora in ((aneis[0], -1), (aneis[-1], 1)):         # o topo serrado, com os anéis de crescimento em relevo
        antes = anel
        for f, fundo in ((0.93, 0.0), (0.92, 1.2), (0.70, 0.7), (0.69, 1.2), (0.45, 0.6), (0.44, 1.1), (0.20, 0.5)):
            novo = [bm.verts.new(Vector((anel[k].co.x - fora * fundo * CM, anel[k].co.y * f, anel[k].co.z * f))) for k in range(voltas)]
            for k in range(voltas):
                j = (k + 1) % voltas
                bm.faces.new([antes[k], antes[j], novo[j], novo[k]]).material_index = 1
            antes = novo
        bm.faces.new(antes).material_index = 1
    for k in range(7):          # tocos de galho
        x, a, r = sorte.uniform(-125, 125), sorte.uniform(0, 6.28), sorte.uniform(4.0, 7.5)
        fora = Vector((sorte.uniform(-0.3, 0.3), math.cos(a), math.sin(a))).normalized()
        base = Vector((x, math.cos(a) * raio * 0.8, math.sin(a) * raio * 0.8))
        tubo(bm, [base + fora * d for d in (0, 5, 9, 15)], [r * 1.7, r * 1.15, r, r * 0.95], 14, 0)
        tubo(bm, [base + fora * d for d in (14.9, 15.4)], [r * 0.86, r * 0.8], 14, 1)
    bmesh.ops.rotate(bm, verts=bm.verts, matrix=Matrix.Rotation(math.pi / 2, 3, "Z"))       # feito no X, entregue no Y
    return objeto("SM_Tronco", bm, [M("Casca", (0.085, 0.055, 0.035), 0, 0.92), M("Lenho", (0.42, 0.28, 0.15), 0, 0.8)], 40.0, cenario=True)


def corrente():
    bm = bmesh.new()

    def elo(z, deitado, alto=13.0, largo=4.0, fio=1.15):
        pts = []
        for i in range(25):
            a = 2 * math.pi * i / 24
            x, h = largo * math.cos(a), (alto / 2 - largo) * (1 if math.sin(a) >= 0 else -1) + largo * math.sin(a)
            pts.append((0 if deitado else x, x if deitado else 0, z + h))
        tubo(bm, pts, [fio] * 25, 8)
    tb = bmesh.new()            # a argola do teto
    torno(tb, [(0, -4), (9, -4), (10, -3), (10, -0.6), (9, 0), (0, 0)], 20)
    juntar(bm, tb, None, 0)
    passo, n = 10.4, 26
    for k in range(n):
        elo(-9 - passo * k, k % 2 == 1)
    fim = -9 - passo * (n - 1) - 5
    gancho = curva([(0, 0, fim), (0, 0, fim - 9), (2.5, 0, fim - 14), (9, 0, fim - 21), (8.5, 0, fim - 29), (0, 0, fim - 33), (-8, 0, fim - 28), (-10, 0, fim - 19)], 5)
    m = len(gancho) - 1
    tubo(bm, gancho, [2.0 if i < m * 0.75 else max(0.12, 2.0 * (1 - (i / m - 0.75) / 0.25)) for i in range(m + 1)], 12)
    return objeto("SM_Corrente", bm, [M("FerroVelho", (0.16, 0.055, 0.025), 0.55, 0.72)], 50.0, cenario=True)


def raizes():
    bm, sorte = bmesh.new(), random.Random(41)
    for k in range(11):         # sobem em volta do pé e se fecham como uma garra, girando
        a = 2 * math.pi * k / 11 + sorte.uniform(-0.2, 0.2)
        fora, alto, vira = sorte.uniform(46, 68), sorte.uniform(34, 62), sorte.uniform(0.6, 1.3) * (1 if k % 3 else -1)
        p = lambda r, z, g: (r * math.cos(a + g), r * math.sin(a + g), z)
        pts = curva([p(fora + 26, -14, 0), p(fora, 1, 0.05), p(fora * 0.80, alto * 0.55, vira * 0.2), p(fora * 0.52, alto * 0.98, vira * 0.45), p(18, alto, vira * 0.8), p(12, alto * 0.72, vira * 1.5)], 6)
        tubo(bm, pts, torcido(pts, sorte.uniform(4.2, 6.6), 0.5, sorte), 9)
        for i in (8, 14, 20):   # radículas
            b = Vector(pts[i])
            d = Vector((sorte.uniform(-1, 1), sorte.uniform(-1, 1), sorte.uniform(0.1, 1))).normalized()
            q = curva([b, b + d * 6, b + d * 11 + Vector((0, 0, -3)), b + d * 16 + Vector((sorte.uniform(-3, 3), sorte.uniform(-3, 3), -6))], 3)
            tubo(bm, q, torcido(q, 1.5, 0.2, sorte), 6)
    for k in range(16):         # a terra que levantou
        a, r = sorte.uniform(0, 6.28), sorte.uniform(44, 86)
        tb = bmesh.new()
        bmesh.ops.create_icosphere(tb, subdivisions=2, radius=sorte.uniform(4, 10) * CM)
        s = Vector((sorte.uniform(0, 50), 0, 0))
        for v in tb.verts:
            v.co *= 1 + 0.55 * noise.noise(v.co * 16 + s)
        juntar(bm, tb, lugar(r * math.cos(a), r * math.sin(a), 0), 1)
    return objeto("SM_Raizes", bm, [M("CascaDeRaiz", (0.10, 0.058, 0.030), 0, 0.9), M("Terra", (0.055, 0.036, 0.022), 0, 1.0)], 50.0, cenario=True)


CORES = (("VidroAzul", (0.02, 0.10, 0.42)), ("VidroVerde", (0.01, 0.30, 0.12)), ("VidroAmbar", (0.65, 0.27, 0.02)), ("VidroVinho", (0.32, 0.01, 0.03)))


def vitral(quebrado):
    """Uma flor de lótus de vidro, em pé no plano XZ, de 260 cm: o zero é o meio dela."""
    bm, sorte = bmesh.new(), random.Random(53)
    R, chumbo, aro = 112.0, 5, 4
    n = 72
    for i in range(24):         # o aro de pedra, em 24 aduelas
        a = 2 * math.pi * (i + 0.5) / 24
        caixa(bm, (2 * math.pi * 121 / 24 - 0.8, 30, 19 + sorte.uniform(-0.6, 0.6)), Matrix.Rotation(-a, 4, "Y") @ lugar(0, 0, 111.5), 1.4, aro, 2)
    faixas = ((0, 22, 8, 2), (22, 60, 8, 0), (60, 92, 16, 3), (92, R, 16, 1))
    raio_em = lambda r, u, petala: r * (1 + petala * 0.13 * math.cos(2 * math.pi * u))

    def ponto(r, a, y=0.0):
        return (r * math.sin(a), y, r * math.cos(a))
    fora = lambda r, k: r if r in (0, R) else r * (1 + 0.10 * math.cos(8 * k))
    for f, (r0, r1, gomos, cor) in enumerate(faixas):
        for g in range(gomos):
            a0, a1 = 2 * math.pi * g / gomos, 2 * math.pi * (g + 1) / gomos
            inteiro = not quebrado or (r1 == R and sorte.random() < 0.45)
            m = 10
            borda = [ponto(fora(r1, a0 + (a1 - a0) * i / m), a0 + (a1 - a0) * i / m) for i in range(m + 1)]
            borda += [ponto(fora(r0, a1 + (a0 - a1) * i / m), a1 + (a0 - a1) * i / m) for i in range(m + 1)] if r0 else [(0, 0, 0)]
            if inteiro:
                qual = (cor + (g % 2) * 2) % 4 if f in (1, 2) else cor
                if quebrado:        # sobra um dente de vidro preso no aro
                    am = (a0 + a1) / 2 + sorte.uniform(-0.06, 0.06)
                    borda = [ponto(R, a0 + 0.02), ponto(R, a1 - 0.02), ponto(sorte.uniform(93, 102), am)]
                bm.faces.new([bm.verts.new(Vector((x, 0.5, z)) * CM) for x, _, z in borda]).material_index = qual
                bm.faces.new([bm.verts.new(Vector((x, -0.5, z)) * CM) for x, _, z in reversed(borda)]).material_index = qual
            if r1 == R or not quebrado or sorte.random() < 0.25:         # o chumbo entre os gomos
                a, b = ponto(fora(r0, a0), a0), ponto(fora(r1, a0), a0)
                fim = b if not quebrado else ponto(R - sorte.uniform(6, 18), a0 + sorte.uniform(-0.05, 0.05))
                ini = a if not quebrado else ponto(R, a0)
                torto = 0 if not quebrado else sorte.uniform(-9, 9)
                pts = curva([ini, tuple((p + q) / 2 + (torto * 0.5 if j == 1 else 0) for j, (p, q) in enumerate(zip(ini, fim))), (fim[0], fim[1] + torto, fim[2])], 3)
                tubo(bm, pts, [1.15] * len(pts), 6, 5)
        if not quebrado and r1 != R:
            tubo(bm, [ponto(fora(r1, 2 * math.pi * i / n), 2 * math.pi * i / n) for i in range(n + 1)], [1.35] * (n + 1), 6, 5)
    return objeto("SM_VitralVazio" if quebrado else "SM_Vitral", bm, [M(c, cor, 0, 0.12) for c, cor in CORES] + [M("Pedra", (0.16, 0.155, 0.15), 0, 0.85), M("Chumbo", (0.09, 0.09, 0.10), 0.8, 0.5)], 30.0, cenario=True)


def caco():
    bm = bmesh.new()
    p = [(-5, -2.6), (3.8, -4.1), (6.0, 1.2), (-0.8, 5.2)]
    a, b = ([bm.verts.new(Vector((x, y, z)) * CM) for x, y in p] for z in (-0.25, 0.25))
    bm.faces.new(b)
    bm.faces.new(a[::-1])
    for i in range(4):
        bm.faces.new([a[i], a[(i + 1) % 4], b[(i + 1) % 4], b[i]])
    return objeto("SM_Caco", bm, [M("VidroAzul", CORES[0][1], 0, 0.12)], 0)


entregar([(lanca(), ((30, 10, 1.6),)), (estacas(), ((50, 18, 1.9), (0, 20, 1.9))), (espetos(), ((25, 22, 2.2),)), (tronco(), ((35, 18, 1.7),)), (corrente(), ((25, 5, 1.9),)),
          (raizes(), ((20, 30, 2.1),)), (vitral(False), ((12, 5, 1.9),)), (vitral(True), ((12, 5, 1.9),)), (caco(), ())], "Pecas")

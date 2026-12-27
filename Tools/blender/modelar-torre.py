# PUNHOS DE SHAOLIN — a Torre do Feiticeiro (fase 4), feita de contas no Blender (sem asset de ninguém): o penhasco, a ponte e os terraços da
# planta_da_torre.py, já no lugar do mapa, os selos da porta, a galeria, o alto e o céu da tempestade. Usa a oficina do modelar-templo.py.
# Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/modelar-torre.py -- [pasta das fotos [só estas]]
# Escreve os FBX em Art/Torre/ (fora do Git).
import importlib.util
import math
import os
import random
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector, noise

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [AQUI, os.path.dirname(AQUI)]
import planta_da_torre as planta
from oficina import CM, SO_ESTAS, caixa, curva, entregar, girado, juntar, lugar, tubo

spec = importlib.util.spec_from_file_location("templo", os.path.join(AQUI, "modelar-templo.py"))
templo = importlib.util.module_from_spec(spec)
spec.loader.exec_module(templo)
templo.CORES.update(Rocha=((0.050, 0.052, 0.060), 0.0, 0.8), Piso=((0.13, 0.13, 0.145), 0.0, 0.45), PedraEscura=((0.075, 0.075, 0.088), 0.0, 0.7), Cinabrio=((0.9, 0.10, 0.03), 0.0, 0.6),
                    Verde=((0.15, 1.0, 0.32), 0.0, 0.8), Nuvem=((0.10, 0.12, 0.17), 0.0, 1.0), Chuva=((0.5, 0.6, 0.8), 0.0, 1.0),
                    VidroA=((0.95, 0.50, 0.12), 0.0, 0.3), VidroB=((0.85, 0.08, 0.10), 0.0, 0.3), VidroC=((0.18, 0.35, 0.95), 0.0, 0.3), VidroD=((0.12, 0.75, 0.40), 0.0, 0.3))
RAIO_DA_JANELA, ALTO_DA_JANELA = 122.0, 170.0
em_pe = Matrix.Rotation(math.pi / 2, 4, "X")            # o torno deitado: a frente vira -Y


def no_blender(eixo, lado, z):
    x, y = planta.no_mapa(eixo, lado)
    return Vector((x, -y, z)) * CM


def para_cima(o):
    """Um pano aberto não tem lado de fora: o acerto das normais às vezes o vira para baixo."""
    if sum(p.normal.z * p.area for p in o.data.polygons) < 0:
        o.data.flip_normals()
    return o


# ── O chão ──────────────────────────────────────────────────────────────────────────────
def penhasco():
    bm = bmesh.new()
    lados, l = [], -2600.0
    while l < 1300:
        lados.append(l)
        l += 30 if -800 < l < 700 else 75
    passos = int((planta.PENHASCO - planta.ANTES) / 32)
    eixos = [planta.ANTES + (planta.PENHASCO - planta.ANTES) * k / passos for k in range(passos + 1)]

    def ponto(e, l):
        z = planta.chao(e, l)
        p = no_blender(e, l, z)
        bruto = planta.macio(20, 240, abs(z - planta.altura(e)))
        if bruto:
            q = Vector((p.x * 0.42, p.y * 0.42, p.z * 0.30))
            camada = round(noise.noise(q * 1.7) * 3) / 3
            p += Vector((noise.noise(q + Vector((9, 0, 0))), noise.noise(q + Vector((0, 9, 0))) * 1.5 + 0.8 * camada, 0.5 * noise.noise(q * 2))) * bruto * 1.2
        return p
    pontos = [[bm.verts.new(ponto(e, l)) for l in lados] for e in eixos]
    for i in range(passos):
        for j in range(len(lados) - 1):
            f = bm.faces.new([pontos[i][j], pontos[i + 1][j], pontos[i + 1][j + 1], pontos[i][j + 1]])
            # O caminho de lajes, comido na beira.
            if abs(lados[j]) < 330 + 90 * noise.noise(Vector((eixos[i] / 90, lados[j] / 200, 3))) and eixos[i] > -300:
                f.material_index = 1
    return para_cima(templo.feito("SM_Penhasco", bm, "Rocha", "Piso", liso=28))


def piso(nome, de, ate, fundo, degraus=False, quebrada=False):
    """De beira a beira, com a parede que desce. Nos degraus cada fileira é plana e tem o espelho dela."""
    bm = bmesh.new()
    n = max(1, round((ate - de) / 25))
    passo, colunas = (ate - de) / n, 24
    sorte = random.Random(int(de))

    def fileira(e, z):
        b = planta.beira(e)
        return [bm.verts.new(no_blender(e, -b + (b + planta.DIREITA) * j / colunas, z)) for j in range(colunas + 1)]
    filas = []
    for k in range(n):
        a, b = de + passo * k, de + passo * (k + 1)
        if degraus:
            z = planta.altura((a + b) / 2)
            filas += [fileira(a, z), fileira(b, z)]
        else:
            filas += ([fileira(a, planta.altura(a))] if not filas else []) + [fileira(b, planta.altura(b))]
    for p, q in zip(filas, filas[1:]):
        for j in range(colunas):
            bm.faces.new([p[j], q[j], q[j + 1], p[j + 1]]).material_index = 0
    fila_do_lado = {0: [f[0] for f in filas], colunas: [f[-1] for f in filas]}
    for j, borda in fila_do_lado.items():
        baixo = []
        for k, v in enumerate(borda):
            if k and (v.co - borda[k - 1].co).xy.length < 1e-5:           # o espelho do degrau: a mesma coluna
                baixo.append(baixo[-1])
                continue
            c = v.co.copy()
            c.z -= (fundo + (sorte.uniform(-30, 30) if quebrada else 0)) * CM
            if quebrada and j == 0:                                       # o que sobrou por baixo recua
                c += (borda[k].co - filas[k][-1].co).normalized() * -sorte.uniform(20, 70) * CM
            baixo.append(bm.verts.new(c))
        for k in range(len(borda) - 1):
            cantos = [borda[k], borda[k + 1], baixo[k + 1], baixo[k]]
            cantos = [c for i, c in enumerate(cantos) if c not in cantos[:i]]
            bm.faces.new(cantos).material_index = 1
    for fila in (filas[0], filas[-1]):                                    # as duas testas
        a, b = fila[0], fila[-1]
        bm.faces.new([a, *fila[1:-1], b, *[bm.verts.new(v.co - Vector((0, 0, fundo * CM))) for v in (b, a)]]).material_index = 1
    o = templo.feito(nome, bm, "Piso", "PedraEscura", liso=20)
    cima = sum(p.normal.z * p.area for p in o.data.polygons if p.material_index == 0)
    if cima < 0:
        o.data.flip_normals()
    return o


PISOS = {"SM_PisoDaPonte": (planta.PENHASCO, 3480, 105, False, True), "SM_PisoDaPorta": (3480, 4640, 2600, False, False), "SM_PisoDaGaleria": (4640, planta.ESCADA, 2600, False, False),
         "SM_PisoDaEscada": (planta.ESCADA, planta.TERRACO + 50, 2600, True, False), "SM_PisoDoTerraco": (planta.TERRACO + 50, planta.DEPOIS, 2600, False, False)}


# ── A ponte e os parapeitos ─────────────────────────────────────────────────────────────────
def lascar(bm, forca, escala=30.0):
    for v in bm.verts:
        p = v.co / CM
        v.co += noise.noise_vector(p / escala) * forca * CM


def parapeito(partido):
    """250 cm ao longo de x, 92 de alto: dois pilaretes e um painel vazado de lótus. A frente é -Y."""
    bm = bmesh.new()
    for x in (-118, 118):
        if partido and x > 0:
            continue
        caixa(bm, (26, 30, 84), lugar(x, 0, 0), 2.5)
        girado(bm, [(0, 0), (12, 0), (15, 5), (11, 13), (5, 19), (0, 22)], lugar(x, 0, 84), 12)
    if not partido:
        caixa(bm, (212, 20, 12), lugar(0, 0, 64), 3)
        caixa(bm, (212, 16, 20), lugar(0, 0, 0), 2)
        for k in range(5):
            caixa(bm, (13, 11, 46), lugar(-80 + 40 * k, 0, 19), 2)
    else:
        caixa(bm, (96, 16, 20), lugar(-58, 0, 0), 2)
        caixa(bm, (52, 20, 12), lugar(-80, 0, 64), 3)
        caixa(bm, (13, 11, 46), lugar(-80, 0, 19), 2)
        caixa(bm, (13, 11, 25), lugar(-40, 0, 19), 3)
        caixa(bm, (70, 19, 12), lugar(35, 24, 1, 34, 6), 3)
        caixa(bm, (24, 28, 30), lugar(104, 4, 0, 14), 6)
    lascar(bm, 1.6 if partido else 0.6)
    return templo.feito("SM_ParapeitoPartido" if partido else "SM_ParapeitoDaTorre", bm, "PedraEscura", liso=30)


def pilar_da_ponte():
    """Sobe do mar de nuvens. O zero é o alto."""
    bm = bmesh.new()
    for k in range(8):
        z = -300 * (k + 1)
        g = 1 + 0.05 * k
        caixa(bm, (150 * g, 300 * g, 292), lugar(0, 0, z), 9)
    caixa(bm, (230, 420, 60), lugar(0, 0, -62), 8)
    lascar(bm, 6, 70)
    return templo.feito("SM_PilarDaPonte", bm, "PedraEscura", liso=30)


# ── A porta e os selos ───────────────────────────────────────────────────────────────────────────
def folha_da_porta():
    """A laje que tapa o caminho, de beira a beira (y), 3 m de alto; é também o que fecha a galeria."""
    bm = bmesh.new()
    PEDRA, CINABRIO = 0, 1
    caixa(bm, (34, 1140, 320), lugar(0, 0, -20), 3, PEDRA)
    for z, alto in ((-20, 46), (262, 38)):
        caixa(bm, (50, 1144, alto), lugar(0, 0, z), 4, PEDRA)
    for k in range(5):
        caixa(bm, (48, 34, 250), lugar(0, -480 + 240 * k, 20), 4, PEDRA)
    for lado in (-1, 1):                                                  # as letras do lacre, que descem entre os selos
        sorte = random.Random(3 + lado)
        for k in range(5):
            for j in range(6):
                y, z = -480 + 240 * k, 52 + 32 * j
                caixa(bm, (3, 15, 3.2), lugar(lado * 24, y, z), 0.6, CINABRIO)
                caixa(bm, (3, 3.2, 17), lugar(lado * 24, y + sorte.choice((-6, 0, 6)), z - 9), 0.6, CINABRIO)
                if sorte.random() < 0.6:
                    caixa(bm, (3, 11, 3), lugar(lado * 24, y, z + 9), 0.6, CINABRIO)
    return templo.feito("SM_FolhaDaPorta", bm, "PedraEscura", "Cinabrio", liso=30)


def pedra_do_selo():
    """Um disco de pedra de 1,6 m, com oito pétalas na borda. O zero é o meio; a frente, -Y."""
    bm = bmesh.new()
    girado(bm, [(0, -20), (70, -20), (74, -14), (74, 8), (69, 13), (62, 13), (60, 8), (0, 8)], em_pe, 56, 0)
    for k in range(8):
        a = 2 * math.pi * (k + 0.5) / 8
        caixa(bm, (40, 24, 15), Matrix.Rotation(-a, 4, "Y") @ lugar(0, 0, 70), 5, 0, 2)
    lascar(bm, 0.8)
    return templo.feito("SM_SeloDaPorta", bm, "PedraEscura", liso=32)


def aro_do_selo():
    bm = bmesh.new()
    tubo(bm, [(65.5 * math.cos(a), -14, 65.5 * math.sin(a)) for a in (2 * math.pi * i / 56 for i in range(57))], [2.6] * 57, 8, 0)
    return templo.feito("SM_AroDoSelo", bm, "Cinabrio", liso=60)


def desenho(n):
    """O golpe que o selo pede, em relevo: um punho, um pé, alguém jogado, uma chama."""
    bm = bmesh.new()
    y = -13

    def bola(x, z, rx, rz, ry=7.0, giro=0.0):
        tb = bmesh.new()
        bmesh.ops.create_icosphere(tb, subdivisions=3, radius=CM)
        juntar(bm, tb, lugar(x, y, z, 0, 0, giro) @ Matrix.Diagonal((rx, ry, rz, 1)), 0)
    if n == 0:                                                            # o punho, de frente
        for k, alto in enumerate((26, 29, 27, 22)):
            caixa(bm, (17, 14, alto), lugar(-27 + 18 * k, y, 0), 5, 0, 3)
        for k in range(4):
            caixa(bm, (17, 11, 22), lugar(-27 + 18 * k, y, -24), 5, 0, 3)
        caixa(bm, (56, 17, 17), lugar(-6, y, -34, 0, 0, 10), 6, 0, 3)
    elif n == 1:                                                          # a sola do pé
        bola(-2, -30, 14, 17)
        bola(2, -4, 11, 24, 5.5)
        bola(1, 18, 21, 17)
        for k, (x, z, r) in enumerate(((-15, 42, 8.5), (-1, 46, 6), (10, 44, 5.4), (19, 39, 4.8), (26, 32, 4.2))):
            bola(x, z, r, r * 1.15, 5.5)
    elif n == 2:                                                          # um corpo no ar, de costas, e o rastro dele
        bola(26, 21, 9, 9)
        tubo(bm, [(17, y, 14), (0, y, 5), (-14, y, 5)], [9, 8.5, 8], 12, 0)
        for pontos in (((14, 15), (24, 0), (38, -4)), ((12, 10), (4, -12), (12, -26)), ((-14, 6), (-30, 14), (-44, 6)), ((-13, 3), (-26, -8), (-42, -14))):
            tubo(bm, [(x, y, z) for x, z in pontos], [5, 4.4, 3.4], 9, 0)
        for r in (34, 44):
            tubo(bm, [(-6 + r * math.cos(a) * 1.05, y, 10 + r * math.sin(a)) for a in (math.radians(100 + 6 * i) for i in range(9))], [0.6] + [2.0] * 7 + [0.5], 7, 0)
    else:                                                                 # a chama
        for x0, alto, grosso, torce in ((0, 88, 17, 9), (-22, 50, 10, -8), (22, 58, 11, 8)):
            linha = [(x0 + torce * math.sin(3.6 * i / 14), y, -40 + alto * i / 14) for i in range(15)]
            tubo(bm, linha, [0.5 + grosso * math.sin(math.pi * (0.16 + 0.84 * i / 14)) ** 1.1 for i in range(15)], 12, 0, 0.5)
    return templo.feito("SM_Desenho_%d" % n, bm, "Cinabrio", liso=60)


def coluna(nome, alto, largo, capitel=True, partida=False):
    bm = bmesh.new()
    caixa(bm, (largo + 26, largo + 26, 44), lugar(0, 0, -6), 5)
    caixa(bm, (largo + 12, largo + 12, 22), lugar(0, 0, 38), 4)
    z, k = 60.0, 0
    while z < alto:
        h = min(118, alto - z)
        caixa(bm, (largo - (k % 2) * 3, largo - (k % 2) * 3, h - 1.5), lugar(0, 0, z), 4)
        z, k = z + h, k + 1
    if capitel:
        for i, (g, h) in enumerate(((14, 22), (40, 26), (66, 20))):
            caixa(bm, (largo + g, largo + g, h), lugar(0, 0, alto + sum((22, 26, 20)[:i])), 4)
    if partida:
        for v in bm.verts:
            p = v.co / CM
            if p.z > alto - 60:
                v.co.z = min(v.co.z, (alto - 34 + 0.35 * p.x + 14 * noise.noise(Vector((p.x / 19, p.y / 19, 1)))) * CM)
    lascar(bm, 1.6, 40)
    return templo.feito(nome, bm, "PedraEscura", liso=30)


# ── A galeria ────────────────────────────────────────────────────────────────────────────
def parede_com_janela(nome, largo, alto, raio, meio, sobra=0.0, ogiva=False):
    """Uma parede ao longo de x com um vão. A frente é -Y; `sobra` desce abaixo do zero."""
    bm = bmesh.new()
    n = 48
    # Em volta do vão, da borda dele até a borda da parede.
    def vao(a):
        c, s = math.cos(a), math.sin(a)
        if not ogiva:
            return raio * c, meio + raio * s
        return raio * 0.62 * c, meio + (raio * 1.9 * s if s > 0 else raio * 1.0 * s) * (1 - 0.25 * abs(c) * (s > 0))

    def borda(a):
        c, s = math.cos(a), math.sin(a)
        baixo, cima = -sobra - meio, alto - meio
        t = min(largo / 2 / abs(c) if abs(c) > 1e-6 else 1e9, (cima / s if s > 1e-6 else baixo / s if s < -1e-6 else 1e9))
        return t * c, meio + t * s
    angulos = sorted({2 * math.pi * i / n for i in range(n)} | {math.atan2(z, x) % (2 * math.pi) for x in (-largo / 2, largo / 2) for z in (-sobra - meio, alto - meio)})
    aneis = []
    for y in (-24, 24):
        aneis.append(([bm.verts.new(Vector((vao(a)[0], y, vao(a)[1])) * CM) for a in angulos], [bm.verts.new(Vector((borda(a)[0], y, borda(a)[1])) * CM) for a in angulos]))
    m = len(angulos)
    for i in range(m):
        j = (i + 1) % m
        for (d, f), vira in zip(aneis, (False, True)):
            c = [d[i], f[i], f[j], d[j]]
            bm.faces.new(c[::-1] if vira else c)
        bm.faces.new([aneis[0][0][i], aneis[0][0][j], aneis[1][0][j], aneis[1][0][i]])
        bm.faces.new([aneis[0][1][i], aneis[1][1][i], aneis[1][1][j], aneis[0][1][j]])
    # As juntas das pedras, salientes, e a cornija.
    for z in (0, 44):
        caixa(bm, (largo, 62 - z * 0.3, 40), lugar(0, 0, z), 4)
    caixa(bm, (largo, 78, 26), lugar(0, 0, alto - 30), 4)
    caixa(bm, (largo, 62, 20), lugar(0, 0, alto - 52), 4)
    if not ogiva:
        for i in range(20):
            a = 2 * math.pi * (i + 0.5) / 20
            caixa(bm, (2 * math.pi * 152 / 20 - 1.2, 60, 26), Matrix.Translation(Vector((0, 0, meio)) * CM) @ Matrix.Rotation(-a, 4, "Y") @ lugar(0, 0, 130), 3)
    return templo.feito(nome, bm, "PedraEscura", liso=30)


def vitral():
    """Uma roda de vidro de oito pétalas, com o chumbo. O zero é o meio; a frente, -Y."""
    bm = bmesh.new()
    CHUMBO = 4
    faixas = ((0, 20, 8, 0), (20, 58, 8, 1), (58, 88, 16, 2), (88, RAIO_DA_JANELA, 16, 3))
    for f, (r0, r1, gomos, cor) in enumerate(faixas):
        for g in range(gomos):
            a0, a1 = 2 * math.pi * g / gomos, 2 * math.pi * (g + 1) / gomos
            volta = lambda r, a, b: [(r * math.sin(a + (b - a) * i / 8), r * math.cos(a + (b - a) * i / 8)) for i in range(9)]
            pts = volta(r1, a0, a1) + (volta(r0, a1, a0) if r0 else [(0, 0)])
            for y, vira in ((-0.6, False), (0.6, True)):
                vs = [bm.verts.new(Vector((x, y, z)) * CM) for x, z in (pts[::-1] if vira else pts)]
                bm.faces.new(vs).material_index = (cor + (g % 2) * (2 if f in (1, 2) else 0)) % 4
            tubo(bm, [(r0 * math.sin(a0), 0, r0 * math.cos(a0)), (r1 * math.sin(a0), 0, r1 * math.cos(a0))], [2.2, 2.2], 6, CHUMBO)
        tubo(bm, [(r1 * math.cos(a), 0, r1 * math.sin(a)) for a in (2 * math.pi * i / 48 for i in range(49))], [2.8] * 49, 6, CHUMBO)
    return templo.feito("SM_Vitral", bm, "VidroA", "VidroB", "VidroC", "VidroD", "Ferro", liso=30)


# ── O alto da torre ────────────────────────────────────────────────────────────────────────────
def obelisco():
    """6 m, com uma veia de luz verde em cada face."""
    bm = bmesh.new()
    PEDRA, VERDE = 0, 1
    caixa(bm, (170, 170, 60), lugar(), 7, PEDRA)
    caixa(bm, (130, 130, 34), lugar(0, 0, 60), 5, PEDRA)
    tb = bmesh.new()
    bmesh.ops.create_cone(tb, cap_ends=True, segments=4, radius1=66 * CM, radius2=40 * CM, depth=470 * CM, matrix=Matrix.Translation((0, 0, 329 * CM)) @ Matrix.Rotation(math.pi / 4, 4, "Z"))
    bmesh.ops.create_cone(tb, cap_ends=True, segments=4, radius1=40 * CM, radius2=0, depth=66 * CM, matrix=Matrix.Translation((0, 0, 597 * CM)) @ Matrix.Rotation(math.pi / 4, 4, "Z"))
    juntar(bm, tb, None, PEDRA)
    sorte = random.Random(6)
    for k in range(4):
        gira = Matrix.Rotation(math.pi / 2 * k, 4, "Z")
        for j in range(9):
            z = 140 + 46 * j
            r = 46.7 - 18.4 * (z - 94) / 470
            caixa(bm, (sorte.uniform(20, 34), 5, 4), gira @ lugar(0, -r, z), 0.6, VERDE)
            caixa(bm, (4, 5, 30), gira @ lugar(sorte.choice((-8, 0, 8)), -r + 1.5, z + 4), 0.6, VERDE)
    lascar(bm, 1.2, 40)
    return templo.feito("SM_Obelisco", bm, "PedraEscura", "Verde", liso=30)


def circulo():
    """Os anéis riscados no chão do terraço, 9 m de lado a lado."""
    bm = bmesh.new()

    def anel(r0, r1, n=96):
        a = [[bm.verts.new(Vector((r * math.cos(t), r * math.sin(t), 0)) * CM) for t in (2 * math.pi * i / n for i in range(n))] for r in (r0, r1)]
        for i in range(n):
            j = (i + 1) % n
            bm.faces.new([a[0][i], a[1][i], a[1][j], a[0][j]])
    for r in (250, 262, 330, 432, 446):
        anel(r, r + (9 if r in (250, 432) else 4))
    def fita(pontos, meia=3.0):
        ant = None
        for i, p in enumerate(pontos):
            d = (pontos[min(i + 1, len(pontos) - 1)] - pontos[max(i - 1, 0)]).normalized().cross(Vector((0, 0, 1))) * meia
            par = [bm.verts.new((p - d) * CM), bm.verts.new((p + d) * CM)]
            if ant:
                bm.faces.new([ant[0], par[0], par[1], ant[1]])
            ant = par
    for k in range(5):                                                    # cinco pétalas, uma por elemento, e o miolo onde elas se encontram
        gira = Matrix.Rotation(2 * math.pi * k / 5, 4, "Z")
        for lado in (-1, 1):
            fita([gira @ Vector((40 + 208 * i / 20, lado * 74 * math.sin(math.pi * i / 20) ** 0.8, 0)) for i in range(21)])
            fita([gira @ Vector((90 + 100 * i / 14, lado * 30 * math.sin(math.pi * i / 14), 0)) for i in range(15)], 1.8)
        fita([gira @ Vector((296 + 26 * math.cos(2 * math.pi * i / 24), 26 * math.sin(2 * math.pi * i / 24), 0)) for i in range(25)], 2.0)
    sorte = random.Random(9)
    for k in range(30):
        gira = Matrix.Rotation(2 * math.pi * k / 30, 4, "Z")
        for x, y, lx, ly in ((378, -9, 34, 4), (394, 8, 4, 26), (362, 9, 4, sorte.uniform(12, 30)), (384, 14, 26, 4)):
            vs = [bm.verts.new(gira @ (Vector((x + sx * lx / 2, y + sy * ly / 2, 0)) * CM)) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
            bm.faces.new(vs)
    return para_cima(templo.feito("SM_CirculoDoRitual", bm, "Verde", liso=30))


def altar():
    """A Pedra do Sol e da Lua presa no meio do redemoinho: uma ilha de rocha com três garras de pedra."""
    bm = bmesh.new()
    ROCHA, PEDRA, VERDE = range(3)
    tb = bmesh.new()
    bmesh.ops.create_icosphere(tb, subdivisions=5, radius=1.0)
    for v in tb.verts:
        n = v.co.copy()
        r = 1 + 0.22 * noise.fractal(n * 1.8, 1.0, 2.0, 4)
        v.co = Vector((n.x * 300 * r, n.y * 260 * r, (min(n.z, 0.05) * 420 if n.z > 0 else n.z * 420 * (1 + 0.5 * (1 - math.hypot(n.x, n.y)))) * r)) * CM
    juntar(bm, tb, None, ROCHA)
    girado(bm, [(0, 0), (170, 0), (170, 26), (130, 30), (130, 52), (0, 52)], lugar(0, 0, 8), 8, PEDRA)
    for k in range(3):
        a = 2 * math.pi * k / 3 + 0.5
        c, s = math.cos(a), math.sin(a)
        tubo(bm, curva([Vector(p) for p in ((120 * c, 120 * s, 50), (180 * c, 180 * s, 190), (130 * c, 130 * s, 330), (46 * c, 46 * s, 380))], 5), [30 - 1.7 * i for i in range(16)], 7, PEDRA)
    tb = bmesh.new()
    bmesh.ops.create_icosphere(tb, subdivisions=2, radius=54 * CM)
    juntar(bm, tb, lugar(0, 0, 262) @ Matrix.Diagonal((1, 1, 1.35, 1)), VERDE)
    return templo.feito("SM_AltarDaPedra", bm, "Rocha", "PedraEscura", "Verde", liso=28)


def redemoinho():
    """O funil que puxa a noite: fitas torcidas que sobem 45 m e se abrem. O zero é a ponta de baixo."""
    bm = bmesh.new()
    for f in range(9):
        volta0, n = 2 * math.pi * f / 9, 60
        linhas = []
        for i in range(n + 1):
            t = i / n
            r, a, z = 90 + 1900 * t ** 2.1, volta0 + 5.2 * t ** 0.7, 4500 * t
            larga = 0.34 + 0.12 * math.sin(6 * t + f)
            linhas.append([bm.verts.new(Vector((r * math.cos(a + larga * k / 4), r * math.sin(a + larga * k / 4), z + 60 * math.sin(k * 0.8 + 9 * t))) * CM) for k in range(5)])
        for p, q in zip(linhas, linhas[1:]):
            for k in range(4):
                bm.faces.new([p[k], p[k + 1], q[k + 1], q[k]])
    return templo.feito("SM_Redemoinho", bm, "Verde", liso=80)


def corpo_da_torre():
    """A torre vista do penhasco: um fuste de oito lados em nove andares, cada um com o beiral dele e as janelas acesas."""
    bm = bmesh.new()
    PEDRA, TELHA, VERDE = range(3)
    z, r = 0.0, 1150.0
    girado(bm, [(0, -1200), (1500, -1200), (1300, -300), (r, 0), (0, 0)], Matrix(), 8, PEDRA)
    for andar in range(9):
        h = 620 - 34 * andar
        girado(bm, [(0, z), (r, z), (r - 40, z + h), (0, z + h)], Matrix(), 8, PEDRA)
        girado(bm, [(0, z + h - 60), (r - 30, z + h - 60), (r + 250, z + h - 24), (r + 262, z + h + 2), (r + 60, z + h + 86), (r - 90, z + h + 190), (0, z + h + 190)], Matrix(), 8, TELHA)
        for k in range(8):
            gira = Matrix.Rotation(2 * math.pi * (k + 0.5) / 8, 4, "Z")
            apotema = (r - 20) * math.cos(math.pi / 8)
            for y in (-0.42, 0, 0.42):
                caixa(bm, (16, 84, 210), gira @ lugar(apotema + 4, y * r * 0.55, z + 170), 0, VERDE)
                caixa(bm, (30, 12, 236), gira @ lugar(apotema + 4, y * r * 0.55, z + 158), 0, PEDRA)
            ponta = Vector(((r + 262) * math.cos(2 * math.pi * k / 8), (r + 262) * math.sin(2 * math.pi * k / 8), z + h))
            fora = Vector((ponta.x, ponta.y, 0)).normalized()
            tubo(bm, [ponta - fora * 150 + Vector((0, 0, 40)), ponta, ponta + fora * 70 + Vector((0, 0, 60)), ponta + fora * 95 + Vector((0, 0, 140))], [26, 22, 14, 2], 7, TELHA)
        z, r = z + h + 130, r - 96
    girado(bm, [(0, 0), (r + 40, 0), (r * 0.35, 330), (60, 700), (26, 1200), (0, 1500)], lugar(0, 0, z), 8, TELHA)
    return templo.feito("SM_CorpoDaTorre", bm, "PedraEscura", "Telha", "Verde", liso=25)


# ── O céu ──────────────────────────────────────────────────────────────────────────────────
def pico():
    """Uma ponta de montanha que fura as nuvens: 26 m de alto. O zero é o pé."""
    bm = bmesh.new()
    n, m = 72, 40
    aneis = []
    for j in range(m):
        t = j / m
        aneis.append([])
        for i in range(n):
            a = 2 * math.pi * i / n
            d = Vector((math.cos(a), math.sin(a), 0))
            crista = 1 + 0.42 * noise.fractal(Vector((d.x * 1.6, d.y * 1.6, t * 1.4)), 0.9, 2.1, 6)
            aneis[-1].append(bm.verts.new((d * 1500 * (1 - t) ** 1.25 * crista + Vector((90 * math.sin(4 * t), 0, 2600 * t))) * CM))
    topo = bm.verts.new(Vector((0, 0, 2640)) * CM)
    for p, q in zip(aneis, aneis[1:]):
        for i in range(n):
            bm.faces.new([p[i], p[(i + 1) % n], q[(i + 1) % n], q[i]])
    for i in range(n):
        bm.faces.new([aneis[-1][i], aneis[-1][(i + 1) % n], topo])
    return templo.feito("SM_Pico", bm, "Rocha", liso=22)


def ceu():
    """A abóbada das nuvens, 600 m de raio, virada para dentro."""
    bm = bmesh.new()
    bmesh.ops.create_uvsphere(bm, u_segments=48, v_segments=24, radius=60000 * CM)
    bmesh.ops.delete(bm, geom=[v for v in bm.verts if v.co.z < -9000 * CM], context="VERTS")
    return templo.feito("SM_CeuDeNuvens", bm, "Nuvem", liso=80)


def mar():
    """O mar de nuvens debaixo da torre: um pano de ondas macias, com 500 m."""
    bm = bmesh.new()
    n, lado = 150, 25000.0
    pontos = []
    for i in range(n + 1):
        pontos.append([])
        for j in range(n + 1):
            u, v = (2 * i / n - 1), (2 * j / n - 1)                       # mais fino no meio
            x, y = lado * u * abs(u) ** 0.6, lado * v * abs(v) ** 0.6
            q = Vector((x / 1500, y / 1500, 0))
            pontos[-1].append(bm.verts.new(Vector((x, y, 330 * abs(noise.fractal(q, 0.8, 2.0, 5)) + 260 * noise.noise(q * 0.35))) * CM))
    for i in range(n):
        for j in range(n):
            bm.faces.new([pontos[i][j], pontos[i + 1][j], pontos[i + 1][j + 1], pontos[i][j + 1]])
    return para_cima(templo.feito("SM_MarDeNuvens", bm, "Nuvem", liso=180))


def panos_de_chuva():
    """Quatro panos em volta da câmera. O UV corre: u em volta, v para baixo, em metros."""
    bm = bmesh.new()
    uv = bm.loops.layers.uv.new("UV")
    for c, r in enumerate((230, 420, 760, 1400)):
        n = 32
        for i in range(n):
            a, b = 2 * math.pi * i / n, 2 * math.pi * (i + 1) / n
            f = bm.faces.new([bm.verts.new(Vector((r * math.cos(t), r * math.sin(t), z)) * CM) for t, z in ((a, -900), (b, -900), (b, 900), (a, 900))])
            for l, (u, v) in zip(f.loops, ((i, 18), (i + 1, 18), (i + 1, 0), (i, 0))):
                l[uv].uv = (u / n * 2 * math.pi * r / 100 + 0.37 * c, v)
    return templo.feito("SM_PanosDeChuva", bm, "Chuva", liso=180)


PECAS = {"SM_Penhasco": (penhasco, ()), **{n: ((lambda n=n, d=d: piso(n, *d)), ()) for n, d in PISOS.items()},
         "SM_ParapeitoDaTorre": (lambda: parapeito(False), ((25, 14, 1.8),)), "SM_ParapeitoPartido": (lambda: parapeito(True), ((25, 14, 1.8),)), "SM_PilarDaPonte": (pilar_da_ponte, ()),
         "SM_FolhaDaPorta": (folha_da_porta, ((-60, 10, 1.4),)), "SM_SeloDaPorta": (pedra_do_selo, ((18, 8, 1.9),)), "SM_AroDoSelo": (aro_do_selo, ()),
         **{"SM_Desenho_%d" % n: ((lambda n=n: desenho(n)), ((0, 0, 2.2),)) for n in range(4)},
         "SM_PilastraDaPorta": (lambda: coluna("SM_PilastraDaPorta", 760, 170), ((25, 6, 1.6),)), "SM_TocoDaPorta": (lambda: coluna("SM_TocoDaPorta", 210, 150, False, True), ((25, 12, 1.8),)),
         "SM_PilastraDaTorre": (lambda: coluna("SM_PilastraDaTorre", 600, 78), ((25, 6, 1.6),)),
         "SM_ParedeDoVitral": (lambda: parede_com_janela("SM_ParedeDoVitral", 480, 560, RAIO_DA_JANELA, ALTO_DA_JANELA), ((20, 8, 1.7),)),
         "SM_ParedeDaEscada": (lambda: parede_com_janela("SM_ParedeDaEscada", 420, 700, 120, 300, 320, True), ((20, 8, 1.7),)), "SM_Vitral": (vitral, ((12, 5, 1.9),)),
         "SM_Obelisco": (obelisco, ((25, 6, 1.6),)), "SM_CirculoDoRitual": (circulo, ((0, 80, 1.6),)), "SM_AltarDaPedra": (altar, ((25, 10, 1.7),)), "SM_Redemoinho": (redemoinho, ()),
         "SM_CorpoDaTorre": (corpo_da_torre, ((25, -4, 1.6),)), "SM_Pico": (pico, ((25, 6, 1.6),)), "SM_CeuDeNuvens": (ceu, ()), "SM_MarDeNuvens": (mar, ()), "SM_PanosDeChuva": (panos_de_chuva, ())}

if __name__ == "__main__":
    entregar([(faz(), vistas) for nome, (faz, vistas) in PECAS.items() if not SO_ESTAS or nome in SO_ESTAS], "Torre")

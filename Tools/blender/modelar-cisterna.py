# PUNHOS DE SHAOLIN — a Cisterna dos Selos (fase 3), feita de contas no Blender (sem asset de ninguém): a caverna da planta_da_cisterna.py, já no
# lugar do mapa, a água das comportas e as peças que só esta fase usa. Usa os materiais e a oficina do modelar-templo.py.
# Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/modelar-cisterna.py -- [pasta das fotos [só estas]]
# Escreve os FBX em Art/Cisterna/ (fora do Git).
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
import planta_da_cisterna as planta
from oficina import CM, SO_ESTAS, caixa, curva, entregar, girado, lugar, tubo

spec = importlib.util.spec_from_file_location("templo", os.path.join(AQUI, "modelar-templo.py"))
templo = importlib.util.module_from_spec(spec)
spec.loader.exec_module(templo)
templo.CORES.update(Rocha=((0.060, 0.064, 0.072), 0.0, 0.85), Lodo=((0.022, 0.026, 0.020), 0.0, 0.25), Osso=((0.55, 0.47, 0.34), 0.0, 0.6),
                    AguaFunda=((0.004, 0.012, 0.020), 0.0, 0.05), Alma=((0.20, 0.55, 1.0), 0.0, 0.8), FerroVelho=((0.16, 0.055, 0.025), 0.55, 0.72))
PARTES = 6
LONGO = (planta.DEPOIS - planta.ANTES) / PARTES


def no_blender(eixo, lado, z):
    x, y = planta.no_mapa(eixo, lado)
    return Vector((x, -y, z)) * CM


def _lados():
    """Fino onde se pisa e na beira; mais largo longe."""
    lados, l = [], -3500.0
    while l < 1500:
        lados.append(l)
        l += 30 if -760 < l < 620 else 55 if l < 0 else 110
    return lados + [1500.0]


def para_cima(o):
    """Um pano aberto não tem lado de fora: o acerto das normais às vezes o vira para baixo, e aí ele não segura ninguém."""
    if sum(p.normal.z * p.area for p in o.data.polygons) < 0:
        o.data.flip_normals()
    return o


def caverna(n):
    bm, lados = bmesh.new(), _lados()
    passos = int(LONGO / 34)
    eixos = [planta.ANTES + LONGO * (n + k / passos) for k in range(passos + 1)]

    def ponto(e, l):
        z = planta.chao(e, l)
        p = no_blender(e, l, z)
        # A parede e o barranco ganham lascas; onde se pisa fica liso.
        bruto = planta.macio(20, 260, abs(z - planta.altura(e)))
        if bruto:
            q = Vector((p.x * 0.42, p.y * 0.42, p.z * 0.30))
            camada = round(noise.noise(q * 1.7) * 3) / 3
            p += Vector((noise.noise(q + Vector((9, 0, 0))), noise.noise(q + Vector((0, 9, 0))) * 1.5 + 0.8 * camada, 0.5 * noise.noise(q * 2))) * bruto * 1.15
        return p
    pontos = [[bm.verts.new(ponto(e, l)) for l in lados] for e in eixos]
    for i in range(passos):
        for j in range(len(lados) - 1):
            f = bm.faces.new([pontos[i][j], pontos[i + 1][j], pontos[i + 1][j + 1], pontos[i][j + 1]])
            e, l = eixos[i], lados[j]
            mancha = noise.noise(Vector((e / 190, l / 150, 2.0))) + 0.5 * noise.noise(Vector((e / 60, l / 55, 7.0)))
            if 4950 < e < 6050 and abs(l) < 900 and mancha > -0.35 or planta.chao(e, l) < planta.AGUA[2] + 20 and 3560 < e < 5060 and l < -400:
                f.material_index = 2
            elif abs(l) < 540:
                f.material_index = 1
    return para_cima(templo.feito("SM_Caverna_%d" % n, bm, "Rocha", "Pedra", "Lodo", liso=28))


def agua():
    """A flor d'água da cisterna, à altura zero da peça: a ponte a sobe e a desce."""
    bm = bmesh.new()
    a, b, _ = planta.AGUA
    linhas = []
    for k in range(41):
        e = a + (b - a) * k / 40
        linhas.append([bm.verts.new(no_blender(e, l, 0)) for l in (-2100, -1500, -1000, -500, 0, 600)])
    for p, q in zip(linhas, linhas[1:]):
        for i in range(5):
            bm.faces.new([p[i], p[i + 1], q[i + 1], q[i]])
    return para_cima(templo.feito("SM_AguaDaCisterna", bm, "AguaFunda", liso=60))


def estalagmite():
    """Três cones de pedra pingada, juntos no pé."""
    bm, sorte = bmesh.new(), random.Random(41)
    for x, y, alto, g in ((0, 0, 150, 26), (34, 14, 84, 19), (-26, 20, 58, 16)):
        n = 15
        eixo = [Vector((x + 5 * noise.noise(Vector((i * 0.4, x, 0))), y + 5 * noise.noise(Vector((i * 0.4, y, 5))), -14 + (alto + 14) * i / (n - 1))) for i in range(n)]
        tubo(bm, eixo, [g * (1 - i / (n - 1)) ** 0.75 * (1 + 0.13 * math.sin(i * 2.1 + x)) + 0.8 for i in range(n)], 14, 0)
    for v in bm.verts:
        p = v.co / CM
        v.co += Vector((p.x, p.y, 0)).normalized() * CM * 3.4 * noise.fractal(Vector((p.x / 13, p.y / 13, p.z / 34)), 1.0, 2.0, 3) if p.xy.length > 0.1 else Vector()
    return templo.feito("SM_Estalagmite", bm, "Rocha", liso=35)


def ossos():
    """O que sobrou de quem tentou sair: um crânio, costelas e ossos compridos, meio enterrados."""
    bm, sorte = bmesh.new(), random.Random(12)
    cranio = bmesh.new()
    bmesh.ops.create_icosphere(cranio, subdivisions=4, radius=1.0)
    for v in cranio.verts:
        n = v.co.copy()
        r = 1.0
        for ox in (-0.42, 0.42):                                          # as órbitas, o nariz e o queixo que falta
            r -= 0.42 * math.exp(-((n.x - ox) ** 2 + (n.z - 0.02) ** 2) / 0.045) * (n.y < 0)
        r -= 0.30 * math.exp(-(n.x ** 2 + (n.z + 0.34) ** 2) / 0.018) * (n.y < 0)
        v.co = Vector((n.x * 7.4 * r, n.y * 9.6 * r, max(-7.0, n.z * 8.6 * r))) * CM
    from oficina import juntar
    juntar(bm, cranio, lugar(-18, -14, 7.5, 24, -14, 16), 0)
    for k in range(6):                                                    # a caixa das costelas
        x = 6 + 6.5 * k
        for s in (-1, 1):
            tubo(bm, curva([Vector((x, 0, 3)), Vector((x + 1, s * 11, 9 - k * 0.6)), Vector((x + 2, s * 14, 1)), Vector((x + 2, s * 9, -4))], 4), [1.1] * 12 + [0.6], 6, 0)
    tubo(bm, [(0, 0, 3), (22, 1, 3.6), (46, -1, 2)], [2.0, 2.2, 1.6], 8, 0)
    for _ in range(9):
        a, x, y, c = sorte.uniform(0, 6.28), sorte.uniform(-55, 60), sorte.uniform(-38, 38), sorte.uniform(11, 21)
        d = Vector((math.cos(a), math.sin(a), sorte.uniform(-0.08, 0.12)))
        m = Vector((x, y, 2))
        tubo(bm, [m - d * c, m - d * c * 0.86, m, m + d * c * 0.86, m + d * c], [2.6, 1.5, 1.2, 1.5, 2.5], 7, 0)
    return templo.feito("SM_Ossos", bm, "Osso", liso=50)


def tumulo():
    """Uma arca de pedra com a tampa arrastada e partida; a luz sai de dentro."""
    bm = bmesh.new()
    PEDRA, ALMA, FERRO = range(3)
    caixa(bm, (250, 120, 16), lugar(0, 0, -4), 3, PEDRA)
    for y in (-46, 46):
        caixa(bm, (220, 14, 74), lugar(0, y, 12), 2, PEDRA)
    for x in (-103, 103):
        caixa(bm, (14, 92, 74), lugar(x, 0, 12), 2, PEDRA)
    caixa(bm, (190, 76, 5), lugar(0, 0, 34), 1, ALMA)
    caixa(bm, (128, 116, 15), lugar(-66, 14, 86, 7), 3, PEDRA)          # a metade que ficou em cima
    caixa(bm, (112, 114, 15), lugar(70, -100, 52, -12, 52), 3, PEDRA)   # a que escorregou para a frente
    for x in (-72, 0, 72):                                                 # o selo de cada mestre, na frente da arca
        girado(bm, [(0, 0), (17, 0), (17, 2.5), (13, 3.5), (12, 2), (0, 2)], lugar(x, -52, 50) @ Matrix.Rotation(math.pi / 2, 4, "X"), 24, FERRO)
    return templo.feito("SM_Tumulo", bm, "Pedra", "Alma", "FerroVelho", liso=30)


def alma():
    """Uma chama fria: três línguas torcidas em volta de um miolo. Não faz sombra; a luz é da planta."""
    bm = bmesh.new()
    for k, (alto, g) in enumerate(((62, 9), (46, 6), (38, 5))):
        a, n = 2.1 * k, 13
        linha = [Vector((math.cos(a + 0.25 * i) * (k > 0) * 9 * (1 - i / n), math.sin(a + 0.25 * i) * (k > 0) * 9 * (1 - i / n), alto * i / (n - 1))) for i in range(n)]
        tubo(bm, linha, [0.4 + g * math.sin(math.pi * min(1.0, 0.1 + 0.9 * i / (n - 1))) ** 1.2 * (1 - 0.55 * i / n) for i in range(n)], 10, 0)
    return templo.feito("SM_Alma", bm, "Alma", liso=80)


def pilar_partido():
    """Um pilar do tempo do selo, em tambores, com o alto quebrado; 12 m, para subir do vão."""
    bm, sorte = bmesh.new(), random.Random(9)
    z = 0.0
    for k in range(9):
        alto, r = sorte.uniform(112, 140), 74 - 2.2 * k
        girado(bm, [(0, 0), (r - 3, 0), (r, 4), (r, alto - 6), (r - 4, alto - 1), (0, alto - 1)], lugar(sorte.uniform(-3, 3), sorte.uniform(-3, 3), z, sorte.uniform(0, 6)), 28, 0)
        z += alto
    for v in bm.verts:
        p = v.co / CM
        if p.z > z - 190:                                                 # o alto partido, em rampa
            v.co.z = min(v.co.z, (z - 95 + 0.9 * p.x + 26 * noise.noise(Vector((p.x / 19, p.y / 19, 1)))) * CM)
        v.co += Vector((p.x, p.y, 0)) / 70 * CM * 4 * noise.fractal(Vector((p.x / 30, p.y / 30, p.z / 30)), 1.0, 2.0, 3)
    return templo.feito("SM_PilarPartido", bm, "Pedra", liso=30)


def comporta():
    """Uma boca de pedra na parede, com a folha de ferro que sobe e a roda que a move."""
    bm = bmesh.new()
    PEDRA, FERRO, LODO = range(3)
    for x in (-128, 128):
        caixa(bm, (56, 90, 400), lugar(x, 0, 0), 5, PEDRA)
        caixa(bm, (72, 104, 34), lugar(x, 0, 392), 4, PEDRA)
    caixa(bm, (350, 100, 62), lugar(0, 0, 424), 5, PEDRA)
    caixa(bm, (330, 118, 26), lugar(0, -8, -6), 4, PEDRA)
    caixa(bm, (204, 12, 300), lugar(0, -8, 16), 1, FERRO)
    for z in (40, 120, 200, 284):
        caixa(bm, (204, 9, 15), lugar(0, -17, z), 1.5, FERRO)
        for x in (-84, -42, 0, 42, 84):
            girado(bm, [(0, 5), (3, 4), (4.6, 0), (0, 0)], lugar(x, -21, z + 7.5) @ Matrix.Rotation(math.pi / 2, 4, "X"), 10, FERRO)
    aro = [(46 * math.cos(a), -58, 372 + 46 * math.sin(a)) for a in (2 * math.pi * i / 28 for i in range(29))]
    tubo(bm, aro, [5] * 29, 8, FERRO)
    for k in range(4):
        a = math.pi * k / 4
        tubo(bm, [(-46 * math.cos(a), -58, 372 - 46 * math.sin(a)), (46 * math.cos(a), -58, 372 + 46 * math.sin(a))], [3.4, 3.4], 7, FERRO)
    tubo(bm, [(0, -66, 372), (0, 0, 372)], [8, 8], 10, FERRO)
    for x in (-60, 25, 70):                                               # o limo que escorre
        tubo(bm, [(x, -15, 310), (x + 3, -20, 190), (x, -16, 60)], [3, 9, 2], 7, LODO)
    return templo.feito("SM_Comporta", bm, "Pedra", "FerroVelho", "Lodo", liso=35)


def roda():
    """A roda de ferro de uma comporta, à beira do caminho: bate-se nela e ela gira. O zero é o eixo; olha para o lado (y)."""
    bm = bmesh.new()
    aro = [(52 * math.cos(a), 0, 52 * math.sin(a)) for a in (2 * math.pi * i / 32 for i in range(33))]
    tubo(bm, aro, [5.5] * 33, 9, 0)
    tubo(bm, [(0.46 * x, y, 0.46 * z) for x, y, z in aro], [2.6] * 33, 7, 0)
    for k in range(3):
        a = math.pi * k / 3 + 0.2
        tubo(bm, [(-52 * math.cos(a), 0, -52 * math.sin(a)), (52 * math.cos(a), 0, 52 * math.sin(a))], [4, 4], 8, 0)
    for k in range(6):                                                    # os punhos, para fora do aro
        a = math.pi * k / 3 + 0.2
        tubo(bm, [(52 * math.cos(a), 0, 52 * math.sin(a)), (68 * math.cos(a), 0, 68 * math.sin(a))], [4.6, 3.6], 8, 0)
    tubo(bm, [(0, 16, 0), (0, -34, 0)], [11, 11], 14, 0)
    return templo.feito("SM_RodaDaComporta", bm, "FerroVelho", liso=45)


def pe_da_roda():
    """O pilar de pedra da roda, com a corrente que vai para baixo. O zero é o chão; a roda fica a 105 cm."""
    bm = bmesh.new()
    caixa(bm, (74, 62, 22), lugar(0, -52, 0), 4, 0)
    caixa(bm, (50, 40, 128), lugar(0, -54, 18), 4, 0)
    caixa(bm, (62, 50, 16), lugar(0, -54, 144), 4, 0)
    tubo(bm, [(0, -54, 105), (0, -30, 105)], [14, 14], 14, 1)
    for x in (-18, 18):
        tubo(bm, [(x, -30, 100), (x, -33, -30)], [2.4, 2.4], 6, 1)
    return templo.feito("SM_PeDaRoda", bm, "Pedra", "FerroVelho", liso=35)


def queda():
    """A queda-d'água de uma câmara cheia: um lençol com dobras, 3 m de alto e 1,8 de largo (x). O zero é o alto."""
    bm = bmesh.new()
    linhas = []
    for i in range(13):
        t = i / 12.0
        linhas.append([bm.verts.new(CM * Vector(((-90 + 180 * j / 16.0) * (1 - 0.12 * t), -26 * t ** 0.5 + 7 * math.sin(j * 1.9 + 3 * t) * t, -300 * t))) for j in range(17)])
    for p, q in zip(linhas, linhas[1:]):
        for j in range(16):
            bm.faces.new([p[j], p[j + 1], q[j + 1], q[j]])
    return templo.feito("SM_QuedaDagua", bm, "Alma", liso=70)


def porta():
    """A porta de ferro do fim da cisterna, de beira a beira, que segura a água e desce para o chão."""
    bm = bmesh.new()
    caixa(bm, (16, 1130, 300), lugar(0, 0, -20), 2, 0)
    for z in (20, 140, 252):
        caixa(bm, (26, 1130, 20), lugar(0, 0, z), 2, 0)
    for k in range(9):
        y = -540 + 135 * k
        caixa(bm, (24, 16, 300), lugar(0, y, -20), 2, 0)
        for z in (30, 150, 262):
            for d in (-13, 13):
                girado(bm, [(0, 7), (4, 5.5), (6, 0), (0, 0)], lugar(d, y, z) @ Matrix.Rotation(math.copysign(math.pi / 2, d), 4, "Y"), 10, 0)
    return templo.feito("SM_PortaDaCisterna", bm, "FerroVelho", liso=35)


def laje_da_beira():
    """Uma laje solta da beira, 3,1 m ao longo do caminho (x) e 2,8 m para o vão. O zero é o meio do tampo; a borda de fora (y negativo) é quebrada."""
    bm, sorte = bmesh.new(), random.Random(31)
    fora = [(-155 + 310 * k / 9.0, -118 - sorte.uniform(0, 34)) for k in range(10)]
    contorno = fora + [(155, 140), (-155, 140)]
    alto = [bm.verts.new(CM * Vector((x, y, 0))) for x, y in contorno]
    baixo = [bm.verts.new(CM * Vector((x * 0.93, y * 0.86, -58 + sorte.uniform(-9, 9)))) for x, y in contorno]
    bm.faces.new(alto).material_index = 0
    bm.faces.new(baixo[::-1]).material_index = 1
    for i in range(len(contorno)):
        j = (i + 1) % len(contorno)
        bm.faces.new([baixo[i], baixo[j], alto[j], alto[i]]).material_index = 1
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    return templo.feito("SM_LajeDaBeira", bm, "Pedra", "Rocha", liso=30)


def grade():
    """A grade que sobe do chão e fecha a sala, de beira a beira."""
    bm, sorte = bmesh.new(), random.Random(77)
    for k in range(27):
        y = -546 + 42 * k
        torto = sorte.uniform(-3, 3)
        tubo(bm, [(0, y, -20), (torto, y, 110), (0, y, 218), (0, y, 252)], [5.2, 5.0, 5.2, 0.4], 8, 0)
    for z in (36, 118, 200):
        caixa(bm, (9, 1130, 15), lugar(0, 0, z), 2, 0)
    for y in (-552, 552):
        caixa(bm, (26, 24, 262), lugar(0, y, -20), 3, 0)
    return templo.feito("SM_GradeDaCisterna", bm, "FerroVelho", liso=35)


def corrente_pendurada():
    """Corrente grossa que desce do escuro, 8,5 m, com um gancho vazio na ponta. O zero é o alto."""
    bm = bmesh.new()
    for k in range(27):
        z, deitado, pts = -31.0 * k, k % 2, []
        for i in range(17):
            a = 2 * math.pi * i / 16
            r, h = 10 * math.cos(a), 11 * (1 if math.sin(a) >= 0 else -1) + 10 * math.sin(a)
            pts.append((0 if deitado else r, r if deitado else 0, z - 20 + h))
        tubo(bm, pts, [3.3] * 17, 7, 0)
    fim = -31.0 * 26 - 40
    g = curva([Vector(p) for p in ((0, 0, fim), (0, 0, fim - 24), (22, 0, fim - 50), (20, 0, fim - 76), (-4, 0, fim - 86), (-26, 0, fim - 66), (-28, 0, fim - 46))], 5)
    tubo(bm, g, [5.5 if i < len(g) * 0.7 else 5.5 * (1 - (i / len(g) - 0.7) / 0.32) + 0.2 for i in range(len(g))], 10, 0)
    return templo.feito("SM_CorrentePendurada", bm, "FerroVelho", liso=50)


def rosto():
    """Um mestre do selo, de olhos fechados, saindo da pedra: 5 m de rosto. Dos olhos escorre a luz. A frente é -Y."""
    bm = bmesh.new()
    ROCHA, ALMA = 0, 1

    def monte(x, z, cx, cz, lx, lz):
        return math.exp(-((x - cx) / lx) ** 2 - ((z - cz) / lz) ** 2)

    def frente(x, z):
        """O quanto sai da parede, em cm; x e z em unidades do rosto (-1 a 1)."""
        r = (x / 0.80) ** 2 + (z / 1.02) ** 2
        f = 155 * max(0.0, 1 - r) ** 0.5
        ax = abs(x)
        f += 30 * monte(ax, z, 0.30, 0.36, 0.25, 0.09) + 16 * monte(ax, z, 0, 0.72, 0.5, 0.2)                        # a sobrancelha e a testa
        f -= 38 * monte(ax, z, 0.31, 0.17, 0.19, 0.12)                                                             # a órbita
        f += 24 * monte(ax, z, 0.31, 0.15, 0.13, 0.075) - 9 * monte(ax, z, 0.31, 0.085, 0.15, 0.016)                 # a pálpebra e o corte dela
        f += (54 * monte(x, 0, 0, 0, 0.085, 1) + 22 * monte(ax, 0, 0.11, 0, 0.07, 1)) * planta.macio(0.40, -0.12, z) * (1 - planta.macio(-0.15, -0.24, z)) if -0.24 < z < 0.4 else 0
        f += 20 * monte(ax, z, 0.46, -0.08, 0.16, 0.13)                                                            # a maçã do rosto
        f += 19 * monte(x, z, 0, -0.38, 0.23, 0.05) + 17 * monte(x, z, 0, -0.50, 0.19, 0.05) - 24 * monte(x, z, 0, -0.44, 0.24, 0.018)     # a boca
        f += 26 * monte(x, z, 0, -0.76, 0.20, 0.12)                                                                # o queixo
        for k in range(3):                                                                                         # as rugas da testa
            f -= 6 * monte(x, z - 0.05 * x * x, 0, 0.56 + 0.10 * k, 0.36, 0.014)
        return f
    n, m = 90, 112
    malha = []
    for j in range(m + 1):
        z = -1.12 + 2.24 * j / m
        linha = []
        for i in range(n + 1):
            x = -0.92 + 1.84 * i / n
            f = frente(x, z)
            q = Vector((x * 3, z * 3, 0))
            f += 13 * noise.fractal(q * 1.6, 1.0, 2.0, 4) + 22 * min(0.0, noise.noise(q * 0.9 + Vector((4, 0, 0))) + 0.25) - 60 * planta.macio(0.86, 1.15, math.hypot(x / 0.85, z / 1.05))
            linha.append(bm.verts.new(Vector((x * 235, -f, 250 + z * 235)) * CM))
        malha.append(linha)
    for a, b in zip(malha, malha[1:]):
        for i in range(n):
            bm.faces.new([a[i], a[i + 1], b[i + 1], b[i]])
    for s in (-1, 1):                                                     # a luz que escorre
        pts = [(s * (0.31 + 0.02 * math.sin(5 * t)), 0.08 - 0.62 * t) for t in (0, 0.15, 0.3, 0.45, 0.6, 0.8, 1)]
        tubo(bm, [(x * 235, -frente(x, z) - 3, 250 + z * 235) for x, z in pts], [2.5, 5.5, 5, 4.6, 4, 3.4, 0.6], 8, ALMA)
    o = templo.feito("SM_RostoDoMestre", bm, "Rocha", "Alma", liso=45)
    if sum(p.normal.y * p.area for p in o.data.polygons) > 0:
        o.data.flip_normals()
    return o


def selo():
    """O selo do poço: um anel de pedra de 9 m com doze placas, uma por mestre, e o centro aceso e rachado."""
    bm, sorte = bmesh.new(), random.Random(4)
    PEDRA, ALMA, FERRO = range(3)
    deita = Matrix.Rotation(math.pi / 2, 4, "X")
    alto = Matrix.Translation(Vector((0, 0, 450)) * CM)
    girado(bm, [(330, 0), (450, 0), (450, 46), (438, 58), (342, 58), (330, 46)], alto @ deita, 72, PEDRA)
    girado(bm, [(0, 4), (326, 4), (326, 12), (0, 12)], alto @ deita, 48, ALMA)
    for k in range(12):
        a = 2 * math.pi * k / 12
        caixa(bm, (96, 20, 74), alto @ Matrix.Rotation(-a, 4, "Y") @ lugar(0, -64, 353), 4, FERRO)
    for k in range(7):                                                    # as lascas que ainda tapam a luz
        a = 2 * math.pi * k / 7 + 0.2
        c, s, a2 = math.cos(a), math.sin(a), a + 0.72
        pts = [(sorte.uniform(20, 70) * c, sorte.uniform(20, 70) * s), (335 * c, 335 * s), (335 * math.cos(a2), 335 * math.sin(a2)), (110 * math.cos(a2 - 0.1), 110 * math.sin(a2 - 0.1))]
        tras, frente = [bm.verts.new(alto @ (Vector((x, -14, z)) * CM)) for x, z in pts], [bm.verts.new(alto @ (Vector((x * 0.97, -34, z * 0.97)) * CM)) for x, z in pts]
        faces = [frente, tras[::-1]] + [[tras[i], tras[(i + 1) % 4], frente[(i + 1) % 4], frente[i]] for i in range(4)]
        for f in faces:
            bm.faces.new(f).material_index = PEDRA
    return templo.feito("SM_Selo", bm, "Pedra", "Alma", "FerroVelho", liso=35)


PECAS = {**{"SM_Caverna_%d" % n: ((lambda n=n: caverna(n)), ()) for n in range(PARTES)}, "SM_AguaDaCisterna": (agua, ()),
         "SM_Estalagmite": (estalagmite, ((20, 15, 1.7),)), "SM_Ossos": (ossos, ((-30, 35, 1.6),)), "SM_Tumulo": (tumulo, ((25, 28, 1.6),)), "SM_Alma": (alma, ((0, 8, 1.8),)),
         "SM_PilarPartido": (pilar_partido, ((20, 10, 1.6),)), "SM_Comporta": (comporta, ((18, 8, 1.6),)), "SM_RodaDaComporta": (roda, ((60, 8, 1.7),)), "SM_PeDaRoda": (pe_da_roda, ((50, 12, 1.7),)),
         "SM_QuedaDagua": (queda, ((160, 6, 1.7),)), "SM_PortaDaCisterna": (porta, ((60, 14, 1.4),)), "SM_GradeDaCisterna": (grade, ((70, 12, 1.4),)), "SM_LajeDaBeira": (laje_da_beira, ((200, 25, 1.6),)),
         "SM_CorrentePendurada": (corrente_pendurada, ((20, 0, 1.6),)), "SM_RostoDoMestre": (rosto, ((14, 4, 1.7),)), "SM_Selo": (selo, ((15, 6, 1.6),))}

if __name__ == "__main__":
    entregar([(faz(), vistas) for nome, (faz, vistas) in PECAS.items() if not SO_ESTAS or nome in SO_ESTAS], "Cisterna")

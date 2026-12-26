# PUNHOS DE SHAOLIN — as pedras que os chefes e o Golpe Conjunto usam, feitas de contas no Blender (sem asset de ninguém):
#   SM_Pedra    o bloco que o Gigante arranca do chão e atira (uns 44 cm; o zero é o meio dele)
#   SM_Coluna   a coluna do Golpe Conjunto: um feixe de lascas de rocha, de 330 cm (o zero é o pé, rente ao chão)
# Uso, da raiz:  blender -b --factory-startup -P Tools/blender/pedras.py -- [pasta das fotos]
# Escreve os FBX em Art/Pecas/ (fora do Git); quem importa é o Tools/montar-pc13.py.
import os
import random
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector, noise

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oficina import CM, entregar, juntar, material, objeto


def quebrada(pontos, sorte, dentes=1.6, malha=3.5):
    """Uma rocha: o casco dos pontos, com as quinas lascadas e as faces mordidas, sem perder os planos da quebra."""
    bm = bmesh.new()
    for p in pontos:
        bm.verts.new(p)
    casco = bmesh.ops.convex_hull(bm, input=bm.verts)
    bmesh.ops.delete(bm, geom=list({v for v in casco["geom_interior"] + casco["geom_unused"] if isinstance(v, bmesh.types.BMVert)}), context="VERTS")
    bmesh.ops.bevel(bm, geom=bm.edges[:], offset=1.1, segments=1, affect="EDGES", clamp_overlap=True)
    for _ in range(4):
        longas = [e for e in bm.edges if e.calc_length() > malha]
        if not longas:
            break
        bmesh.ops.subdivide_edges(bm, edges=longas, cuts=1)
        bmesh.ops.triangulate(bm, faces=bm.faces)
    bm.normal_update()
    muda = Vector([sorte.uniform(0, 90) for _ in range(3)])
    for v, n in [(v, v.normal.copy()) for v in bm.verts]:
        q = v.co * 0.075 + muda
        degrau = round(noise.noise(q) * 3) / 3                  # em degraus: a pedra quebra em camadas
        v.co += n * dentes * (degrau + 0.35 * noise.noise(q * 4))
    return bm


def pedra():
    sorte = random.Random(5)
    pontos = []
    for _ in range(26):
        d = Vector([sorte.gauss(0, 1) for _ in range(3)]).normalized()
        pontos.append(Vector((d.x * 22, d.y * 18, d.z * 16)) * sorte.uniform(0.86, 1.0))
    rocha, bm = quebrada(pontos, sorte), bmesh.new()
    juntar(bm, rocha, Matrix.Scale(CM, 4), 0)
    return objeto("SM_Pedra", bm, [material("Pedra", (0.13, 0.12, 0.10), 0.0, 0.9)], 32.0)


def coluna():
    sorte, bm = random.Random(12), bmesh.new()
    #          x, y do pé; alto; grossura no pé; para onde a ponta pende
    lascas = [(0, 0, 330, 44, (6, 4)), (30, 10, 262, 34, (16, 6)), (-28, 14, 285, 35, (-14, 8)), (8, -30, 236, 34, (6, -14)), (-18, -24, 190, 31, (-14, -14)),
              (44, -18, 158, 27, (22, -10)), (-50, -4, 142, 27, (-26, -2)), (22, 40, 172, 29, (12, 20)), (-34, 42, 116, 25, (-18, 22)), (56, 24, 92, 23, (28, 12)),
              (-10, 58, 74, 22, (-4, 26)), (30, -48, 88, 23, (14, -24)), (-44, -40, 82, 22, (-22, -20))]
    for x, y, alto, grossa, (px, py) in lascas:
        pontos, lados = [], sorte.choice((5, 6))
        comeca = sorte.uniform(0, 60)
        for z, r in ((-30, 1.0), (alto * 0.45, 0.86), (alto * 0.80, 0.62), (alto, 0.16)):
            for k in range(lados):
                a = Matrix.Rotation((comeca + 360 / lados * (k + sorte.uniform(-0.16, 0.16))) * 0.0174533, 3, "Z") @ Vector((grossa * r * sorte.uniform(0.86, 1.08), 0, 0))
                u = max(0.0, z) / alto
                pontos.append(Vector((x + px * u + a.x, y + py * u + a.y, z + (sorte.uniform(-14, 4) if z == alto else 0))))
        juntar(bm, quebrada(pontos, sorte, 2.6, 13.0), Matrix.Scale(CM, 4), 0)
    return objeto("SM_Coluna", bm, [material("Pedra", (0.13, 0.12, 0.10), 0.0, 0.9)], 32.0)


entregar([(pedra(), ((30, 25, 3.0), (160, 15, 3.0))), (coluna(), ((30, 12, 3.2), (170, 25, 3.2)))], "Pecas")

# PUNHOS DE SHAOLIN — os pedaços de carne que voam dos golpes fortes e da morte (Nucleo/PDSSangue.h, FSangue::Pedacos).
# blender -b --factory-startup -P Tools/blender/pedacos.py [-- pasta das fotos]  →  Art/Pecas/SM_Pedaco_1..4.fbx e pecas.json
# Cada um é um naco irregular, nosso, feito de contas: três de carne e um com a ponta do osso. O zero é o meio dele.
import os
import random
import sys

import bmesh
from mathutils import Matrix, Vector, noise

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oficina import CM, entregar, juntar, material, objeto, tubo


DE_CARNE = [material("Carne", (0.20, 0.012, 0.010), 0.0, 0.35), material("Osso", (0.55, 0.47, 0.36), 0.0, 0.6)]


def naco(n, raios, osso=False):
    sorte = random.Random(n)
    fase = Vector([sorte.uniform(-50, 50) for _ in range(3)])
    bm = bmesh.new()
    tb = bmesh.new()
    bmesh.ops.create_icosphere(tb, subdivisions=3, radius=1.0)
    for v in tb.verts:
        rumo = v.co.normalized()
        # rasgado: calombos grandes, fiapos pequenos, e um lado mais chato (o do corte)
        v.co = rumo * (1 + 0.42 * noise.noise(rumo * 1.7 + fase) + 0.20 * noise.noise(rumo * 5.5 + fase))
        if v.co.z < -0.45:
            v.co.z = -0.45 + (v.co.z + 0.45) * 0.25
    juntar(bm, tb, Matrix.Diagonal((*(r * CM for r in raios), 1)), 0)
    if osso:
        tubo(bm, [(-1.0, 0, 0), (3.0, 0.3, 0.6), (raios[0] + 3.2, 0.8, 1.2)], [1.15, 1.0, 0.75], 9, 1)
    return objeto("SM_Pedaco_%d" % n, bm, DE_CARNE, 60.0)


entregar([(naco(1, (5.2, 3.6, 2.8)), ((30, 25, 2.4),)), (naco(2, (3.8, 3.1, 2.4)), ((30, 25, 2.4),)),
          (naco(3, (6.4, 2.6, 2.0)), ((30, 25, 2.4),)), (naco(4, (4.4, 3.4, 3.0), True), ((30, 25, 2.4),))], "Pecas")

# PUNHOS DE SHAOLIN — o fundo da tela do santuário: o altar do templo à luz de velas, com o gongo que toca na compra. É uma
# foto do Cycles, feita de contas aqui (sem asset de ninguém), com as peças do modelar-templo.py.
# Uso, da raiz:  blender -b --factory-startup -t 7 -P Tools/blender/altar.py -- [amostras [largura]]
# Escreve em Art/Interface/ (fora do Git): T_Santuario.png (as velas baixas) e T_Santuario_Chamas.png (as velas altas). A
# tela mistura as duas, e a chama treme. O lugar das velas é o mesmo nas duas.
import importlib.util
import math
import os
import random
import sys

import bmesh
import bpy
from mathutils import Vector

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, AQUI)
from oficina import CM, EXTRAS, RAIZ, caixa, girado, lugar, material, objeto, tubo

spec = importlib.util.spec_from_file_location("templo", os.path.join(AQUI, "modelar-templo.py"))
templo = importlib.util.module_from_spec(spec)
argumentos, sys.argv = sys.argv, sys.argv[:1]
spec.loader.exec_module(templo)
sys.argv = argumentos
AMOSTRAS, LARGURA = (int(v) for v in (EXTRAS + ["96", "1920"][len(EXTRAS):])[:2])
cena = bpy.context.scene
for o in list(bpy.data.objects):
    bpy.data.objects.remove(o)
sorte = random.Random(17)

madeira = material("AltarMadeira", (0.055, 0.024, 0.012), 0.0, 0.34)
laca = material("AltarLaca", (0.20, 0.014, 0.010), 0.0, 0.28)
bronze = material("AltarBronze", (0.50, 0.29, 0.10), 1.0, 0.33)
ouro = material("AltarOuro", (0.78, 0.48, 0.14), 1.0, 0.27)
parede = material("AltarParede", (0.050, 0.030, 0.022), 0.0, 0.8)
cera = material("AltarCera", (0.80, 0.62, 0.38), 0.0, 0.45)
p = cera.node_tree.nodes["Principled BSDF"]     # a cera acende por dentro perto da chama
p.inputs["Subsurface Weight"].default_value = 0.6
p.inputs["Subsurface Radius"].default_value = (0.05, 0.02, 0.008)
chama = material("AltarChama", (1, 0.5, 0.1))
p = chama.node_tree.nodes["Principled BSDF"]
p.inputs["Emission Color"].default_value = (1.0, 0.42, 0.09, 1)

# ── A parede de tábuas, as colunas de laca e os degraus do altar ──────────────────────────────────────────
bm = bmesh.new()
for i in range(-9, 10):
    caixa(bm, (58, 8, 620), lugar(i * 60, 330 + sorte.uniform(-1.5, 1.5), 0), 1.6)
for z in (150, 470):
    caixa(bm, (1200, 14, 22), lugar(0, 320, z), 2)
objeto("Parede", bm, [parede], cenario=True)
bm = bmesh.new()
for x in (-395, 395):
    girado(bm, [(0, 0), (27, 0), (27, 620), (0, 620)], lugar(x, 285), 48, 0)
    for z in (22, 440):
        girado(bm, [(26, 0), (30, 2), (30, 13), (26, 15)], lugar(x, 285, z), 48, 1)
objeto("Colunas", bm, [laca, ouro], cenario=True)
bm = bmesh.new()
DEGRAUS = [(0, 1000, 150, 46), (110, 860, 110, 92), (200, 700, 100, 138)]      # recuo, largura, fundo, altura
for recuo, largo, fundo, alto in DEGRAUS:
    caixa(bm, (largo, fundo, alto), lugar(0, recuo, 0), 3, 0)
    caixa(bm, (largo + 8, fundo + 6, 5), lugar(0, recuo - 1, alto), 1.5, 1)
objeto("Altar", bm, [madeira, laca], cenario=True)
bm = bmesh.new()
caixa(bm, (2400, 1400, 4), lugar(0, -500, -4), 0)
objeto("Chao", bm, [material("AltarChao", (0.03, 0.017, 0.010), 0.0, 0.18)], cenario=True)

# ── O gongo, na moldura ───────────────────────────────────────────────────────────────────────────────────
G = lugar(0, 262, 318, rx=90)
bm = bmesh.new()
girado(bm, [(0, 9), (16, 8.6), (22, 6), (30, 4.4), (72, 3.2), (78, 1.4), (80, -6), (77, -8), (74, -2), (0, 0)], G, 96, 0)
for r in (40, 56, 70):
    girado(bm, [(r - 1.0, 3.2), (r, 5.2), (r + 1.0, 3.2)], G, 96, 0)
objeto("Gongo", bm, [bronze], 40, cenario=True)
bm = bmesh.new()
for x in (-104, 104):
    caixa(bm, (15, 15, 292), lugar(x, 268, 138), 2, 0)
    caixa(bm, (21, 21, 9), lugar(x, 268, 418), 2, 1)
caixa(bm, (262, 17, 17), lugar(0, 268, 410), 2.5, 0)
for x in (-44, 44):
    tubo(bm, [(x, 266, 412), (x * 0.98, 264, 385)], [1.4, 1.4], 8, 1)
objeto("Moldura", bm, [laca, ouro], cenario=True)

# ── O que fica no altar ───────────────────────────────────────────────────────────────────────────────────


def peca(o, x, y, z, escala, giro=0.0):
    o.location, o.scale, o.rotation_euler.z = Vector((x, y, z)) * CM, (escala,) * 3, math.radians(giro)


peca(templo.incensario(), 0, 105, 97, 0.36)
peca(templo.vaso("VasoE", 46, 17, 8, True), -205, 190, 143, 1.0)
peca(templo.vaso("VasoD", 46, 17, 8, True), 205, 190, 143, 1.0)
for nome, cor, forca in (("Bronze", (0.42, 0.25, 0.10), 0), ("Brasa", (1, 0.18, 0.03), 9)):
    m = bpy.data.materials.get(nome)
    if m and forca:
        m.node_tree.nodes["Principled BSDF"].inputs["Emission Color"].default_value = (*cor, 1)
        m.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = forca

velas, luzes = bmesh.new(), []
fogos = bmesh.new()
for recuo, largo, fundo, alto in DEGRAUS:
    x = -largo / 2 + 26
    while x < largo / 2 - 20:
        if abs(x) > (62 if alto == 92 else 118 if alto == 138 else 0) and not (alto == 138 and 180 < abs(x) < 230):
            y, r, h = recuo + sorte.uniform(-fundo * 0.28, fundo * 0.05), sorte.uniform(3.2, 5.6), sorte.uniform(9, 34)
            z = alto + 5
            girado(velas, [(0, 0), (r * 1.5, 0), (r * 1.25, 1.2), (r, 2.4), (r * 0.98, h - 1), (r * 0.9, h + 0.8), (r * 0.6, h - 0.8), (0, h - 1.2)],
                   lugar(x, y, z), 20, 0)
            for k in range(4):      # a cera que escorreu
                a = sorte.uniform(0, 2 * math.pi)
                c, s, desce = math.cos(a) * r, math.sin(a) * r, sorte.uniform(0.25, 0.8) * h
                tubo(velas, [(x + c * 0.9, y + s * 0.9, z + h), (x + c, y + s, z + h - desce / 2), (x + c * 1.02, y + s * 1.02, z + h - desce)], [0.7, 0.8, 1.0], 6, 0)
            girado(fogos, [(0, 0), (0.75, 1.0), (1.15, 2.6), (0.85, 4.8), (0.35, 6.8), (0, 8.2)], lugar(x, y, z + h + 0.6), 12, 0)
            luzes.append((x, y, z + h + 5))
        x += sorte.uniform(15, 42)
objeto("Velas", velas, [cera], 50, cenario=True)
objeto("Chamas", fogos, [chama], 60, cenario=True).visible_shadow = False

# ── As luzes: uma por vela, e um resto de lua pela esquerda ───────────────────────────────────────────────
lampadas = []
for x, y, z in luzes:
    d = bpy.data.lights.new("Vela", "POINT")
    d.color, d.shadow_soft_size = (1.0, 0.46, 0.15), 0.012
    o = bpy.data.objects.new("Vela", d)
    o.location = Vector((x, y - 2, z)) * CM
    cena.collection.objects.link(o)
    lampadas.append((d, sorte.uniform(0.75, 1.25), sorte.uniform(0.7, 1.5)))
d = bpy.data.lights.new("Lua", "AREA")
d.energy, d.color, d.size = 32, (0.45, 0.62, 1.0), 1.6
o = bpy.data.objects.new("Lua", d)
o.location = Vector((-520, -260, 520)) * CM
o.rotation_euler = (Vector((80, 260, 150)) * CM - o.location).to_track_quat("-Z", "Y").to_euler()
cena.collection.objects.link(o)
mundo = cena.world = bpy.data.worlds.new("Noite")
mundo.use_nodes = True
mundo.node_tree.nodes["Background"].inputs[0].default_value = (0.004, 0.005, 0.010, 1)

cam = bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam"))
cam.data.angle = math.radians(52)
cam.location = Vector((0, -560, 232)) * CM
cam.rotation_euler = (Vector((0, 260, 226)) * CM - cam.location).to_track_quat("-Z", "Y").to_euler()
cena.collection.objects.link(cam)
cena.camera = cam
cena.render.engine = "CYCLES"
cena.cycles.device, cena.cycles.samples, cena.cycles.use_denoising = "CPU", AMOSTRAS, True
cena.cycles.max_bounces, cena.cycles.sample_clamp_indirect = 5, 4.0
cena.render.resolution_x, cena.render.resolution_y = LARGURA, LARGURA * 9 // 16
cena.view_settings.view_transform = "AgX"
for nome, forca, solta in (("T_Santuario", 1.0, 0.0), ("T_Santuario_Chamas", 1.55, 1.0)):
    for d, dela, tremida in lampadas:
        d.energy = 2.1 * dela * forca * (tremida if solta else 1.0)
    chama.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 16 * forca
    cena.render.filepath = os.path.join(RAIZ, "Art", "Interface", nome + ".png")
    bpy.ops.render.render(write_still=True)
print("[ALTAR] %d velas" % len(luzes))

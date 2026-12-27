# PUNHOS DE SHAOLIN — mostra a planta do Pátio do Templo pela câmera do jogo, sem a Unreal: serve para acertar a
# composição. As luzes e os materiais são aproximados; a imagem que vale é a da Unreal.
# Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/ver-patio.py -- <pasta> [x[a][/lado] ...]
# Cada parada é o X do jogador em cm; com "a" no fim, a câmera é a da arena trancada; com "p", a do passeio (de perto e quase por trás:
# Nucleo/PDSCamera.h), e com "q", a do passeio com quatro jogadores juntos.
import importlib.util
import math
import os
import sys

import bpy
from mathutils import Matrix, Vector

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [AQUI, os.path.dirname(AQUI)]
import planta_do_patio as planta
from oficina import CM, EXTRAS, RAIZ

spec = importlib.util.spec_from_file_location("templo", os.path.join(AQUI, "modelar-templo.py"))
templo = importlib.util.module_from_spec(spec)
spec.loader.exec_module(templo)

PASTA, PARADAS = EXTRAS[0], EXTRAS[1:] or ["200", "1250a", "2600", "2875a", "4625a", "5900", "6625a", "8800"]
cena = bpy.context.scene
malhas = {}


def no_blender(x, y, z):
    return Vector((x, -y, z)) * CM


for p in planta.PECAS:
    if p["nome"] not in malhas:
        o = templo.PECAS[p["nome"]][0]()
        malhas[p["nome"]] = o.data
        bpy.data.objects.remove(o)
    o = bpy.data.objects.new(p["nome"], malhas[p["nome"]])
    o.matrix_world = (Matrix.Translation(no_blender(*p["onde"])) @ Matrix.Rotation(math.radians(-p["giro"]), 4, "Z")
                      @ Matrix.Rotation(math.radians(p["tomba"]), 4, "X") @ Matrix.Scale(p["escala"], 4))
    cena.collection.objects.link(o)
for m in bpy.data.materials:   # o que é aceso, aceso; o chão, molhado
    forca = {"Papel": 5.0, "Janela": 0.7, "Brasa": 12.0}.get(m.name)
    if forca:
        e = m.node_tree.nodes["Principled BSDF"]
        e.inputs["Emission Color"].default_value = e.inputs["Base Color"].default_value
        e.inputs["Emission Strength"].default_value = forca
if "SM_Lajes" in malhas:
    molhado = templo.material("Molhado", (0.09, 0.085, 0.08), 0.0, 0.16)
    malhas["SM_Lajes"].materials[0] = molhado
for b in planta.BLOCOS:
    bpy.ops.mesh.primitive_cube_add(size=1)
    o = bpy.context.object
    tx, ty, tz = b["tamanho"]
    o.scale = Vector((tx, ty, tz)) * CM
    o.location = no_blender(*b["onde"]) + Vector((0, 0, tz / 2 * CM))
    o.rotation_euler.z = math.radians(-b["giro"])
    o.data.materials.append(bpy.data.materials.get(b["material"]) or templo.material(b["material"], *templo.CORES[b["material"]]))


def cor_do_calor(k):
    t = (k - 2000) / 800.0
    return (1.0, 0.36 + 0.16 * t, 0.07 + 0.14 * t)


for l in planta.LUZES:
    d = bpy.data.lights.new("luz", "POINT")
    d.energy, d.color, d.shadow_soft_size = l["lumens"] * 0.32, cor_do_calor(l["kelvin"]), 0.16
    o = bpy.data.objects.new("luz", d)
    o.location = no_blender(*l["onde"])
    cena.collection.objects.link(o)
fogo = templo.material("Fogo", (1, 0.3, 0.05))
fogo.node_tree.nodes["Principled BSDF"].inputs["Emission Color"].default_value = (1, 0.28, 0.04, 1)
fogo.node_tree.nodes["Principled BSDF"].inputs["Emission Strength"].default_value = 14
for x, y, z, e in planta.FOGOS:
    bpy.ops.mesh.primitive_cone_add(radius1=0.32 * e, radius2=0.02, depth=1.0 * e, location=no_blender(x, y, z + 50 * e))
    bpy.context.object.data.materials.append(fogo)
for c in planta.FUNDO:   # os cartões pintados pelo Tools/gerar-fundo.py, acesos por si
    meio, baixo, vezes = c["largura"] / 2, c["topo"] - c["repete"] / 4, c["largura"] / c["repete"] / 2
    d = bpy.data.meshes.new(c["nome"])
    vira = math.radians(c.get("giro", 0))
    d.from_pydata([no_blender(c["x"] + dx * math.cos(vira), c["y"] + dx * math.sin(vira), z) for dx, z in ((-meio, baixo), (meio, baixo), (meio, c["topo"]), (-meio, c["topo"]))], [], [(0, 1, 2, 3)])
    uv = d.uv_layers.new()
    for canto, lugar in enumerate(((0.5 - vezes, 0), (0.5 + vezes, 0), (0.5 + vezes, 1), (0.5 - vezes, 1))):
        uv.data[canto].uv = lugar
    m = bpy.data.materials.new(c["nome"])
    m.use_nodes = True
    nos, ligar = m.node_tree.nodes, m.node_tree.links.new
    nos.clear()
    figura, acesa, vazio, mistura, fim = (nos.new("ShaderNode" + n) for n in ("TexImage", "Emission", "BsdfTransparent", "MixShader", "OutputMaterial"))
    figura.image = bpy.data.images.load(os.path.join(RAIZ, "Art", "Fundo", c["nome"] + ".png"))
    ligar(figura.outputs["Color"], acesa.inputs["Color"])
    ligar(figura.outputs["Alpha"], mistura.inputs[0])
    ligar(vazio.outputs[0], mistura.inputs[1])
    ligar(acesa.outputs[0], mistura.inputs[2])
    ligar(mistura.outputs[0], fim.inputs["Surface"])
    d.materials.append(m)
    o = bpy.data.objects.new(c["nome"], d)
    o.visible_diffuse = o.visible_glossy = o.visible_shadow = False
    cena.collection.objects.link(o)

lua = bpy.data.lights.new("Lua", "SUN")
lua.energy, lua.color, lua.angle = 0.55, (0.55, 0.70, 1.0), 0.01
o = bpy.data.objects.new("Lua", lua)
o.rotation_euler = Vector((-0.38, -0.55, -0.74)).to_track_quat("-Z", "Y").to_euler()
cena.collection.objects.link(o)
mundo = bpy.data.worlds.new("Noite")
cena.world = mundo
mundo.use_nodes = True
mundo.node_tree.nodes["Background"].inputs[0].default_value = (0.012, 0.022, 0.05, 1)

cam = bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam"))
cam.data.angle, cam.data.clip_end = math.radians(55), 2000
cena.collection.objects.link(cam)
cena.camera = cam
bpy.ops.mesh.primitive_cylinder_add(radius=0.24, depth=1.8)   # quem luta, para dar a escala
gente = bpy.context.object
gente.data.materials.append(templo.material("Gente", (0.5, 0.5, 0.55), 0.0, 0.6))
outros = []
for dx, dy in ((-130, 150), (110, -170), (-60, -40)):
    o = gente.copy()
    cena.collection.objects.link(o)
    outros.append((o, dx, dy))
cena.view_settings.view_transform = "Standard"      # a pintura do fundo sai na cor dela
cena.render.engine = "CYCLES"
cena.cycles.device, cena.cycles.samples, cena.cycles.use_denoising = "CPU", 12, True
cena.render.threads_mode, cena.render.threads = "FIXED", 4
cena.render.resolution_x, cena.render.resolution_y = 640, 360
os.makedirs(PASTA, exist_ok=True)
for parada in PARADAS:
    arena, passeio, x = parada.endswith("a"), parada[-1] in "pq", float(parada.rstrip("apq"))
    chao = planta.ALTO if x > 8430 else 0
    distancia, giro, olha = (1250, planta.INCLINACAO - 10, x) if arena else (900, planta.INCLINACAO, x + 200)
    if passeio:
        distancia, giro = 650, giro + 6
    if not arena:
        for inicio, fim, mais, sobe in planta.TRECHOS:
            if inicio <= olha <= fim:
                distancia, giro = distancia + mais, giro + sobe
    a, vira = math.radians(min(-5.0, giro)), math.radians(55.0 if passeio else 0.0)
    alvo = no_blender(olha, 0, chao + 100)
    cam.location = alvo + Vector((-math.cos(a) * math.sin(vira), -math.cos(a) * math.cos(vira), -math.sin(a))) * distancia * CM
    cam.rotation_euler = (alvo - cam.location).to_track_quat("-Z", "Y").to_euler()
    gente.location = no_blender(x, 0, chao + 90)
    for o, dx, dy in outros:
        o.location, o.hide_render = no_blender(x + dx, dy, chao + 90), not parada.endswith("q")
    cena.render.filepath = os.path.join(PASTA, "patio_%s.png" % parada)
    bpy.ops.render.render(write_still=True)
print("[PATIO] %d peças, %d blocos, %d luzes" % (len(planta.PECAS), len(planta.BLOCOS), len(planta.LUZES)))

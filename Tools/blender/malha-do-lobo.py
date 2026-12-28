# PUNHOS DE SHAOLIN — reduz a malha que o TRELLIS deu ao lobo, abre o mapa (UV) e assa o relevo da malha cheia (PC-106, passo 1 de 3).
#   blender -b --factory-startup -P Tools/blender/malha-do-lobo.py -- <malha.ply> <pasta de saída> [triângulos]
# Escreve <pasta>/malha.npz (pontos, triângulos, mapa e a malha cheia com a cor) e <pasta>/relevo.png. Depois: Tools/trellis/textura.py.
import os
import sys

import bmesh
import bpy
import numpy as np

ply, pasta, *resto = sys.argv[sys.argv.index("--") + 1:]
pasta, QUANTOS, LADO = os.path.abspath(pasta), int(resto[0]) if resto else 24000, 2048
os.makedirs(pasta, exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.wm.ply_import(filepath=os.path.abspath(ply))
cheia = bpy.context.object


def valores(dados, campo, n, tipo=np.float32):
    a = np.empty(len(dados) * n, tipo)
    dados.foreach_get(campo, a)
    return a.reshape(-1, n) if n > 1 else a


cores = cheia.data.color_attributes[0]
V, C = valores(cheia.data.vertices, "co", 3), valores(cores.data, "color_srgb", 4)[:, :3]
if cores.domain != "POINT":
    raise SystemExit("esperava a cor por ponto")
# os farelos soltos saem: só o corpo fica
bm = bmesh.new()
bm.from_mesh(cheia.data)
visto, pedacos = set(), []
for v0 in bm.verts:
    if v0 in visto:
        continue
    pilha, ilha = [v0], []
    visto.add(v0)
    while pilha:
        v = pilha.pop()
        ilha.append(v)
        for e in v.link_edges:
            b = e.other_vert(v)
            if b not in visto:
                visto.add(b)
                pilha.append(b)
    pedacos.append(ilha)
pedacos.sort(key=len, reverse=True)
bmesh.ops.delete(bm, geom=[v for i in pedacos[1:] for v in i], context="VERTS")
bm.to_mesh(cheia.data)
print("[MALHA] %d pedaços soltos fora" % (len(pedacos) - 1), [len(i) for i in pedacos[:6]])

bpy.ops.object.duplicate()
leve = bpy.context.object
menos = leve.modifiers.new("menos", "DECIMATE")
menos.ratio = QUANTOS / len(leve.data.polygons)
bpy.ops.object.modifier_apply(modifier="menos")
bpy.ops.object.mode_set(mode="EDIT")
bpy.ops.mesh.select_all(action="SELECT")
bpy.ops.mesh.quads_convert_to_tris()
bpy.ops.uv.smart_project(angle_limit=1.25, island_margin=0.003, area_weight=0.6)
bpy.ops.object.mode_set(mode="OBJECT")
for o in (cheia, leve):
    o.data.polygons.foreach_set("use_smooth", [True] * len(o.data.polygons))

# o relevo
cena = bpy.context.scene
cena.render.engine, cena.cycles.device, cena.cycles.samples = "CYCLES", "CPU", 4
im = bpy.data.images.new("relevo", LADO, LADO, alpha=False, float_buffer=False)
im.colorspace_settings.name = "Non-Color"
m = bpy.data.materials.new("m")
m.use_nodes = True
no = m.node_tree.nodes.new("ShaderNodeTexImage")
no.image = im
m.node_tree.nodes.active = no
leve.data.materials.clear()
leve.data.materials.append(m)
for o in (cheia, leve):
    o.select_set(True)
bpy.context.view_layer.objects.active = leve
bpy.ops.object.bake(type="NORMAL", use_selected_to_active=True, cage_extrusion=0.008, max_ray_distance=0.02, margin=8)
im.filepath_raw, im.file_format = pasta + "/relevo.png", "PNG"
im.save()

d = leve.data
np.savez(pasta + "/malha.npz", v=valores(d.vertices, "co", 3), tri=valores(d.polygons, "vertices", 3, np.int32), uv=valores(d.uv_layers.active.data, "uv", 2).reshape(-1, 3, 2),
         n=valores(d.vertices, "normal", 3), V=V, C=C)
print("[MALHA] %d triângulos de %d, %d pontos" % (len(d.polygons), len(cheia.data.polygons), len(d.vertices)))

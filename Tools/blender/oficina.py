# PUNHOS DE SHAOLIN — a oficina das peças feitas de contas no Blender: material, torno, tubo, caixa chanfrada, foto de
# conferência e exportação. Quem usa: modelar-pecas.py (o que se veste e se pega) e modelar-templo.py (o cenário).
import json
import math
import os
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXTRAS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
FOTOS, SO_ESTAS = (EXTRAS + [None])[0], EXTRAS[1:]
bpy.ops.wm.read_factory_settings(use_empty=True)
CM = 0.01


def material(nome, cor, metal=0.0, aspero=0.6):
    m = bpy.data.materials.new(nome)
    m.use_nodes = True
    p = m.node_tree.nodes["Principled BSDF"]
    p.inputs["Base Color"].default_value = (*cor, 1)
    p.inputs["Metallic"].default_value = metal
    p.inputs["Roughness"].default_value = aspero
    return m


def objeto(nome, bm, materiais, liso=30.0, cenario=False):
    """Fecha o bmesh num objeto, com as faces suaves até `liso` graus de quina. No cenário o material é medido no mundo,
    e o UV (uma caixa em volta, 1 m por volta da textura) só diz a direção do relevo; nas outras peças ele é aberto."""
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    if cenario and not bm.loops.layers.uv:
        uv = bm.loops.layers.uv.new("UV")
        for f in bm.faces:
            n = [abs(c) for c in f.normal]
            a, b = (0, 1) if n[2] >= max(n[0], n[1]) else (0, 2) if n[1] >= n[0] else (1, 2)
            for l in f.loops:
                l[uv].uv = (l.vert.co[a], l.vert.co[b])
    malha = bpy.data.meshes.new(nome)
    bm.to_mesh(malha)
    bm.free()
    for m in materiais:
        malha.materials.append(m)
    o = bpy.data.objects.new(nome, malha)
    bpy.context.scene.collection.objects.link(o)
    bpy.context.view_layer.objects.active = o
    o.select_set(True)
    if liso:
        bpy.ops.object.shade_smooth_by_angle(angle=math.radians(liso))
    if not cenario:
        bpy.ops.object.mode_set(mode="EDIT")
        bpy.ops.mesh.select_all(action="SELECT")
        bpy.ops.uv.smart_project(angle_limit=math.radians(66), island_margin=0.02)
        bpy.ops.object.mode_set(mode="OBJECT")
    o.select_set(False)
    return o


def torno(bm, perfil, voltas=40, mat=0):
    """Gira o perfil [(raio, altura), ...] em cm em volta do Z. Raio 0 fecha a ponta."""
    aneis = []
    for raio, z in perfil:
        if raio <= 0:
            aneis.append([bm.verts.new((0, 0, z * CM))])
        else:
            aneis.append([bm.verts.new((raio * CM * math.cos(2 * math.pi * i / voltas),
                                        raio * CM * math.sin(2 * math.pi * i / voltas), z * CM)) for i in range(voltas)])
    for a, b in zip(aneis, aneis[1:]):
        for i in range(voltas):
            j = (i + 1) % voltas
            f = ([a[0], b[i], b[j]] if len(a) == 1 else [a[i], b[0], a[j]] if len(b) == 1 else [a[i], b[i], b[j], a[j]])
            bm.faces.new(f).material_index = mat


def tubo(bm, pontos, raios, voltas=14, mat=0, achatar=1.0):
    """Um tubo pelos pontos (cm), com o raio (cm) de cada um; as pontas fecham."""
    pontos = [Vector(p) * CM for p in pontos]
    aneis, lado = [], None
    for n, p in enumerate(pontos):
        eixo = (pontos[min(n + 1, len(pontos) - 1)] - pontos[max(n - 1, 0)]).normalized()
        lado = (lado - eixo * lado.dot(eixo)).normalized() if lado else eixo.orthogonal().normalized()
        cima = eixo.cross(lado)
        r = raios[n] * CM
        aneis.append([bm.verts.new(p + lado * (r * math.cos(a)) + cima * (r * achatar * math.sin(a)))
                      for a in (2 * math.pi * i / voltas for i in range(voltas))])
    for a, b in zip(aneis, aneis[1:]):
        for i in range(voltas):
            j = (i + 1) % voltas
            bm.faces.new([a[i], b[i], b[j], a[j]]).material_index = mat
    for anel in (aneis[0], aneis[-1]):
        bm.faces.new(anel).material_index = mat


def curva(pontos, partes):
    """Catmull-Rom pelos pontos."""
    p = [Vector(pontos[0])] + [Vector(x) for x in pontos] + [Vector(pontos[-1])]
    saida = []
    for i in range(1, len(p) - 2):
        for k in range(partes):
            t = k / partes
            a, b, c, d = p[i - 1], p[i], p[i + 1], p[i + 2]
            saida.append(0.5 * ((2 * b) + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t ** 3))
    return saida + [p[-2]]


def lugar(x=0.0, y=0.0, z=0.0, rz=0.0, rx=0.0, ry=0.0):
    """A matriz de um lugar em cm, com os giros em graus (primeiro X, depois Y, por fim Z)."""
    return (Matrix.Translation(Vector((x, y, z)) * CM) @ Matrix.Rotation(math.radians(rz), 4, "Z")
            @ Matrix.Rotation(math.radians(ry), 4, "Y") @ Matrix.Rotation(math.radians(rx), 4, "X"))


def juntar(bm, parte, onde=None, mat=None):
    """Põe o bmesh `parte` dentro de `bm`, no lugar pedido, e o gasta. `mat` None guarda os materiais dele."""
    if onde is not None:
        parte.transform(onde)
    if mat is not None:
        for f in parte.faces:
            f.material_index = mat
    m = bpy.data.meshes.new("parte")
    parte.to_mesh(m)
    parte.free()
    bm.from_mesh(m)
    bpy.data.meshes.remove(m)


def caixa(bm, tamanho, onde, chanfro=1.0, mat=0, partes=1):
    """Um bloco de quinas quebradas (é a quina que pega a luz). O zero dele é o meio da base."""
    tb = bmesh.new()
    bmesh.ops.create_cube(tb, size=1.0, matrix=Matrix.Translation((0, 0, tamanho[2] * CM / 2)) @ Matrix.Diagonal((*(t * CM for t in tamanho), 1)))
    if chanfro:
        bmesh.ops.bevel(tb, geom=tb.edges[:], offset=min(chanfro, min(tamanho) * 0.45) * CM, segments=partes, profile=0.5, affect="EDGES")
    juntar(bm, tb, onde, mat)


def girado(bm, perfil, onde, voltas=32, mat=0):
    """Uma peça de torno já no lugar."""
    tb = bmesh.new()
    torno(tb, perfil, voltas)
    juntar(bm, tb, onde, mat)


def foto(o, giro, alto, perto):
    """Uma foto da peça sozinha, na CPU, com 4 fios."""
    cena = bpy.context.scene
    for outro in cena.objects:
        outro.hide_render = outro.type == "MESH" and outro is not o and outro.name != "Chao"
    centro = sum((o.matrix_world @ Vector(c) for c in o.bound_box), Vector()) / 8
    tamanho = max(o.dimensions)
    chao = bpy.data.objects.get("Chao")
    if not chao:
        bpy.ops.mesh.primitive_plane_add(size=400)
        chao = bpy.context.object
        chao.name = "Chao"
        chao.data.materials.append(material("Chao", (0.12, 0.12, 0.13), 0.0, 0.9))
        for nome, local, forca, cor, lado in (("Chave", (-1.2, -1.6, 1.8), 60, (1, 0.93, 0.82), 0.8), ("Contra", (1.6, 1.2, 1.2), 45, (0.6, 0.75, 1), 0.6)):
            luz = bpy.data.lights.new(nome, "AREA")
            luz.color = cor
            l = bpy.data.objects.new(nome, luz)
            l["base"] = (*local, forca, lado)
            cena.collection.objects.link(l)
        cam = bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam"))
        cam.data.lens = 70
        cena.collection.objects.link(cam)
        cena.camera = cam
        cena.render.engine = "CYCLES"
        cena.cycles.device, cena.cycles.samples, cena.cycles.use_denoising = "CPU", 16, True
        cena.render.threads_mode, cena.render.threads = "FIXED", 4
        cena.render.resolution_x, cena.render.resolution_y = 480, 360
    chao.location.z = min((o.matrix_world @ Vector(c)).z for c in o.bound_box) - 0.0005
    vezes = max(1.0, tamanho / 0.7)   # as luzes crescem com a peça
    for l in (o_ for o_ in cena.objects if o_.type == "LIGHT"):
        x, y, z, forca, lado = l["base"]
        l.location = Vector((x, y, z)) * vezes + Vector((centro.x, centro.y, 0))
        l.data.energy, l.data.size = forca * vezes ** 2, lado * vezes
        l.rotation_euler = (centro - l.location).to_track_quat("-Z", "Y").to_euler()
    a, b = math.radians(giro), math.radians(alto)
    cena.camera.location = centro + Vector((math.sin(a) * math.cos(b), -math.cos(a) * math.cos(b), math.sin(b))) * tamanho * perto
    cena.camera.data.clip_start, cena.camera.data.clip_end = 0.01, 1000
    cena.camera.rotation_euler = (centro - cena.camera.location).to_track_quat("-Z", "Y").to_euler()
    cena.render.filepath = os.path.join(FOTOS, "%s_%d.png" % (o.name, giro))
    bpy.ops.render.render(write_still=True)


def entregar(pecas, pasta):
    """Exporta cada peça em Art/<pasta>/ e, com a pasta das fotos na linha de comando, fotografa. `pecas`: [(objeto,
    ((giro, altura, distância), ...)), ...]."""
    saida = os.path.join(RAIZ, "Art", pasta)
    os.makedirs(saida, exist_ok=True)
    fichas = {}
    for o, _ in pecas:
        fichas[o.name] = dict(lado=round(max(o.dimensions) * 100, 1), materiais=[m.name for m in o.data.materials])
        bpy.ops.object.select_all(action="DESELECT")
        o.select_set(True)
        bpy.context.view_layer.objects.active = o
        bpy.ops.export_scene.fbx(filepath=os.path.join(saida, o.name + ".fbx"), use_selection=True, object_types={"MESH"},
                                 apply_scale_options="FBX_SCALE_ALL", mesh_smooth_type="FACE", bake_anim=False, path_mode="STRIP")
        t = sum(len(p.vertices) - 2 for p in o.data.polygons)
        print("[PECAS] %s: %d triângulos, %s cm" % (o.name, t, " x ".join("%.1f" % (d * 100) for d in o.dimensions)))
    ficha = os.path.join(saida, "pecas.json")   # o tamanho e os materiais de cada peça, para a montagem conferir
    if os.path.exists(ficha):
        fichas = {**json.load(open(ficha, encoding="utf-8")), **fichas}
    json.dump(fichas, open(ficha, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    if FOTOS:
        os.makedirs(FOTOS, exist_ok=True)
        for o, vistas in pecas:
            for giro, alto, perto in vistas if not SO_ESTAS or o.name in SO_ESTAS else ():
                foto(o, giro, alto, perto)

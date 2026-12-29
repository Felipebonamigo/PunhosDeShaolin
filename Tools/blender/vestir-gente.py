# PUNHOS DE SHAOLIN — veste os ossos do jogo com a pessoa que o TRELLIS fez a partir do desenho (PC-106).
#   python Tools/trellis/casca.py <malha.ply> <pasta>/casca.ply gente                       (a pele de fora, fechada)
#   blender -b --factory-startup -t 8 -P Tools/blender/vestir-gente.py -- quem=Sombra de=<pasta>
#   python Tools/trellis/textura-gente.py Sombra <pasta>                                    (a pintura, a partir das três fotos)
#   blender -b --factory-startup -t 8 -P Tools/blender/vestir-gente.py -- quem=Sombra de=<pasta> fotos=guarda,chute
# Os pesos vêm do corpo que o vestir.py fez (guardado em Art/<quem>-antigo): as juntas dele vão para os pontos do corpo novo, os pesos passam para a pele nova
# e o corpo novo volta para a pose dele. Por isso o esqueleto, as animações e os cortes continuam os mesmos.
# As mãos são as do corpo antigo, que têm cada dedo com o seu osso; o que o TRELLIS fez delas sai no punho.
# Escreve Art/<quem>/Traje/SK_<quem>.bin e a ficha, <pasta>/malha.npz (para a pintura) e o relevo.
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from alfaiate import *

PEDIDO = dict(x.split("=", 1) for x in sys.argv[sys.argv.index("--") + 1:])
QUEM, DE = PEDIDO["quem"], os.path.abspath(PEDIDO["de"])
TRAJE, ANTIGO, QUANTOS, LADO = RAIZ + "/Art/%s/Traje/" % QUEM, RAIZ + "/Art/%s-antigo/Traje/" % QUEM, int(PEDIDO.get("triangulos", 28000)), 2048
EIXOS = np.array([100, -100, 100.0])            # do Blender (metros, frente em -Y) para o jogo (cm, frente em +Y)
# Onde ficam as juntas do lado esquerdo no corpo novo, em cm e nos eixos do jogo: medidas nos cortes da malha
JUNTAS = {"Sombra": {"upperarm": (19.5, -3.4, 136.0), "lowerarm": (33.2, -2.0, 113.3), "hand": (45.6, 10.2, 92.0),
                     "thigh": (9.6, 1.2, 89.0), "calf": (14.2, 0.2, 48.0), "foot": (18.3, -3.4, 8.0), "ball": (21.8, 9.6, 1.0)},
          "Garra": {"upperarm": (18.5, -5.0, 137.0), "lowerarm": (30.2, -5.0, 112.0), "hand": (38.8, 2.4, 89.0),
                    "thigh": (10.0, 1.5, 91.0), "calf": (13.8, 0.0, 47.0), "foot": (16.0, -4.5, 8.0), "ball": (20.0, 8.0, 1.0)}}[QUEM]
ALTURA = {"Garra": 1.74}.get(QUEM)              # em metros; sem ela, a do corpo antigo (a da Garra antiga conta o bico do capuz, que a nova não tem)
# Defeitos da malha que uma pele esticada tapa: o meio, em cm, e o raio. A covinha do peito e o
# farrapo grosso na ponta da faixa, que amassava quando a perna ia para a frente
TAPAR = {"Garra": [((1.6, 13.0, 128.6), 3.6), ((10.0, 18.0, 78.0), 5.0)]}.get(QUEM, [])
GUARDA = ("Laminas",)                           # as peças finas do corpo antigo, presas à mão dele, continuam como eram
FILHO = {"upperarm": "lowerarm", "lowerarm": "hand", "thigh": "calf", "calf": "foot", "foot": "ball"}


def diz(texto):
    print("[GENTE] " + texto, flush=True)


def ler(pasta):
    ficha, dados, onde = json.load(open(pasta + "SK_%s.json" % QUEM, encoding="utf-8")), open(pasta + "SK_%s.bin" % QUEM, "rb").read(), 0
    k, partes = ficha["ossos_por_ponto"], {}
    for p in ficha["partes"]:
        lidos, m = [], p["pontos"]
        for tipo_, n, largo in (("<f4", m, 3), ("<f4", m, 3), ("<f4", m, 2), ("u1", m, k), ("<f4", m, k), ("<i4", p["triangulos"], 3)):
            a = np.frombuffer(dados, tipo_, n * largo, onde).reshape(n, largo)
            onde += a.nbytes
            lidos.append(a)
        v, n, uv, quais, quanto, tri = lidos
        w = np.zeros((m, len(ficha["ossos"])))
        np.add.at(w, (np.arange(m)[:, None], quais), quanto)
        partes[p["nome"]] = (v / EIXOS, n * [1, -1, 1], [0, 1] + uv * [1, -1], w, tri)
    return ficha, partes


def dono(n, E):
    """O osso grande que leva este: os dedos vão com a mão, as torções com o membro."""
    while n not in CONTAS_DE and n in E:
        n = E[n]["pai"]
    return n if n in CONTAS_DE else None


def dobrar(v, w, volta=False):
    """Leva os pontos da pose do corpo novo para a do antigo (ou, com `volta`, o contrário), cada osso com a sua conta."""
    m = np.stack([np.linalg.inv(CONTAS_DE[d]) if volta and d else CONTAS_DE[d] if d else np.eye(4) for d in (dono(n, E) for n in G)])
    m = (w @ m.reshape(len(G), 16)).reshape(-1, 4, 4)
    return np.einsum("nij,nj->ni", m, np.column_stack([v, np.ones(len(v))]))[:, :3]


def curva(x, a, b):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


if "fotos" in PEDIDO:                           # confere o que foi escrito, já pintado, nas poses que costumam furar
    ficha, partes = ler(TRAJE)
    G, E = ficha["ossos"], ficha["esqueleto"]
    J = {n: np.array(E[n]["p"]) / EIXOS for n in G}
    pais = []
    for n in G:
        a = E[n]["pai"]
        while a in E and a not in G:
            a = E[a]["pai"]
        pais.append(G.index(a) if a in G else None)
    estudio(16)
    m = bpy.data.materials.new("Pintado")
    m.use_nodes = True
    nt, bsdf = m.node_tree, m.node_tree.nodes["Principled BSDF"]
    bsdf.inputs["Roughness"].default_value = 0.8
    for nome, entrada in (("Cor", "Base Color"), ("Relevo", None)):
        no = nt.nodes.new("ShaderNodeTexImage")
        no.image = bpy.data.images.load(TRAJE + "T_%s_%s.png" % (QUEM, nome))
        if entrada:
            nt.links.new(no.outputs[0], bsdf.inputs[entrada])
        else:
            no.image.colorspace_settings.name = "Non-Color"
            r = nt.nodes.new("ShaderNodeNormalMap")
            nt.links.new(no.outputs[0], r.inputs["Color"])
            nt.links.new(r.outputs[0], bsdf.inputs["Normal"])
    ferro = bpy.data.materials.new("Ferro")
    ferro.use_nodes = True
    for campo, valor in (("Base Color", (0.5, 0.5, 0.55, 1)), ("Metallic", 1.0), ("Roughness", 0.35)):
        ferro.node_tree.nodes["Principled BSDF"].inputs[campo].default_value = valor
    feitos = []
    for nome, (v, n, uv, w, tri) in partes.items():
        o = nova(nome, v, tri)
        o.data.materials.append(ferro if nome in GUARDA else m)
        o.data.uv_layers.new(name="UV").data.foreach_set("uv", uv[tri.ravel()].astype(np.float32).ravel())
        o.data.normals_split_custom_set_from_vertices(n)
        feitos.append((o, v, w))
    for pose in PEDIDO["fotos"].split(","):
        for o, v, w in feitos:
            por_pontos(o, posar(v, w, G, pais, J, pose))
        fotos(DE + "/veste_" + pose, PEDIDO.get("lados", "frente,quina,costas").split(","), tamanho=(480, 720))
    sys.exit()

# ── 1. A conta de cada osso, do corpo novo para o antigo ──────────────────────────────────────────────────
ficha, partes = ler(ANTIGO)
G, E = ficha["ossos"], ficha["esqueleto"]
VELHA = {n: np.array(E[n]["p"]) / EIXOS for n in E}
NOVA_ = {n + s: np.array(p) * [1 if s == "_l" else -1, 1, 1] / EIXOS for n, p in JUNTAS.items() for s in ("_l", "_r")}
CONTAS_DE = {}
for n in list(JUNTAS):
    for s in ("_l", "_r"):
        a, b = NOVA_[n + s], VELHA[n + s]
        r = np.eye(3)
        if n in FILHO:
            de, para = NOVA_[FILHO[n] + s] - a, VELHA[FILHO[n] + s] - b
            r = np.array(Vector(de).rotation_difference(Vector(para)).to_matrix())
            u = de / np.linalg.norm(de)
            r = r @ (np.eye(3) + np.outer(u, u) * (np.linalg.norm(para) / np.linalg.norm(de) - 1))
            print("[GENTE] %s%s: %.1f graus, comprimento de %.1f para %.1f cm" % (n, s, math.degrees(Vector(de).angle(Vector(para))), np.linalg.norm(de) * 100, np.linalg.norm(para) * 100))
        elif n == "ball":
            r = CONTAS_DE["foot" + s][:3, :3]
        else:                                   # a mão segue o antebraço
            r = CONTAS_DE["lowerarm" + s][:3, :3]
        m = np.eye(4)
        m[:3, :3], m[:3, 3] = r, b - r @ a
        CONTAS_DE[n + s] = m

# ── 2. A casca em metros, sem as mãos ─────────────────────────────────────────────────────────────────────
ALTO = ALTURA or max(v[:, 2].max() for v, *_ in partes.values())
bpy.ops.wm.ply_import(filepath=DE + "/casca.ply")
cheia = bpy.context.object
cores = np.empty(len(cheia.data.vertices) * 4, np.float32)
cheia.data.color_attributes[0].data.foreach_get("color_srgb", cores)
V, C = pontos(cheia), cores.reshape(-1, 4)[:, :3].copy()
V = (V - [0, 0, V[:, 2].min()]) * ALTO / np.ptp(V[:, 2])
por_pontos(cheia, V)
for meio, raio in TAPAR:                        # sai o defeito, com o que houver atrás dele, e uma tampa reta fecha a beira
    fora = np.linalg.norm(V - np.array(meio) / EIXOS, axis=1) < raio / 100
    bm = bmesh.new()
    bm.from_mesh(cheia.data)
    bm.verts.ensure_lookup_table()
    bmesh.ops.delete(bm, geom=[bm.verts[i] for i in np.flatnonzero(fora)], context="VERTS")
    beira = [e for e in bm.edges if e.is_boundary]
    tampas = bmesh.ops.holes_fill(bm, edges=beira, sides=0)["faces"]
    bmesh.ops.triangulate(bm, faces=tampas)
    bm.to_mesh(cheia.data)
    bm.free()
    V, C = V[~fora], C[~fora]
    print("[GENTE] tapo %d pontos em volta de %s: %d beira(s) fechada(s)" % (fora.sum(), meio, len(tampas)))
    if not len(tampas) or len(V) != len(cheia.data.vertices):
        raise SystemExit("não tapei o defeito em %s" % (meio,))
LIMITES = np.array([V.min(0), V.max(0)])        # as fotos cobrem o corpo inteiro, com as mãos dele
MAO_ANTIGA = partes["Luvas"]
no_punho = {}
for s, lado in (("_l", 1), ("_r", -1)):
    punho, u = NOVA_["hand" + s], unidade(NOVA_["hand" + s] - NOVA_["lowerarm" + s])
    t = (V - punho) @ u
    aqui = (V[:, 0] * lado > 0.28) & (V[:, 2] < 1.12)
    anel = aqui & (np.abs(t) < 0.006)
    centro = V[anel].mean(0)
    # a mão antiga já no lugar em que vai ficar no corpo novo: o punho novo afina até ela
    a, up = VELHA["hand" + s], unidade(VELHA["hand" + s] - VELHA["lowerarm" + s])
    m = MAO_ANTIGA[0]
    da_mao = m[(m[:, 0] * lado > 0.3) & (np.abs((m - a) @ up) < 0.006)]
    raio = lambda p, c, e: np.linalg.norm((p - c) - np.outer((p - c) @ e, e), axis=1)
    alvo, tem = np.percentile(raio(da_mao, da_mao.mean(0), up), 90) + 0.006, np.percentile(raio(V[anel], centro, u), 90)
    print("[GENTE] punho%s: raio de %.1f para %.1f cm; centro %s; mão antiga a %.1f cm da junta" % (s, tem * 100, alvo * 100, (centro * EIXOS).round(1), np.linalg.norm(da_mao.mean(0) - a) * 100))
    f = 1 + (alvo / tem - 1) * curva(t, -0.13, -0.005) * aqui
    eixo = punho + np.outer(t, u) + (centro - punho) * curva(t, -0.13, -0.005)[:, None]
    desvio = da_mao.mean(0) - a                 # o meio do punho antigo não cai na junta
    V = np.where(aqui[:, None] & (t > -0.13)[:, None], eixo + (V - eixo) * f[:, None] + (np.linalg.inv(CONTAS_DE["hand" + s][:3, :3]) @ desvio - (centro - punho)) * curva(t, -0.13, -0.005)[:, None], V)
    no_punho[s] = (punho, u, lado)
por_pontos(cheia, V)
bm = bmesh.new()
bm.from_mesh(cheia.data)
for punho, u, lado in no_punho.values():
    fora = [v for v in bm.verts if v.co.x * lado > 0.28 and v.co.z < 1.12 and (np.array(v.co) - punho) @ u > 0.004]
    bmesh.ops.delete(bm, geom=fora, context="VERTS")
bmesh.ops.delete(bm, geom=[v for i in ilhas(bm)[1:] for v in i], context="VERTS")
bm.to_mesh(cheia.data)
bm.free()
bpy.ops.object.duplicate()
leve = bpy.context.object
menos = leve.modifiers.new("menos", "DECIMATE")
menos.ratio = QUANTOS / len(leve.data.polygons)
bpy.ops.object.modifier_apply(modifier="menos")
diz("corpo: %d triângulos de %d" % (len(leve.data.polygons), len(cheia.data.polygons)))

# ── 3. Os pesos ───────────────────────────────────────────────────────────────────────────────────────────
I, p, e = {n: i for i, n in enumerate(G)}, pontos(leve), lados(leve)


def fonte(*nomes):
    v, w, tri, n = [], [], [], 0
    for parte in nomes:
        a, _, _, q, t = partes[parte]
        v.append(dobrar(a, q, volta=True))
        w.append(q)
        tri.append(t + n)
        n += len(a)
    return np.concatenate(v), np.concatenate(tri), np.concatenate(w)


w = mais_perto(p, *fonte("Tunica", "Capuz", "Rosto", "Tiras", "Vivo", "Luvas", "Calca", "Sapato"))
# a manga não segue dedo nenhum
dedos = [i for n, i in I.items() if n.startswith(("thumb", "index", "middle", "ring", "pinky"))]
for s in "lr":
    meus = [i for i in dedos if G[i].endswith("_" + s)]
    w[:, I["hand_" + s]] += w[:, meus].sum(1)
w[:, dedos] = 0
da_perna = mais_perto(p, *fonte("Calca", "Tiras", "Sapato"))
# a perna e a saia, da cintura para baixo: a mesma régua para o pano e para o que está por baixo dele, senão a coxa fura a saia
z = p[:, 2]
do_quadril = 1 - curva(z, 0.77, 0.985)
eixo = np.abs(NOVA_["thigh_l"][0] + (NOVA_["calf_l"][0] - NOVA_["thigh_l"][0]) * np.clip((NOVA_["thigh_l"][2] - z) / (NOVA_["thigh_l"][2] - NOVA_["calf_l"][2]), 0, 1))
na_perna = np.hypot(np.abs(p[:, 0]) - eixo, p[:, 1]) < 0.108
esquerda = np.where(na_perna, curva(p[:, 0], -0.02, 0.02), curva(p[:, 0], -0.05, 0.05))
regua = np.zeros_like(w)
regua[:, I["thigh_l"]], regua[:, I["thigh_r"]], regua[:, I["pelvis"]] = do_quadril * esquerda, do_quadril * (1 - esquerda), 1 - do_quadril
baixo = np.where(na_perna, curva(z, 0.56, 0.66), (z > 0.545).astype(float))[:, None]
baixo = regua * baixo + da_perna * (1 - baixo)
alto = curva(z, 0.93, 1.03)[:, None]
no_braco = ((np.abs(p[:, 0]) > 0.27) & (z > 0.80))[:, None]
w = np.where(no_braco, w, w * alto + baixo * (1 - alto))
w = poucos(espalhar(w, e, 6))
# a mão antiga, do punho para a ponta, na pose do corpo novo enquanto se pinta
mv, mn, _, mw, mt = MAO_ANTIGA
passa = np.zeros(len(mv), bool)
for s, lado in (("_l", 1), ("_r", -1)):
    a = VELHA["hand" + s]
    passa |= (mv[:, 0] * lado > 0.3) & ((mv - a) @ unidade(a - VELHA["lowerarm" + s]) > -0.03)
mt = mt[passa[mt].all(1)]
usados, mt = np.unique(mt, return_inverse=True)
mv, mw, mt = mv[usados], mw[usados], mt.reshape(-1, 3)
so_mao = np.zeros((len(mv), len(G)))
for s, lado in (("_l", 1), ("_r", -1)):
    so_mao[mv[:, 0] * lado > 0, I["hand" + s]] = 1
mao = nova("Mao", dobrar(mv, so_mao, volta=True), mt)
bm = bmesh.new()                                # os pontos que a emenda do mapa repetiu viram um só; os pesos se acham pelo lugar
bm.from_mesh(mao.data)
bmesh.ops.remove_doubles(bm, verts=bm.verts[:], dist=1e-5)
bm.to_mesh(mao.data)
bm.free()
pm, la = pontos(mao), dobrar(mv, so_mao, volta=True)
quem_ = np.array([np.argmin(((la - q) ** 2).sum(1)) for q in pm])
wm = mw[quem_]

# ── 4. O mapa e o relevo ──────────────────────────────────────────────────────────────────────────────────
n_corpo = len(p)
for o in bpy.context.view_layer.objects:
    o.select_set(False)
copia = mao.copy()
copia.data = mao.data.copy()
bpy.context.collection.objects.link(copia)
for alvo, outra in ((cheia, copia), (leve, mao)):
    for o in (alvo, outra):
        o.select_set(True)
    bpy.context.view_layer.objects.active = alvo
    bpy.ops.object.join()
    alvo.select_set(False)
w = np.concatenate([w, wm])
if not np.allclose(pontos(leve)[n_corpo:], pm, atol=1e-5):
    raise SystemExit("a junção trocou a ordem dos pontos")
leve.select_set(True)
bpy.context.view_layer.objects.active = leve
bpy.ops.object.mode_set(mode="EDIT")
bpy.ops.mesh.select_all(action="SELECT")
bpy.ops.mesh.quads_convert_to_tris()
bpy.ops.object.mode_set(mode="OBJECT")
# O que está por baixo de outra coisa (o tronco atrás do braço, a coxa sob a saia, o rosto no capuz) abre à parte: numa ilha só, visto do mesmo lado, um cairia em
# cima do outro no mapa, e os dois teriam a mesma pintura.
f3, pl = np.array([q.vertices[:] for q in leve.data.polygons]), pontos(leve)
no_meio, para_onde = pl[f3].mean(1), unidade(np.cross(pl[f3[:, 1]] - pl[f3[:, 0]], pl[f3[:, 2]] - pl[f3[:, 0]]))
arv = BVHTree.FromPolygons(pl.tolist(), f3.tolist())
coberta = np.array([arv.ray_cast(Vector(c + 0.002 * d), Vector(d), 0.30)[0] is not None for c, d in zip(no_meio, para_onde)], float)
for _ in range(6):                              # a fronteira fica lisa: uma ilha por região, não um farelo por face
    nos_pontos = np.zeros((len(pl), 2))
    np.add.at(nos_pontos, f3.ravel(), np.column_stack([np.repeat(coberta, 3), np.ones(f3.size)]))
    coberta = (nos_pontos[:, 0] / nos_pontos[:, 1].clip(1))[f3].mean(1)
do_braco = w[:, [i for n, i in I.items() if n.startswith(("upperarm", "lowerarm", "hand", *(G[j] for j in dedos)))]].sum(1)[f3].mean(1) > 0.5
grupo = np.where(f3.min(1) >= n_corpo, 6, do_braco * 2 + (coberta > 0.5))
leve.data.uv_layers.new(name="UV")
for g in np.unique(grupo):
    leve.data.polygons.foreach_set("select", grupo == g)
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_mode(type="FACE")
    bpy.ops.uv.smart_project(angle_limit=1.15, island_margin=0.0, area_weight=0.4)
    bpy.ops.object.mode_set(mode="OBJECT")
leve.data.polygons.foreach_set("select", [True] * len(leve.data.polygons))
bpy.ops.object.mode_set(mode="EDIT")
bpy.ops.uv.select_all(action="SELECT")
bpy.ops.uv.average_islands_scale()
bpy.ops.uv.pack_islands(rotate=True, margin=0.003)
bpy.ops.object.mode_set(mode="OBJECT")
for o in (cheia, leve):
    o.data.polygons.foreach_set("use_smooth", [True] * len(o.data.polygons))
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
cheia.select_set(True)
bpy.context.view_layer.objects.active = leve
bpy.ops.object.bake(type="NORMAL", use_selected_to_active=True, cage_extrusion=0.008, max_ray_distance=0.02, margin=8)
im.filepath_raw, im.file_format = DE + "/relevo.png", "PNG"
im.save()

# ── 5. De volta à pose do corpo antigo, e o arquivo ───────────────────────────────────────────────────────
novos, d = pontos(leve), leve.data
d.calc_loop_triangles()
cantos = np.array([t.loops[:] for t in d.loop_triangles])
de_quem, uv = np.empty(len(d.loops), np.int32), np.empty(len(d.loops) * 2, np.float32)
d.loops.foreach_get("vertex_index", de_quem)
d.uv_layers.active.data.foreach_get("uv", uv)
uv = uv.reshape(-1, 2).astype(np.float64)
tri = de_quem[cantos]
da_mao = np.arange(len(novos)) >= n_corpo
no_dedo = w[:, [i for i in dedos if "metacarpal" not in G[i]]].sum(1) * da_mao
np.savez(DE + "/malha.npz", v=novos, tri=tri, uv=uv[cantos], n=normais(leve), V=V, C=C, limites=LIMITES, mao=da_mao, dedo=no_dedo,
         braco=w[:, [i for n, i in I.items() if n.startswith(("upperarm", "lowerarm", "hand"))]].sum(1), punhos=np.array([[*a, *u] for a, u, _ in no_punho.values()]))
final = dobrar(novos, w)
final[da_mao] = mv[quem_]
por_pontos(leve, final)
n = np.empty(len(d.loops) * 3, np.float32)
d.corner_normals.foreach_get("vector", n)
n = n.reshape(-1, 3).astype(np.float64)
relatorio = []
with open(TRAJE + "SK_%s.bin" % QUEM, "wb") as arquivo:
    for nome, quais_ in (("Corpo", ~da_mao[tri].any(1)), ("Luvas", da_mao[tri].any(1))):
        c = cantos[quais_].ravel()
        chave = np.column_stack([de_quem[c], np.round(uv[c] * 1e5), np.round(n[c] * 50)]).astype(np.int64)
        _, primeiro, qual = np.unique(chave, axis=0, return_index=True, return_inverse=True)
        q, vv, nn, t = w[de_quem[c]][primeiro], final[de_quem[c]][primeiro] * EIXOS, unidade(n[c][primeiro]) * [1, -1, 1], qual.reshape(-1, 3)
        quais = np.argsort(-q, 1)[:, :8]
        a, b, g = vv[t[:, 0]], vv[t[:, 1]], vv[t[:, 2]]
        de_frente = np.sum(np.cross(g - a, b - a) * nn[t].sum(1), 1) > 0
        if de_frente.mean() < 0.95:
            raise SystemExit("%s: só %.0f%% das faces olham para o lado da normal" % (nome, de_frente.mean() * 100))
        for x, forma in ((vv, "<f4"), (nn, "<f4"), ([0, 1] + uv[c][primeiro] * [1, -1], "<f4"), (quais, "u1"), (np.take_along_axis(q, quais, 1), "<f4"), (t, "<i4")):
            arquivo.write(np.ascontiguousarray(x, forma).tobytes())
        relatorio.append({"nome": nome, "pontos": len(vv), "triangulos": len(t)})
    for nome in [x for x in partes if x in GUARDA]:
        vv, nn, uv_, q, t = partes[nome]
        quais = np.argsort(-q, 1)[:, :8]
        for x, forma in ((vv * EIXOS, "<f4"), (nn * [1, -1, 1], "<f4"), ([0, 1] + uv_ * [1, -1], "<f4"), (quais, "u1"), (np.take_along_axis(q, quais, 1), "<f4"), (t, "<i4")):
            arquivo.write(np.ascontiguousarray(x, forma).tobytes())
        relatorio.append({"nome": nome, "pontos": len(vv), "triangulos": len(t)})
json.dump({"ossos": G, "metros": ficha["metros"], "ossos_por_ponto": 8, "partes": relatorio, "esqueleto": E, "corpo": ficha["corpo"], "pintado": True},
          open(TRAJE + "SK_%s.json" % QUEM, "w", encoding="utf-8"), indent=1)
diz("SK_%s: %s; altura %.1f cm, chão em %.1f" % (QUEM, relatorio, np.ptp(final[:, 2]) * 100, final[:, 2].min() * 100))

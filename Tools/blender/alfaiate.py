# PUNHOS DE SHAOLIN — o alfaiate: lê um corpo, tira o molde da pele, deixa o pano cair e prende a roupa nos ossos. Quem usa:
# vestir.py. Tudo em metros, com o corpo de pé, de frente para -Y e com a esquerda dele em +X.
#
# O corpo vem de um de dois lugares:
#   corpo_de_prova()  um dos corpos prontos do plugin MetaHuman, em .dna, para ensaiar sem a Unreal;
#   corpo_exportado() Art/Long/Long_Body.fbx e Long_Head.fbx (ou os do Shen), que o Tools/tirar-monges.py exporta do MHC_Long.
# Nenhum dos dois entra no Git: são conteúdo da Epic e ficam só nesta máquina.
import json
import math
import os
import struct
import sys
import time
from types import SimpleNamespace

import bmesh
import bpy
import numpy as np
from mathutils import Matrix, Vector
from mathutils.bvhtree import BVHTree

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oficina import RAIZ, material

METAHUMAN = "C:/Program Files/Epic Games/UE_5.8/Engine/Plugins/MetaHuman/"
CORPOS = METAHUMAN + "MetaHumanCharacter/Content/Optional/Body/FixedCompatibility/"

# ── 1. O corpo ──────────────────────────────────────────────────────────────────────────────────────


class Fita:
    """Os bytes de um .dna lidos em sequência (o formato está em RigLogicLib/Private/dna/DNA.h, na engine)."""

    def __init__(self, b, i=0):
        self.b, self.i = b, i

    def numero(self, tipo):
        v = struct.unpack_from(tipo, self.b, self.i)[0]
        self.i += struct.calcsize(tipo)
        return v

    def u16(self):
        return self.numero(">H")

    def u32(self):
        return self.numero(">I")

    def texto(self):
        n = self.u32()
        self.i += n
        return self.b[self.i - n:self.i].decode()

    def lista(self, tipo):
        n = self.u32()
        v = np.frombuffer(self.b, tipo, n, self.i)
        self.i += v.nbytes
        return v.astype(np.dtype(tipo).newbyteorder("="))

    def textos(self):
        return [self.texto() for _ in range(self.u32())]

    def xyz(self):
        return np.stack([self.lista(">f4") for _ in range(3)], 1)

    def niveis(self):
        return self.lista(">u2"), [self.lista(">u2") for _ in range(self.u32())]


def ler_dna(arquivo):
    """O esqueleto em repouso e as malhas de um .dna. Cada malha: pos, uv, l_pos e l_uv (por canto), faces e pesos."""
    b = open(arquivo, "rb").read()
    if b[:3] != b"DNA":
        raise RuntimeError("%s não é um .dna" % arquivo)
    f = Fita(b, 3)
    f.u16(), f.u16()                    # a versão
    camadas = {}
    for _ in range(f.u32()):
        nome = b[f.i:f.i + 4].decode()
        f.i += 8                        # o nome e a versão da camada
        camadas[nome] = (f.u32(), f.u32())[0]
    d = {}
    f = Fita(b, camadas["defn"])
    for _ in range(4):
        f.niveis()
    for n in ("gui", "raw", "ossos", "formas", "mapas", "malhas"):
        d[n] = f.textos()
    f.lista(">u2"), f.lista(">u2")
    d["pais"], d["pos"], d["giro"] = f.lista(">u2"), f.xyz(), f.xyz()
    f = Fita(b, camadas["geom"])
    d["geo"] = []
    for _ in range(f.u32()):
        f.u32()
        m = {"pos": f.xyz(), "uv": np.stack([f.lista(">f4"), f.lista(">f4")], 1)}
        f.xyz()
        m["l_pos"], m["l_uv"], _ = (f.lista(">u4") for _ in range(3))
        m["faces"] = [f.lista(">u4") for _ in range(f.u32())]
        f.u16()
        m["pesos"] = [(f.lista(">f4"), f.lista(">u2")) for _ in range(f.u32())]
        for _ in range(f.u32()):        # as formas do rosto, que aqui não servem
            f.xyz(), f.lista(">u4"), f.u16()
        d["geo"].append(m)
    return d


def ossos_do_dna(d):
    """O lugar e o giro de cada osso em repouso, no espaço do arquivo, que tem o Y para cima. Cada um vem no espaço do pai, com
    os giros em graus."""
    mundo = []
    for i, (p, r) in enumerate(zip(d["pos"], d["giro"])):
        t = Matrix.Translation(Vector(p)) @ Matrix.Rotation(math.radians(r[2]), 4, "Z") @ Matrix.Rotation(math.radians(r[1]), 4, "Y") \
            @ Matrix.Rotation(math.radians(r[0]), 4, "X")
        mundo.append(t if i == 0 else mundo[int(d["pais"][i])] @ t)
    return dict(zip(d["ossos"], mundo))


def juntas_do_dna(d):
    return {n: np.array([t[0][3], -t[2][3], t[1][3]]) / 100 for n, t in ossos_do_dna(d).items()}


def esqueleto_do_dna(d):
    """As juntas como a Unreal as mostra: centímetros, X para a esquerda dele, Y para a frente e Z para cima; o Y de cada osso
    troca de sinal (a conta está em MetaHumanCharacterSkelMeshUtils.cpp, na engine)."""
    para_la, espelho, saida = np.array([[1, 0, 0], [0, 0, 1], [0, 1, 0]]), np.diag([1, -1, 1]), {}
    for i, (n, t) in enumerate(ossos_do_dna(d).items()):
        q = Matrix(para_la @ np.array(t.to_3x3()) @ espelho).to_quaternion()
        saida[n] = {"pai": d["ossos"][int(d["pais"][i])] if i else None, "p": (para_la @ np.array(t.translation)).tolist(), "r": [q.x, q.y, q.z, q.w]}
    return saida


def pesos_do_dna(d, malha):
    P = np.zeros((len(malha["pos"]), len(d["ossos"])), np.float32)
    for i, (w, j) in enumerate(malha["pesos"]):
        P[i, j] = w
    return P


def nivel(d, k):
    """O nível de detalhe k de um corpo inteiro em .dna: as faces e, por canto, o ponto e o lugar no mapa."""
    m = d["geo"][k]
    return SimpleNamespace(faces=[m["l_pos"][f] for f in m["faces"]], mapas=[m["uv"][m["l_uv"][f]] for f in m["faces"]],
                           v=np.stack([m["pos"][:, 0], -m["pos"][:, 2], m["pos"][:, 1]], 1) / 100, P=pesos_do_dna(d, m))


def corpo_de_prova(nome="m_tal_unw"):
    d = ler_dna(CORPOS + nome + ".dna")
    return SimpleNamespace(fino=nivel(d, 0), leve=nivel(d, 1), nomes=list(d["ossos"]), pais=d["pais"], juntas=juntas_do_dna(d),
                           esqueleto=esqueleto_do_dna(d), olhos=None)


def do_fbx(arquivo, virar=None):
    """O que a Unreal exportou: os triângulos de todas as malhas (pontos, mapa, material), os pesos, os ossos e a conta que
    levou o arquivo aos nossos eixos (`virar`: a do corpo serve à cabeça, que não tem pés para dizer onde é a frente)."""
    antes = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=arquivo, use_anim=False)
    novos = [o for o in bpy.data.objects if o not in antes]
    esqueleto = next(o for o in novos if o.type == "ARMATURE")
    juntas = {b.name: np.array(esqueleto.matrix_world @ b.head_local) for b in esqueleto.data.bones}
    if virar is None:
        x, z = juntas["upperarm_l"] - juntas["upperarm_r"], juntas["head"] - juntas["foot_l"]
        eixos = []
        for e in (x, z):                # o arquivo só troca eixos: fica o mais perto
            k = int(np.argmax(np.abs(e)))
            eixos.append(np.eye(3)[k] * np.sign(e[k]))
        virar = np.stack([eixos[0], np.cross(eixos[1], eixos[0]), eixos[1]])
        if ((juntas["ball_l"] - juntas["foot_l"]) @ virar[1]) > 0:
            raise RuntimeError("%s chegou espelhado: os pés apontam para trás" % arquivo)
        virar = virar * 10.0 ** -round(math.log10(np.linalg.norm(z) / 1.5))
    s = SimpleNamespace(v=[], tri=[], uv=[], mat=[], P=[], materiais=[], virar=virar, juntas={n: virar @ p for n, p in juntas.items()},
                        nomes=[b.name for b in esqueleto.data.bones])
    s.pais = {b.name: b.parent.name if b.parent else None for b in esqueleto.data.bones}
    onde, n = {nome: i for i, nome in enumerate(s.nomes)}, 0
    for o in (o for o in novos if o.type == "MESH" and o.vertex_groups):
        m = o.data
        m.calc_loop_triangles()
        v = pontos(o) @ np.array(o.matrix_world.to_3x3()).T + np.array(o.matrix_world.translation)
        s.v.append(v @ virar.T)
        cantos = np.empty(len(m.loops) * 2, np.float32)
        m.uv_layers[0].data.foreach_get("uv", cantos)
        cantos = cantos.reshape(-1, 2)
        s.tri.append(np.array([t.vertices[:] for t in m.loop_triangles]) + n)
        s.uv.append(cantos[np.array([t.loops[:] for t in m.loop_triangles])])
        s.mat.append(np.array([t.material_index for t in m.loop_triangles]) + len(s.materiais))
        s.materiais += [e.name for e in o.material_slots]
        P, grupos = np.zeros((len(v), len(s.nomes)), np.float32), {g.index: onde.get(g.name) for g in o.vertex_groups}
        for x in m.vertices:
            for g in x.groups:
                if grupos[g.group] is not None:
                    P[x.index, grupos[g.group]] = g.weight
        s.P.append(P)
        n += len(v)
    s.v, s.tri, s.uv, s.mat, s.P = (np.concatenate(a) for a in (s.v, s.tri, s.uv, s.mat, s.P))
    for o in novos:
        bpy.data.objects.remove(o)
    return s


def pelo_mapa(faces, mapas, n, fbx, quais):
    """Onde está, no corpo exportado, cada ponto de uma malha que tem o mesmo mapa (UV): o triângulo, a posição nele e a
    distância no mapa. A Epic usa o mesmo mapa em todos os corpos e níveis de detalhe (conferido: 0,7 mm no pior ponto)."""
    def no_primeiro_quadro(u):
        """O mapa do corpo vem um quadro ao lado do da cabeça: aqui os dois ficam entre 0 e 1."""
        return u - [np.floor(u[:, 0].mean()), 0]
    mapas = [no_primeiro_quadro(u) for u in mapas]
    tri, uv = fbx.tri[quais], np.array([no_primeiro_quadro(u) for u in fbx.uv[quais]])
    melhor = None
    for vira in (False, True):          # a Unreal guarda o mapa de cabeça para baixo; o arquivo pode vir dos dois jeitos
        q = uv.copy()
        if vira:
            q[..., 1] = 1 - q[..., 1]
        arvore_ = BVHTree.FromPolygons(np.column_stack([q.reshape(-1, 2), np.zeros(len(q) * 3)]).tolist(),
                                       np.arange(len(q) * 3).reshape(-1, 3).tolist())
        t, w, d = np.zeros(n, int), np.zeros((n, 3)), np.full(n, 9.0)
        for f, us in zip(faces, mapas):
            for i, u in zip(f, us):
                if d[i] < 1e-7:
                    continue
                c, _, k, longe = arvore_.find_nearest(Vector((*u, 0)))
                if longe < d[i]:
                    a, b, e = q[k]
                    x = np.linalg.lstsq(np.stack([b - a, e - a], 1), np.array(c)[:2] - a, rcond=None)[0]
                    p = np.clip([1 - x[0] - x[1], x[0], x[1]], 0, 1)
                    t[i], w[i], d[i] = k, p / p.sum(), longe
        usados = d < 9
        if melhor is None or d[usados].mean() < melhor[2][melhor[2] < 9].mean():
            melhor = (t, w, d)
    return tri[melhor[0]], melhor[1], melhor[2]


def corpo_exportado(pasta, monge):
    """O monge exportado, já nos níveis de detalhe da Epic: a forma e os pesos vêm dos FBX; as faces de cada nível, de um dos
    corpos prontos do plugin, que é a mesma malha com outra forma (cabeça e corpo numa peça só)."""
    do_corpo = do_fbx(pasta + monge + "_Body.fbx")
    da_cabeca = do_fbx(pasta + monge + "_Head.fbx", do_corpo.virar)
    # no arquivo os materiais são todos o mesmo cinza: quem diz o que é rosto e o que é olho é a ordem dos encaixes
    encaixes = [e.lower() for e, _ in json.load(open(pasta + monge + ".json", encoding="utf-8"))["malhas"]["Head"]["materiais"]]
    if len(encaixes) != len(da_cabeca.materiais):
        raise RuntimeError("a cabeça tem %d materiais no arquivo e %d encaixes na Unreal" % (len(da_cabeca.materiais), len(encaixes)))

    def do_encaixe(*comecos):
        return np.array([e.startswith(comecos) for e in encaixes])[da_cabeca.mat]
    d = ler_dna(CORPOS + "m_med_nrw.dna")
    nomes, onde = do_corpo.nomes, {n: i for i, n in enumerate(do_corpo.nomes)}
    # os ossos do rosto não existem no corpo: o peso deles vai para o ancestral que existe
    levar = np.zeros((len(da_cabeca.nomes), len(nomes)), np.float32)
    for i, n in enumerate(da_cabeca.nomes):
        while n not in onde and da_cabeca.pais[n]:
            n = da_cabeca.pais[n]
        levar[i, onde.get(n, onde["head"])] = 1
    da_cabeca.P = da_cabeca.P @ levar
    rosto = do_encaixe("head")
    niveis = []
    for k in (0, 1):
        m = nivel(d, k)
        n = len(m.v)
        na_cabeca = np.array([u[:, 0].mean() < 1 for u in m.mapas])     # o mapa da cabeça fica no primeiro quadro
        v, P, longe = np.zeros((n, 3)), np.zeros((n, len(nomes)), np.float32), np.full(n, 9.0)
        for parte, fbx, quais in ((na_cabeca, da_cabeca, rosto), (~na_cabeca, do_corpo, np.ones(len(do_corpo.tri), bool))):
            idx = np.where(parte)[0]
            tri, w, dist = pelo_mapa([m.faces[i] for i in idx], [m.mapas[i] for i in idx], n, fbx, quais)
            q = dist < np.minimum(longe, 9)
            v[q] = np.einsum("nk,nkj->nj", w[q], fbx.v[tri[q]])
            P[q] = np.einsum("nk,nkj->nj", w[q], fbx.P[tri[q]])
            longe[q] = dist[q]
        print("[CORPO] nível %d: %d pontos, o pior a %.5f no mapa" % (k, n, longe.max()))
        if longe.max() > 0.004:
            raise RuntimeError("o mapa do corpo exportado não é o do corpo pronto da Epic")
        niveis.append(SimpleNamespace(faces=m.faces, mapas=m.mapas, v=v, P=P / P.sum(1, keepdims=True).clip(1e-6)))
    quais = do_encaixe("eyeleft", "eyeright")
    pais = np.array([onde[do_corpo.pais[n]] if do_corpo.pais[n] else 0 for n in nomes])
    return SimpleNamespace(fino=niveis[0], leve=niveis[1], nomes=nomes, pais=pais, juntas=do_corpo.juntas,
                           olhos=SimpleNamespace(v=da_cabeca.v, tri=da_cabeca.tri[quais], uv=da_cabeca.uv[quais]))


def pele(corpo, nome="Corpo"):
    """O corpo leve como objeto do Blender, com o mapa."""
    m = corpo.leve
    o = nova(nome, m.v, m.faces)
    o.data.uv_layers.new(name="UV").data.foreach_set("uv", np.concatenate(m.mapas).astype(np.float32).ravel())
    return o


# ── 2. Malhas ─────────────────────────────────────────────────────────────────────────────────────────


def nova(nome, v, faces, liso=True):
    m = bpy.data.meshes.new(nome)
    m.from_pydata([tuple(p) for p in v], [], [tuple(int(i) for i in f) for f in faces])
    m.update()
    if liso:
        m.polygons.foreach_set("use_smooth", [True] * len(m.polygons))
    o = bpy.data.objects.new(nome, m)
    bpy.context.scene.collection.objects.link(o)
    return o


def pontos(o):
    a = np.empty(len(o.data.vertices) * 3, np.float32)
    o.data.vertices.foreach_get("co", a)
    return a.reshape(-1, 3).astype(np.float64)


def por_pontos(o, v):
    o.data.vertices.foreach_set("co", np.asarray(v, np.float32).ravel())
    o.data.update()


def normais(o):
    n = np.empty(len(o.data.vertices) * 3, np.float32)
    o.data.vertices.foreach_get("normal", n)
    return n.reshape(-1, 3).astype(np.float64)


def lados(o):
    e = np.empty(len(o.data.edges) * 2, np.int32)
    o.data.edges.foreach_get("vertices", e)
    return e.reshape(-1, 2)


def triangulos(o):
    o.data.calc_loop_triangles()
    return np.array([t.vertices[:] for t in o.data.loop_triangles])


def para_fora(o):
    bm = bmesh.new()
    bm.from_mesh(o.data)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    bm.to_mesh(o.data)
    bm.free()
    return o


def ilhas(bm):
    """Os pedaços soltos da malha, do maior para o menor."""
    visto, saida = set(), []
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
        saida.append(ilha)
    return sorted(saida, key=len, reverse=True)


def media_dos_vizinhos(a, e):
    """A média, em cada ponto, do valor dos pontos ligados a ele pelas arestas e."""
    s = np.zeros_like(a)
    np.add.at(s, e[:, 0], a[e[:, 1]])
    np.add.at(s, e[:, 1], a[e[:, 0]])
    return s / np.bincount(e.ravel(), minlength=len(a)).clip(1)[:, None]


def alisar(o, vezes=10, forca=0.5, volume=True):
    """Alisa a malha; com volume, cada ida tem a volta (Taubin) e a peça não encolhe."""
    v, e = pontos(o), lados(o)
    for _ in range(vezes):
        for f in ((forca, -forca * 1.04) if volume else (forca,)):
            v += (media_dos_vizinhos(v, e) - v) * f
    por_pontos(o, v)


def assar(o):
    """Aplica os modificadores do objeto na malha dele."""
    nova_malha = bpy.data.meshes.new_from_object(o.evaluated_get(bpy.context.evaluated_depsgraph_get()))
    velha = o.data
    o.modifiers.clear()
    if velha.shape_keys:
        o.shape_key_clear()
    o.data = nova_malha
    bpy.data.meshes.remove(velha)
    return o


def refazer(o, lado, vezes):
    """Refaz a malha em quadrados iguais, de `lado` metros, e alisa."""
    r = o.modifiers.new("R", "REMESH")
    r.mode, r.voxel_size = "VOXEL", lado
    assar(o)
    alisar(o, vezes)


def espessura(o, grossura, para=0):
    e = o.modifiers.new("E", "SOLIDIFY")
    e.thickness, e.offset = grossura, para
    return assar(o)


def arvore(objetos, folgas):
    """Uma árvore de busca só com várias peças, cada uma inchada pela sua folga."""
    vs, fs, n = [], [], 0
    for o, folga in zip(objetos, folgas):
        vs.append(pontos(o) + normais(o) * folga)
        fs += [tuple(i + n for i in f.vertices) for f in o.data.polygons]
        n += len(vs[-1])
    return BVHTree.FromPolygons(np.concatenate(vs).tolist(), fs)


def beiras(o):
    """Os laços de beira da malha, cada um em ordem (índices dos pontos)."""
    bm = bmesh.new()
    bm.from_mesh(o.data)
    viz = {}
    for e in bm.edges:
        if e.is_boundary:
            a, b = (x.index for x in e.verts)
            viz.setdefault(a, []).append(b)
            viz.setdefault(b, []).append(a)
    bm.free()
    lacos, visto = [], set()
    for i in viz:
        if i in visto:
            continue
        laco = [i]
        while laco:
            visto.add(laco[-1])
            proximo = [j for j in viz[laco[-1]] if j not in visto]
            if not proximo:
                break
            laco.append(proximo[0])
        lacos.append(laco)
    return lacos


# ── 3. Pano ───────────────────────────────────────────────────────────────────────────────────────────


def casca(nome, corpo, quem, folga, lado=0.009, vezes=12):
    """O molde de uma roupa: a pele de `quem` (máscara por ponto), afastada pela folga (por ponto) e refeita em quadrados."""
    v, faces = pontos(corpo), [tuple(p.vertices) for p in corpo.data.polygons]
    faces = [f for f in faces if all(quem[i] for i in f)]
    ids = np.unique(np.concatenate([np.array(f) for f in faces]))
    novo = -np.ones(len(v), int)
    novo[ids] = np.arange(len(ids))
    o = nova(nome, (v + normais(corpo) * np.asarray(folga)[:, None])[ids], [[novo[i] for i in f] for f in faces])
    bm = bmesh.new()
    bm.from_mesh(o.data)
    bmesh.ops.holes_fill(bm, edges=[e for e in bm.edges if e.is_boundary], sides=0)
    bm.to_mesh(o.data)
    bm.free()
    refazer(o, lado, vezes)
    bm = bmesh.new()                    # só o que está por fora: a concha de dentro, se sobrar alguma, é uma ilha à parte
    bm.from_mesh(o.data)
    bmesh.ops.delete(bm, geom=[x for ilha in ilhas(bm)[1:] for x in ilha], context="VERTS")
    bm.to_mesh(o.data)
    bm.free()
    return o


def cortar(o, ponto, normal):
    """Corta e joga fora o lado para onde a normal aponta."""
    bm = bmesh.new()
    bm.from_mesh(o.data)
    bmesh.ops.bisect_plane(bm, geom=bm.verts[:] + bm.edges[:] + bm.faces[:], plane_co=ponto, plane_no=normal, clear_outer=True, dist=1e-5)
    bm.to_mesh(o.data)
    bm.free()
    o.data.polygons.foreach_set("use_smooth", [True] * len(o.data.polygons))
    o.data.update()
    return o


def cortar_onde(o, campo):
    """Corta pela linha em que o campo (uma função que dá um número por ponto) passa por zero e joga fora o lado negativo: a
    beira sai na forma que se quiser, e não só reta."""
    bm = bmesh.new()
    bm.from_mesh(o.data)
    c = bm.verts.layers.float.new("campo")
    for x, valor in zip(bm.verts, campo(pontos(o))):
        x[c] = valor or 1e-9

    def cruza(e):
        return e.verts[0][c] * e.verts[1][c] < 0

    def fracao(e):
        a, b = (x[c] for x in e.verts)
        return a / (a - b)
    for e in sorted(filter(cruza, bm.edges), key=lambda e: abs(fracao(e) - 0.5), reverse=True):
        t = fracao(e) if cruza(e) else 0.5
        if min(t, 1 - t) < 0.2:         # um ponto quase na linha anda até ela: não sobra lasca de face na beira
            a, b = e.verts
            meio = a.co.lerp(b.co, t)
            perto = a if t < 0.5 else b
            perto.co, perto[c] = meio, 0
    for e in list(filter(cruza, bm.edges)):
        a = e.verts[0]
        _, novo = bmesh.utils.edge_split(e, a, fracao(e))
        novo[c] = 0
    pilha = list(bm.faces)
    while pilha:                        # cada trecho negativo de uma face vira uma face à parte
        f = pilha.pop()
        vs = f.verts[:]
        sinais = [np.sign(x[c]) for x in vs]
        if min(sinais) >= 0 or max(sinais) <= 0:
            continue
        i = next(i for i in range(len(vs)) if sinais[i] == 0 and sinais[(i + 1) % len(vs)] < 0)
        j = next(k for k in range(i + 1, i + len(vs)) if sinais[k % len(vs)] == 0)
        nova_face, _ = bmesh.utils.face_split(f, vs[i], vs[j % len(vs)])
        pilha += [f, nova_face]
    bmesh.ops.delete(bm, geom=[f for f in bm.faces if min(x[c] for x in f.verts) < 0], context="FACES")
    bm.verts.layers.float.remove(bm.verts.layers.float["campo"])
    bm.to_mesh(o.data)
    bm.free()
    o.data.polygons.foreach_set("use_smooth", [True] * len(o.data.polygons))
    o.data.update()
    return o


def farrapos(semente, n=26, fundo=(0.012, 0.050), fendas=0, fenda=0.10):
    """A beira de pano velho em volta de um círculo: quanto cada ângulo sobe acima da barra, em pontas e entalhes sorteados;
    com `fendas`, alguns entalhes são rasgos estreitos e fundos."""
    g = np.random.default_rng(semente)
    a = [(k + g.uniform(-0.36, 0.36)) / n * 2 * np.pi for k in range(n)]
    h = [g.uniform(*fundo) if k % 2 else g.uniform(0, fundo[0]) for k in range(n)]
    for k in g.choice(n, fendas, replace=False):
        meio = a[k] + np.pi / n
        a += [meio - 0.055, meio, meio + 0.055]
        h += [fundo[0], fenda * g.uniform(0.7, 1.2), fundo[0]]
    a, h = np.array(a) % (2 * np.pi), np.array(h)
    ordem = np.argsort(a)
    a, h = a[ordem], h[ordem]
    ks, fs = g.integers(30, 70, 4), g.uniform(0, 6.28, 4)
    return lambda x: np.interp(x % (2 * np.pi), np.concatenate([[a[-1] - 2 * np.pi], a, [a[0] + 2 * np.pi]]), np.concatenate([h[-1:], h, h[:1]])) \
        + 0.0016 * sum(np.sin(k * x + f) for k, f in zip(ks, fs))


def obstaculo(o, grossura=0.004, atrito=8):
    if "Col" not in o.modifiers:
        o.modifiers.new("Col", "COLLISION")
    c = o.collision
    c.thickness_outer, c.thickness_inner, c.cloth_friction, c.use_culling = grossura, 0.02, atrito, False


def cair(o, preso, quadros=45, tensao=18, dobra=0.6, massa=0.25, folga=0.004, proprio=True, alvo=None, sobra=0.0):
    """Deixa o pano cair em volta dos obstáculos e guarda a malha do último quadro. `preso` (0 a 1 por ponto) segura; com
    `alvo`, os presos andam até lá nos primeiros três quintos do tempo: é assim que a cintura e a boca da calça apertam. Com
    `sobra`, o pano é maior que o molde (0,1 = 10 %) e o que sobra vira dobra."""
    cena = bpy.context.scene
    cena.frame_start, cena.frame_end = 1, quadros
    g = o.vertex_groups.new(name="Preso")
    for i, w in enumerate(preso):
        if w > 0:
            g.add([i], float(w), "REPLACE")
    if alvo is not None:
        o.shape_key_add(name="Base")
        k = o.shape_key_add(name="Alvo")
        k.data.foreach_set("co", np.asarray(alvo, np.float32).ravel())
        for valor, quadro in ((0, 1), (1, int(quadros * 0.6))):
            k.value = valor
            k.keyframe_insert("value", frame=quadro)
    pano = o.modifiers.new("Pano", "CLOTH")
    q, c = pano.settings, pano.collision_settings
    q.quality, q.mass, q.air_damping = 7, massa, 2
    q.tension_stiffness = q.compression_stiffness = tensao
    q.shear_stiffness, q.bending_stiffness = tensao * 0.4, dobra
    q.tension_damping = q.compression_damping = q.shear_damping = 5
    q.bending_damping, q.shrink_min = 0.5, -sobra
    q.vertex_group_mass, q.pin_stiffness = "Preso", 2.0
    c.collision_quality, c.distance_min = 3, folga
    c.use_self_collision, c.self_distance_min, c.self_friction = proprio, 0.004, 5
    pano.point_cache.frame_start, pano.point_cache.frame_end = 1, quadros
    t = time.time()
    for quadro in range(1, quadros + 1):
        cena.frame_set(quadro)
    assar(o)
    print("[PANO] %s: %d pontos, %d quadros em %.0f s" % (o.name, len(o.data.vertices), quadros, time.time() - t), flush=True)
    return o


# ── 4. Tubos, tiras e contas ──────────────────────────────────────────────────────────────────────────


def contorno(pts, centro, eixo, lado, altura, faixa, n):
    """O raio de fora dos pontos perto dessa altura do eixo, em n ângulos: o contorno sem as reentrâncias."""
    outro, r = np.cross(eixo, lado), pts - centro
    a = r @ eixo
    perto = np.abs(a - altura) < faixa
    while perto.sum() < 14:
        faixa *= 1.4
        perto = np.abs(a - altura) < faixa
    ang = np.linspace(0, 2 * np.pi, n, endpoint=False)
    d = np.stack([np.cos(ang), np.sin(ang)], 1)
    apoio = (np.stack([r[perto] @ lado, r[perto] @ outro], 1) @ d.T).max(0)
    cosseno = d @ d.T
    return np.where(cosseno > 0.2, apoio[:, None] / np.maximum(cosseno, 0.2), 9).min(0)


def aneis(p, fechado=True):
    """As faces de uma grade [fileira][volta] de pontos; com `fechado`, a volta se fecha."""
    m, n = p.shape[:2]
    voltas = range(n if fechado else n - 1)
    return [(i * n + k, i * n + (k + 1) % n, (i + 1) * n + (k + 1) % n, (i + 1) * n + k) for i in range(m - 1) for k in voltas]


def tubo_de_pano(nome, pts, a, b, de, ate, folga, voltas=72, passo=0.006, perfil=None, faixa=0.012, frente=(0, -1, 0)):
    """Pano enrolado num membro, do ponto a ao b (de e ate em metros a partir de a), pelo contorno dos pontos. O perfil
    (ângulo, altura) soma ao raio. As bocas viram para dentro."""
    a, b = np.asarray(a, float), np.asarray(b, float)
    eixo = (b - a) / np.linalg.norm(b - a)
    lado = np.asarray(frente, float)
    lado = lado - eixo * (lado @ eixo)
    lado /= np.linalg.norm(lado)
    outro = np.cross(eixo, lado)
    hs, ang = np.arange(de, ate + passo / 2, passo), np.linspace(0, 2 * np.pi, voltas, endpoint=False)
    r = np.array([contorno(pts, a, eixo, lado, h, faixa, voltas) for h in hs])
    for _ in range(3):
        r[1:-1] = (r[:-2] + 2 * r[1:-1] + r[2:]) / 4
    r = r + folga
    if perfil is not None:
        r = r + perfil(*np.meshgrid(ang, hs))
    r = np.concatenate([r[:1] - 0.006, r[:1] - 0.001, r, r[-1:] - 0.001, r[-1:] - 0.006])
    hs = np.concatenate([[hs[0] + 0.004, hs[0] - 0.001], hs, [hs[-1] + 0.001, hs[-1] - 0.004]])
    p = a + eixo * hs[:, None, None] + r[..., None] * (np.cos(ang)[None, :, None] * lado + np.sin(ang)[None, :, None] * outro)
    return para_fora(nova(nome, p.reshape(-1, 3), aneis(p)))


def enrolado(passo, alto, giro=1, franzido=0.0008, semente=0):
    """O perfil da bandagem em espiral: cada volta cobre a de baixo, e o pano repuxa em rugas compridas."""
    g = np.random.default_rng(semente)
    fases, ks, ls = g.uniform(0, 6.28, (6, 2)), g.integers(1, 5, 6), g.uniform(500, 1100, 6)

    def f(a, h):
        t = (h / passo + giro * a / (2 * np.pi) + 0.05 * np.sin(2 * a + 5 * np.floor(h / passo))) % 1.0
        rugas_ = sum(np.sin(k * a + l * h + f0) for k, l, (f0, _) in zip(ks, ls, fases)) / 6
        return alto * (1 - t) * np.clip((1 - t) * 12, 0, 1) * np.clip(t * 14, 0, 1) ** 0.5 + franzido * rugas_
    return f


def rugas(semente, n=9, voltas=(1, 4), altura=(180, 700)):
    """Uma soma de ondas pelo ângulo e pela altura, de -1 a 1."""
    g = np.random.default_rng(semente)
    ks, ls = g.integers(voltas[0], voltas[1] + 1, n), g.uniform(*altura, n)
    fs, ps = g.uniform(0, 6.28, n), g.uniform(0.5, 1, n)
    return lambda a, h: sum(p * np.sin(k * a + l * h + f) for k, l, f, p in zip(ks, ls, fs, ps)) / n


def esfera(centro, raio, partes=1):
    bm = bmesh.new()
    bmesh.ops.create_icosphere(bm, subdivisions=partes, radius=raio)
    v, f = [np.array(x.co) + centro for x in bm.verts], [[x.index for x in q.verts] for q in bm.faces]
    bm.free()
    return v, f


def passos(p, passo):
    """A mesma linha com pontos a cada `passo`."""
    c = np.concatenate([[0], np.cumsum(np.linalg.norm(np.diff(p, axis=0), axis=1))])
    s = np.linspace(0, c[-1], int(c[-1] / passo) + 1)
    return np.stack([np.interp(s, c, p[:, j]) for j in range(p.shape[1])], 1)


def suave(p, vezes):
    for _ in range(vezes):
        m = p.copy()
        m[1:-1] = (p[:-2] + 2 * p[1:-1] + p[2:]) / 4
        p = m
    return p


def unidade(v):
    return v / np.linalg.norm(v, axis=-1, keepdims=True).clip(1e-9)


# ── 5. Ossos ────────────────────────────────────────────────────────────────────────────────────────
# Os que a roupa e a pele usam: os do esqueleto do Manny que toda animação do jogo mexe. Os outros ossos do MetaHuman (os
# que engordam o músculo quando a junta dobra) passam o peso para o ancestral que ficou.
_DEDOS = [d + "_metacarpal" for d in ("index", "middle", "ring", "pinky")] + [
    d + "_" + p for d in ("thumb", "index", "middle", "ring", "pinky") for p in ("01", "02", "03")]
_LADO = ["clavicle", "upperarm", "upperarm_twist_01", "upperarm_twist_02", "lowerarm", "lowerarm_twist_01", "lowerarm_twist_02", "hand",
         *_DEDOS, "thigh", "thigh_twist_01", "thigh_twist_02", "calf", "calf_twist_01", "calf_twist_02", "foot", "ball"]
OSSOS = ["pelvis", "spine_01", "spine_02", "spine_03", "spine_04", "spine_05", "neck_01", "neck_02", "head"] + [
    n + s for n in _LADO for s in ("_l", "_r")]


def reunir(P, nomes, pais, guarda=OSSOS):
    """Os pesos só nos ossos guardados. Devolve os pesos, os nomes e o pai de cada um entre os que ficaram."""
    guarda = [n for n in guarda if n in nomes]
    onde = {n: i for i, n in enumerate(guarda)}

    def sobe(k):
        while nomes[k] not in onde and k != 0:
            k = int(pais[k])
        return onde.get(nomes[k])
    Q = np.zeros((len(P), len(guarda)), np.float32)
    for j in range(len(nomes)):
        Q[:, sobe(j) or 0] += P[:, j]
    dos_pais = []
    for n in guarda:
        k = nomes.index(n)
        dos_pais.append(sobe(int(pais[k])) if k != 0 and n != guarda[0] else None)
    return Q / Q.sum(1, keepdims=True).clip(1e-6), guarda, dos_pais


def poucos(Q, n=8):
    """No máximo n ossos por ponto, sem os pesos que não se veem, somando 1."""
    Q = Q.copy()
    np.put_along_axis(Q, np.argsort(-Q, 1)[:, n:], 0, 1)
    Q[Q < 0.004] = 0
    return Q / Q.sum(1, keepdims=True)


def mais_perto(p, v, tri, Q):
    """Os pesos do ponto mais próximo de cada p na superfície (v, tri), pela posição dentro do triângulo."""
    arv, saida = BVHTree.FromPolygons(v.tolist(), tri.tolist()), np.zeros((len(p), Q.shape[1]), np.float32)
    for i, q in enumerate(p):
        c, _, k, _ = arv.find_nearest(Vector(q))
        a, b, d = v[tri[k]]
        s, t = np.linalg.lstsq(np.stack([b - a, d - a], 1), np.array(c) - a, rcond=None)[0]
        w = np.clip([1 - s - t, s, t], 0, 1)
        saida[i] = (w / w.sum()) @ Q[tri[k]]
    return saida


def espalhar(Q, e, vezes, quem=None):
    """Passa os pesos adiante pelas arestas, para a dobra não quebrar num ponto só."""
    for _ in range(vezes):
        m = 0.5 * Q + 0.5 * media_dos_vizinhos(Q, e)
        Q = m if quem is None else np.where(quem[:, None], m, Q)
    return Q


def girar(*giros):
    """Giros em graus, um depois do outro: ("X", 30) em volta do eixo do mundo."""
    m = Matrix.Identity(3)
    for eixo, graus in giros:
        m = Matrix.Rotation(math.radians(graus), 3, eixo) @ m
    return np.array(m)


POSES = {                               # poses de prova: onde a roupa costuma furar
    "repouso": {},
    "guarda": {"upperarm_l": girar(("X", -48), ("Z", 28)), "lowerarm_l": girar(("X", -78), ("Z", -30)), "upperarm_r": girar(("X", -30), ("Z", -30)),
               "lowerarm_r": girar(("X", -95), ("Z", 35)), "thigh_l": girar(("X", -32), ("Y", -6)), "calf_l": girar(("X", 42)),
               "thigh_r": girar(("X", 14), ("Y", 10)), "calf_r": girar(("X", 24)), "foot_r": girar(("X", -30)), "spine_02": girar(("X", 8), ("Z", -14))},
    "chute": {"thigh_l": girar(("X", -98)), "calf_l": girar(("X", 14)), "foot_l": girar(("X", 20)), "spine_02": girar(("X", -14)),
              "thigh_r": girar(("X", 12)), "calf_r": girar(("X", 14)), "upperarm_l": girar(("X", 20)), "upperarm_r": girar(("X", -50)),
              "lowerarm_r": girar(("X", -70))},
    "lateral": {"thigh_r": girar(("Y", 78)), "calf_r": girar(("Y", -8)), "spine_02": girar(("Y", -24)), "upperarm_l": girar(("X", -40)),
                "lowerarm_l": girar(("X", -80)), "upperarm_r": girar(("X", 20)), "lowerarm_r": girar(("X", -60))},
    "agacha": {"thigh_l": girar(("X", -88), ("Y", -16)), "calf_l": girar(("X", 118)), "thigh_r": girar(("X", -88), ("Y", 16)),
               "calf_r": girar(("X", 118)), "spine_02": girar(("X", 24))},
    "passo": {"thigh_l": girar(("X", -36)), "calf_l": girar(("X", 16)), "thigh_r": girar(("X", 28)), "calf_r": girar(("X", 34)),
              "upperarm_l": girar(("X", 30)), "upperarm_r": girar(("X", -34)), "lowerarm_l": girar(("X", -40)), "lowerarm_r": girar(("X", -60))},
}


def posar(v, Q, guarda, pais, juntas, pose):
    """Cada osso gira em volta da própria junta e leva os filhos; a pele é a média pesada."""
    contas = []
    for n, pai in zip(guarda, pais):    # o pai vem sempre antes do filho
        r = np.eye(4)
        if n in POSES[pose]:
            r[:3, :3] = POSES[pose][n]
            r[:3, 3] = juntas[n] - r[:3, :3] @ juntas[n]
        contas.append(r if pai is None else contas[pai] @ r)
    m = (Q @ np.stack(contas).reshape(len(guarda), 16)).reshape(-1, 4, 4)
    return np.einsum("nij,nj->ni", m, np.column_stack([v, np.ones(len(v))]))[:, :3]


# ── 6. A foto ───────────────────────────────────────────────────────────────────────────────────────


class No:
    """Conta com nós de material sem escrever nó por nó."""

    def __init__(self, material_):
        material_.use_nodes = True
        self.nt = material_.node_tree
        self.nt.nodes.clear()

    def novo(self, classe, nome=None, **entradas):
        n = self.nt.nodes.new("ShaderNode" + classe)
        if nome:
            n.name = nome
        for k, v in entradas.items():
            self.por(n.inputs[k.replace("_", " ")], v)
        return n

    def por(self, entrada, valor):
        if isinstance(valor, bpy.types.NodeSocket):
            self.nt.links.new(valor, entrada)
        else:
            entrada.default_value = valor

    def conta(self, op, a, b=0.0, prende=False):
        n = self.nt.nodes.new("ShaderNodeMath")
        n.operation, n.use_clamp = op, prende
        self.por(n.inputs[0], a)
        self.por(n.inputs[1], b)
        return n.outputs[0]

    def mais(self, a, b, **k):
        return self.conta("ADD", a, b, **k)

    def menos(self, a, b, **k):
        return self.conta("SUBTRACT", a, b, **k)

    def vezes(self, a, b, **k):
        return self.conta("MULTIPLY", a, b, **k)

    def entre(self, x, a, b, c=0.0, d=1.0):
        """x de a a b vira c a d, em curva."""
        n = self.nt.nodes.new("ShaderNodeMapRange")
        n.interpolation_type = "SMOOTHSTEP"
        for i, v in enumerate((x, a, b, c, d)):
            self.por(n.inputs[i], v)
        return n.outputs[0]


def estudio(amostras=24):
    """Uma luz quente de um lado e uma fria de trás, como no Pátio, num chão escuro."""
    cena = bpy.context.scene
    cena.render.engine, cena.cycles.device = "CYCLES", "CPU"
    cena.cycles.samples, cena.cycles.use_denoising = amostras, True
    cena.view_settings.view_transform = "Standard"
    cena.world = bpy.data.worlds.new("Ceu")
    cena.world.use_nodes = True
    fundo = cena.world.node_tree.nodes["Background"].inputs
    fundo[0].default_value, fundo[1].default_value = (0.30, 0.34, 0.42, 1), 0.35
    for onde, forca, lado, cor in (((-2.2, -3, 3.2), 190, 1.2, (1, 0.86, 0.7)), ((3, 1.5, 2.6), 150, 1.0, (0.6, 0.75, 1)),
                                   ((2.4, -2.6, 1.2), 40, 2, (1, 0.95, 0.9))):
        luz = bpy.data.lights.new("Luz", "AREA")
        luz.energy, luz.size, luz.color = forca, lado, cor
        o = bpy.data.objects.new("Luz", luz)
        cena.collection.objects.link(o)
        o.location = onde
        o.rotation_euler = (Vector((0, 0, 1.0)) - Vector(onde)).to_track_quat("-Z", "Y").to_euler()
    bpy.ops.mesh.primitive_plane_add(size=12)
    bpy.context.object.name = "Chao"
    bpy.context.object.data.materials.append(material("Chao", (0.12, 0.12, 0.13), aspero=0.8))
    cam = bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam"))
    cena.collection.objects.link(cam)
    cena.camera = cam


LADOS = {"frente": (-90, 1.15), "lado": (0, 1.15), "costas": (90, 1.15), "quina": (-50, 1.15), "jogo": (-90, 2.6)}      # giro e altura


def fotos(prefixo, quais, dist=4.4, alvo=(0, 0, 0.92), tamanho=(640, 960), lente=70):
    cena = bpy.context.scene
    cena.camera.data.lens = lente
    cena.render.resolution_x, cena.render.resolution_y = tamanho
    for q in quais:
        giro, alto = LADOS[q]
        onde = Vector((dist * math.cos(math.radians(giro)), dist * math.sin(math.radians(giro)), alto))
        cena.camera.location = onde
        cena.camera.rotation_euler = (Vector(alvo) - onde).to_track_quat("-Z", "Y").to_euler()
        cena.render.filepath = prefixo + "_" + q + ".png"
        bpy.ops.render.render(write_still=True)

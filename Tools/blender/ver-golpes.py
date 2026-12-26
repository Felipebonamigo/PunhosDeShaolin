# PUNHOS DE SHAOLIN — vê no Blender, em folhas de fotos, as animações feitas de contas, sem abrir a Unreal.
#   blender -b --factory-startup -P Tools/blender/ver-golpes.py -- <script[,script]> <pasta das fotos> [quem[+alvo][@vista][@seg,seg,...]] ...
# Roda só a parte das poses do script (entre "# ── 2. As poses" e a próxima seção) com as mesmas contas que vão para o
# jogo: aqui o pose_de lê o Art/Pecas/Poses.json (Tools/tirar-poses.py) e o gravar guarda os quadros em vez de criar asset.
# Os corpos são os vestidos (Art/<quem>/Traje, do vestir.py e do alfaiate.py), com as juntas de cada um, como na Unreal.
# Com dois scripts de montagem, separados por vírgula, valem as animações dos dois: o monge de um com o alvo do outro.
# "Long_CoiceDoDragao+Sombra_CoiceDoDragao" põe os dois na mesma foto, de frente um para o outro a 1 m, como o jogo põe: as
# partes somem na hora da Data/Finalizacoes.csv, e o texto diz a quantos cm da parte a arma passa nessa hora.
import csv
import json
import math
import os
import re
import sys
import types

import bpy
import numpy as np
from mathutils import Matrix, Vector

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FOTOS, COLUNAS, LADO = 12, 6, 270
ESCALA = {"Long": 1.0, "Shen": 1.04, "Sombra": 0.98, "Garra": 1.06, "Bruto": 1.38, "Arqueiro": 1.0,
          "GraoPresa": 1.5, "Gigante": 1.75, "Feiticeiro": 1.18, "GuardaDaTorre": 1.08, "AlmaPresa": 1.0}     # a dos Blueprints
VISTAS = {"lado": ((0.5, -6.0, 1.45), (0.5, 0.0, 0.95), 27), "quina": ((3.3, -3.7, 2.6), (0.5, 0.0, 0.85), 27),
          "jogo": ((0.5, -8.0, 4.2), (0.5, 0.0, 0.9), 20), "cima": ((0.5, -1.2, 6.5), (0.5, 0.0, 0.8), 25), "atras": ((-3.0, -3.7, 2.6), (0.5, 0.0, 0.85), 27)}
PARTES = {"cabeca": ("head", "neck_01"), "bracoEsquerdo": ("upperarm_l", "upperarm_l"), "bracoDireito": ("upperarm_r", "upperarm_r"),
          "pernaEsquerda": ("thigh_l", "calf_l"), "pernaDireita": ("thigh_r", "calf_r")}     # o osso que some, e a junta que leva o golpe

argumentos = sys.argv[sys.argv.index("--") + 1:]
roteiros, saida, pedidos = argumentos[0].split(","), argumentos[1], argumentos[2:]
os.makedirs(saida, exist_ok=True)


# ── 1. A Unreal de mentira: só o que a parte das poses toca ──────────────────────────────────────────────
class Nada(types.ModuleType):
    def __getattr__(self, nome):
        return Nada(nome)

    def __call__(self, *a, **k):
        return Nada("nada")


unreal = Nada("unreal")
unreal.Paths = types.SimpleNamespace(project_dir=lambda: RAIZ.replace("\\", "/") + "/", convert_relative_path_to_full=lambda p: p)
sys.modules["unreal"] = unreal
ANIMACOES = json.load(open(os.path.join(RAIZ, "Art", "Pecas", "Poses.json"), encoding="utf-8"))
FEITAS = {}


def do_script(nome):
    return open(os.path.join(RAIZ, "Tools", nome), encoding="utf-8").read()


def trecho(arquivo, de, ate):
    return do_script(arquivo).split(de)[1].split("\n", 1)[1].split(ate)[0]


def pose_de(caminho, fracao):
    quadros = ANIMACOES[caminho.split("/")[-1]]
    q = quadros[min(len(quadros) - 1, round(fracao * (len(quadros) - 1)))]
    pose = {o: (tuple(v[:3]), tuple(v[3:])) for o, v in q.items()}
    pose["root"] = ((0.0, 0.0, 0.0), (0.0, 0.0, 0.0, 1.0))
    return pose


for roteiro in roteiros:
    g = {"__name__": "ver", "__file__": roteiro}
    exec(compile(do_script("montar-pc06.py").split("# ── 1. O botão")[0], "montar-pc06.py", "exec"), g)
    g.update(json=json, pose_de=pose_de, trecho=trecho, gravar=lambda nome, dura, quadro: FEITAS.setdefault(nome, (dura, quadro)) and nome,
             montagem=lambda nome, seq, *a: seq, carregar=Nada)
    texto = open(roteiro, encoding="utf-8").read()
    partes = re.split(r"(?m)^# ── 2\. .*$", texto, maxsplit=1)
    if len(partes) != 2:
        raise RuntimeError("não achei a seção '# ── 2. As poses' em " + roteiro)
    exec(compile("\n" * partes[0].count("\n") + re.split(r"(?m)^# ── ", partes[1], maxsplit=1)[0], roteiro, "exec"), g)

# ── 2. Os corpos, em cm da Unreal ─────────────────────────────────────────────────────────────────────────
do_corte = do_script("blender/cortar-corpo.py")
for funcao in ("familia", "vestido"):
    exec("def " + funcao + do_corte.split("def " + funcao)[1].split("\n\n\n")[0])
TINTAS = {"Tunica": (0.10, 0.09, 0.12), "Capuz": (0.07, 0.06, 0.09), "Rosto": (0.30, 0.24, 0.19), "Faixa": (0.45, 0.05, 0.05), "Vivo": (0.5, 0.3, 0.1),
          "Calca": (0.16, 0.14, 0.16), "Tiras": (0.36, 0.31, 0.25), "Luvas": (0.2, 0.16, 0.13), "Laminas": (0.6, 0.6, 0.65),
          "Couro": (0.42, 0.20, 0.09), "Madeira": (0.35, 0.10, 0.04), "Penas": (0.85, 0.80, 0.68)}
DO_DONO = {"Long": {"Tunica": (0.75, 0.30, 0.05), "Calca": (0.75, 0.30, 0.05)}, "Shen": {"Tunica": (0.35, 0.30, 0.22), "Calca": (0.35, 0.30, 0.22)},
           "Arqueiro": {"Tunica": (0.22, 0.24, 0.19), "Capuz": (0.62, 0.56, 0.44)},
           "GraoPresa": {"Tunica": (0.30, 0.10, 0.06)}, "Gigante": {}, "Feiticeiro": {"Tunica": (0.08, 0.16, 0.10)},
           "GuardaDaTorre": {"Placas": (0.10, 0.22, 0.17), "Penas": (0.40, 0.04, 0.06)}, "AlmaPresa": {"Tunica": (0.25, 0.40, 0.62), "Capuz": (0.25, 0.40, 0.62)}}


def matriz(p, q):
    x, y, z, w = q
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w), p[0]],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w), p[1]],
                     [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y), p[2]], [0, 0, 0, 1]])


def cor_lisa(nome, cor):
    m = bpy.data.materials.new(nome)
    m.diffuse_color = (*cor, 1)
    return m


class Corpo:
    """Um lutador vestido: o giro de cada osso vem da pose; a distância entre as juntas, do corpo dele (só a bacia anda com a pose)."""
    def __init__(self, quem):
        ficha, v, peso, tri, _, de = vestido(quem)
        ossos = ficha["esqueleto"]
        self.quem, self.escala, self.peso, self.ossos = quem, ESCALA[quem], peso, ficha["ossos"]
        self.v4 = np.hstack([v, np.ones((len(v), 1))])
        self.pais = {n: d["pai"] for n, d in ossos.items()}
        self.repouso = {n: matriz(d["p"], d["r"]) for n, d in ossos.items()}
        self.volta = np.array([np.linalg.inv(self.repouso[n]) for n in self.ossos])
        self.local = {n: (np.linalg.inv(self.repouso[p]) @ self.repouso[n] if p in ossos else self.repouso[n]) for n, p in self.pais.items()}
        self.alto_da_bacia = self.repouso["pelvis"][2, 3] / 95.897         # a do Manny
        self.sem = {parte: familia(osso, ossos) for parte, (osso, _) in PARTES.items()}
        me = bpy.data.meshes.new(quem)
        me.from_pydata(v.tolist(), [], tri.tolist())
        nomes = list(dict.fromkeys(de))
        for nome in nomes:
            pele = (0.62, 0.40, 0.28) if nome.startswith("Pele") else (0.12, 0.10, 0.09)
            me.materials.append(cor_lisa(quem + nome, DO_DONO.get(quem, {}).get(nome, TINTAS.get(nome, pele))))
        me.polygons.foreach_set("material_index", [nomes.index(n) for n in de])
        me.polygons.foreach_set("use_smooth", [True] * len(me.polygons))
        self.objeto = bpy.data.objects.new(quem, me)
        cena.collection.objects.link(self.objeto)

    def posar(self, pose, x, giro, sem=()):
        """Põe o corpo na pose, em pé em `x` e virado `giro` graus (o rosto vai de +Y para a frente do jogo, +X). Devolve onde cada
        osso ficou, em cm do mundo."""
        ficou = {}

        def achar(n):
            if n not in ficou:
                m = self.local[n].copy()
                if n in pose:
                    m[:3, :3] = matriz((0, 0, 0), pose[n][1])[:3, :3]
                    if n == "pelvis":
                        m[:3, 3] = np.array(pose[n][0]) * self.alto_da_bacia
                    elif n.startswith("weapon"):        # a corda e a flecha do Arqueiro: o lugar e o tamanho também vêm da pose
                        m[:3, 3] = pose[n][0]
                        m[:3, :3] *= pose[n][2][0] if len(pose[n]) > 2 else 1.0
                ficou[n] = achar(self.pais[n]) @ m if self.pais[n] in self.local else m
            return ficou[n]
        meio = math.radians(giro - 90.0) / 2
        no_mundo = matriz((x, 0, 0), (0, 0, math.sin(meio), math.cos(meio))) @ np.diag([self.escala] * 3 + [1])
        cada = {n: no_mundo @ achar(n) for n in self.ossos}
        pele = np.array(list(cada.values())) @ self.volta
        for parte in sem:           # como o HideBone: tudo desaba na junta do pai
            pai = no_mundo @ achar(self.pais[PARTES[parte][0]])
            for i, n in enumerate(self.ossos):
                if n in self.sem[parte]:
                    pele[i] = 0
                    pele[i][:3, 3] = pai[:3, 3]
        v = np.einsum("nij,nj->ni", (self.peso @ pele.reshape(len(pele), 16)).reshape(-1, 4, 4), self.v4)[:, :3]
        self.objeto.data.vertices.foreach_set("co", (v * (0.01, -0.01, 0.01)).astype(np.float32).ravel())
        self.objeto.data.update()
        return cada


bpy.ops.wm.read_factory_settings(use_empty=True)
cena = bpy.context.scene
CORPOS = {}


def corpo_de(nome):
    quem = nome.split("_")[1]
    if quem not in CORPOS:
        CORPOS[quem] = Corpo(quem)
    return CORPOS[quem]


# ── 3. A cena ─────────────────────────────────────────────────────────────────────────────────────────────
bpy.ops.mesh.primitive_plane_add(size=14, location=(0.5, 0, 0))
bpy.context.object.data.materials.append(cor_lisa("Chao", (0.30, 0.30, 0.32)))
bpy.ops.mesh.primitive_cylinder_add(radius=0.019, depth=1.0)
haste = bpy.context.object
haste.data.materials.append(cor_lisa("Haste", (0.75, 0.55, 0.2)))
cena.render.engine = "BLENDER_WORKBENCH"
s_ = cena.display.shading
s_.light, s_.color_type, s_.show_cavity, s_.show_shadows = "STUDIO", "MATERIAL", True, True
cena.render.resolution_x = cena.render.resolution_y = LADO
cena.render.image_settings.file_format = "PNG"
for campo in ("date", "time", "render_time", "frame", "frame_range", "memory", "hostname", "camera", "lens", "scene", "marker", "filename", "sequencer_strip",
              "labels"):
    if hasattr(cena.render, "use_stamp_" + campo):
        setattr(cena.render, "use_stamp_" + campo, False)
cena.render.use_stamp = cena.render.use_stamp_note = True
cena.render.stamp_font_size = 15
olho = bpy.data.objects.new("Camera", bpy.data.cameras.new("Camera"))
cena.collection.objects.link(olho)
cena.camera = olho


def foto(legenda):
    cena.render.stamp_note_text = legenda
    cena.render.filepath = os.path.join(saida, "_.png")
    bpy.ops.render.render(write_still=True)
    im = bpy.data.images.load(cena.render.filepath)
    q = np.array(im.pixels[:]).reshape(LADO, LADO, 4)[::-1]
    bpy.data.images.remove(im)
    os.remove(cena.render.filepath)
    return q


def ate_o_trecho(p, a, b):
    t = np.clip((p - a) @ (b - a) / max(1e-6, (b - a) @ (b - a)), 0, 1)
    return float(np.linalg.norm(a + (b - a) * t - p))


def armas(ossos, de_bastao, lanca=False):
    """Os trechos que batem: as mãos, as canelas e os pés ou, com o Shen, o bastão."""
    def p(n):
        return ossos[n][:3, 3]
    if de_bastao:
        m = ossos["hand_r"]
        onde, para = (m @ np.array([*g["NO_PUNHO"], 1.0]))[:3], m[:3, :3] @ np.array(g["NA_MAO"])
        return {"bastão": (onde - para * g["PE"], onde + para * (172.0 if lanca else g["PONTA"]))}
    return {"mão E": (p("hand_l"), p("middle_02_l")), "mão D": (p("hand_r"), p("middle_02_r")), "pé E": (p("foot_l"), p("ball_l")),
            "pé D": (p("foot_r"), p("ball_r")), "canela E": (p("calf_l"), p("foot_l")), "canela D": (p("calf_r"), p("foot_r"))}


FINAIS = {linha["Id"][0].upper() + linha["Id"][1:]: linha for linha in csv.DictReader(open(os.path.join(RAIZ, "Data", "Finalizacoes.csv"), encoding="utf-8"))}


def desenhar(pedido):
    nomes, *resto = pedido.split("@")
    quem, _, vitima = nomes.partition("+")
    quem, vitima = ("A_" + n if n and not n.startswith("A_") else n for n in (quem, vitima))
    vista = next((r for r in resto if r in VISTAS), "quina")
    dura, quadro = FEITAS[quem]
    if vitima and abs(FEITAS[vitima][0] - dura) > 0.01:
        raise RuntimeError("%s dura %.2f s e %s, %.2f s" % (quem, dura, vitima, FEITAS[vitima][0]))
    final = FINAIS.get(quem.split("_", 2)[2])
    cortes = [(float(h), p) for h, p in (c.split(":") for c in final["Cortes"].split())] if vitima and final else []
    tempos = next(([float(x) for x in r.split(",")] for r in resto if r not in VISTAS), None) or [dura * k / (FOTOS - 1) for k in range(FOTOS)]
    um, outro = corpo_de(quem), corpo_de(vitima) if vitima else None
    for c in CORPOS.values():
        c.objeto.hide_render = c not in (um, outro)
    lugar, mira, campo = VISTAS[vista]
    if not vitima:          # um chefe enche a foto: a câmera se afasta tanto quanto ele cresce
        k = max(1.0, um.escala)
        lugar, mira = (0.5 + (lugar[0] - 0.5) * k, lugar[1] * k, lugar[2] * k), (mira[0], mira[1] * k, mira[2] * k)
    olho.data.angle = math.radians(campo)
    olho.matrix_world = Matrix.Translation(lugar) @ (Vector(mira) - Vector(lugar)).to_track_quat("-Z", "Y").to_matrix().to_4x4()
    bastao = um.quem in ("Shen", "GuardaDaTorre")
    haste.hide_render = not bastao

    def por(t, sem=()):
        ossos = um.posar(quadro(min(1.0, t / dura)), 0.0 if vitima else 50.0, 0.0)
        dela = outro.posar(FEITAS[vitima][1](min(1.0, t / dura)), 100.0, 180.0, sem) if vitima else {}
        batem = armas(ossos, bastao, um.quem == "GuardaDaTorre")
        if bastao:
            a, b = (Vector((p[0] / 100, -p[1] / 100, p[2] / 100)) for p in batem["bastão"])
            haste.matrix_world = (Matrix.Translation((a + b) / 2) @ (b - a).to_track_quat("Z", "Y").to_matrix().to_4x4()
                                  @ Matrix.Diagonal((1, 1, (b - a).length, 1)))
        return ossos, dela, batem
    for hora, parte in cortes:
        _, dela, batem = por(hora)
        alvo = dela[PARTES[parte][1]][:3, 3]
        perto = sorted((ate_o_trecho(alvo, *t), n) for n, t in batem.items())[:2]
        print("[GOLPE] %s %.2f s, %s em (%.0f, %.0f, %.0f): %s" % (quem, hora, parte, *alvo, "; ".join("%s a %.0f cm" % (n, d) for d, n in perto)))
    for dono in ("", "do alvo ") if vitima else ("",):
        baixo = (999.0, 0.0, "")
        for k in range(int(dura * 30) + 1):
            ossos, dela, batem = por(k / 30)
            alturas = [(ossos if not dono else dela)[n][2, 3] for n in ("ball_l", "ball_r", "hand_l", "hand_r", "calf_l", "calf_r", "head", "pelvis")]
            alturas.append(min(p[2] for p in batem["bastão"]) if bastao and not dono else 999.0)
            z = min(alturas)
            if z < baixo[0]:
                baixo = (z, k / 30, ("dedos E", "dedos D", "mão E", "mão D", "joelho E", "joelho D", "cabeça", "bacia", "bastão")[alturas.index(z)])
        print("[GOLPE] %s: o ponto mais baixo %sé %s, a %.0f cm, aos %.2f s" % (quem, dono, baixo[2], baixo[0], baixo[1]))
    quadros = []
    for t in tempos:
        por(t, [p for h, p in cortes if t >= h + 0.012])
        quadros.append(foto("%.2f" % t))
    colunas = min(COLUNAS, len(quadros))
    quadros += [np.zeros_like(quadros[0])] * (-len(quadros) % colunas)
    folha = np.vstack([np.hstack(quadros[i:i + colunas]) for i in range(0, len(quadros), colunas)])[::-1]
    im = bpy.data.images.new("folha", folha.shape[1], folha.shape[0])
    im.pixels = folha.ravel()
    im.filepath_raw = os.path.join(saida, nomes.replace("+", "_x_") + ("" if vista == "quina" else "_" + vista) + ".png")
    im.file_format = "PNG"
    im.save()
    bpy.data.images.remove(im)


for pedido in pedidos or sorted(FEITAS):
    desenhar(pedido)

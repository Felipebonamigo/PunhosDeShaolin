# PUNHOS DE SHAOLIN — as poses por estado, o tremor e o ritmo dos golpes do PC-03 (depois do Tools/montar-pc03.py).
# Roda dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc03-poses.py
# Pode rodar de novo: refaz as animações e os valores por cima.
# Cria:
#   Content/PunhosDeShaolin/Animacoes/ A_Pose_NoAr, A_Pose_Caido, A_Pose_Levantar, A_Pose_Tonto e as montagens
#                                      AM_Pose_* (e AM_Pose_Guarda, da mira do fuzil do modelo: as mãos à frente)
#   Content/PunhosDeShaolin/Efeitos/   BP_TremorAcerto (onda de 0,15 s)
# O modelo da Unreal não tem ninguém deitado (as mortes dele acabam em pé e o ragdoll assume), então as poses são
# contas sobre os quadros do Manny: provisórias, até virem as do monge.
import math
import unreal

ANIMS = "/Game/PunhosDeShaolin/Animacoes"
EFEITOS = "/Game/PunhosDeShaolin/Efeitos"
LUTADORES = "/Game/PunhosDeShaolin/Lutadores"
MANNY = "/Game/Characters/Mannequins/Anims"
QPS = 30

ferramentas = unreal.AssetToolsHelpers.get_asset_tools()
biblioteca = unreal.EditorAssetLibrary
leitura = unreal.AnimationLibrary


def carregar(caminho):
    asset = unreal.load_asset(caminho)
    if not asset:
        raise RuntimeError("não achei " + caminho)
    return asset


def criar(nome, pasta, classe, fabrica):
    caminho = pasta + "/" + nome
    if biblioteca.does_asset_exist(caminho):
        return unreal.load_asset(caminho)
    asset = ferramentas.create_asset(nome, pasta, classe, fabrica)
    if not asset:
        raise RuntimeError("não consegui criar " + caminho)
    return asset


# ── Contas de rotação (x, y, z, w) ────────────────────────────────────────────────────────────────────────
def vezes(a, b):   # primeiro b, depois a
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw, aw * bw - ax * bx - ay * by - az * bz)


def giro(eixo, graus):
    s, c = math.sin(math.radians(graus) / 2), math.cos(math.radians(graus) / 2)
    return (eixo[0] * s, eixo[1] * s, eixo[2] * s, c)


def girar(q, v):
    r = vezes(vezes(q, (v[0], v[1], v[2], 0.0)), (-q[0], -q[1], -q[2], q[3]))
    return r[:3]


def misturar(a, b, t):
    if sum(x * y for x, y in zip(a, b)) < 0:
        b = tuple(-x for x in b)
    m = tuple(x + (y - x) * t for x, y in zip(a, b))
    n = math.sqrt(sum(x * x for x in m))
    return tuple(x / n for x in m)


def suave(t):
    return t * t * (3 - 2 * t)


# ── Poses: {osso: (posição, rotação)}, no espaço do pai ───────────────────────────────────────────────────
def pose_de(caminho, fracao):
    seq = carregar(MANNY + caminho)
    saida = {}
    for osso in leitura.get_animation_track_names(seq):
        t = leitura.get_bone_pose_for_time(seq, osso, seq.get_play_length() * fracao, False)
        p, r = t.translation, t.rotation
        saida[str(osso)] = ((p.x, p.y, p.z), (r.x, r.y, r.z, r.w))
    saida["root"] = ((0.0, 0.0, 0.0), (0.0, 0.0, 0.0, 1.0))
    return saida


def tombar(pose, graus, altura, atras=0.0):
    """Tomba o corpo de costas (a cabeça para trás; o rosto do Manny olha para +Y) com a bacia nessa altura."""
    nova = dict(pose)
    (x, _, _), r = pose["pelvis"]
    nova["pelvis"] = ((x, -atras, altura), vezes(giro((1, 0, 0), graus), r))
    return nova


def entre(a, b, t):
    return {o: (tuple(x + (y - x) * t for x, y in zip(a[o][0], b[o][0])), misturar(a[o][1], b[o][1], t))
            for o in a if o in b}


def torcer(pose, osso, eixo, graus):
    nova = dict(pose)
    p, r = pose[osso]
    nova[osso] = (p, vezes(r, giro(eixo, graus)))
    return nova


def prender_os_pes(pose):
    """Os ossos de IK dos pés ficam onde os pés estão, senão o ABP puxa as pernas para o chão da pose em pé."""
    for lado in "lr":
        p, r = (0.0, 0.0, 0.0), (0.0, 0.0, 0.0, 1.0)
        for osso in ("pelvis", "thigh_" + lado, "calf_" + lado, "foot_" + lado):
            po, ro = pose[osso]
            g = girar(r, po)
            p, r = tuple(x + y for x, y in zip(p, g)), vezes(r, ro)
        if "ik_foot_" + lado in pose:
            pose["ik_foot_" + lado] = (p, r)
    return pose


def gravar(nome, segundos, quadro):
    """Cria a animação `nome`; quadro(t) devolve a pose em t, de 0 a 1. Um osso pode trazer a escala depois do giro."""
    fabrica = unreal.AnimSequenceFactory()
    esqueleto = carregar(MANNY + "/Unarmed/MM_Idle").get_editor_property("skeleton")
    fabrica.set_editor_property("target_skeleton", esqueleto)
    seq = criar(nome, ANIMS, unreal.AnimSequence, fabrica)
    # Sempre um número inteiro de quadros a 30: a compressão da Unreal amostra nesse passo e cai no meio quadro.
    n = max(1, round(segundos * 30)) * (QPS // 30)
    poses = [prender_os_pes(quadro(i / n)) for i in range(n + 1)]
    c = seq.controller
    c.open_bracket("pose do PC-03", False)
    c.remove_all_bone_tracks(False)
    c.set_frame_rate(unreal.FrameRate(QPS, 1), False)
    c.set_number_of_frames(unreal.FrameNumber(n), False)
    for osso in poses[0]:
        c.add_bone_curve(osso, False)
        c.set_bone_track_keys(osso, [unreal.Vector(*p[osso][0]) for p in poses],
                              [unreal.Quat(*p[osso][1]) for p in poses],
                              [unreal.Vector(*(p[osso][2] if len(p[osso]) > 2 else (1, 1, 1))) for p in poses], False)
    c.close_bracket(False)
    biblioteca.save_loaded_asset(seq)
    return seq


def montagem(nome, seq, entrada, saida, segurar):
    fabrica = unreal.AnimMontageFactory()
    fabrica.set_editor_property("source_animation", seq)
    fabrica.set_editor_property("target_skeleton", seq.get_editor_property("skeleton"))
    m = criar(nome, ANIMS, unreal.AnimMontage, fabrica)
    mistura(m, entrada, saida)
    m.set_editor_property("enable_auto_blend_out", not segurar)
    biblioteca.save_loaded_asset(m)
    return m


def mistura(m, entrada, saida):
    for campo, valor in (("blend_in", entrada), ("blend_out", saida)):
        b = m.get_editor_property(campo)
        b.set_editor_property("blend_time", valor)
        m.set_editor_property(campo, b)


# ── 1. As poses ───────────────────────────────────────────────────────────────────────────────────────────
em_pe = pose_de("/Unarmed/MM_Idle", 0.0)
solto = pose_de("/Unarmed/Jump/MM_Fall_Loop", 0.0)      # braços abertos e joelhos dobrados
deitado = tombar(entre(em_pe, solto, 0.25), 88.0, 14.0)
agachado = tombar(solto, -25.0, 55.0)

no_ar = gravar("A_Pose_NoAr", 0.4, lambda t: tombar(entre(em_pe, solto, suave(t)), 75.0 * suave(t), 93.0))
caido = gravar("A_Pose_Caido", 0.1, lambda t: deitado)
levantar = gravar("A_Pose_Levantar", 0.45, lambda t: entre(deitado, agachado, suave(t * 2)) if t < 0.5
                  else entre(agachado, em_pe, suave(t * 2 - 1)))


def cambalear(t):
    v = 2 * math.pi * t
    p = tombar(em_pe, 8.0 * math.sin(v), 90.0)
    p = torcer(p, "spine_02", (0, 1, 0), 12.0 * math.sin(v))
    p = torcer(p, "spine_03", (0, 0, 1), 14.0 + 8.0 * math.cos(v))
    return torcer(p, "neck_01", (0, 0, 1), 25.0 + 10.0 * math.sin(v))


tonto = gravar("A_Pose_Tonto", 3.0, cambalear)

poses = {
    unreal.PDSEstado.LANCADO: montagem("AM_Pose_NoAr", no_ar, 0.06, 0.1, True),
    unreal.PDSEstado.CAIDO: montagem("AM_Pose_Caido", caido, 0.08, 0.1, True),
    unreal.PDSEstado.LEVANTANDO: montagem("AM_Pose_Levantar", levantar, 0.05, 0.12, True),
    unreal.PDSEstado.TONTO: montagem("AM_Pose_Tonto", tonto, 0.2, 0.15, True),
    unreal.PDSEstado.DEFENDENDO: montagem("AM_Pose_Guarda", carregar(MANNY + "/Rifle/MF_Rifle_Idle_ADS"), 0.06, 0.1, True),
}
poses[unreal.PDSEstado.MORTO] = poses[unreal.PDSEstado.CAIDO]

# ── 2. A entrada dos golpes: com os 0,25 s de fábrica, o soco de 0,26 s nem aparecia ──────────────────────
for nome in ("AM_Long_Soco1", "AM_Long_Soco2", "AM_Long_Soco3", "AM_Long_Chute", "AM_Long_Investida", "AM_Atingido"):
    m = carregar(ANIMS + "/" + nome)
    mistura(m, 0.03, 0.12)
    biblioteca.save_loaded_asset(m)

# ── 3. O tremor ───────────────────────────────────────────────────────────────────────────────────────────
fabrica = unreal.BlueprintFactory()
fabrica.set_editor_property("parent_class", unreal.CameraShakeBase)
tremor = criar("BP_TremorAcerto", EFEITOS, unreal.Blueprint, fabrica)
unreal.BlueprintEditorLibrary.compile_blueprint(tremor)
padrao = unreal.get_default_object(tremor.generated_class())
onda = unreal.new_object(unreal.WaveOscillatorCameraShakePattern, outer=padrao)
onda.set_editor_property("duration", 0.15)
onda.set_editor_property("blend_in_time", 0.01)
onda.set_editor_property("rotation_amplitude_multiplier", 1.0)   # nasce em 0: só a posição tremia
onda.set_editor_property("blend_out_time", 0.1)
for campo, amplitude, frequencia in (("x", 3.0, 28.0), ("z", 5.0, 32.0), ("pitch", 0.5, 30.0), ("roll", 0.4, 24.0)):
    o = onda.get_editor_property(campo)
    o.set_editor_property("amplitude", amplitude)
    o.set_editor_property("frequency", frequencia)
    onda.set_editor_property(campo, o)
padrao.set_editor_property("root_shake_pattern", onda)
padrao.set_editor_property("single_instance", True)
unreal.BlueprintEditorLibrary.compile_blueprint(tremor)
biblioteca.save_loaded_asset(tremor)

# ── 4. Nos lutadores ──────────────────────────────────────────────────────────────────────────────────────
mapa = unreal.Map(unreal.PDSEstado, unreal.PDSPose)
for estado, m in poses.items():
    p = unreal.PDSPose()
    p.set_editor_property("montagem", m)
    mapa[estado] = p
for nome in ("BP_Long", "BP_Boneco"):
    bp = carregar(LUTADORES + "/" + nome)
    dono = unreal.get_default_object(bp.generated_class())
    combate = dono.get_editor_property("combate")
    combate.set_editor_property("poses", mapa)
    if nome == "BP_Long":
        combate.set_editor_property("tremor_de_acerto", tremor.generated_class())
        # Medido nas animações: a fração em que a mão está mais longe do corpo.
        combate.set_editor_property("instante_do_acerto", {"soco1": 0.40, "soco2": 0.45, "soco3": 0.48,
                                                           "chute": 0.62, "chuteAereo": 0.62, "pisao": 0.62,
                                                           "investida": 0.28})
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    biblioteca.save_loaded_asset(bp)

unreal.log("[PC-03] poses, tremor e ritmo montados.")

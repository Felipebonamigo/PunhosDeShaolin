# PUNHOS DE SHAOLIN — monta o agarrão do PC-06 (depois do montar-pc04.py e do montar-pc05.py).
# Roda dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc06.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Entrada/    IA_Agarrar (B no controle, I no teclado), dentro do IMC_Luta
#   Animacoes/  as poses de quem segura, de quem está preso, a joelhada, o arremesso e o par da finalização
# Tudo provisório e feito de contas sobre o Manny, como no PC-03: a finalização de verdade tem cartão próprio.
import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"
exec(open(PASTA + "montar-pc03-poses.py", encoding="utf-8").read().split("# ── 1. As poses")[0])
# Do PC-04, só as contas dos braços e do tronco (a seção 5, antes das poses do Sopro).
exec(open(PASTA + "montar-pc04.py", encoding="utf-8").read().split("# ── 5. O gesto")[1].split("base = pose_de")[0].split("\n", 1)[1])

ENTRADA = "/Game/PunhosDeShaolin/Entrada"
QPS = 60


def no_corpo(pose, osso, lado):
    """O do PC-04 só andava pelo braço; este anda também pela perna."""
    if osso.split("_")[0] in ("thigh", "calf", "foot", "ball"):
        caminho = ["pelvis"] + [b + lado for b in ("thigh_", "calf_", "foot_", "ball_")]
    else:
        caminho = CORRENTE + [b + lado for b in ("clavicle_", "upperarm_", "lowerarm_", "hand_", "middle_metacarpal_", "middle_01_")]
    p, r = (0.0, 0.0, 0.0), (0.0, 0.0, 0.0, 1.0)
    for o in caminho:
        po, ro = pose[o]
        p, r = tuple(x + y for x, y in zip(p, girar(r, po))), vezes(r, ro)
        if o == osso:
            return p, r
    raise KeyError(osso)


def perna(pose, lado, coxa, canela, pe):
    for osso, filho, d in (("thigh_", "calf_", coxa), ("calf_", "foot_", canela), ("foot_", "ball_", pe)):
        pose = apontar(pose, osso, filho, lado, d)
    return pose


def por_quadros(quadros):
    """[(segundo, pose), ...] vira a função de 0 a 1 que o `gravar` pede."""
    def quadro(t):
        agora = t * quadros[-1][0]
        for (t0, a), (t1, b) in zip(quadros, quadros[1:]):
            if agora <= t1 + 1e-6:
                return entre(a, b, suave((agora - t0) / (t1 - t0)))
        return quadros[-1][1]
    return quadro


def animar(nome, quadros, entrada, saida, segurar):
    return montagem("AM_" + nome, gravar("A_" + nome, quadros[-1][0], por_quadros(quadros)), entrada, saida, segurar)


# ── 1. O botão ────────────────────────────────────────────────────────────────────────────────────────────
acao = criar("IA_Agarrar", ENTRADA, unreal.InputAction, unreal.InputAction_Factory())
imc = carregar(ENTRADA + "/IMC_Luta")
if all(m.get_editor_property("action") != acao for m in imc.get_editor_property("default_key_mappings").get_editor_property("mappings")):
    for tecla in ("Gamepad_FaceButton_Right", "I"):
        chave = unreal.Key()
        chave.set_editor_property("key_name", tecla)
        imc.map_key(acao, chave)
biblioteca.save_loaded_asset(acao, only_if_is_dirty=False)
# O map_key não marca o asset como mudado: sem forçar, as teclas não iam para o disco.
biblioteca.save_loaded_asset(imc, only_if_is_dirty=False)

# ── 2. As poses (o rosto olha para +Y; a esquerda é +X) ───────────────────────────────────────────────────
base = pose_de("/Rifle/MF_Rifle_Idle_ADS", 0.0)
# O MM_Idle não traz os ossos corretivos do braço: vêm da guarda, senão uma pose não vira a outra.
em_pe = {**base, **pose_de("/Unarmed/MM_Idle", 0.0)}

segura = bracos(tronco(base, 0.0, 8.0), (0.18, 0.78, -0.45), (-0.22, 0.95, 0.18), (-0.45, 0.85, 0.1))
puxa = bracos(tronco(base, 0.0, 14.0), (0.3, 0.55, -0.65), (-0.25, 0.92, 0.22), (-0.45, 0.85, 0.1))
preso = bracos(tronco(em_pe, 0.0, 22.0), (0.35, 0.45, -0.8), (-0.35, 0.65, 0.65), (-0.3, 0.6, 0.6))
preso_mexe = bracos(tronco(em_pe, 9.0, 17.0), (0.45, 0.4, -0.75), (-0.3, 0.7, 0.6), (-0.3, 0.6, 0.6))
joelho = perna(puxa, "r", (0.02, 0.86, 0.42), (0.0, -0.25, -0.97), (0.0, 0.45, -0.9))
lanca = bracos(tronco(base, 22.0, 24.0), (-0.1, 0.97, 0.12), (-0.12, 0.97, 0.18), (-0.05, 0.98, 0.1))

segurando = animar("Pose_Segurando", [(0.0, segura), (0.5, puxa), (1.1, segura), (2.6, puxa)], 0.08, 0.12, True)
agarrado = animar("Pose_Agarrado", [(0.0, preso), (0.45, preso_mexe), (0.9, preso), (1.4, preso_mexe), (2.6, preso)], 0.08, 0.15, True)
# O dano sai na hora em que se aperta: o joelho já sobe no primeiro quadro.
joelhada = animar("Long_Joelhada", [(0.0, joelho), (0.12, joelho), (0.32, puxa)], 0.04, 0.08, False)
arremessar = animar("Long_Arremessar", [(0.0, puxa), (0.07, lanca), (0.2, lanca), (0.35, em_pe)], 0.03, 0.12, False)

# A finalização provisória: recolhe a palma na cintura, espera e acerta em 1,0 s (a hora da morte na tabela).
recolhe = bracos(tronco(base, -34.0, 4.0), ((0.1, 0.85, -0.45), (-0.45, -0.6, -0.7)), ((-0.2, 0.95, 0.1), (0.1, 0.95, 0.05)),
                 ((-0.2, 0.8, 0.5), (0.1, 0.9, 0.3)))
acerta = bracos(tronco(base, 30.0, 16.0), ((0.5, -0.3, -0.75), (0.05, 0.98, 0.1)), ((0.0, 0.85, -0.3), (0.05, 0.98, 0.12)),
                ((0.0, 0.8, 0.2), (0.0, 0.4, 0.9)))
finalizar = animar("Long_Finalizar", [(0.0, segura), (0.45, recolhe), (0.93, recolhe), (1.0, acerta), (1.25, acerta), (1.6, em_pe)],
                   0.08, 0.15, False)
finalizado = animar("Sombra_Finalizado", [(0.0, preso), (0.5, preso_mexe), (0.95, preso), (1.0, tombar(preso, 20.0, 88.0, 12.0)),
                                          (1.6, tombar(preso, 80.0, 20.0, 30.0))], 0.1, 0.1, True)

# ── 3. Nos lutadores ──────────────────────────────────────────────────────────────────────────────────────
E = unreal.PDSEstado
for nome in ("BP_Long", "BP_Sombra"):
    bp = carregar(LUTADORES + "/" + nome)
    dono = unreal.get_default_object(bp.generated_class())
    combate = dono.get_editor_property("combate")
    poses = combate.get_editor_property("poses")
    for estado, m in ((E.AGARRANDO, segurando), (E.AGARRADO, agarrado), (E.ARREMESSADO, carregar(ANIMS + "/AM_Pose_NoAr"))):
        p = unreal.PDSPose()
        p.set_editor_property("montagem", m)
        poses[estado] = p
    combate.set_editor_property("poses", poses)
    combate.set_editor_property("montagem_finalizado", finalizado)
    if nome == "BP_Long":
        dono.set_editor_property("acao_agarrar", acao)
        montagens = dict(combate.get_editor_property("montagens"))
        montagens["joelhada"] = joelhada
        combate.set_editor_property("montagens", montagens)
        combate.set_editor_property("montagem_arremessar", arremessar)
        combate.set_editor_property("montagem_finalizar", finalizar)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    biblioteca.save_loaded_asset(bp)

unreal.log_warning("[PC-06] agarrão montado.")

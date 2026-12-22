# PUNHOS DE SHAOLIN — monta os assets do PC-03 (o primeiro soco) a partir do Manny do modelo da Unreal 5.8.
# Roda dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc03.py
# Cria (só o que ainda não existe; rodar de novo completa o que faltou):
#   Content/PunhosDeShaolin/Entrada/   IA_Mover, IA_Soco, IA_Chute, IA_Especial, IA_Defender, IA_Pular, IMC_Luta
#   Content/PunhosDeShaolin/Animacoes/ AM_Long_Soco1..3, AM_Long_Chute, AM_Long_Investida, AM_Atingido
#   Content/PunhosDeShaolin/Lutadores/ BP_Long, BP_Boneco
#   Content/PunhosDeShaolin/Mapas/     L_Treino (chão, luz, céu, o Long e 3 bonecos, um defendendo)
# As animações são as provisórias do modelo (Content/Characters/Mannequins), até virem as do monge.
import unreal

ENTRADA = "/Game/PunhosDeShaolin/Entrada"
ANIMS = "/Game/PunhosDeShaolin/Animacoes"
LUTADORES = "/Game/PunhosDeShaolin/Lutadores"
MAPA = "/Game/PunhosDeShaolin/Mapas/L_Treino"
MANNY = "/Game/Characters/Mannequins"

ferramentas = unreal.AssetToolsHelpers.get_asset_tools()
biblioteca = unreal.EditorAssetLibrary
falhas = []


def avisar(texto):
    unreal.log_warning("[PC-03] " + texto)
    falhas.append(texto)


def carregar(caminho):
    asset = unreal.load_asset(caminho)
    if not asset:
        avisar("não achei " + caminho)
    return asset


def criar(nome, pasta, classe, fabrica):
    caminho = pasta + "/" + nome
    if biblioteca.does_asset_exist(caminho):
        return unreal.load_asset(caminho), False
    asset = ferramentas.create_asset(nome, pasta, classe, fabrica)
    if not asset:
        avisar("não consegui criar " + caminho)
    return asset, True


def por(obj, nome, valor):
    try:
        obj.set_editor_property(nome, valor)
        return True
    except Exception as erro:
        avisar("propriedade %s em %s: %s" % (nome, obj.get_name(), erro))
        return False


# ── 1. Controles ──────────────────────────────────────────────────────────────────────────────────────────
TIPO = unreal.InputActionValueType
acoes = {}
for nome, tipo in [("IA_Mover", TIPO.AXIS2D), ("IA_Soco", TIPO.BOOLEAN), ("IA_Chute", TIPO.BOOLEAN),
                   ("IA_Especial", TIPO.BOOLEAN), ("IA_Defender", TIPO.BOOLEAN), ("IA_Pular", TIPO.BOOLEAN)]:
    acao, nova = criar(nome, ENTRADA, unreal.InputAction, unreal.InputAction_Factory())
    if acao and nova:
        por(acao, "value_type", tipo)
        biblioteca.save_loaded_asset(acao)
    acoes[nome] = acao


def modificador(classe, dono, **props):
    m = unreal.new_object(classe, outer=dono)
    for k, v in props.items():
        m.set_editor_property(k, v)
    return m


imc, novo_imc = criar("IMC_Luta", ENTRADA, unreal.InputMappingContext, unreal.InputMappingContext_Factory())
if imc and novo_imc:
    # (ação, tecla, modificadores). O 2D: X é o lado (D +, A -), Y é a frente (W +, S -).
    def trocar_eixos():
        return modificador(unreal.InputModifierSwizzleAxis, imc, order=unreal.InputAxisSwizzle.YXZ)

    def negar():
        return modificador(unreal.InputModifierNegate, imc)

    ligacoes = [
        ("IA_Mover", "Gamepad_Left2D", [modificador(unreal.InputModifierDeadZone, imc)]),
        ("IA_Mover", "W", [trocar_eixos()]),
        ("IA_Mover", "S", [trocar_eixos(), negar()]),
        ("IA_Mover", "D", []),
        ("IA_Mover", "A", [negar()]),
        ("IA_Soco", "Gamepad_FaceButton_Left", []), ("IA_Soco", "J", []),
        ("IA_Chute", "Gamepad_FaceButton_Top", []), ("IA_Chute", "K", []),
        ("IA_Especial", "Gamepad_RightTrigger", []), ("IA_Especial", "L", []),
        # Defender sem gatilho: com o Pressed, o Completed chega no quadro seguinte e a defesa solta.
        ("IA_Defender", "Gamepad_RightShoulder", []), ("IA_Defender", "LeftShift", []),
        ("IA_Pular", "Gamepad_FaceButton_Bottom", []), ("IA_Pular", "SpaceBar", []),
    ]
    for nome, tecla, mods in ligacoes:
        chave = unreal.Key()   # na 5.8 o construtor não recebe o nome
        chave.set_editor_property("key_name", tecla)
        imc.map_key(acoes[nome], chave)
    # map_key devolve uma cópia: os modificadores entram na lista guardada no contexto.
    campo = None
    for candidato in ("default_key_mappings", "mappings"):
        try:
            imc.get_editor_property(candidato)
            campo = candidato
            break
        except Exception:
            pass
    if campo == "default_key_mappings":
        dados = imc.get_editor_property(campo)
        lista = list(dados.get_editor_property("mappings"))
    elif campo:
        lista = list(imc.get_editor_property(campo))
    else:
        lista = []
        avisar("IMC_Luta: não achei a lista de teclas para pôr os modificadores")
    for i, (nome, tecla, mods) in enumerate(ligacoes):
        if i < len(lista) and mods:
            lista[i].set_editor_property("modifiers", mods)
    if campo == "default_key_mappings":
        dados.set_editor_property("mappings", lista)
        imc.set_editor_property(campo, dados)
    elif campo:
        imc.set_editor_property(campo, lista)
    biblioteca.save_loaded_asset(imc)

# ── 2. Montagens provisórias ──────────────────────────────────────────────────────────────────────────────
montagens = {}
for nome, fonte in [("AM_Long_Soco1", "/Anims/Unarmed/Attack/MM_Attack_01"),
                    ("AM_Long_Soco2", "/Anims/Unarmed/Attack/MM_Attack_02"),
                    ("AM_Long_Soco3", "/Anims/Unarmed/Attack/MM_Attack_03"),
                    ("AM_Long_Chute", "/Anims/Unarmed/Attack/MM_ChargedAttack"),
                    ("AM_Long_Investida", "/Anims/Unarmed/Jump/MM_Dash"),
                    ("AM_Atingido", "/Anims/Rifle/HitReact/MM_HitReact_Front_Lgt_01")]:
    caminho = ANIMS + "/" + nome
    if biblioteca.does_asset_exist(caminho):
        montagens[nome] = unreal.load_asset(caminho)
        continue
    anim = carregar(MANNY + fonte)
    if not anim:
        continue
    fabrica = unreal.AnimMontageFactory()
    fabrica.set_editor_property("source_animation", anim)
    fabrica.set_editor_property("target_skeleton", anim.get_editor_property("skeleton"))
    m, _ = criar(nome, ANIMS, unreal.AnimMontage, fabrica)
    if m:
        biblioteca.save_loaded_asset(m)
    montagens[nome] = m

# ── 3. Blueprints ─────────────────────────────────────────────────────────────────────────────────────────
malha_long = carregar(MANNY + "/Meshes/SKM_Manny_Simple")
malha_boneco = carregar(MANNY + "/Meshes/SKM_Quinn_Simple")
abp = carregar(MANNY + "/Anims/Unarmed/ABP_Unarmed")


def blueprint(nome, pai):
    fabrica = unreal.BlueprintFactory()
    fabrica.set_editor_property("parent_class", pai)
    bp, _ = criar(nome, LUTADORES, unreal.Blueprint, fabrica)
    return bp


def vestir(padrao, malha):
    corpo = padrao.get_editor_property("mesh")
    if malha:
        por(corpo, "skeletal_mesh_asset", malha)
    if abp:
        por(corpo, "anim_class", abp.generated_class())
    corpo.set_editor_property("relative_location", unreal.Vector(0, 0, -90))
    corpo.set_editor_property("relative_rotation", unreal.Rotator(0, 0, -90))


bp_long = blueprint("BP_Long", unreal.PDSLutador)
if bp_long:
    unreal.BlueprintEditorLibrary.compile_blueprint(bp_long)
    padrao = unreal.get_default_object(bp_long.generated_class())
    vestir(padrao, malha_long)
    if imc:
        por(padrao, "mapa_de_controles", imc)
    for prop, nome in [("acao_mover", "IA_Mover"), ("acao_soco", "IA_Soco"), ("acao_chute", "IA_Chute"),
                       ("acao_especial", "IA_Especial"), ("acao_defender", "IA_Defender"),
                       ("acao_pular", "IA_Pular")]:
        if acoes.get(nome):
            por(padrao, prop, acoes[nome])
    combate = padrao.get_editor_property("combate")
    mapa = {}
    for chave, nome in [("soco1", "AM_Long_Soco1"), ("soco2", "AM_Long_Soco2"), ("soco3", "AM_Long_Soco3"),
                        ("chute", "AM_Long_Chute"), ("chuteAereo", "AM_Long_Chute"),
                        ("investida", "AM_Long_Investida"), ("pisao", "AM_Long_Chute")]:
        if montagens.get(nome):
            mapa[chave] = montagens[nome]
    por(combate, "montagens", mapa)
    if montagens.get("AM_Atingido"):
        por(combate, "montagem_atingido", montagens["AM_Atingido"])
    por(combate, "mostrar_acerto", True)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp_long)
    biblioteca.save_loaded_asset(bp_long)

bp_boneco = blueprint("BP_Boneco", unreal.PDSBonecoDeTreino)
if bp_boneco:
    unreal.BlueprintEditorLibrary.compile_blueprint(bp_boneco)
    padrao = unreal.get_default_object(bp_boneco.generated_class())
    vestir(padrao, malha_boneco)
    if montagens.get("AM_Atingido"):
        por(padrao.get_editor_property("combate"), "montagem_atingido", montagens["AM_Atingido"])
    unreal.BlueprintEditorLibrary.compile_blueprint(bp_boneco)
    biblioteca.save_loaded_asset(bp_boneco)

# ── 4. Mapa de treino ─────────────────────────────────────────────────────────────────────────────────────
if not biblioteca.does_asset_exist(MAPA) and bp_long and bp_boneco:
    mundo = unreal.EditorLoadingAndSavingUtils.new_map_from_template("/Engine/Maps/Templates/Template_Default", False)
    atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    long_ = atores.spawn_actor_from_class(bp_long.generated_class(), unreal.Vector(0, 0, 100), unreal.Rotator(0, 0, 0))
    if long_:
        por(long_, "auto_possess_player", unreal.AutoReceiveInput.PLAYER0)
    for i, (y, defendendo) in enumerate([(-250, False), (0, True), (250, False)]):
        boneco = atores.spawn_actor_from_class(bp_boneco.generated_class(), unreal.Vector(350, y, 100),
                                               unreal.Rotator(0, 0, 180))
        if boneco and defendendo:
            por(boneco, "sempre_defendendo", True)
    if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
        avisar("não consegui salvar " + MAPA)

if falhas:
    unreal.log_error("[PC-03] %d problema(s); veja os avisos [PC-03] acima." % len(falhas))
else:
    unreal.log("[PC-03] tudo montado.")

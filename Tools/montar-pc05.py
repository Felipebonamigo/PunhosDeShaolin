# PUNHOS DE SHAOLIN — monta o Sombra do PC-05 e o pátio com três deles (depois do montar-pc03-poses e do montar-pc02-patio).
# Roda dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc05.py
# Pode rodar de novo: refaz os valores por cima; o mapa só é criado se não existir.
# Cria:
#   Content/PunhosDeShaolin/Lutadores/ M_Sombra (pano escuro com a borda roxa) e BP_Sombra
#   Content/PunhosDeShaolin/Animacoes/ AM_Bloqueio
#   Content/PunhosDeShaolin/Mapas/     L_PatioSombras (o L_PatioNoite com 3 Sombras em volta do Long)
# O corpo é o Manny, provisório: o capuz e a faixa vêm com o modelo de verdade.
import unreal

ANIMS = "/Game/PunhosDeShaolin/Animacoes"
LUTADORES = "/Game/PunhosDeShaolin/Lutadores"
MANNY = "/Game/Characters/Mannequins"
PATIO = "/Game/PunhosDeShaolin/Mapas/L_PatioNoite"
MAPA = "/Game/PunhosDeShaolin/Mapas/L_PatioSombras"

ferramentas = unreal.AssetToolsHelpers.get_asset_tools()
biblioteca = unreal.EditorAssetLibrary
me = unreal.MaterialEditingLibrary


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


# ── 1. O pano: quase preto, com um fio roxo no contorno para o vulto se ler contra a noite ────────────────
novo = not biblioteca.does_asset_exist(LUTADORES + "/M_Sombra")
pano = criar("M_Sombra", LUTADORES, unreal.Material, unreal.MaterialFactoryNew())
if novo:
    me.set_material_usage(pano, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    cor = me.create_material_expression(pano, unreal.MaterialExpressionConstant3Vector, -400, -200)
    cor.set_editor_property("constant", unreal.LinearColor(0.016, 0.012, 0.022, 1))
    me.connect_material_property(cor, "", unreal.MaterialProperty.MP_BASE_COLOR)
    aspero = me.create_material_expression(pano, unreal.MaterialExpressionConstant, -400, 0)
    aspero.set_editor_property("r", 0.78)
    me.connect_material_property(aspero, "", unreal.MaterialProperty.MP_ROUGHNESS)
    borda = me.create_material_expression(pano, unreal.MaterialExpressionFresnel, -600, 200)
    borda.set_editor_property("exponent", 5.0)
    borda.set_editor_property("base_reflect_fraction", 0.0)
    roxo = me.create_material_expression(pano, unreal.MaterialExpressionConstant3Vector, -600, 400)
    roxo.set_editor_property("constant", unreal.LinearColor(0.16, 0.03, 0.34, 1))
    vezes = me.create_material_expression(pano, unreal.MaterialExpressionMultiply, -300, 300)
    me.connect_material_expressions(borda, "", vezes, "A")
    me.connect_material_expressions(roxo, "", vezes, "B")
    me.connect_material_property(vezes, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    me.recompile_material(pano)
    biblioteca.save_loaded_asset(pano)

# ── 2. O golpe que bate na guarda: o tranco de frente, curto ──────────────────────────────────────────────
reacao = carregar(MANNY + "/Anims/Rifle/HitReact/MM_HitReact_Front_Lgt_02")
fabrica = unreal.AnimMontageFactory()
fabrica.set_editor_property("source_animation", reacao)
fabrica.set_editor_property("target_skeleton", reacao.get_editor_property("skeleton"))
bloqueio = criar("AM_Bloqueio", ANIMS, unreal.AnimMontage, fabrica)
for campo, valor in (("blend_in", 0.03), ("blend_out", 0.12)):
    b = bloqueio.get_editor_property(campo)
    b.set_editor_property("blend_time", valor)
    bloqueio.set_editor_property(campo, b)
biblioteca.save_loaded_asset(bloqueio)

# ── 3. BP_Sombra ──────────────────────────────────────────────────────────────────────────────────────────
do_long = unreal.get_default_object(carregar(LUTADORES + "/BP_Long").generated_class()).get_editor_property("combate")
fabrica = unreal.BlueprintFactory()
fabrica.set_editor_property("parent_class", unreal.PDSInimigo)
bp = criar("BP_Sombra", LUTADORES, unreal.Blueprint, fabrica)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
padrao = unreal.get_default_object(bp.generated_class())
corpo = padrao.get_editor_property("mesh")
corpo.set_editor_property("skeletal_mesh_asset", carregar(MANNY + "/Meshes/SKM_Manny_Simple"))
corpo.set_editor_property("anim_class", carregar(MANNY + "/Anims/Unarmed/ABP_Unarmed").generated_class())
corpo.set_editor_property("relative_location", unreal.Vector(0, 0, -90))
corpo.set_editor_property("relative_rotation", unreal.Rotator(0, 0, -90))
corpo.set_editor_property("override_materials", [pano, pano])
combate = padrao.get_editor_property("combate")
combate.set_editor_property("montagens", {"soco1": carregar(ANIMS + "/AM_Long_Soco1"),
                                          "chute": carregar(ANIMS + "/AM_Long_Chute")})
combate.set_editor_property("instante_do_acerto", {"soco1": 0.40, "chute": 0.62})
combate.set_editor_property("montagem_atingido", carregar(ANIMS + "/AM_Atingido"))
combate.set_editor_property("montagem_bloqueio", bloqueio)
combate.set_editor_property("poses", do_long.get_editor_property("poses"))
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
biblioteca.save_loaded_asset(bp)

# O Long também sente o golpe agora (no PC-03 ninguém batia nele).
bp_long = carregar(LUTADORES + "/BP_Long")
do_long.set_editor_property("montagem_bloqueio", bloqueio)
unreal.BlueprintEditorLibrary.compile_blueprint(bp_long)
biblioteca.save_loaded_asset(bp_long)

# ── 4. O pátio com três Sombras ───────────────────────────────────────────────────────────────────────────
if not biblioteca.does_asset_exist(MAPA):
    mundo = unreal.EditorLoadingAndSavingUtils.load_map(PATIO)
    atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    for n, (x, y, giro) in enumerate(((300, -100, 180), (-1000, -350, 0), (150, -480, 160))):
        a = atores.spawn_actor_from_class(bp.generated_class(), unreal.Vector(x, y, 95), unreal.Rotator(0, 0, giro))
        a.set_actor_label("Sombra_%d" % (n + 1))
    if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
        raise RuntimeError("não consegui salvar " + MAPA)

# A beira da arena: sem ela, a luta sobe a varanda e se enrosca atrás dos postes (não há desvio de obstáculos ainda).
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPA)
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
if not any(a.get_actor_label().startswith("Arena_") for a in atores.get_all_level_actors()):
    for nome, y in (("Arena_Fundo", -600), ("Arena_Frente", 160)):
        a = atores.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(0, y, 600), unreal.Rotator(0, 0, 0))
        a.set_actor_label(nome)
        a.set_actor_scale3d(unreal.Vector(26, 0.4, 12))
        a.set_actor_hidden_in_game(True)
        malha = a.static_mesh_component
        malha.set_static_mesh(carregar("/Engine/BasicShapes/Cube"))
        malha.set_cast_shadow(False)
        malha.set_collision_response_to_channel(unreal.CollisionChannel.ECC_CAMERA, unreal.CollisionResponseType.ECR_IGNORE)
        malha.set_collision_response_to_channel(unreal.CollisionChannel.ECC_VISIBILITY, unreal.CollisionResponseType.ECR_IGNORE)
    if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
        raise RuntimeError("não consegui salvar " + MAPA)

unreal.log_warning("[PC-05] Sombra e pátio montados.")

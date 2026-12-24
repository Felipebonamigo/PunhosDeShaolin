# PUNHOS DE SHAOLIN — cria o Long em MetaHuman (PC-02).
#
# Precisa da Unreal 5.8.4 com os "Dados essenciais do MetaHuman Creator" (opção da engine no Epic Games Launcher).
# Rodar com placa de vídeo (sem -nullrhi):
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc02-long.py
#       -AllowCommandletRendering
# O rosto parte de um modelo pronto da Epic e ganha corpo, pele e roupa nossos. O esqueleto do rosto e as texturas
# altas saem da nuvem da Epic: essas etapas só rodam com -NuvemDaEpic na linha de comando. Na primeira vez o editor abre
# a página de login da Epic no navegador e espera calado (o log repete "authorization_pending"): só o Felipe entra na
# conta. Não refaz um Long que já existe: para recomeçar, apagar Content/PunhosDeShaolin/Personagens/Long.
import unreal

PASTA = "/Game/PunhosDeShaolin/Personagens/Long"
BASE = "/MetaHumanCharacter/Optional/Presets/Kelvin.Kelvin"
# magro e atlético (docs/biblia.md): ombro largo, cintura fina, pouca gordura; em centímetros
MEDIDAS = {"Height": 177.0, "Chest": 97.0, "Waist": 75.0, "Bicep": 33.5, "Across Shoulder": 37.5, "Neck": 38.0,
           "Fat": -1.4}
VERMELHO = unreal.LinearColor(0.32, 0.018, 0.012, 1.0)
AMARELO = unreal.LinearColor(0.75, 0.36, 0.03, 1.0)

sub = unreal.get_editor_subsystem(unreal.MetaHumanCharacterEditorSubsystem)
biblioteca = unreal.EditorAssetLibrary


def diz(*partes):
    unreal.log("[PC-02] " + " ".join(str(p) for p in partes))


def tenta(nome, acao):
    try:
        resultado = acao()
        diz("ok:", nome, "" if resultado is None else resultado)
        return resultado
    except Exception as erro:
        unreal.log_warning("[PC-02] FALHOU: {}: {}".format(nome, erro))


def corpo(long):
    medidas = list(sub.get_body_constraints(long))
    for medida in medidas:
        alvo = MEDIDAS.get(str(medida.name))
        if alvo is not None:
            medida.is_active = True
            medida.target_measurement = alvo
    sub.set_body_constraints(long, medidas)
    sub.commit_body_state(long)


def pele(long):
    ajustes = long.get_editor_property("skin_settings")
    ajustes.skin.show_top_underwear = False
    ajustes.skin.roughness = 0.95   # um pouco de suor, para a luz das lanternas pegar no rosto
    sub.commit_skin_settings(long, ajustes)


def cabelo_e_roupa(long):
    # tudo se muda na coleção de prévia, a única montada; o aviso no fim leva as mudanças de volta ao personagem.
    # A roupa é a padrão da Epic, que já vem no modelo (o pacote grátis só tem ela): aqui ganha as cores do templo.
    previa = sub.get_preview_collection(long).default_instance
    for lugar in ("Hair", "Beard", "Mustache"):
        previa.set_single_slot_selection(lugar, unreal.MetaHumanPaletteItemKey())
    sub.assemble_for_preview(character=long)
    pintadas = 0
    for caminho in previa.get_instance_parameter_item_paths():
        for parametro in previa.get_instance_parameters(item_path=caminho):
            nome = str(parametro.name)
            if nome.endswith(("ColorShirt", "ColorShort")):
                parametro.set_color(value=AMARELO if "Secondary" in nome else VERMELHO)
                pintadas += 1
    sub.on_edit_preview_collection(long)
    if pintadas != 4:
        raise RuntimeError("esperava pintar 4 cores da roupa, pintei {}".format(pintadas))


def esqueleto(long):
    pedido = unreal.MetaHumanCharacterAutoRiggingRequestParams()
    pedido.blocking = True
    pedido.report_progress = False
    pedido.rig_type = unreal.MetaHumanRigType.JOINTS_ONLY
    sub.request_auto_rigging(long, pedido)


def texturas(long):
    pedido = unreal.MetaHumanCharacterTextureRequestParams()
    pedido.blocking = True
    pedido.report_progress = False
    sub.request_texture_sources(long, pedido)


def montar(long):
    if not sub.can_build_meta_human(long, True):
        raise RuntimeError("ainda não dá para montar (falta o esqueleto do rosto ou as texturas)")
    pedido = unreal.MetaHumanCharacterEditorBuildParameters()
    pedido.pipeline_type = unreal.MetaHumanDefaultPipelineType.OPTIMIZED
    pedido.pipeline_quality = unreal.MetaHumanQualityLevel.HIGH
    pedido.absolute_build_path = PASTA + "/Montado"
    pedido.common_folder_path = PASTA + "/Comum"
    pedido.enable_wardrobe_item_validation = False
    sub.build_meta_human(character=long, params=pedido)


caminho = PASTA + "/MHC_Long"
novo = not biblioteca.does_asset_exist(caminho)
long = biblioteca.duplicate_loaded_asset(unreal.load_asset(BASE), caminho) if novo else unreal.load_asset(caminho)
if not long:
    raise RuntimeError("não criei o " + caminho)
if not sub.try_add_object_to_edit(long):
    raise RuntimeError("o MHC_Long está aberto em outro editor")
try:
    if novo:
        tenta("corpo", lambda: corpo(long))
        tenta("pele", lambda: pele(long))
        tenta("cabelo e roupa", lambda: cabelo_e_roupa(long))
        biblioteca.save_loaded_asset(long)
    if "-nuvemdaepic" in unreal.SystemLibrary.get_command_line().lower():
        tenta("esqueleto do rosto", lambda: esqueleto(long))
        tenta("texturas altas", lambda: texturas(long))
        biblioteca.save_loaded_asset(long)
        tenta("montagem", lambda: montar(long))
    else:
        diz("sem -NuvemDaEpic: o Long fica sem esqueleto do rosto, sem texturas altas e sem montagem")
finally:
    sub.remove_object_to_edit(long)
biblioteca.save_directory(PASTA, only_if_is_dirty=True, recursive=True)
for item in sorted(biblioteca.list_assets(PASTA)):
    diz("  ", item.split(".")[0])
diz("acabou")

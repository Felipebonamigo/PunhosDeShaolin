# PUNHOS DE SHAOLIN — cria os dois monges em MetaHuman (PC-02): o Long, magro e atlético, e o Shen, mais forte e de rosto cheio.
#
# Precisa da Unreal 5.8.4 com os "Dados essenciais do MetaHuman Creator" (opção da engine no Epic Games Launcher).
# Rodar com placa de vídeo (sem -nullrhi):
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc02-monges.py
#       -AllowCommandletRendering
# O rosto parte de um modelo pronto da Epic e ganha corpo, pele e roupa nossos. O esqueleto do rosto e as texturas
# altas saem da nuvem da Epic: essas etapas só rodam com -NuvemDaEpic na linha de comando. Na primeira vez o editor abre
# a página de login da Epic no navegador e espera calado (o log repete "authorization_pending"): só o Felipe entra na
# conta. Não refaz um monge que já existe: para recomeçar, apagar o MHC_<monge> em Content/PunhosDeShaolin/Personagens.
# Com -Monges=Shen na linha de comando, mexe só nesse.
import re

import unreal

# De cada um: o modelo pronto, as medidas em centímetros (Fat e Muscularity têm escala própria, da Epic) e as cores da roupa
# que a prévia veste. O Long é magro e atlético (docs/biblia.md): ombro largo, cintura fina, pouca gordura. O Shen, da terra e
# da calma, é mais forte e pesado; no jogo ele ainda cresce 4 % (BP_Shen).
MONGES = {
    "Long": dict(modelo="Kelvin", cores=((0.32, 0.018, 0.012), (0.75, 0.36, 0.03)), medidas={
        "Height": 177.0, "Chest": 97.0, "Waist": 75.0, "Bicep": 33.5, "Across Shoulder": 37.5, "Neck": 38.0, "Fat": -1.4}),
    "Shen": dict(modelo="Bo", cores=((0.255, 0.175, 0.085), (0.060, 0.050, 0.033)), medidas={
        "Height": 177.0, "Chest": 108.0, "Waist": 86.0, "Bicep": 37.5, "Across Shoulder": 40.0, "Neck": 41.0, "Fat": -0.6}),
}
LINHA = unreal.SystemLibrary.get_command_line()
SO_ESTES = re.search(r"-monges=([\w,]+)", LINHA, re.I)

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


def corpo(monge, pedidas):
    medidas, faltam = list(sub.get_body_constraints(monge)), set(pedidas)
    for medida in medidas:
        nome, de, ate = str(medida.name), medida.min_measurement, medida.max_measurement
        if nome in pedidas:
            medida.is_active = True
            medida.target_measurement = max(de, min(ate, pedidas[nome]))
            faltam.discard(nome)
        diz("medida %s: de %.1f a %.1f%s" % (nome, de, ate, ", pedida %.1f" % medida.target_measurement if nome in pedidas else ""))
    if faltam:
        raise RuntimeError("o corpo da Epic não tem as medidas " + ", ".join(sorted(faltam)))
    sub.set_body_constraints(monge, medidas)
    sub.commit_body_state(monge)


def pele(monge):
    ajustes = monge.get_editor_property("skin_settings")
    ajustes.skin.show_top_underwear = False
    ajustes.skin.roughness = 0.95   # um pouco de suor, para a luz das lanternas pegar no rosto
    sub.commit_skin_settings(monge, ajustes)


def cabelo_e_roupa(monge, primeira, segunda):
    # tudo se muda na coleção de prévia, a única montada; o aviso no fim leva as mudanças de volta ao personagem.
    # A roupa é a padrão da Epic, que já vem no modelo (o pacote grátis só tem ela): aqui ganha as cores do templo.
    previa = sub.get_preview_collection(monge).default_instance
    for lugar in ("Hair", "Beard", "Mustache"):
        previa.set_single_slot_selection(lugar, unreal.MetaHumanPaletteItemKey())
    sub.assemble_for_preview(character=monge)
    pintadas = 0
    for caminho in previa.get_instance_parameter_item_paths():
        for parametro in previa.get_instance_parameters(item_path=caminho):
            nome = str(parametro.name)
            if nome.endswith(("ColorShirt", "ColorShort")):
                parametro.set_color(value=unreal.LinearColor(*(segunda if "Secondary" in nome else primeira), 1.0))
                pintadas += 1
    sub.on_edit_preview_collection(monge)
    if pintadas != 4:
        raise RuntimeError("esperava pintar 4 cores da roupa, pintei {}".format(pintadas))


def esqueleto(monge):
    pedido = unreal.MetaHumanCharacterAutoRiggingRequestParams()
    pedido.blocking = True
    pedido.report_progress = False
    pedido.rig_type = unreal.MetaHumanRigType.JOINTS_ONLY
    sub.request_auto_rigging(monge, pedido)


def texturas(monge):
    pedido = unreal.MetaHumanCharacterTextureRequestParams()
    pedido.blocking = True
    pedido.report_progress = False
    sub.request_texture_sources(monge, pedido)


def montar(monge, pasta):
    if not sub.can_build_meta_human(monge, True):
        raise RuntimeError("ainda não dá para montar (falta o esqueleto do rosto ou as texturas)")
    pedido = unreal.MetaHumanCharacterEditorBuildParameters()
    pedido.pipeline_type = unreal.MetaHumanDefaultPipelineType.OPTIMIZED
    pedido.pipeline_quality = unreal.MetaHumanQualityLevel.HIGH
    pedido.absolute_build_path = pasta + "/Montado"
    pedido.common_folder_path = pasta + "/Comum"
    pedido.enable_wardrobe_item_validation = False
    sub.build_meta_human(character=monge, params=pedido)


for quem, ficha in MONGES.items():
    if SO_ESTES and quem.lower() not in SO_ESTES.group(1).lower().split(","):
        continue
    pasta = "/Game/PunhosDeShaolin/Personagens/" + quem
    caminho = "%s/MHC_%s" % (pasta, quem)
    novo = not biblioteca.does_asset_exist(caminho)
    base = "/MetaHumanCharacter/Optional/Presets/%s.%s" % (ficha["modelo"], ficha["modelo"])
    monge = biblioteca.duplicate_loaded_asset(unreal.load_asset(base), caminho) if novo else unreal.load_asset(caminho)
    if not monge:
        raise RuntimeError("não criei o " + caminho)
    if not sub.try_add_object_to_edit(monge):
        raise RuntimeError("o MHC_%s está aberto em outro editor" % quem)
    try:
        if novo:
            tenta("corpo do " + quem, lambda: corpo(monge, ficha["medidas"]))
            tenta("pele do " + quem, lambda: pele(monge))
            tenta("cabelo e roupa do " + quem, lambda: cabelo_e_roupa(monge, *ficha["cores"]))
            biblioteca.save_loaded_asset(monge)
        if "-nuvemdaepic" in LINHA.lower():
            tenta("esqueleto do rosto do " + quem, lambda: esqueleto(monge))
            tenta("texturas altas do " + quem, lambda: texturas(monge))
            biblioteca.save_loaded_asset(monge)
            tenta("montagem do " + quem, lambda: montar(monge, pasta))
        else:
            diz("sem -NuvemDaEpic: o %s fica sem esqueleto do rosto, sem texturas altas e sem montagem" % quem)
    finally:
        sub.remove_object_to_edit(monge)
    biblioteca.save_directory(pasta, only_if_is_dirty=True, recursive=True)
    for item in sorted(biblioteca.list_assets(pasta)):
        diz("  ", item.split(".")[0])
diz("acabou")

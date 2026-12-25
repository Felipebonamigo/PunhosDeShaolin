# PUNHOS DE SHAOLIN — tira do MHC_Long e do MHC_Shen (os MetaHuman do PC-02) o que o editor gera nesta máquina, sem a nuvem da
# Epic: as malhas da cabeça e do corpo com os pesos, a pele e a sobrancelha. Usa só o que a Epic abre ao Python: a exportação
# de geometria (MetaHumanCharacterExportBlueprintLibrary) e as texturas da prévia. A pele vem em 1024 e o rosto sem o
# esqueleto da expressão: serve para vestir o monge no Blender (Tools/blender/vestir.py) até o Felipe entrar na conta
# da Epic e a montagem definitiva sair (Tools/montar-pc02-monges.py -NuvemDaEpic). Se algo aqui pedir conta, para.
#
# Precisa do editor com janela, porque a pele chega uns segundos depois de o personagem abrir:
#   UnrealEditor.exe PunhosDeShaolin.uproject "-ExecCmds=py <caminho completo>/Tools/tirar-monges.py"
# Tira os que já existem; com -Monges=Shen na linha de comando, só esse. Escreve em Art/Long e Art/Shen (fora do Git). As
# cópias das malhas ficam só na memória: nada é salvo no projeto.
import json
import os
import re

import unreal

PASTA = "/Game/PunhosDeShaolin/Personagens/%s"
ART = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Art/%s/"
ESPERA = 15.0                       # segundos até a pele chegar
DA_PELE, MAPAS = ("head_shader", "body_shader"), ("Basecolor", "Normal", "Cavity")      # de que materiais guardar as texturas, e quais
SAIDA, dados = "", {}               # a pasta e a ficha do monge da vez (passos)

sub = unreal.get_editor_subsystem(unreal.MetaHumanCharacterEditorSubsystem)
editor = unreal.MaterialEditingLibrary


def diz(texto):
    unreal.log_warning("[PC-02] " + texto)


def exportar(objeto, arquivo, exportador, opcoes=None):
    tarefa = unreal.AssetExportTask()
    for campo, valor in (("object", objeto), ("filename", SAIDA + arquivo), ("automated", True), ("prompt", False),
                         ("replace_identical", True), ("exporter", exportador), ("options", opcoes)):
        if valor is not None:
            tarefa.set_editor_property(campo, valor)
    return unreal.Exporter.run_asset_export_task(tarefa)


def fbx(malha, arquivo, exportador):
    opcoes = unreal.FbxExportOption()
    for campo in ("level_of_detail", "collision", "export_morph_targets", "vertex_color", "ascii"):
        opcoes.set_editor_property(campo, False)
    if not exportar(malha, arquivo, exportador, opcoes):
        raise RuntimeError("não exportei " + arquivo)


def textura(t):
    """Guarda a textura em PNG uma vez só e devolve o nome. A pele do rosto só existe na memória da placa: sai por outro caminho."""
    nome = t.get_name()
    if nome in dados["texturas"]:
        return nome
    # um asset da engine ou do plugin tem a imagem de origem; a textura feita na hora só existe na memória, e pedir a origem dela
    # derruba o editor
    diz("textura %s (%s)" % (nome, t.get_path_name()))
    if not t.get_path_name().startswith("/Engine/Transient") and exportar(t, nome + ".png", unreal.TextureExporterPNG()):
        como = "asset"
    else:
        opcoes = unreal.ImageWriteOptions()
        opcoes.set_editor_property("format", unreal.DesiredImageFormat.PNG)
        for campo, valor in (("bOverwriteFile", True), ("bAsync", False)):
            opcoes.set_editor_property(campo, valor)
        unreal.ImageWriteBlueprintLibrary.export_to_disk(t, SAIDA + nome + ".png", opcoes)
        como = "memória"
    dados["texturas"][nome] = {"de": t.get_path_name(), "como": como, "srgb": bool(t.get_editor_property("srgb"))}
    return nome


def valor_de(material, tipo, nome):
    if isinstance(material, unreal.MaterialInstanceDynamic):
        return getattr(material, "get_%s_parameter_value" % tipo)(nome)
    return getattr(editor, "get_material_instance_%s_parameter_value" % tipo)(material, nome)


def ficha(material, com_texturas):
    saida = {"pai": "", "numeros": {}, "cores": {}, "texturas": {}}
    base = material.get_editor_property("parent") if isinstance(material, unreal.MaterialInstance) else None
    saida["pai"] = base.get_path_name() if base else ""
    if not isinstance(material, unreal.MaterialInstance):
        return saida
    for n in editor.get_scalar_parameter_names(material):
        saida["numeros"][str(n)] = round(float(valor_de(material, "scalar", n)), 5)
    for n in editor.get_vector_parameter_names(material):
        c = valor_de(material, "vector", n)
        saida["cores"][str(n)] = [round(v, 5) for v in (c.r, c.g, c.b, c.a)]
    for n in editor.get_texture_parameter_names(material):
        t = valor_de(material, "texture", n)
        if t:
            saida["texturas"][str(n)] = textura(t) if com_texturas and str(n) in MAPAS and isinstance(t, unreal.Texture2D) else t.get_path_name()
    return saida


def ossos_de(malha):
    """Cada junta em repouso, no espaço do corpo: a montar-trajes.py leva para elas os ossos do Manny."""
    leitor, achados = unreal.SkeletonModifier(), {}
    if not leitor.set_skeletal_mesh(malha):
        raise RuntimeError("não li os ossos do corpo")
    for n in leitor.get_all_bone_names():
        t = leitor.get_bone_transform(n, True)
        p, r = t.translation, t.rotation
        achados[str(n)] = {"pai": str(leitor.get_parent_name(n)), "p": [p.x, p.y, p.z], "r": [r.x, r.y, r.z, r.w]}
    return achados


def cabelo(comp):
    """A sobrancelha: ao lado de cada pelo curto a Epic guarda o desenho dele no mapa do rosto (_baked), para quem está longe."""
    pelo = comp.get_editor_property("groom_asset")
    if not pelo:
        return
    achados = unreal.EditorAssetLibrary.list_assets(unreal.Paths.get_path(pelo.get_path_name()), False)
    desenhos = [textura(unreal.load_asset(a)) for a in achados if a.split(".")[0].endswith("_baked")]
    dados["pelos"].append({"nome": pelo.get_name(), "desenhos": desenhos})
    diz("pelo %s: %s" % (pelo.get_name(), ", ".join(desenhos) or "sem desenho pronto"))


def esperar(segundos):
    ate = estado["t"] + segundos
    while estado["t"] < ate:
        yield


def guardar_a_ficha(quem):
    json.dump(dados, open("%s%s.json" % (SAIDA, quem), "w", encoding="utf-8"), indent=1, ensure_ascii=False)


def passos(quem):
    global SAIDA, dados
    SAIDA, dados = ART % quem, {"malhas": {}, "materiais": {}, "texturas": {}, "pelos": []}
    os.makedirs(SAIDA, exist_ok=True)
    previa = PASTA % quem + "/Previa"                   # nunca é salva
    monge = unreal.load_asset(PASTA % quem + "/MHC_" + quem)
    if not monge or not sub.try_add_object_to_edit(monge):
        raise RuntimeError("não abri o MHC_" + quem)
    sub.assemble_for_preview(character=monge)
    ator = sub.spawn_meta_human_actor(monge, True)
    yield from esperar(ESPERA)
    pedido = unreal.MetaHumanGeometryExportParams()
    pedido.project_path, pedido.head_skeletal_mesh, pedido.body_skeletal_mesh = previa, True, True
    unreal.MetaHumanCharacterExportBlueprintLibrary.export_geometry(monge, pedido)
    yield
    for parte in ("Head", "Body"):
        malha = unreal.load_asset("%s/MHC_%s_%s" % (previa, quem, parte))
        if not malha:
            raise RuntimeError("a exportação não criou a malha " + parte)
        limite = malha.get_bounds()
        dados["malhas"][parte] = {
            "materiais": [[str(m.get_editor_property("material_slot_name")), m.get_editor_property("material_interface").get_name()]
                          for m in malha.get_editor_property("materials")],
            "centro": [round(v, 3) for v in (limite.origin.x, limite.origin.y, limite.origin.z)],
            "meio_tamanho": [round(v, 3) for v in (limite.box_extent.x, limite.box_extent.y, limite.box_extent.z)]}
        fbx(malha, "%s_%s.fbx" % (quem, parte), unreal.SkeletalMeshExporterFBX())
        if parte == "Body":
            dados["ossos"] = ossos_de(malha)
        diz("malha %s: %s" % (parte, json.dumps(dados["malhas"][parte])[:600]))
        yield
    for comp in ator.get_components_by_class(unreal.SkeletalMeshComponent):
        for i, nome in enumerate(comp.get_material_slot_names()):
            material = comp.get_material(i)
            if material:
                quer = str(nome).lower().startswith(DA_PELE)
                dados["materiais"]["%s/%s" % (comp.get_name(), nome)] = ficha(material, quer)
        yield
    for comp in ator.get_components_by_class(unreal.GroomComponent):
        cabelo(comp)
        yield
    guardar_a_ficha(quem)
    yield from esperar(3.0)         # tempo de os últimos PNG chegarem ao disco
    ator.destroy_actor()
    sub.remove_object_to_edit(monge)
    diz("acabou: %s com %d materiais, %d texturas, %d pelos em Art/%s" % (quem, len(dados["materiais"]), len(dados["texturas"]), len(dados["pelos"]), quem))


def todos():
    so_estes = re.search(r"-monges=([\w,]+)", unreal.SystemLibrary.get_command_line(), re.I)
    for quem in ("Long", "Shen"):
        if so_estes and quem.lower() not in so_estes.group(1).lower().split(","):
            continue
        if not unreal.EditorAssetLibrary.does_asset_exist(PASTA % quem + "/MHC_" + quem):
            diz("não há MHC_%s: rodar o Tools/montar-pc02-monges.py" % quem)
            continue
        try:
            yield from passos(quem)
        except Exception as erro:   # um que falha não leva o outro junto; a ficha do meio do caminho mostra onde parou
            guardar_a_ficha(quem)
            unreal.log_error("[PC-02] %s parou: %s: %s" % (quem, type(erro).__name__, erro))


estado = {"t": 0.0, "dentro": False}
roteiro = todos()


def quadro(delta):
    estado["t"] += delta
    if estado["dentro"]:            # a barra de progresso de uma exportação desenha a tela e chama o quadro de novo, no meio dele
        return
    estado["dentro"] = True
    try:
        next(roteiro)
    except BaseException as fim:
        unreal.unregister_slate_post_tick_callback(relogio)
        if not isinstance(fim, StopIteration):
            unreal.log_error("[PC-02] parou: %s: %s" % (type(fim).__name__, fim))
        unreal.SystemLibrary.quit_editor()
    finally:
        estado["dentro"] = False


relogio = unreal.register_slate_post_tick_callback(quadro)

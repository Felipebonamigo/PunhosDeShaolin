# PUNHOS DE SHAOLIN — monta a fase 2, o Bambuzal da Névoa (PC-83, depois do montar-pc16.py e do montar-pc99.py). A planta é a
# Tools/planta_da_floresta.py; as peças, as do templo e as que o modelar-floresta.py faz.
#   blender -b --factory-startup -t 4 -P Tools/blender/modelar-floresta.py
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc83.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Floresta/  o terreno, as folhas, o riacho, a árvore, o bambu caído, a tenda e as cores deles
#   Mapas/     L_Fase2_Floresta
import atexit
import json
import os
import shutil

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
# Só as funções e os nomes de pasta.
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
DO_99 = open(RAIZ + "Tools/montar-pc99.py", encoding="utf-8").read()
import planta_da_floresta as planta      # noqa: E402

TEMPLO, ITENS, PATIO, FUNDO, FLORESTA, ARMADILHAS = ("/Game/PunhosDeShaolin/" + p for p in ("Templo", "Itens", "Patio", "Fundo", "Floresta", "Armadilhas"))
MAPA = MAPAS + "/L_Fase2_Floresta"
# Com a passagem apontando para ele, o mapa velho fica preso na memória e a Unreal não salva outro por cima. Ele sai do disco antes de
# tudo, e volta se a montagem parar no meio.
ARQUIVO = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()) + "PunhosDeShaolin/Mapas/L_Fase2_Floresta.umap"
COPIA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_saved_dir()) + "L_Fase2_Floresta_antes.umap"
if os.path.exists(ARQUIVO):
    shutil.copy2(ARQUIVO, COPIA)
    os.remove(ARQUIVO)
    atexit.register(lambda: os.path.exists(ARQUIVO) or shutil.copy2(COPIA, ARQUIVO))
exec("def dupla_face(" + DO_08.split("def dupla_face(")[1].split("def do_templo(")[0])
CORES = {"Pedra": carregar(PATIO + "/M_PC02_PedraSeca")}
CORES.update({n: carregar(TEMPLO + "/MI_Templo" + n) for n in ("Terra", "Madeira", "Corda", "Folha", "Bambu", "Pano")})
CORES.update({n: tinta("MI_Floresta" + n, cor_, aspereza=aspera, pasta=FLORESTA) for n, cor_, aspera in (
    ("Musgo", (0.017, 0.028, 0.008), 0.95), ("Lama", (0.014, 0.010, 0.007), 0.30), ("Casca", (0.050, 0.036, 0.025), 0.95), ("Agua", (0.002, 0.005, 0.005), 0.06),
    ("Lona", (0.16, 0.13, 0.095), 0.9))})
dupla_face(CORES["Lona"])


def de_veia(m):
    """A corrupção acesa por dentro da casca, pulsando devagar."""
    pulso = conta(m, "float o = sin(T * 1.6 + P.z * 0.012 + P.x * 0.009); return float3(0.03, 1.0, 0.16) * (2.2 + 1.5 * o);", unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                  {"T": (no(m, unreal.MaterialExpressionTime, -700, -60), ""), "P": (no(m, unreal.MaterialExpressionWorldPosition, -700, 60), "")}, 0)
    me.connect_material_property(pulso, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -400, -240, constant=unreal.LinearColor(0.01, 0.05, 0.015, 1)), "",
                                 unreal.MaterialProperty.MP_BASE_COLOR)
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NANITE)


CORES["Veia"] = material("M_FlorestaVeia", de_veia)
CORES["Pelo"] = tinta("MI_FlorestaPelo", (0.060, 0.036, 0.020), aspereza=0.95, pasta=FLORESTA)
CORES.update(Carne=carregar(EFEITOS + "/M_Carne"), Osso=carregar(EFEITOS + "/M_Osso"), Fogo=carregar(PATIO + "/M_PC02_Chama"))
# A carne e o osso nasceram para os pedaços (PC-11), que não são Nanite; as peças daqui são, e sem a marca sairiam no cinza padrão.
for nome in ("Carne", "Osso"):
    me.set_material_usage(CORES[nome], unreal.MaterialUsage.MATUSAGE_NANITE)
    unreal.EditorAssetLibrary.save_loaded_asset(CORES[nome])

# ── 1. As peças da floresta ───────────────────────────────────────────────────────
exec("def peca_de_fora(" + open(RAIZ + "Tools/montar-pc07.py", encoding="utf-8").read().split("def peca_de_fora(")[1].split("sm_estrela =")[0])
MALHAS = {}
for nome, ficha in json.load(open(RAIZ + "Art/Floresta/pecas.json", encoding="utf-8")).items():
    malha = MALHAS[nome] = peca_de_fora(nome, FLORESTA, ficha["lado"], "Floresta")
    for i, s in enumerate(malha.get_editor_property("static_materials")):
        malha.set_material(i, CORES[str(s.get_editor_property("material_slot_name"))])
    if nome.startswith("SM_Terreno"):       # é o chão em que se pisa: a colisão é a própria malha, inteira
        malha.get_editor_property("body_setup").set_editor_property("collision_trace_flag", unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
    elif nome not in ("SM_Riacho", "SM_FogoNoChao"):
        nanite = malha.get_editor_property("nanite_settings")
        nanite.set_editor_property("enabled", True)
        malha.set_editor_property("nanite_settings", nanite)
    biblioteca.save_loaded_asset(malha)
for n in sorted({p["nome"] for p in planta.PECAS} - set(MALHAS)):
    MALHAS[n] = carregar((ARMADILHAS if n == "SM_Tronco" else TEMPLO) + "/" + n)
cubo, plano = (carregar("/Engine/BasicShapes/" + n) for n in ("Cube", "Plane"))
fogo_, tremula = carregar(PATIO + "/M_PC02_Chama"), carregar(PATIO + "/LF_PC02_Fogo")
s_noite, s_fogo = (carregar(SONS + "/" + n) for n in ("S_Noite", "S_Fogo"))
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
exec("def ator(" + DO_08.split("def ator(")[1].split("for n, p in enumerate(planta.PECAS):")[0])
exec("def invisivel(" + DO_99.split("def invisivel(")[1].split("# ── 1. O bambuzal")[0])

# ── 2. O lugar, na noite do L_PatioNoite ─────────────────────────────────────────────
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioNoite")
FICAM = {"PC02_Lua", "PC02_Atmosfera", "PC02_Ceu", "PC02_Nevoa", "PC02_Imagem"}
achados = {a.get_actor_label(): a for a in atores.get_all_level_actors() if a.get_actor_label() in FICAM}
if set(achados) != FICAM:
    raise RuntimeError("faltam no L_PatioNoite: %s" % (FICAM - set(achados)))
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label() not in FICAM and not isinstance(a, unreal.WorldSettings)])
por_o_lugar(planta)
for nome in [n for n in MALHAS if n.startswith(("SM_Terreno", "SM_Folhas", "SM_Riacho"))]:
    parado(nome[3:], MALHAS[nome], (0, 0, 0), solida=nome.startswith("SM_Terreno"), sombra=nome.startswith("SM_Terreno"))
# A névoa do lugar: mais grossa no chão e esverdeada.
nevoa = achados["PC02_Nevoa"].get_component_by_class(unreal.ExponentialHeightFogComponent)
segunda = nevoa.get_editor_property("second_fog_data").copy()
por_campos(segunda, fog_density=0.055, fog_height_falloff=0.9, fog_height_offset=-40.0)
por_campos(nevoa, second_fog_data=segunda)
DO_FUNDO = {}
for n, c in enumerate(planta.FUNDO):
    mi = DO_FUNDO.get(c["nome"])
    if not mi:
        # A repetição da pintura é a escala da peça, como na prova.
        mi = DO_FUNDO[c["nome"]] = criar("MI_Floresta_" + c["nome"][2:], FUNDO, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
        me.set_material_instance_parent(mi, carregar(FUNDO + "/MI_" + c["nome"][2:]))
        me.set_material_instance_scalar_parameter_value(mi, "Vezes", c["largura"] / c["repete"])
        biblioteca.save_loaded_asset(mi)
    cartao = parado("Fundo_%d" % n, plano, (c["x"], c["y"], c["topo"] - c["repete"] / 8.0), (90, 0, c["giro"]), (c["largura"] / 100.0, c["repete"] / 400.0, 1),
                    solida=False, sombra=False, materiais=[mi])
    cartao.static_mesh_component.set_editor_property("translucency_sort_priority", n - len(planta.FUNDO))
frente = ator(unreal.DirectionalLight, "Luz_Dos_Lutadores", (0, 0, 1600), (0, -32, -60)).get_component_by_class(unreal.DirectionalLightComponent)
frente.set_mobility(unreal.ComponentMobility.MOVABLE)
por_campos(frente, intensity=planta.LUZ_DOS_LUTADORES, use_temperature=True, temperature=4600, cast_shadows=False, atmosphere_sun_light=False,
           volumetric_scattering_intensity=0.0, indirect_lighting_intensity=0.0,
           lighting_channels=por_campos(unreal.LightingChannels(), channel0=False, channel1=True, channel2=False))
por_campos(ator(unreal.AmbientSound, "Som_Da_Noite", (4500, 0, 300)).get_editor_property("audio_component"),
           sound=s_noite, volume_multiplier=0.4, allow_spatialization=False)

# ── 2b. O caminho da névoa (PC-101) ─────────────────────────────────────────────────────
x, y = planta.no_mapa(planta.NEVOA)
nevoa_ = ator(unreal.PDSCaminhoDaNevoa, "CaminhoDaNevoa", (x, y, planta.altura(planta.NEVOA)), (0, 0, planta.rumo(planta.NEVOA)))
por_campos(nevoa_, largura_da_boca=float(planta.BOCA), som_do_erro=carregar(SONS + "/S_Grito_Do_Vento"), som_de_abrir=carregar(SONS + "/S_Bastao_Vento"))
for lanterna in nevoa_.get_editor_property("lanternas"):
    lanterna.set_editor_property("static_mesh", carregar(TEMPLO + "/SM_LanternaDoFestival"))

# ── 3. As armadilhas ──────────────────────────────────────────────────────────
from planta_das_armadilhas import CAIXA         # noqa: E402
for n, (id_, eixo, lado, giro) in enumerate(planta.ARMADILHAS):
    x, y = planta.no_mapa(eixo, lado)
    a = ator(carregar("%s/BP_Armadilha_%s" % (ARMADILHAS, id_)).generated_class(), "Armadilha_%s_%d" % (id_, n),
             (x, y, planta.chao(eixo, lado) + CAIXA[id_][2]), (0, 0, planta.rumo(eixo) + giro))
    if id_ == "braseiro":       # a peça e as labaredas são as do acampamento
        a.set_editor_property("efeito_parado", None)
        a.get_editor_property("malha").set_editor_property("static_mesh", None)
    a.set_editor_property("desfase", 0.0)
    if id_ == "troncos":
        quando, comeca = planta.TRONCOS[eixo]
        por_campos(a, quando_rola=getattr(unreal.PDSQuandoRola, quando), desfase=comeca)
# As tendas do acampamento caem com a Grão-Presa, e o que ardia nelas fica no chão da arena.
for n, (eixo, lado, giro, escala, quando, espera, fogos) in enumerate(planta.TENDAS):
    acende = []
    for k, (e_, l_) in enumerate(fogos):
        x, y = planta.no_mapa(e_, l_)
        a = ator(carregar(ARMADILHAS + "/BP_Armadilha_braseiro").generated_class(), "Fogo_Da_Tenda_%d_%d" % (n, k), (x, y, planta.chao(e_, l_) + CAIXA["braseiro"][2]),
                 (0, 0, planta.rumo(e_)))
        a.set_editor_property("apagada", True)
        por_campos(a.get_editor_property("malha"), static_mesh=MALHAS["SM_FogoNoChao"], relative_location=unreal.Vector(0, 0, -CAIXA["braseiro"][2]), cast_shadow=False)
        acende.append(a)
    x, y = planta.no_mapa(eixo, lado)
    t = ator(unreal.PDSPecaQueCai, "Tenda_%d" % n, (x, y, planta.chao(eixo, lado)), (0, 0, planta.rumo(eixo) + giro))
    por_campos(t.get_editor_property("malha"), static_mesh=MALHAS["SM_Tenda"], relative_scale3d=unreal.Vector(escala, escala, escala))
    # Murcha: a lona vai ao chão um pouco torta para o lado da câmera (roll negativo).
    por_campos(t, quando=getattr(unreal.PDSQuandoCai, quando), espera=espera, acende=acende, tombo=unreal.Rotator(-7, 4, 0), altura_que_sobra=0.17,
               efeito_ao_bater=carregar(EFEITOS + "/NS_Arm_Espalha"), som_ao_bater=carregar(SONS + "/S_Brasa_Espalha"))

# ── 4. O diretor, com o caminho em curva, e os trechos da câmera ──────────────────────────────────────
INIMIGOS = {id_: carregar(LUTADORES + "/" + bp) for id_, bp in (("sombra", "BP_Sombra"), ("loboRaiz", "BP_LoboRaiz"), ("arqueiro", "BP_Arqueiro"), ("garra", "BP_Garra"),
                                                               ("bruto", "BP_Bruto"), ("graoPresa", "BP_GraoPresa"))}
bp_barreira, padrao = blueprint("BP_BarreiraDeRaizes", FLORESTA, unreal.PDSBarreira)
por_campos(padrao, efeito_ao_subir=carregar(EFEITOS + "/NS_Arm_Terra"), som_ao_subir=carregar(SONS + "/S_Raizes"))
padrao.get_editor_property("malha").set_editor_property("static_mesh", MALHAS["SM_BarreiraDeRaizes"])
guardar(bp_barreira)
diretor = ator(unreal.PDSDiretorDaFase, "Diretor", (0, 0, 0))
por_campos(diretor, fase=2, inclinacao_da_camera=planta.INCLINACAO, profundidade_da_arena=2.0 * planta.BEIRA - 160.0, tocar_cenas=True, mostrar_arena=False,
           classe_da_barreira=bp_barreira.generated_class(),
           inimigos={k: v.generated_class() for k, v in INIMIGOS.items()}, classe_do_cha=carregar(ITENS + "/BP_Cha").generated_class(),
           classe_do_pergaminho=carregar(ITENS + "/BP_Pergaminho").generated_class(), caminho_com_curva=True)
exec("caminho = diretor" + DO_99.split("caminho = diretor")[1].split("mundo.get_world_settings()")[0])
mundo.get_world_settings().set_editor_property("default_game_mode", carregar(MAPAS + "/BP_ModoDeLuta").generated_class())
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
    raise RuntimeError("não consegui salvar o L_Fase2_Floresta")

unreal.log_warning("[PC-83] Bambuzal da Névoa montado: %d peças, %d luzes, %d armadilhas, %d pontos no caminho."
                   % (len(planta.PECAS), len(planta.LUZES), len(planta.ARMADILHAS), len(planta.CAMINHO)))

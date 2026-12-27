# PUNHOS DE SHAOLIN — monta a fase 3, a Cisterna dos Selos (PC-84, depois do montar-pc13.py, do montar-pc16.py e do montar-pc83.py). A planta é a
# Tools/planta_da_cisterna.py; as peças, as que o modelar-cisterna.py faz e as do templo.
#   blender -b --factory-startup -t 4 -P Tools/blender/modelar-cisterna.py
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc84.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Cisterna/  a caverna, a água, as comportas, as peças e as cores delas
#   Mapas/     L_Fase3_Poco
import json

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
# Só as funções e os nomes de pasta.
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
DO_99 = open(RAIZ + "Tools/montar-pc99.py", encoding="utf-8").read()
import planta_da_cisterna as planta      # noqa: E402

TEMPLO, ITENS, PATIO, CISTERNA, ARMADILHAS = ("/Game/PunhosDeShaolin/" + p for p in ("Templo", "Itens", "Patio", "Cisterna", "Armadilhas"))
MAPA = MAPAS + "/L_Fase3_Poco"
exec("def dupla_face(" + DO_08.split("def dupla_face(")[1].split("def do_templo(")[0])
CORES = {n: tinta("MI_Cisterna" + n, cor_, aspereza=aspera, pasta=CISTERNA) for n, cor_, aspera in (
    ("Rocha", (0.045, 0.050, 0.060), 0.75), ("Pedra", (0.085, 0.085, 0.090), 0.85), ("Lodo", (0.030, 0.036, 0.034), 0.42), ("Osso", (0.42, 0.36, 0.26), 0.6),
    ("AguaFunda", (0.002, 0.006, 0.011), 0.12), ("FerroVelho", (0.10, 0.042, 0.022), 0.62))}
dupla_face(CORES["AguaFunda"])


def de_alma(m):
    """A luz de quem morreu selando o poço: sobe devagar, sem piscar."""
    pulso = conta(m, "float o = sin(T * 0.9 - P.z * 0.021 + P.x * 0.006); return float3(0.10, 0.36, 1.0) * (2.6 + 0.9 * o);", unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                  {"T": (no(m, unreal.MaterialExpressionTime, -700, -60), ""), "P": (no(m, unreal.MaterialExpressionWorldPosition, -700, 60), "")}, 0)
    me.connect_material_property(pulso, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -400, -240, constant=unreal.LinearColor(0.01, 0.03, 0.08, 1)), "",
                                 unreal.MaterialProperty.MP_BASE_COLOR)
    m.set_editor_property("two_sided", True)
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NANITE)


CORES["Alma"] = material("M_CisternaAlma", de_alma)


def de_queda(m):
    """A água que cai: riscos claros descendo, mais escura que as almas."""
    risco = conta(m, "float a = P.x * 0.09 + P.y * 0.09; float o = 0.5 + 0.5 * sin(P.z * 0.035 + T * 13.0 + 2.0 * sin(a * 1.7)) * sin(a * 3.1);"
                     " return float3(0.035, 0.11, 0.24) * (0.35 + 1.5 * o * o);", unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                  {"T": (no(m, unreal.MaterialExpressionTime, -700, -60), ""), "P": (no(m, unreal.MaterialExpressionWorldPosition, -700, 60), "")}, 0)
    me.connect_material_property(risco, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -400, -240, constant=unreal.LinearColor(0.02, 0.05, 0.08, 1)), "",
                                 unreal.MaterialProperty.MP_BASE_COLOR)
    m.set_editor_property("two_sided", True)


QUEDA = material("M_CisternaQueda", de_queda)

# ── 1. As peças ───────────────────────────────────────────────────────────────────
exec("def peca_de_fora(" + open(RAIZ + "Tools/montar-pc07.py", encoding="utf-8").read().split("def peca_de_fora(")[1].split("sm_estrela =")[0])
MALHAS = {}
for nome, ficha in json.load(open(RAIZ + "Art/Cisterna/pecas.json", encoding="utf-8")).items():
    malha = MALHAS[nome] = peca_de_fora(nome, CISTERNA, ficha["lado"], "Cisterna")
    for i, s in enumerate(malha.get_editor_property("static_materials")):
        malha.set_material(i, QUEDA if nome == "SM_QuedaDagua" else CORES[str(s.get_editor_property("material_slot_name"))])
    if nome.startswith("SM_Caverna"):       # é o chão em que se pisa: a colisão é a própria malha, inteira
        malha.get_editor_property("body_setup").set_editor_property("collision_trace_flag", unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
    elif nome not in ("SM_AguaDaCisterna", "SM_QuedaDagua"):
        nanite = malha.get_editor_property("nanite_settings")
        nanite.set_editor_property("enabled", True)
        malha.set_editor_property("nanite_settings", nanite)
    biblioteca.save_loaded_asset(malha)
for n in sorted({p["nome"] for p in planta.PECAS} - set(MALHAS)):
    MALHAS[n] = carregar(TEMPLO + "/" + n)
cubo, plano = (carregar("/Engine/BasicShapes/" + n) for n in ("Cube", "Plane"))
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
exec("def ator(" + DO_08.split("def ator(")[1].split("for n, p in enumerate(planta.PECAS):")[0])
exec("def invisivel(" + DO_99.split("def invisivel(")[1].split("# ── 1. O bambuzal")[0])

# ── 2. O lugar: debaixo da terra não há lua nem céu, só a névoa e o acabamento da imagem ──────────────────────────────
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioNoite")
FICAM = {"PC02_Nevoa", "PC02_Imagem"}
achados = {a.get_actor_label(): a for a in atores.get_all_level_actors() if a.get_actor_label() in FICAM}
if set(achados) != FICAM:
    raise RuntimeError("faltam no L_PatioNoite: %s" % (FICAM - set(achados)))
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label() not in FICAM and not isinstance(a, unreal.WorldSettings)])
por_o_lugar(planta)
for a in atores.get_all_level_actors():      # na água lisa, o brilho de cada luz virava uma bola branca
    if isinstance(a, unreal.PointLight):
        a.get_component_by_class(unreal.LocalLightComponent).set_editor_property("specular_scale", 0.15)
for nome in [n for n in MALHAS if n.startswith("SM_Caverna")]:
    parado(nome[3:], MALHAS[nome], (0, 0, 0))
nevoa = achados["PC02_Nevoa"].get_component_by_class(unreal.ExponentialHeightFogComponent)
segunda = nevoa.get_editor_property("second_fog_data").copy()
por_campos(segunda, fog_density=0.05, fog_height_falloff=0.5, fog_height_offset=-300.0)
por_campos(nevoa, fog_density=0.012, second_fog_data=segunda, fog_inscattering_luminance=unreal.LinearColor(0.004, 0.010, 0.022, 1))
frente = ator(unreal.DirectionalLight, "Luz_Dos_Lutadores", (0, 0, 1600), (0, -32, -60)).get_component_by_class(unreal.DirectionalLightComponent)
frente.set_mobility(unreal.ComponentMobility.MOVABLE)
por_campos(frente, intensity=planta.LUZ_DOS_LUTADORES, use_temperature=True, temperature=6500, cast_shadows=False, atmosphere_sun_light=False,
           volumetric_scattering_intensity=0.0, indirect_lighting_intensity=0.0,
           lighting_channels=por_campos(unreal.LightingChannels(), channel0=False, channel1=True, channel2=False))
por_campos(ator(unreal.AmbientSound, "Som_Do_Vao", (5000, 0, 300)).get_editor_property("audio_component"),
           sound=carregar(SONS + "/S_Noite"), volume_multiplier=0.25, pitch_multiplier=0.6, allow_spatialization=False)

# ── 3. As quatro comportas (Nucleo/PDSComportas.h) ───────────────────────────────────────────────
x, y = planta.no_mapa(planta.PORTA)
base, rumo_ = planta.altura(planta.PORTA), planta.rumo(planta.PORTA)
cisterna = ator(unreal.PDSCisterna, "Cisterna", (x, y, base), (0, 0, rumo_))
daqui = cisterna.get_actor_transform().inverse()


def no_ator(componente, eixo, lado, z, giro, **mais):
    """A peça do ator num lugar do mapa: a altura é a do mapa, e o giro soma ao do caminho ali."""
    mx, my = planta.no_mapa(eixo, lado)
    componente.set_editor_property("relative_location", daqui.transform_location(unreal.Vector(mx, my, z)))
    componente.set_editor_property("relative_rotation", unreal.Rotator(0, 0, planta.rumo(eixo) + giro - rumo_))
    por_campos(componente, **mais)


agua = cisterna.get_editor_property("agua")
agua.set_editor_property("static_mesh", MALHAS["SM_AguaDaCisterna"])
# A água já vem no lugar do mapa: desfaz o do ator.
agua.set_editor_property("relative_location", daqui.transform_location(unreal.Vector(0, 0, planta.AGUA[2])))
agua.set_editor_property("relative_rotation", unreal.Rotator(0, 0, -rumo_))
no_ator(cisterna.get_editor_property("grade"), planta.PORTA, 0, base, 0, static_mesh=MALHAS["SM_PortaDaCisterna"])
no_ator(cisterna.get_editor_property("barreira"), planta.PORTA, 0, base + 400, 0)
for k, eixo in enumerate(planta.COMPORTAS):
    alto = planta.altura(eixo)
    no_ator(cisterna.get_editor_property("quedas")[k], eixo, planta.LADO_DA_COMPORTA + 38, alto + 84, 180, static_mesh=MALHAS["SM_QuedaDagua"],
             relative_scale3d=unreal.Vector(0.88, 1.0, 0.82))
    no_ator(cisterna.get_editor_property("luzes_das_camaras")[k], eixo, planta.LADO_DA_COMPORTA + 130, alto + 30, 0, specular_scale=0.15)
rodas = []
for k, (eixo, lado) in enumerate(planta.RODAS):
    x, y = planta.no_mapa(eixo, lado)
    z = planta.chao(eixo, lado)
    parado("PeDaRoda_%d" % k, MALHAS["SM_PeDaRoda"], (x, y, z), (0, 0, planta.rumo(eixo) + 180), solida=False)
    r = ator(unreal.PDSRodaDaComporta, "Roda_%d" % k, (x, y, z + 105), (0, 0, planta.rumo(eixo) + 180))
    r.get_editor_property("malha").set_editor_property("static_mesh", MALHAS["SM_RodaDaComporta"])
    r.get_editor_property("luz").set_editor_property("specular_scale", 0.15)
    rodas.append(r)
por_campos(cisterna, rodas=rodas, altura_da_agua=float(planta.DESCE), som_da_roda=carregar(SONS + "/S_Corrente"), som_de_abrir=carregar(SONS + "/S_Ronco_De_Pedra"))

# ── 4. As armadilhas ──────────────────────────────────────────────────────────
from planta_das_armadilhas import CAIXA         # noqa: E402
for n, (id_, eixo, lado, giro) in enumerate(planta.ARMADILHAS):
    x, y = planta.no_mapa(eixo, lado)
    ator(carregar("%s/BP_Armadilha_%s" % (ARMADILHAS, id_)).generated_class(), "Armadilha_%s_%d" % (id_, n),
         (x, y, planta.chao(eixo, lado) + CAIXA[id_][2]), (0, 0, planta.rumo(eixo) + giro)).set_editor_property("desfase", 0.0)
for n, (eixo, lado, meia) in enumerate(planta.ABISMOS):
    x, y = planta.no_mapa(eixo, lado)
    a = ator(carregar(ARMADILHAS + "/BP_Armadilha_abismo").generated_class(), "Abismo_%d" % n, (x, y, planta.altura(eixo) + planta.NO_VAO), (0, 0, planta.rumo(eixo)))
    a.get_editor_property("area").set_editor_property("box_extent", unreal.Vector(CAIXA["abismo"][0], meia, CAIXA["abismo"][2]))
    # Volta para o meio do caminho, 1 m acima dele.
    a.set_editor_property("ponto_de_volta", unreal.Vector(0, 80 - lado, 105 - planta.NO_VAO))

lajes = []
MALHAS["SM_LajeDaBeira"].get_editor_property("body_setup").set_editor_property("collision_trace_flag", unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
biblioteca.save_loaded_asset(MALHAS["SM_LajeDaBeira"])
for n, eixo in enumerate(planta.LAJES):
    x, y = planta.no_mapa(eixo, planta.LADO_DAS_LAJES)
    laje = ator(unreal.StaticMeshActor, "Laje_%d" % n, (x, y, planta.altura(eixo) + 1), (0, 0, planta.rumo(eixo)))
    malha = laje.static_mesh_component
    malha.set_mobility(unreal.ComponentMobility.MOVABLE)
    malha.set_static_mesh(MALHAS["SM_LajeDaBeira"])
    malha.set_collision_profile_name("BlockAll")
    malha.set_collision_object_type(unreal.CollisionChannel.ECC_WORLD_STATIC)
    lajes.append(laje)
x, y = planta.no_mapa(planta.LAJES[2], planta.LADO_DAS_LAJES)
por_campos(ator(unreal.PDSBeiraQueCai, "Beira_Do_Gigante", (x, y, planta.altura(planta.LAJES[2])), (0, 0, 0)), lajes=lajes,
           poeira=carregar(EFEITOS + "/NS_Arm_Terra"), som_de_tremer=carregar(SONS + "/S_Ronco_De_Pedra"))

# ── 5. O diretor, com o caminho em curva, e os trechos da câmera ──────────────────────────────────────
INIMIGOS = {id_: carregar(LUTADORES + "/" + bp) for id_, bp in (("sombra", "BP_Sombra"), ("almaPresa", "BP_AlmaPresa"), ("arqueiro", "BP_Arqueiro"), ("garra", "BP_Garra"),
                                                               ("bruto", "BP_Bruto"), ("gigante", "BP_Gigante"))}
bp_barreira, padrao = blueprint("BP_BarreiraDeGrades", CISTERNA, unreal.PDSBarreira)
por_campos(padrao, efeito_ao_subir=carregar(EFEITOS + "/NS_Arm_Terra"), som_ao_subir=carregar(SONS + "/S_Corrente"))
padrao.get_editor_property("malha").set_editor_property("static_mesh", MALHAS["SM_GradeDaCisterna"])
guardar(bp_barreira)
diretor = ator(unreal.PDSDiretorDaFase, "Diretor", (0, 0, 0))
por_campos(diretor, fase=3, inclinacao_da_camera=planta.INCLINACAO, profundidade_da_arena=2.0 * planta.BEIRA - 160.0, tocar_cenas=True, mostrar_arena=False,
           classe_da_barreira=bp_barreira.generated_class(),
           inimigos={k: v.generated_class() for k, v in INIMIGOS.items()}, classe_do_cha=carregar(ITENS + "/BP_Cha").generated_class(),
           classe_do_pergaminho=carregar(ITENS + "/BP_Pergaminho").generated_class(), caminho_com_curva=True)
exec("caminho = diretor" + DO_99.split("caminho = diretor")[1].split("mundo.get_world_settings()")[0])
for t in atores.get_all_level_actors():
    if isinstance(t, unreal.PDSTrechoDaCamera) and t.get_editor_property("inicio_no_eixo") in planta.TETO_DO_GIRO:
        t.set_editor_property("giro_maximo", float(planta.TETO_DO_GIRO[t.get_editor_property("inicio_no_eixo")]))
por_campos(mundo.get_world_settings(), default_game_mode=carregar(MAPAS + "/BP_ModoDeLuta").generated_class(), kill_z=float(planta.KILLZ))
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
    raise RuntimeError("não consegui salvar o L_Fase3_Poco")

unreal.log_warning("[PC-84] Cisterna dos Selos montada: %d peças, %d luzes, %d armadilhas, %d pontos no caminho."
                   % (len(planta.PECAS), len(planta.LUZES), len(planta.ARMADILHAS) + len(planta.ABISMOS), len(planta.CAMINHO)))

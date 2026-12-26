# PUNHOS DE SHAOLIN — monta a prova do caminho contínuo (PC-99, depois do montar-pc17.py): o fim do pátio com o portão dos três sinos, a
# descida em curva e o começo do bambuzal. A planta é a Tools/planta_do_caminho.py; as peças, as do templo (montar-pc08.py).
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc99.py
# Antes, fora da Unreal: blender -b --factory-startup -P Tools/blender/modelar-templo.py -- <fotos> SM_PortaoVazado SM_ChaoDaMata SM_Capim
# Pode rodar de novo: refaz os dois mapas. Cria em Content/PunhosDeShaolin/Mapas:
#   L_ProvaBambuzal   da metade da descida em diante; o portão a carrega durante o puzzle
#   L_ProvaDoCaminho  o pátio, o portão, os sinos, o diretor e a luz
import json
import os

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
# Só as funções e os nomes de pasta.
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
import planta_do_caminho as planta      # noqa: E402

TEMPLO, ITENS, PATIO, FUNDO = ("/Game/PunhosDeShaolin/" + p for p in ("Templo", "Itens", "Patio", "Fundo"))
MAPA, MAPA_DA_MATA = MAPAS + "/L_ProvaDoCaminho", MAPAS + "/L_ProvaBambuzal"
CORES = {"Pedra": carregar(PATIO + "/M_PC02_PedraSeca"), "Reboco": carregar(PATIO + "/M_PC02_Reboco"), "Laca": carregar(PATIO + "/M_PC02_Madeira"),
         "Terra": carregar(TEMPLO + "/MI_TemploTerra")}
# As três peças que só este trecho usa: o modelar-templo.py as escreve em Art/Templo.
exec("def peca_de_fora(" + open(RAIZ + "Tools/montar-pc07.py", encoding="utf-8").read().split("def peca_de_fora(")[1].split("sm_estrela =")[0])
DO_PATIO = {"Pedra": "PedraSeca", "Laca": "Madeira", "Telha": "Telha"}
for nome in ("SM_PortaoVazado", "SM_ChaoDaMata", "SM_Capim"):
    ficha = json.load(open(RAIZ + "Art/Templo/pecas.json", encoding="utf-8"))[nome]
    malha = peca_de_fora(nome, TEMPLO, ficha["lado"], "Templo")
    for i, s in enumerate(malha.get_editor_property("static_materials")):
        cor_ = str(s.get_editor_property("material_slot_name"))
        malha.set_material(i, carregar(PATIO + "/M_PC02_" + DO_PATIO[cor_]) if cor_ in DO_PATIO else carregar(TEMPLO + "/MI_Templo" + cor_))
    nanite = malha.get_editor_property("nanite_settings")
    nanite.set_editor_property("enabled", True)
    malha.set_editor_property("nanite_settings", nanite)
    biblioteca.save_loaded_asset(malha)
MALHAS = {n: carregar(TEMPLO + "/" + n) for n in sorted({p["nome"] for p in planta.PATIO.PECAS + planta.BAMBUZAL.PECAS} | {"SM_Sino", "SM_FolhaDoPortao"})}
cubo, plano = (carregar("/Engine/BasicShapes/" + n) for n in ("Cube", "Plane"))
fogo_, tremula = carregar(PATIO + "/M_PC02_Chama"), carregar(PATIO + "/LF_PC02_Fogo")
s_noite, s_fogo, s_sino, s_abrir = (carregar(SONS + "/" + n) for n in ("S_Noite", "S_Fogo", "S_Sino", "S_Tronco_Rola"))
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
exec("def ator(" + DO_08.split("def ator(")[1].split("for n, p in enumerate(planta.PECAS):")[0])


def invisivel(nome, b, so_gente):
    x, y, z = b["onde"]
    m = parado(nome, cubo, (x, y, z), (0, 0, b["giro"]), [v / 100.0 for v in b["tamanho"]], sombra=False)
    m.set_actor_hidden_in_game(True)
    c = m.static_mesh_component
    if so_gente:
        c.set_collision_profile_name("InvisibleWall")
        c.set_collision_response_to_all_channels(unreal.CollisionResponseType.ECR_IGNORE)
        c.set_collision_response_to_channel(unreal.CollisionChannel.ECC_PAWN, unreal.CollisionResponseType.ECR_BLOCK)


def por_o_lugar(lugar):
    """As peças, os blocos, o fogo, as luzes e as beiras de um lugar no mapa aberto."""
    for n, p in enumerate(lugar.PECAS):
        parado("%s_%03d" % (p["nome"][3:], n), MALHAS[p["nome"]], p["onde"], (p["tomba"], 0, p["giro"]), (p["escala"],) * 3, p["solida"],
               p["nome"] != "SM_LanternaDoFestival")
    for n, b in enumerate(lugar.BLOCOS):
        (x, y, z), t = b["onde"], b["tamanho"]
        parado("Bloco_%03d" % n, cubo, (x, y, z + t[2] / 2.0), (0, 0, b["giro"]), [v / 100.0 for v in t], materiais=[CORES[b["material"]]])
    for n, b in enumerate(lugar.BEIRAS):
        invisivel("Beira_%03d" % n, b, True)
    for n, (x, y, z, e) in enumerate(lugar.FOGOS):
        for k, (dx, dy, largo, alto) in enumerate(((-14, 6, 95, 120), (18, -8, 80, 95), (2, 14, 60, 70))):
            parado("Labareda_%02d_%d" % (n, k), plano, (x + dx * e, y + dy, z + alto * e / 2), (90, 0, 0), (largo * e / 100.0, alto * e / 100.0, 1),
                   solida=False, sombra=False, materiais=[fogo_])
        c = ator(unreal.AmbientSound, "Som_Do_Fogo_%d" % n, (x, y, z)).get_editor_property("audio_component")
        perto = c.get_editor_property("attenuation_overrides")
        por_campos(perto, attenuation_shape_extents=unreal.Vector(1000, 0, 0), falloff_distance=1600.0)
        por_campos(c, sound=s_fogo, volume_multiplier=0.6 * e, override_attenuation=True, attenuation_overrides=perto)
    for n, l in enumerate(lugar.LUZES):
        c = ator(unreal.PointLight, "Luz_%02d" % n, l["onde"]).get_component_by_class(unreal.LocalLightComponent)
        c.set_mobility(unreal.ComponentMobility.MOVABLE)
        por_campos(c, intensity_units=unreal.LightUnits.LUMENS, intensity=l["lumens"], use_temperature=l["cor"] is None, temperature=l["kelvin"],
                   attenuation_radius=l["raio"], source_radius=16.0, cast_shadows=l["sombra"], volumetric_scattering_intensity=1.2)
        if l["cor"]:
            c.set_light_color(unreal.LinearColor(*l["cor"], 1))
        if l["fogo"]:
            c.set_editor_property("light_function_material", tremula)


# ── 1. O bambuzal, no mapa que carrega no meio do jogo ──────────────────────────────────────────
mata = unreal.EditorLoadingAndSavingUtils.new_blank_map(False)
por_o_lugar(planta.BAMBUZAL)
if not unreal.EditorLoadingAndSavingUtils.save_map(mata, MAPA_DA_MATA):
    raise RuntimeError("não consegui salvar o L_ProvaBambuzal")

# ── 2. O pátio e a descida, na noite do L_PatioNoite ─────────────────────────────────────────
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioNoite")
FICAM = {"PC02_Lua", "PC02_Atmosfera", "PC02_Ceu", "PC02_Nevoa", "PC02_Imagem"}
achados = {a.get_actor_label() for a in atores.get_all_level_actors()} & FICAM
if achados != FICAM:
    raise RuntimeError("faltam no L_PatioNoite: %s" % (FICAM - achados))
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label() not in FICAM and not isinstance(a, unreal.WorldSettings)])
por_o_lugar(planta.PATIO)
# O chão do pátio em que se pisa: liso; as lajes são só para ver.
invisivel("Piso", dict(onde=(1000, 0, -50), tamanho=(4400, 1300, 100), giro=0), False)
for n, c in enumerate(planta.FUNDO):
    # O material da fase 1 repete a pintura por outra largura: aqui a repetição é a escala da peça.
    mi = criar("MI_Prova_" + c["nome"][2:], FUNDO, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    me.set_material_instance_parent(mi, carregar(FUNDO + "/MI_" + c["nome"][2:]))
    me.set_material_instance_scalar_parameter_value(mi, "Vezes", c["largura"] / c["repete"])
    biblioteca.save_loaded_asset(mi)
    cartao = parado("Fundo_%d" % n, plano, (c["x"], c["y"], c["topo"] - c["repete"] / 8.0), (90, 0, 0), (c["largura"] / 100.0, c["repete"] / 400.0, 1),
                    solida=False, sombra=False, materiais=[mi])
    cartao.static_mesh_component.set_editor_property("translucency_sort_priority", n - len(planta.FUNDO))
frente = ator(unreal.DirectionalLight, "Luz_Dos_Lutadores", (0, 0, 1600), (0, -32, -60)).get_component_by_class(unreal.DirectionalLightComponent)
frente.set_mobility(unreal.ComponentMobility.MOVABLE)
por_campos(frente, intensity=planta.LUZ_DOS_LUTADORES, use_temperature=True, temperature=4600, cast_shadows=False, atmosphere_sun_light=False,
           volumetric_scattering_intensity=0.0, indirect_lighting_intensity=0.0,
           lighting_channels=por_campos(unreal.LightingChannels(), channel0=False, channel1=True, channel2=False))
por_campos(ator(unreal.AmbientSound, "Som_Da_Noite", (4500, 0, 300)).get_editor_property("audio_component"),
           sound=s_noite, volume_multiplier=0.4, allow_spatialization=False)

# ── 3. Os três sinos e o portão ───────────────────────────────────────────────────
sinos = []
for nota, eixo, escala, gancho in sorted(planta.SINOS):
    x, y = planta.no_mapa(eixo, planta.LADO_DO_SINO)
    s = ator(unreal.PDSSinoDoPortao, "Sino_%d" % nota, (x, y, 130))
    por_campos(s, nota=nota, som=s_sino)
    por_campos(s.get_editor_property("malha"), static_mesh=MALHAS["SM_Sino"], relative_location=unreal.Vector(0, 0, gancho - 130),
               relative_scale3d=unreal.Vector(escala, escala, escala))
    sinos.append(s)
portao = ator(unreal.PDSPortaoDosSinos, "Portao", (planta.PORTAO, 0, 0))
por_campos(portao, sinos=sinos, som_do_sino=s_sino, som_de_abrir=s_abrir, lugar_seguinte=carregar(MAPA_DA_MATA))
for nome, y, giro in (("folha_esquerda", -240, 90), ("folha_direita", 240, -90)):
    por_campos(portao.get_editor_property(nome), static_mesh=MALHAS["SM_FolhaDoPortao"], relative_location=unreal.Vector(0, y, 0),
               relative_rotation=unreal.Rotator(0, 0, giro), relative_scale3d=unreal.Vector(1.3, 1.3, 1.3))
for n, (y, escala) in enumerate(((-130, 0.42), (0, 0.32), (130, 0.24))):      # do grave ao agudo, na ordem de quem chega
    por_campos(portao.get_editor_property("sinos_do_portao")[n], static_mesh=MALHAS["SM_Sino"], relative_location=unreal.Vector(-62, y, 372),
               relative_scale3d=unreal.Vector(escala, escala, escala))
    por_campos(portao.get_editor_property("luzes_do_portao")[n], relative_location=unreal.Vector(-120, 0, -90))

# ── 4. O diretor, com o caminho em curva, e os trechos da câmera ──────────────────────────────────────
INIMIGOS = {id_: carregar(LUTADORES + "/" + bp) for id_, bp in (("sombra", "BP_Sombra"), ("loboRaiz", "BP_LoboRaiz"))}
diretor = ator(unreal.PDSDiretorDaFase, "Diretor", (0, 0, 0))
por_campos(diretor, fase=20, inclinacao_da_camera=planta.INCLINACAO, profundidade_da_arena=2.0 * planta.BEIRA - 160.0, tocar_cenas=False, mostrar_arena=False,
           inimigos={k: v.generated_class() for k, v in INIMIGOS.items()}, classe_do_cha=carregar(ITENS + "/BP_Cha").generated_class(),
           classe_do_pergaminho=carregar(ITENS + "/BP_Pergaminho").generated_class(), caminho_com_curva=True)
caminho = diretor.get_editor_property("caminho")
caminho.set_spline_points([unreal.Vector(*p) for p in planta.CAMINHO], unreal.SplineCoordinateSpace.WORLD, True)
if caminho.get_number_of_spline_points() != len(planta.CAMINHO):
    raise RuntimeError("o caminho ficou com %d pontos" % caminho.get_number_of_spline_points())
for n, (inicio, fim_, mais, sobe, gira) in enumerate(planta.TRECHOS):
    meio = (inicio + fim_) / 2.0
    x, y = planta.no_mapa(meio)
    t = ator(unreal.PDSTrechoDaCamera, "Trecho_%d" % n, (x, y, planta.rampa(meio) + 150), (0, 0, planta.rumo(meio)))
    # Na curva a caixa não mede o trecho: o começo e o fim vão escritos, no eixo do caminho.
    por_campos(t, distancia_extra=mais, inclinacao_extra=sobe, giro_extra=gira, inicio_no_eixo=inicio, fim_no_eixo=fim_)
    t.get_editor_property("caixa").set_box_extent(unreal.Vector(min(400.0, (fim_ - inicio) / 2.0), 450, 150))
for n, y in enumerate((-60, 100, -220, 260)):
    ator(unreal.PlayerStart, "Partida_%d" % (n + 1), (60 - 70 * (n // 2), y, 95)).set_editor_property("player_start_tag", str(n + 1))
mundo.get_world_settings().set_editor_property("default_game_mode", carregar(MAPAS + "/BP_ModoDeLuta").generated_class())
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
    raise RuntimeError("não consegui salvar o L_ProvaDoCaminho")

unreal.log_warning("[PC-99] Prova do caminho montada: %d peças no pátio, %d no bambuzal, %d pontos no caminho."
                   % (len(planta.PATIO.PECAS), len(planta.BAMBUZAL.PECAS), len(planta.CAMINHO)))

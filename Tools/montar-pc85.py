# PUNHOS DE SHAOLIN — monta a fase 4, a Torre do Feiticeiro (PC-85, depois do montar-pc13.py, do montar-pc15.py e do montar-pc16.py). A planta é a
# Tools/planta_da_torre.py; as peças, as que o modelar-torre.py faz e as do templo.
#   blender -b --factory-startup -t 4 -P Tools/blender/modelar-torre.py
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc85.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Torre/  o penhasco, a ponte, a porta, a galeria, o alto, o céu e as cores deles
#   Mapas/  L_Fase4_Torre
import json

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
# Só as funções e os nomes de pasta.
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
DO_99 = open(RAIZ + "Tools/montar-pc99.py", encoding="utf-8").read()
import planta_da_torre as planta      # noqa: E402

TEMPLO, ITENS, PATIO, TORRE, ARMADILHAS = ("/Game/PunhosDeShaolin/" + p for p in ("Templo", "Itens", "Patio", "Torre", "Armadilhas"))
MAPA = MAPAS + "/L_Fase4_Torre"
DO_02 = open(RAIZ + "Tools/montar-pc02-patio.py", encoding="utf-8").read()
COR3, NUMERO = unreal.CustomMaterialOutputType.CMOT_FLOAT3, unreal.CustomMaterialOutputType.CMOT_FLOAT1
exec("def dupla_face(" + DO_08.split("def dupla_face(")[1].split("def do_templo(")[0])
CORES = {n: tinta("MI_Torre" + n, cor_, aspereza=aspera, pasta=TORRE) for n, cor_, aspera in (("Ferro", (0.02, 0.02, 0.022), 0.5),)}
CORES.update(Piso=carregar(PATIO + "/M_PC02_PedraMolhada"), Telha=carregar(PATIO + "/M_PC02_Telha"))
# A pedra escaneada do pátio, em tons de noite: a da torre e a do penhasco, com menos poça.
do_02 = dict(unreal=unreal, me=me, biblioteca=biblioteca)
exec("def por(" + DO_02.split("def por(")[1].split("def material(")[0] + "def textura(" + DO_02.split("def textura(")[1].split("def liso(")[0], do_02)
do_02.update(TEXTURAS=PATIO + "/Texturas/", avisar=unreal.log_error)
CORES["PedraEscura"] = material("M_TorrePedra", do_02["pedra"]("T_Limestone_Grey_C", "T_Limestone_N", 260.0, (0.17, 0.17, 0.19), 0.62, 0.2, 0.62))
CORES["Rocha"] = material("M_TorreRocha", do_02["pedra"]("T_Limestone_Grey_C", "T_Limestone_N", 520.0, (0.13, 0.13, 0.15), 0.55, 0.08, 0.50))
# Um ruído em camadas, para as nuvens: o nó de HLSL não aceita função solta, só dentro de um struct.
RUIDO = """struct R {
 float h(float2 p) { return frac(sin(dot(p, float2(127.1, 311.7))) * 43758.5453); }
 float n(float2 p) { float2 i = floor(p), f = frac(p); f = f * f * (3 - 2 * f);
  return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
 float f(float2 p) { float s = 0, a = 0.5; for (int k = 0; k < 5; k++) { s += a * n(p); p = p * 2.03 + 17.3; a *= 0.5; } return s; } } r;
"""


def entradas(m, *quais):
    """As entradas do nó: T (tempo), P (lugar no mundo), UV e, pelo nome, os números que o jogo muda."""
    tudo = {}
    for k, q in enumerate(quais):
        nome, padrao_ = q if isinstance(q, tuple) else (q, None)
        if nome == "T":
            e = no(m, unreal.MaterialExpressionTime, -700, 90 * k)
        elif nome == "P":
            e = no(m, unreal.MaterialExpressionWorldPosition, -700, 90 * k)
        elif nome == "UV":
            e = no(m, unreal.MaterialExpressionTextureCoordinate, -700, 90 * k)
        else:
            e = no(m, unreal.MaterialExpressionScalarParameter, -700, 90 * k, parameter_name=nome, default_value=padrao_)
        tudo[nome] = (e, "")
    return tudo


def aceso(nome, codigo, *quais, alfa=None, base=(0.01, 0.01, 0.01), **mais):
    def montar_(m):
        e = entradas(m, *quais)
        me.connect_material_property(conta(m, codigo, COR3, e, 0), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
        if alfa:
            me.connect_material_property(conta(m, alfa, NUMERO, e, 260), "", unreal.MaterialProperty.MP_OPACITY)
        if mais.get("shading_model") != unreal.MaterialShadingModel.MSM_UNLIT:
            me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -400, -240, constant=unreal.LinearColor(*base, 1)), "", unreal.MaterialProperty.MP_BASE_COLOR)
    return material(nome, montar_, **mais)


SEM_LUZ = dict(shading_model=unreal.MaterialShadingModel.MSM_UNLIT, two_sided=True)
CORES["Cinabrio"] = aceso("M_TorreCinabrio", "return float3(1.0, 0.13, 0.035) * Brilho;", ("Brilho", 0.7), base=(0.16, 0.02, 0.01))
CORES["Verde"] = aceso("M_TorreVerde", "float o = sin(T * 1.1 - P.z * 0.012 + P.x * 0.004); return float3(0.07, 1.0, 0.22) * (1.7 + 0.6 * o);", "T", "P", two_sided=True)
for letra, c in zip("ABCD", ((1.0, 0.42, 0.07), (1.0, 0.05, 0.06), (0.10, 0.24, 1.0), (0.06, 0.75, 0.30))):
    CORES["Vidro" + letra] = aceso("M_TorreVidro" + letra, RUIDO + "return float3(%s, %s, %s) * (0.35 + 0.9 * r.n(P.xz * 0.05 + P.y * 0.05));" % c, "P", base=[v * 0.3 for v in c])
CEU = aceso("M_TorreCeu", RUIDO + """float3 d = normalize(P - float3(5000, 0, 0));
float2 q = d.xy / (max(d.z, 0.0) + 0.22);
float w = r.f(q * 1.3 + T * 0.010);
float n = r.f(q * 2.1 + w * 1.6 - T * 0.016);
float3 c = lerp(float3(0.010, 0.014, 0.026), float3(0.15, 0.20, 0.34), smoothstep(0.30, 0.72, n));
float fura = pow(saturate(r.n(q * 1.1 + 5.0)), 2.0);
c += Clarao * float3(1.6, 2.1, 3.4) * smoothstep(0.28, 0.8, n) * (0.15 + 1.4 * fura);
return lerp(float3(0.060, 0.085, 0.150) * (1 + 7 * Clarao), c, smoothstep(-0.02, 0.22, d.z));""", "T", "P", ("Clarao", 0.0), **SEM_LUZ)
MAR = aceso("M_TorreMarDeNuvens", RUIDO + """float2 q = P.xy / 2600.0;
float n = r.f(q + r.f(q * 0.6 + T * 0.012) * 1.5 + T * 0.02);
float3 c = lerp(float3(0.010, 0.015, 0.030), float3(0.17, 0.23, 0.40), smoothstep(0.28, 0.75, n) * saturate((P.z + 1250.0) / 600.0));
c += Clarao * float3(1.0, 1.4, 2.4) * smoothstep(0.35, 0.8, n);
return lerp(c, float3(0.060, 0.085, 0.150) * (1 + 7 * Clarao), smoothstep(9000, 24000, length(P.xy - float2(5000, 0))));""", "T", "P", ("Clarao", 0.0), **SEM_LUZ)
# A importação vira o V (1 - v): sem desvirar, o esmaecer das pontas apagava a chuva inteira.
CHUVA = aceso("M_TorreChuva", """float2 u = float2(UV.x * 8.0, 1.0 - UV.y);
float c = floor(u.x), h = frac(sin(c * 91.7) * 4375.3), v = u.y * 0.35 - T * (4.6 + 1.8 * h) + h * 31.0;
float g = frac(sin(floor(v) * 57.3 + c * 13.1) * 1357.9), x = abs(frac(u.x) - 0.2 - 0.6 * h);
float risco = smoothstep(0.042, 0.0, x) * smoothstep(0.0, 0.18, frac(v)) * smoothstep(0.46, 0.20, frac(v)) * step(0.45, g);
float ponta = smoothstep(0.0, 4.0, u.y) * smoothstep(18.0, 14.0, u.y);
return float3(0.30, 0.38, 0.55) * 0.9 * risco * ponta;""", "T", "UV", blend_mode=unreal.BlendMode.BLEND_ADDITIVE,
 **SEM_LUZ)
FUNIL = aceso("M_TorreRedemoinho", RUIDO + """float a = atan2(UV.y, UV.x + 0.001);
float n = r.f(float2(P.z * 0.0011 - T * 0.55, P.x * 0.0013 + P.y * 0.0013));
return float3(0.05, 0.62, 0.17) * smoothstep(0.34, 0.8, n) * 0.55 * smoothstep(3600.0, 900.0, P.z);""", "T", "P", "UV", blend_mode=unreal.BlendMode.BLEND_ADDITIVE, **SEM_LUZ)
CORES.update(Nuvem=CEU, Chuva=CHUVA)
TROCA = {"SM_MarDeNuvens": MAR, "SM_Redemoinho": FUNIL}

# ── 1. As peças ───────────────────────────────────────────────────────────────────
exec("def peca_de_fora(" + open(RAIZ + "Tools/montar-pc07.py", encoding="utf-8").read().split("def peca_de_fora(")[1].split("sm_estrela =")[0])
MALHAS = {}
SEM_NANITE = ("SM_Penhasco", "SM_Piso", "SM_CeuDeNuvens", "SM_MarDeNuvens", "SM_PanosDeChuva", "SM_Redemoinho", "SM_Vitral", "SM_Desenho", "SM_AroDoSelo", "SM_CirculoDoRitual")
for nome, ficha in json.load(open(RAIZ + "Art/Torre/pecas.json", encoding="utf-8")).items():
    malha = MALHAS[nome] = peca_de_fora(nome, TORRE, ficha["lado"], "Torre")
    for i, s in enumerate(malha.get_editor_property("static_materials")):
        malha.set_material(i, TROCA.get(nome) or CORES[str(s.get_editor_property("material_slot_name"))])
    if nome.startswith(("SM_Penhasco", "SM_Piso")):       # é o chão em que se pisa: a colisão é a própria malha, inteira
        malha.get_editor_property("body_setup").set_editor_property("collision_trace_flag", unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
    nanite = malha.get_editor_property("nanite_settings")
    nanite.set_editor_property("enabled", not nome.startswith(SEM_NANITE))
    malha.set_editor_property("nanite_settings", nanite)
    biblioteca.save_loaded_asset(malha)
for m in {CORES["Cinabrio"], CORES["Verde"]}:
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NANITE)
    biblioteca.save_loaded_asset(m)
for n in sorted({p["nome"] for p in planta.PECAS} - set(MALHAS)):
    MALHAS[n] = carregar(TEMPLO + "/" + n)
fogo_, tremula = carregar(PATIO + "/M_PC02_Chama"), carregar(PATIO + "/LF_PC02_Fogo")
s_fogo = carregar(SONS + "/S_Fogo")
cubo, plano = (carregar("/Engine/BasicShapes/" + n) for n in ("Cube", "Plane"))
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
exec("def ator(" + DO_08.split("def ator(")[1].split("for n, p in enumerate(planta.PECAS):")[0])
exec("def invisivel(" + DO_99.split("def invisivel(")[1].split("# ── 1. O bambuzal")[0])

# ── 2. O lugar: a noite do pátio com o céu fechado ───────────────────────────────────────────────
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioNoite")
FICAM = {"PC02_Lua", "PC02_Ceu", "PC02_Nevoa", "PC02_Imagem"}
achados = {a.get_actor_label(): a for a in atores.get_all_level_actors() if a.get_actor_label() in FICAM}
if set(achados) != FICAM:
    raise RuntimeError("faltam no L_PatioNoite: %s" % (FICAM - set(achados)))
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label() not in FICAM and not isinstance(a, unreal.WorldSettings)])
por_o_lugar(planta)
for a in atores.get_all_level_actors():      # no piso molhado, o brilho de cada luz virava uma bola branca
    if isinstance(a, unreal.PointLight):
        a.get_component_by_class(unreal.LocalLightComponent).set_editor_property("specular_scale", 0.05)
        if not a.get_actor_label().startswith("Selo"):       # na névoa, cada luz virava uma bola pendurada no ar
            a.get_component_by_class(unreal.LocalLightComponent).set_editor_property("volumetric_scattering_intensity", 0.15)
    if a.get_actor_label().startswith(("CirculoDoRitual", "Redemoinho", "Vitral_")):
        a.static_mesh_component.set_cast_shadow(False)
for nome in [n for n in MALHAS if n.startswith(("SM_Penhasco", "SM_Piso"))]:
    parado(nome[3:], MALHAS[nome], (0, 0, 0))
lua = achados["PC02_Lua"].get_component_by_class(unreal.DirectionalLightComponent)
por_campos(lua, intensity=planta.LUA, specular_scale=0.08, use_temperature=True, temperature=9000, atmosphere_sun_light=False, volumetric_scattering_intensity=0.4)
nevoa = achados["PC02_Nevoa"].get_component_by_class(unreal.ExponentialHeightFogComponent)
segunda = nevoa.get_editor_property("second_fog_data").copy()
por_campos(segunda, fog_density=0.03, fog_height_falloff=0.4, fog_height_offset=-700.0)
por_campos(nevoa, fog_density=0.008, second_fog_data=segunda, fog_inscattering_luminance=unreal.LinearColor(0.008, 0.012, 0.024, 1))
frente = ator(unreal.DirectionalLight, "Luz_Dos_Lutadores", (0, 0, 1600), (0, -32, -60)).get_component_by_class(unreal.DirectionalLightComponent)
frente.set_mobility(unreal.ComponentMobility.MOVABLE)
por_campos(frente, intensity=planta.LUZ_DOS_LUTADORES, use_temperature=True, temperature=6800, cast_shadows=False, atmosphere_sun_light=False,
           volumetric_scattering_intensity=0.0, indirect_lighting_intensity=0.0,
           lighting_channels=por_campos(unreal.LightingChannels(), channel0=False, channel1=True, channel2=False))
por_campos(ator(unreal.AmbientSound, "Som_Da_Tempestade", (5000, 0, 300)).get_editor_property("audio_component"),
           sound=carregar(SONS + "/S_Tempestade"), volume_multiplier=0.45, allow_spatialization=False)
tempestade = ator(unreal.PDSTempestade, "Tempestade", (5000, 0, 0), (0, -52, 118))
for campo, nome in (("ceu", "SM_CeuDeNuvens"), ("mar_de_nuvens", "SM_MarDeNuvens"), ("chuva", "SM_PanosDeChuva")):
    pano = tempestade.get_editor_property(campo)
    pano.set_editor_property("static_mesh", MALHAS[nome])
    # O giro do ator é o da luz do clarão: os panos ficam de pé.
    por_campos(pano, absolute_rotation=True, absolute_location=campo != "chuva")
    pano.set_editor_property("relative_rotation", unreal.Rotator(0, 0, 0))
    pano.set_editor_property("relative_location", unreal.Vector(5000, 0, planta.NUVENS) if campo == "mar_de_nuvens" else unreal.Vector(5000, 0, 0) if campo == "ceu" else unreal.Vector(0, 0, 0))
tempestade.set_editor_property("som_do_trovao", carregar(SONS + "/S_Trovao"))

# ── 3. A porta dos quatro selos (Nucleo/PDSSelos.h) ──────────────────────────────────────────────
x, y = planta.no_mapa(planta.PORTA)
base, rumo_ = planta.altura(planta.PORTA), planta.rumo(planta.PORTA)
porta = ator(unreal.PDSPortaDosSelos, "Porta_Dos_Selos", (x, y, base), (0, 0, rumo_))
porta.get_editor_property("folha").set_editor_property("static_mesh", MALHAS["SM_FolhaDaPorta"])
porta.get_editor_property("barreira").set_editor_property("relative_location", unreal.Vector(0, 0, 400))
selos = []
for n, (eixo, lado) in enumerate(planta.SELOS):
    x, y = planta.no_mapa(eixo, lado)
    s = ator(unreal.PDSSeloDaPorta, "Selo_%d" % n, (x, y, planta.altura(eixo) + 130), (0, 0, planta.rumo(eixo)))
    for campo, malha in (("pedra", "SM_SeloDaPorta"), ("aro", "SM_AroDoSelo"), ("desenho", "SM_Desenho_%d" % n)):
        c = s.get_editor_property(campo)
        c.set_editor_property("static_mesh", MALHAS[malha])
        c.set_editor_property("relative_location", unreal.Vector(0, 0, planta.ALTURA_DO_SELO - 130))
        c.set_editor_property("relative_rotation", unreal.Rotator(0, 0, planta.GIRO_DO_SELO))
    s.get_editor_property("luz").set_editor_property("specular_scale", 0.2)
    selos.append(s)
por_campos(porta, selos=selos, classe_do_raio=carregar(ARMADILHAS + "/BP_Armadilha_raio").generated_class(), efeito_da_quebra=carregar(EFEITOS + "/NS_Arm_Terra"),
           efeito_de_quem_sai=carregar(EFEITOS + "/NS_Arm_Terra"), som_da_quebra=carregar(SONS + "/S_Vidro"), som_do_erro=carregar(SONS + "/S_Ritual_Sobe"),
           som_de_abrir=carregar(SONS + "/S_Ronco_De_Pedra"))

# ── 4. As armadilhas ──────────────────────────────────────────────────────────
from planta_das_armadilhas import CAIXA         # noqa: E402
for n, (id_, eixo, lado, giro, desfase) in enumerate(planta.ARMADILHAS):
    x, y = planta.no_mapa(eixo, lado)
    ator(carregar("%s/BP_Armadilha_%s" % (ARMADILHAS, id_)).generated_class(), "Armadilha_%s_%d" % (id_, n),
         (x, y, planta.altura(eixo) + CAIXA[id_][2]), (0, 0, planta.rumo(eixo) + giro)).set_editor_property("desfase", desfase)
for n, (eixo, lado, meia) in enumerate(planta.BEIRADAS):
    x, y = planta.no_mapa(eixo, lado)
    a = ator(carregar(ARMADILHAS + "/BP_Armadilha_beirada").generated_class(), "Beirada_%d" % n, (x, y, planta.altura(eixo) + planta.NO_VAO), (0, 0, planta.rumo(eixo)))
    a.get_editor_property("area").set_editor_property("box_extent", unreal.Vector(CAIXA["beirada"][0], meia, CAIXA["beirada"][2]))
    # Volta para o meio do caminho, 1 m acima dele.
    a.set_editor_property("ponto_de_volta", unreal.Vector(0, 120 - lado, 105 - planta.NO_VAO))

# ── 5. O diretor, com o caminho em curva, e os trechos da câmera ──────────────────────────────────────
INIMIGOS = {id_: carregar(LUTADORES + "/" + bp) for id_, bp in (("sombra", "BP_Sombra"), ("almaPresa", "BP_AlmaPresa"), ("arqueiro", "BP_Arqueiro"), ("garra", "BP_Garra"),
                                                               ("guardaDaTorre", "BP_GuardaDaTorre"), ("bruto", "BP_Bruto"), ("feiticeiro", "BP_Feiticeiro"))}
bp_barreira, padrao = blueprint("BP_BarreiraDaPorta", TORRE, unreal.PDSBarreira)
por_campos(padrao, efeito_ao_subir=carregar(EFEITOS + "/NS_Arm_Terra"), som_ao_subir=carregar(SONS + "/S_Ronco_De_Pedra"))
padrao.get_editor_property("malha").set_editor_property("static_mesh", MALHAS["SM_FolhaDaPorta"])
guardar(bp_barreira)
diretor = ator(unreal.PDSDiretorDaFase, "Diretor", (0, 0, 0))
por_campos(diretor, fase=4, inclinacao_da_camera=planta.INCLINACAO, profundidade_da_arena=2.0 * planta.BEIRA - 160.0, tocar_cenas=True, mostrar_arena=False,
           classe_da_barreira=bp_barreira.generated_class(),
           inimigos={k: v.generated_class() for k, v in INIMIGOS.items()}, classe_do_cha=carregar(ITENS + "/BP_Cha").generated_class(),
           classe_do_pergaminho=carregar(ITENS + "/BP_Pergaminho").generated_class(), caminho_com_curva=True)
exec("caminho = diretor" + DO_99.split("caminho = diretor")[1].split("mundo.get_world_settings()")[0])
por_campos(mundo.get_world_settings(), default_game_mode=carregar(MAPAS + "/BP_ModoDeLuta").generated_class(), kill_z=float(planta.KILLZ))
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
    raise RuntimeError("não consegui salvar o L_Fase4_Torre")

unreal.log_warning("[PC-85] Torre do Feiticeiro montada: %d peças, %d luzes, %d armadilhas, %d pontos no caminho."
                   % (len(planta.PECAS), len(planta.LUZES), len(planta.ARMADILHAS) + len(planta.BEIRADAS), len(planta.CAMINHO)))

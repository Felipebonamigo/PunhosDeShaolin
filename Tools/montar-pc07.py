# PUNHOS DE SHAOLIN — monta a luta do Mestre Sombra do PC-07 (depois do montar-pc06.py).
# Antes, fora da Unreal, as peças e os sons nossos:
#   blender -b --factory-startup -P Tools/blender/modelar-pecas.py      →  Art/Pecas/*.fbx
#   python Tools/gerar-sons.py                                          →  Art/Sons/*.wav
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc07.py
# Pode rodar de novo: refaz tudo por cima; o mapa só é criado se não existir. Cria em Content/PunhosDeShaolin:
#   Lutadores/  as cores do pano (MI_*), SM_Capuz, SM_Mantelete, SM_Faixa, BP_MestreSombra e BP_Feiticeiro (ensaio);
#               o BP_Sombra ganha o capuz do clã
#   Efeitos/    M_Pano, M_Sombra_*, NS_FumacaDeSombra, NS_OndaDoGrito, NS_EstrelaRastro, NS_EstrelaImpacto, SM_Estrela e BP_Estrela
#   Animacoes/  AM_Mestre_Estrela, AM_Mestre_Rasteira, AM_Mestre_Grito, AM_Mestre_Cena e AM_Mestre_Fuga
#   Interface/  WBP_BarraDoChefe e BP_HudDaLuta
#   Mapas/      L_PatioMestre (o L_PatioSombras com duas Sombras e o Mestre) e BP_ModoDeLuta
# O corpo ainda é o Manny, provisório; o capuz, o mantelete, a faixa e a estrela são nossos.
import json
import os

import unreal

RAIZ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
PASTA = RAIZ + "Tools/"


def trecho(arquivo, de, ate):
    """Um pedaço de outro script de montagem: da linha seguinte à marca `de` até a marca `ate`."""
    texto = open(PASTA + arquivo, encoding="utf-8").read()
    if de:
        texto = texto.split(de)[1].split("\n", 1)[1]
    return texto.split(ate)[0]


# Poses, braços, pernas e montagens (PC-03, PC-04 e PC-06); materiais de partícula e Niagara (PC-04). Só as funções.
exec(trecho("montar-pc06.py", None, "# ── 1. O botão"))
me = unreal.MaterialEditingLibrary
MODELOS = "/Niagara/DefaultAssets/Templates/Emitters/"
exec(trecho("montar-pc04.py", "# ── 1. Materiais", "ADITIVO = dict("))
exec(trecho("montar-pc04.py", "# ── 2. Niagara", "# Em voo:"))

SONS = "/Game/PunhosDeShaolin/Sons"
INTERFACE = "/Game/PunhosDeShaolin/Interface"
MAPAS = "/Game/PunhosDeShaolin/Mapas"
CONTEUDO = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()) + "PunhosDeShaolin/"

# O que é refeito do zero: apagar o arquivo antes de a Unreal o carregar (o delete_asset dela derruba o commandlet).
for velho in ("Efeitos/NS_FumacaDeSombra", "Efeitos/NS_OndaDoGrito", "Efeitos/NS_EstrelaRastro", "Efeitos/NS_EstrelaImpacto",
              "Interface/WBP_BarraDoChefe"):
    if os.path.exists(CONTEUDO + velho + ".uasset"):
        os.remove(CONTEUDO + velho + ".uasset")


def por_campos(objeto, **campos):
    for campo, valor in campos.items():
        objeto.set_editor_property(campo, valor)
    return objeto


def blueprint(nome, pasta, pai):
    fabrica = unreal.BlueprintFactory()
    fabrica.set_editor_property("parent_class", pai)
    bp = criar(nome, pasta, unreal.Blueprint, fabrica)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    return bp, unreal.get_default_object(bp.generated_class())


def guardar(bp):
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    biblioteca.save_loaded_asset(bp)


# ── 1. Peças e sons de fora ───────────────────────────────────────────────────────────────────────────────
# O importador novo (Interchange) traz junto os materiais do Blender; o antigo obedece às opções.
unreal.SystemLibrary.execute_console_command(None, "Interchange.FeatureFlags.Import.FBX 0")


def importar(arquivo, pasta, nome, opcoes=None):
    if not os.path.exists(RAIZ + arquivo):
        raise RuntimeError("falta %s: rodar antes o script que o cria (cabeçalho deste arquivo)" % arquivo)
    tarefa = por_campos(unreal.AssetImportTask(), filename=RAIZ + arquivo, destination_path=pasta, destination_name=nome,
                        replace_existing=True, automated=True, save=True)
    if opcoes:
        tarefa.set_editor_property("options", opcoes)
    ferramentas.import_asset_tasks([tarefa])
    return carregar(pasta + "/" + nome)


def peca_de_fora(nome, pasta, maior_lado, de="Pecas"):
    """Importa a malha e confere o tamanho: o FBX do Blender costuma chegar cem vezes menor ou maior."""
    opcoes = por_campos(unreal.FbxImportUI(), import_mesh=True, import_as_skeletal=False, import_materials=False, import_textures=False,
                        automated_import_should_detect_type=False, mesh_type_to_import=unreal.FBXImportType.FBXIT_STATIC_MESH)
    por_campos(opcoes.get_editor_property("static_mesh_import_data"), combine_meshes=True, auto_generate_collision=False,
               generate_lightmap_u_vs=False, convert_scene=True, convert_scene_unit=True,
               normal_import_method=unreal.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS)
    malha = importar("Art/%s/%s.fbx" % (de, nome), pasta, nome, opcoes)
    caixa = malha.get_bounding_box()
    lado = max(caixa.max.x - caixa.min.x, caixa.max.y - caixa.min.y, caixa.max.z - caixa.min.z)
    if not 0.9 < lado / maior_lado < 1.1:
        raise RuntimeError("%s chegou com %.2f cm no maior lado; devia ter %.1f" % (nome, lado, maior_lado))
    return malha


sm_estrela = peca_de_fora("SM_Estrela", EFEITOS, 16.0)
sm_capuz = peca_de_fora("SM_Capuz", LUTADORES, 33.5)
sm_mantelete = peca_de_fora("SM_Mantelete", LUTADORES, 60.8)
sm_faixa = peca_de_fora("SM_Faixa", LUTADORES, 54.4)
s_fumaca, s_lancar, s_acerto, s_onda = (importar("Art/Sons/%s.wav" % n, SONS, n) for n in (
    "S_Fumaca", "S_Estrela_Lancar", "S_Estrela_Acerto", "S_Onda_Do_Grito"))

# ── 2. Panos e metal ──────────────────────────────────────────────────────────────────────────────────────


def de_pano(m):
    """Pano com um pelo claro no contorno (o que separa tecido de plástico) e a cor da borda para o vulto se ler à noite."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    P = unreal.MaterialExpressionVectorParameter
    cor = no(m, P, -700, -200, parameter_name="Cor", default_value=unreal.LinearColor(0.02, 0.02, 0.02, 1))
    borda = no(m, P, -700, 300, parameter_name="Borda", default_value=unreal.LinearColor(0, 0, 0, 1))
    aspero = no(m, unreal.MaterialExpressionScalarParameter, -700, 100, parameter_name="Aspereza", default_value=0.85)
    metal = no(m, unreal.MaterialExpressionScalarParameter, -700, 180, parameter_name="Metal", default_value=0.0)
    pelo = no(m, unreal.MaterialExpressionFresnel, -700, 0, exponent=3.0, base_reflect_fraction=0.0)
    fio = no(m, unreal.MaterialExpressionFresnel, -700, 450, exponent=5.0, base_reflect_fraction=0.0)
    base = conta(m, "return Cor * (1 + 2.2 * Pelo);", TRES, {"Cor": (cor, ""), "Pelo": (pelo, "")}, -200)
    luz = no(m, unreal.MaterialExpressionMultiply, -300, 350)
    me.connect_material_expressions(borda, "", luz, "A")
    me.connect_material_expressions(fio, "", luz, "B")
    for expr, saida in ((base, "BASE_COLOR"), (aspero, "ROUGHNESS"), (metal, "METALLIC"), (luz, "EMISSIVE_COLOR")):
        me.connect_material_property(expr, "", getattr(unreal.MaterialProperty, "MP_" + saida))


m_pano = material("M_Pano", de_pano)


def tinta(nome, cor, borda=(0.0, 0.0, 0.0), aspereza=0.85, metal=0.0, pasta=LUTADORES):
    mi = criar(nome, pasta, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    me.set_material_instance_parent(mi, m_pano)
    me.set_material_instance_vector_parameter_value(mi, "Cor", unreal.LinearColor(*cor, 1))
    me.set_material_instance_vector_parameter_value(mi, "Borda", unreal.LinearColor(*borda, 1))
    me.set_material_instance_scalar_parameter_value(mi, "Aspereza", aspereza)
    me.set_material_instance_scalar_parameter_value(mi, "Metal", metal)
    me.update_material_instance(mi)
    biblioteca.save_loaded_asset(mi)
    return mi


preto = tinta("MI_PanoDoMestre", (0.010, 0.009, 0.011), (0.30, 0.16, 0.03))      # preto com o contorno dourado, fraco
ouro = tinta("MI_FaixaDourada", (0.62, 0.34, 0.05), aspereza=0.42)
forro = tinta("MI_Forro", (0.002, 0.0015, 0.0025), aspereza=1.0)                 # o rosto some dentro do capuz
do_cla = tinta("MI_PanoDoCla", (0.016, 0.012, 0.022), (0.16, 0.03, 0.34), 0.78)  # o mesmo do M_Sombra
vinho = tinta("MI_FaixaDoCla", (0.10, 0.008, 0.012), aspereza=0.55)
aco = tinta("MI_Aco", (0.55, 0.57, 0.60), aspereza=0.24, metal=1.0)
osso_velho = tinta("MI_Feiticeiro", (0.05, 0.07, 0.045), (0.05, 0.42, 0.12), 0.7)

# ── 3. A fumaça, a onda do grito e a estrela ──────────────────────────────────────────────────────────────
# Nasce densa e se desfaz em fiapos: o corpo tem de sumir atrás dela no primeiro quadro (a do Sopro começa do zero).
# O ruído torcido por outro ruído dá os rolos; a mesma conta diz quanta fumaça há, para onde ela olha e onde clareia.
ROLOS = RUIDO + """
float2 p = UV * 2 - 1;
float2 q = UV * 2.4 + float2(Sorte * 37, Sorte * 91);
float2 torto = float2(s.f(q * 1.3 + Tempo * 0.5), s.f(q * 1.3 + 31 - Tempo * 0.4)) - 0.5;
float2 onde = q + torto * 2.2;
float fio = s.f(onde * 1.4);
"""
NUVEM = ROLOS + "return smoothstep(0.16 + Idade * 0.62, 0.60 + Idade * 0.75, m * 1.35 + (fio - 0.5) * (1.1 + Idade * 0.9)) * pow(1 - Idade, 0.7) * Forca;"
VOLUME = ROLOS + """
float e = 0.05;
float2 sobe = float2(s.f((onde + float2(e, 0)) * 1.4) - fio, s.f((onde + float2(0, e)) * 1.4) - fio) / e;
return normalize(float3(p * 0.9 - sobe * 0.55, 0.55));
"""
BRILHO = ROLOS + "return float3(0.022, 0.008, 0.042) * pow(saturate(fio * 1.25), 3) * (0.35 + 2.2 * pow(1 - Idade, 4));"
FAISCA = "float m = saturate(1 - length(UV * 2 - 1)); return %s * m * m * 26 * (1 - Idade * Idade) * Forca;"


def de_nuvem(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
    # O fogo do pátio ilumina os rolos; o roxo próprio, só nas cristas, é para ela não virar um buraco preto na noite.
    dela = da_particula(m)
    cor = conta(m, ROLOS + "return lerp(float3(0.018, 0.014, 0.024), float3(0.15, 0.12, 0.18), smoothstep(0.3, 0.75, fio));", TRES, dela, -500)
    for expr, saida in ((cor, "BASE_COLOR"), (conta(m, BRILHO, TRES, dela, -300), "EMISSIVE_COLOR"), (conta(m, VOLUME, TRES, dela, -150), "NORMAL"),
                        (no(m, unreal.MaterialExpressionConstant, -300, -60, r=1.0), "ROUGHNESS"), (no(m, unreal.MaterialExpressionConstant, -300, -30, r=0.0), "SPECULAR")):
        me.connect_material_property(expr, "", getattr(unreal.MaterialProperty, "MP_" + saida))
    me.connect_material_property(perto_some(m, conta(m, NUVEM, UM, da_particula(m), 0), 45.0, 0), "", unreal.MaterialProperty.MP_OPACITY)


ADITIVO = dict(blend_mode=unreal.BlendMode.BLEND_ADDITIVE, shading_model=unreal.MaterialShadingModel.MSM_UNLIT)
m_nuvem = material("M_Sombra_Nuvem", de_nuvem, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT,
                   translucency_lighting_mode=unreal.TranslucencyLightingMode.TLM_SURFACE)
m_roxa = material("M_Sombra_Faisca", de_luz(FAISCA % "float3(0.5, 0.12, 1)", 3.0), **ADITIVO)
m_clara = material("M_Estrela_Faisca", de_luz(FAISCA % "float3(1, 0.72, 0.4)", 2.0), **ADITIVO)
m_fio = material("M_Estrela_Fio", de_luz("float m = saturate(1 - length(UV * 2 - 1)); return float3(0.55, 0.7, 1) * m * m * 1.6 * (1 - Idade) * Forca;", 2.0),
                 **ADITIVO)
RAJADA = "SpawnBurst_Instantaneous"

s = sistema("NS_FumacaDeSombra")
Emissor(s, "Miolo", "OmnidirectionalBurst", m_nuvem).por(RAJADA, Spawn_Count=16).corpo(
    (0.30, 0.60), (110.0, 170.0), 42.0, (20.0, 140.0), peso=60.0, freio=3.0, cresce=(1.0, 1.5))
Emissor(s, "Volta", "OmnidirectionalBurst", m_nuvem).por(RAJADA, Spawn_Count=34).corpo(
    (0.5, 1.5), (45.0, 120.0), 55.0, (140.0, 560.0), peso=90.0, freio=3.6, cresce=(0.8, 2.4), forca=0.85)
Emissor(s, "Faiscas", "OmnidirectionalBurst", m_roxa).por(RAJADA, Spawn_Count=34).corpo(
    (0.35, 0.95), (2.0, 5.0), 40.0, (120.0, 460.0), peso=140.0, freio=2.2)
ns_fumaca = fechar(s)

s = sistema("NS_OndaDoGrito")
Emissor(s, "Poeira", "OmnidirectionalBurst", m_nuvem).por(RAJADA, Spawn_Count=44).corpo(
    (0.35, 0.8), (50.0, 100.0), 30.0, (700.0, 1300.0), freio=4.2, cresce=(0.6, 2.4), forca=0.45)
Emissor(s, "Faiscas", "OmnidirectionalBurst", m_roxa).por(RAJADA, Spawn_Count=60).corpo(
    (0.3, 0.8), (2.5, 6.0), 20.0, (500.0, 1500.0), peso=-200.0, freio=2.6, forca=1.3)
ns_onda = fechar(s)

s = sistema("NS_EstrelaRastro")
Emissor(s, "Fio", "Fountain", m_fio).por("SpawnRate", SpawnRate=260.0).corpo((0.07, 0.14), (9.0, 14.0), 2.0, (0.0, 6.0), cresce=(1.0, 0.2))
ns_rastro = fechar(s)

s = sistema("NS_EstrelaImpacto")
Emissor(s, "Faiscas", "OmnidirectionalBurst", m_clara).por(RAJADA, Spawn_Count=22).corpo(
    (0.12, 0.38), (1.6, 3.4), 3.0, (180.0, 620.0), peso=-700.0, freio=1.6)
Emissor(s, "Clarao", "OmnidirectionalBurst", m_clara).por(RAJADA, Spawn_Count=1).corpo((0.06, 0.07), (46.0, 54.0), 0.5, (0.0, 1.0), forca=0.35)
ns_tinido = fechar(s)

bp_estrela, padrao = blueprint("BP_Estrela", EFEITOS, unreal.PDSProjetil)
# De pé, quase de frente para a câmera: deitada, a estrela de lado seria um risco. 26 cm, para se ler de longe.
por_campos(padrao.get_editor_property("malha"), static_mesh=sm_estrela, override_materials=[aco],
           relative_rotation=unreal.Rotator(68, 0, 0), relative_scale3d=unreal.Vector(1.6, 1.6, 1.6))
padrao.get_editor_property("efeito").set_editor_property("asset", ns_rastro)
por_campos(padrao, giro_da_malha=unreal.Rotator(0, 0, 1680), intensidade_da_luz=0.0, efeito_de_impacto=ns_tinido,
           som_de_disparo=s_lancar, som_de_impacto=s_acerto)
guardar(bp_estrela)

# ── 4. Os gestos do Mestre (o rosto olha para +Y; a esquerda é +X) ────────────────────────────────────────
base = pose_de("/Rifle/MF_Rifle_Idle_ADS", 0.0)
em_pe = {**base, **pose_de("/Unarmed/MM_Idle", 0.0)}      # os ossos corretivos do braço vêm da guarda

# A estrela sai aos 0,30 s (o Preparo da tabela): o braço direito recolhe atravessado no peito e estala para a frente.
arma = bracos(tronco(base, 38.0, 8.0), ((0.35, 0.7, -0.6), (0.55, 0.75, -0.1)), ((-0.3, 0.9, 0.2), (0.85, -0.1, 0.45)),
              ((-0.3, 0.9, 0.2), (0.8, -0.3, 0.5)))
solta = bracos(tronco(base, -26.0, 16.0), ((0.6, -0.35, -0.7), (-0.1, 0.98, 0.05)), ((0.2, -0.5, -0.8), (-0.05, 0.99, 0.0)),
               ((0.1, -0.3, -0.9), (0.05, 0.95, -0.25)))
estrela = animar("Mestre_Estrela", [(0.0, base), (0.14, arma), (0.24, arma), (0.30, solta), (0.48, solta), (0.80, em_pe)], 0.05, 0.12, False)


def rasteiro(giro_do_tronco, coxa, canela):
    """Agachado na perna esquerda, com a direita esticada rente ao chão."""
    p = tombar(tronco(base, giro_do_tronco, 26.0), 0.0, 46.0)
    p = perna(p, "l", (0.35, 0.93, -0.05), (-0.1, -0.55, -0.83), (0.2, 0.97, -0.15))
    p = perna(p, "r", coxa, canela, (canela[0] * 0.3, 0.6, 0.75))
    return bracos(p, ((0.55, 0.1, -0.83), (-0.75, 0.3, -0.6)), ((0.2, 0.5, -0.84), (-0.5, 0.75, 0.4)), ((0.0, 0.7, -0.7), (-0.3, 0.8, 0.5)))


# Acerta de 0,12 a 0,24 s, dos dois lados: a perna varre meia volta nesse tempo.
varre = [rasteiro(-30.0 + 75.0 * t, (-math.cos(math.pi * t), math.sin(math.pi * t) + 0.02, -0.42),
                  (-math.cos(math.pi * t), math.sin(math.pi * t) + 0.02, -0.14)) for t in (0.0, 0.33, 0.66, 1.0)]
rasteira = animar("Mestre_Rasteira", [(0.0, em_pe), (0.09, varre[0]), (0.14, varre[1]), (0.19, varre[2]), (0.25, varre[3]),
                                      (0.42, varre[3]), (0.75, em_pe)], 0.04, 0.12, False)

# O grito empurra no primeiro quadro: o peito já abre de saída, e o corpo treme enquanto a voz sai.
grita = perna(perna(bracos(tronco(tombar(em_pe, 6.0, 80.0), 0.0, -26.0), (0.88, -0.18, -0.42), (0.75, 0.35, -0.55), (0.6, 0.6, -0.5)),
                    "l", (0.42, 0.35, -0.84), (0.1, -0.38, -0.92), (0.35, 0.9, -0.2)), "r", (-0.42, 0.35, -0.84), (-0.1, -0.38, -0.92), (-0.35, 0.9, -0.2))
grita = torcer(grita, "neck_01", (0, 0, 1), -22.0)
treme = [torcer(torcer(grita, "spine_03", (0, 0, 1), 3.0 * d), "head", (0, 1, 0), 4.0 * d) for d in (1, -1)]
grito = animar("Mestre_Grito", [(0.0, tronco(em_pe, 0.0, 12.0)), (0.07, grita)] + [(0.12 + 0.05 * i, treme[i % 2]) for i in range(10)]
               + [(0.85, em_pe)], 0.03, 0.15, False)


def ajoelhado(curva, peito=0.0):
    """O joelho direito no chão, a mão esquerda apoiada no joelho da frente e a direita na costela."""
    p = tombar(tronco(em_pe, 10.0, curva), 0.0, 47.0 + peito)
    p = perna(p, "l", (0.22, 0.96, 0.08), (0.02, -0.08, -0.99), (0.15, 0.96, -0.2))
    p = perna(p, "r", (-0.12, 0.05, -0.99), (-0.03, -0.98, 0.02), (0.0, -0.75, -0.65))
    p = bracos(p, ((0.30, 0.62, -0.72), (-0.42, 0.05, -0.9)), ((-0.05, 0.86, -0.5), (0.72, 0.62, 0.3)), ((0.0, 0.8, -0.6), (0.85, 0.5, 0.1)))
    return torcer(p, "neck_01", (0, 0, 1), 12.0)


# A cena final (2,6 s): ofegante; a cada golpe da cena (0,8, 1,4 e 2,0 s) o corpo sacode.
folego = [ajoelhado(34.0 + 7.0 * math.sin(2 * math.pi * 1.2 * t), 1.0 * math.sin(2 * math.pi * 1.2 * t)) for t in (0.0, 0.2, 0.4, 0.6)]
tranco = torcer(ajoelhado(10.0, 2.0), "neck_01", (0, 0, 1), -26.0)
cena = [(0.0, tronco(em_pe, 0.0, 20.0)), (0.28, folego[0]), (0.48, folego[1]), (0.72, folego[2])]
for batida in (0.8, 1.4, 2.0):
    cena += [(batida + 0.05, tranco), (batida + 0.28, folego[1]), (batida + 0.48, folego[3])]
cena_final = animar("Mestre_Cena", cena + [(2.6, folego[0])], 0.1, 0.1, True)

# A fuga (1,5 s): levanta, mostra a bomba no alto e a joga no chão; a fumaça vem no fim.
alto = bracos(tronco(em_pe, -16.0, -6.0), ((0.4, 0.3, -0.86), (-0.35, 0.25, 0.9)), ((0.1, 0.7, -0.7), (0.12, 0.2, 0.97)), ((0.0, 0.7, -0.7), (0.1, 0.1, 0.99)))
joga = bracos(tronco(tombar(em_pe, 0.0, 84.0), 24.0, 38.0), ((0.5, -0.4, -0.76), (-0.05, 0.72, -0.69)), ((0.2, -0.3, -0.93), (0.05, 0.45, -0.89)),
              ((0.1, 0.0, -0.99), (0.0, 0.3, -0.95)))
fuga = animar("Mestre_Fuga", [(0.0, folego[0]), (0.45, tronco(em_pe, 0.0, 16.0)), (0.85, alto), (1.18, alto), (1.30, joga), (1.6, joga)], 0.12, 0.1, True)


def ao_tocar(montagem_, segundo, **oque):
    """Som e efeito na hora certa da montagem. As faixas são refeitas a cada vez que o script roda."""
    for faixa_ in list(leitura.get_animation_notify_track_names(montagem_)):
        leitura.remove_animation_notify_track(montagem_, faixa_)
    leitura.add_animation_notify_track(montagem_, "Efeitos")
    if "som" in oque:
        aviso = leitura.add_animation_notify_event(montagem_, "Efeitos", segundo, unreal.AnimNotify_PlaySound)
        aviso.set_editor_property("sound", oque["som"])
    if "efeito" in oque:
        aviso = leitura.add_animation_notify_event(montagem_, "Efeitos", segundo, unreal.AnimNotify_PlayNiagaraEffect)
        por_campos(aviso, template=oque["efeito"], attached=False, location_offset=unreal.Vector(0, 0, 60))
    biblioteca.save_loaded_asset(montagem_)


ao_tocar(grito, 0.02, som=s_onda, efeito=ns_onda)

# ── 5. Vestir o Manny ─────────────────────────────────────────────────────────────────────────────────────
F = unreal.SubobjectDataBlueprintFunctionLibrary
subobjetos = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
referencia = unreal.AnimPoseExtensions.get_reference_pose(carregar(MANNY + "/Unarmed/MM_Idle").get_editor_property("skeleton"))


def osso_no_corpo(osso):
    t = unreal.AnimPoseExtensions.get_bone_pose(referencia, osso, unreal.AnimPoseSpaces.WORLD)
    p, r = t.translation, t.rotation
    return (p.x, p.y, p.z), (r.x, r.y, r.z, r.w)


def vestir(bp, nome, malha, osso, onde, materiais, desvio=(0.0, 0.0, 0.0), escala=(1.0, 1.0, 1.0)):
    """Prende a peça em `osso`, com o zero dela em cima do osso `onde` (mais o desvio, em cm do corpo) e o rosto para a frente.
    Devolve a peça."""
    corpo = peca = None
    for alca in subobjetos.k2_gather_subobject_data_for_blueprint(bp):
        dados = F.get_data(alca)
        objeto = F.get_associated_object(dados)
        if str(F.get_variable_name(dados)) == nome:
            peca = objeto
        elif isinstance(objeto, unreal.SkeletalMeshComponent):
            corpo = alca
    if not peca:
        alca, erro = subobjetos.add_new_subobject(unreal.AddNewSubobjectParams(
            parent_handle=corpo, new_class=unreal.PDSPecaPresa.static_class(), blueprint_context=bp))
        if not erro.is_empty():
            raise RuntimeError("não prendi %s: %s" % (nome, erro))
        subobjetos.rename_subobject(alca, unreal.Text(nome))
        peca = F.get_associated_object(F.get_data(alca))
    (p, r), (q, _) = osso_no_corpo(osso), osso_no_corpo(onde)
    inverso = (-r[0], -r[1], -r[2], r[3])
    lugar = girar(inverso, tuple(b + d - a for a, b, d in zip(p, q, desvio)))
    por_campos(peca, osso=osso, static_mesh=malha, override_materials=materiais, relative_location=unreal.Vector(*lugar),
               relative_rotation=unreal.Quat(*inverso).rotator(), relative_scale3d=unreal.Vector(*escala))
    return peca


def vestir_o_cla(bp, pano, faixa_):
    vestir(bp, "Capuz", sm_capuz, "head", "head", [pano, forro])
    vestir(bp, "Mantelete", sm_mantelete, "spine_05", "neck_01", [pano, forro])
    vestir(bp, "Faixa", sm_faixa, "spine_01", "spine_01", [faixa_])


def corpo_de_manny(padrao, pano, escala):
    """O Manny com a cápsula e a malha no tamanho da tabela (coluna Escala)."""
    por_campos(padrao.get_editor_property("capsule_component"), capsule_half_height=90.0 * escala, capsule_radius=35.0 * escala)
    por_campos(padrao.get_editor_property("mesh"), skeletal_mesh_asset=carregar("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple"),
               anim_class=carregar(MANNY + "/Unarmed/ABP_Unarmed").generated_class(), relative_location=unreal.Vector(0, 0, -90.0 * escala),
               relative_rotation=unreal.Rotator(0, 0, -90), relative_scale3d=unreal.Vector(escala, escala, escala), override_materials=[pano, pano])


def combate_de(padrao, da_sombra, montagens, instantes, projeteis):
    por_campos(padrao.get_editor_property("combate"), montagens=montagens, instante_do_acerto=instantes, projeteis=projeteis, osso_do_projetil="hand_r",
               **{c: da_sombra.get_editor_property(c) for c in ("montagem_atingido", "montagem_bloqueio", "montagem_finalizado", "poses")})


bp_sombra = carregar(LUTADORES + "/BP_Sombra")
da_sombra = unreal.get_default_object(bp_sombra.generated_class()).get_editor_property("combate")
vestir_o_cla(bp_sombra, do_cla, vinho)
guardar(bp_sombra)

soco = {n: carregar(ANIMS + "/AM_Long_" + n[0].upper() + n[1:]) for n in ("soco1", "soco2", "soco3", "chute")}
instantes = {"soco1": 0.40, "soco2": 0.45, "soco3": 0.48, "chute": 0.62}
bp_mestre, padrao = blueprint("BP_MestreSombra", LUTADORES, unreal.PDSInimigo)
corpo_de_manny(padrao, preto, 1.12)
combate_de(padrao, da_sombra, dict(soco, shuriken=estrela, rasteira=rasteira), instantes, {"shuriken": bp_estrela.generated_class()})
E = unreal.PDSEtapaDoChefe
por_campos(padrao, id_do_lutador="mestreSombra", efeito_de_sumir=ns_fumaca, som_de_sumir=s_fumaca, montagem_da_cena_final=cena_final,
           montagens_das_etapas={E.GRITANDO: grito, E.FUGINDO: fuga})
unreal.BlueprintEditorLibrary.compile_blueprint(bp_mestre)
vestir_o_cla(bp_mestre, preto, ouro)
guardar(bp_mestre)

# O Feiticeiro só para ensaiar o poder dele (chamar as Sombras e sumir): sem arte, com os golpes emprestados.
bp_feiticeiro, padrao = blueprint("BP_Feiticeiro", LUTADORES, unreal.PDSInimigo)
corpo_de_manny(padrao, osso_velho, 1.18)
fogo = carregar(EFEITOS + "/BP_SoproDoDragao").generated_class()
sopro = carregar(ANIMS + "/AM_Long_Sopro")
combate_de(padrao, da_sombra, {"soco1": soco["soco1"], "chama": sopro, "caveira": sopro, "raio": sopro}, {"soco1": 0.40},
           {"caveira": fogo, "raio": fogo})
por_campos(padrao, id_do_lutador="feiticeiro", classe_dos_invocados=bp_sombra.generated_class(), efeito_de_sumir=ns_fumaca, som_de_sumir=s_fumaca,
           montagens_das_etapas={E.GRITANDO: grito})
guardar(bp_feiticeiro)

# ── 6. A barra do chefe ───────────────────────────────────────────────────────────────────────────────────
MARFIM, OURO = (0.88, 0.80, 0.64), (0.62, 0.40, 0.12)
INICIO, MEIO, FIM, ENCHE = (getattr(unreal.HorizontalAlignment, "H_ALIGN_" + n) for n in ("LEFT", "CENTER", "RIGHT", "FILL"))
TOPO, NO_MEIO, _, ALTO = (getattr(unreal.VerticalAlignment, "V_ALIGN_" + n) for n in ("TOP", "CENTER", "BOTTOM", "FILL"))


def pedir_umg(funcao, **dados):
    r = unreal.ToolsetRegistry.execute_tool("UMGToolSet.UMGToolSet", funcao, json.dumps(dados))
    erro = str(r.get_editor_property("error"))
    if erro:
        raise RuntimeError("%s(%s): %s" % (funcao, json.dumps(dados)[:300], erro[:900]))
    valor = r.get_editor_property("value")
    return json.loads(valor).get("returnValue") if valor else None


class Tela:
    """Monta um WBP peça por peça. `nova` devolve a peça e o encaixe dela, já como objetos da Unreal."""
    def __init__(self, nome, pai):
        self.caminho = "%s/%s.%s" % (INTERFACE, nome, nome)
        pedir_umg("CreateWidgetBlueprint", folderPath=INTERFACE, assetName=nome, parentClass={"refPath": pai.static_class().get_path_name()})
        self.bp = carregar(INTERFACE + "/" + nome)

    @classmethod
    def abrir(cls, nome):
        """Uma tela que já existe, para acrescentar peça sem refazer."""
        tela = cls.__new__(cls)
        tela.caminho, tela.bp = "%s/%s.%s" % (INTERFACE, nome, nome), carregar(INTERFACE + "/" + nome)
        return tela

    def lista(self):
        """As peças da tela. A engine lista também a que o C++ pede e a tela ainda não tem: no lugar do que não há, o texto "None"."""
        return [w for w in (pedir_umg("GetWidgets", widgetBlueprint={"refPath": self.caminho}) or {}).get("widgets", []) if isinstance(w["widget"], dict)]

    def pecas(self):
        return {w["widgetName"]: unreal.find_object(None, w["widget"]["refPath"]) for w in self.lista()}

    def raiz(self):
        """A peça de cima: a que a tela já tem ou uma nova."""
        de_cima = [w for w in self.lista() if not isinstance(w.get("parent"), dict)]
        return unreal.find_object(None, de_cima[0]["widget"]["refPath"]) if de_cima else self.nova(unreal.CanvasPanel, "Raiz")[0]

    def nova(self, classe, nome, dentro=None):
        dados = dict(widgetBlueprint={"refPath": self.caminho}, widgetClass={"refPath": (classe if isinstance(classe, unreal.Class) else classe.static_class()).get_path_name()},
                     widgetDisplayName=nome, childIndex=-1)
        if dentro:
            dados["parentWidget"] = {"refPath": dentro.get_path_name()}
        r = pedir_umg("AddWidget", **dados)
        peca = unreal.find_object(None, r["widget"]["refPath"])
        if not peca:
            raise RuntimeError("criei %s e não achei: %s" % (nome, r))
        pedir_umg("ToggleWidgetAsVariable", widgetBlueprint={"refPath": self.caminho}, widget={"refPath": peca.get_path_name()}, bIsVariable=True)
        return peca, peca.get_editor_property("slot")


def cor(c, alfa=1.0):
    return por_campos(unreal.SlateColor(), specified_color=unreal.LinearColor(c[0], c[1], c[2], alfa))


def pincel(c, alfa=1.0, vazio=False):
    return por_campos(unreal.SlateBrush(), tint_color=cor(c, alfa),
                      draw_as=unreal.SlateBrushDrawType.NO_DRAW_TYPE if vazio else unreal.SlateBrushDrawType.IMAGE)


def letreiro(texto, tamanho, espaco, c, sombra):
    fonte = texto.get_editor_property("font")
    # O contorno segura a letra sobre o reflexo do fogo no chão molhado; só a sombra não bastou.
    contorno = por_campos(unreal.FontOutlineSettings(), outline_size=2 if tamanho < 40 else 3, outline_color=unreal.LinearColor(0.01, 0.008, 0.006, 0.8))
    por_campos(fonte, size=tamanho, letter_spacing=espaco, typeface_font_name="Bold", outline_settings=contorno)
    por_campos(texto, font=fonte, color_and_opacity=cor(c), shadow_offset=unreal.Vector2D(0, sombra),
               shadow_color_and_opacity=unreal.LinearColor(0, 0, 0, 0.85), justification=unreal.TextJustify.CENTER)


def barra_de(peca, enche):
    por_campos(peca, widget_style=por_campos(unreal.ProgressBarStyle(), background_image=pincel((0, 0, 0), 0.0, True), fill_image=pincel((1, 1, 1)),
                                             marquee_image=pincel((0, 0, 0), 0.0, True)),
               fill_color_and_opacity=unreal.LinearColor(*enche, 1), percent=1.0)


tela = Tela("WBP_BarraDoChefe", unreal.PDSBarraDoChefe)
raiz = tela.raiz()
if not isinstance(raiz, unreal.CanvasPanel):
    raise RuntimeError("a raiz do WBP_BarraDoChefe nasceu %s, não CanvasPanel" % raiz)

faixa_da_tela, lugar = tela.nova(unreal.VerticalBox, "Faixa", raiz)
lugar.set_anchors(unreal.Anchors(unreal.Vector2D(0.5, 1.0), unreal.Vector2D(0.5, 1.0)))
lugar.set_alignment(unreal.Vector2D(0.5, 1.0))
lugar.set_position(unreal.Vector2D(0, -56))
lugar.set_auto_size(True)
nome_, lugar = tela.nova(unreal.TextBlock, "Nome", faixa_da_tela)
lugar.set_horizontal_alignment(MEIO)
lugar.set_padding(unreal.Margin(0, 0, 0, 8))
letreiro(nome_, 22, 260, MARFIM, 2)
medida, lugar = tela.nova(unreal.SizeBox, "Medida", faixa_da_tela)
medida.set_width_override(980)
medida.set_height_override(22)
# De fora para dentro: o fio dourado, o fundo quase preto, o que se perdeu (âmbar) e a vida (vermelho escuro).
fio_, _ = tela.nova(unreal.Border, "Fio", medida)
por_campos(fio_, background=pincel((1, 1, 1)), brush_color=unreal.LinearColor(*OURO, 0.9), padding=unreal.Margin(1.5, 1.5, 1.5, 1.5))
fundo_, _ = tela.nova(unreal.Border, "Fundo", fio_)
por_campos(fundo_, background=pincel((1, 1, 1)), brush_color=unreal.LinearColor(0.006, 0.005, 0.007, 0.94), padding=unreal.Margin(3, 3, 3, 3))
pilha, _ = tela.nova(unreal.Overlay, "Pilha", fundo_)
for nome_da_barra, enche in (("Perdida", (0.85, 0.46, 0.10)), ("Vida", (0.42, 0.012, 0.016))):
    peca, lugar = tela.nova(unreal.ProgressBar, nome_da_barra, pilha)
    lugar.set_horizontal_alignment(ENCHE)
    lugar.set_vertical_alignment(ALTO)
    barra_de(peca, enche)
grande, lugar = tela.nova(unreal.TextBlock, "NomeGrande", raiz)
lugar.set_anchors(unreal.Anchors(unreal.Vector2D(0.5, 0.36), unreal.Vector2D(0.5, 0.36)))
lugar.set_alignment(unreal.Vector2D(0.5, 0.5))
lugar.set_auto_size(True)
letreiro(grande, 78, 420, MARFIM, 4)
guardar(tela.bp)

bp_hud, padrao = blueprint("BP_HudDaLuta", INTERFACE, unreal.PDSHudDaLuta)
padrao.set_editor_property("telas", [tela.bp.generated_class()])
guardar(bp_hud)
bp_modo, padrao = blueprint("BP_ModoDeLuta", MAPAS, unreal.PDSModoDeLuta)
por_campos(padrao, monges={"long": carregar(LUTADORES + "/BP_Long").generated_class()}, hud_class=bp_hud.generated_class())
guardar(bp_modo)

# ── 7. O pátio com o Mestre ───────────────────────────────────────────────────────────────────────────────
if not biblioteca.does_asset_exist(MAPAS + "/L_PatioMestre"):
    mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioSombras")
    atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    # O Long sai do mapa: quem o põe na luta é o modo de jogo, no ponto de partida do jogador 1.
    for a in atores.get_all_level_actors():
        if isinstance(a, (unreal.PDSLutador, unreal.PDSInimigo)):
            atores.destroy_actor(a)
    partida = atores.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(-450, -220, 95), unreal.Rotator(0, 0, 0))
    partida.set_editor_property("player_start_tag", "1")
    for nome, classe, x, y in (("Sombra_1", bp_sombra, 420, -90), ("Sombra_2", bp_sombra, 520, -430), ("Mestre", bp_mestre, 860, -250)):
        a = atores.spawn_actor_from_class(classe.generated_class(), unreal.Vector(x, y, 95 if classe is bp_sombra else 106), unreal.Rotator(0, 0, 180))
        a.set_actor_label(nome)
    mundo.get_world_settings().set_editor_property("default_game_mode", bp_modo.generated_class())
    if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_PatioMestre"):
        raise RuntimeError("não consegui salvar o L_PatioMestre")
# O fogo do braseiro do PC-02 é um cartão pintado que nasceu sólido: parava a estrela no ar e segurava quem lutava perto.
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioMestre")
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
no_mapa = {a.get_actor_label(): a for a in atores.get_all_level_actors()}
labaredas = [a for nome, a in no_mapa.items() if nome.startswith("PC02_Labareda")]
for a in labaredas:
    a.modify()
    a.static_mesh_component.set_collision_profile_name("NoCollision")
# Encostado no muro do lado (x = 1200), quem joga vê meia tela de parede escura: a luta para 4 m antes. Só segura os corpos, a
# estrela passa.
for nome, x in (("Limite_Esquerda", -800), ("Limite_Direita", 800)):
    a = no_mapa.get(nome) or atores.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(x, -230, 250))
    a.set_actor_label(nome)
    a.set_actor_scale3d(unreal.Vector(0.5, 9.0, 5.0))
    a.set_actor_hidden_in_game(True)
    muro = a.static_mesh_component
    muro.set_static_mesh(carregar("/Engine/BasicShapes/Cube"))
    muro.set_collision_profile_name("InvisibleWall")
    muro.set_collision_response_to_all_channels(unreal.CollisionResponseType.ECR_IGNORE)
    muro.set_collision_response_to_channel(unreal.CollisionChannel.ECC_PAWN, unreal.CollisionResponseType.ECR_BLOCK)
if not labaredas or not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_PatioMestre"):
    raise RuntimeError("não tirei a colisão do fogo do L_PatioMestre")

unreal.log_warning("[PC-07] Mestre Sombra montado.")

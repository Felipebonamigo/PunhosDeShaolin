# PUNHOS DE SHAOLIN — monta as 13 armadilhas do cenário (depois do montar-pc12.py).
# Antes, fora da Unreal:
#   blender -b --factory-startup -P Tools/blender/armadilhas.py    →  Art/Pecas/SM_Estacas, _Espetos, _Tronco, _Corrente, _Raizes, _Vitral, _VitralVazio
#   python Tools/gerar-sons.py                                     →  Art/Sons/*.wav
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc16.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Armadilhas/ as peças, as cores delas e um BP_Armadilha_<id> por linha da Data/Armadilhas.csv
#   Efeitos/    M_Arm_* e NS_Arm_*
#   Interface/  a WBP_Luta ganha os quatro textos de estilo ("+500 ESTILO")
#   Mapas/      L_Armadilhas: a galeria, com as 13 em fila (PLANTA, abaixo), na noite do Pátio; e o braseiro, o sino e a escadaria no L_Fase1_Patio
# A galeria é um mapa à parte porque o abismo e a beirada pedem um vão no chão, e o L_Treino é um piso só, na luz de fábrica.
import csv
import json

import unreal

DO_09 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc09.py", encoding="utf-8").read()
exec(DO_09.split("import unreal\n", 1)[1].split("TEMPLO, PATIO =")[0])       # as funções do montar-pc08.py e de quem ele herda
DO_12, DO_07, DO_13, DO_82 = (open(RAIZ + "Tools/montar-pc%s.py" % n, encoding="utf-8").read() for n in ("12", "07", "13", "82"))
TEMPLO, PATIO, ARMADILHAS = ("/Game/PunhosDeShaolin/" + p for p in ("Templo", "Patio", "Armadilhas"))
for velho in ("Brasas", "Espalha", "OndaDoSino", "Lascas", "Ferro", "Terra", "Nevoa", "Marca", "Chamado", "Treme", "RaioCai", "Queima", "Cacos"):
    if os.path.exists(CONTEUDO + "Efeitos/NS_Arm_%s.uasset" % velho):       # antes de a Unreal carregar: o delete_asset derruba o commandlet
        os.remove(CONTEUDO + "Efeitos/NS_Arm_%s.uasset" % velho)
import planta_das_armadilhas as planta        # noqa: E402 — a do Pátio, que o montar-pc08.py chama de planta, aqui é `patio`
import planta_do_patio as patio               # noqa: E402
LINHAS = {l["Name"]: l for l in csv.DictReader(open(RAIZ + "Data/Armadilhas.csv", encoding="utf-8"))}

# ── 1. Os sons ───────────────────────────────────────────────────────────────────────────────────────────
SOM = {n: importar("Art/Sons/%s.wav" % n, SONS, n) for n in ("S_Sino", "S_Estacas", "S_Raizes", "S_Espetos", "S_Trovao", "S_Tronco_Vem", "S_Tronco_Rola", "S_Corrente", "S_Vidro",
                                                             "S_Ritual_Sobe", "S_Ritual_Queima", "S_Brasa_Espalha", "S_Escada", "S_Vao")}
for onda in SOM.values():       # o volume das opções vale para eles também
    onda.set_editor_property("sound_class_object", carregar(SONS + "/SC_Efeitos"))
    biblioteca.save_loaded_asset(onda)

# ── 2. Os materiais ──────────────────────────────────────────────────────────────────────────────────────
exec(trecho("montar-pc09.py", "# ── 7. O vento e a poeira do bastão", "m_rastro = material("))      # RAJADA, ADITIVO e o ruído
exec("class Fita" + DO_09.split("class Fita")[1].split("# Presa na mão")[0])
exec("class Luz" + DO_12.split("class Luz")[1].split("# A brasa por dentro")[0])                # e APAGA, a curva do clarão que morre
exec("def em_outra_cor(" + DO_82.split("def em_outra_cor(")[1].split("\n\n\n")[0])
exec("def do_lugar(" + DO_13.split("def do_lugar(")[1].split("\n\n\n")[0])
m_chama, m_brasa, m_calor, m_poeira, m_brilho, m_fumaca = (carregar(EFEITOS + "/" + n) for n in (
    "M_Sopro_Chama", "M_Sopro_Brasa", "M_Sopro_Calor", "M_Bastao_Poeira", "M_Fogo_Brilho", "M_Sopro_Fumaca"))
FAGULHA = "float m = saturate(1 - length(UV * 2 - 1)); return %s * m * m * 14 * (1 - Idade * Idade) * Forca;"
m_faisca = material("M_Arm_Faisca", de_luz(FAGULHA % "float3(0.45, 0.68, 1)", 3.0), **ADITIVO)
m_alma = material("M_Arm_Alma", de_luz(FAGULHA % "float3(0.16, 1, 0.34)", 3.0), **ADITIVO)
m_clarao = material("M_Arm_Clarao", de_luz("float m = saturate(1 - length(UV * 2 - 1)); return float3(0.55, 0.75, 1) * m * m * m * 5 * Forca;", 60.0), **ADITIVO)
exec(em_outra_cor(trecho("montar-pc07.py", "# ── 3. A fumaça", "ADITIVO = dict("),
                  ("float3(0.022, 0.008, 0.042)", "float3(0.006, 0.014, 0.030)"), ("float3(0.018, 0.014, 0.024)", "float3(0.020, 0.028, 0.040)"),
                  ("float3(0.15, 0.12, 0.18)", "float3(0.13, 0.17, 0.22)")))
m_nevoa = material("M_Arm_Nevoa", de_nuvem, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT, translucency_lighting_mode=unreal.TranslucencyLightingMode.TLM_SURFACE)


def lasca_de(cor_, brilha=0.0):
    """Um pedaço que voa, da cor do que quebrou; o vidro devolve um pouco de luz."""
    def montar(m):
        de_lasca(m)
        me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -300, -420, constant=unreal.LinearColor(*cor_, 1)), "", unreal.MaterialProperty.MP_BASE_COLOR)
        if brilha:
            me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -300, -540, constant=unreal.LinearColor(*(c * brilha for c in cor_), 1)), "",
                                         unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    return montar


m_bambu_partido = material("M_Arm_Lasca_Bambu", lasca_de((0.50, 0.40, 0.20)), blend_mode=unreal.BlendMode.BLEND_MASKED)
m_ferrugem = material("M_Arm_Lasca_Ferro", lasca_de((0.16, 0.07, 0.035)), blend_mode=unreal.BlendMode.BLEND_MASKED)
VIDROS = {"VidroAzul": (0.03, 0.12, 0.42), "VidroVerde": (0.03, 0.26, 0.12), "VidroAmbar": (0.55, 0.26, 0.04), "VidroVinho": (0.32, 0.02, 0.05)}
m_cacos = {n: material("M_Arm_Caco_" + n[5:], lasca_de(c, 2.0), blend_mode=unreal.BlendMode.BLEND_MASKED, two_sided=True) for n, c in VIDROS.items()}

# O raio inteiro num cartão só: a linha quebra em dois tamanhos, solta um galho e chega sempre no meio da marca (UV 0,5 e 1).
RAIO = GRAO + """
float y = UV.y, solto = pow(saturate(1 - y), 0.7);
float x = 0.5 + (s.f(float2(y * 5.0, Sorte * 37)) - 0.5) * 0.34 * solto + (s.f(float2(y * 24.0, Sorte * 91)) - 0.5) * 0.07 * solto;
float d = abs(UV.x - x);
float galho = x + (y - 0.38) * 0.75 * (Sorte > 0.5 ? 1 : -1) + (s.f(float2(y * 30.0, Sorte * 53)) - 0.5) * 0.06;
float g = abs(UV.x - galho) + (y < 0.38 || y > 0.72 ? 1 : 0);
float fio = exp(-d * 330) * 9 + exp(-d * 46) * 0.9 + exp(-g * 520) * 3 * saturate((0.72 - y) * 5);
float pisca = Idade < 0.22 ? 1 : (Idade < 0.34 ? 0.15 : pow(saturate(1 - Idade), 1.6) * 0.9);
return float3(0.48, 0.70, 1) * fio * pisca * smoothstep(0, 0.05, y) * Forca;
"""
m_raio = material("M_Arm_Raio", de_luz(RAIO, 2.0), **ADITIVO)
ARO = """
float meio = 1 - abs(UV.y * 2 - 1);
return %s * (pow(meio, 6) * 5 + meio * meio * 0.5) * smoothstep(0, 0.12, Idade) * smoothstep(1, 0.7, Idade) * Forca;
"""
m_aro_azul = material("M_Arm_Aro_Raio", de_fita(ARO % "float3(0.42, 0.68, 1)"), two_sided=True, **ADITIVO)
m_aro_verde = material("M_Arm_Aro_Ritual", de_fita(ARO % "float3(0.12, 1, 0.30)"), two_sided=True, **ADITIVO)
# A badalada: um anel que abre em volta do sino (o tamanho dele é o da partícula).
ANEL = """
float r = length(UV * 2 - 1), torto = (GRAIN - 0.5) * 0.03;
float d = abs(r - 0.86 + torto), dentro = abs(r - 0.70 - torto);
return float3(1, 0.70, 0.34) * (exp(-d * 60) * 1.6 + exp(-d * 11) * 0.22 + exp(-dentro * 70) * 0.5) * step(r, 1) * pow(1 - Idade, 1.5) * Forca;
"""
m_onda = material("M_Arm_Onda", de_luz(GRAO + ANEL.replace("GRAIN", "s.f(float2(atan2(UV.y - 0.5, UV.x - 0.5) * 3, Tempo * 3))"), 60.0), **ADITIVO)
# A chama das almas: a do Sopro, com o verde no lugar do vermelho.
m_chama_verde = material("M_Arm_Chama", de_luz(em_outra_cor(CHAMA, ("float3(0.55, 0.035, 0.004)", "float3(0.004, 0.30, 0.05)"),
                         ("float3(1, 0.2, 0.02)", "float3(0.05, 0.85, 0.22)"), ("float3(1, 0.55, 0.16)", "float3(0.55, 1, 0.62)")), 18.0), **ADITIVO)


def vidro_de(cor_):
    """O vidro com a lua por trás: a cor vem de dentro dele."""
    def montar(m):
        me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -300, -200, constant=unreal.LinearColor(*(c * 0.4 for c in cor_), 1)), "", unreal.MaterialProperty.MP_BASE_COLOR)
        me.connect_material_property(no(m, unreal.MaterialExpressionConstant3Vector, -300, 0, constant=unreal.LinearColor(*(c * 1.6 for c in cor_), 1)), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
        me.connect_material_property(no(m, unreal.MaterialExpressionConstant, -300, 200, r=0.12), "", unreal.MaterialProperty.MP_ROUGHNESS)
    return montar


CORES = {n: carregar(PATIO + "/M_PC02_" + de) for n, de in (("Pedra", "PedraSeca"), ("Laca", "Madeira"), ("Ferro", "Ferro"))}
CORES.update({n: carregar(TEMPLO + "/MI_Templo" + n) for n in ("Bambu", "Corda", "Terra")})
CORES.update({n: tinta("MI_Arm_" + n, c, aspereza=a, metal=mt, pasta=ARMADILHAS) for n, c, a, mt in (
    ("BambuCortado", (0.46, 0.37, 0.19), 0.75, 0.0), ("FerroVelho", (0.11, 0.055, 0.032), 0.68, 0.7), ("Casca", (0.085, 0.055, 0.035), 0.92, 0.0),
    ("Lenho", (0.42, 0.28, 0.15), 0.8, 0.0), ("CascaDeRaiz", (0.07, 0.045, 0.028), 0.9, 0.0), ("Chumbo", (0.05, 0.05, 0.055), 0.45, 0.8))})
CORES.update({n: material("M_Arm_" + n, vidro_de(c)) for n, c in VIDROS.items()})

# ── 3. As peças ──────────────────────────────────────────────────────────────────────────────────────────
FICHAS = json.load(open(RAIZ + "Art/Pecas/pecas.json", encoding="utf-8"))
SM = {}
for nome in ("SM_Estacas", "SM_Espetos", "SM_Tronco", "SM_Corrente", "SM_Raizes", "SM_Vitral", "SM_VitralVazio"):
    SM[nome] = peca_de_fora(nome, ARMADILHAS, FICHAS[nome]["lado"])
    slots = [str(s.get_editor_property("material_slot_name")) for s in SM[nome].get_editor_property("static_materials")]
    if not slots or not set(slots) <= set(FICHAS[nome]["materiais"]):      # a cor que nenhum triângulo usa não vem (o vitral quebrado)
        raise RuntimeError("%s chegou com os materiais %s; a ficha diz %s" % (nome, slots, FICHAS[nome]["materiais"]))
    for i, slot in enumerate(slots):
        SM[nome].set_material(i, CORES[slot])
    biblioteca.save_loaded_asset(SM[nome])
SM.update({n: carregar(TEMPLO + "/" + n) for n in ("SM_Braseiro", "SM_Sino", "SM_PavilhaoDoSino", "SM_Malho", "SM_Escada", "SM_Lajes", "SM_Rochedo", "SM_Bambu")})

# ── 4. Os efeitos ────────────────────────────────────────────────────────────────────────────────────────
# Os que nascem uma vez são só de rajada: um emissor em fluxo não acaba nunca. Em fluxo ficam os presos na armadilha (o fogo, a névoa e
# as marcas), que o jogo apaga. O zero de todos é o meio da caixa; o chão fica a CAIXA[id][2] abaixo.


def no_chao(id_, sobe=6.0):
    return -planta.CAIXA[id_][2] + sobe


s = sistema("NS_Arm_Brasas")
BOJO = dict(UsePositionOffset=True, Position_Offset=(0.0, 0.0, no_chao("braseiro", 98.0)))
Emissor(s, "Chamas", "Fountain", m_chama).por("SpawnRate", SpawnRate=60.0).corpo(
    (0.35, 0.75), (34.0, 66.0), 24.0, (0.0, 30.0), peso=420.0, freio=1.0, cresce=(1.0, 0.4)).por("InitializeParticle", **BOJO)
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=16.0).corpo(
    (0.7, 1.6), (1.4, 3.0), 26.0, (20.0, 90.0), peso=170.0, freio=0.8).por("InitializeParticle", **BOJO)
ns_brasas = fechar(s)

s = sistema("NS_Arm_Espalha")
Emissor(s, "Chamas", "OmnidirectionalBurst", m_chama).por(RAJADA, Spawn_Count=46).corpo(
    (0.25, 0.65), (50.0, 110.0), 26.0, (120.0, 620.0), peso=260.0, freio=2.6, cresce=(0.9, 1.3), forca=1.1)
Emissor(s, "Brasas", "OmnidirectionalBurst", m_brasa).por(RAJADA, Spawn_Count=150).corpo(
    (0.6, 1.8), (1.8, 4.4), 26.0, (200.0, 1000.0), peso=-620.0, freio=1.0)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=10).corpo(
    (0.8, 1.6), (60.0, 120.0), 30.0, (40.0, 200.0), peso=160.0, freio=2.0, cresce=(0.7, 2.0))
Luz(s, "Luz", 0.6, 800.0, 1800.0, APAGA)
ns_espalha = fechar(s)

s = sistema("NS_Arm_OndaDoSino")
Emissor(s, "Onda", "OmnidirectionalBurst", m_onda).por(RAJADA, Spawn_Count=1).corpo((0.70, 0.70), (1160.0, 1160.0), 0.0, (0.0, 0.0), cresce=(0.10, 1.0))
Emissor(s, "Eco", "OmnidirectionalBurst", m_onda).por(RAJADA, Spawn_Count=1).corpo((1.10, 1.10), (1160.0, 1160.0), 0.0, (0.0, 0.0), cresce=(0.02, 1.0), forca=0.45)
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=40).corpo(
    (0.6, 1.3), (60.0, 120.0), 40.0, (500.0, 1200.0), peso=-60.0, freio=3.0, cresce=(0.7, 2.2), forca=0.5)
ns_onda = fechar(s)


def de_pedacos(nome, lasca, quantos, tamanho, po=8):
    """O que voa de quem caiu nela."""
    s = sistema(nome)
    Emissor(s, "Lascas", "OmnidirectionalBurst", lasca).por(RAJADA, Spawn_Count=quantos).corpo(
        (0.5, 1.1), tamanho, 14.0, (160.0, 640.0), peso=-980.0, freio=0.4)
    Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=po).corpo(
        (0.4, 0.9), (40.0, 80.0), 16.0, (40.0, 220.0), peso=-30.0, freio=2.8, cresce=(0.7, 2.0), forca=0.7)
    return fechar(s)


ns_lascas = de_pedacos("NS_Arm_Lascas", m_bambu_partido, 34, (3.0, 10.0))
ns_ferro = de_pedacos("NS_Arm_Ferro", m_ferrugem, 24, (1.5, 5.0), 5)
ns_terra = de_pedacos("NS_Arm_Terra", carregar(EFEITOS + "/M_Bastao_Lasca"), 26, (2.0, 7.0), 18)

s = sistema("NS_Arm_Nevoa")
for n, lado in enumerate((-1.0, 1.0)):
    Emissor(s, "Nevoa%d" % (n + 1), "Fountain", m_nevoa).por("SpawnRate", SpawnRate=9.0).corpo(
        (3.0, 5.0), (180.0, 320.0), 150.0, (5.0, 30.0), peso=10.0, freio=0.5, cresce=(0.8, 1.5), forca=0.5).por(
        "InitializeParticle", UsePositionOffset=True, Position_Offset="Engine.Owner.SystemXAxis * %.1f + Engine.Owner.SystemYAxis * %.1f" % (lado * 90, lado * 90))
ns_nevoa = fechar(s)


def marca(nome, aro, raio, id_, faisca):
    """O aviso no chão: dois aros que correm um atrás do outro no tamanho do que vai pegar, e as faíscas que se juntam."""
    s = sistema(nome)
    for n, (fase, r) in enumerate((("0.0", raio), ("3.1416", raio), ("1.57", raio * 0.6))):
        a = "(%s + %s14.0 * Emitter.Age)" % (fase, "-" if n == 2 else "")
        Fita(s, "Aro%d" % (n + 1), aro, 16.0 if n < 2 else 9.0, 0.36, onde="float3(cos(%s) * %.1f, sin(%s) * %.1f, %.1f)" % (a, r, a, r, no_chao(id_, 8.0)),
             quantos=240.0, no_dono=True, forca="0.35 + saturate(Emitter.Age / 1.0)")
    Emissor(s, "Faiscas", "Fountain", faisca).por("SpawnRate", SpawnRate=70.0).corpo(
        (0.4, 0.9), (1.6, 3.6), raio * 0.8, (0.0, 40.0), peso=260.0, freio=0.8).por(
        "InitializeParticle", UsePositionOffset=True, Position_Offset=(0.0, 0.0, no_chao(id_, 20.0)))
    return s


ns_marca = fechar(marca("NS_Arm_Marca", m_aro_azul, 130.0, "raio", m_faisca))
s = marca("NS_Arm_Chamado", m_aro_verde, float(planta.RAIO_DO_RITUAL), "ritual", m_alma)
Emissor(s, "Chamas", "Fountain", m_chama_verde).por("SpawnRate", SpawnRate=60.0).corpo(
    (0.3, 0.6), (22.0, 44.0), 150.0, (0.0, 20.0), peso=300.0, freio=1.0, cresce=(1.0, 0.4), forca=0.7).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=(0.0, 0.0, no_chao("ritual", 16.0)))
ns_chamado = fechar(s)
# Os troncos: a encosta se mexe onde o tronco vai aparecer.
s = sistema("NS_Arm_Treme")
DE_CIMA = dict(UsePositionOffset=True, Position_Offset="Engine.Owner.SystemXAxis * -480.0 - Engine.Owner.SystemZAxis * %.1f" % (planta.CAIXA["troncos"][2] - 30.0))
Emissor(s, "Po", "Fountain", m_poeira).por("SpawnRate", SpawnRate=34.0).corpo(
    (0.6, 1.3), (50.0, 100.0), 110.0, (20.0, 120.0), peso=30.0, freio=1.6, cresce=(0.7, 2.0), forca=0.8).por("InitializeParticle", **DE_CIMA)
Emissor(s, "Pedrinhas", "Fountain", carregar(EFEITOS + "/M_Bastao_Lasca")).por("SpawnRate", SpawnRate=60.0).corpo(
    (0.4, 0.8), (2.0, 6.0), 100.0, (60.0, 260.0), peso=-980.0, freio=0.4).por("InitializeParticle", **DE_CIMA)
ns_treme = fechar(s)

# O raio é um cartão de 9 m virado para a câmera, que olha de cima: o pé dele encosta na marca com o meio a 4 m do chão.
s = sistema("NS_Arm_RaioCai")
NO_PE = dict(UsePositionOffset=True, Position_Offset=(0.0, 0.0, no_chao("raio", 30.0)))
Emissor(s, "Fio", "OmnidirectionalBurst", m_raio).por(RAJADA, Spawn_Count=2).corpo((0.30, 0.42), (900.0, 900.0), 0.0, (0.0, 0.0)).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=(0.0, 0.0, no_chao("raio", 400.0)))
Emissor(s, "Clarao", "OmnidirectionalBurst", m_clarao).por(RAJADA, Spawn_Count=1).corpo((0.20, 0.20), (620.0, 640.0), 0.0, (0.0, 0.0), forca="0.6 * " + APAGA).por("InitializeParticle", **NO_PE)
Emissor(s, "Faiscas", "OmnidirectionalBurst", m_faisca).por(RAJADA, Spawn_Count=120).corpo(
    (0.3, 1.0), (1.6, 4.0), 24.0, (300.0, 1200.0), peso=-700.0, freio=1.3).por("InitializeParticle", **NO_PE)
Emissor(s, "Lascas", "OmnidirectionalBurst", carregar(EFEITOS + "/M_Bastao_Lasca")).por(RAJADA, Spawn_Count=36).corpo(
    (0.5, 1.1), (3.0, 10.0), 30.0, (240.0, 840.0), peso=-980.0, freio=0.3).por("InitializeParticle", **NO_PE)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=16).corpo(
    (0.8, 1.8), (70.0, 140.0), 50.0, (60.0, 320.0), peso=130.0, freio=2.4, cresce=(0.7, 2.0), forca=0.9).por("InitializeParticle", **NO_PE)
Luz(s, "Luz", 0.45, 1500.0, 9000.0, APAGA, cor=(0.45, 0.68, 1.0))
ns_raio = fechar(s)

s = sistema("NS_Arm_Queima")
NO_CIRCULO = dict(UsePositionOffset=True, Position_Offset=(0.0, 0.0, no_chao("ritual", 50.0)))
Emissor(s, "Chamas", "OmnidirectionalBurst", m_chama_verde).por(RAJADA, Spawn_Count=130).corpo(
    (0.35, 0.95), (80.0, 170.0), 170.0, (20.0, 160.0), peso=900.0, freio=1.2, cresce=(1.0, 0.5), forca=1.1).por("InitializeParticle", **NO_CIRCULO)
Emissor(s, "Almas", "OmnidirectionalBurst", m_alma).por(RAJADA, Spawn_Count=150).corpo(
    (0.6, 1.7), (1.6, 4.0), 180.0, (60.0, 420.0), peso=420.0, freio=1.2).por("InitializeParticle", **NO_CIRCULO)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=20).corpo(
    (0.8, 1.7), (90.0, 170.0), 150.0, (40.0, 200.0), peso=220.0, freio=1.6, cresce=(0.7, 1.9), forca=0.8).por("InitializeParticle", **NO_CIRCULO)
Luz(s, "Luz", 0.9, 1100.0, 4000.0, APAGA, cor=(0.15, 1.0, 0.32))
ns_queima = fechar(s)

s = sistema("NS_Arm_Cacos")
for nome, m in m_cacos.items():
    Emissor(s, nome, "OmnidirectionalBurst", m).por(RAJADA, Spawn_Count=44).corpo((0.7, 1.5), (3.0, 13.0), 90.0, (120.0, 760.0), peso=-980.0, freio=0.25)
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=10).corpo(
    (0.4, 0.9), (50.0, 100.0), 70.0, (40.0, 200.0), peso=-40.0, freio=2.6, cresce=(0.7, 1.9), forca=0.4)
ns_cacos = fechar(s)

# ── 5. Um Blueprint por linha da tabela ──────────────────────────────────────────────────────────────────
# (campos do ator, malha, tamanho dela). O tamanho da caixa vem da planta; a malha do chão desce até o pé da caixa.
sangue = carregar(EFEITOS + "/NS_Sangue_Jato")
ns_batida = carregar(EFEITOS + "/NS_PoeiraDoBastao")
O_QUE_FAZ = {
    "braseiro": (dict(efeito_parado=ns_brasas, efeito_do_toque=ns_espalha, som_do_toque=SOM["S_Brasa_Espalha"]), "SM_Braseiro", (1, 1, 1)),
    "sino": (dict(efeito_do_toque=ns_batida, efeito_da_badalada=ns_onda, som_da_badalada=SOM["S_Sino"]), None, None),
    "estacas": (dict(efeito_do_toque=ns_lascas, efeito_de_sangue_do_toque=sangue, som_do_toque=SOM["S_Estacas"]), "SM_Estacas", (1.15, 1.15, 1.15)),
    "raizes": (dict(efeito_do_toque=ns_terra, som_do_toque=SOM["S_Raizes"], malha_no_pe=SM["SM_Raizes"]), "SM_Raizes", (1.6, 1.6, 0.28)),
    "abismo": (dict(efeito_parado=ns_nevoa, som_do_toque=SOM["S_Vao"]), None, None),
    "espetos": (dict(efeito_do_toque=ns_ferro, efeito_de_sangue_do_toque=sangue, som_do_toque=SOM["S_Espetos"]), "SM_Espetos", (1.35, 1.35, 1.0)),
    "beirada": (dict(efeito_parado=ns_nevoa, som_do_toque=SOM["S_Vao"]), None, None),
    "raio": (dict(efeito_da_marca=ns_marca, efeito_do_raio=ns_raio, som_do_raio=SOM["S_Trovao"]), None, None),
    "escadaria": (dict(efeito_do_toque=ns_batida, som_do_toque=SOM["S_Escada"]), None, None),
    "troncos": (dict(efeito_da_marca=ns_treme, som_do_aviso=SOM["S_Tronco_Vem"], som_do_raio=SOM["S_Tronco_Rola"], legenda_do_aviso="tronco", legenda_do_golpe="None",
                     inicio_do_tronco=unreal.Vector(-480, 0, no_chao("troncos", 36.0)), fim_do_tronco=unreal.Vector(480, 0, no_chao("troncos", 36.0)),
                     raio_do_tronco=80.0, largura_do_tronco=160.0), None, None),
    "correntes": (dict(efeito_do_toque=ns_ferro, som_do_toque=SOM["S_Corrente"]), "SM_Corrente", (1, 1, 1)),
    "vitral": (dict(efeito_da_quebra=ns_cacos, som_da_quebra=SOM["S_Vidro"]), "SM_Vitral", (1, 1, 1)),
    "ritual": (dict(efeito_da_marca=ns_chamado, efeito_do_raio=ns_queima, som_do_aviso=SOM["S_Ritual_Sobe"], som_do_raio=SOM["S_Ritual_Queima"], legenda_do_aviso="ritual",
                    legenda_do_golpe="None"), None, None)}
if set(O_QUE_FAZ) != set(LINHAS) or set(planta.ONDE) != set(LINHAS):
    raise RuntimeError("a tabela, a planta e a montagem não têm as mesmas armadilhas")
BP = {}
for id_, (campos, malha, tamanho) in O_QUE_FAZ.items():
    bp, padrao = blueprint("BP_Armadilha_" + id_, ARMADILHAS, unreal.PDSArmadilhaDoCenario)
    por_campos(padrao, id_da_armadilha=id_, **campos)
    padrao.get_editor_property("area").set_editor_property("box_extent", unreal.Vector(*planta.CAIXA[id_]))
    if id_ in planta.VOLTA:
        padrao.set_editor_property("ponto_de_volta", unreal.Vector(*planta.VOLTA[id_]))
    if malha:       # a corrente pende de 3,2 m do chão, e o vitral tem o zero no meio
        alto = {"correntes": 320.0, "vitral": 170.0}.get(id_, 0.0)
        por_campos(padrao.get_editor_property("malha"), static_mesh=SM[malha], relative_scale3d=unreal.Vector(*tamanho),
                   relative_location=unreal.Vector(0, 0, no_chao(id_, alto)))
    if id_ == "troncos":
        padrao.get_editor_property("tronco").set_editor_property("static_mesh", SM["SM_Tronco"])
    guardar(bp)
    BP[id_] = bp

# ── 6. "+500 ESTILO" em cima de quem jogou: um texto por jogador, que o jogo põe no lugar ──────────────────
PINCEL = {n: carregar(INTERFACE + "/" + n) for n in ("T_Pincelada", "T_PinceladaFina", "T_Circulo", "T_Seta", "T_Mancha")}
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])
luta = Tela.abrir("WBP_Luta")
for n in range(1, 5):
    if "Estilo%d" % n not in luta.pecas():
        lugar = texto(luta, "Estilo%d" % n, raiz_de(luta), 34, 60, (1.0, 0.62, 0.16), 0, 0, (0, 0), unreal.TextJustify.CENTER).get_editor_property("slot")
        lugar.set_alignment(unreal.Vector2D(0.5, 1.0))
        lugar.set_auto_size(True)
guardar(luta.bp)

# ── 7. A galeria: a noite do L_PatioNoite, um piso de lajes com dois vãos e as 13 em fila ──────────────────
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
exec("def ator" + DO_08.split("def ator")[1].split("for n, p in enumerate(planta.PECAS)")[0])


def armar(id_, onde, giro, n=0):
    a = ator(BP[id_].generated_class(), "Armadilha_%s_%d" % (id_, n), onde, (0, 0, giro))
    a.set_editor_property("desfase", {"raio": 0.3, "troncos": 0.6}.get(id_, 0.0))
    return a


mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioNoite")
FICAM = {"PC02_Lua", "PC02_Atmosfera", "PC02_Ceu", "PC02_Nevoa", "PC02_Imagem"}
achados = {a.get_actor_label() for a in atores.get_all_level_actors()} & FICAM
if achados != FICAM:
    raise RuntimeError("faltam no L_PatioNoite: %s" % (FICAM - achados))
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label() not in FICAM and not isinstance(a, unreal.WorldSettings)])
cubo, plano, disco = (carregar("/Engine/BasicShapes/" + n) for n in ("Cube", "Plane", "Cylinder"))


def pedra(nome, x, y, z, tamanho, material="Pedra", solida=True):
    """Um bloco pelo meio e pelo tamanho, em cm."""
    return parado(nome, cubo, (x, y, z), (0, 0, 0), [v / 100.0 for v in tamanho], solida, materiais=[CORES[material]])


def tem_piso(x, fila):
    return not any(x0 <= x < x0 + quantas * planta.LAJE and fila in filas for x0, quantas, filas in planta.VAOS)


for fila in planta.FILAS:
    comeco = None
    for x in range(planta.INICIO, planta.FIM + planta.LAJE, planta.LAJE):
        ha = x < planta.FIM and tem_piso(x, fila)
        if ha:
            parado("Laje_%d_%d" % (fila, x), SM["SM_Lajes"], (x + 200, fila, 0), solida=False)
            comeco = x if comeco is None else comeco
        elif comeco is not None:
            # O que se pisa é liso e não se vê; as lajes são só para ver; e a pedra embaixo delas é a parede do vão.
            piso = pedra("Piso_%d_%d" % (fila, comeco), (comeco + x) / 2.0, fila, -50, (x - comeco, planta.LAJE, 100))
            piso.static_mesh_component.set_visibility(False)
            pedra("Muro_%d_%d" % (fila, comeco), (comeco + x) / 2.0, fila, -308, (x - comeco, planta.LAJE, 600), solida=False)
            comeco = None
meio, comprido = (planta.INICIO + planta.FIM) / 2.0, planta.FIM - planta.INICIO
for nome, onde, tamanho in (("Beira_Fundo", (meio, -505, 400), (comprido, 50, 3000)), ("Beira_Frente", (meio, 505, 400), (comprido, 50, 3000)),
                            ("Beira_Comeco", (planta.INICIO + 60, 0, 400), (50, 1200, 3000)), ("Beira_Fim", (planta.FIM - 60, 0, 400), (50, 1200, 3000))):
    muro_ = parado(nome, cubo, onde, (0, 0, 0), [v / 100.0 for v in tamanho], sombra=False)
    muro_.set_actor_hidden_in_game(True)
    muro_.static_mesh_component.set_collision_profile_name("InvisibleWall")
    muro_.static_mesh_component.set_collision_response_to_all_channels(unreal.CollisionResponseType.ECR_IGNORE)
    muro_.static_mesh_component.set_collision_response_to_channel(unreal.CollisionChannel.ECC_PAWN, unreal.CollisionResponseType.ECR_BLOCK)
for n, c in enumerate(patio.FUNDO):
    cartao = parado("Fundo_%d" % n, plano, (c["x"], c["y"], c["topo"] - c["repete"] / 8.0), (90, 0, c["giro"]), (c["largura"] / 100.0, c["repete"] / 400.0, 1),
                    solida=False, sombra=False, materiais=[carregar("/Game/PunhosDeShaolin/Fundo/MI_" + c["nome"][2:])])
    cartao.static_mesh_component.set_editor_property("translucency_sort_priority", n - len(patio.FUNDO))
for n, x in enumerate(range(planta.INICIO + 300, planta.FIM, 950)):     # atrás, a serra: sem ela o piso boia na noite
    if tem_piso(x, -400):
        parado("Rochedo_%d" % n, SM["SM_Rochedo"], (x + 160 * (n % 3), -1050 - 90 * (n % 2), -40), (0, 0, 67 * n), (1.9 + 0.3 * (n % 3),) * 3, solida=False)
        parado("Bambu_%d" % n, SM["SM_Bambu"], (x + 420, -1180, -60), (0, 0, 131 * n), solida=False)

for n, (id_, onde, giro) in enumerate(planta.GALERIA):
    armar(id_, onde, giro)
    c = ator(unreal.PointLight, "Luz_" + id_, (onde[0], -330, 330)).get_component_by_class(unreal.LocalLightComponent)
    c.set_mobility(unreal.ComponentMobility.MOVABLE)
    por_campos(c, intensity_units=unreal.LightUnits.LUMENS, intensity=600.0, use_temperature=True, temperature=2700.0, attenuation_radius=1200.0, source_radius=16.0,
               cast_shadows=False, volumetric_scattering_intensity=1.0)
x = planta.ONDE["sino"][0]
parado("Pavilhao", SM["SM_PavilhaoDoSino"], (x, -790, 0))
parado("Sino", SM["SM_Sino"], (x, -790, 322))
x = planta.ONDE["correntes"][0]         # a viga de onde elas pendem sai de um pé só, no fundo: na frente ele taparia a luta
pedra("Viga", x, -200, 334, (26, 640, 28), "Laca", solida=False)
pedra("Pe_Da_Viga", x, -510, 167, (34, 34, 334), "Laca", solida=False)
for n, (dx, dy, giro) in enumerate(((-6, -62, 40), (5, -30, 100), (-4, 34, 210), (6, 66, 300))):
    parado("Corrente_%d" % n, SM["SM_Corrente"], (x + dx, dy, 320), (0, 0, giro), (1, 1, 0.92 + 0.03 * n), solida=False)
x, y, _ = planta.ONDE["vitral"]         # a janela sem vidro fica um dedo atrás: é ela que sobra quando ele quebra
parado("Janela_Vazia", SM["SM_VitralVazio"], (x, y - 1.5, 170), solida=False)
for nome, onde, tamanho in (("Esquerda", (x - 250, y - 20, 200), (236, 40, 400)), ("Direita", (x + 250, y - 20, 200), (236, 40, 400)),
                            ("Baixo", (x, y - 20, 19), (264, 40, 38)), ("Cima", (x, y - 20, 351), (264, 40, 98))):
    pedra("Parede_" + nome, *onde, tamanho)
x, y, _ = planta.ONDE["ritual"]
for n, (r, m) in enumerate(((planta.RAIO_DO_RITUAL, "Ferro"), (planta.RAIO_DO_RITUAL - 14, "Pedra"), (138, "Ferro"), (128, "Pedra"), (34, "Ferro"))):    # aros de ferro na pedra
    parado("Circulo_%d" % n, disco, (x, y, 1.5 + 0.5 * n), (0, 0, 0), (r / 50.0, r / 50.0, 0.05), solida=False, materiais=[CORES[m]])
pe = planta.ESCADA                      # sobe-se por trás, anda-se no patamar e desce-se para +X
topo, atras = pe - 286, pe - 286 - 700
pedra("Patamar", (topo + atras) / 2.0, 0, planta.ALTO / 2.0, (topo - atras, 1200, planta.ALTO))
for y in planta.FILAS:
    parado("Escada_Desce_%d" % y, SM["SM_Escada"], (pe, y, 0), (0, 0, -90))
    parado("Escada_Sobe_%d" % y, SM["SM_Escada"], (atras - 286, y, 0), (0, 0, 90))

frente = ator(unreal.DirectionalLight, "Luz_Dos_Lutadores", (0, 0, 1600), (0, -32, -60)).get_component_by_class(unreal.DirectionalLightComponent)
frente.set_mobility(unreal.ComponentMobility.MOVABLE)
por_campos(frente, intensity=patio.LUZ_DOS_LUTADORES, use_temperature=True, temperature=4600, cast_shadows=False, atmosphere_sun_light=False,
           volumetric_scattering_intensity=0.0, indirect_lighting_intensity=0.0,
           lighting_channels=por_campos(unreal.LightingChannels(), channel0=False, channel1=True, channel2=False))
for n, y in enumerate((-60, 100, -220, 260)):
    ator(unreal.PlayerStart, "Partida_%d" % (n + 1), (planta.INICIO + 400 - 70 * (n // 2), y, 95)).set_editor_property("player_start_tag", str(n + 1))
por_campos(mundo.get_world_settings(), default_game_mode=carregar(MAPAS + "/BP_ModoDeLuta").generated_class(), kill_z=float(planta.KILLZ))
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_Armadilhas"):
    raise RuntimeError("não consegui salvar o L_Armadilhas")

# ── 8. A fase 1: o fogo, o sino e a escadaria que o Pátio já tem ──────────────────────────────────────────
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_Fase1_Patio")
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label().startswith("Armadilha_")])
for n, (id_, onde, giro) in enumerate(planta.FASE_1):
    a = armar(id_, onde, giro, n)
    if id_ == "braseiro":       # a peça e as labaredas são as da planta do Pátio
        a.set_editor_property("efeito_parado", None)
        a.get_editor_property("malha").set_editor_property("static_mesh", None)
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_Fase1_Patio"):
    raise RuntimeError("não consegui salvar o L_Fase1_Patio")

unreal.log_warning("[PC-16] Armadilhas montadas: %d na galeria, %d na fase 1." % (len(planta.GALERIA), len(planta.FASE_1)))

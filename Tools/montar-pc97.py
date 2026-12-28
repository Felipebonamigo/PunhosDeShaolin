# PUNHOS DE SHAOLIN — monta as habilidades do Long (PC-97). Por ora, o Rastro de Brasa.
# Roda dentro do editor, sem janela, depois do montar-pc04.py:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc97.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin/Efeitos: M_Brasa_Chao (o chão que esfria), NS_RastroDeBrasa (as
# chamas de um ponto do corredor) e BP_RastroDeBrasa; e diz ao BP_SoproDoDragao que é ele que o Sopro deixa.
import os

import unreal

DO_09 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc09.py", encoding="utf-8").read()
exec(DO_09.split("import unreal\n", 1)[1].split("TEMPLO, PATIO =")[0])       # as funções do montar-pc08.py e de quem ele herda
velho = CONTEUDO + "Efeitos/NS_RastroDeBrasa.uasset"
if os.path.exists(velho):       # antes de a Unreal o carregar: o delete_asset dela derruba o commandlet
    os.remove(velho)

# ── 1. O chão em brasa: fendas que passam do amarelo ao vermelho e apagam, sobre a cinza preta ─────────────
# Na cor do decal: R sorteia o desenho; G é o calor (1 acabou de cair, 0 apagou).
RUIDO = """
struct Ruido { float h(float2 p) { return frac(sin(dot(p, float2(127.1, 311.7))) * 43758.5453); }
  float n(float2 p) { float2 i = floor(p), f = frac(p); f = f * f * (3 - 2 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float f(float2 p) { return n(p) * 0.55 + n(p * 2.1 + 7) * 0.3 + n(p * 4.3 + 19) * 0.15; } } s;
"""
BRASA_NO_CHAO = RUIDO + """
float2 p = UV * 2 - 1 + Cor.r * float2(53, 91);
float m = saturate(1 - length(UV * 2 - 1));
float calor = saturate(Cor.g);
float mancha = smoothstep(0.10, 0.46, m + (s.f(p * 3.1) - 0.5) * 0.75);
// Fendas: onde dois ruídos se cruzam. Afinam enquanto esfriam.
float fenda = 1 - abs(s.f(p * 4.2 + s.n(p * 2.3) * 1.4) * 2 - 1);
fenda = smoothstep(lerp(0.95, 0.66, calor), 1.0, fenda);
float vivo = saturate(fenda + s.f(p * 2.0 + 41) * 0.35 * calor * calor) * mancha;
"""


def de_brasa(m):
    dela = {"UV": (no(m, unreal.MaterialExpressionTextureCoordinate, -900, 0), ""), "Cor": (no(m, unreal.MaterialExpressionDecalColor, -900, 120), ""),
            "Tempo": (no(m, unreal.MaterialExpressionTime, -900, 360), ""), "Fica": (no(m, unreal.MaterialExpressionDecalLifetimeOpacity, -900, 240), "")}
    for codigo, saida, tipo, y in (
            ("return mancha * 0.94 * Fica;", "OPACITY", UM, 0),
            ("return lerp(float3(0.010, 0.008, 0.007), float3(0.034, 0.031, 0.029), s.f(p * 9) * (1 - calor));", "BASE_COLOR", TRES, 200),
            ("float pulsa = 0.8 + 0.2 * sin(Tempo * 5 + s.n(p * 2) * 12);"
             " float3 c = lerp(float3(0.9, 0.035, 0.003), float3(1.0, 0.30, 0.035), smoothstep(0.25, 0.9, calor * vivo));"
             " return c * vivo * calor * pulsa * 5.0;", "EMISSIVE_COLOR", TRES, 400)):
        me.connect_material_property(conta(m, BRASA_NO_CHAO + codigo, tipo, dela, y), "", getattr(unreal.MaterialProperty, "MP_" + saida))
    me.connect_material_property(no(m, unreal.MaterialExpressionConstant, -300, 600, r=0.92), "", unreal.MaterialProperty.MP_ROUGHNESS)


m_chao = material("M_Brasa_Chao", de_brasa, material_domain=unreal.MaterialDomain.MD_DEFERRED_DECAL, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT)
# A chama do Sopro é redonda, para a bola em voo: no chão parecia algodão. Esta é uma língua, que nasce larga, afina, serpenteia e se rasga.
LINGUA = RUIDO + """
float y = 1 - UV.y, t = Tempo * 1.5 + Sorte * 40;
float torto = s.f(float2(UV.x * 2.5 + Sorte * 31, UV.y * 2.2 + t)) - 0.5;
float x = UV.x - 0.5 + torto * 0.55 * y;
float largo = 0.27 * pow(saturate(1 - y), 0.75) * smoothstep(-0.05, 0.16, y) + 0.001;
float corpo = saturate(1 - abs(x) / largo);
float rasga = s.f(float2(UV.x * 6 + Sorte * 17, UV.y * 3.5 + t * 1.9));
float vive = smoothstep(0, 0.18, Idade) * smoothstep(1, 0.5, Idade);
float f = saturate(corpo * 1.55 - rasga * (0.30 + y * 1.15) - (1 - vive) * 0.8);
float3 c = lerp(float3(0.50, 0.025, 0.002), float3(1, 0.20, 0.016), smoothstep(0, 0.45, f));
c = lerp(c, float3(1, 0.50, 0.10), smoothstep(0.5, 1, f) * saturate(1.1 - y * 1.4));
return c * smoothstep(0, 0.22, f) * 1.5 * Forca;
"""
m_lingua = material("M_Brasa_Lingua", de_luz(LINGUA, 14.0), blend_mode=unreal.BlendMode.BLEND_ADDITIVE, shading_model=unreal.MaterialShadingModel.MSM_UNLIT)
m_brasa, m_fumaca, m_calor = (carregar(EFEITOS + "/M_Sopro_" + n) for n in ("Brasa", "Fumaca", "Calor"))

# ── 2. As chamas de um ponto: baixas e largas, para o corredor não esconder a luta ─────────────────────────
s = sistema("NS_RastroDeBrasa")
Emissor(s, "Chamas", "Fountain", m_lingua).por("SpawnRate", SpawnRate=6.0).corpo(
    (0.45, 0.85), (48.0, 92.0), 30.0, (0.0, 6.0), peso=8.0, freio=0.8, cresce=(0.8, 1.1), forca=1.0).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset="float3(0.0, 0.0, 24.0)")
Emissor(s, "Rentes", "Fountain", m_lingua).por("SpawnRate", SpawnRate=8.0).corpo(
    (0.3, 0.6), (26.0, 46.0), 44.0, (0.0, 6.0), peso=8.0, cresce=(0.9, 1.0), forca=0.9).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset="float3(0.0, 0.0, 11.0)")
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=10.0).corpo(
    (0.6, 1.5), (1.4, 3.2), 34.0, (10.0, 90.0), peso=130.0, freio=0.7)
Emissor(s, "Fumaca", "Fountain", m_fumaca).por("SpawnRate", SpawnRate=2.5).corpo(
    (0.9, 1.6), (50.0, 90.0), 26.0, (0.0, 30.0), peso=120.0, freio=0.6, cresce=(0.7, 2.0), forca=0.55)
Emissor(s, "Calor", "Fountain", m_calor).por("SpawnRate", SpawnRate=3.0).corpo(
    (0.5, 0.9), (90.0, 130.0), 20.0, (0.0, 20.0), peso=130.0, cresce=(0.8, 1.3))
ns_ponto = fechar(s)

# ── 3. Os Blueprints ──────────────────────────────────────────────────────────────────────────────────────
fabrica = unreal.BlueprintFactory()
fabrica.set_editor_property("parent_class", unreal.PDSRastroDeBrasa)
bp = criar("BP_RastroDeBrasa", EFEITOS, unreal.Blueprint, fabrica)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
padrao = unreal.get_default_object(bp.generated_class())
for campo, valor in (("chamas", ns_ponto), ("marca_no_chao", m_chao), ("som", carregar(SONS + "/S_Fogo"))):
    padrao.set_editor_property(campo, valor)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
biblioteca.save_loaded_asset(bp)

sopro = carregar(EFEITOS + "/BP_SoproDoDragao")
unreal.get_default_object(sopro.generated_class()).set_editor_property("rastro_de_brasa", bp.generated_class())
unreal.BlueprintEditorLibrary.compile_blueprint(sopro)
biblioteca.save_loaded_asset(sopro)
unreal.log("[PC-97] o Rastro de Brasa: M_Brasa_Chao, NS_RastroDeBrasa e BP_RastroDeBrasa montados.")

# PUNHOS DE SHAOLIN — monta o sangue e o desmembramento (PC-11), depois do montar-pc10.py e do montar-trajes.py. Antes, as partes:
#   blender -b --factory-startup -t 4 -P Tools/blender/cortar-corpo.py
# Dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc11.py
# Pode rodar de novo. Quem rodar de novo o 07, o 10 ou o montar-trajes.py roda este em seguida: eles refazem o M_Pano e o
# M_Traje sem o sangue.
# Cria em Content/PunhosDeShaolin:
#   Efeitos/    M_Sangue_* (gota, névoa, respingo, poça), M_Carne, M_Osso, NS_Sangue_Jato, NS_Sangue_Toco, NS_Sangue_Pingo e
#               NS_Queima; o M_Pano e o M_Traje passam a encharcar (Sangue) e a virar carvão (Queimado)
#   Partes/     para cada um do clã, SM_<quem>_* (o que voa), SM_Toco_<quem>_* (a tampa que fica) e BP_Parte_<quem>_*
#   Sons/       S_Corte_1 e _2, S_Osso_1, S_Arrancar e S_Parte_Cai
# As partes saem da malha vestida de cada um (Art/<quem>/Traje), cortada no Blender. Os sons vêm do Tools/gerar-sons.py, que
# tem de ter rodado antes.
import json
import os

import unreal

DO_10 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc10.py", encoding="utf-8").read()
exec(DO_10.split("# ── 1. Os botões")[0])
exec("def do_jogador" + DO_10.split("def do_jogador")[1].split("\nm_pano = material")[0])      # traz junto o de_pano do 07
from tintas_dos_trajes import POEIRA, QUANTA_POEIRA
PARTES, PERSONAGENS = "/Game/PunhosDeShaolin/Partes", "/Game/PunhosDeShaolin/Personagens"
DO_CLA = ("Sombra", "Garra", "Bruto", "MestreSombra")
for velho in ("NS_Sangue_Jato", "NS_Sangue_Toco", "NS_Sangue_Pingo", "NS_Queima"):
    if os.path.exists(CONTEUDO + "Efeitos/" + velho + ".uasset"):
        os.remove(CONTEUDO + "Efeitos/" + velho + ".uasset")

# ── 1. Os materiais do sangue ─────────────────────────────────────────────────────────────────────────────
# Sangue de verdade é quase preto onde junta e vermelho na beira fina. Aqui ele é mais vermelho que o de verdade: a luta é de
# noite, no piso molhado e com a câmera a 9 m, e com a cor real ele sumia entre as poças de água. O ACESO é a luz própria
# mínima, para se ver o vermelho na sombra.
ACESO = 0.10
# No chão ele junta: o meio escuro e molhado, e só a beira viva. Claro por igual, parecia tinta plástica.
NO_CHAO = ("float3(0.300, 0.0070, 0.0050)", "float3(0.070, 0.0018, 0.0013)")
SO_O_RUIDO = RUIDO.split("float r =")[0]
FINO, GROSSO = "float3(0.480, 0.0120, 0.0080)", "float3(0.190, 0.0050, 0.0035)"
# O relevo sai da própria altura do sangue, pela diferença entre pontos vizinhos da tela: uma conta só em vez de três.
RELEVO = """
float2 du = ddx(UV), dv = ddy(UV);
float2 dh = float2(ddx(alto), ddy(alto));
float det = du.x * dv.y - du.y * dv.x;
float2 sobe = abs(det) < 1e-9 ? float2(0, 0) : float2(dh.x * dv.y - dh.y * du.y, dh.y * du.x - dh.x * dv.x) / det;
"""

# Um fio de sangue no ar: contas grossas ligadas por um fio fino, que é como um líquido grosso se parte. O cartão anda
# no sentido do voo.
FIO = SO_O_RUIDO + """
float c = UV.x * 2 - 1, v = UV.y, q = Sorte * 53;
float gorda = s.n(float2(v * 4.6 + q, q * 1.7));
float larga = smoothstep(0, 0.10, v) * pow(saturate(1 - v), 0.45) * lerp(0.14, 0.95, gorda * gorda) * (1 - 0.4 * Idade);
float x = (c - (s.n(float2(v * 2.6 + q, 9)) - 0.5) * 0.7 * v) / max(larga, 0.001);
"""
NEVOA = RUIDO + "return smoothstep(0.05, 0.95, m * 1.15 + (n - 0.5) * 0.9) * pow(1 - Idade, 1.6) * Forca;"

# O respingo no chão: o baque atrás e as gotas que seguiram adiante (o U do decal é para onde o sangue ia), cada vez mais
# compridas e ralas. A Cor do decal traz o sorteio (R) e o tamanho em metros (G); o Nasce vai de 0 a 1 quando ele cai.
RESPINGO = SO_O_RUIDO + """
struct Gotas {
  float2 h2(float2 p) { return frac(sin(float2(dot(p, float2(127.1, 311.7)), dot(p, float2(269.5, 183.3)))) * 43758.5453); }
  float espalha(float2 p, float casa, float2 de, float cheio, float q) {
    float alto = 0;
    float2 g = floor(p / casa);
    for (int i = -1; i <= 1; i++) for (int j = -1; j <= 1; j++) {
      float2 c = g + float2(i, j), a = h2(c + q), b = h2(c + q + 57);
      float2 meio = (c + 0.15 + 0.7 * a) * casa, ida = meio - de;
      float longe = length(ida);
      float2 d = ida / max(longe, 0.001);
      float leque = smoothstep(0.15, 0.95, d.x) * smoothstep(1.55, 0.15, longe);
      float raio = casa * 0.46 * b.x * b.x * step(b.y, cheio * leque);
      float2 l = p - meio;
      l = float2(dot(l, d) / (1 + 2.2 * longe * b.x), dot(l, float2(-d.y, d.x)));
      alto = max(alto, 1 - length(l) / max(raio, 0.0001));
    }
    return alto;
  }
} g;
float2 p = UV * 2 - 1, de = float2(-0.52, 0);
float q = Cor.r * 91;
float2 torto = p + (float2(s.f(p * 3 + q), s.f(p * 3 + q + 40)) - 0.5) * 0.16;
float alto = (0.30 - length((torto - de) * float2(0.75, 1.25)) + (s.f(p * 4.5 + q) - 0.5) * 0.34) * 3.2;
alto = max(alto, max(g.espalha(torto, 0.34, de, 0.95, q), max(g.espalha(torto, 0.17, de, 0.85, q + 11), g.espalha(torto, 0.085, de, 0.6, q + 23))));
alto -= (1 - Nasce) * (0.5 + 1.2 * length(p - de)) + smoothstep(0.86, 1, max(abs(p.x), abs(p.y))) * 2;
"""

# A poça: cresce do meio para fora, de bordas redondas, e o chão se espelha nela.
POCA = SO_O_RUIDO + """
float2 p = UV * 2 - 1;
float q = Cor.r * 91;
float beira = 0.66 + (s.f(p * 1.5 + q) - 0.5) * 0.62 + (s.n(p * 5 + q) - 0.5) * 0.07;
float alto = (beira * sqrt(saturate(Nasce)) - length(p)) * 6 - smoothstep(0.88, 1, length(p)) * 6;
"""


def de_gota(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
    dela = da_particula(m)
    for codigo, saida, tipo, y in (
            ("return saturate((1 - abs(x)) * larga * 7 + 0.05);", "OPACITY_MASK", UM, 0),
            ("float w = saturate(abs(x)); return normalize(float3(x, (s.n(float2(v * 9 + q, 3)) - 0.5) * 0.8, sqrt(1 - w * w) + 0.15));", "NORMAL", TRES, 200),
            ("return lerp(%s, %s, saturate(larga * 1.6));" % (FINO, GROSSO), "BASE_COLOR", TRES, 400),
            ("return lerp(%s, %s, saturate(larga * 1.6)) * %g;" % (FINO, GROSSO, ACESO), "EMISSIVE_COLOR", TRES, 500)):
        me.connect_material_property(conta(m, FIO + codigo, tipo, dela, y), "", getattr(unreal.MaterialProperty, "MP_" + saida))
    molhado(m, no(m, unreal.MaterialExpressionConstant, -300, 600, r=0.12))


def molhado(m, aspero):
    me.connect_material_property(aspero, "", unreal.MaterialProperty.MP_ROUGHNESS)
    me.connect_material_property(no(m, unreal.MaterialExpressionConstant, -300, 700, r=0.6), "", unreal.MaterialProperty.MP_SPECULAR)


def de_nevoa(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
    cor = no(m, unreal.MaterialExpressionConstant3Vector, -300, -200, constant=unreal.LinearColor(0.36, 0.012, 0.008, 1))
    me.connect_material_property(cor, "", unreal.MaterialProperty.MP_BASE_COLOR)
    me.connect_material_property(perto_some(m, conta(m, NEVOA, UM, da_particula(m), 0), 25.0, 0), "", unreal.MaterialProperty.MP_OPACITY)


def de_mancha(forma, beira):
    """O sangue no chão. `beira`: quanto da altura é a borda que se curva; dali para dentro ele é liso e espelha."""
    def montar(m):
        dela = {"UV": (no(m, unreal.MaterialExpressionTextureCoordinate, -900, 0), ""),
                "Cor": (no(m, unreal.MaterialExpressionDecalColor, -900, 120), ""),
                "Nasce": (no(m, unreal.MaterialExpressionDecalLifetimeOpacity, -900, 240), "")}
        cheio = "float cheio = saturate(alto / %g); " % beira
        for codigo, saida, tipo, y in (
                ("return smoothstep(0, 0.10, alto) * 0.985;", "OPACITY", UM, 0),
                (cheio + "return lerp(%s, %s, smoothstep(0, 0.8, cheio));" % NO_CHAO, "BASE_COLOR", TRES, 200),
                (cheio + "return lerp(%s, %s, smoothstep(0, 0.8, cheio)) * %g;" % (*NO_CHAO, ACESO * 0.4), "EMISSIVE_COLOR", TRES, 300),
                (RELEVO + cheio + "return normalize(float3(-sobe * 0.022 * (1 - cheio), 1));", "NORMAL", TRES, 400),
                (cheio + "return lerp(0.38, 0.13, cheio);", "ROUGHNESS", UM, 600),
                ("return 0.22;", "SPECULAR", UM, 700)):       # com o brilho cheio, o azul do céu o deixava roxo
            me.connect_material_property(conta(m, forma + codigo, tipo, dela, y), "", getattr(unreal.MaterialProperty, "MP_" + saida))
    return montar


def de_corte(cor, aspero, relevo):
    """Carne e osso à vista. O desenho da tampa tem 12 cm por volta."""
    def montar(m):
        uv = {"UV": (no(m, unreal.MaterialExpressionTextureCoordinate, -900, 0), "")}
        fibras = SO_O_RUIDO + "float a = s.f(UV * 11), b = s.f(UV * float2(46, 13) + a * 3), c = s.n(UV * 5 + 31);\n"
        for codigo, saida, tipo, y in ((cor, "BASE_COLOR", TRES, 0), (aspero, "ROUGHNESS", UM, 200),
                                       ("float alto = a * 0.6 + b * 0.4; " + RELEVO + "return normalize(float3(-sobe * %g, 1));" % relevo, "NORMAL", TRES, 400)):
            me.connect_material_property(conta(m, fibras + codigo, tipo, uv, y), "", getattr(unreal.MaterialProperty, "MP_" + saida))
    return montar


DECAL = dict(material_domain=unreal.MaterialDomain.MD_DEFERRED_DECAL, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT)
m_gota = material("M_Sangue_Gota", de_gota, blend_mode=unreal.BlendMode.BLEND_MASKED, two_sided=True)
m_nevoa = material("M_Sangue_Nevoa", de_nevoa, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT,
                   translucency_lighting_mode=unreal.TranslucencyLightingMode.TLM_VOLUMETRIC_NON_DIRECTIONAL)
m_respingo = material("M_Sangue_Respingo", de_mancha(RESPINGO, 0.55), **DECAL)
m_poca = material("M_Sangue_Poca", de_mancha(POCA, 0.45), **DECAL)
# Músculo escuro com veios de gordura; o osso, encharcado, só mostra o claro nas pontas.
m_carne = material("M_Carne", de_corte(
    "float3 k = lerp(float3(0.045, 0.0022, 0.0020), float3(0.150, 0.010, 0.008), b); return lerp(k, float3(0.36, 0.19, 0.12), smoothstep(0.63, 0.74, c * 0.6 + b * 0.4) * 0.8);",
    "return lerp(0.12, 0.34, a);", 0.010))
m_osso = material("M_Osso", de_corte(
    "return lerp(float3(0.46, 0.36, 0.24), float3(0.090, 0.007, 0.005), smoothstep(0.36, 0.66, a * 0.7 + c * 0.3));", "return lerp(0.5, 0.18, a);", 0.006))


def que_suja(m):
    """O pano (ou a pele) já montado passa a encharcar (Sangue) e a virar carvão (Queimado), os dois de 0 a 1. As manchas nascem em
    pontos soltos e se juntam; no carvão a beira ainda arde."""
    sinal = {n: (no(m, unreal.MaterialExpressionScalarParameter, -1500, 500 + 100 * i, parameter_name=n, default_value=0.0), "")
             for i, n in enumerate(("Sangue", "Queimado"))}
    sinal["UV"] = (no(m, unreal.MaterialExpressionTextureCoordinate, -1500, 700), "")
    sinal["Tempo"] = (no(m, unreal.MaterialExpressionTime, -1500, 780), "")
    MANCHAS = SO_O_RUIDO + """
float2 t = UV + (float2(s.f(UV * 19), s.f(UV * 19 + 50)) - 0.5) * 0.05;
float grande = s.f(t * 11 + 3), pingo = s.n(t * 95);
float ate = Sangue * 0.5;      // cheio, cobre perto de metade: o traje e a cor do jogador continuam à vista
float suja = Sangue <= 0 ? 0 : saturate(smoothstep(0.80 - ate * 0.62, 0.86 - ate * 0.52, grande) + smoothstep(0.97 - ate * 0.42, 1.0 - ate * 0.40, pingo) * 0.9);
float carvao = Queimado <= 0 ? 0 : smoothstep(0.84 - Queimado * 0.74, 0.92 - Queimado * 0.66, s.f(t * 8 + 71));
"""
    # O pano encharcado escurece mais do que avermelha, e brilha; o ferro sujo deixa de parecer ferro.
    for saida, codigo, tipo, y in (
            ("BASE_COLOR", "return lerp(lerp(Era, float3(0.130, 0.0040, 0.0030), suja * 0.94), float3(0.005, 0.0045, 0.0045), carvao);", TRES, 700),
            ("ROUGHNESS", "return lerp(lerp(Era, 0.36 + 0.20 * pingo, suja), 0.96, carvao);", UM, 900),
            ("EMISSIVE_COLOR", "float brasa = carvao * (1 - carvao) * 4 * (0.6 + 0.4 * s.n(UV * 40 + Tempo * 1.5)); return Era * (1 - 0.75 * max(suja, carvao)) + float3(2.6, 0.42, 0.05) * brasa * brasa;", TRES, 1100),
            ("METALLIC", "return Era * (1 - max(suja, carvao));", UM, 1300)):
        qual = getattr(unreal.MaterialProperty, "MP_" + saida)
        era = me.get_material_property_input_node(m, qual)
        if not era and saida == "METALLIC":
            continue
        era = era or no(m, unreal.MaterialExpressionConstant3Vector, -600, y)       # a pele não tem luz própria
        if not me.connect_material_property(conta(m, MANCHAS + codigo, tipo, dict(sinal, Era=(era, "")), y), "", qual):
            raise RuntimeError("não liguei o sangue em %s do %s" % (saida, m.get_name()))


m_pano = material("M_Pano", lambda m: (do_jogador(m), que_suja(m)))
# O pano do clã e dos monges é o do montar-trajes.py, com o mapa e as contas dele.
DOS_TRAJES = open(RAIZ + "Tools/montar-trajes.py", encoding="utf-8").read()
MATERIAL, AMOSTRA = unreal.MaterialProperty, unreal.MaterialSamplerType
DO_PANO = {"Garra": {n: carregar(PERSONAGENS + "/Garra/T_Traje_" + n) for n in ("Mapas", "Relevo")}}
trama = carregar(PERSONAGENS + "/T_Trama")
exec("def amostra" + DOS_TRAJES.split("def amostra")[1].split("\ndef de_olho")[0])
m_traje = material("M_Traje", lambda m: (de_traje(m), que_suja(m)), two_sided=True)
da_pintura = PERSONAGENS + "/Sombra/T_Sombra_"
PINTADOS = {"Sombra": {n: carregar(da_pintura + n) for n in ("Cor", "Relevo")}} if biblioteca.does_asset_exist(da_pintura + "Cor") else {}
dos_corpos = [m_pano, m_traje] + ([material("M_Pintado", lambda m: (de_pintado(m), que_suja(m)), two_sided=True)] if PINTADOS else [])
for m in dos_corpos:                         # as partes arrancadas são Nanite
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NANITE)
    biblioteca.save_loaded_asset(m)
if biblioteca.does_asset_exist(PERSONAGENS + "/SP_Pele"):
    PELES = {"PeleDoRosto": [carregar(PERSONAGENS + "/Long/T_Long_Rosto" + n) for n in ("", "_Relevo")]}
    biblioteca.save_loaded_asset(material("M_Pele", lambda m: (de_pele(m), que_suja(m)), shading_model=unreal.MaterialShadingModel.MSM_SUBSURFACE_PROFILE,
                                          subsurface_profile=carregar(PERSONAGENS + "/SP_Pele")))

# ── 2. O sangue no ar ─────────────────────────────────────────────────────────────────────────────────────
RAJADA = "SpawnBurst_Instantaneous"
TIPOS = {int: "/Script/Niagara.NiagaraInt32", float: "/Script/Niagara.NiagaraFloat", tuple: "/Script/CoreUObject.Vector3f"}


def do_jogo(sistema_, **padroes):
    """As variáveis que o componente do sangue escreve em cada efeito (nome=valor de fábrica)."""
    pedir("AddUserVariables", system={"refPath": sistema_}, variablesToAdd=[
        {"name": n, "type": {"classStructOrEnum": {"refPath": TIPOS[type(v)]}},
         "defaultValue": {"struct": {"refPath": TIPOS[type(v)]}, "value": dict(zip("xyz", v)) if isinstance(v, tuple) else {"value": v}}}
        for n, v in padroes.items()])


def estouro(e, quantos, vida, tamanho, eixo, abre, rapidez, peso, freio, forca=1.0):
    """Sangue lançado num sentido (modelo DirectionalBurst, em que o cartão aponta para onde voa). `tamanho`: a menor e a maior,
    em (largura, comprimento) de cm."""
    e.por(RAJADA, Spawn_Count=quantos)
    return no_ar(e, vida, tamanho, eixo, abre, rapidez, peso, freio, forca)


def no_ar(e, vida, tamanho, eixo, abre, rapidez, peso, freio, forca=1.0):
    e.por("InitializeParticle", Lifetime_Min=vida[0], Lifetime_Max=vida[1], Sprite_Size_Min="float2(%g, %g)" % tamanho[0],
          Sprite_Size_Max="float2(%g, %g)" % tamanho[1])
    e.por("AddVelocity", Velocity_Speed=rapidez, Cone_Axis=eixo, Cone_Angle=abre)
    e.por("GravityForce", Gravity=(0.0, 0.0, peso))
    e.por("Drag", Drag=freio)
    e.por("ScaleColor", Scale_Alpha=forca)
    return e


# Cada jato é um fio: as gotas dele saem juntas, no mesmo rumo, umas mais rápidas que as outras, e o peso faz o arco. O leque
# muda a cada golpe com o lugar em que ele bateu. O X do efeito é o sentido do golpe.
QUAL = "fmod((float)Particles.UniqueID, max((float)User.Jatos, 1.0))"
SORTE = "(Engine.Owner.Position.x * 0.071 + Engine.Owner.Position.y * 0.037)"
LEQUE = "float3(1.0, 0.55 * sin(%s * 2.4 + %s), 0.34 + 0.46 * sin(%s * 4.1 + %s * 1.7))" % (QUAL, SORTE, QUAL, SORTE)
s = sistema("NS_Sangue_Jato")
do_jogo(s, Jatos=3, Intensidade=0.5, Direcao=(1.0, 0.0, 0.0), EscalaDeEfeitos=1.0)
estouro(Emissor(s, "Fios", "DirectionalBurst", m_gota), "(int)(User.Jatos * 18 * User.EscalaDeEfeitos)", (0.45, 0.95), ((3.0, 12.0), (8.0, 46.0)),
        LEQUE, 5.0, "lerp(0.22, 1.0, rand(1.0)) * (250.0 + 420.0 * User.Intensidade)", -980.0, 0.7)
estouro(Emissor(s, "Gotas", "DirectionalBurst", m_gota), "(int)(User.Jatos * 18 * User.EscalaDeEfeitos)", (0.40, 0.90), ((2.0, 3.2), (5.5, 9.0)),
        (1.0, 0.0, 0.45), 58.0, "lerp(0.15, 1.0, rand(1.0)) * (200.0 + 380.0 * User.Intensidade)", -980.0, 0.5)
estouro(Emissor(s, "Nevoa", "DirectionalBurst", m_nevoa), "(int)((2 + 2 * User.Jatos) * User.EscalaDeEfeitos)", (0.22, 0.52), ((32.0, 32.0), (90.0, 90.0)),
        (1.0, 0.0, 0.2), 35.0, "lerp(60.0, 260.0, rand(1.0)) * (0.6 + User.Intensidade)", -60.0, 4.0, 0.6)
ns_jato = fechar(s)

# O toco: bate como um coração que não sabe que acabou, cada vez mais fraco. O X do osso cortado é a direção do membro, para um
# lado ou para o outro: quem sabe é o componente, que a escreve em Direcao.
PULSO = "(exp(-0.75 * Emitter.Age) * (0.20 + 0.80 * pow(abs(sin(Emitter.Age * 4.4 + 0.9)), 3.0)))"
s = sistema("NS_Sangue_Toco")
do_jogo(s, Direcao=(1.0, 0.0, 0.0), EscalaDeEfeitos=1.0)
e = Emissor(s, "Jorro", "Fountain", m_gota).por("SpawnRate", SpawnRate="380.0 * User.EscalaDeEfeitos * %s" % PULSO)
e.por("ShapeLocation", Sphere_Radius=2.2)
e.por("InitializeParticle", Lifetime_Min=0.45, Lifetime_Max=0.95, Uniform_Sprite_Size_Min=6.0, Uniform_Sprite_Size_Max=22.0)
e.por("AddVelocity", Velocity_Speed="lerp(0.45, 1.0, rand(1.0)) * (90.0 + 520.0 * %s)" % PULSO, Cone_Axis="User.Direcao", Cone_Angle=16.0)
e.por("GravityForce", Gravity=(0.0, 0.0, -980.0)).por("Drag", Drag=0.4)
no_voo = json.dumps({"Alignment": "VelocityAligned", "Material": {"refPath": m_gota.get_path_name()}, "bCastShadows": False})
pedir("SetRendererData", renderer=ref(s, "Jorro", desenho=0), rendererData={"propertyValues": no_voo})
ns_toco = fechar(s)

# O que pinga da parte que voa, até ela cair.
s = sistema("NS_Sangue_Pingo")
do_jogo(s, EscalaDeEfeitos=1.0)
e = Emissor(s, "Pingos", "Fountain", m_gota).por("SpawnRate", SpawnRate="110.0 * User.EscalaDeEfeitos").corpo(
    (0.35, 0.80), (4.0, 14.0), 5.0, (20.0, 150.0), peso=-980.0, freio=0.4, cone=180.0)
pedir("SetRendererData", renderer=ref(s, "Pingos", desenho=0), rendererData={"propertyValues": no_voo})
ns_pingo = fechar(s)

# O corpo que o Sopro acendeu: língua curta de fogo, brasa e fumaça preta subindo do peito.
m_chama, m_brasa, m_fumaca = (carregar(EFEITOS + "/M_Sopro_" + n) for n in ("Chama", "Brasa", "Fumaca"))
NO_PEITO = "float3(lerp(-20.0, 20.0, rand(1.0)), lerp(-16.0, 16.0, rand(1.0)), lerp(70.0, 150.0, rand(1.0)))"
s = sistema("NS_Queima")
do_jogo(s, EscalaDeEfeitos=1.0)
for nome, mat, por_segundo, ficha in (
        ("Chamas", m_chama, 34, dict(vida=(0.25, 0.55), tamanho=(12.0, 34.0), raio=4.0, rapidez=(10.0, 60.0), peso=260.0, freio=1.5, cresce=(1.0, 0.35))),
        ("Brasas", m_brasa, 46, dict(vida=(0.5, 1.3), tamanho=(1.0, 2.6), raio=6.0, rapidez=(20.0, 120.0), peso=170.0, freio=1.2)),
        ("Fumaca", m_fumaca, 16, dict(vida=(0.8, 1.7), tamanho=(24.0, 52.0), raio=8.0, rapidez=(10.0, 50.0), peso=150.0, freio=1.4, cresce=(0.7, 2.0), forca=0.5))):
    e = Emissor(s, nome, "Fountain", mat).por("SpawnRate", SpawnRate="%d.0 * User.EscalaDeEfeitos" % por_segundo).corpo(cone=180.0, **ficha)
    e.por("InitializeParticle", UsePositionOffset=True, Position_Offset=NO_PEITO)
ns_queima = fechar(s)

# ── 3. As partes, cortadas do corpo vestido de cada um ────────────────────────────────────────────────────
FICHAS = json.load(open(RAIZ + "Art/Pecas/pecas.json", encoding="utf-8"))
das_malhas = unreal.get_default_object(unreal.StaticMeshEditorSubsystem)       # sem janela, o subsistema não nasce; as funções dele não guardam nada


def roupa_de(quem):
    """O material de cada encaixe da malha vestida."""
    corpo = unreal.get_default_object(carregar(LUTADORES + "/BP_" + quem).generated_class()).get_editor_property("mesh").get_editor_property("skeletal_mesh_asset")
    if not corpo or corpo.get_name() != "SK_" + quem:
        raise RuntimeError("o BP_%s ainda não está vestido: rodar o montar-trajes.py antes" % quem)
    return {str(m.get_editor_property("material_slot_name")): m.get_editor_property("material_interface") for m in corpo.get_editor_property("materials")}


def peca_do_corpo(nome, roupa, cascos=0):
    """Importa a peça cortada. Cada encaixe tem o nome que tem no corpo: é por ele que o jogo copia para a peça a roupa, a
    sujeira e a cor de quem a perdeu. `cascos`: em quantas formas cheias a física a vê."""
    malha = peca_de_fora(nome, PARTES, FICHAS[nome]["lado"])
    encaixes = list(malha.get_editor_property("static_materials"))
    for e in encaixes:
        era = str(e.get_editor_property("material_slot_name"))
        por_campos(e, material_interface={"Carne": m_carne, "Osso": m_osso}.get(era) or roupa[era])
    malha.set_editor_property("static_materials", encaixes)
    das_malhas.remove_collisions(malha)
    if cascos and not das_malhas.set_convex_decomposition_collisions(malha, cascos, 16, 100000):
        raise RuntimeError("%s ficou sem colisão" % nome)
    biblioteca.save_loaded_asset(malha, only_if_is_dirty=False)
    return malha


corte_1, corte_2, s_osso, s_arrancar, s_cai = (importar("Art/Sons/%s.wav" % n, SONS, n) for n in (
    "S_Corte_1", "S_Corte_2", "S_Osso_1", "S_Arrancar", "S_Parte_Cai"))
partes, tampas = {quem: {} for quem in DO_CLA}, {quem: {} for quem in DO_CLA}
for quem in DO_CLA:
    roupa = roupa_de(quem)
    for parte, nome, cascos in ((unreal.PDSParte.CABECA, "Cabeca", 1), (unreal.PDSParte.BRACO_ESQUERDO, "Braco_E", 3), (unreal.PDSParte.BRACO_DIREITO, "Braco_D", 3),
                                (unreal.PDSParte.PERNA_ESQUERDA, "Perna_E", 3), (unreal.PDSParte.PERNA_DIREITA, "Perna_D", 3)):
        bp, padrao = blueprint("BP_Parte_%s_%s" % (quem, nome), PARTES, unreal.PDSParteArrancada)
        por_campos(padrao, material_da_mancha=m_respingo, som_da_batida=s_cai)
        por_campos(padrao.get_editor_property("malha"), static_mesh=peca_do_corpo("SM_%s_%s" % (quem, nome), roupa, cascos))
        por_campos(padrao.get_editor_property("pingo"), asset=ns_pingo)
        guardar(bp)
        partes[quem][parte], tampas[quem][parte] = bp.generated_class(), peca_do_corpo("SM_Toco_%s_%s" % (quem, nome), roupa)

# ── 4. Quem sangra ────────────────────────────────────────────────────────────────────────────────────────
for quem in (*DO_CLA, "Long", "Shen"):         # os monges sangram, mas não perdem parte
    bp = carregar(LUTADORES + "/BP_" + quem)
    padrao = unreal.get_default_object(bp.generated_class())
    por_campos(padrao.get_editor_property("sangue"), efeito_do_jato=ns_jato, efeito_do_toco=ns_toco, efeito_da_queima=ns_queima,
               material_do_respingo=m_respingo, material_da_poca=m_poca, partes=partes.get(quem, {}), tampas=tampas.get(quem, {}), som_do_corte=s_arrancar)
    por_campos(padrao.get_editor_property("som"), impacto_de_corte=[corte_1, corte_2], osso=[s_osso])
    guardar(bp)

unreal.log("[PC-11] Sangue e desmembramento montados: %d partes, %d tampas." % (sum(map(len, partes.values())), sum(map(len, tampas.values()))))

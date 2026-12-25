# PUNHOS DE SHAOLIN — monta o Sopro do Dragão do PC-04: materiais, Niagara, sons, projétil e o gesto do Long.
# Roda dentro do editor, sem janela (o plugin extra é só para copiar dois sons da Epic):
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc04.py -EnablePlugins=NetworkPredictionExtras
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Efeitos/    M_Sopro_* (materiais), NS_SoproDoDragao (voo), NS_SoproImpacto (estouro), NS_SoproCarga (mãos),
#               BP_SoproDoDragao (o projétil)
#   Animacoes/  A_Long_Sopro e AM_Long_Sopro (junta o chi na cintura e empurra as duas mãos; provisória)
#   Sons/       S_Sopro_Disparo e S_Sopro_Impacto
# O fogo é nosso: chama por conta (ruído no material), duas línguas enroladas em volta do miolo, como bigodes de dragão.
import json
import os

import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"
# As contas de pose são as do PC-03 (tudo antes da seção 1 daquele script são funções).
exec(open(PASTA + "montar-pc03-poses.py", encoding="utf-8").read().split("# ── 1. As poses")[0])

SONS = "/Game/PunhosDeShaolin/Sons"
MODELOS = "/Niagara/DefaultAssets/Templates/Emitters/"
me = unreal.MaterialEditingLibrary

# Os Niagara são refeitos do zero. Apagar o arquivo antes de a Unreal o carregar: o delete_asset dela derruba o commandlet.
for velho in ("NS_SoproDoDragao", "NS_SoproImpacto", "NS_SoproCarga"):
    arquivo = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()) + "PunhosDeShaolin/Efeitos/%s.uasset" % velho
    if os.path.exists(arquivo):
        os.remove(arquivo)

# ── 1. Materiais ──────────────────────────────────────────────────────────────────────────────────────────
RUIDO = """
struct Ruido {
  float h(float2 p) { return frac(sin(dot(p, float2(127.1, 311.7))) * 43758.5453); }
  float n(float2 p) { float2 i = floor(p), f = frac(p); f = f * f * (3 - 2 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); }
  float f(float2 p) { return n(p) * 0.55 + n(p * 2.1 + 7) * 0.3 + n(p * 4.3 + 19) * 0.15; }
} s;
float r = length(UV * 2 - 1);
float m = saturate(1 - r);
float n = s.f(UV * 3.2 + float2(Sorte * 37, Sorte * 91 + Tempo * 1.6));
"""
# A chama se rasga pelas bordas enquanto envelhece e esfria: amarelo claro, laranja, vermelho escuro.
CHAMA = RUIDO + """
float a = smoothstep(Idade * 0.75 + 0.18, Idade * 0.75 + 0.62, m * 1.1 + (n - 0.5) * 0.95) * smoothstep(0, 0.12, m);
float q = saturate(a * (1.15 - Idade));
float3 c = lerp(float3(0.55, 0.035, 0.004), float3(1, 0.2, 0.02), smoothstep(0.1, 0.5, q));
c = lerp(c, float3(1, 0.55, 0.16), smoothstep(0.62, 1, q));
return c * a * lerp(0.3, 0.85, q * q) * Forca;
"""
BRASA = "float m = saturate(1 - length(UV * 2 - 1)); return float3(1, 0.3, 0.05) * m * m * 45 * (1 - Idade * Idade) * Forca;"
CLARAO = "float m = saturate(1 - length(UV * 2 - 1)); return float3(1, 0.5, 0.18) * m * m * m * 7 * (1 - Idade) * Forca;"
FUMACA = RUIDO + "return smoothstep(0.12, 0.75, m * 1.2 + (n - 0.5) * 0.9) * m * sin(3.14159 * saturate(Idade)) * 0.42 * Forca;"
CALOR = RUIDO + "float o = s.f(UV * 3.2 + float2(Sorte * 91, 7 - Tempo * 1.6)); return float2(n - 0.5, o - 0.5) * m * (1 - Idade) * 0.09 * Forca;"
QUEIMADO = """
struct Ruido { float h(float2 p) { return frac(sin(dot(p, float2(127.1, 311.7))) * 43758.5453); }
  float n(float2 p) { float2 i = floor(p), f = frac(p); f = f * f * (3 - 2 * f);
    return lerp(lerp(h(i), h(i + float2(1, 0)), f.x), lerp(h(i + float2(0, 1)), h(i + float2(1, 1)), f.x), f.y); } } s;
float m = saturate(1 - length(UV * 2 - 1));
float n = s.n(UV * 7) * 0.6 + s.n(UV * 17) * 0.4;
return smoothstep(0.25, 0.7, m * 1.1 + (n - 0.5) * 0.7);
"""


def no(mat, classe, x, y, **props):
    e = me.create_material_expression(mat, classe, x, y)
    for k, v in props.items():
        e.set_editor_property(k, v)
    return e


def conta(mat, codigo, saida, entradas, y):
    """Um nó de HLSL com essas entradas {nome: (expressão, pino)}."""
    c = no(mat, unreal.MaterialExpressionCustom, -300, y, code=codigo, output_type=saida)
    lista = []
    for nome in entradas:
        i = unreal.CustomInput()
        i.set_editor_property("input_name", nome)
        lista.append(i)
    c.set_editor_property("inputs", lista)
    for nome, (expr, pino) in entradas.items():
        if not me.connect_material_expressions(expr, pino, c, nome):
            raise RuntimeError("não liguei %s em %s" % (nome, mat.get_name()))
    return c


def material(nome, montar, **props):
    m = criar(nome, EFEITOS, unreal.Material, unreal.MaterialFactoryNew())
    me.delete_all_material_expressions(m)
    for k, v in props.items():
        m.set_editor_property(k, v)
    montar(m)
    me.recompile_material(m)
    biblioteca.save_loaded_asset(m)
    return m


def perto_some(m, expr, distancia, y):
    """Esmaece onde a partícula encosta no chão ou no corpo: sem isto, o cartão da partícula corta reto."""
    fundo = no(m, unreal.MaterialExpressionDepthFade, -300, y + 300, opacity_default=1.0, fade_distance_default=distancia)
    vezes_ = no(m, unreal.MaterialExpressionMultiply, -80, y)
    me.connect_material_expressions(expr, "", vezes_, "A")
    me.connect_material_expressions(fundo, "", vezes_, "B")
    return vezes_


def da_particula(m):
    return {"UV": (no(m, unreal.MaterialExpressionTextureCoordinate, -700, 0), ""),
            "Idade": (no(m, unreal.MaterialExpressionParticleRelativeTime, -700, 120), ""),
            "Sorte": (no(m, unreal.MaterialExpressionParticleRandom, -700, 200), ""),
            "Tempo": (no(m, unreal.MaterialExpressionTime, -700, 280), ""),
            "Forca": (no(m, unreal.MaterialExpressionParticleColor, -700, 360), "A")}


UM, DOIS, TRES = (getattr(unreal.CustomMaterialOutputType, "CMOT_FLOAT%d" % n) for n in (1, 2, 3))


def de_luz(codigo, distancia):
    def montar(m):
        me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
        me.connect_material_property(perto_some(m, conta(m, codigo, TRES, da_particula(m), 0), distancia, 0), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    return montar


def de_fumaca(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
    cor = no(m, unreal.MaterialExpressionConstant3Vector, -300, -200, constant=unreal.LinearColor(0.05, 0.043, 0.04, 1))
    me.connect_material_property(cor, "", unreal.MaterialProperty.MP_BASE_COLOR)
    me.connect_material_property(perto_some(m, conta(m, FUMACA, UM, da_particula(m), 0), 40.0, 0), "", unreal.MaterialProperty.MP_OPACITY)


def de_calor(m):
    """O ar treme atrás do fogo: só desvia o que está por trás, sem cor própria."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
    quase_nada = no(m, unreal.MaterialExpressionConstant, -300, -80, r=0.001)
    me.connect_material_property(quase_nada, "", unreal.MaterialProperty.MP_OPACITY)
    me.connect_material_property(conta(m, CALOR, DOIS, da_particula(m), 0), "", unreal.MaterialProperty.MP_REFRACTION)


def de_queimado(m):
    preto = no(m, unreal.MaterialExpressionConstant3Vector, -300, -200, constant=unreal.LinearColor(0.004, 0.003, 0.003, 1))
    aspero = no(m, unreal.MaterialExpressionConstant, -300, -80, r=0.95)
    forma = conta(m, QUEIMADO, UM, {"UV": (no(m, unreal.MaterialExpressionTextureCoordinate, -700, 0), "")}, 0)
    some = no(m, unreal.MaterialExpressionDecalLifetimeOpacity, -300, 200)
    vezes_ = no(m, unreal.MaterialExpressionMultiply, -100, 100)
    me.connect_material_expressions(forma, "", vezes_, "A")
    me.connect_material_expressions(some, "", vezes_, "B")
    me.connect_material_property(preto, "", unreal.MaterialProperty.MP_BASE_COLOR)
    me.connect_material_property(aspero, "", unreal.MaterialProperty.MP_ROUGHNESS)
    me.connect_material_property(vezes_, "", unreal.MaterialProperty.MP_OPACITY)


ADITIVO = dict(blend_mode=unreal.BlendMode.BLEND_ADDITIVE, shading_model=unreal.MaterialShadingModel.MSM_UNLIT)
m_chama = material("M_Sopro_Chama", de_luz(CHAMA, 18.0), **ADITIVO)
m_brasa = material("M_Sopro_Brasa", de_luz(BRASA, 3.0), **ADITIVO)
m_clarao = material("M_Sopro_Clarao", de_luz(CLARAO, 120.0), **ADITIVO)
m_fumaca = material("M_Sopro_Fumaca", de_fumaca, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT,
                    translucency_lighting_mode=unreal.TranslucencyLightingMode.TLM_VOLUMETRIC_NON_DIRECTIONAL)
m_calor = material("M_Sopro_Calor", de_calor, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT,
                   shading_model=unreal.MaterialShadingModel.MSM_UNLIT, refraction_method=unreal.RefractionMode.RM_2D_OFFSET)
m_queimado = material("M_Sopro_Queimado", de_queimado, material_domain=unreal.MaterialDomain.MD_DEFERRED_DECAL,
                      blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT)

# ── 2. Niagara, pela ferramenta de JSON da Unreal 5.8 ─────────────────────────────────────────────────────
FERRAMENTA = "NiagaraToolsets.NiagaraToolset_System"
ESTRUTURA = {"float": "/Script/Niagara.NiagaraFloat", "int": "/Script/Niagara.NiagaraInt32",
             "bool": "/Script/Niagara.NiagaraBool", "vec": "/Script/CoreUObject.Vector3f",
             "hlsl": "/Script/NiagaraEditor.NiagaraExt_StackInputData_HlslExpression"}


def pedir(funcao, **dados):
    r = unreal.ToolsetRegistry.execute_tool(FERRAMENTA, funcao, json.dumps(dados))
    erro = str(r.get_editor_property("error"))
    if erro:
        raise RuntimeError("%s(%s): %s" % (funcao, json.dumps(dados)[:300], erro[:900]))
    valor = r.get_editor_property("value")
    return json.loads(valor).get("returnValue") if valor else None


def ref(sistema, emissor="", pilha="", modulo="", desenho=-1, entrada=()):
    return {"system": {"refPath": sistema}, "emitterName": emissor, "scriptName": pilha, "moduleName": modulo,
            "rendererIndex": desenho, "inputNameStack": list(entrada)}


class Emissor:
    def __init__(self, sistema, nome, modelo, mat, no_dono=False):
        self.s, self.nome = sistema, nome
        self.topo = pedir("AddEmitter", system={"refPath": sistema}, templateEmitter={"refPath": MODELOS + modelo + "." + modelo},
                          emitterName=nome)
        pedir("SetEmitterData", emitter=ref(sistema, nome), emitterData={"propertyValues": json.dumps({"bLocalSpace": no_dono})})
        pedir("SetRendererData", renderer=ref(sistema, nome, desenho=0), rendererData={"propertyValues": json.dumps(
            {"Material": {"refPath": mat.get_path_name()}, "bCastShadows": False})})

    def modulo(self, pilha, script):
        t = pedir("AddModule", moduleLocationRef=ref(self.s, self.nome, pilha), moduleAsset={"refPath": script})
        self.topo[pilha[0].lower() + pilha[1:]]["modules"].append(t)
        return t["moduleName"]   # o modelo pode já ter um igual: o novo ganha outro nome

    def por(self, modulo, **entradas):
        """por("Drag", Drag=1.5): o módulo é achado pelo nome; `_` no nome da entrada vale espaço."""
        for chave in ("emitterUpdateScript", "particleSpawnScript", "particleUpdateScript"):
            for m in self.topo[chave]["modules"]:
                if m["moduleName"] == modulo:
                    for nome, valor in entradas.items():
                        tipo = ("bool" if isinstance(valor, bool) else "hlsl" if isinstance(valor, str)
                                else "vec" if isinstance(valor, tuple) else "int" if isinstance(valor, int) else "float")
                        v = ({"hlslExpression": valor} if tipo == "hlsl" else dict(zip("xyz", valor)) if tipo == "vec"
                             else {"value": -1 if valor is True else 0 if valor is False else valor})
                        pedir("SetStackInputData", stackInputRef=ref(self.s, self.nome, self.topo[chave]["scriptName"], modulo,
                                                                     entrada=(nome.replace("_", " "),)),
                              inputData={"struct": {"refPath": ESTRUTURA[tipo]}, "value": v})
                    return self
        raise RuntimeError("%s não tem o módulo %s; tem %s" % (self.nome, modulo, [
            m["moduleName"] for c in ("emitterUpdateScript", "particleSpawnScript", "particleUpdateScript")
            for m in self.topo[c]["modules"]]))

    def corpo(self, vida, tamanho, raio, rapidez, cone=None, peso=0.0, freio=0.0, cresce=None, forca=1.0):
        """vida e tamanho (cm) são faixas; o cone (só nos modelos em fluxo) abre em volta do eixo para trás (-X)."""
        if cone is None and any(m["moduleName"] == "SpawnRate" for m in self.topo["emitterUpdateScript"]["modules"]):
            cone = 180.0
        self.por("InitializeParticle", Lifetime_Min=vida[0], Lifetime_Max=vida[1], Uniform_Sprite_Size_Min=tamanho[0],
                 Uniform_Sprite_Size_Max=tamanho[1])
        self.por("ShapeLocation", Sphere_Radius=raio)
        self.por("AddVelocity", Velocity_Speed="lerp(%.1f, %.1f, rand(1.0))" % rapidez)
        if cone:
            self.por("AddVelocity", Cone_Axis=(-1.0, 0.0, 0.0), Cone_Angle=cone)
        self.por("GravityForce", Gravity=(0.0, 0.0, peso))
        self.por("Drag", Drag=freio)
        self.por("ScaleColor", Scale_Alpha=forca)
        if cresce:
            nome = self.modulo("ParticleUpdateScript", "/Niagara/Modules/Update/Size/ScaleSpriteSize.ScaleSpriteSize")
            # A curva de fábrica vai de 0 a 1: presa no fim dela (1), quem manda é a escala.
            self.por(nome, Uniform_Curve_Index=1.0,
                     Uniform_Curve_Scale="lerp(%.2f, %.2f, Particles.NormalizedAge)" % cresce)
        return self


def sistema(nome):
    caminho = EFEITOS + "/" + nome
    pedir("CreateNiagaraSystem", assetName=nome, assetPath=EFEITOS, templateSystem=None)
    return caminho + "." + nome


def degrau(de, ate, x):
    """O smoothstep por extenso: nas partículas de CPU a engine não tem o dela."""
    t = "saturate((%s - %s) / (%s - %s))" % (x, de, ate, de)
    return "(%s * %s * (3.0 - 2.0 * %s))" % (t, t, t)


def fechar(caminho):
    """Salva e confere: um efeito com uma conta que a engine não compila fica no jogo sem nunca ligar, e sem avisar."""
    s = unreal.load_asset(caminho)
    biblioteca.save_loaded_asset(s)
    estado = pedir("GetSystemCompileState", system={"refPath": caminho})
    if not estado or estado["bIsCompiling"] or estado["bHasErrors"]:
        raise RuntimeError("%s não compilou: %s" % (caminho.split(".")[-1], [
            (p["emitterName"], a["message"][-300:]) for p in (estado or {}).get("scripts", ()) for a in p["compileEvents"] if a["severity"] == "Error"]))
    return s


# Em voo: 1600 cm/s, então 0,25 s de vida já é uma cauda de 4 m.
s = sistema("NS_SoproDoDragao")
Emissor(s, "Miolo", "Fountain", m_chama, no_dono=True).por("SpawnRate", SpawnRate=70.0).corpo(
    (0.10, 0.18), (60.0, 95.0), 8.0, (60.0, 220.0), cone=25.0, cresce=(1.0, 0.6), forca=1.3)
Emissor(s, "Cauda", "Fountain", m_chama).por("SpawnRate", SpawnRate=230.0).corpo(
    (0.12, 0.34), (45.0, 90.0), 16.0, (0.0, 120.0), peso=260.0, cresce=(1.0, 0.35))
for n, lado in enumerate(("0.0", "3.14159")):
    volta = "Emitter.Age * 26.0 + " + lado
    Emissor(s, "Lingua%d" % (n + 1), "Fountain", m_chama).por("SpawnRate", SpawnRate=240.0).corpo(
        (0.18, 0.42), (16.0, 30.0), 4.0, (0.0, 40.0), peso=120.0, cresce=(1.0, 0.25), forca=1.2).por(
        "InitializeParticle", UsePositionOffset=True, Position_Offset="float3(0.0, cos(%s) * 46.0, sin(%s) * 46.0)" % (volta, volta))
Emissor(s, "Fumaca", "Fountain", m_fumaca).por("SpawnRate", SpawnRate=55.0).corpo(
    (0.5, 0.95), (45.0, 80.0), 14.0, (0.0, 60.0), peso=180.0, freio=1.0, cresce=(0.7, 2.1))
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=130.0).corpo(
    (0.3, 0.9), (2.0, 5.0), 24.0, (60.0, 320.0), peso=-420.0, freio=1.6)
Emissor(s, "Calor", "Fountain", m_calor).por("SpawnRate", SpawnRate=30.0).corpo(
    (0.25, 0.5), (110.0, 170.0), 10.0, (0.0, 40.0), peso=120.0, cresce=(0.8, 1.3))
ns_voo = fechar(s)

# No impacto: um clarão de um piscar, a bola que se rasga, a fumaça que sobe e as brasas que caem.
s = sistema("NS_SoproImpacto")
RAJADA = "SpawnBurst_Instantaneous"
Emissor(s, "Clarao", "OmnidirectionalBurst", m_clarao).por(RAJADA, Spawn_Count=1).corpo((0.12, 0.14), (380.0, 420.0), 1.0, (0.0, 1.0))
Emissor(s, "Bola", "OmnidirectionalBurst", m_chama).por(RAJADA, Spawn_Count=46).corpo(
    (0.22, 0.6), (70.0, 150.0), 24.0, (80.0, 520.0), peso=320.0, freio=3.0, cresce=(0.8, 1.5), forca=1.2)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=16).corpo(
    (0.9, 1.7), (90.0, 150.0), 40.0, (40.0, 220.0), peso=160.0, freio=2.0, cresce=(0.7, 2.0))
Emissor(s, "Brasas", "OmnidirectionalBurst", m_brasa).por(RAJADA, Spawn_Count=85).corpo(
    (0.5, 1.5), (2.5, 6.0), 14.0, (250.0, 950.0), peso=-820.0, freio=1.2)
ns_estouro = fechar(s)

# Na carga (0,22 s até o disparo): o fogo se junta entre as mãos.
s = sistema("NS_SoproCarga")
Emissor(s, "Junta", "OmnidirectionalBurst", m_chama, no_dono=True).por(RAJADA, Spawn_Count=22).corpo(
    (0.14, 0.30), (14.0, 34.0), 6.0, (0.0, 50.0), peso=120.0, cresce=(0.5, 1.3), forca=1.1)
Emissor(s, "Brasas", "OmnidirectionalBurst", m_brasa).por(RAJADA, Spawn_Count=18).corpo(
    (0.2, 0.5), (1.5, 3.5), 14.0, (40.0, 200.0), peso=160.0, freio=1.5)
ns_carga = fechar(s)

# ── 3. Sons da Epic (plugin NetworkPredictionExtras) ──────────────────────────────────────────────────────
sons = {}
for nome, fonte in (("S_Sopro_Disparo", "SFX_Missle_Ignite_01"), ("S_Sopro_Impacto", "SFX_Flame_01")):
    if not biblioteca.does_asset_exist(SONS + "/" + nome):
        unreal.log("copiando " + fonte)
        if not biblioteca.duplicate_asset("/NetworkPredictionExtras/Audio/" + fonte, SONS + "/" + nome):
            raise RuntimeError("não copiei " + fonte)
        biblioteca.save_asset(SONS + "/" + nome)
    sons[nome] = carregar(SONS + "/" + nome)

# ── 4. O projétil ─────────────────────────────────────────────────────────────────────────────────────────
fabrica = unreal.BlueprintFactory()
fabrica.set_editor_property("parent_class", unreal.PDSProjetil)
bp = criar("BP_SoproDoDragao", EFEITOS, unreal.Blueprint, fabrica)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
padrao = unreal.get_default_object(bp.generated_class())
padrao.get_editor_property("efeito").set_editor_property("asset", ns_voo)
padrao.get_editor_property("luz").set_editor_property("attenuation_radius", 1100.0)
for campo, valor in (("efeito_de_impacto", ns_estouro), ("som_de_disparo", sons["S_Sopro_Disparo"]),
                     ("som_de_impacto", sons["S_Sopro_Impacto"]), ("marca_no_chao", m_queimado), ("raio_da_marca", 110.0),
                     ("luz_com_sombra", True), ("tremeluzir", 0.35)):
    padrao.set_editor_property(campo, valor)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
biblioteca.save_loaded_asset(bp)

# ── 5. O gesto: junta na cintura e empurra as duas mãos ───────────────────────────────────────────────────
CORRENTE = ["pelvis", "spine_01", "spine_02", "spine_03", "spine_04", "spine_05"]


def no_corpo(pose, osso, lado):
    """(posição, rotação) do osso do braço no espaço do corpo: o rosto olha para +Y e a esquerda é +X."""
    p, r = (0.0, 0.0, 0.0), (0.0, 0.0, 0.0, 1.0)
    for o in CORRENTE + [b + lado for b in ("clavicle_", "upperarm_", "lowerarm_", "hand_", "middle_metacarpal_", "middle_01_")]:
        po, ro = pose[o]
        p, r = tuple(x + y for x, y in zip(p, girar(r, po))), vezes(r, ro)
        if o == osso:
            return p, r
    raise KeyError(osso)


def apontar(pose, osso, filho, lado, direcao):
    """Gira `osso` para o filho ficar nessa direção do corpo."""
    a, r = no_corpo(pose, osso + lado, lado)
    b, _ = no_corpo(pose, filho + lado, lado)
    de = tuple(y - x for x, y in zip(a, b))
    n1, n2 = math.sqrt(sum(x * x for x in de)), math.sqrt(sum(x * x for x in direcao))
    u, v = [x / n1 for x in de], [x / n2 for x in direcao]
    eixo = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
    w = 1.0 + sum(x * y for x, y in zip(u, v))
    n = math.sqrt(sum(x * x for x in eixo) + w * w)
    volta = tuple(x / n for x in eixo) + (w / n,)
    pai = vezes(r, tuple(-x for x in pose[osso + lado][1][:3]) + (pose[osso + lado][1][3],))
    inverso = tuple(-x for x in pai[:3]) + (pai[3],)
    nova = dict(pose)
    nova[osso + lado] = (pose[osso + lado][0], vezes(inverso, vezes(volta, r)))
    return nova


def bracos(pose, ombro, antebraco, mao):
    """Cada direção vale para o braço esquerdo; o direito usa o X espelhado (ou o par (esquerdo, direito))."""
    for n, lado in enumerate("lr"):
        for osso, filho, d in (("upperarm_", "lowerarm_", ombro), ("lowerarm_", "hand_", antebraco), ("hand_", "middle_01_", mao)):
            d = d[n] if isinstance(d[0], tuple) else (d if lado == "l" else (-d[0], d[1], d[2]))
            pose = apontar(pose, osso, filho, lado, d)
    return pose


def tronco(pose, girado, curvado):
    """Torce o tronco (graus, + para a esquerda) e o curva para a frente."""
    for osso in ("spine_01", "spine_02", "spine_03"):
        pose = torcer(pose, osso, (1, 0, 0), girado / 3)
        pose = torcer(pose, osso, (0, 0, 1), curvado / 3)
    return pose


base = pose_de("/Rifle/MF_Rifle_Idle_ADS", 0.0)
em_pe = pose_de("/Unarmed/MM_Idle", 0.0)
# As duas mãos no lado direito da cintura, cotovelos para trás; depois os braços esticados, palmas para a frente.
junta = bracos(tronco(base, -30.0, 6.0), ((0.05, 0.25, -0.95), (-0.45, -0.55, -0.75)), ((-0.85, 0.35, -0.2), (0.1, 0.95, -0.1)),
               ((-0.7, 0.6, 0.3), (0.2, 0.8, 0.5)))
solta = bracos(tronco(base, 0.0, 14.0), (-0.12, 0.97, 0.02), (-0.18, 0.97, 0.06), (-0.05, 0.35, 0.93))
QUADROS = [(0.0, em_pe), (0.10, junta), (0.17, junta), (0.225, solta), (0.42, solta), (0.62, em_pe)]


def gesto(t):
    agora = t * QUADROS[-1][0]
    for (t0, a), (t1, b) in zip(QUADROS, QUADROS[1:]):
        if agora <= t1 + 1e-6:
            return entre(a, b, suave((agora - t0) / (t1 - t0)))
    return QUADROS[-1][1]


QPS = 60   # o empurrão dura 0,055 s: a 30 quadros ele sumia
sopro = montagem("AM_Long_Sopro", gravar("A_Long_Sopro", 0.62, gesto), 0.04, 0.12, False)

# ── 6. No Long ────────────────────────────────────────────────────────────────────────────────────────────
bp_long = carregar(LUTADORES + "/BP_Long")
combate = unreal.get_default_object(bp_long.generated_class()).get_editor_property("combate")
montagens = dict(combate.get_editor_property("montagens"))
montagens["especial"] = sopro
combate.set_editor_property("montagens", montagens)
combate.set_editor_property("projeteis", {"fogo": bp.generated_class()})
combate.set_editor_property("osso_do_projetil", "hand_r")
combate.set_editor_property("carga_do_golpe", {"especial": ns_carga})
unreal.BlueprintEditorLibrary.compile_blueprint(bp_long)
biblioteca.save_loaded_asset(bp_long)

unreal.log_warning("[PC-04] Sopro montado.")

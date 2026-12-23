# PUNHOS DE SHAOLIN — monta o pátio do PC-02: noite, névoa, lanternas e pedra molhada, com peças provisórias.
# Roda dentro do editor, sem janela (escrito na nuvem, sem a Unreal: a primeira rodada é a do PC):
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc02-patio.py
# Cria Content/PunhosDeShaolin/Patio/ (materiais) e Mapas/L_PatioNoite. O que já existe não é tocado: para montar de
# novo, apague esses assets no editor.
# A geometria são blocos com a etiqueta "PC02_Trocar": dão a escala e a composição, e saem quando entrar o kit
# escaneado. A luz, a névoa, a exposição e a câmera (etiqueta "PC02_Luz") são para ficar.
# A câmera do jogo olha para -Y: o templo fica em Y negativo, e o Long anda ao longo de X.
import random

import unreal

PATIO = "/Game/PunhosDeShaolin/Patio"
MAPA = "/Game/PunhosDeShaolin/Mapas/L_PatioNoite"
TEXTURAS = PATIO + "/Texturas/"   # do City Sample da Epic (docs/licencas.csv), só no repositório de arte
LONG = "/Game/PunhosDeShaolin/Lutadores/BP_Long"
CUBO, CILINDRO, ESFERA = ("/Engine/BasicShapes/" + f for f in ("Cube", "Cylinder", "Sphere"))   # 100 cm de lado

biblioteca = unreal.EditorAssetLibrary
ferramentas = unreal.AssetToolsHelpers.get_asset_tools()
me = unreal.MaterialEditingLibrary
sorte = random.Random(2)   # sempre o mesmo pátio
falhas = []


def avisar(texto):
    unreal.log_warning("[PC-02] " + texto)
    falhas.append(texto)


def por(obj, **props):
    for nome, valor in props.items():
        try:
            obj.set_editor_property(nome, valor)
        except Exception as erro:
            avisar("%s.%s: %s" % (type(obj).__name__, nome, erro))


# ── 1. Materiais ──────────────────────────────────────────────────────────────────────────────────────────
def no(mat, classe, x, y, **props):
    n = me.create_material_expression(mat, classe, x, y)
    por(n, **props)
    return n


def ligar(de, para, entrada, saida=""):
    if not me.connect_material_expressions(de, saida, para, entrada):
        avisar("não liguei %s em %s.%s" % (type(de).__name__, type(para).__name__, entrada))


def sair(de, propriedade):
    if not me.connect_material_property(de, "", propriedade):
        avisar("não liguei %s em %s" % (type(de).__name__, propriedade))


def material(nome, montar, **props):
    caminho = PATIO + "/" + nome
    if biblioteca.does_asset_exist(caminho):
        return unreal.load_asset(caminho)
    mat = ferramentas.create_asset(nome, PATIO, unreal.Material, unreal.MaterialFactoryNew())
    if not mat:
        avisar("não criei " + caminho)
        return None
    por(mat, **props)
    montar(mat)
    me.recompile_material(mat)
    biblioteca.save_loaded_asset(mat)
    return mat


def textura(mat, nome, uv, x, y, tipo):
    n = no(mat, unreal.MaterialExpressionTextureSample, x, y, texture=unreal.load_asset(TEXTURAS + nome),
           sampler_type=getattr(unreal.MaterialSamplerType, "SAMPLERTYPE_VIRTUAL_" + tipo))
    ligar(uv, n, "UVs")
    return n


def pedra(cor, normal, lado, tom, seco, molhado, corte_da_poca):
    """Pedra escaneada que escurece e vira espelho nas poças. O mundo dá a medida da textura (`lado`, em cm), então os
    blocos esticados não a esticam: por cima vale o plano XY e, nas paredes, a altura. `corte_da_poca`: quanto maior, menos
    água (a poça só existe no que olha para cima)."""
    def montar(mat):
        onde = no(mat, unreal.MaterialExpressionWorldPosition, -1700, 0)
        cima_uv = no(mat, unreal.MaterialExpressionComponentMask, -1500, -100, r=True, g=True, b=False, a=False)
        # Nas paredes, X + Y serve às viradas para a câmera e às dos lados, sem esticar nenhuma.
        ao_longo = [no(mat, unreal.MaterialExpressionComponentMask, -1600, 100 + 60 * k, r=k == 0, g=k == 1, b=k == 2, a=False)
                    for k in range(3)]
        for eixo in ao_longo:
            ligar(onde, eixo, "")
        soma = no(mat, unreal.MaterialExpressionAdd, -1500, 100)
        ligar(ao_longo[0], soma, "A")
        ligar(ao_longo[1], soma, "B")
        frente_uv = no(mat, unreal.MaterialExpressionAppendVector, -1400, 100)
        ligar(soma, frente_uv, "A")
        ligar(ao_longo[2], frente_uv, "B")
        ligar(onde, cima_uv, "")
        olha = no(mat, unreal.MaterialExpressionVertexNormalWS, -1700, 300)
        z = no(mat, unreal.MaterialExpressionComponentMask, -1500, 300, r=False, g=False, b=True, a=False)
        ligar(olha, z, "")
        firme = no(mat, unreal.MaterialExpressionMultiply, -1350, 300, const_b=1.4)
        ligar(z, firme, "A")
        em_cima = no(mat, unreal.MaterialExpressionSaturate, -1200, 300)
        ligar(firme, em_cima, "")
        plano = no(mat, unreal.MaterialExpressionLinearInterpolate, -1300, 0)
        ligar(frente_uv, plano, "A")
        ligar(cima_uv, plano, "B")
        ligar(em_cima, plano, "Alpha")
        uv = no(mat, unreal.MaterialExpressionDivide, -1150, 0, const_b=lado)
        ligar(plano, uv, "A")
        # A poça tem outra escala, para não repetir junto com a pedra.
        uv_agua = no(mat, unreal.MaterialExpressionDivide, -1150, 150, const_b=1150.0)
        ligar(cima_uv, uv_agua, "A")
        mapa = textura(mat, "T_Puddles_4k", uv_agua, -950, 150, "ALPHA")
        sobra = no(mat, unreal.MaterialExpressionSubtract, -750, 150, const_b=corte_da_poca)
        ligar(mapa, sobra, "A", "R")
        borda = no(mat, unreal.MaterialExpressionMultiply, -620, 150, const_b=5.0)
        ligar(sobra, borda, "A")
        cheia = no(mat, unreal.MaterialExpressionSaturate, -500, 150)
        ligar(borda, cheia, "")
        agua = no(mat, unreal.MaterialExpressionMultiply, -380, 200)
        ligar(cheia, agua, "A")
        ligar(em_cima, agua, "B")
        # Cor: a do escaneamento, no tom pedido; a pedra molhada é mais escura que a seca.
        base = textura(mat, cor, uv, -950, -300, "COLOR")
        tinta = no(mat, unreal.MaterialExpressionConstant3Vector, -950, -500, constant=unreal.LinearColor(*tom, 1))
        tingida = no(mat, unreal.MaterialExpressionMultiply, -650, -350)
        ligar(base, tingida, "A", "RGB")
        ligar(tinta, tingida, "B")
        sombra = no(mat, unreal.MaterialExpressionLinearInterpolate, -300, 0, const_a=1.0, const_b=0.4)
        ligar(agua, sombra, "Alpha")
        final = no(mat, unreal.MaterialExpressionMultiply, -150, -200)
        ligar(tingida, final, "A")
        ligar(sombra, final, "B")
        sair(final, unreal.MaterialProperty.MP_BASE_COLOR)
        brilho = no(mat, unreal.MaterialExpressionLinearInterpolate, -300, 300, const_a=seco, const_b=molhado)
        ligar(agua, brilho, "Alpha")
        sair(brilho, unreal.MaterialProperty.MP_ROUGHNESS)
        # Relevo: some debaixo da água, que é lisa.
        relevo = textura(mat, normal, uv, -950, 500, "NORMAL")
        reto = no(mat, unreal.MaterialExpressionConstant3Vector, -650, 650, constant=unreal.LinearColor(0, 0, 1, 1))
        n = no(mat, unreal.MaterialExpressionLinearInterpolate, -300, 500)
        ligar(relevo, n, "A", "RGB")
        ligar(reto, n, "B")
        ligar(agua, n, "Alpha")
        sair(n, unreal.MaterialProperty.MP_NORMAL)
    return montar


def liso(cor, aspereza, brilho=None, metal=0.0):
    def montar(mat):
        c = no(mat, unreal.MaterialExpressionConstant3Vector, -400, -100, constant=unreal.LinearColor(*cor, 1))
        sair(c, unreal.MaterialProperty.MP_BASE_COLOR)
        r = no(mat, unreal.MaterialExpressionConstant, -400, 100, r=aspereza)
        sair(r, unreal.MaterialProperty.MP_ROUGHNESS)
        if metal:
            sair(no(mat, unreal.MaterialExpressionConstant, -400, 175, r=metal), unreal.MaterialProperty.MP_METALLIC)
        if brilho:
            e = no(mat, unreal.MaterialExpressionConstant3Vector, -400, 250, constant=unreal.LinearColor(*brilho, 1))
            sair(e, unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    return montar


def tremula(mat):
    """Função de luz do fogo: três senos fora de passo, entre 0,7 e 1, sem repetir à vista."""
    soma = None
    for i, (periodo, peso) in enumerate([(0.83, 0.07), (0.31, 0.05), (0.13, 0.03)]):
        tempo = no(mat, unreal.MaterialExpressionTime, -1000, i * 150)
        onda = no(mat, unreal.MaterialExpressionSine, -800, i * 150, period=periodo)
        ligar(tempo, onda, "")
        parte = no(mat, unreal.MaterialExpressionMultiply, -600, i * 150, const_b=peso)
        ligar(onda, parte, "A")
        if soma:
            junta = no(mat, unreal.MaterialExpressionAdd, -400, i * 150)
            ligar(soma, junta, "A")
            ligar(parte, junta, "B")
            soma = junta
        else:
            soma = parte
    fim = no(mat, unreal.MaterialExpressionAdd, -200, 0, const_b=0.85)
    ligar(soma, fim, "A")
    sair(fim, unreal.MaterialProperty.MP_EMISSIVE_COLOR)


m_chao = material("M_PC02_PedraMolhada", pedra("T_CrackTileLarge_C", "T_CrackTileLarge_N", 400.0, (0.6, 0.58, 0.55),
                                               0.6, 0.05, 0.45))
m_parede = material("M_PC02_PedraSeca", pedra("T_Limestone_Grey_C", "T_Limestone_N", 300.0, (0.5, 0.47, 0.43),
                                              0.8, 0.3, 0.7))
m_madeira = material("M_PC02_Madeira", pedra("T_Limestone_Grey_C", "T_Limestone_N", 160.0, (0.42, 0.07, 0.045),
                                               0.55, 0.55, 5.0))   # laca gasta
m_reboco = material("M_PC02_Reboco", pedra("T_Limestone_Grey_C", "T_Limestone_N", 420.0, (0.42, 0.33, 0.25),
                                              0.9, 0.9, 5.0))
m_bronze = material("M_PC02_Bronze", liso((0.45, 0.27, 0.10), 0.35, metal=1.0))
m_janela = material("M_PC02_Janela", liso((0.4, 0.25, 0.12), 0.9, (0.42, 0.17, 0.045)))   # luz de dentro
m_telha = material("M_PC02_Telha", liso((0.03, 0.035, 0.04), 0.35))
m_ferro = material("M_PC02_Ferro", liso((0.05, 0.045, 0.04), 0.45))
# cd/m²: o papel aceso fica claro, mas não estoura na exposição travada lá embaixo.
m_papel = material("M_PC02_PapelAceso", liso((0.5, 0.2, 0.08), 0.9, (4.5, 1.7, 0.5)))
m_brasa = material("M_PC02_Brasa", liso((0.02, 0.01, 0.01), 0.9, (14.0, 3.0, 0.4)))
CHAMA = """
float h = 1 - UV.y, x = (UV.x - 0.5) * 2, n = 0, peso = 0.5;
float2 p = float2(x * 1.5 + Semente * 7.3, h * 1.7 - Tempo * 1.5);
for (int i = 0; i < 4; i++)
{
    float2 c = floor(p), f = frac(p); f = f * f * (3 - 2 * f);
    float4 r = frac(sin(float4(dot(c, float2(127.1, 311.7)), dot(c + float2(1, 0), float2(127.1, 311.7)),
                               dot(c + float2(0, 1), float2(127.1, 311.7)), dot(c + 1, float2(127.1, 311.7)))) * 43758.5);
    n += peso * lerp(lerp(r.x, r.y, f.x), lerp(r.z, r.w, f.x), f.y);
    p = p * 2.1 + float2(3.1, -Tempo * 0.6); peso *= 0.5;
}
x += (n - 0.47) * 1.5 * h;
float largo = lerp(0.6, 0.06, pow(h, 0.75)) * smoothstep(0, 0.08, h + 0.04);
float fogo = saturate(1 - abs(x) / max(largo, 0.01)) * saturate((1.1 - h) * 1.7 - n * 1.1 * h);
return lerp(float3(1, 0.10, 0.008), float3(1, 0.50, 0.13), saturate(fogo * 1.3)) * pow(fogo, 1.3);
"""


def chama(mat):
    """Labareda num plano virado para a câmera, que aqui nunca gira. Aditiva: só soma luz."""
    e = no(mat, unreal.MaterialExpressionCustom, -400, 0, code=CHAMA,
           output_type=unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    entradas = []
    for nome in ("UV", "Tempo", "Semente"):
        i = unreal.CustomInput()
        i.set_editor_property("input_name", nome)
        entradas.append(i)
    por(e, inputs=entradas)
    ligar(no(mat, unreal.MaterialExpressionTextureCoordinate, -700, -100), e, "UV")
    ligar(no(mat, unreal.MaterialExpressionTime, -700, 50), e, "Tempo")
    onde = no(mat, unreal.MaterialExpressionObjectPositionWS, -900, 200)
    x = no(mat, unreal.MaterialExpressionComponentMask, -700, 200, r=True, g=False, b=False, a=False)
    ligar(onde, x, "")
    ligar(x, e, "Semente")
    forte = no(mat, unreal.MaterialExpressionMultiply, -150, 0, const_b=38.0)
    ligar(e, forte, "A")
    sair(forte, unreal.MaterialProperty.MP_EMISSIVE_COLOR)


m_chama = material("M_PC02_Chama", chama, blend_mode=unreal.BlendMode.BLEND_ADDITIVE,
                   shading_model=unreal.MaterialShadingModel.MSM_UNLIT, two_sided=True)
m_tremula = material("LF_PC02_Fogo", tremula, material_domain=unreal.MaterialDomain.MD_LIGHT_FUNCTION)

# ── 2. O pátio ────────────────────────────────────────────────────────────────────────────────────────────
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)


def ator(classe, nome, etiqueta, local=(0, 0, 0), giro=(0, 0, 0)):
    """giro = (roll, pitch, yaw), a ordem do unreal.Rotator."""
    a = atores.spawn_actor_from_class(classe, unreal.Vector(*local), unreal.Rotator(*giro))
    if a:
        a.set_actor_label("PC02_" + nome)
        a.tags = [etiqueta]
    else:
        avisar("não pus " + nome)
    return a


def bloco(nome, local, tamanho, mat, forma=CUBO, giro=(0, 0, 0)):
    """`local` é o centro da base; `tamanho`, em cm."""
    a = ator(unreal.StaticMeshActor, nome, "PC02_Trocar", (local[0], local[1], local[2] + tamanho[2] / 2), giro)
    if a:
        malha = a.static_mesh_component
        malha.set_static_mesh(unreal.load_asset(forma))
        a.set_actor_scale3d(unreal.Vector(*(t / 100.0 for t in tamanho)))
        if mat:
            malha.set_material(0, mat)
    return a


def luz(classe, nome, local, lumens, kelvin, raio, tamanho_da_fonte, giro=(0, 0, 0), fogo=False, sombra=True):
    a = ator(classe, nome, "PC02_Luz", local, giro)
    if a:
        c = a.get_component_by_class(unreal.LocalLightComponent)
        c.set_mobility(unreal.ComponentMobility.MOVABLE)
        por(c, intensity_units=unreal.LightUnits.LUMENS, intensity=lumens, use_temperature=True, temperature=kelvin,
            attenuation_radius=raio, source_radius=tamanho_da_fonte, cast_shadows=sombra,
            volumetric_scattering_intensity=1.2)
        if fogo and m_tremula:
            por(c, light_function_material=m_tremula)
    return a


def montar_geometria():
    # Chão de 24 x 20 m em lajes de 2 m, cada uma um pouco fora do nível: é onde a luz rasante pega.
    for i in range(12):
        for j in range(10):
            fundo = 30 + sorte.uniform(-0.8, 0.8)
            bloco("Laje_%02d_%02d" % (i, j), (-1100 + i * 200, -900 + j * 200, -30), (199, 199, fundo), m_chao,
                  giro=(sorte.uniform(-0.15, 0.15), sorte.uniform(-0.15, 0.15), 0))
    bloco("Terra", (0, 0, -60), (6000, 6000, 28), m_parede)
    # Escadaria no meio, até a plataforma do templo: cada degrau em três pedras, com a borda saliente.
    for d in range(8):
        y, alto = -720 - d * 35, 15 * (d + 1)
        for n, x in enumerate((-267, 0, 267)):
            bloco("Degrau_%d_%d" % (d, n), (x + sorte.uniform(-1, 1), y, 0), (264, 35, alto - 3 + sorte.uniform(-0.4, 0.4)),
                  m_parede)
            bloco("Borda_%d_%d" % (d, n), (x, y + 2, alto - 4), (264, 38, 4 + sorte.uniform(-0.3, 0.3)), m_parede)
    # A plataforma em fiadas de pedra desencontradas, com a laje de cima passando um pouco.
    bloco("Plataforma", (0, -1310, 0), (3180, 640, 104), m_parede)
    for fiada in range(3):
        for lado in (-1, 1):
            x = lado * 472.0
            while abs(x) < 1590:
                largo = sorte.uniform(90, 170)
                bloco("Pedra_%d_%d_%d" % (fiada, lado, abs(x)), (x + lado * largo / 2, -986 + sorte.uniform(-1.5, 1.5), fiada * 35),
                      (largo - 1.5, 30, 33.5), m_parede)
                x += lado * largo
    for n in range(16):
        bloco("Beira_%d" % n, (-1500 + n * 200, -1290, 104), (198.5, 670, 16), m_parede)
    for lado in (-1, 1):
        bloco("Mureta_%d" % lado, (lado * 440, -830, 0), (56, 300, 128), m_parede)
        bloco("MuretaTopo_%d" % lado, (lado * 440, -830, 128), (70, 316, 14), m_parede)
        bloco("Pilar_%d" % lado, (lado * 440, -655, 0), (78, 78, 150), m_parede)
        bloco("PilarTopo_%d" % lado, (lado * 440, -655, 150), (94, 94, 14), m_parede)
        bloco("PilarBola_%d" % lado, (lado * 440, -655, 160), (58, 58, 58), m_parede, ESFERA)
    # O templo ao fundo: parede, colunas com base, porta de almofadas, janelas de treliça, vigas e a aba do telhado.
    bloco("Parede", (0, -1560, 120), (3000, 60, 480), m_reboco)
    bloco("Rodape", (0, -1524, 120), (3000, 14, 60), m_parede)
    for lado in (-1, 1):
        bloco("Folha_%d" % lado, (lado * 101, -1524, 124), (198, 14, 350), m_madeira)
        for f in range(4):
            for m in (-1, 1):
                bloco("Almofada_%d_%d_%d" % (lado, f, m), (lado * 101 + m * 46, -1515, 136 + f * 84), (74, 8, 70), m_madeira)
        for f in range(5):
            for m in range(4):
                bloco("Cravo_%d_%d_%d" % (lado, f, m), (lado * 101 - 69 + m * 46, -1512, 126 + f * 84), (9, 9, 9), m_bronze, ESFERA)
        bloco("Argola_%d" % lado, (lado * 24, -1508, 280), (22, 8, 22), m_bronze, ESFERA)
        bloco("Batente_%d" % lado, (lado * 214, -1518, 120), (26, 26, 380), m_madeira)
        for centro in (lado * 540, lado * 980):
            bloco("Papel_%d" % centro, (centro, -1527, 250), (250, 6, 210), m_janela)
            for k in range(8):
                bloco("Vara_%d_%d" % (centro, k), (centro - 122.5 + k * 35, -1521, 250), (5, 8, 210), m_madeira)
            for k in range(6):
                bloco("Trave_%d_%d" % (centro, k), (centro, -1521, 252 + k * 40), (250, 9, 5), m_madeira)
            for k in (-1, 1):
                bloco("Moldura_%d_%d" % (centro, k), (centro + k * 131, -1520, 236), (14, 18, 238), m_madeira)
            bloco("Peitoril_%d" % centro, (centro, -1516, 234), (290, 26, 14), m_madeira)
            bloco("Verga_%d" % centro, (centro, -1518, 462), (290, 20, 14), m_madeira)
    bloco("Soleira", (0, -1515, 120), (460, 40, 10), m_parede)
    bloco("PortaVerga", (0, -1518, 486), (460, 28, 26), m_madeira)
    for n, x in enumerate((-1200, -760, -320, 320, 760, 1200)):
        bloco("Base_%d" % n, (x, -1220, 120), (92, 92, 12), m_parede)
        bloco("Toro_%d" % n, (x, -1220, 126), (82, 82, 26), m_parede, ESFERA)
        bloco("Coluna_%d" % n, (x, -1220, 134), (54, 54, 426), m_madeira, CILINDRO)
        bloco("Anel_%d" % n, (x, -1220, 150), (57, 57, 7), m_bronze, CILINDRO)
        for k in range(3):   # as mãos-francesas que seguram a viga
            bloco("Braco_%d_%d" % (n, k), (x, -1220, 500 + k * 22), (90 + k * 60, 26, 18), m_madeira)
    bloco("Viga", (0, -1220, 566), (2900, 45, 50), m_madeira)
    bloco("Telhado", (0, -1330, 640), (3400, 760, 25), m_telha, giro=(18, 0, 0))   # aba da frente mais baixa
    # Os muros dos lados fecham o pátio (e o olhar): reboco, rodapé de pedra e capa de telha.
    for lado in (-1, 1):
        bloco("Muro_%d" % lado, (lado * 1240, -300, 0), (60, 2560, 430), m_reboco)
        bloco("MuroPe_%d" % lado, (lado * 1204, -300, 0), (16, 2560, 90), m_parede)
        bloco("MuroCapa_%d" % lado, (lado * 1235, -300, 430), (150, 2600, 14), m_telha)
        for n in range(6):
            bloco("MuroPilar_%d_%d" % (lado, n), (lado * 1200, -820 + n * 330, 0), (34, 44, 430), m_madeira)
    # Braseiro à frente, à direita: é onde o Long para em guarda.
    bloco("BraseiroPe", (520, -260, 0), (45, 45, 70), m_ferro, CILINDRO)
    bloco("BraseiroBacia", (520, -260, 70), (110, 110, 22), m_ferro, CILINDRO)
    bloco("Brasa", (520, -260, 88), (92, 92, 8), m_brasa, CILINDRO)
    for n, (x, y, largura, altura) in enumerate(((-14, 6, 95, 120), (18, -8, 80, 95), (2, 14, 60, 70))):
        labareda = ator(unreal.StaticMeshActor, "Labareda_%d" % n, "PC02_Luz", (520 + x, -260 + y, 86 + altura / 2),
                        (90, 0, 0))
        if labareda:
            malha = labareda.static_mesh_component
            malha.set_static_mesh(unreal.load_asset("/Engine/BasicShapes/Plane"))
            malha.set_material(0, m_chama)
            malha.set_cast_shadow(False)
            malha.set_collision_enabled(unreal.CollisionEnabled.NO_COLLISION)
            labareda.set_actor_scale3d(unreal.Vector(largura / 100.0, altura / 100.0, 1))
    for n, x in enumerate((-540, 540)):   # os dois postes de lanterna ao lado da escada
        bloco("Poste_%d" % n, (x, -640, 0), (16, 16, 270), m_madeira, CILINDRO)
        bloco("Braco_%d" % n, (x, -615, 262), (12, 70, 10), m_madeira)


def lanterna(nome, x, y, z, largo, alto):
    """Papel aceso com tampas e aros escuros; `z` é a base do papel."""
    papel = bloco("Papel" + nome, (x, y, z), (largo, largo, alto), m_papel, ESFERA)
    papel.static_mesh_component.set_cast_shadow(False)
    for n, (base, d) in enumerate(((-2, 0.5), (alto - 3, 0.5))):
        bloco("Tampa%s_%d" % (nome, n), (x, y, z + base), (largo * d, largo * d, 5), m_ferro,
              CILINDRO).static_mesh_component.set_cast_shadow(False)
    bloco("Fio" + nome, (x, y, z + alto), (1.5, 1.5, 14), m_ferro).static_mesh_component.set_cast_shadow(False)
    bloco("Franja" + nome, (x, y, z - 22), (4, 4, 20), m_madeira, CILINDRO).static_mesh_component.set_cast_shadow(False)


def montar_luz():
    # Lua atrás do templo e de lado, virada para a câmera: a contraluz desenha o corpo e risca a pedra molhada.
    # Alta o bastante (48°) para a sombra do telhado parar antes de onde o Long anda.
    lua = ator(unreal.DirectionalLight, "Lua", "PC02_Luz", (0, 0, 1500), (0, -48, 125))
    if lua:
        c = lua.get_component_by_class(unreal.DirectionalLightComponent)
        c.set_mobility(unreal.ComponentMobility.MOVABLE)
        por(c, intensity=5.0, use_temperature=True, temperature=9500, atmosphere_sun_light=True,
            light_source_angle=0.6, volumetric_scattering_intensity=1.5)
    ator(unreal.SkyAtmosphere, "Atmosfera", "PC02_Luz")
    ceu = ator(unreal.SkyLight, "Ceu", "PC02_Luz")
    if ceu:
        c = ceu.get_component_by_class(unreal.SkyLightComponent)
        c.set_mobility(unreal.ComponentMobility.MOVABLE)
        por(c, real_time_capture=True, intensity=1.5)
    nevoa = ator(unreal.ExponentialHeightFog, "Nevoa", "PC02_Luz", (0, 0, 20))
    if nevoa:
        c = nevoa.get_component_by_class(unreal.ExponentialHeightFogComponent)
        por(c, fog_density=0.05, fog_height_falloff=0.35, enable_volumetric_fog=True,
            volumetric_fog_scattering_distribution=0.55, volumetric_fog_extinction_scale=1.5,
            volumetric_fog_distance=6000)
    for n, x in enumerate((-540, 540)):
        lanterna("Escada_%d" % n, x, -585, 203, 42, 46)
        luz(unreal.PointLight, "LuzLanterna_%d" % n, (x, -585, 229), 320, 2700, 1200, 16, fogo=True)
    for n, x in enumerate((-1200, -320, 320, 1200)):   # na varanda, mais fracas: dão fundo sem roubar o olho
        lanterna("Varanda_%d" % n, x, -1150, 425, 40, 44)
        luz(unreal.PointLight, "LuzVaranda_%d" % n, (x, -1170, 461), 90, 2500, 800, 14, sombra=False)
    luz(unreal.PointLight, "LuzBraseiro", (520, -260, 135), 750, 2100, 1500, 28, fogo=True)

    volume = ator(unreal.PostProcessVolume, "Imagem", "PC02_Luz")
    if volume:
        volume.set_editor_property("unbound", True)
        s = volume.get_editor_property("settings")
        # A exposição anda pouco (EV100 com ExtendDefaultLuminanceRange ligado): a noite continua noite e o fogo não
        # apaga o resto. Primeiro ajuste a fazer no PC, se a imagem sair escura ou lavada.
        por(s, override_auto_exposure_min_brightness=True, auto_exposure_min_brightness=0.5,
            override_auto_exposure_max_brightness=True, auto_exposure_max_brightness=2.5,
            override_auto_exposure_bias=True, auto_exposure_bias=0.0,
            override_bloom_intensity=True, bloom_intensity=0.5,
            override_vignette_intensity=True, vignette_intensity=0.35,
            override_film_grain_intensity=True, film_grain_intensity=0.12,
            override_motion_blur_amount=True, motion_blur_amount=0.3)
        volume.set_editor_property("settings", s)


def montar_long():
    bp = unreal.load_asset(LONG)
    if not bp:
        avisar("não achei " + LONG)
        return
    a = ator(bp.generated_class(), "Long", "PC02_Long", (-400, -200, 95))
    if a:
        por(a, auto_possess_player=unreal.AutoReceiveInput.PLAYER0)
        # Mais perto e mais baixa que a da luta (900 cm, -28°): a poça reflete o fogo e o templo entra no quadro.
        por(a.get_editor_property("braco_da_camera"), target_arm_length=750.0,
            relative_rotation=unreal.Rotator(0, -13, -90), target_offset=unreal.Vector(0, 0, 60))
        por(a.get_editor_property("combate"), mostrar_acerto=False)


if biblioteca.does_asset_exist(MAPA):
    unreal.log("[PC-02] L_PatioNoite já existe; nada a fazer no mapa.")
else:
    mundo = unreal.EditorLoadingAndSavingUtils.new_blank_map(False)
    montar_geometria()
    montar_luz()
    montar_long()
    if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
        avisar("não consegui salvar " + MAPA)

if falhas:
    unreal.log_error("[PC-02] %d problema(s); veja os avisos [PC-02] acima." % len(falhas))
else:
    unreal.log_warning("[PC-02] pátio montado, sem problemas.")

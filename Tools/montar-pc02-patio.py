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
LONG = "/Game/PunhosDeShaolin/Lutadores/BP_Long"
CUBO, CILINDRO = "/Engine/BasicShapes/Cube", "/Engine/BasicShapes/Cylinder"   # 100 cm de lado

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


def pedra(cor, seco, molhado, escala_da_poca):
    """Pedra que escurece e vira espelho nas poças: ruído no espaço do mundo decide onde a água parou."""
    def montar(mat):
        onde = no(mat, unreal.MaterialExpressionWorldPosition, -1100, 0)
        poca = no(mat, unreal.MaterialExpressionNoise, -850, 0, scale=escala_da_poca, levels=3,
                  output_min=-1.5, output_max=2.0)
        grao = no(mat, unreal.MaterialExpressionNoise, -850, 250, scale=0.15, levels=4, output_min=0.7, output_max=1.2)
        ligar(onde, poca, "Position")
        ligar(onde, grao, "Position")
        agua = no(mat, unreal.MaterialExpressionSaturate, -650, 0)
        ligar(poca, agua, "")
        base = no(mat, unreal.MaterialExpressionConstant3Vector, -850, -250, constant=unreal.LinearColor(*cor, 1))
        gasta = no(mat, unreal.MaterialExpressionMultiply, -600, -200)
        ligar(base, gasta, "A")
        ligar(grao, gasta, "B")
        # A pedra molhada é mais escura que a seca.
        sombra = no(mat, unreal.MaterialExpressionLinearInterpolate, -450, 0, const_a=1.0, const_b=0.45)
        ligar(agua, sombra, "Alpha")
        final = no(mat, unreal.MaterialExpressionMultiply, -250, -150)
        ligar(gasta, final, "A")
        ligar(sombra, final, "B")
        sair(final, unreal.MaterialProperty.MP_BASE_COLOR)
        brilho = no(mat, unreal.MaterialExpressionLinearInterpolate, -450, 200, const_a=seco, const_b=molhado)
        ligar(agua, brilho, "Alpha")
        sair(brilho, unreal.MaterialProperty.MP_ROUGHNESS)
    return montar


def liso(cor, aspereza, brilho=None):
    def montar(mat):
        c = no(mat, unreal.MaterialExpressionConstant3Vector, -400, -100, constant=unreal.LinearColor(*cor, 1))
        sair(c, unreal.MaterialProperty.MP_BASE_COLOR)
        r = no(mat, unreal.MaterialExpressionConstant, -400, 100, r=aspereza)
        sair(r, unreal.MaterialProperty.MP_ROUGHNESS)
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


m_chao = material("M_PC02_PedraMolhada", pedra((0.11, 0.105, 0.10), 0.62, 0.06, 0.006))
m_parede = material("M_PC02_PedraSeca", pedra((0.16, 0.15, 0.14), 0.85, 0.45, 0.004))
m_madeira = material("M_PC02_Madeira", liso((0.16, 0.03, 0.02), 0.5))
m_telha = material("M_PC02_Telha", liso((0.03, 0.035, 0.04), 0.35))
m_ferro = material("M_PC02_Ferro", liso((0.05, 0.045, 0.04), 0.45))
# cd/m²: o papel aceso fica claro, mas não estoura na exposição travada lá embaixo.
m_papel = material("M_PC02_PapelAceso", liso((0.5, 0.2, 0.08), 0.9, (30.0, 9.0, 2.0)))
m_brasa = material("M_PC02_Brasa", liso((0.02, 0.01, 0.01), 0.9, (120.0, 24.0, 3.0)))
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
            volumetric_scattering_intensity=2.0)
        if fogo and m_tremula:
            por(c, light_function_material=m_tremula)
    return a


def montar_geometria():
    # Chão de 24 x 20 m em lajes de 2 m, cada uma um pouco fora do nível: é onde a luz rasante pega.
    for i in range(12):
        for j in range(10):
            fundo = 30 + sorte.uniform(-0.8, 0.8)
            bloco("Laje_%02d_%02d" % (i, j), (-1100 + i * 200, -900 + j * 200, -30), (197, 197, fundo), m_chao,
                  giro=(sorte.uniform(-0.15, 0.15), sorte.uniform(-0.15, 0.15), 0))
    bloco("Terra", (0, 0, -60), (6000, 6000, 28), m_parede)
    # Escadaria no meio, até a plataforma do templo.
    for d in range(8):
        bloco("Degrau_%d" % d, (0, -720 - d * 35, 0), (800, 35, 15 * (d + 1)), m_parede)
    bloco("Plataforma", (0, -1300, 0), (3200, 660, 120), m_parede)
    for lado in (-1, 1):
        bloco("Mureta_%d" % lado, (lado * 440, -830, 0), (60, 320, 140), m_parede)
    # O templo ao fundo: parede, colunas, porta e a aba do telhado.
    bloco("Parede", (0, -1560, 120), (3000, 60, 480), m_parede)
    bloco("Porta", (0, -1525, 120), (420, 20, 360), m_madeira)
    for n, x in enumerate((-1200, -760, -320, 320, 760, 1200)):
        bloco("Coluna_%d" % n, (x, -1220, 120), (55, 55, 440), m_madeira, CILINDRO)
    bloco("Viga", (0, -1220, 560), (2900, 45, 50), m_madeira)
    bloco("Telhado", (0, -1330, 640), (3400, 760, 25), m_telha, giro=(18, 0, 0))   # aba da frente mais baixa
    # Braseiro à frente, à direita: é onde o Long para em guarda.
    bloco("BraseiroPe", (520, -260, 0), (45, 45, 70), m_ferro, CILINDRO)
    bloco("BraseiroBacia", (520, -260, 70), (110, 110, 22), m_ferro, CILINDRO)
    bloco("Brasa", (520, -260, 88), (92, 92, 8), m_brasa, CILINDRO)
    for n, x in enumerate((-540, 540)):   # os dois postes de lanterna ao lado da escada
        bloco("Poste_%d" % n, (x, -640, 0), (16, 16, 270), m_madeira, CILINDRO)
        bloco("Braco_%d" % n, (x, -615, 262), (12, 70, 10), m_madeira)


def montar_luz():
    # Lua atrás do templo e de lado, virada para a câmera: a contraluz desenha o corpo e risca a pedra molhada.
    # Alta o bastante (48°) para a sombra do telhado parar antes de onde o Long anda.
    lua = ator(unreal.DirectionalLight, "Lua", "PC02_Luz", (0, 0, 1500), (0, -48, 125))
    if lua:
        c = lua.get_component_by_class(unreal.DirectionalLightComponent)
        c.set_mobility(unreal.ComponentMobility.MOVABLE)
        por(c, intensity=1.5, use_temperature=True, temperature=8500, atmosphere_sun_light=True,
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
        bloco("Lanterna_%d" % n, (x, -585, 205), (34, 34, 48), m_papel, CILINDRO).static_mesh_component.set_cast_shadow(False)
        luz(unreal.PointLight, "LuzLanterna_%d" % n, (x, -585, 229), 900, 2300, 1200, 16, fogo=True)
    for n, x in enumerate((-1200, -320, 320, 1200)):   # na varanda, mais fracas: dão fundo sem roubar o olho
        bloco("LanternaVaranda_%d" % n, (x, -1170, 440), (30, 30, 42), m_papel, CILINDRO).static_mesh_component.set_cast_shadow(False)
        luz(unreal.PointLight, "LuzVaranda_%d" % n, (x, -1170, 461), 350, 2200, 800, 14, sombra=False)
    luz(unreal.PointLight, "LuzBraseiro", (520, -260, 135), 2600, 1900, 1500, 28, fogo=True)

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

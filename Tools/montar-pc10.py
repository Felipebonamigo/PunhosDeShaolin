# PUNHOS DE SHAOLIN — monta os 4 monges na mesma tela (PC-10), depois do montar-pc09.py. Dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc10.py
# Pode rodar de novo. Quem rodar de novo o 07, o 08 ou o 09 roda este em seguida: eles refazem o pano, o controle e o painel
# do jogador sem o que está aqui, e o Pátio sem as lajes da frente.
# Cria em Content/PunhosDeShaolin:
#   Entrada/    IA_Entrar no IMC_DeFora (Start e Enter), e o teclado dividido: IMC_Setas, IMC_Wasd e as IA_Wasd_*
#   Lutadores/  a túnica e a faixa do Long; o M_Pano passa a receber a cor de cada jogador
#   Interface/  o convite "Aperte Start para entrar" no WBP_PainelDoJogador
import random

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
PINCEL = {n: carregar(INTERFACE + "/" + n) for n in ("T_Pincelada", "T_PinceladaFina", "T_Circulo", "T_Seta")}
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])

# ── 1. Os botões ──────────────────────────────────────────────────────────────────────────────────────────
MODIFICA = {
    "de lado": lambda dono: [],
    "de lado, ao contrário": lambda dono: [unreal.new_object(unreal.InputModifierNegate, outer=dono)],
    "de frente": lambda dono: [por_campos(unreal.new_object(unreal.InputModifierSwizzleAxis, outer=dono), order=unreal.InputAxisSwizzle.YXZ)],
}
MODIFICA["de frente, ao contrário"] = lambda dono: MODIFICA["de frente"](dono) + MODIFICA["de lado, ao contrário"](dono)
ANDAR = ("de frente", "de frente, ao contrário", "de lado, ao contrário", "de lado")     # cima, baixo, esquerda, direita


def acao(nome, tipo=unreal.InputActionValueType.BOOLEAN):
    a = por_campos(criar(nome, ENTRADA, unreal.InputAction, unreal.InputAction_Factory()), value_type=tipo)
    biblioteca.save_loaded_asset(a, only_if_is_dirty=False)
    return a


def mapa(nome, *ligacoes):
    """Um mapa de controle do zero: (ação, tecla[, o que muda no valor])."""
    m = criar(nome, ENTRADA, unreal.InputMappingContext, unreal.InputMappingContext_Factory())
    m.unmap_all()
    for ligacao in ligacoes:
        m.map_key(ligacao[0], por_campos(unreal.Key(), key_name=ligacao[1]))
    # O map_key devolve uma cópia: os modificadores entram na lista guardada no mapa.
    dados = m.get_editor_property("default_key_mappings")
    lista = list(dados.get_editor_property("mappings"))
    if len(lista) != len(ligacoes):
        raise RuntimeError("%s ficou com %d teclas de %d" % (nome, len(lista), len(ligacoes)))
    for guardada, ligacao in zip(lista, ligacoes):
        if len(ligacao) > 2:
            guardada.set_editor_property("modifiers", MODIFICA[ligacao[2]](m))
    m.set_editor_property("default_key_mappings", por_campos(dados, mappings=lista))
    biblioteca.save_loaded_asset(m, only_if_is_dirty=False)
    return m


def botoes(acoes, teclas):
    return list(zip(acoes, teclas))


BOTOES = ("Soco", "Chute", "Especial", "Defender", "Agarrar", "Pular")
luta = {n: carregar(ENTRADA + "/IA_" + n) for n in ("Mover", "Pausar") + BOTOES}
wasd = {n: acao("IA_Wasd_" + n) for n in BOTOES}
wasd["Mover"] = acao("IA_Wasd_Mover", unreal.InputActionValueType.AXIS2D)
entrar = acao("IA_Entrar")
de_fora = mapa("IMC_DeFora", (entrar, "Gamepad_Special_Right"), (entrar, "Enter"))
# Dois no mesmo teclado, com as teclas do protótipo (web/js/entrada.js).
setas = mapa("IMC_Setas", *[(luta["Mover"], t, m) for t, m in zip(("Up", "Down", "Left", "Right"), ANDAR)],
             *botoes((luta[n] for n in BOTOES), ("Z", "X", "C", "B", "V", "SpaceBar")), (luta["Pausar"], "Escape"))
do_wasd = mapa("IMC_Wasd", *[(wasd["Mover"], t, m) for t, m in zip("WSAD", ANDAR)], *botoes((wasd[n] for n in BOTOES), "JKLIUH"))
bp_controle = carregar(ENTRADA + "/BP_ControleDoJogador")
por_campos(unreal.get_default_object(bp_controle.generated_class()), mapa_de_quem_esta_fora=de_fora, acao_entrar=entrar)
guardar(bp_controle)

# ── 2. A cor de cada jogador ──────────────────────────────────────────────────────────────────────────────


def do_jogador(m):
    """O pano de sempre, que se mistura à cor do jogador o tanto que a tinta pedir (DoJogador). A cor vem no dado da peça
    (APDSLutador::PintarNaCorDoJogador); em quem não é de jogador o alfa dela é zero, e o pano fica como era."""
    de_pano(m)
    pano = me.get_material_property_input_node(m, unreal.MaterialProperty.MP_BASE_COLOR)
    luz = me.get_material_property_input_node(m, unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    propria = me.get_inputs_for_material_expression(m, pano)[0]
    borda = me.get_inputs_for_material_expression(m, luz)[0]
    jogador = no(m, unreal.MaterialExpressionVectorParameter, -1300, 0, parameter_name="CorDoJogador", default_value=unreal.LinearColor(0, 0, 0, 0),
                 use_custom_primitive_data=True, primitive_data_index=0)
    quanto = no(m, unreal.MaterialExpressionScalarParameter, -1300, 220, parameter_name="DoJogador", default_value=0.0)
    entradas = {"Jogador": (jogador, "RGBA"), "Quanto": (quanto, "")}
    # A cor do jogador é a da interface, clara demais para pano: escurece aqui.
    mistura = conta(m, "return lerp(Cor, Jogador.rgb * 0.55, Quanto * Jogador.a);", TRES, dict(entradas, Cor=(propria, "")), -200)
    fio = conta(m, "return lerp(Cor, Jogador.rgb * 0.6, Quanto * Jogador.a);", TRES, dict(entradas, Cor=(borda, "")), 300)
    for de, para, pino in ((mistura, pano, "Cor"), (fio, luz, "A")):
        if not me.connect_material_expressions(de, "", para, pino):
            raise RuntimeError("não liguei a cor do jogador no pano")


exec("def de_pano" + open(PASTA + "montar-pc07.py", encoding="utf-8").read().split("def de_pano")[1].split("m_pano = material")[0])
m_pano = material("M_Pano", do_jogador)
me.set_material_usage(m_pano, unreal.MaterialUsage.MATUSAGE_NANITE)
biblioteca.save_loaded_asset(m_pano)


def tinta_do_jogador(nome, quanto, *cores, **mais):
    mi = tinta(nome, *cores, **mais)
    me.set_material_instance_scalar_parameter_value(mi, "DoJogador", quanto)
    me.update_material_instance(mi)
    biblioteca.save_loaded_asset(mi)
    return mi


# A faixa é toda do jogador; a túnica, só um pouco. O monge já vestido (montar-trajes.py) traz a cor do jogador na malha dele.
if not biblioteca.does_asset_exist("/Game/PunhosDeShaolin/Personagens/Shen/SK_Shen"):
    tinta_do_jogador("MI_PanoDoShen", 0.35, (0.085, 0.060, 0.032), (0.30, 0.17, 0.05), 0.85)
    tinta_do_jogador("MI_FaixaDoShen", 1.0, (0.16, 0.075, 0.022), aspereza=0.7)
bp_long, bp_shen = (carregar(LUTADORES + "/" + n) for n in ("BP_Long", "BP_Shen"))
if not biblioteca.does_asset_exist("/Game/PunhosDeShaolin/Personagens/Long/SK_Long"):
    # Enquanto o Long de monge não vem (montar-trajes.py, que já traz a cor do jogador na faixa), o Manny de açafrão gasto.
    manto = tinta_do_jogador("MI_PanoDoLong", 0.35, (0.30, 0.13, 0.022), (0.34, 0.15, 0.03))
    faixa_do_long = tinta_do_jogador("MI_FaixaDoLong", 1.0, (0.30, 0.035, 0.012), aspereza=0.55)
    unreal.get_default_object(bp_long.generated_class()).get_editor_property("mesh").set_editor_property("override_materials", [manto, manto])
    unreal.BlueprintEditorLibrary.compile_blueprint(bp_long)
    vestir(bp_long, "Faixa", sm_faixa, "spine_01", "spine_01", [faixa_do_long])
for bp in (bp_long, bp_shen):
    por_campos(unreal.get_default_object(bp.generated_class()), mapa_das_setas=setas, mapa_do_wasd=do_wasd, acoes_do_wasd=por_campos(
        unreal.PDSAcoes(), **{n.lower(): a for n, a in wasd.items()}))
    guardar(bp)

# ── 3. O convite no canto de quem está fora ───────────────────────────────────────────────────────────────
painel = Tela.abrir("WBP_PainelDoJogador")
if "Convite" not in painel.pecas():
    texto(painel, "Convite", raiz_de(painel), 18, 90, MARFIM, 94, 30)
    guardar(painel.bp)

# ── 4. O piso até a borda da tela ────────────────────────────────────────────────────────────
# Com o grupo espalhado a câmera recua a 16 m e enxerga além das lajes do Pátio, que acabam a 8 m do meio: mais duas
# fileiras na frente, até depois da câmera, com a terra embaixo. Ninguém pisa nelas (a beira da luta fica antes).
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_Fase1_Patio")
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem) or unreal.get_default_object(unreal.EditorActorSubsystem)
postos = list(unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.StaticMeshActor))
for velho in [a for a in postos if a.get_actor_label().startswith("Frente_")]:
    atores.destroy_actor(velho)
terra = next(m for m in (a.static_mesh_component.get_material(0) for a in postos if a.get_actor_label().startswith("Bloco_")) if m and "Terra" in m.get_name())


def da_frente(nome, malha, onde, giro, escala=(1, 1, 1)):
    a = atores.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(*onde), unreal.Rotator(0, 0, giro))
    a.set_actor_label("Frente_" + nome)
    c = a.static_mesh_component
    c.set_static_mesh(malha)
    c.set_collision_enabled(unreal.CollisionEnabled.NO_COLLISION)
    a.set_actor_scale3d(unreal.Vector(*escala))
    return c


lajes, sorte = next(c.static_mesh for c in (a.static_mesh_component for a in postos) if c.static_mesh and c.static_mesh.get_name() == "SM_Lajes"), random.Random(10)
for i in range(24):
    for j in range(2):
        da_frente("%02d_%d" % (i, j), lajes, (-1000 + 400 * i, 1000 + 400 * j, 0), sorte.choice((0, 90, 180, 270)))
da_frente("Terra", carregar("/Engine/BasicShapes/Cube"), (3600, 1200, -29), 0, (96, 8, 0.32)).set_material(0, terra)
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_Fase1_Patio"):
    raise RuntimeError("não consegui salvar o L_Fase1_Patio")

unreal.log_warning("[PC-10] Quatro monges montados: teclado dividido, a cor de cada jogador e o convite.")

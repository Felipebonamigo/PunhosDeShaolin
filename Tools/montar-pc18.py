# PUNHOS DE SHAOLIN — monta a esquiva dos monges e o soco para todos os lados (depois do montar-pc12.py).
# Antes, fora da Unreal, os sons:  python Tools/gerar-sons.py  →  Art/Sons/*.wav
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc18.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Animacoes/  A_/AM_Long_Esquiva* e A_/AM_Shen_Esquiva*: para a frente, para trás e para os lados
#   Efeitos/    M_SombraDoPasso e as cores dela, M_Contra (o brilho de quem pode contra-atacar) e NS_PoeiraDoPasso
#   Entrada/    IA_Direcional, no analógico direito do IMC_Luta
#   Sons/       S_Passo_1 e _2, S_Tempo_Para
# As poses são contas nossas sobre o Manny, vistas antes no Blender com os corpos vestidos (Tools/blender/ver-golpes.py).
import json

import unreal

DO_12 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc12.py", encoding="utf-8").read()
exec(DO_12.split("import unreal\n", 1)[1].split("# O que é refeito do zero")[0])       # as funções do montar-pc09.py e de quem ele herda
if os.path.exists(CONTEUDO + "Efeitos/NS_PoeiraDoPasso.uasset"):        # antes de a Unreal carregar: o delete_asset derruba o commandlet
    os.remove(CONTEUDO + "Efeitos/NS_PoeiraDoPasso.uasset")

# ── 1. Os sons ─────────────────────────────────────────────────────────────────
passos = [importar("Art/Sons/%s.wav" % n, SONS, n) for n in ("S_Passo_1", "S_Passo_2")]
tempo_para = importar("Art/Sons/S_Tempo_Para.wav", SONS, "S_Tempo_Para")
for onda in passos + [tempo_para]:      # o volume das opções vale para eles também
    onda.set_editor_property("sound_class_object", carregar(SONS + "/SC_Efeitos"))
    biblioteca.save_loaded_asset(onda)

# ── 2. As poses (o rosto olha para +Y; a esquerda é +X; cm e segundos) ────────────────────────────────────
exec(trecho("montar-pc12.py", "# ── 2. As poses", "# 1. Coice do Dragão"))      # as mãos, os pés e os trilhos de uma cena
# Quem anda é o código: 3,8 m em 0,28 s, e mais 0,12 s freando (Nucleo/PDSEsquiva.h). Aqui o corpo empurra o chão (o pé fica para
# trás com ele), plana rente ao piso e cai numa base baixa. A montagem acaba nessa base: a volta ao andar é a mistura da saída.
NA_BASE = 0.40


def de_espelho(chaves):
    """A cena vista no espelho: o que era da esquerda passa para a direita. A guarda do começo fica como está."""
    def virar(campo, v):
        if campo in ("bacia", "volta", "quadril", "tronco", "cabeca"):
            sinais = {"bacia": (-1, 1, 1), "volta": (-1, -1, 1), "quadril": (-1, 1, -1), "tronco": (-1, 1, -1), "cabeca": (-1, 1, -1)}[campo]
            return tuple(a * s for a, s in zip(v, sinais))
        if campo == "dedos":
            return v[2:] + v[:2]
        if v[0] == "chao":
            return (v[0], -v[1], *v[2:])
        if isinstance(v[0], str):
            return (v[0], *(-x if k % 3 == 0 else x for k, x in enumerate(v[1:])))
        return v
    troca = {"pe_e": "pe_d", "pe_d": "pe_e", "mao_e": "mao_d", "mao_d": "mao_e"}
    return [chaves[0]] + [(t, ritmo, {troca.get(c, c): virar(c, v) for c, v in campos.items()}) for t, ritmo, campos in chaves[1:]]


def esquiva(nome, chaves, maos="lr", acabar=None):
    return montagem("AM_" + nome, gravar("A_" + nome, *quadros(chaves, maos, acabar)), 0.03, 0.18, False)


# O Long mergulha: para a frente, por baixo do golpe, até a base do arco, com a palma na frente.
NA_FRENTE = [
    (0.000, "reto", {**FIRME_L, **GUARDA}),
    (0.045, "reto", dict(bacia=(0, -10, 70), quadril=(0, -16, 0), tronco=(6, 24, 0), pe_d=chao(-15, -64, 25, 0, 14), pe_e=no_ar(12, 32, 30, (0, 0.7, -0.7), (0, 1, 0.3)),
                         mao_e=peito(20, 28, -16, (-0.1, 0.8, 0.5), (-0.6, 0.4, -0.6), (0.8, -0.2, -0.5)),
                         mao_d=peito(-32, -8, -34, (-0.1, -0.2, -0.97), (0.6, -0.7, 0.1), (-0.6, -0.8, 0.2)))),
    (0.130, "chega", dict(bacia=(0, 6, 60), quadril=(0, -30, 0), tronco=(-10, 22, 0), pe_e=no_ar(10, 66, 15, (0, 1, 0.15), (0, 0.8, 0.6)), pe_d=no_ar(-14, -68, 26, (0, -0.5, -0.85), (0, 0.3, -1)),
                          mao_e=peito(12, 50, 6, (-0.1, 0.55, 0.83), (-0.3, 0.8, -0.5), (0.8, -0.1, -0.6)),
                          mao_d=peito(-36, -36, -26, (-0.2, -0.85, -0.5), (0.5, -0.4, 0.75), (-0.6, -0.5, 0.6)))),
    (0.240, "reto", dict(bacia=(0, 8, 57), quadril=(0, -28, 0), pe_e=no_ar(11, 66, 11, (0, 1, 0.1), (0, 0.8, 0.6)), pe_d=no_ar(-15, -64, 20, (0, -0.4, -0.9), (0, 0.4, -0.9)))),
    (0.280, "reto", dict(bacia=(0, 12, 57), quadril=(0, -22, 0), tronco=(-8, 18, 0), pe_e=chao(13, 58, 6), pe_d=chao(-17, -46, 34, 0, 9))),
    (0.340, "chega", dict(bacia=(0, 22, 60), quadril=(4, -8, 0), tronco=(-16, 14, 0), pe_e=chao(13, 52, 8), pe_d=chao(-18, -44, 42, 0, 3),
                          mao_e=peito(10, 56, 4, (-0.1, 0.25, 0.96), (-0.2, 0.95, -0.2), (0.8, -0.1, -0.6)),
                          mao_d=peito(-20, 6, -26, (0.1, 0.7, 0.7), (0.8, 0.3, 0.5), (-0.7, -0.6, -0.4)))),
    (NA_BASE, "suave", dict(bacia=(0, 20, 65), quadril=(6, -4, 0), tronco=(-12, 11, 0), pe_e=chao(13, 46, 9), pe_d=chao(-17, -38, 42)))]
# Para trás: encolhe a barriga, com os braços na frente do rosto, e senta na perna de trás; a da frente só encosta a ponta do pé.
PARA_TRAS = [
    (0.000, "reto", {**FIRME_L, **GUARDA}),
    (0.045, "reto", dict(bacia=(0, 10, 72), quadril=(0, -8, 0), tronco=(-4, 30, 0), pe_e=chao(14, 62, 8, 0, 12), pe_d=no_ar(-15, -28, 24, (0, 0.6, -0.8), (0, 1, 0.2)),
                         mao_e=peito(6, 36, 6, (-0.3, 0.1, 0.95), (-0.6, -0.8, 0), (0.6, 0.1, -0.8)),
                         mao_d=peito(-6, 30, -4, (0.3, 0.1, 0.95), (0.6, -0.8, 0), (-0.6, 0.1, -0.8)))),
    (0.130, "chega", dict(bacia=(0, -6, 64), quadril=(0, -12, 0), tronco=(0, 34, 0), pe_e=no_ar(13, 66, 20, (0, 0.85, 0.5), (0, 0.8, 0.6)), pe_d=no_ar(-16, -60, 20, (0, 0.45, -0.9), (0, 0.9, 0.1)))),
    (0.240, "reto", dict(bacia=(0, -10, 60), pe_e=no_ar(13, 62, 14, (0, 0.95, 0.3), (0, 0.8, 0.6)), pe_d=no_ar(-17, -58, 16, (0, 0.5, -0.85), (0, 0.9, 0.1)))),
    (0.280, "reto", dict(bacia=(0, -14, 57), tronco=(4, 30, 0), pe_d=chao(-18, -50, 44, 0, 8), pe_e=no_ar(13, 50, 12, (0, 1, 0), (0, 0.8, 0.6)))),
    (0.340, "chega", dict(bacia=(-4, -26, 55), quadril=(-14, -2, 0), tronco=(8, 20, 0), pe_d=chao(-18, -38, 52), pe_e=chao(12, 28, 4, 0, 9),
                          mao_e=peito(10, 46, -2, (-0.1, 0.35, 0.93), (-0.6, 0.75, -0.2), (0.7, -0.1, -0.7)),
                          mao_d=peito(-10, 22, -16, (0.2, 0.5, 0.85), (0.8, 0.3, 0.4), (-0.7, -0.3, -0.6)))),
    (NA_BASE, "suave", dict(bacia=(-4, -22, 60), quadril=(-10, 0, 0), tronco=(4, 15, 0), pe_e=chao(12, 25, 5, 0, 7)))]
# Para o lado: o corpo deita para onde vai e passa por baixo; cai agachado numa perna, com a outra esticada no chão.
PARA_A_ESQUERDA = [
    (0.000, "reto", {**FIRME_L, **GUARDA}),
    (0.045, "reto", dict(bacia=(-10, 0, 70), quadril=(0, 0, 14), tronco=(-4, 22, 8), pe_d=chao(-64, -8, 12, 0, 12), pe_e=no_ar(24, 12, 28, (0.4, 0.8, -0.5), (0.7, 0.8, 0.2)),
                         mao_e=peito(30, 26, -14, (0.3, 0.8, 0.5), (-0.2, 0.4, -0.9), (0.8, -0.4, -0.4)),
                         mao_d=peito(-4, 32, 2, (0.35, 0.1, 0.93), (0.4, -0.9, 0), (-0.7, 0, -0.7)))),
    (0.130, "chega", dict(bacia=(4, 0, 60), quadril=(0, 0, 26), tronco=(4, 26, 12), pe_e=no_ar(66, 10, 14, (0.6, 0.8, 0.05), (0.5, 0.7, 0.6)), pe_d=no_ar(-62, -10, 22, (-0.3, 0.6, -0.75), (-0.2, 0.9, 0.1)),
                          mao_e=peito(52, 18, -14, (0.85, 0.45, -0.2), (0.1, 0.2, -0.97), (0.3, -0.8, -0.5)),
                          mao_d=peito(2, 32, 6, (0.4, 0.1, 0.9), (0.4, -0.9, 0), (-0.7, 0.1, -0.7)))),
    (0.240, "reto", dict(bacia=(8, 0, 56), pe_e=no_ar(64, 10, 11, (0.6, 0.8, 0.0), (0.5, 0.7, 0.6)), pe_d=no_ar(-62, -8, 15, (-0.3, 0.7, -0.6), (-0.2, 0.9, 0.2)))),
    (0.280, "reto", dict(bacia=(14, 0, 54), quadril=(0, 0, 16), pe_e=chao(56, 8, 32), pe_d=chao(-54, -4, 14, 0, 3))),
    (0.340, "chega", dict(bacia=(28, -4, 48), quadril=(0, 0, 0), tronco=(-4, 30, -6), pe_e=chao(44, 8, 40), pe_d=chao(-46, 2, 8),
                          mao_e=peito(24, 34, 4, (0.0, 0.4, 0.9), (-0.5, 0.8, -0.2), (0.8, -0.1, -0.6)),
                          mao_d=peito(-34, 26, -30, (-0.5, 0.7, -0.45), (0.3, 0.2, -0.93), (-0.6, -0.6, 0.4)))),
    (NA_BASE, "suave", dict(bacia=(24, -4, 54), tronco=(-4, 25, -3), pe_e=chao(41, 8, 38), pe_d=chao(-42, 2, 10)))]
long_ = {"Frente": esquiva("Long_EsquivaFrente", NA_FRENTE), "Tras": esquiva("Long_EsquivaTras", PARA_TRAS),
         "Esquerda": esquiva("Long_EsquivaEsquerda", PARA_A_ESQUERDA), "Direita": esquiva("Long_EsquivaDireita", de_espelho(PARA_A_ESQUERDA))}


# O Shen desliza com o bastão nas duas mãos. Para a frente ele vai de rastro, com a ponta atrás; nos outros, a ponta fica no inimigo.
def com_o_bastao_na_mao(pose, vale):
    v = vale("mao_d", da_mao(pose))
    return com_bastao(fechar_as_maos(pose), v[:3], v[3:6], vale("pega")[0])


def vara(de, x, y, z, ponta, pega):
    """Onde a mão direita pega o bastão, para onde vai a ponta e a quantos cm dela pega a esquerda."""
    return dict(mao_d=(de, x, y, z, *ponta, 0, 0, 0, 0, 0, 0), pega=(pega,))


def do_shen(chaves, *varas):
    """As pernas e o tronco são os mesmos do Long; as mãos, não."""
    return [(t, ritmo, {**{c: v for c, v in campos.items() if c not in ("mao_e", "mao_d")}, **com}) for (t, ritmo, campos), com in zip(chaves, varas)]


NO_PORTE = vara("peito", -19, 24, -30, (0.62, 0.22, 0.75), 50)
shen_ = {nome: esquiva("Shen_Esquiva" + nome, do_shen(chaves, *varas), "", com_o_bastao_na_mao) for nome, chaves, varas in (
    ("Frente", NA_FRENTE, (NO_PORTE, vara("peito", -22, 16, -38, (0.10, -0.35, 0.93), 20), vara("peito", -24, 4, -40, (-0.10, -0.97, 0.12), -30),
                           vara("peito", -24, 4, -40, (-0.10, -0.98, 0.06), -30), vara("peito", -22, 10, -38, (-0.05, -0.75, 0.60), -30),
                           vara("alvo", -16, 40, 86, (0.02, 0.96, 0.26), 40), vara("alvo", -18, 34, 88, (0.05, 0.92, 0.38), 42))),
    ("Tras", PARA_TRAS, (NO_PORTE, vara("alvo", -19, 34, 92, (0.24, 0.84, 0.48), 48), vara("alvo", -18, 34, 82, (0.12, 0.95, 0.28), 46),
                         vara("alvo", -18, 30, 79, (0.10, 0.96, 0.24), 46), vara("alvo", -18, 20, 78, (0.10, 0.96, 0.26), 46),
                         vara("alvo", -18, 4, 82, (0.12, 0.92, 0.36), 46), vara("alvo", -18, 6, 86, (0.16, 0.88, 0.44), 48))),
    ("Esquerda", PARA_A_ESQUERDA, (NO_PORTE, vara("peito", -20, 24, -30, (0.80, 0.40, 0.45), 48), vara("peito", -26, 22, -26, (0.98, 0.12, 0.10), 46),
                                   vara("peito", -26, 22, -26, (0.98, 0.12, 0.06), 46), vara("peito", -24, 22, -28, (0.90, 0.40, 0.10), 46),
                                   vara("peito", -22, 22, -30, (0.45, 0.86, 0.22), 46), vara("peito", -21, 22, -30, (0.42, 0.80, 0.42), 48))),
    ("Direita", de_espelho(PARA_A_ESQUERDA), (NO_PORTE, vara("peito", -14, 24, -30, (0.62, 0.40, 0.68), 48), vara("peito", -12, 24, -30, (0.80, 0.30, 0.52), 46),
                                              vara("peito", -12, 24, -30, (0.80, 0.34, 0.48), 46), vara("peito", -14, 24, -30, (0.66, 0.60, 0.45), 46),
                                              vara("peito", -18, 22, -30, (0.40, 0.84, 0.36), 46), vara("peito", -19, 22, -30, (0.42, 0.78, 0.47), 48))))}

# ── 3. A poeira, as sombras e o brilho ────────────────────────────────────────────────────
ADITIVO = dict(blend_mode=unreal.BlendMode.BLEND_ADDITIVE, shading_model=unreal.MaterialShadingModel.MSM_UNLIT)
s = sistema("NS_PoeiraDoPasso")         # um sopro baixo, do pé que empurra e do que freia
Emissor(s, "Poeira", "OmnidirectionalBurst", carregar(EFEITOS + "/M_Bastao_Poeira")).por("SpawnBurst_Instantaneous", Spawn_Count=9).corpo(
    (0.3, 0.7), (24.0, 52.0), 10.0, (40.0, 190.0), peso=30.0, freio=3.4, cresce=(0.6, 2.0), forca=0.8)
ns_passo = fechar(s)
OURO = (1.0, 0.62, 0.16)


def do_dado(m, nome, lugar, y):
    """O que o jogo escreve no dado da peça (UPDSComponenteRastro): a força no lugar 4 e o ouro no 5."""
    return no(m, unreal.MaterialExpressionScalarParameter, -900, y, parameter_name=nome, default_value=0.0, use_custom_primitive_data=True, primitive_data_index=lugar), ""


def de_cor(m, nome, valor, y, **mais_):
    return no(m, unreal.MaterialExpressionVectorParameter, -900, y, parameter_name=nome, default_value=unreal.LinearColor(*valor), **mais_)


def so_luz(m, codigo, expoente, entradas):
    """Um corpo que é só luz, mais forte no contorno: Beira vai de 0, de frente para a câmera, a 1, de perfil."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    beira = no(m, unreal.MaterialExpressionFresnel, -900, 500, exponent=expoente, base_reflect_fraction=0.0)
    luz = conta(m, codigo, TRES, dict(entradas, Beira=(beira, "")), 0)
    me.connect_material_property(luz, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)


def da_sombra(m):
    so_luz(m, "return lerp(lerp(Cor, Jogador.rgb, Jogador.a), Ouro, saturate(Dourada)) * (0.05 + 1.3 * Beira) * (1 + Dourada) * Brilho * Forca;", 1.8, {
        "Cor": (de_cor(m, "Cor", (1, 1, 1, 1), -500), "RGB"), "Ouro": (de_cor(m, "Ouro", (*OURO, 1), -300), "RGB"),
        "Jogador": (de_cor(m, "CorDoJogador", (0, 0, 0, 0), -100, use_custom_primitive_data=True, primitive_data_index=0), "RGBA"),
        "Brilho": (no(m, unreal.MaterialExpressionScalarParameter, -900, 100, parameter_name="Brilho", default_value=1.0), ""),
        "Forca": do_dado(m, "Forca", 4, 200), "Dourada": do_dado(m, "Dourada", 5, 300)})


def do_contra(m):
    """O chi na beira do corpo, subindo em ondas dos pés para a cabeça."""
    so_luz(m, "return Ouro * (0.03 + 2.0 * Beira * (0.7 + 0.3 * sin(Tempo * 15 - Lugar.z * 0.07))) * Brilho * Forca;", 2.4, {
        "Ouro": (de_cor(m, "Ouro", (*OURO, 1), -300), "RGB"), "Tempo": (no(m, unreal.MaterialExpressionTime, -900, -100), ""),
        "Lugar": (no(m, unreal.MaterialExpressionWorldPosition, -900, 0), ""),
        "Brilho": (no(m, unreal.MaterialExpressionScalarParameter, -900, 100, parameter_name="Brilho", default_value=1.0), ""),
        "Forca": do_dado(m, "Forca", 4, 200)})


m_sombra, m_contra = material("M_SombraDoPasso", da_sombra, **ADITIVO), material("M_Contra", do_contra, **ADITIVO)
CORES = {"Long": (1.0, 0.34, 0.07), "Shen": (0.80, 0.62, 0.40)}      # sozinho, a sombra tem a cor do elemento: o fogo e a pedra
sombra_de = {}
for quem, cor_ in CORES.items():
    mi = criar("MI_SombraDo" + quem, EFEITOS, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    me.set_material_instance_parent(mi, m_sombra)
    me.set_material_instance_vector_parameter_value(mi, "Cor", unreal.LinearColor(*cor_, 1))
    me.update_material_instance(mi)
    biblioteca.save_loaded_asset(mi)
    sombra_de[quem] = mi

# ── 4. O analógico direito ──────────────────────────────────────────────────────────────
direcional = por_campos(criar("IA_Direcional", ENTRADA, unreal.InputAction, unreal.InputAction_Factory()), value_type=unreal.InputActionValueType.AXIS2D)
biblioteca.save_loaded_asset(direcional, only_if_is_dirty=False)
imc = carregar(ENTRADA + "/IMC_Luta")
imc.unmap_all_keys_from_action(direcional)
imc.map_key(direcional, por_campos(unreal.Key(), key_name="Gamepad_Right2D"))
# O map_key devolve uma cópia: a zona morta entra na lista guardada no mapa.
dados = imc.get_editor_property("default_key_mappings")
lista = list(dados.get_editor_property("mappings"))
dela = [m for m in lista if m.get_editor_property("action") == direcional]
if len(dela) != 1:
    raise RuntimeError("o analógico direito ficou com %d ligações no IMC_Luta" % len(dela))
dela[0].set_editor_property("modifiers", [por_campos(unreal.new_object(unreal.InputModifierDeadZone, outer=imc), lower_threshold=0.25)])
imc.set_editor_property("default_key_mappings", por_campos(dados, mappings=lista))
biblioteca.save_loaded_asset(imc, only_if_is_dirty=False)

# ── 5. Os monges ──────────────────────────────────────────────────────────────────
exec("def avisos(" + DO_09.split("def avisos(")[1].split("\n\n\n")[0])
for quem, passos_dele in (("Long", long_), ("Shen", shen_)):
    for am in passos_dele.values():
        am.set_editor_property("blend_out_trigger_time", 0.0)       # segura a base baixa até o fim, e só então volta a andar
        avisos(am, *((quando, None, ns_passo, dict(location_offset=unreal.Vector(0.0, 0.0, 6.0))) for quando in (0.03, 0.29)))
    bp = carregar(LUTADORES + "/BP_" + quem)
    padrao = unreal.get_default_object(bp.generated_class())
    padrao.set_editor_property("acao_direcional", direcional)
    por_campos(padrao.get_editor_property("combate"), **{"montagem_esquiva_" + lado.lower(): am for lado, am in passos_dele.items()})
    por_campos(padrao.get_editor_property("som"), passo=passos, tempo_parando=[tempo_para])
    por_campos(padrao.get_editor_property("rastro"), material_da_sombra=sombra_de[quem], material_do_contra=m_contra)
    guardar(bp)

unreal.log_warning("[PC-18] Esquiva montada: 4 passos para cada monge, com rastro, poeira, som e o brilho do contra-ataque.")

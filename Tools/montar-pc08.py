# PUNHOS DE SHAOLIN — monta o Pátio do Templo, a fase 1 inteira (depois do montar-pc07.py).
# Antes, fora da Unreal:
#   blender -b --factory-startup -P Tools/blender/modelar-templo.py    →  Art/Templo/*.fbx e pecas.json
#   blender -b --factory-startup -P Tools/gerar-fundo.py               →  Art/Fundo/*.png
#   python Tools/gerar-pinceladas.py                                   →  Art/Interface/*.png
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc08.py
# Com os cartões seguintes já montados, usar o refazer-patio.py: este refaz também o HUD, a Garra e o Bruto como eram no PC-08.
# Pode rodar de novo: refaz tudo, inclusive o mapa (o que se mexer à mão nele se perde: mexer na planta_do_patio.py).
# Cria em Content/PunhosDeShaolin:
#   Templo/     as peças do cenário e as cores delas                   Fundo/  a noite, a lua e as serras pintadas
#   Lutadores/  BP_Garra e BP_Bruto (o corpo do Sombra em outra cor)     Itens/  BP_Cha e BP_Pergaminho
#   Interface/  as pinceladas, WBP_PainelDoJogador, WBP_Luta e WBP_FimDeJogo (o BP_HudDaLuta passa a mostrá-las)
#   Entrada/    IA_Pausar (Esc e Start) no IMC_Luta, e BP_ControleDoJogador
#   Mapas/      L_Fase1_Patio, com a luz do L_PatioNoite
import json
import os
import sys

import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"
sys.path.insert(0, PASTA)
import planta_do_patio as planta


def do_pc07(de, ate):
    """Um pedaço do montar-pc07.py: da linha seguinte à marca `de` até a marca `ate`."""
    texto = open(PASTA + "montar-pc07.py", encoding="utf-8").read()
    if de:
        texto = texto.split(de)[1].split("\n", 1)[1]
    return texto.split(ate)[0]


# Só as funções e os nomes de pasta.
exec(do_pc07(None, "# O que é refeito do zero"))
exec("def por_campos" + open(PASTA + "montar-pc07.py", encoding="utf-8").read().split("def por_campos")[1].split("sm_estrela = peca_de_fora")[0])
m_pano = carregar(EFEITOS + "/M_Pano")
exec("def tinta" + open(PASTA + "montar-pc07.py", encoding="utf-8").read().split("def tinta")[1].split("preto = tinta")[0])
sm_capuz, sm_mantelete, sm_faixa = (carregar(LUTADORES + "/" + n) for n in ("SM_Capuz", "SM_Mantelete", "SM_Faixa"))
forro = carregar(LUTADORES + "/MI_Forro")
leitura = unreal.AnimationLibrary
exec(do_pc07("# ── 5. Vestir o Manny", "bp_sombra = carregar"))
exec(do_pc07("# ── 6. A barra do chefe", 'tela = Tela("WBP_BarraDoChefe"'))

SOM_DO_GOLPE = {"impacto_de_pancada": ["S_Pancada_1", "S_Pancada_2", "S_Pancada_3", "S_Pancada_4"], "pano": ["S_Pano_1", "S_Pano_2", "S_Pano_3"],
                "bloqueio": ["S_Defesa_1", "S_Defesa_2"], "osso": ["S_Osso_1"]}


def dar_som(padrao):
    """O golpe que se ouve, igual para todos: quem escolhe as camadas, o volume e o tom é o jogo (Nucleo/PDSSom.h)."""
    for campo, nomes in SOM_DO_GOLPE.items():
        SOM_DO_GOLPE[campo] = [importar("Art/Sons/%s.wav" % n, SONS, n) if isinstance(n, str) else n for n in nomes]
    por_campos(padrao.get_editor_property("som"), **SOM_DO_GOLPE)


TEMPLO, ITENS, PATIO, FUNDO = ("/Game/PunhosDeShaolin/" + p for p in ("Templo", "Itens", "Patio", "Fundo"))
MAPA = MAPAS + "/L_Fase1_Patio"
for velho in ("Interface/WBP_PainelDoJogador", "Interface/WBP_Luta", "Interface/WBP_FimDeJogo"):
    if os.path.exists(CONTEUDO + velho + ".uasset"):
        os.remove(CONTEUDO + velho + ".uasset")

# ── 1. As peças do templo, com os materiais do pátio ──────────────────────────────────────────────────────


def dupla_face(mi):
    por_campos(mi, base_property_overrides=por_campos(unreal.MaterialInstanceBasePropertyOverrides(), override_two_sided=True, two_sided=True))
    me.update_material_instance(mi)
    biblioteca.save_loaded_asset(mi)
    return mi


def do_templo(nome, cor_, **mais):
    return tinta(nome, cor_, pasta=TEMPLO, **mais)


CORES = {nome: carregar(PATIO + "/M_PC02_" + de) for nome, de in (
    ("Pedra", "PedraSeca"), ("Laca", "Madeira"), ("Telha", "Telha"), ("Bronze", "Bronze"), ("Papel", "PapelAceso"), ("Janela", "Janela"),
    ("Brasa", "Brasa"), ("Ferro", "Ferro"), ("Reboco", "Reboco"))}
CORES.update(
    Madeira=do_templo("MI_TemploMadeira", (0.085, 0.045, 0.024), aspereza=0.6), Ouro=do_templo("MI_TemploOuro", (0.72, 0.45, 0.14), aspereza=0.32, metal=1.0),
    Couro=do_templo("MI_TemploCouro", (0.42, 0.31, 0.19), aspereza=0.6), Corda=do_templo("MI_TemploCorda", (0.28, 0.20, 0.11), aspereza=0.9),
    Terra=do_templo("MI_TemploTerra", (0.030, 0.021, 0.014), aspereza=1.0), Barro=do_templo("MI_TemploBarro", (0.16, 0.065, 0.03), aspereza=0.28), Bambu=do_templo("MI_TemploBambu", (0.12, 0.18, 0.04), aspereza=0.42),
    Pano=dupla_face(do_templo("MI_TemploPano", (0.26, 0.012, 0.012), aspereza=0.85)), Folha=dupla_face(do_templo("MI_TemploFolha", (0.035, 0.085, 0.015), aspereza=0.55)))
molhada = carregar(PATIO + "/M_PC02_PedraMolhada")
for m in [m_pano, molhada] + [m for m in CORES.values() if isinstance(m, unreal.Material)]:
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NANITE)
    biblioteca.save_loaded_asset(m)

PINTURAS, JA_PINTADAS = [], {}
for c in planta.FUNDO:
    if c["nome"] in JA_PINTADAS:
        PINTURAS.append(JA_PINTADAS[c["nome"]])
        continue
    t = importar("Art/Fundo/%s.png" % c["nome"], FUNDO, c["nome"])
    por_campos(t, compression_settings=unreal.TextureCompressionSettings.TC_BC7, virtual_texture_streaming=False, address_y=unreal.TextureAddress.TA_CLAMP)
    biblioteca.save_loaded_asset(t)
    PINTURAS.append(t)
    JA_PINTADAS[c["nome"]] = t


def pintado(m):
    """Uma pintura do Tools/gerar-fundo.py acesa por si, sem a névoa nem a exposição do mapa: a cor da tela é a do papel. O que é
    quase branco (a lua, a janela do mirante) passa do branco, para brilhar."""
    canto = no(m, unreal.MaterialExpressionTextureCoordinate, -900, 0)
    vezes_ = no(m, unreal.MaterialExpressionScalarParameter, -900, 160, parameter_name="Vezes", default_value=1.0)
    lugar = conta(m, "return float2((UV.x - 0.5) * Vezes + 0.5, UV.y);", unreal.CustomMaterialOutputType.CMOT_FLOAT2, {"UV": (canto, ""), "Vezes": (vezes_, "")}, 0)
    figura = no(m, unreal.MaterialExpressionTextureSampleParameter2D, -600, 300, parameter_name="Pintura", texture=PINTURAS[0],
                sampler_type=unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
    cor = conta(m, "return Cor * (1 + 3 * smoothstep(0.55, 0.9, max(Cor.r, Cor.g)));", unreal.CustomMaterialOutputType.CMOT_FLOAT3, {"Cor": (figura, "RGB")}, 300)
    olho = no(m, unreal.MaterialExpressionEyeAdaptationInverse, -100, 300)
    if not (me.connect_material_expressions(lugar, "", figura, "UVs") and me.connect_material_expressions(cor, "", olho, "")
            and me.connect_material_property(olho, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
            and me.connect_material_property(figura, "A", unreal.MaterialProperty.MP_OPACITY)):
        raise RuntimeError("não liguei o M_Fundo")


m_fundo = material("M_Fundo", pintado, shading_model=unreal.MaterialShadingModel.MSM_UNLIT, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT,
                   use_translucency_vertex_fog=False, output_translucent_velocity=True)

fichas = json.load(open(RAIZ + "Art/Templo/pecas.json", encoding="utf-8"))
solidas = {p["nome"] for p in planta.PECAS if p["solida"]}
MALHAS = {}
for nome in sorted({p["nome"] for p in planta.PECAS}):
    malha = peca_de_fora(nome, TEMPLO, fichas[nome]["lado"], "Templo")
    slots = [str(s.get_editor_property("material_slot_name")) for s in malha.get_editor_property("static_materials")]
    if sorted(slots) != sorted(fichas[nome]["materiais"]):
        raise RuntimeError("%s chegou com os materiais %s; a ficha diz %s" % (nome, slots, fichas[nome]["materiais"]))
    for i, slot in enumerate(slots):
        malha.set_material(i, molhada if nome == "SM_Lajes" else CORES[slot])
    por_campos(malha.get_editor_property("body_setup"), collision_trace_flag=unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
    nanite = malha.get_editor_property("nanite_settings")
    nanite.set_editor_property("enabled", nome not in ("SM_Varal", "SM_Estandarte"))
    malha.set_editor_property("nanite_settings", nanite)
    biblioteca.save_loaded_asset(malha)
    MALHAS[nome] = malha

# ── 2. A Garra e o Bruto: o corpo do Sombra, em outra cor ─────────────────────────────────────────────────
bp_sombra = carregar(LUTADORES + "/BP_Sombra")
da_sombra = unreal.get_default_object(bp_sombra.generated_class()).get_editor_property("combate")
soco = {n: carregar(ANIMS + "/AM_Long_" + n[0].upper() + n[1:]) for n in ("soco1", "soco2", "soco3", "chute")}
instantes = {"soco1": 0.40, "soco2": 0.45, "soco3": 0.48, "chute": 0.62}
INIMIGOS = {"sombra": bp_sombra, "mestreSombra": carregar(LUTADORES + "/BP_MestreSombra")}
for id_, nome, escala, pano, faixa_ in (
        ("garra", "BP_Garra", 1.06, tinta("MI_PanoDaGarra", (0.13, 0.012, 0.010), (1.0, 0.13, 0.05), 0.7), "MI_Aco"),
        ("bruto", "BP_Bruto", 1.38, tinta("MI_PanoDoBruto", (0.115, 0.070, 0.036), (0.75, 0.40, 0.13), 0.8), "MI_FaixaDoCla")):
    bp, padrao = blueprint(nome, LUTADORES, unreal.PDSInimigo)
    corpo_de_manny(padrao, pano, escala)
    combate_de(padrao, da_sombra, soco, instantes, {})
    por_campos(padrao, id_do_lutador=id_)
    dar_som(padrao)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    vestir_o_cla(bp, pano, carregar(LUTADORES + "/" + faixa_))
    guardar(bp)
    INIMIGOS[id_] = bp

# ── 3. O chá e o pergaminho ───────────────────────────────────────────────────────────────────────────────
papel = tinta("MI_ItemPapel", (0.55, 0.43, 0.25), (0.35, 0.22, 0.06), 0.8)
vermelho = carregar(LUTADORES + "/MI_FaixaDoCla")
ITEM = {}
for nome, peca_, lado, som, tintas in (
        ("BP_Cha", "SM_Bule", 22.3, "S_Pegar_Cha", None),
        ("BP_Pergaminho", "SM_Pergaminho", 31.1, "S_Pegar_Pergaminho", [papel, CORES["Madeira"], vermelho])):
    malha = peca_de_fora(peca_, ITENS, lado)
    for i in range(len(malha.get_editor_property("static_materials"))):
        malha.set_material(i, tintas[i] if tintas else CORES["Barro"])
    biblioteca.save_loaded_asset(malha)
    bp, padrao = blueprint(nome, ITENS, unreal.PDSItem)
    tipo_atual = padrao.get_editor_property("tipo")
    por_campos(padrao, tipo=getattr(type(tipo_atual), nome[3:].upper()), som_de_pegar=importar("Art/Sons/%s.wav" % som, SONS, som))
    # Maior que o de verdade: no chão, com a câmera longe, precisa se achar num relance.
    por_campos(padrao.get_editor_property("malha"), static_mesh=malha, relative_scale3d=unreal.Vector(1.8, 1.8, 1.8))
    guardar(bp)
    ITEM[nome] = bp

# ── 4. A interface ────────────────────────────────────────────────────────────────────────────────────────
PINCEL = {}
for nome in ("T_Pincelada", "T_PinceladaFina", "T_Circulo", "T_Seta", "T_Mancha"):
    t = importar("Art/Interface/%s.png" % nome, INTERFACE, nome)
    por_campos(t, compression_settings=unreal.TextureCompressionSettings.TC_EDITOR_ICON, lod_group=unreal.TextureGroup.TEXTUREGROUP_UI,
               mip_gen_settings=unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
    biblioteca.save_loaded_asset(t)
    PINCEL[nome] = t
VERMELHO, AMBAR, DOURADO, TINTA = (0.42, 0.012, 0.016), (0.85, 0.46, 0.10), (0.80, 0.50, 0.12), (0.006, 0.005, 0.007)
ESCONDIDO, VISTO = unreal.SlateVisibility.COLLAPSED, unreal.SlateVisibility.HIT_TEST_INVISIBLE


def de_tinta(nome, c=(1, 1, 1), alfa=1.0, tamanho=(32, 32)):
    return por_campos(unreal.SlateBrush(), resource_object=PINCEL[nome], tint_color=cor(c, alfa), draw_as=unreal.SlateBrushDrawType.IMAGE,
                      image_size=por_campos(unreal.DeprecateSlateVector2D(), x=tamanho[0], y=tamanho[1]))


def raiz_de(tela):
    r = tela.raiz()
    if not isinstance(r, unreal.CanvasPanel):
        raise RuntimeError("a raiz de %s nasceu %s, não CanvasPanel" % (tela.caminho, r))
    return r


def no_canto(lugar, ancora, x, y, tamanho=None, alinha=None):
    lugar.set_anchors(unreal.Anchors(unreal.Vector2D(*ancora), unreal.Vector2D(*ancora)))
    lugar.set_alignment(unreal.Vector2D(*(alinha or ancora)))
    lugar.set_position(unreal.Vector2D(x, y))
    if tamanho:
        lugar.set_size(unreal.Vector2D(*tamanho))
    else:
        lugar.set_auto_size(True)


def imagem(tela, nome, dentro, textura_, c, alfa, onde):
    peca_, lugar = tela.nova(unreal.Image, nome, dentro)
    por_campos(peca_, brush=de_tinta(textura_, tamanho=onde[2]), color_and_opacity=unreal.LinearColor(*c, alfa))
    no_canto(lugar, (0, 0), *onde)
    return peca_


def barra_de_tinta(tela, nome, dentro, textura_, c, onde):
    """A tinta aparece até onde a barra vai (máscara), em vez de espremer a pincelada."""
    peca_, lugar = tela.nova(unreal.ProgressBar, nome, dentro)
    nada = pincel((0, 0, 0), 0.0, True)
    por_campos(peca_, widget_style=por_campos(unreal.ProgressBarStyle(), background_image=nada, fill_image=de_tinta(textura_, tamanho=onde[2]), marquee_image=nada),
               fill_color_and_opacity=unreal.LinearColor(*c, 1), percent=1.0, bar_fill_style=unreal.ProgressBarFillStyle.MASK)
    no_canto(lugar, (0, 0), *onde)


def texto(tela, nome, dentro, tamanho, espaco, c, x, y, ancora=(0, 0), lado=unreal.TextJustify.LEFT):
    peca_, lugar = tela.nova(unreal.TextBlock, nome, dentro)
    letreiro(peca_, tamanho, espaco, c, 2 if tamanho < 40 else 4)
    peca_.set_editor_property("justification", lado)
    no_canto(lugar, ancora, x, y)
    return peca_


# O canto de um jogador: 430 x 170.
painel = Tela("WBP_PainelDoJogador", unreal.PDSPainelDoJogador)
faixa_, lugar = painel.nova(unreal.CanvasPanel, "Faixa", raiz_de(painel))
no_canto(lugar, (0, 0), 0, 0, (430, 170))
imagem(painel, "Marca", faixa_, "T_Circulo", (1, 1, 1), 1.0, (0, 0, (84, 84)))
texto(painel, "Vidas", faixa_, 22, 0, MARFIM, 42, 42, (0, 0)).get_editor_property("slot").set_alignment(unreal.Vector2D(0.5, 0.5))
texto(painel, "Nome", faixa_, 19, 160, MARFIM, 94, 0)
texto(painel, "Pontos", faixa_, 17, 60, DOURADO, 424, 2).get_editor_property("slot").set_alignment(unreal.Vector2D(1, 0))
imagem(painel, "FundoDaVida", faixa_, "T_Pincelada", TINTA, 0.85, (88, 30, (340, 26)))
barra_de_tinta(painel, "Perdida", faixa_, "T_Pincelada", AMBAR, (92, 32, (330, 21)))
barra_de_tinta(painel, "Vida", faixa_, "T_Pincelada", VERMELHO, (92, 32, (330, 21)))
imagem(painel, "FundoDoChi", faixa_, "T_PinceladaFina", TINTA, 0.8, (90, 60, (250, 14)))
barra_de_tinta(painel, "Chi", faixa_, "T_PinceladaFina", DOURADO, (93, 61, (242, 11)))
texto(painel, "Combo", faixa_, 34, 40, MARFIM, 8, 100)
guardar(painel.bp)

luta = Tela("WBP_Luta", unreal.PDSTelaDaLuta)
raiz = raiz_de(luta)
for n in range(4):   # lado a lado no alto; quem não joga some
    _, lugar = luta.nova(painel.bp.generated_class(), "Painel%d" % (n + 1), raiz)
    no_canto(lugar, (0, 0), 44 + 462 * n, 34, (430, 170))
texto(luta, "Aviso", raiz, 64, 300, MARFIM, 0, 0, (0.5, 0.27), unreal.TextJustify.CENTER).get_editor_property("slot").set_alignment(unreal.Vector2D(0.5, 0.5))
siga, lugar = luta.nova(unreal.HorizontalBox, "Siga", raiz)
no_canto(lugar, (1, 0.45), -70, 0, None, (1, 0.5))
peca_, lugar = luta.nova(unreal.TextBlock, "TextoDoSiga", siga)
letreiro(peca_, 44, 200, MARFIM, 3)
lugar.set_vertical_alignment(NO_MEIO)
peca_, lugar = luta.nova(unreal.Image, "Seta", siga)
por_campos(peca_, brush=de_tinta("T_Seta", tamanho=(92, 92)), color_and_opacity=unreal.LinearColor(*DOURADO, 1))
guardar(luta.bp)

fim = Tela("WBP_FimDeJogo", unreal.PDSFimDeJogo)
tudo, lugar = fim.nova(unreal.Overlay, "Tudo", raiz_de(fim))
lugar.set_anchors(unreal.Anchors(unreal.Vector2D(0, 0), unreal.Vector2D(1, 1)))
lugar.set_offsets(unreal.Margin(0, 0, 0, 0))
veu, lugar = fim.nova(unreal.Border, "Veu", tudo)
por_campos(veu, background=pincel((1, 1, 1)), brush_color=unreal.LinearColor(0.004, 0.002, 0.003, 0.78))
lugar.set_horizontal_alignment(ENCHE)
lugar.set_vertical_alignment(ALTO)
coluna_, lugar = fim.nova(unreal.VerticalBox, "Coluna", tudo)
lugar.set_horizontal_alignment(MEIO)
lugar.set_vertical_alignment(NO_MEIO)
peca_, lugar = fim.nova(unreal.TextBlock, "Titulo", coluna_)
letreiro(peca_, 88, 420, MARFIM, 4)
lugar.set_horizontal_alignment(MEIO)
lugar.set_padding(unreal.Margin(0, 0, 0, 54))
botao, lugar = fim.nova(unreal.Button, "Tentar", coluna_)
lugar.set_horizontal_alignment(MEIO)
aceso = de_tinta("T_Pincelada", (0.62, 0.02, 0.022), 1.0, (420, 84))
por_campos(botao, widget_style=por_campos(unreal.ButtonStyle(), normal=de_tinta("T_Pincelada", VERMELHO, 0.95, (420, 84)), hovered=aceso, pressed=aceso,
                                          normal_padding=unreal.Margin(70, 20, 70, 20), pressed_padding=unreal.Margin(70, 22, 70, 18)))
peca_, _ = fim.nova(unreal.TextBlock, "TextoDoTentar", botao)
letreiro(peca_, 30, 120, MARFIM, 2)
guardar(fim.bp)

bp_hud, padrao = blueprint("BP_HudDaLuta", INTERFACE, unreal.PDSHudDaLuta)
padrao.set_editor_property("telas", [luta.bp.generated_class(), carregar(INTERFACE + "/WBP_BarraDoChefe").generated_class(), fim.bp.generated_class()])
guardar(bp_hud)


def ligar(mapa, acao, *teclas):
    """Põe as teclas da ação no mapa de controle, se ainda não estão lá."""
    if all(m.get_editor_property("action") != acao for m in mapa.get_editor_property("default_key_mappings").get_editor_property("mappings")):
        for tecla in teclas:
            mapa.map_key(acao, por_campos(unreal.Key(), key_name=tecla))
    # O map_key não marca o asset como mudado: sem forçar, as teclas não iam para o disco.
    biblioteca.save_loaded_asset(mapa, only_if_is_dirty=False)


# Esc e Start param a luta e a trazem de volta (o menu da pausa é do PC-26): sair da janela pausa, e sem eles não haveria volta.
pausar = por_campos(criar("IA_Pausar", ENTRADA, unreal.InputAction, unreal.InputAction_Factory()), trigger_when_paused=True)
biblioteca.save_loaded_asset(pausar, only_if_is_dirty=False)
ligar(carregar(ENTRADA + "/IMC_Luta"), pausar, "Escape", "Gamepad_Special_Right")
bp_controle, padrao = blueprint("BP_ControleDoJogador", ENTRADA, unreal.PDSControleDoJogador)
por_campos(padrao, acao_pausar=pausar)
guardar(bp_controle)
# A caixa de acerto na tela era do ensaio do PC-03 (golpe a golpe); na fase, ela aparecia no meio da luta.
bp_long = carregar(LUTADORES + "/BP_Long")
por_campos(unreal.get_default_object(bp_long.generated_class()).get_editor_property("combate"), mostrar_acerto=False)
for bp in (bp_long, bp_sombra, INIMIGOS["mestreSombra"]):
    dar_som(unreal.get_default_object(bp.generated_class()))
    guardar(bp)
bp_modo = carregar(MAPAS + "/BP_ModoDeLuta")
por_campos(unreal.get_default_object(bp_modo.generated_class()), player_controller_class=bp_controle.generated_class())
guardar(bp_modo)

# ── 5. O mapa: a luz aprovada do L_PatioNoite e, no lugar das peças dele, a planta da fase ────────────────
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioNoite")
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
FICAM = {"PC02_Lua", "PC02_Atmosfera", "PC02_Ceu", "PC02_Nevoa", "PC02_Imagem"}
achados = {a.get_actor_label() for a in atores.get_all_level_actors()} & FICAM
if achados != FICAM:
    raise RuntimeError("faltam no L_PatioNoite: %s" % (FICAM - achados))
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label() not in FICAM and not isinstance(a, unreal.WorldSettings)])


def ator(classe, nome, onde, giro=(0, 0, 0)):
    """giro = (roll, pitch, yaw), a ordem do unreal.Rotator."""
    a = atores.spawn_actor_from_class(classe, unreal.Vector(*onde), unreal.Rotator(*giro))
    if not a:
        raise RuntimeError("não pus " + nome)
    a.set_actor_label(nome)
    return a


def parado(nome, malha, onde, giro=(0, 0, 0), escala=(1, 1, 1), solida=True, sombra=True, materiais=()):
    a = ator(unreal.StaticMeshActor, nome, onde, giro)
    c = a.static_mesh_component
    c.set_static_mesh(malha)
    for i, m in enumerate(materiais):
        c.set_material(i, m)
    a.set_actor_scale3d(unreal.Vector(*escala))
    c.set_collision_enabled(unreal.CollisionEnabled.QUERY_AND_PHYSICS if solida else unreal.CollisionEnabled.NO_COLLISION)
    c.set_cast_shadow(sombra)
    return a


for n, p in enumerate(planta.PECAS):
    # Deitar em volta do X tem o mesmo sinal aqui e no Blender: os dois espelhamentos (o Y e a mão do giro) se anulam.
    parado("%s_%03d" % (p["nome"][3:], n), MALHAS[p["nome"]], p["onde"], (p["tomba"], 0, p["giro"]), (p["escala"],) * 3, p["solida"],
           p["nome"] not in ("SM_LanternaDoFestival", "SM_Varal"))
cubo, plano = (carregar("/Engine/BasicShapes/" + n) for n in ("Cube", "Plane"))
for n, b in enumerate(planta.BLOCOS):
    (x, y, z), t = b["onde"], b["tamanho"]
    parado("Bloco_%02d" % n, cubo, (x, y, z + t[2] / 2.0), (0, 0, b["giro"]), [v / 100.0 for v in t], materiais=[CORES[b["material"]]])
# O chão em que se pisa é um só, liso e invisível: as lajes, cada uma fora do nível, são só para ver.
piso = parado("Piso", cubo, (4250, 0, -50), (0, 0, 0), (115, 18, 1))
piso.static_mesh_component.set_visibility(False)
# As beiras da luta: sem elas, quem era jogado por cima da balaustrada não voltava, e o Long se prendia atrás do pilar.
for nome, lado in (("Beira_Fundo", -1), ("Beira_Frente", 1)):
    muro_ = parado(nome, cubo, (4550, lado * (planta.BEIRA + 25), 400), (0, 0, 0), (110, 0.5, 12), sombra=False)
    muro_.set_actor_hidden_in_game(True)
    muro_.static_mesh_component.set_collision_profile_name("InvisibleWall")
    muro_.static_mesh_component.set_collision_response_to_all_channels(unreal.CollisionResponseType.ECR_IGNORE)
    muro_.static_mesh_component.set_collision_response_to_channel(unreal.CollisionChannel.ECC_PAWN, unreal.CollisionResponseType.ECR_BLOCK)
# O fundo, do mais longe ao mais perto, sempre desenhado nessa ordem e antes das labaredas.
DO_FUNDO = {}
for n, c in enumerate(planta.FUNDO):
    mi = DO_FUNDO.get(c["nome"])
    if not mi:
        mi = DO_FUNDO[c["nome"]] = criar("MI_" + c["nome"][2:], FUNDO, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
        me.set_material_instance_parent(mi, m_fundo)
        me.set_material_instance_texture_parameter_value(mi, "Pintura", PINTURAS[n])
        me.set_material_instance_scalar_parameter_value(mi, "Vezes", c["largura"] / c["repete"])
        biblioteca.save_loaded_asset(mi)
    cartao = parado("Fundo_%d" % n, plano, (c["x"], c["y"], c["topo"] - c["repete"] / 8.0), (90, 0, c["giro"]), (c["largura"] / 100.0, c["repete"] / 400.0, 1),
                    solida=False, sombra=False, materiais=[mi])
    cartao.static_mesh_component.set_editor_property("translucency_sort_priority", n - len(planta.FUNDO))
fogo_ = carregar(PATIO + "/M_PC02_Chama")
for n, (x, y, z, e) in enumerate(planta.FOGOS):
    for k, (dx, dy, largo, alto) in enumerate(((-14, 6, 95, 120), (18, -8, 80, 95), (2, 14, 60, 70))):
        parado("Labareda_%02d_%d" % (n, k), plano, (x + dx * e, y + dy, z + alto * e / 2), (90, 0, 0), (largo * e / 100.0, alto * e / 100.0, 1),
               solida=False, sombra=False, materiais=[fogo_])
tremula = carregar(PATIO + "/LF_PC02_Fogo")
for n, l in enumerate(planta.LUZES):
    c = ator(unreal.PointLight, "Luz_%02d" % n, l["onde"]).get_component_by_class(unreal.LocalLightComponent)
    c.set_mobility(unreal.ComponentMobility.MOVABLE)
    por_campos(c, intensity_units=unreal.LightUnits.LUMENS, intensity=l["lumens"], use_temperature=True, temperature=l["kelvin"],
               attenuation_radius=l["raio"], source_radius=16.0, cast_shadows=l["sombra"], volumetric_scattering_intensity=1.2)
    if l["fogo"]:
        c.set_editor_property("light_function_material", tremula)

# A lua vem de trás, e quem luta ficaria com a frente no escuro. Esta luz vem do lado da câmera e só pega nos lutadores (canal 1).
frente = ator(unreal.DirectionalLight, "Luz_Dos_Lutadores", (0, 0, 1600), (0, -32, -60)).get_component_by_class(unreal.DirectionalLightComponent)
frente.set_mobility(unreal.ComponentMobility.MOVABLE)
por_campos(frente, intensity=planta.LUZ_DOS_LUTADORES, use_temperature=True, temperature=4600, cast_shadows=False, atmosphere_sun_light=False,
           volumetric_scattering_intensity=0.0, indirect_lighting_intensity=0.0,
           lighting_channels=por_campos(unreal.LightingChannels(), channel0=False, channel1=True, channel2=False))

# A noite que se ouve: o vento e os grilos na fase inteira, e o fogo só perto de cada braseiro.
s_noite, s_fogo = (importar("Art/Sons/%s.wav" % n, SONS, n) for n in ("S_Noite", "S_Fogo"))
for s in (s_noite, s_fogo):
    s.set_editor_property("looping", True)
    biblioteca.save_loaded_asset(s)
por_campos(ator(unreal.AmbientSound, "Som_Da_Noite", (4500, 0, 300)).get_editor_property("audio_component"),
           sound=s_noite, volume_multiplier=0.4, allow_spatialization=False)
for n, (x, y, z, e) in enumerate(planta.FOGOS):
    c = ator(unreal.AmbientSound, "Som_Do_Fogo_%d" % n, (x, y, z)).get_editor_property("audio_component")
    perto = c.get_editor_property("attenuation_overrides")
    por_campos(perto, attenuation_shape_extents=unreal.Vector(1000, 0, 0), falloff_distance=1600.0)      # a câmera, que é quem ouve, fica a uns 15 m
    por_campos(c, sound=s_fogo, volume_multiplier=0.6 * e, pitch_multiplier=0.9 + 0.06 * (n % 4), override_attenuation=True, attenuation_overrides=perto)

diretor = ator(unreal.PDSDiretorDaFase, "Diretor", (0, 0, 0))
por_campos(diretor, fase=1, inclinacao_da_camera=planta.INCLINACAO, profundidade_da_arena=2.0 * planta.BEIRA - 160.0, tocar_cenas=False, mostrar_arena=False,
           inimigos={k: v.generated_class() for k, v in INIMIGOS.items()}, classe_do_cha=ITEM["BP_Cha"].generated_class(),
           classe_do_pergaminho=ITEM["BP_Pergaminho"].generated_class())
for n, (inicio, fim_, mais, sobe) in enumerate(planta.TRECHOS):
    t = ator(unreal.PDSTrechoDaCamera, "Trecho_%d" % n, ((inicio + fim_) / 2.0, 0, 150))
    por_campos(t, distancia_extra=mais, inclinacao_extra=sobe)
    t.get_editor_property("caixa").set_box_extent(unreal.Vector((fim_ - inicio) / 2.0, 450, 150))
for n, y in enumerate((-60, 100, -220, 260)):
    ator(unreal.PlayerStart, "Partida_%d" % (n + 1), (60 - 70 * (n // 2), y, 95)).set_editor_property("player_start_tag", str(n + 1))
mundo.get_world_settings().set_editor_property("default_game_mode", carregar(MAPAS + "/BP_ModoDeLuta").generated_class())
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
    raise RuntimeError("não consegui salvar o L_Fase1_Patio")

unreal.log_warning("[PC-08] Pátio do Templo montado: %d peças, %d luzes." % (len(planta.PECAS), len(planta.LUZES)))

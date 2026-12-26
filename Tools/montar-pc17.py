# PUNHOS DE SHAOLIN — monta a tela do santuário entre as fases (PC-17, PC-50 e PC-96; depois do montar-pc16.py).
# Antes, fora da Unreal, o altar e o gongo:
#   blender -b --factory-startup -t 7 -P Tools/blender/altar.py    →  Art/Interface/T_Santuario.png e T_Santuario_Chamas.png
#   python Tools/gerar-pinceladas.py                               →  Art/Interface/T_Conta.png
#   python Tools/gerar-sons.py                                     →  Art/Sons/S_Gongo.wav
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc17.py
# Pode rodar de novo: refaz tudo. Quem rodar de novo o montar-pc08.py roda este depois: ele refaz o BP_HudDaLuta sem o santuário.
# Cria em Content/PunhosDeShaolin:
#   Interface/  T_Santuario, T_Santuario_Chamas, T_Conta, WBP_LinhaDoSantuario, WBP_ColunaDoSantuario e WBP_Santuario (no BP_HudDaLuta)
#   Sons/       S_Gongo
import os

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
# Só as funções e os nomes de pasta.
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
for velho in ("WBP_LinhaDoSantuario", "WBP_ColunaDoSantuario", "WBP_Santuario"):
    if os.path.exists(CONTEUDO + "Interface/%s.uasset" % velho):
        os.remove(CONTEUDO + "Interface/%s.uasset" % velho)
PINCEL = {n: carregar(INTERFACE + "/" + n) for n in ("T_Pincelada", "T_PinceladaFina", "T_Circulo", "T_Seta", "T_Mancha")}
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])
SOM = {n: carregar(SONS + "/" + n) for n in ("S_Menu_Passar", "S_Menu_Escolher")}
SOM["S_Gongo"] = importar("Art/Sons/S_Gongo.wav", SONS, "S_Gongo")
por_campos(SOM["S_Gongo"], sound_class_object=carregar(SONS + "/SC_Efeitos"))
biblioteca.save_loaded_asset(SOM["S_Gongo"])
for nome in ("T_Santuario", "T_Santuario_Chamas", "T_Conta"):
    t = importar("Art/Interface/%s.png" % nome, INTERFACE, nome)
    por_campos(t, compression_settings=unreal.TextureCompressionSettings.TC_BC7, lod_group=unreal.TextureGroup.TEXTUREGROUP_UI,
               mip_gen_settings=unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
    biblioteca.save_loaded_asset(t)
    PINCEL[nome] = t
MEIA_LARGURA, LARGURA = 208, 428


def alinhar(lugar_, deitado, em_pe_, folga=(0, 0, 0, 0)):
    lugar_.set_horizontal_alignment(deitado)
    lugar_.set_vertical_alignment(em_pe_)
    lugar_.set_padding(unreal.Margin(*folga))


def figura(tela, nome, dentro, desenho, c, alfa, tamanho, deitado, em_pe_, folga=(0, 0, 0, 0)):
    peca_, lugar_ = tela.nova(unreal.Image, nome, dentro)
    por_campos(peca_, brush=de_tinta(desenho, tamanho=tamanho), color_and_opacity=unreal.LinearColor(*c, alfa))
    alinhar(lugar_, deitado, em_pe_, folga)
    return lugar_


def escrito(tela, nome, dentro, tamanho, espaco, c, deitado, em_pe_, folga=(0, 0, 0, 0), lado=unreal.TextJustify.CENTER, quebra=0.0):
    peca_, lugar_ = tela.nova(unreal.TextBlock, nome, dentro)
    letreiro(peca_, tamanho, espaco, c, 2 if tamanho < 40 else 4)
    por_campos(peca_, justification=lado, wrap_text_at=quebra)
    alinhar(lugar_, deitado, em_pe_, folga)
    return lugar_


def esticar(lugar_):
    lugar_.set_size(por_campos(unreal.SlateChildSize(), value=1.0, size_rule=unreal.SlateSizeRule.FILL))


# ── 1. Uma linha: o par de habilidades ou a melhoria ──────────────────────────────────────────────────────
linha = Tela("WBP_LinhaDoSantuario", unreal.PDSLinhaDoSantuario)
pilha, _ = linha.nova(unreal.Overlay, "Pilha")
par, lugar = linha.nova(unreal.HorizontalBox, "Par", pilha)
alinhar(lugar, MEIO, NO_MEIO, (0, 0, 0, 8))
for n in (1, 2):
    medida, lugar = linha.nova(unreal.SizeBox, "Medida%d" % n, par)
    medida.set_width_override(MEIA_LARGURA)
    medida.set_height_override(66)
    lugar.set_padding(unreal.Margin(2, 0, 2, 0))
    carta, _ = linha.nova(unreal.Overlay, "Carta%d" % n, medida)
    figura(linha, "Tinta%d" % n, carta, "T_Pincelada", (1, 1, 1), 1.0, (MEIA_LARGURA, 58), ENCHE, NO_MEIO)
    figura(linha, "Traco%d" % n, carta, "T_PinceladaFina", DOURADO, 1.0, (MEIA_LARGURA - 30, 7), MEIO, unreal.VerticalAlignment.V_ALIGN_BOTTOM)
    escrito(linha, "Nome%d" % n, carta, 16, 10, MARFIM, MEIO, NO_MEIO, (6, 0, 6, 2), quebra=MEIA_LARGURA - 14.0)
melhoria, lugar = linha.nova(unreal.SizeBox, "Melhoria", pilha)
melhoria.set_height_override(48)
alinhar(lugar, ENCHE, NO_MEIO)
carta, _ = linha.nova(unreal.Overlay, "CartaDaMelhoria", melhoria)
figura(linha, "Traco", carta, "T_Pincelada", VERMELHO, 0.9, (LARGURA - 16, 44), ENCHE, NO_MEIO)
fila, lugar = linha.nova(unreal.HorizontalBox, "Fila", carta)
alinhar(lugar, ENCHE, NO_MEIO, (18, 0, 16, 0))
esticar(escrito(linha, "Nome", fila, 15, 20, MARFIM, INICIO, NO_MEIO, lado=unreal.TextJustify.LEFT))
for n in (1, 2, 3):     # as contas do rosário
    figura(linha, "Conta%d" % n, fila, "T_Conta", DOURADO, 1.0, (20, 20), MEIO, NO_MEIO, (2, 0, 2, 0))
medida, lugar = linha.nova(unreal.SizeBox, "MedidaDoCusto", fila)
medida.set_width_override(96)
alinhar(lugar, MEIO, NO_MEIO)
escrito(linha, "Custo", medida, 16, 10, DOURADO, unreal.HorizontalAlignment.H_ALIGN_RIGHT, NO_MEIO, lado=unreal.TextJustify.RIGHT)
guardar(linha.bp)

# ── 2. A coluna de um jogador ─────────────────────────────────────────────────────────────────────────────
coluna = Tela("WBP_ColunaDoSantuario", unreal.PDSColunaDoSantuario)
medida, _ = coluna.nova(unreal.SizeBox, "Medida")
medida.set_width_override(LARGURA)
pilha, _ = coluna.nova(unreal.Overlay, "Pilha", medida)
fundo, lugar = coluna.nova(unreal.Border, "Fundo", pilha)
por_campos(fundo, background=pincel((1, 1, 1)), brush_color=unreal.LinearColor(0.006, 0.003, 0.003, 0.80))
alinhar(lugar, ENCHE, ALTO)
tudo, lugar = coluna.nova(unreal.VerticalBox, "Conteudo", pilha)
alinhar(lugar, ENCHE, ALTO, (4, 14, 4, 16))
cabeca, lugar = coluna.nova(unreal.HorizontalBox, "Cabeca", tudo)
alinhar(lugar, MEIO, NO_MEIO, (0, 0, 0, 14))
figura(coluna, "Marca", cabeca, "T_Circulo", (1, 1, 1), 1.0, (32, 32), MEIO, NO_MEIO, (0, 0, 12, 0))
escrito(coluna, "Nome", cabeca, 26, 160, MARFIM, MEIO, NO_MEIO)
_, lugar = coluna.nova(unreal.VerticalBox, "Linhas", tudo)
alinhar(lugar, ENCHE, ALTO)
medida, lugar = coluna.nova(unreal.SizeBox, "MedidaDaDescricao", tudo)     # três linhas de texto: a coluna não pula
medida.set_height_override(92)
alinhar(lugar, ENCHE, ALTO, (12, 10, 12, 0))
escrito(coluna, "Descricao", medida, 15, 0, MARFIM, MEIO, NO_MEIO, quebra=LARGURA - 40.0)
escrito(coluna, "Seguir", tudo, 18, 40, MARFIM, MEIO, NO_MEIO, (0, 8, 0, 0))
por_campos(unreal.get_default_object(coluna.bp.generated_class()), classe_da_linha=linha.bp.generated_class())
guardar(coluna.bp)

# ── 3. A tela: o altar, as chamas por cima dele, o título, a experiência e as colunas ─────────────────────
tela = Tela("WBP_Santuario", unreal.PDSTelaDoSantuario)
tudo, lugar = tela.nova(unreal.Overlay, "Tudo", raiz_de(tela))
lugar.set_anchors(unreal.Anchors(unreal.Vector2D(0, 0), unreal.Vector2D(1, 1)))
lugar.set_offsets(unreal.Margin(0, 0, 0, 0))
for nome, desenho in (("Altar", "T_Santuario"), ("Chamas", "T_Santuario_Chamas")):      # numa tela mais larga, a foto cresce e corta
    caixa_, lugar = tela.nova(unreal.ScaleBox, nome, tudo)
    caixa_.set_stretch(unreal.Stretch.SCALE_TO_FILL)
    alinhar(lugar, ENCHE, ALTO)
    figura(tela, "Foto" + nome, caixa_, desenho, (1, 1, 1), 1.0, (1920, 1080), MEIO, NO_MEIO)
em_cima, lugar = tela.nova(unreal.VerticalBox, "EmCima", tudo)
alinhar(lugar, MEIO, NO_MEIO)
escrito(tela, "Titulo", em_cima, 46, 420, MARFIM, MEIO, NO_MEIO)
escrito(tela, "Experiencia", em_cima, 24, 60, DOURADO, MEIO, NO_MEIO, (0, 6, 0, 22))
colunas, lugar = tela.nova(unreal.HorizontalBox, "Colunas", em_cima)
alinhar(lugar, MEIO, NO_MEIO)
for n in range(4):
    _, lugar = tela.nova(coluna.bp.generated_class(), "Coluna%d" % (n + 1), colunas)
    alinhar(lugar, MEIO, NO_MEIO, (12, 0, 12, 0))
escrito(tela, "Tempo", em_cima, 20, 60, MARFIM, MEIO, NO_MEIO, (0, 18, 0, 0))
por_campos(unreal.get_default_object(tela.bp.generated_class()), som_de_passar=SOM["S_Menu_Passar"], som_de_escolher=SOM["S_Menu_Escolher"],
           som_de_comprar=SOM["S_Gongo"])
guardar(tela.bp)

# ── 4. Na mão da tela da luta ─────────────────────────────────────────────────────────────────────────────
bp_hud = carregar(INTERFACE + "/BP_HudDaLuta")
padrao = unreal.get_default_object(bp_hud.generated_class())
outras = [t for t in padrao.get_editor_property("telas") if t and "WBP_Santuario" not in t.get_name()]
padrao.set_editor_property("telas", outras + [tela.bp.generated_class()])
guardar(bp_hud)
unreal.log_warning("[PC-17] Santuário montado: a linha, a coluna, a tela e %d telas na luta." % (len(outras) + 1))

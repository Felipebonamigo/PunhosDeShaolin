# PUNHOS DE SHAOLIN — o caminho vivo (PC-105, depois do montar-pc16.py): a legenda das falas na tela da luta e o que o lobo faz antes de notar o grupo.
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc105.py
# Pode rodar de novo. As tendas, os fogos, as raízes e os troncos do Bambuzal são do montar-pc83.py.
import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
PINCEL = {}
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])

luta = Tela.abrir("WBP_Luta")
if "CaixaDaFala" not in luta.pecas():
    caixa, lugar = luta.nova(unreal.VerticalBox, "CaixaDaFala", raiz_de(luta))
    no_canto(lugar, (0.5, 1), 0, -176)              # acima da barra do chefe
    for nome, tamanho, c in (("QuemEstaFalando", 24, DOURADO), ("TextoDaFala", 32, MARFIM)):
        peca_, encaixe = luta.nova(unreal.TextBlock, nome, caixa)
        letreiro(peca_, tamanho, 20, c, 2)
        por_campos(peca_, justification=unreal.TextJustify.CENTER, wrap_text_at=1180.0)
        encaixe.set_horizontal_alignment(unreal.HorizontalAlignment.H_ALIGN_CENTER)
    guardar(luta.bp)

lobo = carregar(LUTADORES + "/BP_LoboRaiz")
unreal.get_default_object(lobo.generated_class()).set_editor_property("montagem_do_que_faz", carregar("/Game/PunhosDeShaolin/Animacoes/AM_LoboRaiz_Mordida"))
guardar(lobo)
unreal.log_warning("[PC-105] Legenda das falas e o lobo que come: montados.")

# PUNHOS DE SHAOLIN — refaz só o Lobo-Raiz, com o corpo que o TRELLIS fez a partir dos desenhos (PC-106), sem mexer na Alma, no Guarda nem nos mapas.
# Antes, fora da Unreal (o caminho inteiro está em Tools/trellis/LEIAME.md):
#   blender -b --factory-startup -P Tools/blender/vestir-lobo.py                         →  Art/LoboRaiz/Traje
#   SO_QUEM=LoboRaiz blender -b --factory-startup -P Tools/blender/cortar-corpo.py       →  Art/Pecas/SM_LoboRaiz_*
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc106.py
# Pode rodar de novo. Tudo é do Tools/montar-pc15.py: este só escolhe os trechos do lobo e devolve a ele o que os cartões seguintes puseram.
import array
import csv
import json
import sys

import unreal

DO_12 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc12.py", encoding="utf-8").read()
exec(DO_12.split("import unreal\n", 1)[1].split("# O que é refeito do zero")[0])
for nome in ("Cabeca", "Braco_E", "Braco_D", "Perna_E", "Perna_D"):
    for peca in ("SM_LoboRaiz_", "SM_Toco_LoboRaiz_"):          # reimportada por cima, a peça guarda os encaixes de material do corpo antigo
        if os.path.exists(CONTEUDO + "Partes/%s%s.uasset" % (peca, nome)):
            os.remove(CONTEUDO + "Partes/%s%s.uasset" % (peca, nome))
do_15 = open(RAIZ + "Tools/montar-pc15.py", encoding="utf-8").read()
do_13 = open(RAIZ + "Tools/montar-pc13.py", encoding="utf-8").read()


def do_lobo_em(de, ate):
    """O trecho do montar-pc15.py que começa em `de` (com a linha dela) e para antes de `ate`."""
    return de + do_15.split(de, 1)[1].split(ate, 1)[0]


SOM = {n: carregar(SONS + "/" + n) for n in ("S_Lobo_Rosna", "S_Lobo_Morde", "S_Lobo_Salta", "S_Lobo_Gane", "S_Corpo_Cai")}
antes = unreal.get_default_object(carregar(LUTADORES + "/BP_LoboRaiz").generated_class())
faz, pedacos = antes.get_editor_property("montagem_do_que_faz").get_path_name(), list(antes.get_editor_property("sangue").get_editor_property("pedacos"))
exec(trecho("montar-pc12.py", "# ── 2. As poses", "# 1. Coice do Dragão"))
exec(do_lobo_em("# ── 3. O Lobo-Raiz", "# — até aqui o lobo —"))
for nome in ("avisos", "soa"):
    exec("def %s(" % nome + DO_09.split("def %s(" % nome)[1].split("\n\n\n")[0])
exec("def toca(" + DO_12.split("def toca(")[1].split("\n\n\n")[0])
exec(do_lobo_em('avisos(DELE["Mordida"]', "# ── 6. Os três"))
E = unreal.PDSEstado
exec("def escala_de(" + do_13.split("def escala_de(")[1].split("\n\n\n")[0])
exec(do_lobo_em("def poses(**de):", "bp_guarda, padrao"))
exec(do_lobo_em("bp_lobo, padrao = blueprint(", "# ── 7. Quem os chama").replace('DO_CLA = ("GuardaDaTorre", "LoboRaiz")', 'DO_CLA = ("LoboRaiz",)'))
padrao = unreal.get_default_object(bp_lobo.generated_class())
por_campos(padrao, montagem_do_que_faz=carregar(faz.split(".")[0]))
por_campos(padrao.get_editor_property("sangue"), pedacos=pedacos)
guardar(bp_lobo)
unreal.log_warning("[PC-106] o Lobo-Raiz novo: %d movimentos, %d pedaços de carne, %d níveis de detalhe." % (
    len(DELE) + len(PASSOS), len(pedacos), unreal.SkeletalMeshEditorSubsystem.get_lod_count(sk_lobo)))

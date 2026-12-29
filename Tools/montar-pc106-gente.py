# PUNHOS DE SHAOLIN — troca o corpo de uma pessoa do clã pelo que veio do desenho (PC-106), sem mexer nas outras.
# Antes, fora da Unreal: o caminho do Tools/trellis/LEIAME.md (até o Tools/trellis/textura-gente.py) e
#   SO_QUEM=Sombra blender -b --factory-startup -P Tools/blender/cortar-corpo.py       →  Art/Pecas/SM_Sombra_*
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc106-gente.py -Quem=Sombra
# Pode rodar de novo. Tudo é do montar-trajes.py (o corpo e a pintura) e do montar-pc11.py (o sangue na pintura e as partes arrancadas): este só escolhe os trechos.
import json
import os
import re

import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
exec(open(RAIZ_ + "Tools/montar-pc11.py", encoding="utf-8").read().split("import unreal\n", 1)[1].split("for velho in (")[0])
do_11 = open(RAIZ + "Tools/montar-pc11.py", encoding="utf-8").read()
QUEM = re.search(r"-quem=(\w+)", unreal.SystemLibrary.get_command_line(), re.I).group(1)
for nome in ("Cabeca", "Braco_E", "Braco_D", "Perna_E", "Perna_D"):
    for peca in ("SM_%s_" % QUEM, "SM_Toco_%s_" % QUEM):        # reimportada por cima, a peça guarda os encaixes de material do corpo antigo; sai antes de o Blueprint a abrir
        if os.path.exists(CONTEUDO + "Partes/%s%s.uasset" % (peca, nome)):
            os.remove(CONTEUDO + "Partes/%s%s.uasset" % (peca, nome))
exec(open(RAIZ + "Tools/montar-trajes.py", encoding="utf-8").read())
if set(FICHAS) != {QUEM} or set(PINTADOS) != {QUEM}:
    raise RuntimeError("diga quem, um só e já pintado: -Quem=Sombra")
SO_O_RUIDO = RUIDO.split("float r =")[0]
exec("def que_suja(" + do_11.split("def que_suja(")[1].split("\n\n\n")[0])
m_pintado = material("M_Pintado", lambda m: (de_pintado(m), que_suja(m)), two_sided=True)
me.set_material_usage(m_pintado, unreal.MaterialUsage.MATUSAGE_NANITE)
biblioteca.save_loaded_asset(m_pintado)
if DO_PANO:                                      # a peça que segue com a tinta dela (as lâminas): o montar-trajes.py refez o M_Traje sem o sangue
    m_traje = material("M_Traje", lambda m: (de_traje(m), que_suja(m)), two_sided=True)
    me.set_material_usage(m_traje, unreal.MaterialUsage.MATUSAGE_NANITE)
    biblioteca.save_loaded_asset(m_traje)
m_carne, m_osso, m_respingo, ns_pingo = (carregar(EFEITOS + "/" + n) for n in ("M_Carne", "M_Osso", "M_Sangue_Respingo", "NS_Sangue_Pingo"))
DO_CLA = (QUEM,)
exec("FICHAS = json.load(" + do_11.split("\nFICHAS = json.load(")[1].split("# ── 4. Quem sangra")[0])
bp = carregar(LUTADORES + "/BP_" + QUEM)
por_campos(unreal.get_default_object(bp.generated_class()).get_editor_property("sangue"), partes=partes[QUEM], tampas=tampas[QUEM])
guardar(bp)
unreal.log_warning("[PC-106] %s novo: %d partes e %d tampas." % (QUEM, len(partes[QUEM]), len(tampas[QUEM])))

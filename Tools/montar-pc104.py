# PUNHOS DE SHAOLIN — as finalizações que usam o cenário (PC-104, depois do montar-pc16.py): diz a cada armadilha onde para o corpo jogado nela.
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc104.py
# Pode rodar de novo. As linhas estão na Data/Finalizacoes.csv (coluna Lugar). O zero da armadilha é o meio da caixa (planta_das_armadilhas.py).
import unreal

biblioteca = unreal.EditorAssetLibrary
# id: (onde para a barriga, quanto deita de costas, fica preso)
LUGARES = {"estacas": ((42, 0, -8), 62, True), "espetos": ((0, 0, -34), 80, True), "braseiro": ((0, 0, 18), 70, False), "sino": ((0, 72, -52), 14, False),
           "raizes": ((0, 0, -6), 12, True)}
for id_, (onde, deita, prende) in LUGARES.items():
    bp = unreal.load_asset("/Game/PunhosDeShaolin/Armadilhas/BP_Armadilha_" + id_)
    padrao = unreal.get_default_object(bp.generated_class())
    padrao.set_editor_property("ponto_da_finalizacao", unreal.Vector(*onde))
    padrao.set_editor_property("deita_na_finalizacao", deita)
    padrao.set_editor_property("segura_o_corpo", prende)
    if not biblioteca.save_loaded_asset(bp, False):
        raise RuntimeError("não salvei " + id_)
unreal.log_warning("[PC-104] Finalizações no cenário: %d lugares." % len(LUGARES))

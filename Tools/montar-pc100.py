# PUNHOS DE SHAOLIN — o Pátio no ritmo do caminho vivo (PC-100, docs/caminho-vivo.md): as vigas em chamas que fecham a luta do
# Quebra-Portão e o sino que toca errado. Depois do montar-pc08.py, do montar-pc16.py e do montar-pc104.py.
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc100.py
# Antes, fora da Unreal: blender -b --factory-startup -P Tools/blender/modelar-templo.py -- <fotos> SM_VigasEmChamas
# Pode rodar de novo: refaz só o que é dele no L_Fase1_Patio.
import json

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
import planta_do_patio as planta        # noqa: E402

TEMPLO, PATIO, MAPA = "/Game/PunhosDeShaolin/Templo", "/Game/PunhosDeShaolin/Patio", MAPAS + "/L_Fase1_Patio"
exec("def peca_de_fora(" + open(RAIZ + "Tools/montar-pc07.py", encoding="utf-8").read().split("def peca_de_fora(")[1].split("sm_estrela =")[0])
ficha = json.load(open(RAIZ + "Art/Templo/pecas.json", encoding="utf-8"))["SM_VigasEmChamas"]
vigas = peca_de_fora("SM_VigasEmChamas", TEMPLO, ficha["lado"], "Templo")
CORES = {"Madeira": TEMPLO + "/MI_TemploMadeira", "Brasa": PATIO + "/M_PC02_Brasa", "Telha": PATIO + "/M_PC02_Telha", "Chama": PATIO + "/M_PC02_Chama"}
for i, s in enumerate(vigas.get_editor_property("static_materials")):
    vigas.set_material(i, carregar(CORES[str(s.get_editor_property("material_slot_name"))]))
nanite = vigas.get_editor_property("nanite_settings")
nanite.set_editor_property("enabled", False)        # as labaredas são transparentes
vigas.set_editor_property("nanite_settings", nanite)
biblioteca.save_loaded_asset(vigas)

bp_vigas, padrao = blueprint("BP_VigasEmChamas", TEMPLO, unreal.PDSBarreira)
por_campos(padrao, altura=190.0, altura_da_queda=900.0, segundos=0.75, lumens_do_fogo=2600.0, efeito_ao_subir=carregar(EFEITOS + "/NS_Arm_Espalha"),
           som_ao_subir=carregar(SONS + "/S_Brasa_Espalha"))
padrao.get_editor_property("malha").set_editor_property("static_mesh", vigas)
guardar(bp_vigas)

mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPA)
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
atores.destroy_actors([a for a in atores.get_all_level_actors() if a.get_actor_label().startswith("PC100_")])
diretor = [a for a in atores.get_all_level_actors() if isinstance(a, unreal.PDSDiretorDaFase)]
if len(diretor) != 1:
    raise RuntimeError("o L_Fase1_Patio tem %d diretores" % len(diretor))
por_campos(diretor[0], classe_da_barreira=bp_vigas.generated_class(), tocar_cenas=True)
# Quem toca não é o Jin: o passo manca e o último toque sai fora do tom. O sino de verdade está no pavilhão, adiante.
sino = atores.spawn_actor_from_class(unreal.PDSSomDoCaminho, unreal.Vector(planta.SINO, -860, 380), unreal.Rotator(0, 0, 0))
sino.set_actor_label("PC100_SinoErrado")
por_campos(sino, distancia=1750.0, som=carregar(SONS + "/S_Sino"), toques=[0.0, 1.1, 1.75, 3.4], tons=[0.86, 0.86, 0.80, 0.93], legenda="sino")
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPA):
    raise RuntimeError("não consegui salvar o L_Fase1_Patio")
unreal.log_warning("[PC-100] Pátio no caminho vivo: montado.")

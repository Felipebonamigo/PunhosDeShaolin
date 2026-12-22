# PUNHOS DE SHAOLIN — cria o mapa vazio de teste (PC-01), com o céu e a luz do modelo padrão da Unreal.
# Roda dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/criar-mapa-de-teste.py
# No modo sem janela o registro de assets da engine ainda não está pronto, então does_asset_exist
# não acha o modelo: o mapa é aberto direto a partir do modelo e salvo no destino.
import unreal

DESTINO = "/Game/PunhosDeShaolin/Mapas/L_Teste"
MODELO = "/Engine/Maps/Templates/Template_Default"

if unreal.EditorAssetLibrary.does_asset_exist(DESTINO):
    unreal.log("L_Teste já existe; nada a fazer.")
else:
    mundo = unreal.EditorLoadingAndSavingUtils.new_map_from_template(MODELO, False)
    if mundo and unreal.EditorLoadingAndSavingUtils.save_map(mundo, DESTINO):
        unreal.log("L_Teste criado em " + DESTINO)
    else:
        unreal.log_error("Não consegui criar " + DESTINO + " a partir de " + MODELO)

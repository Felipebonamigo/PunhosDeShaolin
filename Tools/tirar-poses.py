# PUNHOS DE SHAOLIN — tira do projeto as poses da Epic que as nossas usam de base, para ver golpes no Blender sem a Unreal
# aberta (Tools/blender/ver-golpes.py). Só lê: não cria nem muda asset. Dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/tirar-poses.py -nullrhi
# Escreve Art/Pecas/Poses.json (fora do Git): {animação: [quadro, ...]}, e em cada quadro {osso: [lugar, giro]}, no espaço do pai.
import json

import unreal

MANNY, QUADROS = "/Game/Characters/Mannequins/Anims", 30
poses = {}
for caminho in ("/Unarmed/MM_Idle", "/Rifle/MF_Rifle_Idle_ADS", "/Unarmed/Jump/MM_Fall_Loop", "/Unarmed/Jump/MM_Jump", "/Unarmed/Jump/MM_Land"):
    seq = unreal.load_asset(MANNY + caminho)
    if not seq:
        raise RuntimeError("não achei " + caminho)
    lista = [{} for _ in range(QUADROS + 1)]
    for osso in unreal.AnimationLibrary.get_animation_track_names(seq):
        for k, quadro in enumerate(lista):
            t = unreal.AnimationLibrary.get_bone_pose_for_time(seq, osso, seq.get_play_length() * k / QUADROS, False)
            quadro[str(osso)] = [round(v, 5) for v in (t.translation.x, t.translation.y, t.translation.z, t.rotation.x, t.rotation.y, t.rotation.z, t.rotation.w)]
    poses[caminho.split("/")[-1]] = lista
with open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Art/Pecas/Poses.json", "w", encoding="utf-8") as f:
    json.dump(poses, f)
unreal.log_warning("[POSES] %d animações em Art/Pecas/Poses.json" % len(poses))

# PUNHOS DE SHAOLIN — o vídeo dos personagens novos (PC-106), na primeira arena do Pátio, com o Long:
# -cenas=sombraDePerto (ele parado, em volta dele, e os golpes) ou sombra (a luta). Aproveita o Tools/gravar-pc15.py e roda como ele.
import math

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc15.py", encoding="utf-8").read())
CONTROLES.update(sombra=1, sombraDePerto=1)
CLA += [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")]


def sombra_de_perto():
    yield from ate_a_luta(MONGE)
    p = e["long"]
    levar(ARENA + 12)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate(lambda: len(vivas()) >= 2, 12.0)
    antigas = list(vivas())
    for i in antigas:
        i.set_editor_property("ia_ligada", False)
        i.teleport(unreal.Vector(ARENA + 1100, onde(i).y + 500, ALTURA), unreal.Rotator(0, 0, 180))
    p.teleport(unreal.Vector(ARENA - 700, -60, ALTURA), unreal.Rotator(0, 0, 0))
    entrar("Sombra", ARENA + 300, -60.0)
    a = next(i for i in vivas() if i not in antigas)
    a.set_editor_property("ia_ligada", False)
    a.teleport(unreal.Vector(ARENA + 300, -60, ALTURA), unreal.Rotator(0, 0, 60))

    def em_volta(graus, longe, alto, para):
        g = math.radians(graus)
        olhar(onde(a) + unreal.Vector(math.cos(g) * longe, math.sin(g) * longe, alto - ALTURA), onde(a) + unreal.Vector(0, 0, para - ALTURA))

    def segue(segundos, de, ate_, longe, alto, para):
        comeco = agora()
        while agora() < comeco + segundos:
            em_volta(de + (ate_ - de) * (agora() - comeco) / segundos, longe, alto, para)
            yield
    em_volta(100, 270, 125, 95)
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from segue(3.0, 100, 25, 270, 125, 95)
    yield from segue(2.5, 40, 70, 125, 160, 150)               # o rosto e o capuz
    for golpe in ("soco1", "chute", "soco1", "chute"):
        if combate(a).iniciar_golpe(golpe):
            yield from segue(1.2, 20, 30, 330, 120, 90)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"sombraDePerto": (sombra_de_perto,),
          "sombra": (trecho_de([("Sombra", [(560, -120), (-700, 60)]), ("Sombra", [(700, 60), (-760, -160)]), ("Sombra", [(720, -100), (820, 160)])], 16.0),)}

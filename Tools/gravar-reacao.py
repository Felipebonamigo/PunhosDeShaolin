# PUNHOS DE SHAOLIN — o vídeo da reação imediata ao golpe e dos pedaços (pedidos do Felipe em 26/12/2026), na primeira arena do Pátio.
# Aproveita o Tools/gravar-pc82.py e roda como ele, com -cenas=video. Quem luta é o robô, contra os quatro do clã, um grupo por vez.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc82.py", encoding="utf-8").read())
CLA += [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("Sombra", "Garra")]


def video():
    yield from ate_a_luta("long")
    p = e["long"]
    levar(ARENA + 12)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate(lambda: len(vivas()) >= 2, 12.0)
    for i in vivas():
        i.set_editor_property("ia_ligada", False)
        i.teleport(unreal.Vector(ARENA + 1100, onde(i).y, ALTURA), unreal.Rotator(0, 0, 180))
    levar(ARENA - 250)
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    e["comeco"] = agora()
    # Sempre sobra um de pé até entrar o grupo seguinte: sem ninguém, a arena abriria.
    for grupo, limite in ((("Sombra", "Sombra", "Garra"), 18.0), (("Bruto", "Sombra"), 18.0), (("Garra", "Garra", "Sombra"), 16.0)):
        for n, quem in enumerate(grupo):
            entrar(quem, ARENA + (520 + 60 * n) * (1 if n % 2 else -1), -140.0 + 140.0 * n)
        for i in vivas():
            i.set_editor_property("ia_ligada", True)
        socorros = yield from lutar(limite, lambda: len(e["sombras"]) <= 1 and vivas() and vida(vivas()[0]) < 16)
        log("aos %.1f s, grupo %s, sobraram %d, socorros %d" % (agora() - e["comeco"], "+".join(grupo), len(vivas()), socorros))
    yield from lutar(8.0, lambda: not vivas())
    yield from quadros(2.0)
    guardar_o_som()
    log("FIM em %.1f s: vida %.0f" % (agora() - e["comeco"], vida(p)))


PARTES = {"video": (video,)}

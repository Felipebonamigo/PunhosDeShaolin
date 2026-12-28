# PUNHOS DE SHAOLIN — o vídeo dos inimigos das fases 2 a 4 (PC-15, passo 7), na primeira arena do Pátio, um trecho por inimigo:
# -cenas=lobo (o bando), loboDePerto (a boca, as orelhas e o pelo), alma ou guarda, com o Long; com -Monge=Shen, com o Shen. Aproveita o Tools/gravar-pc82.py e roda como ele.
# O log diz o começo ("ROTEIRO") e o "FIM"; o som sai em Saved/Gravacao.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc82.py", encoding="utf-8").read())
CONTROLES.update(lobo=1, loboDePerto=1, alma=1, guarda=1)
CLA = [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("LoboRaiz", "AlmaPresa", "GuardaDaTorre")]
MONGE = "shen" if "-monge=shen" in unreal.SystemLibrary.get_command_line().lower() else "long"


def trecho_de(levas, limite):
    """`levas`: [(quem, [(x, y) contados da arena])]; cada leva entra quando a anterior quase acabou, para a arena seguir trancada."""
    def cena():
        yield from ate_a_luta(MONGE)
        p = e["long"]
        levar(ARENA + 12)
        comando("r.VSync 0")
        comando("t.MaxFPS 60")
        yield from ate(lambda: len(vivas()) >= 2, 12.0)
        da_onda = list(vivas())
        for i in da_onda:
            i.set_editor_property("ia_ligada", False)
            i.teleport(unreal.Vector(ARENA + 1100, onde(i).y, ALTURA), unreal.Rotator(0, 0, 180))
        levar(ARENA - 250)
        yield from quadros(ASSENTAR)
        yield from abrir_com_som()
        e["comeco"], socorros = agora(), 0
        for n, (quem, lugares) in enumerate(levas):
            for x, y in lugares:
                entrar(quem, ARENA + x, float(y))
            if n == 0:
                for i in da_onda:
                    i.destroy_actor()
            log("aos %.1f s, entram %d %s" % (agora() - e["comeco"], len(lugares), quem))
            sobra = 1 if n + 1 < len(levas) else 0
            socorros += yield from lutar(limite, lambda: len(vivas()) <= sobra)
        yield from quadros(2.0)
        guardar_o_som()
        log("FIM em %.1f s: vida %.0f, socorros %d" % (agora() - e["comeco"], vida(p), socorros))
    return cena


def olhar(de, para):
    """Uma câmera à parte, só do vídeo."""
    if "olho" not in e:
        comando("summon /Script/Engine.CameraActor")
        e["olho"] = todos(unreal.CameraActor)[-1]
        e["olho"].set_actor_enable_collision(False)
        e["diretor"].set_actor_tick_enabled(False)          # a fase toma a vista de volta a cada quadro
        unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0).set_view_target_with_blend(e["olho"])
    e["olho"].set_actor_location_and_rotation(de, unreal.MathLibrary.find_look_at_rotation(de, para), False, True)


def lobo_de_perto():
    """Ele parado, mordendo o ar e correndo, com a câmera ao lado dele: a boca, as orelhas e o pelo, que de longe mal se veem."""
    yield from ate_a_luta(MONGE)
    p = e["long"]
    levar(ARENA + 12)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate(lambda: len(vivas()) >= 2, 12.0)
    for i in vivas():
        i.set_editor_property("ia_ligada", False)
        i.teleport(unreal.Vector(ARENA + 1100, onde(i).y + 500, ALTURA), unreal.Rotator(0, 0, 180))
    p.teleport(unreal.Vector(ARENA - 700, -60, ALTURA), unreal.Rotator(0, 0, 0))
    entrar("LoboRaiz", ARENA + 380, -60.0)
    a = next(i for i in vivas() if "Lobo" in i.get_name())
    a.set_editor_property("ia_ligada", False)
    a.teleport(unreal.Vector(ARENA + 380, -60, ALTURA), unreal.Rotator(0, 0, 0))          # de cara para a lua: de costas, a juba faz sombra na cabeça
    perto = lambda frente, lado, alto, para, para_z: olhar(onde(a) + unreal.Vector(-frente, -lado, alto - ALTURA), onde(a) + unreal.Vector(-para, 0, para_z - ALTURA))
    perto(-165, 130, 150, -45, 66)
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    e["comeco"] = agora()

    def segue(segundos, *camera):
        fim = agora() + segundos
        while agora() < fim:
            perto(*camera)
            yield
    yield from segue(4.0, -165, 130, 150, -45, 66)            # parado: a brisa no pelo e as orelhas
    for _ in range(3):
        a.get_editor_property("combate").iniciar_golpe("soco1")
        yield from segue(1.1, -165, 130, 150, -45, 66)
    for lado in (330, 300):                                 # a corrida, de lado; na segunda, um pouco de trás
        a.teleport(unreal.Vector(ARENA + 750, -60, ALTURA), unreal.Rotator(0, 0, 180))
        a.set_editor_property("ia_ligada", True)
        fim = agora() + 1.75
        while agora() < fim and onde(a).x - onde(p).x > 330:
            perto(30 if lado == 330 else -150, lado, 250, 0, 45)
            yield
        a.set_editor_property("ia_ligada", False)
    yield from quadros(0.3)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"loboDePerto": (lobo_de_perto,), "lobo": (trecho_de([("LoboRaiz", [(700, -150), (780, 120), (-820, 0)]), ("LoboRaiz", [(850, 60), (-900, -180), (900, 220), (-820, 200)])], 18.0),),
          "alma": (trecho_de([("AlmaPresa", [(700, -120), (820, 180)]), ("AlmaPresa", [(-800, 0)])], 18.0),),
          "guarda": (trecho_de([("GuardaDaTorre", [(700, 0)]), ("GuardaDaTorre", [(-800, 120)])], 18.0),)}

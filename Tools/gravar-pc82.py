# PUNHOS DE SHAOLIN — o vídeo do Bruto, dos Arqueiros e da caveira do Feiticeiro (PC-82, passo 7), na primeira arena do Pátio.
# Aproveita o Tools/gravar-pc09.py e roda como ele, com -cenas=video. Quem luta é o robô do PC-05; às vezes ele se esquiva da flecha.
# O log diz o começo ("ROTEIRO"), cada parte e o "FIM"; o som sai em Saved/Gravacao, como no Tools/gravar-pc08.py.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc09.py", encoding="utf-8").read())
CLA = [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("Bruto", "Arqueiro", "Feiticeiro")]     # o summon só acha classe carregada
ARENA, LIMITE, ASSENTAR = 1250.0, 110.0, 10.0


def todos(classe):
    """Sem o ObjectIterator, que custa uns 8 ms por quadro."""
    return unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), classe)


def entrar(quem, x, y=0.0):
    havia = {i.get_path_name() for i in todos(unreal.PDSInimigo)}
    # O summon nasce na frente do monge, e com um corpo ali ele não cria ninguém: os outros ficam sem colisão só neste instante.
    solidos = [i for i in todos(unreal.PDSInimigo) if i.get_actor_enable_collision()]
    for i in solidos:
        i.set_actor_enable_collision(False)
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (quem, quem))
    for i in solidos:
        i.set_actor_enable_collision(True)
    novo = [i for i in todos(unreal.PDSInimigo) if i.get_path_name() not in havia][0]
    novo.teleport(unreal.Vector(x, y, 125 if quem == "Bruto" else ALTURA + 8), unreal.Rotator(0, 0, 180 if x > onde(e["long"]).x else 0))
    return novo


def virado_para(a, b):
    d = onde(b) - onde(a)
    return unreal.Vector(d.x, d.y, 0).normal()


def lutar(limite, acabou):
    """O robô, com um socorro quando precisa. De cada três flechas que chegam, de uma ele se esquiva."""
    p, luta, fim, vistas, socorros = e["long"], None, agora() + limite, set(), 0
    while agora() < fim and not acabou():
        if vida(p) < 25:
            socorros += 1
            combate(p).carregar_estado(70.0, combate(p).get_chi(), combate(p).get_pontos())
        for q in todos(unreal.PDSProjetil):
            if q.get_path_name() not in vistas and distancia(q, p) < 320:
                vistas.add(q.get_path_name())
                if len(vistas) % 3 == 1 and est(p) == "LIVRE":
                    combate(p).esquivar(virado_para(p, q))
        if vivas():
            luta = luta or robo(fim, 0.0)
            if next(luta, "acabou") == "acabou":
                luta = None
        yield
    return socorros


def contra_o_bruto():
    p = e["long"]
    b = entrar("Bruto", ARENA + 420)
    for i in todos(unreal.PDSInimigo):      # as duas Sombras da onda: sem elas, e com o Bruto de pé, a arena segue trancada
        if i != b:
            i.destroy_actor()
    vivas()
    yield from quadros(0.8)
    socorros = yield from lutar(24.0, lambda: vida(b) < 30)
    log("aos %.1f s, o Bruto quase no chão (%.0f de vida), socorros %d" % (agora() - e["comeco"], vida(b), socorros))


def contra_os_arqueiros():
    p = e["long"]
    lado = 1 if onde(p).x < ARENA else -1
    entrar("Arqueiro", ARENA + lado * 900, 160.0)
    entrar("Arqueiro", ARENA + lado * 1000, -220.0)
    # Até sobrar um, e fraco: sem ninguém de pé a arena abriria antes de o Feiticeiro entrar.
    socorros = yield from lutar(38.0, lambda: len(e["sombras"]) == 1 and vida(e["sombras"][0]) < 16)
    log("aos %.1f s, sobrou um Arqueiro, socorros %d" % (agora() - e["comeco"], socorros))


def a_caveira():
    """O Feiticeiro de ensaio, sem arte ainda (PC-13): o que se mostra é o poder dele."""
    p = e["long"]
    f = entrar("Feiticeiro", onde(p).x + (1000 if onde(p).x < ARENA else -1000))
    f.set_editor_property("ia_ligada", False)
    yield from lutar(5.0, lambda: len(e["sombras"]) <= 1)
    for i in vivas():
        if i != f:
            i.destroy_actor()
    yield from esperar_livre(p)
    lado = 1 if onde(p).x < ARENA else -1
    f.teleport(unreal.Vector(onde(p).x + 800 * lado, onde(p).y, ALTURA + 12), unreal.Rotator(0, 0, 180 if lado > 0 else 0))
    log("aos %.1f s, a caveira" % (agora() - e["comeco"]))
    for jeito in ("defende", "esquiva", "leva"):
        fim = agora() + 0.8
        while agora() < fim:        # os dois se encaram
            ir(f, 0.05)
            yield
        combate(f).iniciar_golpe("caveira")
        fim, passou = agora() + 2.6, False
        while agora() < fim:
            perto = [q for q in todos(unreal.PDSProjetil) if distancia(q, p) < 320]
            if jeito == "defende":
                apertar("Defender")
            elif jeito == "esquiva" and perto and not passou:
                passou = combate(p).esquivar(virado_para(p, perto[0]))
            yield
        yield from esperar_livre(p)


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
    yield from contra_o_bruto()
    yield from contra_os_arqueiros()
    yield from a_caveira()
    yield from quadros(1.5)
    guardar_o_som()
    log("FIM em %.1f s: vida %.0f" % (agora() - e["comeco"], vida(p)))


PARTES = {"video": (video,)}

# PUNHOS DE SHAOLIN — o vídeo dos poderes e da Fúria (PC-14, passo 8), na primeira arena do Pátio, em dois trechos: -cenas=long e
# -cenas=shen. Aproveita o Tools/gravar-pc82.py e roda como ele. Primeiro os três poderes, um por vez, com alvos parados; depois a
# Fúria, com o robô lutando contra Sombras de verdade. O log diz o começo ("ROTEIRO") e o "FIM"; o som sai em Saved/Gravacao.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc82.py", encoding="utf-8").read())
TESTE = open(PASTA + "Tools/testar-pc14-no-play.py", encoding="utf-8").read()
ACOES["Furia"] = unreal.load_asset(ENTRADA + "IA_Furia")
SOMBRA = unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")
LONGE_DO_TIRO = {"long": ((190, 0), (330, 40), (470, -40)), "shen": ((320, 0), (500, 40), (680, -40))}


def limpar():
    for i in todos(unreal.PDSInimigo):
        i.destroy_actor()


def grupo(lugares):
    quais = [entrar("Sombra", ARENA - 300 + x, float(y)) for x, y in lugares]
    for s in quais:
        s.set_editor_property("ia_ligada", False)
    return quais


def solta(rumo, lugares, depois):
    """Um poder em cima de um grupo: o monge respira, pede o comando, e a cena espera o que ele fez."""
    p = e["long"]
    havia = todos(unreal.PDSInimigo)
    grupo(lugares)                      # antes de tirar os outros: sem ninguém de pé, a arena abre
    for i in havia:
        i.destroy_actor()
    yield from esperar_livre(p)
    p.teleport(unreal.Vector(ARENA - 300, 0, ALTURA), unreal.Rotator(0, 0, 0))
    combate(p).carregar_estado(100.0, 90, combate(p).get_pontos())
    yield from quadros(1.1)
    if rumo:
        apertar("Mover", float(rumo))
        yield
        apertar("Mover", float(rumo))
    apertar("Especial")
    yield from quadros(depois)


def na_furia(quantos):
    p = e["long"]
    havia = todos(unreal.PDSInimigo)
    for n in range(quantos):
        entrar("Sombra", onde(p).x + (420 + 60 * n) * (1 if n % 2 else -1), -240.0 + 120.0 * n)
    for i in havia:
        i.destroy_actor()
    yield from esperar_livre(p)
    combate(p).carregar_estado(100.0, 100, combate(p).get_pontos())
    yield from quadros(0.8)
    for n in range(4):
        apertar("Furia")
        if n == 2:
            apertar("Especial")
        yield
    vivas()
    socorros = yield from lutar(9.5, lambda: False)
    log("aos %.1f s, a Fúria acabou; socorros %d, combo %d" % (agora() - e["comeco"], socorros, combate(p).get_combo()))


def trecho_de(quem):
    exec("def com_tudo(" + TESTE.split("def com_tudo(")[1].split("\n\n\n")[0].replace('conferir("em campo, o %s" % quem, quem_e(0) == quem, quem_e(0))', "pass").replace("por(e[\"long\"], X, 0, 0)", "pass"), globals())

    def cena():
        yield from com_tudo(quem)
        p = e["long"]
        levar(ARENA + 12)
        comando("r.VSync 0")
        comando("t.MaxFPS 60")
        yield from ate(lambda: len(vivas()) >= 2, 12.0)
        for i in vivas():
            i.set_editor_property("ia_ligada", False)
        yield from quadros(ASSENTAR)
        yield from abrir_com_som()
        e["comeco"] = agora()
        lugares = LONGE_DO_TIRO[quem]
        perto = ((150, 0),) if quem == "long" else ((430, 0),)
        yield from solta(0, lugares if quem == "long" else ((130, 40), (-140, -30), (60, -150)), 2.6)
        yield from solta(1, lugares, 2.6)
        yield from solta(-1, perto, 2.8)
        yield from solta(1, lugares, 2.4)
        yield from na_furia(5)
        yield from quadros(1.5)
        guardar_o_som()
        log("FIM em %.1f s: %s, vida %.0f" % (agora() - e["comeco"], quem, vida(p)))
    return cena


PARTES = {"long": (trecho_de("long"),), "shen": (trecho_de("shen"),)}

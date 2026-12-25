# PUNHOS DE SHAOLIN — o vídeo das finalizações (PC-12, passo 6): as quatro do Long e as quatro do Shen, mais uma numa Garra e uma
# com o sangue desligado. Quem luta é o robô do PC-05; quando o inimigo fica tonto, ele pede a finalização pelo comando dela.
# Aproveita o Tools/gravar-pc09.py e roda como ele, em dois trechos que o ffmpeg junta: -cenas=long e -cenas=shen.
# O log diz o começo ("ROTEIRO"), cada finalização e o "FIM"; o som sai em Saved/Gravacao, como no Tools/gravar-pc08.py.
import csv

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc09.py", encoding="utf-8").read())
COMANDOS = {linha["Id"]: (linha["Comando"], linha["Nome"]) for linha in csv.DictReader(open(PASTA + "Data/Finalizacoes.csv", encoding="utf-8"))}
CLA = [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("Sombra", "Garra")]     # o summon só acha classe carregada
# (finalização, em quem, com sangue)
CENAS = {"long": (("coiceDoDragao", "Sombra", True), ("raizArrancada", "Sombra", True), ("garrasDoTigre", "Sombra", True), ("raizArrancada", "Garra", True),
                  ("brasaInterior", "Sombra", True)),
         "shen": (("golpeDoPilao", "Sombra", True), ("quebraJoelho", "Sombra", True), ("moinhoDeBambu", "Sombra", True), ("montanhaQueCai", "Sombra", True),
                  ("moinhoDeBambu", "Sombra", False))}
X, LIMITE, ASSENTAR = 700.0, 90.0, 10.0
CHI_DO_ESPECIAL = 999       # o robô guarda o chi para a finalização


def entrar(quem):
    """Mais um do clã, vindo do lado que leva a luta de volta para o meio do pátio."""
    p, havia = onde(e["long"]), {i.get_path_name() for i in do_mundo(unreal.PDSInimigo)}
    lado = 1 if p.x < X else -1
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (quem, quem))
    novo = [i for i in do_mundo(unreal.PDSInimigo) if i.get_path_name() not in havia][0]
    novo.teleport(unreal.Vector(p.x + 330 * lado, p.y * 0.5, ALTURA), unreal.Rotator(0, 0, 180 if lado > 0 else 0))
    return novo


def ate_ficar_tonto(s):
    """A luta: o robô bate até ele cair e levantar tonto. A vida não passa de baixo de 14 em pé, para ele não morrer antes."""
    p, luta = e["long"], robo(agora() + 14.0, 0.0)
    while est(s) != "TONTO":
        if est(s) in CAIDOS:
            if distancia(s, p) > 105:       # chega nele enquanto ele se levanta
                ir(s, 0.7)
        else:
            if vida(s) < 14:
                combate(s).carregar_estado(14.0, 0, 0)
            if vida(p) < 40:
                combate(p).carregar_estado(100.0, combate(p).get_chi(), combate(p).get_pontos())
            if next(luta, "acabou") == "acabou":
                raise RuntimeError("em 14 s o robô não deixou ninguém tonto")
            vivas()
        yield


def finalizar(id_, s):
    p, (pedido, nome) = e["long"], COMANDOS[id_]
    if pedido == "especial":
        combate(p).carregar_estado(vida(p), 60, combate(p).get_pontos())
        log("roteiro: o chi de %s foi dado" % nome)
    while distancia(s, p) > 112 or not de_frente(s) or est(p) != "LIVRE":
        ir(s, 0.8 if distancia(s, p) > 112 else 0.3)
        yield
    if pedido in ("frente", "tras"):
        d, fim = onde(s) - onde(p), agora() + 0.1
        lado = (1.0 if d.x > 0 else -1.0) * (1.0 if pedido == "frente" else -1.0)
        while agora() < fim:
            apertar("Mover", lado)
            yield
        apertar("Mover", lado)
    else:
        yield from quadros(0.1)     # o direcional solto
    apertar("Especial" if pedido == "especial" else "Agarrar")
    yield
    yield from ate(lambda: est(p) == "FINALIZANDO", 0.2)
    log("aos %.1f s, %s%s" % (agora() - e["comeco"], nome, "" if est(p) == "FINALIZANDO" else ": NÃO SAIU (%s)" % est(p)))
    yield from ate(lambda: est(p) != "FINALIZANDO", 9.0)


def trecho():
    yield from ate_a_luta(e["parte"])
    p, j = e["long"], jogo()
    levar(X - 40)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(0.8)
    o = j.get_opcoes()
    for id_, quem, sangue in CENAS[e["parte"]]:
        if o.sangue != sangue:
            o.sangue = sangue
            j.definir_opcoes(o)
            log("roteiro: sangue %s" % ("ligado" if sangue else "desligado"))
        s = entrar(quem)
        yield from ate_ficar_tonto(s)
        yield from finalizar(id_, s)
        yield from quadros(0.9)
    yield from quadros(1.2)
    guardar_o_som()
    o.sangue = True
    j.definir_opcoes(o)
    log("FIM em %.1f s: vida %.0f" % (agora() - e["comeco"], vida(p)))


PARTES = {"long": (trecho,), "shen": (trecho,)}

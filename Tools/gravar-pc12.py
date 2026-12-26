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
X, LIMITE, ASSENTAR = 1250.0, 90.0, 10.0     # o meio da primeira arena da fase
PERTO = 150.0               # cm: a finalização alcança 185 (AlcanceDaFinalizacao)
CHI_DO_ESPECIAL = 999       # o robô guarda o chi para a finalização


def segurar_a_arena():
    """A luta anda mais de 8 m por finalização. Com a primeira onda aberta a arena fica trancada; das Sombras dela sobra uma,
    parada, invisível e fora do caminho, para a onda não acabar e ninguém mais entrar."""
    dela = do_mundo(unreal.PDSInimigo)
    for s in dela[1:]:
        s.destroy_actor()
    s = dela[0]
    s.set_editor_property("ia_ligada", False)
    s.set_actor_enable_collision(False)
    s.get_editor_property("character_movement").set_component_tick_enabled(False)
    s.set_actor_hidden_in_game(True)
    s.set_actor_location(unreal.Vector(X, 2500, ALTURA), False, True)
    e["guarda"] = s


def vivas():
    """Só o adversário da vez: no mundo ainda há a guarda e os corpos, e o robô iria atrás deles."""
    e["sombras"] = [s for s in (e.get("alvo"),) if s and unreal.SystemLibrary.is_valid(s) and combate(s)]
    return [s for s in e["sombras"] if est(s) not in ("MORTO", "FINALIZADO")]


def entrar(quem):
    """Mais um do clã, vindo do lado que leva a luta de volta para o meio do pátio."""
    p, havia = onde(e["long"]), {i.get_path_name() for i in do_mundo(unreal.PDSInimigo)}
    lado = 1 if p.x < X else -1
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (quem, quem))
    novo = [i for i in do_mundo(unreal.PDSInimigo) if i.get_path_name() not in havia][0]
    e["alvo"] = novo
    novo.teleport(unreal.Vector(p.x + 330 * lado, p.y * 0.5, ALTURA), unreal.Rotator(0, 0, 180 if lado > 0 else 0))
    return novo


def ate_ficar_tonto(s):
    """A luta: o robô bate até ele cair e levantar tonto. A vida não passa de baixo de 14 em pé, para ele não morrer antes."""
    p, luta, varrer = e["long"], robo(agora() + 14.0, 0.0), agora() + 4.0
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
                raise RuntimeError("em 14 s o robô não deixou ninguém tonto: %s, %s com %.0f, a %.0f cm" % (est(p), est(s), vida(s), distancia(p, s)))
            # O segundo golpe do bastão empurra para longe do terceiro, que é o que derruba: demorou, vai a varrida.
            if agora() > varrer and est(p) == "LIVRE" and de_frente(s) and distancia(s, p) < 200:
                combate(s).carregar_estado(14.0, 0, 0)      # caindo com mais vida, ele não levanta tonto
                apertar("Chute")
                varrer = agora() + 1.0
        yield


def finalizar(id_, s):
    """Chega perto e pede. Devolve False, sem apertar nada, se o tonto passou antes: aí é lutar de novo."""
    p, (pedido, nome), desde = e["long"], COMANDOS[id_], agora()
    while distancia(s, p) > PERTO or not de_frente(s) or est(p) != "LIVRE":
        if est(s) != "TONTO":
            log("roteiro: o tonto passou em %.1f s, a %.0f cm" % (agora() - desde, distancia(s, p)))
            return False
        ir(s, 0.8 if distancia(s, p) > PERTO else 0.3)
        yield
    if pedido == "especial":
        combate(p).carregar_estado(vida(p), 60, combate(p).get_pontos())
        log("roteiro: o chi de %s foi dado" % nome)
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
    return True


def trecho():
    yield from ate_a_luta(e["parte"])
    p, j = e["long"], jogo()
    levar(X + 12)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate(lambda: len(do_mundo(unreal.PDSInimigo)) >= 2, 8.0)
    segurar_a_arena()
    levar(X)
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
        saiu = False
        while not saiu:
            yield from ate_ficar_tonto(s)
            saiu = yield from finalizar(id_, s)
        yield from quadros(0.9)
    yield from quadros(1.2)
    guardar_o_som()
    o.sangue = True
    j.definir_opcoes(o)
    log("FIM em %.1f s: vida %.0f" % (agora() - e["comeco"], vida(p)))


PARTES = {"long": (trecho,), "shen": (trecho,)}

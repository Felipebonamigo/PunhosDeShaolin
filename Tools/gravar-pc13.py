# PUNHOS DE SHAOLIN — o vídeo dos chefes (PC-13, passo 9), na primeira arena do Pátio, um trecho por chefe: -cenas=mestre, presa,
# gigante, feiticeiro (com os dois monges) ou sozinho (o Conjunto no solo). Aproveita o Tools/gravar-pc82.py e roda como ele.
# As lutas são encurtadas: a vida do chefe pula para perto de cada virada. Quem luta é o robô do PC-05, contra a IA de verdade.
# O log diz o começo ("ROTEIRO"), cada virada e o "FIM"; o som sai em Saved/Gravacao.
import csv

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc82.py", encoding="utf-8").read())
ACOES["Entrar"] = unreal.load_asset(ENTRADA + "IA_Entrar")
CONTROLES.update(mestre=1, presa=1, gigante=1, feiticeiro=2, sozinho=1)
CLA = [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("MestreSombra", "GraoPresa", "Gigante", "Feiticeiro", "Sombra")]
ETAPA = unreal.PDSEtapaDoChefe
BOTOES = {"soco": "Soco", "chute": "Chute", "agarrar": "Agarrar", "defesa": "Defender", "poder": "Especial"}
FINAIS = {l["Chefe"]: l for l in csv.DictReader(open(PASTA + "Data/GolpesFinais.csv", encoding="utf-8"))}


def etapa(c):
    return c.get_etapa_do_chefe()


def contar(texto):
    log("aos %.1f s, %s" % (agora() - e["comeco"], texto))


def corpo(jogador):
    peoes = [m for m in todos(unreal.PDSLutador) if m.get_controller() == unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), jogador)]
    return peoes[0] if peoes else None


def entrar_o_chefe(quem):
    """Nasce no alto, longe do monge, e desce para o lugar: o Gigante é maior que o canto em que o `summon` o põe."""
    p, aqui, havia = e["long"], onde(e["long"]), {i.get_path_name() for i in todos(unreal.PDSInimigo)}
    p.teleport(unreal.Vector(aqui.x, aqui.y, 260), p.get_actor_rotation())
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (quem, quem))
    p.teleport(aqui, p.get_actor_rotation())
    c = [i for i in todos(unreal.PDSInimigo) if i.get_path_name() not in havia][0]
    alto = c.get_editor_property("capsule_component").get_scaled_capsule_half_height()
    c.teleport(unreal.Vector(ARENA + 480, 0, alto + 3), unreal.Rotator(0, 0, 180))
    for i in todos(unreal.PDSInimigo):
        if i != c:
            i.destroy_actor()
    vivas()
    return c


def com_vida(c, parte):
    combate(c).carregar_estado(max(1.0, combate(c).get_editor_property("vida_maxima") * parte), 0, 0)


def ate_o_fim(c, id_, limite=25.0):
    """A vida no fim: o robô dá o golpe que falta e, na cena final, aperta os passos dela."""
    p = e["long"]
    linha, fim, luta, cena = FINAIS[id_], agora() + limite, None, None
    passos = [(float(q.split(":")[0]), BOTOES[q.split(":")[1]]) for q in linha["Passos"].split()]
    while agora() < fim and unreal.SystemLibrary.is_valid(c):
        if c.esta_na_cena_final():
            if cena is None:
                cena = agora()
                contar("a cena final: %s" % linha["Nome"])
            if passos and agora() >= cena + passos[0][0]:
                botao = passos.pop(0)[1]
                apertar(botao)
                if CONTROLES[e["parte"]] > 1:
                    apertar_de(1, botao)
        elif cena is not None or not combate(c).esta_vivo():
            break
        elif est(c) == "TONTO":
            ir(c, 1.0 if distancia(c, p) > 110 else 0.2)
            if distancia(c, p) < 125 and est(p) == "LIVRE":
                apertar("Agarrar")
        else:
            if combate(c).get_vida() > 12 and not combate(c).esta_intocavel():
                com_vida(c, 0.004)
            luta = luta or robo(fim, 0.0)
            if next(luta, "acabou") == "acabou":
                luta = None
        yield
    contar("o fim dele: %s, %s" % (etapa(c) if unreal.SystemLibrary.is_valid(c) else "sumiu", est(c) if unreal.SystemLibrary.is_valid(c) else "-"))


def preparar(quem="long"):
    yield from ate_a_luta(quem)
    p = e["long"]
    if CONTROLES[e["parte"]] > 1:
        apertar_de(1, "Entrar")
        yield from quadros(0.5)
    levar(ARENA + 12)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate(lambda: len(vivas()) >= 2, 12.0)
    for i in vivas():
        i.set_editor_property("ia_ligada", False)
        i.teleport(unreal.Vector(ARENA + 1100, onde(i).y, ALTURA), unreal.Rotator(0, 0, 180))
    levar(ARENA - 250)
    yield from quadros(ASSENTAR)
    combate(p).carregar_estado(100.0, 0, 0)


def comecar():
    yield from abrir_com_som()
    e["comeco"] = agora()


def um_chefe(quem, id_):
    def cena():
        yield from preparar()
        c = entrar_o_chefe(quem)
        yield from comecar()
        yield from quadros(1.0)
        socorros = yield from lutar(9.0, lambda: False)
        com_vida(c, 0.52)
        socorros += yield from lutar(6.0, lambda: etapa(c) != ETAPA.NORMAL)
        contar("a fúria (%s)" % etapa(c))
        socorros += yield from lutar(16.0, lambda: False)
        yield from ate_o_fim(c, id_)
        yield from quadros(4.0)
        guardar_o_som()
        log("FIM em %.1f s: vida %.0f, socorros %d" % (agora() - e["comeco"], vida(e["long"]), socorros))
    return cena


def conjunto(c, dois):
    """A proteção de pé: um golpe que não passa, o chi que enche, e o Conjunto."""
    p = e["long"]
    yield from ate(lambda: etapa(c) == ETAPA.PROTEGIDO, 8.0)
    contar("a proteção")
    yield from lutar(4.0, lambda: False)
    c.set_editor_property("ia_ligada", False)
    for i in todos(unreal.PDSInimigo):      # as Sombras que ele chamou ficam: o Conjunto pega todas
        i.set_editor_property("ia_ligada", False)
    monges = [p] + ([corpo(1)] if dois else [])
    yield from esperar_livre(*monges)
    lado = 1 if onde(p).x < onde(c).x else -1
    for n, m in enumerate(monges):
        m.teleport(unreal.Vector(onde(c).x - 420 * lado, (-70 + 140 * n) if dois else 0, ALTURA), unreal.Rotator(0, 0, 0 if lado > 0 else 180))
    yield from ate(lambda: all(combate(m).get_chi() >= 100 for m in monges), 14.0)
    yield from quadros(0.6)
    contar("o Conjunto (chi %s, %s)" % ([round(combate(m).get_chi()) for m in monges], [est(m) for m in monges]))
    apertar("Especial")
    yield from quadros(0.1)
    if dois:
        apertar_de(1, "Especial")
        yield
    yield from quadros(1.5)
    yield from ate_o_fim(c, "feiticeiro", 12.0)
    yield from quadros(4.0)


def lutar_ate(c, parte, chegou, limite=30.0):
    """Luta até o chefe entrar na etapa, com a vida dele presa perto da virada: caído ou intocável, a virada atrasa."""
    fim = agora() + limite
    while agora() < fim and not chegou():
        if not combate(c).esta_intocavel() and combate(c).get_vida() > combate(c).get_editor_property("vida_maxima") * parte + 1:
            com_vida(c, parte)
        yield from lutar(0.5, chegou)
    if not chegou():
        raise RuntimeError("o chefe não chegou à etapa: %s, %s" % (etapa(c), est(c)))


def o_feiticeiro():
    yield from preparar()
    c = entrar_o_chefe("Feiticeiro")
    yield from comecar()
    yield from quadros(1.0)
    yield from lutar(10.0, lambda: False)
    com_vida(c, 0.52)
    yield from lutar(6.0, lambda: etapa(c) != ETAPA.NORMAL)
    contar("a fúria (%s)" % etapa(c))
    yield from lutar(12.0, lambda: False)
    yield from lutar_ate(c, 0.004, lambda: etapa(c) == ETAPA.TRANSFORMANDO)
    contar("a transformação (%s)" % etapa(c))
    yield from ate(lambda: etapa(c) != ETAPA.TRANSFORMANDO, 8.0)
    yield from quadros(0.4)
    yield from lutar(9.0, lambda: False)
    yield from lutar_ate(c, 0.14, lambda: etapa(c) == ETAPA.PROTEGIDO)
    yield from conjunto(c, True)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


def sozinho():
    """Só o fim: o liberto já protegido e um monge."""
    yield from preparar()
    c = entrar_o_chefe("Feiticeiro")
    c.set_editor_property("ia_ligada", False)
    com_vida(c, 0.004)
    yield from lutar(12.0, lambda: etapa(c) == ETAPA.TRANSFORMANDO)
    yield from quadros(6.5)
    fim = agora() + 12.0
    while etapa(c) != ETAPA.PROTEGIDO and agora() < fim:
        if not combate(c).esta_intocavel():
            com_vida(c, 0.14)
        yield
    yield from comecar()
    yield from conjunto(c, False)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"mestre": (um_chefe("MestreSombra", "mestreSombra"),), "presa": (um_chefe("GraoPresa", "graoPresa"),), "gigante": (um_chefe("Gigante", "gigante"),),
          "feiticeiro": (o_feiticeiro,), "sozinho": (sozinho,)}

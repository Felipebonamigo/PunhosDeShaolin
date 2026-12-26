# PUNHOS DE SHAOLIN — a esquiva e o soco para todos os lados, jogados sozinhos (PC-18, passo 5), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc82-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc18-no-play.py".
# -cenas diz a parte: esquiva (o Long: os quatro lados, a defesa, apanhar no começo do passo, a perfeita, o contra-ataque e o
# analógico direito), esquivaDoShen (os quatro lados com o bastão) ou quatro (quatro perfeitas juntas, sem deixar o mundo lento).
# Ficam para conferir à mão: a descida da escadaria e, quando o PC-16 existir, o braseiro e os espetos.
import math

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc82-no-play.py", encoding="utf-8").read())
CARTAO = "pc18"
CONTROLES.update(esquiva=1, esquivaDoShen=1, quatro=4)
ACOES["Direcional"] = unreal.load_asset(ENTRADA + "IA_Direcional")
# O analógico (para a direita, para dentro da tela) e o lado do corpo de quem olha para a frente da fase.
LADOS = {"frente": (1.0, 0.0), "tras": (-1.0, 0.0), "direita": (0.0, -1.0), "esquerda": (0.0, 1.0)}
NO_COMECO, NO_MEIO_DO_PASSO = 0.165, 0.13      # o soco da Sombra pega aos 0,18 s, e o monge fica intocável 0,03 s depois de esquivar


def rastro_de(p):
    return p.get_editor_property("rastro")


def torto(a, b):
    return abs((a - b + 180.0) % 360.0 - 180.0)


# ── Os quatro lados ────────────────────────────────────────────────────────────────────────────────
def quatro_lados():
    yield from comecar("long" if e["parte"] == "esquiva" else "shen")
    p = e["long"]
    faltam = ["montagem_esquiva_" + lado for lado in LADOS if not combate(p).get_editor_property("montagem_esquiva_" + lado)]
    faltam += [c for c in ("material_da_sombra", "material_do_contra") if not rastro_de(p).get_editor_property(c)]
    faltam += [c for c in ("passo", "tempo_parando") if not len(p.get_editor_property("som").get_editor_property(c))]
    conferir("a esquiva está montada: animações, sombras, brilho e sons", not faltam, faltam or "tudo")
    for lado, (x, y) in LADOS.items():
        yield from esperar_livre(p)
        por(p, X - 200 * x, 200 * y, 0)
        yield from quadros(0.5)
        minha, de = combate(p).get_editor_property("montagem_esquiva_" + lado), onde(p)
        visto, tocou, mais, baixo, poeira, fotografou = [], False, 0, 99.0, False, False
        apertar("Mover", x, y)
        yield
        apertar("Mover", x, y)
        apertar("Defender")
        inicio = agora()
        while agora() < inicio + 0.60:
            yield
            if not visto or visto[-1] != est(p):
                visto.append(est(p))
            tocou = tocou or (est(p) == "ESQUIVANDO" and tocando(p, minha))
            mais, poeira = max(mais, rastro_de(p).get_sombras()), poeira or "NS_PoeiraDoPasso" in efeitos()
            baixo = min([baixo] + [ponto(p, osso).z for osso in NO_CHAO] + [a.z for a in arma(p)])
            if not fotografou and agora() > inicio + 0.14:
                fotografou = True
                foto("esquiva_" + lado)
        d = onde(p) - de
        andou, desvio = d.x * x - d.y * y, abs(d.x * y + d.y * x)
        conferir("%s: RB com o analógico esquiva, com a animação do lado" % lado, "ESQUIVANDO" in visto and tocou, (visto, tocou))
        conferir("%s: anda para onde se apontou" % lado, 330 <= andou <= 560 and desvio < 60, (round(andou), round(desvio)))
        conferir("%s: deixa sombras e poeira" % lado, mais >= 3 and poeira, (mais, poeira))
        conferir("%s: nada entra no chão" % lado, baixo > -4.0, round(baixo, 1))
        conferir("%s: e volta a lutar" % lado, est(p) == "LIVRE", est(p))
        yield from quadros(0.4)
        conferir("%s: as sombras somem" % lado, rastro_de(p).get_sombras() == 0, rastro_de(p).get_sombras())


def parado_defende():
    p = e["long"]
    yield from esperar_livre(p)
    por(p, X, 0, 0)
    fim = agora() + 0.3
    while agora() < fim:
        apertar("Defender")
        yield
    conferir("RB parado defende", est(p) == "DEFENDENDO", est(p))
    visto, fim = set(), agora() + 0.2
    while agora() < fim:
        apertar("Defender")
        apertar("Mover", 1.0)
        yield
        visto.add(est(p))
    conferir("segurando RB, empurrar o analógico esquiva", "ESQUIVANDO" in visto, sorted(visto))
    yield from quadros(0.6)
    yield from esperar_livre(p)


# ── O começo, o meio e o contra-ataque ────────────────────────────────────────────────────────────────
def um_soco(p, s):
    """Quanto o primeiro soco tira da Sombra."""
    por(p, onde(s).x - 100, onde(s).y, 0)
    yield from quadros(0.05)
    antes = vida(s)
    combate(p).iniciar_golpe("soco1")
    yield from quadros(0.22)
    return round(antes - vida(s), 2)


def esquivar_do_soco(p, s, quando):
    """A Sombra soca, e o monge esquiva para cima dela `quando` segundos depois: continua no alcance o passo inteiro."""
    por(p, onde(s).x - 100, onde(s).y, 0)
    combate(p).carregar_estado(vida(p), 20, 0)
    yield from quadros(0.2)
    antes, inicio = (vida(p), combate(p).get_chi()), agora()
    combate(s).iniciar_golpe("soco1")
    while agora() < inicio + quando:
        yield
    r = dict(foi=combate(p).esquivar(unreal.Vector(1, 0, 0)), lento=1.0, brilho=0.0)
    fim, fotografou = agora() + 0.5, False
    while agora() < fim:
        yield
        r["lento"], r["brilho"] = min(r["lento"], round(lenta(), 2)), max(r["brilho"], round(rastro_de(p).get_brilho(), 2))
        if r["lento"] < 0.5 and not fotografou:
            fotografou = True
            foto("perfeita")
    r.update(tirou=round(antes[0] - vida(p), 1), ganhou=round(combate(p).get_chi() - antes[1], 1), contra=combate(p).esta_no_contra(), volta=lenta())
    return r


def a_perfeita():
    p = e["long"]
    combate(p).restaurar()
    s = chamar(X + 100)
    yield from quadros(0.4)
    comum = yield from um_soco(p, s)
    yield from esperar_livre(p, s)
    r = yield from esquivar_do_soco(p, s, NO_COMECO)
    conferir("no começo do passo, o golpe ainda pega", r["foi"] and r["tirou"] > 0 and not r["contra"] and r["ganhou"] < 15, r)
    yield from esperar_livre(p, s)
    r = yield from esquivar_do_soco(p, s, NO_MEIO_DO_PASSO)
    conferir("no meio, não pega, e é a esquiva perfeita", r["foi"] and r["tirou"] == 0 and r["contra"], r)
    conferir("ela dá 15 de chi", r["ganhou"] == 15, r["ganhou"])
    conferir("o mundo fica lento por um instante e volta", r["lento"] < 0.5 and r["volta"] == 1.0, (r["lento"], r["volta"]))
    conferir("o monge brilha", r["brilho"] > 0.9, r["brilho"])
    yield from esperar_livre(p)     # com o mundo lento, o passo acaba mais tarde no relógio de quem joga
    contra = yield from um_soco(p, s)
    conferir("o soco seguinte tira 1,5 vez, em número inteiro", comum > 0 and contra == int(comum * 1.5 + 0.5), (comum, contra))
    yield from quadros(0.4)
    conferir("e o brilho apaga", not combate(p).esta_no_contra() and rastro_de(p).get_brilho() == 0.0, round(rastro_de(p).get_brilho(), 2))
    s.destroy_actor()


# ── O analógico direito ──────────────────────────────────────────────────────────────────────────────
def peteleco(p, x, y, seguro=lambda: None):
    """Um toque no analógico direito. Devolve para onde o monge ficou virado e se ele atacou."""
    yield from esperar_livre(p)
    por(p, X, 0, 0)
    yield from quadros(0.15)
    seguro()
    fim = agora() + 0.10
    while agora() < fim:
        apertar("Direcional", x, y)
        yield
    foi = est(p) == "ATACANDO"
    yield from quadros(0.12)
    return p.get_actor_rotation().yaw, foi


def oito_lados():
    p, errou = e["long"], []
    for n in range(8):
        a = math.radians(45.0 * n)
        virou, foi = yield from peteleco(p, math.cos(a), math.sin(a))
        if not foi or torto(virou, -45.0 * n) > 8:
            errou.append((45 * n, round(virou), foi))
    conferir("o analógico direito soca para os oito lados", not errou, errou or "os oito")


def na_mira():
    """A 30 graus da direção, o soco vai para a Sombra; caída, ela não puxa a mira."""
    p, s = e["long"], chamar(X + 260, 150.0)
    yield from quadros(0.3)
    virou, foi = yield from peteleco(p, 1.0, 0.0)
    conferir("perto da direção, ele vira para a Sombra", foi and torto(virou, 30) <= 8, (round(virou), foi))
    yield from esperar_livre(p, s)
    por(p, onde(s).x - 130, onde(s).y, 0)
    yield from quadros(0.2)
    combate(p).iniciar_golpe("chute")
    yield from ate(lambda: est(s) == "CAIDO", 3.0)
    visto = []

    def no_lugar():
        s.teleport(unreal.Vector(X + 260, 150, onde(s).z), unreal.Rotator(0, 0, 180))
        visto.append(est(s))
    virou, foi = yield from peteleco(p, 1.0, 0.0, no_lugar)
    conferir("caída, ela fica de fora", foi and visto[0] in ("CAIDO", "LEVANTANDO") and torto(virou, 0) <= 8, (visto, round(virou), foi))
    s.destroy_actor()


def nada_fica_preso():
    """Com o analógico esquerdo solto, o lado do último soco não vale para o resto."""
    p = e["long"]
    yield from peteleco(p, -1.0, 0.0)
    yield from esperar_livre(p)
    fim = agora() + 0.15
    while agora() < fim:
        apertar("Defender")
        yield
    conferir("depois do soco de lado, RB defende", est(p) == "DEFENDENDO", est(p))
    yield from quadros(0.1)
    combate(p).carregar_estado(vida(p), 100, 0)
    yield from peteleco(p, -1.0, 0.0)
    yield from esperar_livre(p)
    apertar("Especial")
    saiu, fim = set(), agora() + 1.6
    while agora() < fim:
        yield
        saiu |= {q.get_class().get_name() for q in voando()}
    conferir("RT dá o poder parado", "BP_SoproDoDragao_C" in saiu, sorted(saiu))
    yield from peteleco(p, -1.0, 0.0)
    yield from esperar_livre(p)
    de = onde(p)
    apertar("Pular")
    yield from quadros(0.25)
    d = onde(p) - de
    conferir("e o pulo sai reto", d.z > 30 and math.hypot(d.x, d.y) < 15, (round(d.z), round(math.hypot(d.x, d.y))))
    yield from esperar_livre(p)


# ── Quatro ao mesmo tempo ─────────────────────────────────────────────────────────────────────────────
def quatro_juntos():
    yield from comecar("long")
    for n in (1, 2, 3):
        apertar_de(n, "Entrar")
        yield from quadros(0.4)
    todos = corpos()
    conferir("os quatro entraram", len(todos) == 4, len(todos))
    pares = [(p, chamar(X + 100, -240.0 + 160.0 * n)) for n, p in enumerate(todos)]
    for p, s in pares:
        por(p, X, onde(s).y, 0)
    yield from quadros(0.5)
    antes, inicio = [vida(p) for p in todos], agora()
    for _, s in pares:
        combate(s).iniciar_golpe("soco1")
    while agora() < inicio + NO_MEIO_DO_PASSO:
        yield
    for p, _ in pares:
        combate(p).esquivar(unreal.Vector(1, 0, 0))
    menor, sombras_, fotografou = 1.0, 0, False
    while agora() < inicio + 0.9:
        yield
        menor, sombras_ = min(menor, lenta()), max(sombras_, sum(rastro_de(p).get_sombras() for p in todos))
        if not fotografou and menor < 0.5:
            fotografou = True
            foto("quatro_perfeitas")
    conferir("as quatro foram perfeitas", all(combate(p).esta_no_contra() for p in todos) and [vida(p) for p in todos] == antes, antes)
    conferir("o mundo ficou lento e voltou ao normal", menor < 0.5 and lenta() == 1.0, (round(menor, 2), lenta()))
    conferir("com as sombras dos quatro", sombras_ >= 12, sombras_)


PARTES = {"esquiva": (quatro_lados, parado_defende, a_perfeita, oito_lados, na_mira, nada_fica_preso), "esquivaDoShen": (quatro_lados,), "quatro": (quatro_juntos,)}

# PUNHOS DE SHAOLIN — a reação ao golpe, medida quadro a quadro (pedido do Felipe em 26/12/2026), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc12-no-play.py e roda igual a ele. -cenas diz a parte: apanhar (o Long bate em cada um),
# levar (cada um bate no Long) ou peso (quem acerta sente o golpe).
# Em cada golpe: em que quadro, contado do dano, o corpo de quem apanha sai do lugar, e quanto ele se mexe até 0,3 s. Conta no espaço
# do corpo (sem o empurrão). A 60 quadros por segundo, o olho lê como imediato o que muda até o segundo quadro.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc12-no-play.py", encoding="utf-8").read())
CARTAO = "reacao"
CONTROLES.update(apanhar=1, levar=1, peso=1)
for n in ("Arqueiro", "MestreSombra"):
    CLA[n] = unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n))
IMEDIATO = 2        # quadros
VE_SE = 4.0         # cm: menos do que isto, à distância da câmera, é menos de um ponto da tela
MOSTRA = 12.0       # cm: o tranco inteiro de um golpe leve
OLHADOS = ("head", "spine_05", "hand_l", "hand_r")


def pose(a):
    """Os ossos no espaço da cápsula, no lugar em que se veem (com o deslocamento da malha)."""
    t = a.get_actor_transform()
    return {o: t.inverse_transform_location(ponto(a, o)) for o in OLHADOS}


def tranco(a, antes):
    agora_ = pose(a)
    return max((agora_[o] - antes[o]).length() for o in ("head", "spine_05"))


def medir(quem, alvo, golpe, longe=95.0, costas=False):
    """Devolve (quadro em que o corpo do alvo se mexeu, maior tranco até 0,3 s, reação)."""
    yield from esperar_livre(quem, alvo)
    combate(alvo).restaurar()
    combate(quem).restaurar()
    quem.teleport(unreal.Vector(X, 0, ALTURA if quem == e["long"] else onde(quem).z), unreal.Rotator(0, 0, 0))
    alvo.teleport(unreal.Vector(X + longe, 0, onde(alvo).z), unreal.Rotator(0, 0, 0 if costas else 180))
    yield from quadros(0.5)
    combate(quem).iniciar_golpe(golpe)
    cheia, antes = vida(alvo), pose(alvo)
    fim = agora() + 1.2
    while vida(alvo) == cheia and agora() < fim:
        antes = pose(alvo)
        yield
    if vida(alvo) == cheia:
        return None, 0.0, "não pegou"
    estado = est(alvo)
    primeiro, maior = None, 0.0
    for q in range(19):
        d = tranco(alvo, antes)
        if primeiro is None and d >= VE_SE:
            primeiro = q
        maior = max(maior, d)
        yield
    return primeiro, maior, estado


def dizer(nome, r):
    primeiro, maior, estado = r
    conferir("%s: reage até o quadro %d e o tranco se vê" % (nome, IMEDIATO), primeiro is not None and primeiro <= IMEDIATO and maior >= MOSTRA,
             "quadro %s, %.0f cm, %s" % (primeiro, maior, estado))


def apanhar():
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)
    p = e["long"]
    for quem in ("Sombra", "Garra", "Bruto", "Arqueiro"):
        s = chamar(X + 95, 0.0, 180.0, quem)
        yield from quadros(0.3)
        for golpe in ("soco1", "soco2", "soco3", "chute") if quem == "Sombra" else ("soco1", "chute"):
            dizer("%s leva %s" % (quem, golpe), (yield from medir(p, s, golpe, 120.0 if quem == "Bruto" else 95.0)))
        if quem == "Sombra":
            dizer("Sombra leva soco1 pelas costas", (yield from medir(p, s, "soco1", costas=True)))
        s.destroy_actor()
        yield from quadros(0.2)


def levar():
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)
    p = e["long"]
    for quem, golpes in (("Sombra", ("soco1", "chute")), ("Garra", ("soco1",)), ("Bruto", ("soco1", "pancada")), ("MestreSombra", ("soco1", "chute"))):
        s = chamar(X + 95, 0.0, 180.0, quem)
        yield from quadros(0.3)
        for golpe in golpes:
            dizer("Long leva %s d%s %s" % (golpe, "o" if quem in ("Bruto", "MestreSombra") else "a", quem), (yield from medir(s, p, golpe)))
        s.destroy_actor()
        yield from quadros(0.2)


def peso():
    """Quem acerta para com o golpe, seja quem for; e quem aguenta (armadura) não sai do que faz, mas o corpo treme."""
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)
    p = e["long"]
    for quem, golpe, menor in (("Long", "soco1", 2), ("Long", "chute", 4), ("Sombra", "soco1", 2), ("Garra", "soco1", 2), ("Bruto", "pancada", 4), ("MestreSombra", "chute", 4)):
        outro = chamar(X + 95, 0.0, 180.0, "Sombra" if quem == "Long" else quem)
        yield from quadros(0.3)
        bate, leva = (p, outro) if quem == "Long" else (outro, p)
        yield from esperar_livre(bate, leva)
        combate(leva).restaurar()
        bate.teleport(unreal.Vector(X, 0, onde(bate).z), unreal.Rotator(0, 0, 0))
        leva.teleport(unreal.Vector(X + 95, 0, onde(leva).z), unreal.Rotator(0, 0, 180))
        yield from quadros(0.5)
        combate(bate).iniciar_golpe(golpe)
        cheia, fim, presos = vida(leva), agora() + 1.2, [0, 0]
        while vida(leva) == cheia and agora() < fim:
            yield
        for _ in range(15):
            for i, a in enumerate((bate, leva)):
                presos[i] += a.get_editor_property("custom_time_dilation") < 0.5
            yield
        conferir("%s acerta %s: os dois sentem a pausa" % (quem, golpe), vida(leva) < cheia and min(presos) >= menor, "quadros %s" % presos)
        if quem != "Bruto":
            outro.destroy_actor()
            yield from quadros(0.2)
            continue
        # o Bruto no meio da pancada não recua do soco; o corpo dele treme
        yield from esperar_livre(p, outro)
        outro.teleport(unreal.Vector(X + 95, 0, onde(outro).z), unreal.Rotator(0, 0, 180))
        p.teleport(unreal.Vector(X, 0, onde(p).z), unreal.Rotator(0, 0, 0))
        yield from quadros(0.3)
        combate(outro).iniciar_golpe("pancada")
        combate(p).iniciar_golpe("soco1")
        malha = outro.get_editor_property("mesh")
        zero, cheia, fora, fim, estado = malha.get_editor_property("relative_location").copy(), vida(outro), [], agora() + 0.6, None
        while agora() < fim and len(fora) < 12:
            if vida(outro) < cheia:
                estado = estado or est(outro)
                fora.append(round((malha.get_editor_property("relative_location") - zero).length(), 1))
            yield
        conferir("Bruto com armadura: segue o golpe, treme já no primeiro quadro e volta ao lugar", bool(fora) and estado == "ATACANDO" and max(fora[:2]) >= 1.5 and fora[-1] < 0.1, "%s %s" % (estado, fora))
        outro.destroy_actor()
        yield from quadros(0.2)


PARTES = {"apanhar": (apanhar,), "levar": (levar,), "peso": (peso,)}

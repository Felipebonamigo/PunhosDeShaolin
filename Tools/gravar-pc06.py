# PUNHOS DE SHAOLIN — o vídeo do agarrão (PC-06, passo 7), com o Long jogado por um robô que só usa os botões do IMC_Luta.
# Aproveita o Tools/gravar-pc05.py e roda igual a ele, com  -ExecCmds="py Tools/gravar-pc06.py"
# O log diz quando a cena começa ("ROTEIRO") e em que segundo cada coisa aconteceu. O vídeo pede cinco: três joelhadas,
# o arremesso que derruba duas, o agarrão que se solta sozinho, a tonta e a finalização. Faltou uma, trocar a semente.
import math

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc05.py",
          encoding="utf-8").read())
ACOES["Agarrar"] = unreal.load_asset(ENTRADA + "IA_Agarrar")
BRIGA_ATE = 26.0
sorte = random.Random(11)
feitos, comecou, no_centro = {}, [], []      # no_centro: quem vai ser finalizada


def vida(a):
    return combate(a).get_vida()


def marcar(oque):
    if oque not in feitos:
        feitos[oque] = agora() - comecou[0]
        log("aos %.1f s: %s" % (feitos[oque], oque))


def todas():
    pensar(*range(len(vivas())))


def levar(s, x, y):
    """Com a IA desligada, a Sombra anda até (x, y) e ali encara o Long, como quem cerca."""
    p = onde(s)
    n = math.hypot(x - p.x, y - p.y)
    if est(s) != "LIVRE":
        return
    if n > 25:
        s.get_editor_property("character_movement").set_editor_property("orient_rotation_to_movement", True)
        s.add_movement_input(unreal.Vector((x - p.x) / n, (y - p.y) / n, 0), 0.9)
    else:
        d = onde(e["long"]) - p
        s.set_actor_rotation(unreal.Rotator(0, 0, math.degrees(math.atan2(d.y, d.x))), False)


def segurar(s):
    """Anda até ficar a um braço dela, de frente, e aperta o agarrar até a mão fechar."""
    long_ = e["long"]
    for _ in range(4):
        fim = agora() + 6.0
        while agora() < fim and (distancia(s, long_) > 110 or not de_frente(s) or est(long_) != "LIVRE" or est(s) in CAIDOS):
            ir(s, 1.0 if distancia(s, long_) > 160 else 0.35)
            yield
        apertar("Agarrar")
        yield from quadros(0.15)
        if est(long_) == "AGARRANDO":
            return
        yield from quadros(0.4)


def arremesso_nas_duas():
    """Três joelhadas enquanto as outras duas chegam em fila, e a presa vai em cima delas."""
    long_, (s, a, b) = e["long"], e["sombras"][:3]
    pensar()
    yield from segurar(s)
    marcar("agarrou")
    p = onde(long_)

    def chegando(segundos):
        for _ in quadros(segundos):
            levar(a, p.x + 250, p.y + 25)
            levar(b, p.x + 400, p.y - 25)
            yield

    yield from chegando(0.35)
    for _ in range(3):
        apertar("Chute")
        yield from chegando(0.42)
    marcar("três joelhadas")
    for _ in range(4):
        apertar("Mover", 1.0, 0.0)
        yield
    apertar("Mover", 1.0, 0.0)
    apertar("Soco")
    caiu = [False, False]
    for i, _ in enumerate(quadros(1.5)):
        # Corre atrás delas: a câmera segue o Long, e as três caem dentro do quadro.
        if i > 12:
            apertar("Mover", 1.0, 0.0)
        yield
        caiu = [c or est(x) in CAIDOS for c, x in zip(caiu, (a, b))]
        if all(caiu):
            marcar("o arremesso derrubou as duas")


def solta_sozinha():
    long_ = e["long"]
    pensar()
    s = min(vivas(), key=lambda x: distancia(x, long_))
    yield from esperar_livre(s)
    yield from segurar(s)
    fim = agora() + 3.0
    while agora() < fim and est(long_) == "AGARRANDO":
        yield
    marcar("a presa se soltou sozinha")
    yield from quadros(0.3)


def briga(fim):
    """A luta solta: soca e defende; quando dá, agarra, dá umas joelhadas e joga em cima da outra; na tonta, finaliza."""
    long_ = e["long"]
    proximo, joelhos, defende_ate, visto, chega = agora(), 0, 0.0, set(), agora()
    while agora() < fim and est(long_) != "MORTO":
        yield
        t, quais, eu = agora(), vivas(), est(long_)
        if len(quais) < 3 and t > chega and t < fim - 5.0:
            chamar_outra()
            chega = t + 2.0
        if eu == "FINALIZANDO":
            marcar("finalizou uma tonta no meio da briga")
            continue
        de_pe = [s for s in quais if est(s) not in CAIDOS + ("AGARRADO",)]
        if not de_pe:
            continue
        alvo = min(de_pe, key=lambda s: (est(s) != "TONTO", distancia(s, long_)))
        d = distancia(alvo, long_)
        if eu == "AGARRANDO":
            ir(alvo)      # a mira do arremesso: a companheira mais perto
            if t >= proximo:
                apertar("Chute" if joelhos > 0 else "Soco")
                joelhos, proximo = joelhos - 1, t + 0.42
            continue
        batendo = [s for s in quais if est(s) == "ATACANDO" and distancia(s, long_) < 230]
        for s in batendo:
            if s not in visto and sorte.random() < 0.6 and eu in ("LIVRE", "DEFENDENDO"):
                ir(s, 0.3)
                defende_ate = t + 0.4
        visto = set(batendo)
        if t < defende_ate:
            apertar("Defender")
            continue
        ir(alvo, 1.0 if d > 120 else 0.3)
        if t < proximo or not de_frente(alvo):
            continue
        if d <= 115 and eu == "LIVRE" and (est(alvo) == "TONTO" or sorte.random() < 0.45):
            apertar("Agarrar")
            joelhos, proximo = sorte.randint(1, 3), t + 0.35
        elif d <= 150 and est(alvo) != "TONTO" and eu in ("LIVRE", "ATACANDO"):
            apertar("Soco")
            proximo = t + sorte.uniform(0.1, 0.16)


def abrindo(cena, long_):
    """Enquanto a cena corre, as outras recuam para uma roda de 4 m e assistem, em vez de ficarem plantadas na frente."""
    for _ in cena:
        p = onde(long_)
        for s in vivas():
            d = onde(s) - p
            n = math.hypot(d.x, d.y) or 1.0
            if s not in no_centro and n < 380:
                levar(s, max(-1000.0, min(1000.0, p.x + d.x / n * 420)), max(-560.0, min(40.0, p.y + d.y / n * 420)))
        yield


def finalizacao():
    """Joelhadas na conta certa para ela cair com até 22% da vida: levanta tonta, e o Long finaliza."""
    long_ = e["long"]

    def conta(s):
        return next((n for n in range(4) if 0 < vida(s) - 7 * n - 12 <= 6.6), None)

    pensar()
    yield from esperar_livre(long_)
    servem = [s for s in vivas() if conta(s) is not None and est(s) not in CAIDOS]
    if not servem:
        # Nenhuma na conta: uma das que estão ali volta à vida cheia (com o Long cercado, uma nova não tem onde nascer).
        if not vivas():
            chamar_outra()
            pensar()
        servem = vivas()[:1]
        combate(servem[0]).carregar_estado(30.0, 0, 0)
    s = min(servem, key=lambda x: distancia(x, long_))
    no_centro[:] = [s]
    joelhos = conta(s)
    yield from segurar(s)
    for _ in range(joelhos):
        apertar("Chute")
        yield from quadros(0.42)
    # Para o lado com mais espaço, senão ela cai fora do quadro.
    lado = -1.0 if onde(long_).x > 0 else 1.0
    for _ in range(5):
        apertar("Mover", lado, 0.0)
        yield
    apertar("Mover", lado, 0.0)
    apertar("Soco")
    fim = agora() + 5.0
    while agora() < fim and est(s) not in ("TONTO", "MORTO"):
        yield
    if est(s) != "TONTO":
        log("ela não levantou tonta: %s, vida %.0f" % (est(s), vida(s)))
        return
    marcar("levantou tonta")
    fim = agora() + 5.0
    while agora() < fim and est(long_) != "FINALIZANDO":
        perto = distancia(s, long_) <= 110
        ir(s, 0.3 if perto else 1.0)
        if perto and de_frente(s) and est(long_) == "LIVRE":
            apertar("Agarrar")
        yield
    marcar("finalização")


def tudo():
    comando("DisableAllScreenMessages")
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    pensar()
    yield from quadros(ASSENTAR)
    recompor()
    por(e["long"], -420, -220, 0)
    for s, (x, y) in zip(e["sombras"], ((420, -220), (760, -110), (900, -380))):
        por(s, x, y, 180)
    yield from quadros(1.0)
    log("ROTEIRO")
    comecou.append(agora())
    todas()
    yield from quadros(0.8)
    yield from arremesso_nas_duas()
    yield from solta_sozinha()
    todas()
    yield from briga(comecou[0] + BRIGA_ATE)
    yield from abrindo(finalizacao(), e["long"])
    yield from quadros(2.5)
    log("FIM em %.1f s: vida do Long %.0f, estado %s" % (agora() - comecou[0], vida(e["long"]), est(e["long"])))

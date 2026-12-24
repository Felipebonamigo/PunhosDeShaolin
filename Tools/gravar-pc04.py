# PUNHOS DE SHAOLIN — o vídeo do Sopro do Dragão (PC-04, passo 9) e o tempo de quadro com três Sopros na tela.
# Aproveita o Tools/gravar-pc05.py (mapa, robô e medida). Roda no jogo em janela, como ele, com -ExecCmds="py Tools/gravar-pc04.py".
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc05.py",
          encoding="utf-8").read())


def tiros():
    return unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSProjetil)


def arrumar(lugares):
    pensar()
    recompor()
    yield from esperar_livre(e["long"], *e["sombras"])
    por(e["long"], -350, -200, 0)
    for s, (x, y) in zip(e["sombras"], lugares):
        por(s, x, y, 180 if x > 0 else 0)
    combate(e["long"]).carregar_estado(100.0, 100, 0)


def no_ar(quantos):
    """Um Sopro do Long; com 3 (até 4 monges podem soltar juntos), dois a mais nascem ao lado do que o Long solta."""
    apertar("Especial")
    while not tiros():
        yield
    if quantos == 1:
        return
    dele = tiros()[0]
    classe = dele.get_class().get_path_name()
    for y in (-110.0, 110.0):
        antes = set(tiros())
        comando("summon " + classe)
        for t in tiros():
            if t not in antes:
                t.set_actor_location_and_rotation(onde(dele) + unreal.Vector(0, y, 0), unreal.Rotator(0, 0, 0), False, True)
                t.get_editor_property("movimento").set_velocity_in_local_space(unreal.Vector(1600, 0, 0))


def tudo():
    comando("DisableAllScreenMessages")
    comando("r.VSync 0")
    comando("t.MaxFPS 0")
    longe = ((900, -120), (-1000, -350), (950, -480))
    yield from quadros(ASSENTAR)
    juntos, lentos = [], []
    for rodada in range(8):   # as quatro últimas com um Sopro só: separa o custo do jogo do custo do summon do teste
        yield from arrumar(longe)
        yield from quadros(0.3)
        yield from no_ar(3 if rodada < 4 else 1)
        fim = agora() + 0.7   # em voo e no estouro
        while agora() < fim:
            antes = len(medida[0]) if medida else 0
            if not medida:
                medida.append([])
            yield
            novos = medida[0][antes:]
            juntos += novos if rodada < 4 else []
            lentos += [(rodada + 1, round(agora() - fim + 0.7, 2), round(q, 1)) for q in novos if q > 16.6]
        yield from quadros(1.2)
    q = sorted(juntos)
    log("quadro com 3 Sopros: média %.1f ms, 1%% pior %.1f ms, pior %.1f ms (%d quadros)"
        % (sum(q) / len(q), q[int(len(q) * 0.99)], q[-1], len(q)))
    log("acima de 16,6 ms (rodada, segundo depois do disparo, ms): %s" % lentos)
    comando("t.MaxFPS 60")

    yield from arrumar(((10, -200), (-1000, -480), (900, -520)))
    yield from quadros(1.0)
    log("ROTEIRO")
    yield from quadros(2.5)
    # Um inteiro na velocidade do jogo; outro com o disparo e o impacto devagar.
    apertar("Especial")
    yield from quadros(2.2)
    yield from arrumar(((10, -200), (-1000, -480), (900, -520)))
    yield from quadros(0.5)
    apertar("Especial")
    yield from quadros(0.05)
    comando("slomo 0.25")
    while est(e["sombras"][0]) == "LIVRE":
        yield
    yield from quadros(0.5)
    comando("slomo 1")
    yield from quadros(1.2)
    # E na luta: o Sopro abre caminho contra as três que vêm correndo; daí em diante, o robô.
    yield from arrumar(((150, -200), (420, -330), (520, -120)))
    pensar(0, 1, 2)
    yield from quadros(0.15)
    apertar("Especial")
    yield from quadros(0.9)
    yield from robo(agora() + 10.0, agora())
    yield from quadros(1.5)
    log("FIM: vida do Long %.0f, estado %s" % (combate(e["long"]).get_vida(), est(e["long"])))

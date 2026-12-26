# PUNHOS DE SHAOLIN — o vídeo do sangue e do desmembramento (PC-11, passo 8), com o Long jogado pelo robô do PC-05.
# Aproveita o Tools/gravar-pc08.py e os ajudantes do Tools/testar-pc11-no-play.py e roda igual ao primeiro, no L_Fase1_Patio,
# antes da primeira onda, com  -ExecCmds="py Tools/gravar-pc11.py"
# O log diz o começo ("ROTEIRO"), cada parte e o "FIM". O que o roteiro força (e não o robô) sai no log como "roteiro:".
import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"
exec(open(PASTA + "gravar-pc08.py", encoding="utf-8").read())
exec("CLA = [" + open(PASTA + "testar-pc11-no-play.py", encoding="utf-8").read().split("\nCLA = [")[1].split("# ── As cenas")[0])
exec("ALTURA" + open(PASTA + "testar-pc08-no-play.py", encoding="utf-8").read().split("\nALTURA")[1].split("def derrubar")[0])      # e o levar
X, LIMITE = 450.0, 90.0


def foto(nome):
    pass


def lutar(segundos, acabou=lambda: False):
    """O robô luta com quem estiver de pé. O vídeo é o sangue: o Long não morre no meio."""
    long_, luta, fim = e["long"], robo(agora() + segundos, 0.0), agora() + segundos
    vivas()
    while agora() < fim and not acabou() and next(luta, "acabou") != "acabou":
        vivas()
        if vida(long_) < 20:
            combate(long_).carregar_estado(70.0, combate(long_).get_chi(), combate(long_).get_pontos())
        yield


def entrar(quem, dx, y):
    novo = chamar(onde(e["long"]).x + dx, y, 180 if dx > 0 else 0, quem)
    novo.set_editor_property("ia_ligada", True)
    return novo


def tudo():
    long_, inicio = e["long"], None
    j = do_mundo(unreal.GameplayStatics.get_game_instance(mundo_do_jogo()).get_class())[0]
    comando("DisableAllScreenMessages")
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    levar(X)
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    inicio = agora()
    medida.append([])

    def diz(oque):
        log("aos %.1f s, %s" % (agora() - inicio, oque))

    # 1. A luta de verdade: duas Sombras e uma Garra, que corta.
    entrar("Sombra", 330, -90)
    entrar("Garra", 470, 60)
    entrar("Sombra", -480, 0)
    yield from lutar(28.0)
    diz("acaba a luta aberta; partes no chão: %d" % len(partes()))
    for i in vivas():
        i.set_editor_property("ia_ligada", False)
        combate(i).carregar_estado(1.0, 0, 0)
    yield from lutar(4.0)

    # 2. Um atrás do outro, com a vida no fim: cada chute que mata sorteia se arranca.
    for n in range(4):
        antes = len(partes())
        s = chamar(onde(long_).x + 260 * (1 if n % 2 else -1), 0, 0 if n % 2 == 0 else 180)
        combate(s).carregar_estado(1.0, 0, 0)
        p = onde(long_)
        while combate(s).esta_vivo():
            ir(s, 1.0 if distancia(s, long_) > 135 else 0.3)
            if distancia(s, long_) <= 135 and de_frente(s) and est(long_) == "LIVRE":
                apertar("Chute")
            yield
        if n == 3 and not any("Perna" in q.get_class().get_name() for q in partes()):
            sangue(s).arrancar(P.PERNA_ESQUERDA, long_.get_actor_forward_vector())
            log("roteiro: a perna da última saiu a pedido, porque o sorteio não tirou nenhuma")
        yield from quadros(1.1)
        diz("morte %d, partes novas: %d" % (n + 1, len(partes()) - antes))

    # 3. O Sopro queima, e não arranca.
    s = chamar(onde(long_).x + 420, 0, 180)
    combate(s).carregar_estado(5.0, 0, 0)
    combate(long_).encher_chi()
    while est(long_) != "LIVRE" or not de_frente(s):
        ir(s, 0.3)
        yield
    apertar("Especial")
    diz("o Sopro")
    yield from quadros(3.4)

    # 4. A finalização leva a cabeça.
    s = chamar(onde(long_).x + 240, 0, 180)
    combate(s).carregar_estado(17.0, 0, 0)
    while distancia(s, long_) > 115 or est(long_) != "LIVRE":
        ir(s, 0.8)
        yield
    apertar("Agarrar")
    yield from quadros(0.35)
    apertar("Soco")
    yield from ate(lambda: est(s) == "TONTO", 5.0)
    while distancia(s, long_) > 115 or est(long_) != "LIVRE" or not de_frente(s):
        ir(s, 0.8 if distancia(s, long_) > 115 else 0.3)
        yield
    apertar("Agarrar")
    diz("a finalização")
    yield from quadros(4.0)

    # 5. A opção do menu, no meio da luta: o chão fica limpo e nada mais sai.
    entrar("Sombra", 300, 60)
    yield from lutar(2.5)
    o = j.get_opcoes()
    o.sangue = False
    j.definir_opcoes(o)
    diz("sangue desligado")
    entrar("Sombra", -320, -60)
    yield from lutar(7.0)
    o.sangue = True
    j.definir_opcoes(o)
    guardar_o_som()
    relatar("o vídeo todo, com o teto de 60 fps", medida[0])
    log("FIM em %.1f s: vida do Long %.0f" % (agora() - inicio, vida(long_)))

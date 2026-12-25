# PUNHOS DE SHAOLIN — o vídeo da luta contra as Sombras (PC-05, passo 6), com o Long jogado por um robô simples que só
# usa os botões do IMC_Luta. Aproveita o Tools/testar-pc05-no-play.py. Mede o tempo de quadro durante a luta.
# Roda no jogo em janela, sem o editor:
#   UnrealEditor.exe PunhosDeShaolin.uproject /Game/PunhosDeShaolin/Mapas/L_PatioSombras -game -windowed -ResX=1920 -ResY=1080
#     -ExecCmds="py Tools/gravar-pc05.py"
# e o ffmpeg grava a janela, como no Tools/gravar-pc03.py. O log diz quando a luta começa ("ROTEIRO").
import random

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc05-no-play.py",
          encoding="utf-8").read())

ASSENTAR, DURACAO = 10.0, 40.0
CHI_DO_ESPECIAL, VALE_O_ESPECIAL = 30, lambda d, juntas: 260 < d < 700      # o Sopro do Long; outro monge troca isto
sorte = random.Random(7)
medida = []


def mundo_do_jogo():
    # Com a luta em curso, o Long já achado diz o mundo: procurar entre todos os objetos, várias vezes por quadro, pesava 8 ms
    # por quadro na medida, e parecia ser do jogo.
    if e["fase"] == "jogando" and e["long"] and unreal.SystemLibrary.is_valid(e["long"]):
        return e["long"].get_world()
    for lutador in unreal.ObjectIterator(unreal.PDSLutador):
        if "Default__" not in lutador.get_name() and lutador.get_world():
            return lutador.get_world()
    return None


def comando(texto):
    unreal.SystemLibrary.execute_console_command(mundo_do_jogo(), texto)


def foto(nome):
    pass


def ir(alvo, forca=1.0):
    """O analógico na direção do alvo. A câmera olha para -Y: para cima na tela é Y negativo."""
    d = onde(alvo) - onde(e["long"])
    n = max(1.0, (d.x * d.x + d.y * d.y) ** 0.5)
    apertar("Mover", d.x / n * forca, -d.y / n * forca)


def de_frente(alvo):
    d = onde(alvo) - onde(e["long"])
    d.z = 0.0
    return d.normal().dot(e["long"].get_actor_forward_vector()) > 0.92


def vivas():
    """As que estão de pé; o subsistema da luta apaga os corpos antigos, então some da lista quem já não existe."""
    e["sombras"] = [s for s in e["sombras"] if unreal.SystemLibrary.is_valid(s)]
    return [s for s in e["sombras"] if est(s) != "MORTO"]


def chamar_outra():
    """Mais uma Sombra, nascida fora do quadro, do lado oposto ao do Long."""
    lado = 1 if onde(e["long"]).x < 0 else -1
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")
    for s in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo):
        if s not in e["sombras"]:
            por(s, 1080 * lado, sorte.uniform(-450, -80), 180 if lado > 0 else 0)
            e["sombras"].append(s)


def robo(fim, ultima):
    """Vai na mais perto virado para ela, emenda a sequência, chuta quando há duas juntas, defende parte dos golpes e
    solta o Sopro. Até `ultima`, chama outra Sombra 1,5 s depois de cada queda. Acaba com todas no chão."""
    long_ = e["long"]
    proximo, defende_ate, visto, chegadas = agora(), 0.0, set(), []
    quantas = len(vivas())
    while agora() < fim and est(long_) != "MORTO":
        yield
        t = agora()
        quais = vivas()
        chegadas += [t + 1.5] * (quantas - len(quais))
        quantas = len(quais)
        if chegadas and t > chegadas[0]:
            chegadas.pop(0)
            if t < ultima:
                chamar_outra()
                quais = vivas()
                quantas = len(quais)
        if not quais:
            if t > ultima:
                break
            continue
        batendo = [s for s in quais if est(s) == "ATACANDO" and distancia(s, long_) < 230]
        for s in batendo:
            if s not in visto and sorte.random() < 0.6 and est(long_) in ("LIVRE", "DEFENDENDO"):
                ir(s, 0.3)
                defende_ate = t + 0.4
        visto = set(batendo)
        if t < defende_ate:
            apertar("Defender")
            continue
        de_pe = [s for s in quais if est(s) not in CAIDOS]
        if not de_pe:
            continue
        alvo = min(de_pe, key=lambda s: distancia(s, long_))
        d = distancia(alvo, long_)
        # Quem joga segura o analógico para o alvo o tempo todo: o corpo leva uns quadros para virar.
        ir(alvo, 1.0 if d > 140 else 0.3)
        if t < proximo or not de_frente(alvo):
            continue
        juntas = sum(distancia(s, long_) < 210 for s in de_pe)
        if combate(long_).get_chi() >= CHI_DO_ESPECIAL and VALE_O_ESPECIAL(d, juntas) and est(long_) == "LIVRE":
            apertar("Especial")
            proximo = t + 0.8
        elif d <= 150 and est(long_) in ("LIVRE", "ATACANDO"):
            apertar("Chute" if juntas > 1 and sorte.random() < 0.3 else "Soco")
            proximo = t + sorte.uniform(0.1, 0.16)


def tudo():
    comando("DisableAllScreenMessages")
    comando("r.VSync 0")
    comando("t.MaxFPS 0")
    pensar()
    yield from quadros(ASSENTAR)
    pensar(0, 1, 2)
    medida.append([])
    yield from robo(agora() + 8.0, agora() + 8.0)
    q = sorted(medida[0])
    log("quadro na luta: média %.1f ms, 1%% pior %.1f ms (%d quadros)" % (sum(q) / len(q), q[int(len(q) * 0.99)], len(q)))
    comando("t.MaxFPS 60")
    while len(vivas()) < 3:
        chamar_outra()
    e["sombras"] = vivas()
    pensar()
    recompor()
    por(e["long"], -250, -220, 0)
    for s, (x, y) in zip(e["sombras"], ((700, -120), (-1050, -350), (450, -480))):
        por(s, x, y, 180 if x > 0 else 0)
    yield from quadros(1.0)
    log("ROTEIRO")
    pensar(0, 1, 2)
    comeco = agora()
    yield from robo(agora() + DURACAO, agora() + DURACAO - 9.0)
    log("luta de %.1f s" % (agora() - comeco))
    yield from quadros(2.0)
    log("FIM: vida do Long %.0f, estado %s" % (combate(e["long"]).get_vida(), est(e["long"])))


quadro_do_teste = a_cada_quadro


def a_cada_quadro(delta):
    if e["fase"] == "jogando" and medida and len(medida[0]) < 100000:
        medida[0].append(delta * 1000.0)
    quadro_do_teste(delta)
    if e["fase"] == "fechando":
        unreal.unregister_slate_post_tick_callback(e["alca"])
        unreal.SystemLibrary.quit_game(mundo_do_jogo(), None, unreal.QuitPreference.QUIT, False)
        e["fase"] = "fechado"


# Sem editor não há Play para pedir: espera o mapa do jogo assentar.
unreal.unregister_slate_post_tick_callback(e["alca"])
e["fase"] = "esperando o play"
e["alca"] = unreal.register_slate_post_tick_callback(a_cada_quadro)

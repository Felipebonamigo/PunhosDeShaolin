# PUNHOS DE SHAOLIN — o vídeo da luta contra o Mestre Sombra (PC-07, passo 8), com o Long jogado pelo robô do PC-05.
# Aproveita o Tools/gravar-pc05.py e os ajudantes do Tools/testar-pc07-no-play.py e roda igual ao primeiro, com o mapa
# L_PatioMestre e  -ExecCmds="py Tools/gravar-pc07.py"
# Mede os quadros por 8 s com os três inimigos e só então grava ("ROTEIRO"): duas Sombras, a entrada do Mestre com o
# nome na tela, a luta, a cena final e a fuga na fumaça.
import re

import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"
exec(open(PASTA + "gravar-pc05.py", encoding="utf-8").read())
CHEFE = open(PASTA + "testar-pc07-no-play.py", encoding="utf-8").read()
Y = -220.0
exec(CHEFE.split("\nY = -220.0\n")[1].split("# ── As cenas")[0])
exec("def ao_sumir" + CHEFE.split("def ao_sumir")[1])
ACOES["Agarrar"] = unreal.load_asset(ENTRADA + "IA_Agarrar")
CENA = unreal.load_asset("/Game/PunhosDeShaolin/Animacoes/AM_Mestre_Cena")
MESTRE = unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_MestreSombra.BP_MestreSombra_C")   # o summon só acha classe já carregada
FUMACA = unreal.load_asset("/Game/PunhosDeShaolin/Efeitos/NS_FumacaDeSombra")
PASSOS_DA_CENA = ((0.8, "Soco"), (1.4, "Chute"), (2.0, "Agarrar"))      # Data/GolpesFinais.csv, "Atrás da Fumaça"


def relatar(oque, ms):
    """A média, o 1% pior e em que instante da medida caíram os quadros que perdem os 60 por segundo."""
    q, soma, lentos = sorted(ms) or [0.0], 0.0, []
    for m in ms:
        soma += m
        if m > 17.5:
            lentos.append("%.1f s (%.0f ms)" % (soma / 1000.0, m))
    log("%s: média %.1f ms, 1%% pior %.1f ms (%d quadros); lentos: %d %s"
        % (oque, sum(q) / len(q), q[int(len(q) * 0.99)], len(ms), len(lentos), ", ".join(lentos[:14])))


def entrar_o_mestre():
    """Ele aparece na fumaça, do lado com mais espaço; a barra e o nome grande vêm com ele."""
    lado = -1 if onde(e["long"]).x > 0 else 1
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_MestreSombra.BP_MestreSombra_C")
    m = e["mestre"] = [i for i in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo)
                       if str(i.get_editor_property("id_do_lutador")).lower() == "mestresombra"][0]
    m.set_editor_property("ia_ligada", False)
    por_mestre(onde(e["long"]).x + 360 * lado, Y, 180 if lado > 0 else 0)
    unreal.NiagaraFunctionLibrary.spawn_system_at_location(mundo_do_jogo(), FUMACA, onde(m))
    e["sombras"] = [s for s in vivas() if s != m] + [m]


def tudo():
    long_ = e["long"]
    comando("DisableAllScreenMessages")
    comando("r.VSync 0")
    comando("t.MaxFPS 0")
    pensar()
    yield from quadros(ASSENTAR)
    pensar(0, 1, 2)
    medida.append([])
    yield from robo(agora() + 8.0, agora())
    relatar("quadro na luta", medida[0])
    if "-medir" in unreal.SystemLibrary.get_command_line():
        log("FIM da medida")
        return
    comando("t.MaxFPS 60")
    posto = e["mestre"]
    e["sombras"] = [s for s in vivas() if s != posto]
    posto.destroy_actor()
    while len(vivas()) < 2:
        chamar_outra()
    pensar()
    recompor()
    por(long_, -300, Y, 0)
    for s, (x, y) in zip(e["sombras"], ((520, -120), (680, -400))):
        por(s, x, y, 180)
    yield from quadros(3.0)
    log("ROTEIRO")
    comeco, socorros = agora(), 0
    pensar(0, 1)
    yield from robo(agora() + 14.0, agora())
    log("aos %.1f s entra o Mestre" % (agora() - comeco))
    entrar_o_mestre()
    m = e["mestre"]
    yield from quadros(1.6)
    pensar(*range(len(e["sombras"])))
    luta = robo(agora() + 120.0, agora())
    while etapa(m) in ("NORMAL", "GRITANDO", "FURIA") and not tocando(m, CENA):
        if next(luta, "acabou") == "acabou":
            break
        # O vídeo é a luta inteira: o Long não morre no meio. Cada socorro vai para o diário, porque mede a dificuldade.
        if vida(long_) < 20:
            socorros += 1
            combate(long_).carregar_estado(70.0, combate(long_).get_chi(), combate(long_).get_pontos())
        yield
    log("aos %.1f s o Mestre chega ao fim (%s)" % (agora() - comeco, etapa(m)))
    yield from ate(lambda: tocando(m, CENA), 3.0)
    inicio = agora()
    for quando, botao in PASSOS_DA_CENA:
        while agora() < inicio + quando:
            yield
        apertar(botao)
    yield from ate(lambda: not unreal.SystemLibrary.is_valid(m) or m.get_editor_property("hidden"), 6.0)
    log("aos %.1f s ele some" % (agora() - comeco))
    yield from quadros(2.5)
    log("FIM em %.1f s: vida do Long %.0f, socorros %d" % (agora() - comeco, vida(long_), socorros))


# O modo de luta pausa quando a janela perde o foco, e isso se decide quando o mapa abre: desliga e abre de novo.
comando("pds.PausarSemFoco 0")
e["fase"], e["t"] = "trocando de mapa", 0.0


def mapa_trocado(delta):
    if e["fase"] == "trocando de mapa" and e["t"] > 4.0:
        unreal.unregister_slate_post_tick_callback(e["troca"])
        e["fase"], e["t"] = "esperando o play", 0.0


def camera_da_fase(delta):
    """Nos mapas de ensaio a câmera é a do monge: sobe com ele quando ele voa e não olha o chefe. Aqui ela faz como a da
    fase: fica na altura do chão e, na cena final e na fuga, fecha entre os dois."""
    long_, m = e["long"], e.get("mestre")
    if e["fase"] != "jogando" or not long_ or not unreal.SystemLibrary.is_valid(long_):
        return
    foco, meio = e.get("foco", (0.0, unreal.Vector()))
    no_fim = bool(m) and unreal.SystemLibrary.is_valid(m) and etapa(m) in ("FUGINDO", "VENCIDO")
    if no_fim:
        meio = (onde(m) - onde(long_)) * 0.5
    foco = max(0.0, min(1.0, foco + (delta if no_fim else -delta) * 2.5))
    e["foco"] = (foco, meio)
    braco = long_.get_editor_property("braco_da_camera")
    braco.set_editor_property("target_offset", unreal.Vector(meio.x * foco, meio.y * foco, 92 - onde(long_).z))
    braco.set_editor_property("target_arm_length", 900.0 * (1.0 - 0.35 * foco))


e["troca"] = unreal.register_slate_post_tick_callback(mapa_trocado)
unreal.register_slate_post_tick_callback(camera_da_fase)
comando("open " + "/Game/PunhosDeShaolin/Mapas/L_PatioMestre")

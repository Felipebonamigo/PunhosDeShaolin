# PUNHOS DE SHAOLIN — a luta contra três Sombras jogada sozinha (PC-05, passo 3), com o veredito no log ([SOMBRA]).
# Dá Play no L_PatioSombras e confere, cena por cena: fichas, cerco, dano, defesa, Sopro e a derrota do Long.
#   UnrealEditor.exe PunhosDeShaolin.uproject -UseFixedTimeStep -FPS=60 -ExecCmds="py Tools/testar-pc05-no-play.py" ^
#     -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False
# Cada cena é um gerador: a cada `yield` passa um quadro. No fim fecha o editor sozinho.
import unreal

MAPA = "/Game/PunhosDeShaolin/Mapas/L_PatioSombras"
ENTRADA = "/Game/PunhosDeShaolin/Entrada/"
ACOES = {n: unreal.load_asset(ENTRADA + "IA_" + n) for n in ("Mover", "Soco", "Chute", "Pular", "Especial", "Defender")}
CAIDOS = ("LANCADO", "CAIDO", "LEVANTANDO")
e = {"t": 0.0, "fase": "abrindo", "falhas": 0, "alca": None, "cena": None, "long": None, "sombras": [], "fotos": 0}


def mundo_do_jogo():
    return unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_game_world()


def agora():
    return unreal.GameplayStatics.get_time_seconds(mundo_do_jogo())


def log(texto):
    unreal.log_warning("[SOMBRA] %6.2f %s" % (agora() if mundo_do_jogo() else 0.0, texto))


def conferir(oque, certo, visto):
    e["falhas"] += 0 if certo else 1
    log("%s: %s (%s)" % ("PASSOU" if certo else "FALHOU", oque, visto))


def foto(nome):
    e["fotos"] += 1
    unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, "pc05_%02d_%s.png" % (e["fotos"], nome))


def apertar(nome, x=1.0, y=0.0):
    # O Python não tem o "Get Local Player Subsystem" dos Blueprints: o do Play é o único do jogador 1.
    entrada = [s for s in unreal.ObjectIterator(unreal.EnhancedInputLocalPlayerSubsystem)
               if not s.get_name().startswith("Default__")][-1]
    entrada.inject_input_vector_for_action(ACOES[nome], unreal.Vector(x, y, 0), [], [])


def combate(ator):
    return ator.get_editor_property("combate")


def est(ator):
    return str(combate(ator).get_estado()).split(".")[-1].split(":")[0]


def onde(ator):
    return ator.get_actor_location()


def distancia(a, b):
    d = onde(a) - onde(b)
    return (d.x * d.x + d.y * d.y) ** 0.5


def por(ator, x, y, giro):
    ator.teleport(unreal.Vector(x, y, 92), unreal.Rotator(0, 0, giro))


def recompor():
    """Todo mundo de pé e com a vida cheia, para a próxima cena começar igual."""
    for a in [e["long"]] + e["sombras"]:
        combate(a).restaurar()


def pensar(*quais):
    for i, s in enumerate(e["sombras"]):
        s.set_editor_property("ia_ligada", i in quais)


def quadros(segundos):
    fim = agora() + segundos
    while agora() < fim:
        yield


def esperar_livre(*atores):
    fim = agora() + 6.0
    while agora() < fim and any(est(a) != "LIVRE" for a in atores):
        yield


# ── As cenas ──────────────────────────────────────────────────────────────────────────────────────────────
def cerco():
    """O Long parado, apanhando: quem bate, por onde chega, quanto tira."""
    long_, sombras = e["long"], e["sombras"]
    luta = [s for s in unreal.ObjectIterator(unreal.PDSSubsistemaLuta) if s.get_world() == mundo_do_jogo()][0]
    log("três Sombras contra o Long parado")
    pensar(0, 1, 2)
    fichas = batendo = 0
    lados, danos, velocidade, inicio, primeiro, golpes = set(), [], 0.0, agora(), None, [0, 0, 0]
    antes, atacava = combate(long_).get_vida(), [False] * 3
    esperando_de_frente = esperando = 0
    while agora() < inicio + 14.0:
        yield
        fichas = max(fichas, luta.get_atacantes())
        atacam = [est(s) == "ATACANDO" for s in sombras]
        batendo = max(batendo, sum(atacam))
        for i in range(3):
            golpes[i] += atacam[i] and not atacava[i]
            if distancia(sombras[i], long_) < 260:
                lados.add("direita" if onde(sombras[i]).x > onde(long_).x else "esquerda")
                if est(sombras[i]) == "LIVRE":
                    esperando += 1
                    para = (onde(long_) - onde(sombras[i])).normal()
                    esperando_de_frente += para.dot(sombras[i].get_actor_forward_vector()) > 0.7
            if est(sombras[i]) == "LIVRE":
                v = sombras[i].get_velocity()
                velocidade = max(velocidade, (v.x * v.x + v.y * v.y) ** 0.5)
        atacava = atacam
        vida = combate(long_).get_vida()
        if vida < antes:
            danos.append(round(antes - vida, 1))
            primeiro = primeiro or agora() - inicio
        antes = vida
        if vida < 40:
            combate(long_).restaurar()
            antes = combate(long_).get_vida()
        if len(danos) == 3 and e["fotos"] == 0:
            foto("cerco")
    conferir("nunca mais de 2 fichas de ataque", 1 <= fichas <= 2, fichas)
    conferir("nunca mais de 2 batem ao mesmo tempo", 1 <= batendo <= 2, batendo)
    conferir("chegam pelos dois lados", len(lados) == 2, sorted(lados))
    conferir("os três atacam (revezam)", min(golpes) > 0, golpes)
    conferir("o soco tira 6 e o chute 9", bool(danos) and set(danos) <= {6.0, 9.0, 12.0, 15.0}, danos)
    conferir("quem espera perto encara o Long", esperando_de_frente > 0.8 * esperando, "%d de %d quadros" % (esperando_de_frente, esperando))
    log("medida: primeiro golpe em %.1f s, %d golpes certos em 14 s, velocidade máxima %.0f cm/s"
        % (primeiro or -1, len(danos), velocidade))


def defesa_do_long():
    long_, s = e["long"], e["sombras"][0]
    pensar()
    yield from quadros(1.2)
    recompor()
    yield from esperar_livre(long_, *e["sombras"])
    por(long_, 0, -200, 0)
    por(s, 130, -200, 180)
    por(e["sombras"][1], -1000, -700, 0)
    por(e["sombras"][2], 1000, -700, 180)
    for _ in quadros(0.4):
        apertar("Defender")
        yield
    antes = combate(long_).get_vida()
    combate(s).iniciar_golpe("soco1")
    for _ in quadros(0.7):
        apertar("Defender")
        yield
    conferir("defender de frente segura (20% de 6)", 0.9 <= antes - combate(long_).get_vida() <= 1.3,
             round(antes - combate(long_).get_vida(), 2))


def defesa_da_sombra():
    """Um soco por vez, de frente, com a IA ligada; depois pelas costas de quem está defendendo."""
    long_, s = e["long"], e["sombras"][0]
    tiros, segurou, costas = 40, 0, None
    for _ in range(tiros):
        pensar()
        recompor()
        yield from esperar_livre(long_, s)
        por(long_, 0, -200, 0)
        por(s, 130, -200, 180)
        yield
        pensar(0)
        antes = combate(s).get_vida()
        apertar("Soco")
        defendia = False
        for _ in quadros(0.3):
            defendia = defendia or est(s) == "DEFENDENDO"
            yield
        perdeu = antes - combate(s).get_vida()
        segurou += defendia and 0 < perdeu <= 1.5
        if defendia and costas is None:
            pensar()
            combate(s).restaurar()
            combate(s).definir_defesa(True)
            yield from esperar_livre(long_)
            por(long_, onde(s).x + 130, onde(s).y, 180)
            por(s, onde(s).x, onde(s).y, 180)
            combate(s).definir_defesa(True)
            yield
            antes = combate(s).get_vida()
            apertar("Soco")
            yield from quadros(0.3)
            costas = round(antes - combate(s).get_vida(), 1)
            combate(s).definir_defesa(False)
        # A defesa dura 0,55 s: longe do Long e com a IA ligada, ela acaba antes da próxima tentativa.
        por(s, 1000, -700, 180)
        pensar(0)
        yield from quadros(0.65)
        e["sobrou"] = e.get("sobrou", 0) + (est(s) == "DEFENDENDO")
    conferir("a defesa acaba entre uma tentativa e outra", e["sobrou"] == 0, e["sobrou"])
    conferir("a Sombra às vezes defende o soco (perto de 39%)", 0.15 < segurou / tiros < 0.65, "%d de %d" % (segurou, tiros))
    conferir("o golpe pelas costas passa inteiro", costas == 5.0, costas)


def sopro():
    long_, s = e["long"], e["sombras"][0]
    pensar()
    recompor()
    yield from esperar_livre(long_, *e["sombras"])
    por(long_, -300, -200, 0)
    por(s, 300, -200, 180)
    combate(long_).set_editor_property("chi_infinito", True)
    yield from quadros(0.3)
    apertar("Especial")
    caiu, agiu = False, []
    for _ in quadros(1.6):
        if est(s) in CAIDOS and not caiu:
            caiu = True
            s.set_editor_property("ia_ligada", True)
            chao = onde(s)
        elif caiu:
            agiu.append((est(s), s.get_actor_rotation().yaw))
        yield
    conferir("o Sopro derruba a Sombra (22)", caiu and round(30 - combate(s).get_vida()) == 22,
             "%s, vida %.0f" % (est(s), combate(s).get_vida()))
    deitado = [g for q, g in agiu if q == "CAIDO"]
    conferir("caída, a Sombra não gira nem ataca", bool(deitado) and max(deitado) - min(deitado) < 1.0, "%d quadros" % len(deitado))
    combate(long_).set_editor_property("chi_infinito", False)


def derrota():
    long_ = e["long"]
    pensar()
    recompor()
    yield from esperar_livre(long_, *e["sombras"])
    por(long_, 0, -200, 0)
    for s, x in zip(e["sombras"], (200, -200, 500)):
        por(s, x, -200, 180 if x > 0 else 0)
    combate(long_).carregar_estado(5.0, 0, 0)
    pensar(0, 1, 2)
    fim = agora() + 12.0
    while agora() < fim and est(long_) != "MORTO":
        yield
    conferir("as Sombras vencem o Long parado com 5 de vida", est(long_) == "MORTO", est(long_))
    yield from quadros(1.5)
    foto("derrota")
    ataques = 0
    for _ in quadros(2.0):
        ataques += sum(est(s) == "ATACANDO" for s in e["sombras"])
        yield
    conferir("com o Long morto, as Sombras param", ataques == 0, "%d quadros atacando" % ataques)


def tudo():
    pensar()
    yield from quadros(0.5)
    yield from cerco()
    yield from defesa_do_long()
    yield from defesa_da_sombra()
    yield from sopro()
    yield from derrota()
    log("RESULTADO: %d falha(s)" % e["falhas"])


def achar_atores():
    mundo = mundo_do_jogo()
    long_ = unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSLutador)
    sombras = unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSInimigo)
    if len(long_) != 1 or len(sombras) != 3:
        raise RuntimeError("esperava 1 Long e 3 Sombras no Play; achei %d e %d" % (len(long_), len(sombras)))
    e["long"], e["sombras"] = long_[0], sorted(sombras, key=lambda s: s.get_name())
    combate(e["long"]).set_editor_property("mostrar_acerto", False)


def fechar():
    e["fase"], e["t"] = "fechando", 0.0


def a_cada_quadro(delta):
    if e.get("dentro"):   # uma chamada que abre janela de espera faz o Slate rodar outro quadro no meio deste
        return
    e["dentro"] = True
    e["t"] += delta
    try:
        if e["fase"] == "abrindo" and e["t"] > 2.0:
            unreal.EditorLoadingAndSavingUtils.load_map(MAPA)
            unreal.get_editor_subsystem(unreal.LevelEditorSubsystem).editor_request_begin_play()
            e["fase"], e["t"] = "esperando o play", 0.0
        elif e["fase"] == "esperando o play":
            if mundo_do_jogo() and agora() > 1.0:
                achar_atores()
                e["cena"], e["fase"] = tudo(), "jogando"
            elif e["t"] > 90.0:
                raise RuntimeError("o Play não começou em 90 s")
        elif e["fase"] == "jogando":
            try:
                next(e["cena"])
            except StopIteration:
                fechar()
        elif e["fase"] == "fechando" and e["t"] > 1.0:
            unreal.get_editor_subsystem(unreal.LevelEditorSubsystem).editor_request_end_play()
            unreal.unregister_slate_post_tick_callback(e["alca"])
            unreal.SystemLibrary.quit_editor()
    except Exception as erro:
        log("ERRO: %s" % erro)
        if e["fase"] == "fechando":
            unreal.unregister_slate_post_tick_callback(e["alca"])
            unreal.SystemLibrary.quit_editor()
        fechar()
    finally:
        e["dentro"] = False


e["alca"] = unreal.register_slate_post_tick_callback(a_cada_quadro)

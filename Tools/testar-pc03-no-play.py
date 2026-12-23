# PUNHOS DE SHAOLIN — o primeiro soco jogado sozinho (PC-03), para conferir sem ninguém no controle.
# Abre o editor, dá Play no L_Treino e aperta as ações do IMC_Luta (o mesmo caminho do controle, com o analógico).
# Escreve no log cada mudança de estado e de vida (linhas [SOCO]), confere o passo 6 do cartão (linhas [SOCO] PASSOU
# e FALHOU) e tira fotos em Saved/Screenshots.
#   UnrealEditor.exe PunhosDeShaolin.uproject -UseFixedTimeStep -FPS=60 -ExecCmds="py Tools/testar-pc03-no-play.py" ^
#     -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False
# (sem a última opção, o editor em segundo plano cai para uns 3 quadros por segundo.)
# O passo fixo deixa cada quadro valer 1/60 s de jogo, por mais que a foto ou o PC demorem: o resultado se repete.
# (-ExecutePythonScript não serve: fecha o editor logo depois de rodar o script, antes do Play.)
# No fim fecha o editor sozinho.
import unreal

MAPA = "/Game/PunhosDeShaolin/Mapas/L_Treino"
ENTRADA = "/Game/PunhosDeShaolin/Entrada/"
ACOES = {n: unreal.load_asset(ENTRADA + "IA_" + n) for n in ("Mover", "Soco", "Chute", "Pular")}
estado = {"t": 0.0, "jogo": 0.0, "fase": "abrindo", "passo": 0, "visto": {}, "fotos": 0, "alca": None, "espera": 0.0,
          "mover": 0.0, "marca": 0.0, "historia": [], "falhas": 0,
          "poses": {}, "punho": {}, "tremor": 0.0, "camera": None}
POSES = {"LANCADO": "AM_Pose_NoAr", "CAIDO": "AM_Pose_Caido", "LEVANTANDO": "AM_Pose_Levantar",
         "TONTO": "AM_Pose_Tonto", "DEFENDENDO": "AM_Pose_Guarda"}

def log(texto):
    unreal.log("[SOCO] %6.2f %s" % (estado["jogo"], texto))


def mundo_do_jogo():
    return unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_game_world()


def foto(nome):
    estado["fotos"] += 1
    unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, "pc03_%02d_%s.png" % (estado["fotos"], nome))


def atores(mundo):
    long_ = unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSLutador)
    bonecos = unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSBonecoDeTreino)
    bonecos = sorted(bonecos, key=lambda b: b.get_actor_location().y)   # esquerda, meio (defende), direita
    return (long_[0] if long_ else None), bonecos


def apertar(nome, x=1.0):
    # O Python não tem o "Get Local Player Subsystem" dos Blueprints: o do Play é o único do jogador 1.
    entrada = [e for e in unreal.ObjectIterator(unreal.EnhancedInputLocalPlayerSubsystem)
               if not e.get_name().startswith("Default__")][-1]
    entrada.inject_input_vector_for_action(ACOES[nome], unreal.Vector(x, 0, 0), [], [])


def olhar(nome, ator):
    c = ator.get_editor_property("combate")
    agora = (str(c.get_estado()).split(".")[-1].split(":")[0], round(c.get_vida(), 1), c.get_combo())
    if estado["visto"].get(nome) != agora:
        estado["visto"][nome] = agora
        local = ator.get_actor_location()
        estado["historia"].append((estado["jogo"], nome) + agora)
        log("%-8s estado=%-11s vida=%6.1f combo=%d em (%.0f, %.0f, %.0f)" % (nome, agora[0], agora[1], agora[2],
                                                                            local.x, local.y, local.z))


def olhar_o_corpo():
    """O que se vê: a pose de cada estado, até onde vai o punho no golpe e quanto a câmera treme."""
    for b in estado["bonecos"]:
        est = str(b.get_editor_property("combate").get_estado()).split(".")[-1].split(":")[0]
        montagem = b.get_editor_property("mesh").get_anim_instance().get_current_active_montage()
        if est in POSES:
            estado["poses"].setdefault(est, set()).add(montagem.get_name() if montagem else "nenhuma")
    malha = estado["long"].get_editor_property("mesh")
    aqui = estado["long"].get_actor_location()
    alcance = max((malha.get_socket_location(o) - aqui).dot(estado["long"].get_actor_forward_vector())
                  for o in ("hand_l", "hand_r", "foot_l", "foot_r"))
    estado["punho"][round(estado["jogo"], 3)] = alcance
    giro = unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0).get_camera_rotation()
    if estado["camera"]:
        estado["tremor"] = max(estado["tremor"], abs(giro.pitch - estado["camera"].pitch), abs(giro.roll))
    estado["camera"] = estado["camera"] or giro


def por(ator, x, y, giro):
    ator.teleport(unreal.Vector(x, y, 92), unreal.Rotator(0, 0, giro))


def ao_lado(boneco, lado, giro):
    onde = boneco.get_actor_location()
    por(estado["long"], onde.x + 130 * lado, onde.y, giro)


def andar(x):
    estado["mover"] = x


def conferir(oque, certo, visto):
    if not certo:
        estado["falhas"] += 1
    log("%s: %s (%s)" % ("PASSOU" if certo else "FALHOU", oque, visto))


def danos(nome, de, ate):
    """O que cada golpe tirou de `nome` entre os dois tempos, com o estado em que ficou."""
    antes, saida = None, []
    for quando, quem, est, vida, _ in estado["historia"]:
        if quem != nome:
            continue
        if antes is not None and vida < antes and de <= quando <= ate:
            saida.append((round(antes - vida, 1), est))
        antes = vida
    return saida


def vereditos():
    seq = danos("esquerda", 0.9, 3.0)
    conferir("a sequência X, X, X tira 5, 6 e 10", [d for d, _ in seq[:3]] == [5, 6, 10], seq)
    conferir("só o terceiro soco lança", [e == "LANCADO" for _, e in seq[:3]] == [False, False, True], seq)
    conferir("o chute aéreo pega o boneco lançado", len(seq) > 3, seq[3:])
    golpes = [q for q, quem, est, _, _ in estado["historia"] if quem == "Long" and 4.4 < q < 6.0 and est == "LIVRE"]
    conferir("o soco no vazio não emenda (livre em 0,26 s)", bool(golpes) and golpes[0] < 4.5 + 0.32, golpes)
    frente, costas = danos("defende", 5.9, 7.0), danos("defende", 7.0, 8.5)
    conferir("na defesa, 20% pela frente", [d for d, _ in frente] == [1], frente)
    conferir("na defesa, dano inteiro pelas costas", [d for d, _ in costas] == [5], costas)
    chute = danos("direita", 8.4, 9.6)
    conferir("o chute no meio do soco não corta a sequência", [d for d, _ in chute] == [5, 6], chute)
    corrida = danos("direita", 11.0, 13.0)
    conferir("correndo, o X é a investida (14)", [d for d, _ in corrida] == [14], corrida)
    for est, pose in POSES.items():
        visto = estado["poses"].get(est, set())
        conferir("a pose de %s" % est, visto == {pose}, sorted(visto))
    # O punho (ou o pé) esticado na hora em que o dano entra, nos três socos: é o que faz o golpe parecer acertar.
    for i, quando in enumerate([q for q, quem, _, _, c in estado["historia"] if quem == "Long" and 0 < c < 4 and q < 1.8][:3]):
        perto = [a for q, a in estado["punho"].items() if abs(q - quando) < 0.035]
        conferir("no acerto do soco %d o punho está esticado (60 cm ou mais)" % (i + 1), max(perto) >= 60,
                 "%.0f cm" % max(perto))
    # O chute aéreo só alcança o lançado com a gravidade 3 (aprovada em 23/12/2026); o monge continua com 5.
    for classe, certa in ((unreal.PDSInimigo, 3.0), (unreal.PDSBonecoDeTreino, 3.0), (unreal.PDSLutador, 5.0)):
        g = unreal.get_default_object(classe).get_editor_property("combate").get_editor_property("gravidade_no_ar")
        conferir("a gravidade no voo de %s é %.0f" % (classe.__name__, certa), g == certa, g)
    conferir("a câmera treme no acerto", estado["tremor"] > 0.05, "%.2f graus" % estado["tremor"])
    log("RESULTADO: %d falha(s)" % estado["falhas"])


# O roteiro: (quando, o que é, o que fazer). `quando` são segundos de jogo, ou "+s": segundos depois de o Long ficar
# livre de novo (o tempo de reação de quem joga).
def roteiro(bonecos):
    esq, meio, dir_ = bonecos
    soco, chute, pulo = lambda: apertar("Soco"), lambda: apertar("Chute"), lambda: apertar("Pular")

    def longe():
        por(estado["long"], dir_.get_actor_location().x - 600, dir_.get_actor_location().y, 0)
        dir_.get_editor_property("combate").set_editor_property("sempre_tonto_ao_levantar", True)

    return [
        (0.0, "o Long de frente para o boneco da esquerda", lambda: ao_lado(esq, -1, 0)),
        (0.8, "foto parado", lambda: foto("parado")),
        # Cada aperto no meio do golpe anterior (fica guardado e emenda).
        (1.0, "soco 1", soco), (1.1, "foto do soco 1", lambda: foto("soco1")),
        (1.12, "soco 2", soco), (1.28, "foto do soco 2", lambda: foto("soco2")),
        (1.32, "soco 3 (lança)", soco), (1.52, "foto do soco 3", lambda: foto("soco3")),
        # Quem persegue o boneco lançado já vem com o analógico para ele; sem isso o chute não alcança (PC-03, diário).
        (1.6, "analógico para a frente", lambda: andar(1.0)),
        ("+0.05", "pulo", pulo),
        (0.12, "chute aéreo", chute), (0.12, "foto do chute aéreo", lambda: foto("chute_aereo")),
        (0.3, "solta o analógico", lambda: andar(0.0)),
        (4.2, "de costas para o boneco", lambda: ao_lado(dir_, -1, 180)),
        (4.5, "soco no vazio", soco), (4.6, "soco no vazio de novo (não deve emendar)", soco),
        (5.7, "de frente para o boneco que defende", lambda: ao_lado(meio, -1, 0)),
        (6.0, "soco pela frente na defesa", soco), (6.1, "foto da defesa", lambda: foto("defesa")),
        (7.0, "atrás do boneco que defende", lambda: ao_lado(meio, 1, 180)),
        (7.3, "soco pelas costas", soco),
        (8.2, "de frente para o boneco da direita", lambda: ao_lado(dir_, -1, 0)),
        (8.5, "soco 1", soco), (8.56, "chute no meio do soco", chute), (8.62, "soco 2", soco),
        (10.5, "longe, para correr", longe),
        (10.7, "corre", lambda: andar(1.0)), (11.4, "soco correndo", soco),
        (11.5, "foto da investida", lambda: foto("investida")), (11.6, "solta", lambda: andar(0.0)),
        (13.8, "fim", None),
    ]


def esta_na_hora(quando, agora):
    if isinstance(quando, str):   # "+s": espera o Long ficar livre
        if estado["visto"]["Long"][0] != "LIVRE":
            estado["marca"] = agora
            return False
        return agora - estado["marca"] >= float(quando)
    # Os tempos curtos depois do "+s" contam a partir do passo anterior.
    if estado["passo"] and quando < 0.8:
        return agora - estado["marca"] >= quando
    return agora >= quando


def fechar():
    estado["fase"] = "fechando"
    estado["espera"] = estado["t"]


def a_cada_quadro(delta):
    estado["t"] += delta
    try:
        if estado["fase"] == "abrindo":
            if estado["t"] > 2.0:
                unreal.EditorLoadingAndSavingUtils.load_map(MAPA)
                unreal.get_editor_subsystem(unreal.LevelEditorSubsystem).editor_request_begin_play()
                estado["fase"] = "esperando o play"
                estado["espera"] = estado["t"]
        elif estado["fase"] == "esperando o play":
            mundo = mundo_do_jogo()
            if mundo and unreal.GameplayStatics.get_time_seconds(mundo) > 2.0:
                long_, bonecos = atores(mundo)
                if not long_ or len(bonecos) < 3:
                    log("ERRO: não achei o Long e os 3 bonecos no Play")
                    fechar()
                    return
                estado["long"], estado["bonecos"] = long_, bonecos
                estado["lista"] = roteiro(bonecos)
                estado["inicio"] = unreal.GameplayStatics.get_time_seconds(mundo)
                estado["fase"] = "jogando"
                log("Play começou")
            elif estado["t"] - estado["espera"] > 90.0:
                log("ERRO: o Play não começou em 90 s")
                fechar()
        elif estado["fase"] == "jogando":
            agora = unreal.GameplayStatics.get_time_seconds(mundo_do_jogo()) - estado["inicio"]
            estado["jogo"] = agora
            olhar("Long", estado["long"])
            for nome, b in zip(("esquerda", "defende", "direita"), estado["bonecos"]):
                olhar(nome, b)
            olhar_o_corpo()
            if estado["mover"]:
                apertar("Mover", estado["mover"])
            while estado["passo"] < len(estado["lista"]) and esta_na_hora(estado["lista"][estado["passo"]][0], agora):
                _, oque, faz = estado["lista"][estado["passo"]]
                estado["passo"] += 1
                estado["marca"] = agora
                log("→ " + oque)
                if faz is None:
                    vereditos()
                    fechar()
                    return
                faz()
        elif estado["fase"] == "fechando":
            if estado["t"] - estado["espera"] > 1.0:
                unreal.get_editor_subsystem(unreal.LevelEditorSubsystem).editor_request_end_play()
                unreal.unregister_slate_post_tick_callback(estado["alca"])
                log("acabou; fechando o editor")
                unreal.SystemLibrary.quit_editor()
    except Exception as erro:
        log("ERRO: %s" % erro)
        if estado["fase"] != "fechando":
            fechar()


estado["alca"] = unreal.register_slate_post_tick_callback(a_cada_quadro)

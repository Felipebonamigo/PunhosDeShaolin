# PUNHOS DE SHAOLIN — o sangue e o desmembramento jogados sozinhos (PC-11, passo 7), com o veredito no log ([SOMBRA]).
# Usa os ajudantes dos testes do PC-05, do PC-07 e do PC-08 e roda igual a eles, com -ExecCmds="py Tools/testar-pc11-no-play.py"
# (com  -cenas=cada_parte,poca  roda só essas). Quem apanha não pensa: aqui se confere o que sai dele, não a luta.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc08-no-play.py", encoding="utf-8").read())
CLA = [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("Sombra", "Garra")]    # o summon só acha classe carregada
P = unreal.PDSParte
PARTES = ((P.CABECA, "head", "Cabeca"), (P.BRACO_ESQUERDO, "upperarm_l", "Braco_E"), (P.BRACO_DIREITO, "upperarm_r", "Braco_D"),
          (P.PERNA_ESQUERDA, "thigh_l", "Perna_E"), (P.PERNA_DIREITA, "thigh_r", "Perna_D"))
X = 700.0       # antes da primeira onda


def foto(nome):
    e["fotos"] += 1
    unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, "pc11_%02d_%s.png" % (e["fotos"], nome))


def comando(texto):
    unreal.SystemLibrary.execute_console_command(mundo_do_jogo(), texto)


def sangue(ator):
    return ator.get_editor_property("sangue")


def corpo(ator):
    return ator.get_editor_property("mesh")


def os_que(classe, serve):
    return [o for o in do_mundo(classe) if unreal.SystemLibrary.is_valid(o) and serve(o)]


def nomes(lista):
    return {o.get_path_name() for o in lista}


def efeitos(nome):
    return os_que(unreal.NiagaraComponent, lambda n: n.is_active() and n.get_asset() and n.get_asset().get_name() == nome)


def manchas(nome="M_Sangue_Respingo"):
    return os_que(unreal.DecalComponent, lambda d: d.get_decal_material() and d.get_decal_material().get_name() == nome)


def partes():
    return os_que(unreal.PDSParteArrancada, lambda p: "BP_Pedaco" not in p.get_class().get_name())


def pedacos_no_chao():
    return os_que(unreal.PDSParteArrancada, lambda p: "BP_Pedaco" in p.get_class().get_name())


def tampas(ator):
    return [t.static_mesh.get_name() for t in ator.get_components_by_class(unreal.StaticMeshComponent)
            if t.static_mesh and t.static_mesh.get_name().startswith("SM_Toco_")]


def sujo(ator, parametro="Sangue"):
    """O quanto o pano do corpo está sujo (0 a 1)."""
    pano = corpo(ator).get_material(0)
    return round(pano.get_scalar_parameter_value(parametro), 2) if isinstance(pano, unreal.MaterialInstanceDynamic) else 0.0


def chamar(x, y=0.0, giro=90.0, quem="Sombra"):
    """Mais um do clã, inteiro e sem pensar. Giro 90: de frente para a câmera, com a esquerda dele no +X."""
    havia = nomes(do_mundo(unreal.PDSInimigo))
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (quem, quem))
    novo = [i for i in do_mundo(unreal.PDSInimigo) if i.get_path_name() not in havia][0]
    novo.set_editor_property("ia_ligada", False)
    novo.get_editor_property("character_movement").stop_movement_immediately()
    novo.teleport(unreal.Vector(x, y, ALTURA), unreal.Rotator(0, 0, giro))
    return novo


def tirar(*quais):
    for a in quais:
        if unreal.SystemLibrary.is_valid(a):
            a.destroy_actor()


def olhar(ponto, de):
    """Uma câmera à parte, para a foto de perto. Sem argumentos úteis (None), devolve a da fase."""
    jogador = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0)
    if ponto is None:
        jogador.set_view_target_with_blend(e["diretor"])
        return
    if "olho" not in e:
        comando("summon /Script/Engine.CameraActor")
        e["olho"] = do_mundo(unreal.CameraActor)[-1]
    e["olho"].set_actor_location_and_rotation(de, unreal.MathLibrary.find_look_at_rotation(de, ponto), False, True)
    jogador.set_view_target_with_blend(e["olho"])


def bater(quem, alvo, golpe, de=-1):
    """`quem` chega pelo lado `de` (-1: pelo -X) e acerta o alvo. Deixa em e["saiu"] os jatos, os respingos, a que distância do
    peito o jato nasceu e quanto a vida caiu."""
    combate(quem).restaurar()
    yield from esperar_livre(quem)
    p = onde(alvo)
    quem.teleport(unreal.Vector(p.x + 120 * de, p.y, ALTURA), unreal.Rotator(0, 0, 0 if de < 0 else 180))
    yield
    havia, antes, tinha, novos = nomes(efeitos("NS_Sangue_Jato")), len(manchas()), vida(alvo), []
    combate(quem).iniciar_golpe(golpe)
    fim = agora() + 0.6
    while agora() < fim and not novos and vida(alvo) == tinha:
        yield
        novos = [n for n in efeitos("NS_Sangue_Jato") if n.get_path_name() not in havia]
    jatos = longe = 0
    if novos:
        lido = novos[0].get_variable_int("Jatos")
        jatos = lido[0] if isinstance(lido, tuple) else lido
        longe = round((novos[0].get_world_location() - corpo(alvo).get_socket_location("spine_03")).length())
    yield from quadros(0.45)
    e["saiu"] = (jatos, len(manchas()) - antes, longe, round(tinha - vida(alvo), 1))


# ── As cenas ──────────────────────────────────────────────────────────────────────────────────────────────
def quanto_sai():
    long_, s, g = e["long"], chamar(X, 0, 180), chamar(X + 400, 0, 180, "Garra")
    yield from bater(long_, s, "soco1")
    fraco = e["saiu"]
    conferir("soco fraco espirra pouco e não chega ao chão", 1 <= fraco[0] <= 2 and fraco[1] == 0, fraco)
    combate(s).restaurar()
    yield from bater(long_, s, "chute")
    forte = e["saiu"]
    conferir("chute espirra mais e respinga o chão", forte[0] > fraco[0] and forte[1] == 1, forte)
    conferir("o jato sai do peito", max(fraco[2], forte[2]) < 40, (fraco[2], forte[2]))
    conferir("a roupa vai sujando", 0 < sujo(s) < 1, sujo(s))
    foto("chute")
    levar(X)
    yield
    yield from bater(g, long_, "soco1", 1)
    garra = e["saiu"]
    conferir("a Garra corta: com menos dano, sangra mais", garra[3] < forte[3] and garra[0] > forte[0], garra)
    foto("garra")
    combate(long_).restaurar()
    tirar(g)
    yield from esperar_livre(s)
    combate(s).restaurar()
    s.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 180))
    combate(s).definir_defesa(True)
    yield from bater(long_, s, "soco1")
    conferir("a defesa não sangra", e["saiu"][:2] == (0, 0) and e["saiu"][3] <= 1.5, e["saiu"])
    tirar(s)


def fogo():
    long_, s, antes = e["long"], chamar(X + 300, 0, 180), len(partes())
    levar(X - 200)
    combate(long_).restaurar()
    combate(long_).encher_chi()
    combate(s).carregar_estado(5.0, 0, 0)
    yield from esperar_livre(long_)
    manchado = len(manchas())
    combate(long_).iniciar_golpe("especial")
    yield from ate(lambda: efeitos("NS_Queima"), 2.0)
    acesa = len(efeitos("NS_Queima"))
    yield from quadros(0.35)
    foto("fogo")
    conferir("o Sopro acende o corpo e chamusca o pano", acesa == 1 and sujo(s, "Queimado") > 0.3, (acesa, sujo(s, "Queimado")))
    # Ela desliga aos 3 s, e a última fumaça ainda sobe por 1,7 s.
    yield from quadros(4.6)
    conferir("a queima se apaga", not efeitos("NS_Queima"), len(efeitos("NS_Queima")))
    conferir("fogo mata sem arrancar e sem sangrar", not combate(s).esta_vivo() and (len(partes()), len(manchas())) == (antes, manchado),
             (len(partes()) - antes, len(manchas()) - manchado))
    tirar(s)


def fogo_no_vivo():
    """Quem sobrevive ao Sopro não anda em brasa o resto da luta: esfria e fica só chamuscado."""
    long_, s = e["long"], chamar(X + 300, 0, 180)
    levar(X - 200)
    combate(long_).encher_chi()
    combate(s).carregar_estado(5000.0, 0, 0)
    yield from esperar_livre(long_)
    combate(long_).iniciar_golpe("especial")
    yield from ate(lambda: sujo(s, "Queimado") > 0.3, 2.0)
    aceso = sujo(s, "Queimado")
    yield from quadros(7.0)
    conferir("quem sobrevive ao Sopro esfria", combate(s).esta_vivo() and aceso > 0.3 and 0.0 < sujo(s, "Queimado") < 0.2, (aceso, sujo(s, "Queimado"), vida(s)))
    foto("esfriou")
    tirar(s)


def veste_o_corpo_novo():
    """Os do PC-106: o corpo pintado, com as mãos de antes (e, na Garra, as lâminas), do tamanho e no chão de antes."""
    for quem, quais in (("Sombra", ["Corpo", "Luvas"]), ("Garra", ["Corpo", "Luvas", "Laminas"])):
        s = chamar(X - 100, quem=quem)
        yield from quadros(0.3)
        m = corpo(s)
        partes_ = [str(x) for x in m.get_material_slot_names()]
        tinta = m.get_material(0).get_texture_parameter_value("Cor") if m.get_material(0) else None
        tinta = tinta.get_name() if tinta else ""
        conferir("%s veste o corpo pintado" % quem, partes_ == quais and tinta == "T_%s_Cor" % quem, (partes_, tinta))
        caixa = m.get_skeletal_mesh_asset().get_bounds()
        alto, chao = caixa.box_extent.z * 2, caixa.origin.z - caixa.box_extent.z
        conferir("%s tem a altura do corpo antigo e pisa no chão" % quem, 170 < alto < 184 and abs(chao) < 4, (round(alto, 1), round(chao, 1)))
        if quem == "Garra":
            havia = nomes(partes())
            sangue(s).arrancar(unreal.PDSParte.BRACO_ESQUERDO, unreal.Vector(1, 0.35, 0))
            novas = [p for p in partes() if p.get_path_name() not in havia]
            leva = {str(x) for p in novas for x in p.get_editor_property("malha").get_material_slot_names()}
            conferir("o braço da Garra sai pintado e com as lâminas", {"Corpo", "Luvas", "Laminas"} <= leva, sorted(leva))
            tirar(*novas)
        tirar(s)


def cada_parte():
    yield from veste_o_corpo_novo()
    levar(X - 500)
    donos, voaram, manchado = [], [], len(manchas())
    for n, (parte, osso, nome) in enumerate(PARTES):
        s = chamar(X - 320 + 160 * n)
        donos.append(s)
        yield from quadros(0.3)
        era, havia = corpo(s).get_socket_location(osso), nomes(partes())
        para = unreal.Vector({"E": 1.0, "D": -1.0}.get(nome[-1], 0.3), 0.35, 0)
        saiu = sangue(s).arrancar(parte, para)
        novas = [p for p in partes() if p.get_path_name() not in havia]
        de_novo = sangue(s).arrancar(parte, para)
        longe = round((novas[0].get_actor_location() - era).length(), 1) if novas else -1
        conferir("%s: sai uma vez só, de onde estava" % nome, saiu and not de_novo and len(novas) == 1 and longe < 8, (saiu, de_novo, len(novas), longe))
        conferir("%s: some do corpo e deixa a tampa" % nome, corpo(s).is_bone_hidden_by_name(osso) and tampas(s) == ["SM_Toco_Sombra_" + nome], tampas(s))
        voaram += novas
        peca = novas[0].get_editor_property("malha")
        encaixe = [str(x) for x in peca.get_material_slot_names() if str(x) not in ("Carne", "Osso")][0]
        conferir("%s: veste o pano de quem a perdeu" % nome, peca.get_material_by_name(encaixe) == corpo(s).get_material_by_name(encaixe), encaixe)
        if nome == "Cabeca":
            leva = {str(x) for x in peca.get_material_slot_names()}
            soltas = [c.static_mesh.get_name() for c in s.get_components_by_class(unreal.StaticMeshComponent) if c.is_visible() and c.static_mesh]
            alto = round(peca.static_mesh.get_bounding_box().max.z - peca.static_mesh.get_bounding_box().min.z, 1)
            conferir("a cabeça leva o capuz", "Corpo" in leva and alto > 25 and all(x.startswith("SM_Toco_") for x in soltas), (sorted(leva), alto, soltas))
        meio = corpo(s).get_socket_location(osso)
        olhar(meio, meio + unreal.Vector(60 * para.x, 190, 45))
        yield from quadros(0.12)
        foto("corta_" + nome)
        yield from quadros(0.25)
        foto("toco_" + nome)
        yield
    e["primeira"] = (voaram[0], agora() - 1.9)
    olhar(None, None)
    yield from quadros(2.5)
    paradas = [(round(p.get_actor_location().z), round(p.get_velocity().length())) for p in voaram]
    conferir("caem no chão e param", all(-10 < z < 60 and v < 40 for z, v in paradas), paradas)
    conferir("mancham onde bateram", len(manchas()) - manchado >= len(voaram), len(manchas()) - manchado)
    foto("caidas")
    longe = max(distancia(p, s) for p, s in zip(voaram, donos))
    log("medida: a parte que foi mais longe caiu a %.0f cm" % longe)
    for p in voaram[:2]:
        meio = p.get_actor_location()
        olhar(meio, meio + unreal.Vector(25, 110, 70))
        yield from quadros(0.1)
        foto("no_chao")
        yield
    olhar(None, None)
    tirar(*donos)


def poca():
    long_, s = e["long"], chamar(X, 0, 180)
    combate(s).carregar_estado(1.0, 0, 0)
    havia = nomes(manchas("M_Sangue_Poca"))
    yield from bater(long_, s, "chute")
    yield from ate(lambda: nomes(manchas("M_Sangue_Poca")) - havia, 6.0)
    novas = [d for d in manchas("M_Sangue_Poca") if d.get_path_name() not in havia]
    meio = unreal.SystemLibrary.get_component_bounds(corpo(s))[0]
    aonde = novas[0].get_world_location() if novas else unreal.Vector()
    longe = round(((aonde.x - meio.x) ** 2 + (aonde.y - meio.y) ** 2) ** 0.5)
    conferir("a poça nasce embaixo de onde o corpo parou", len(novas) == 1 and longe < 80, (len(novas), longe, "o corpo voou %d cm" % abs(meio.x - X)))
    yield from quadros(2.2)
    foto("poca")
    olhar(meio, meio + unreal.Vector(60, 260, 190))
    yield from quadros(0.1)
    foto("poca_de_perto")
    yield
    olhar(None, None)
    tirar(s)


def lado_certo():
    """Quem apanha está de frente para a câmera: a direita dele é o -X. A morte forte arranca às vezes, e do lado do golpe."""
    for de, letra, lado in ((-1, "_D", "direita"), (1, "_E", "esquerda")):
        mortes, sairam = 0, []
        while mortes < 14 and len(sairam) < 2:
            s = chamar(X)
            combate(s).carregar_estado(1.0, 0, 0)
            havia = nomes(partes())
            yield from bater(e["long"], s, "chute", de)
            mortes += 1
            sairam += [p.get_class().get_name() for p in partes() if p.get_path_name() not in havia]
            tirar(s)
        conferir("golpe vindo da %s arranca às vezes, e desse lado" % lado, bool(sairam) and mortes > len(sairam) - 1
                 and all(letra in n or "Cabeca" in n for n in sairam), "%d em %d mortes: %s" % (len(sairam), mortes, sairam))


def finalizacao():
    long_, s = e["long"], chamar(X, 0, 180)
    levar(X - 110)
    combate(long_).restaurar()
    yield from esperar_livre(long_)
    combate(s).carregar_estado(17.0, 0, 0)
    apertar("Agarrar")
    yield from quadros(0.2)
    apertar("Soco")
    yield from ate(lambda: est(s) == "TONTO", 5.0)
    yield from esperar_livre(long_)
    long_.teleport(unreal.Vector(onde(s).x - 110, onde(s).y, ALTURA), unreal.Rotator(0, 0, 0))
    yield
    havia = nomes(partes())
    apertar("Agarrar")
    yield from ate(lambda: est(s) == "MORTO", 3.0)
    yield from quadros(0.15)
    novas = [p.get_class().get_name() for p in partes() if p.get_path_name() not in havia]
    foto("finalizacao")
    conferir("a finalização leva a cabeça", novas == ["BP_Parte_Sombra_Cabeca_C"], (est(s), novas))
    yield from quadros(1.0)
    tirar(s)


def afunda():
    """A primeira parte arrancada vive 30 s e, no último segundo e meio, entra no chão."""
    parte, nasceu = e["primeira"]
    if agora() - nasceu > 28.0:
        s = chamar(X + 200)
        sangue(s).arrancar(P.BRACO_ESQUERDO, unreal.Vector(1, 0, 0))
        parte, nasceu = partes()[-1], agora()
        tirar(s)
    while agora() < nasceu + 27.5:
        yield
    alto = parte.get_actor_location().z
    while agora() < nasceu + 29.6:
        yield
    desceu = alto - parte.get_actor_location().z
    yield from quadros(1.2)
    conferir("a parte some afundando, sem piscar", desceu > 8 and not unreal.SystemLibrary.is_valid(parte),
             (round(desceu), unreal.SystemLibrary.is_valid(parte)))


def limites():
    donos = []
    for n in range(6):
        s = chamar(X - 250 + 100 * n, -60 + 120 * (n % 2))
        donos.append(s)
        for parte, _, nome in PARTES:
            sangue(s).arrancar(parte, unreal.Vector({"E": 1.0, "D": -1.0}.get(nome[-1], 0.3), 0.3, 0))
        yield from quadros(0.1)
    foto("muita_coisa")
    yield from quadros(2.0)
    conferir("no máximo 24 partes na tela", len(partes()) == 24, len(partes()))
    # As que passam da conta levam meio segundo sumindo: conta-se depois de elas irem.
    yield from ate(lambda: len(manchas()) + len(manchas("M_Sangue_Poca")) <= 60, 3.0)
    conferir("no máximo 60 manchas", len(manchas()) + len(manchas("M_Sangue_Poca")) <= 60, (len(manchas()), len(manchas("M_Sangue_Poca"))))
    e["donos"] = donos


def pedacos():
    """Golpe forte arranca carne de quem segue vivo; o leve, não; a morte, quatro; e nunca passam do limite."""
    for i in do_mundo(unreal.PDSInimigo):       # o Bruto lançado bateria nos guardas do Pátio, e eles também soltariam pedaços
        i.destroy_actor()
    long_, s = e["long"], chamar(X, 0, 180, "Bruto")
    combate(s).set_editor_property("vida_maxima", 900.0)
    for golpe, certos in (("soco1", 0), ("chute", 1)):
        yield from quadros(0.8)
        yield from esperar_livre(long_, s)
        s.teleport(unreal.Vector(X, 0, onde(s).z), unreal.Rotator(0, 0, 180))       # cada chute o leva para mais perto da luta da fase
        combate(s).carregar_estado(900.0, 0, 0)
        havia = len(pedacos_no_chao())
        yield from bater(long_, s, golpe)
        conferir("vivo, o %s arranca %d pedaço(s)" % (golpe, certos), len(pedacos_no_chao()) - havia == certos and vida(s) > 0, (len(pedacos_no_chao()) - havia, vida(s)))
        yield from quadros(1.0)
    yield from quadros(0.8)
    yield from esperar_livre(long_, s)
    s.teleport(unreal.Vector(X, 0, onde(s).z), unreal.Rotator(0, 0, 180))
    combate(s).carregar_estado(1.0, 0, 0)
    havia = nomes(pedacos_no_chao())
    yield from bater(long_, s, "chute")
    novos = [p for p in pedacos_no_chao() if p.get_path_name() not in havia]
    conferir("a morte solta quatro", len(novos) == 4, len(novos))
    foto("pedacos")
    yield from quadros(1.5)
    alturas = [round(onde(p).z) for p in novos if unreal.SystemLibrary.is_valid(p)]
    conferir("e eles param no chão, não dentro nem no ar", len(alturas) == 4 and all(-5 <= z <= 20 for z in alturas), alturas)
    foto("pedacos_no_chao")
    for _ in range(9):
        outro = chamar(X, 0, 180)
        combate(outro).carregar_estado(1.0, 0, 0)
        yield from bater(long_, outro, "chute")
        tirar(outro)
    conferir("no máximo 30 pedaços na tela", 20 <= len(pedacos_no_chao()) <= 30, len(pedacos_no_chao()))
    yield from ate(lambda: not pedacos_no_chao(), 16.0)
    conferir("e somem sozinhos em até 13 s", not pedacos_no_chao(), len(pedacos_no_chao()))
    tirar(s)


def desligado():
    """A opção do menu, no meio da luta: some tudo, os corpos voltam inteiros e nada mais sai."""
    long_, j = e["long"], do_mundo(unreal.GameplayStatics.get_game_instance(mundo_do_jogo()).get_class())[0]
    s = e["donos"][0]
    o = j.get_opcoes()
    o.sangue = False
    j.definir_opcoes(o)
    yield from quadros(0.5)     # as manchas somem em 0,3 s, sem piscar
    resto = (len(partes()) + len(pedacos_no_chao()), len(manchas()), len(manchas("M_Sangue_Poca")), tampas(s), sujo(s))
    conferir("desligar no meio da luta limpa tudo", resto == (0, 0, 0, [], 0.0), resto)
    conferir("e o corpo volta inteiro", not any(corpo(s).is_bone_hidden_by_name(osso) for _, osso, _ in PARTES), "os 5 ossos")
    foto("desligado")
    tirar(*e["donos"][1:])
    combate(s).restaurar()
    s.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 180))
    yield from bater(long_, s, "chute")
    conferir("desligado, nem jato nem mancha, só o golpe", e["saiu"][:2] == (0, 0) and e["saiu"][3] > 0 and not pedacos_no_chao(), (e["saiu"], len(pedacos_no_chao())))
    conferir("desligado, nada se arranca", not sangue(s).arrancar(P.CABECA, unreal.Vector(1, 0, 0)), len(partes()))
    o.sangue = True
    j.definir_opcoes(o)
    yield from esperar_livre(long_, s)      # o chute de antes o jogou longe: de pé, e parado, para o próximo pegar
    yield from quadros(0.6)
    combate(s).restaurar()
    yield from bater(long_, s, "chute")
    conferir("ligado de novo, volta a sangrar", e["saiu"][0] > 0, e["saiu"])
    tirar(s)


def tudo():
    so = unreal.SystemLibrary.get_command_line().partition("-cenas=")[2].split(" ")[0].split(",")      # o parse_param_value para na vírgula
    comando("DisableAllScreenMessages")
    yield from quadros(1.0)
    for cena in (quanto_sai, fogo, fogo_no_vivo, cada_parte, poca, lado_certo, finalizacao, afunda, pedacos, limites, desligado):
        if so == [""] or cena.__name__ in so:
            yield from cena()
    log("RESULTADO: %d falha(s)" % e["falhas"])

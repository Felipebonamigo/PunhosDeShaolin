# PUNHOS DE SHAOLIN — os três poderes de cada monge e a Fúria, jogados sozinhos (PC-14, passo 7), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc18-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc14-no-play.py".
# -cenas diz a parte: poderesDoLong, poderesDoShen (com tudo liberado, no Pátio aberto sem passar pela história, com o diretor na
# fase 0), furia (os dois lados: quando acende, quanto bate, o que para) ou fase1 (pelo menu: só o primeiro poder; e o Golpe Conjunto).
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc18-no-play.py", encoding="utf-8").read())
CARTAO = "pc14"
CONTROLES.update(poderesDoLong=1, poderesDoShen=1, furia=1, fase1=2)
ACOES["Furia"] = unreal.load_asset(ENTRADA + "IA_Furia")


def com_tudo(quem):
    """O Pátio com este monge e todos os poderes: aberto da tela de escolha, sem começar a história."""
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    if monge() != quem:
        yield from tecla("direita")
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Fase1_Patio")
    yield from esperar_mapa("L_Fase1_Patio")
    entrar_em_campo()
    e["ate"] = agora() + 400.0
    # A cena de abertura prende o monge, e os guardas do Pátio viriam no meio dos poderes.
    yield from ate(lambda: not quem_dirige().esta_na_historia(), 45.0)
    for i in vivos():
        i.destroy_actor()
    e["diretor"].set_editor_property("fase", 0)
    # O painel só lê os poderes quando o monge entra em campo, e entrou com a fase 1: sai e entra de novo.
    controle, monge_ = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0), e["long"]
    controle.un_possess()
    yield from quadros(0.2)
    controle.possess(monge_)
    yield from quadros(1.0)
    conferir("em campo, o %s" % quem, quem_e(0) == quem, quem_e(0))
    por(e["long"], X, 0, 0)


def poder(rumo, dura, chi=60, fotos=(), a_cada=lambda t: None):
    """RT com o analógico para a frente (1), para trás (-1) ou solto (0). Anota o que aconteceu durante `dura` segundos."""
    p, fotos = e["long"], list(fotos)
    yield from esperar_livre(p)
    combate(p).carregar_estado(vida(p), chi, 0)
    if rumo:
        apertar("Mover", float(rumo))
        yield
        apertar("Mover", float(rumo))
    apertar("Especial")
    r = dict(golpes=set(), efeitos=set(), tiros=set(), onde=[], comeco=onde(p), giro=None, chi=None)
    inicio = agora()
    while agora() < inicio + dura:
        yield
        t = agora() - inicio
        if est(p) == "ATACANDO" and r["giro"] is None:
            r["giro"], r["chi"] = p.get_actor_rotation().yaw, chi - combate(p).get_chi()
        r["golpes"] |= {n for n, m in montagens(p).items() if tocando(p, m)}
        r["efeitos"] |= efeitos()
        for q in voando():
            r["tiros"].add(q.get_class().get_name())
            r["onde"].append((round(t, 3), onde(q)))
        a_cada(t)
        if fotos and t >= fotos[0]:
            foto("poder_%d_%d" % (rumo, round(fotos.pop(0) * 100)))
    return r


def montagens(p):
    return {str(k): v for k, v in combate(p).get_editor_property("montagens").items()}


def perdas(quais):
    """Conta cada vez que a vida de um deles desce."""
    ultima, vezes = {s: vida(s) for s in quais}, {s: 0 for s in quais}

    def olhar(t):
        for s in quais:
            if vida(s) < ultima[s] - 0.01:
                vezes[s] += 1
            ultima[s] = vida(s)
    return vezes, olhar


def fortes(*lugares):
    """Sombras paradas nestes lugares, com vida de sobra para contar os golpes."""
    quais = [chamar(X + x, float(y)) for x, y in lugares]
    for s in quais:
        combate(s).set_editor_property("vida_maxima", 400.0)
        combate(s).carregar_estado(400.0, 0, 0)
    return quais


def sumir(quais):
    for s in quais:
        s.destroy_actor()


def desenhos():
    canto = painel(0)
    quais = [canto.get_editor_property("poder%d" % n) for n in (1, 2, 3)]
    return [q.get_visibility() == VISTO and q.get_render_opacity() for q in quais]


# ── Os poderes do Long ────────────────────────────────────────────────────────────────────────────────────────
def parado_e_sopro():
    yield from com_tudo("long")
    p = e["long"]
    faltam = [n for n in ("garraFlamejante", "colunaDeBrasa") if n not in montagens(p)]
    conferir("os dois poderes novos têm animação", not faltam, faltam or "os dois")
    combate(p).carregar_estado(vida(p), 100, 0)
    yield from quadros(0.2)
    cheio = desenhos()
    combate(p).carregar_estado(vida(p), 10, 0)
    yield from quadros(0.2)
    conferir("os três desenhos ao lado do chi, apagados sem ele", cheio == [1.0] * 3 and all(0 < v < 0.5 for v in desenhos()), (cheio, desenhos()))
    r = yield from poder(0, 0.8)
    conferir("parado, RT dá o Sopro", "BP_SoproDoDragao_C" in r["tiros"], (sorted(r["golpes"]), sorted(r["tiros"])))
    yield from quadros(1.5)


def garra_atravessa():
    p = e["long"]
    por(p, X, 0, 0)
    quais = fortes((170, 0), (290, 25), (410, -25))
    vezes, olhar = perdas(quais)
    r = yield from poder(1, 1.0, fotos=(0.14, 0.26, 0.44), a_cada=olhar)
    andou = onde(p).x - r["comeco"].x
    conferir("para a frente, a Garra Flamejante, por 35 de chi", "garraFlamejante" in r["golpes"] and r["chi"] == 35, (sorted(r["golpes"]), r["chi"]))
    conferir("ela atravessa os três", 400 < andou < 600 and onde(p).x > max(onde(s).x for s in quais) - 250, round(andou))
    conferir("e acerta cada um algumas vezes", all(v >= 1 for v in vezes.values()) and max(vezes.values()) >= 2, sorted(vezes.values()))
    conferir("com fogo nas mãos", "NS_GarraDeFogo" in r["efeitos"], sorted(r["efeitos"]))
    sumir(quais)


def coluna_lanca():
    p = e["long"]
    yield from esperar_livre(p)
    por(p, X, 0, 0)
    quais, alto = fortes((130, 0)), [0.0]
    yield from quadros(0.4)
    chao_ = onde(quais[0]).z

    def subir(t):
        alto[0] = max(alto[0], onde(quais[0]).z - chao_)
    r = yield from poder(-1, 1.0, fotos=(0.16, 0.26, 0.42), a_cada=subir)
    conferir("para trás, a Coluna de Brasa, por 40 de chi", "colunaDeBrasa" in r["golpes"] and r["chi"] == 40, (sorted(r["golpes"]), r["chi"]))
    conferir("sai para onde ele olhava, não de costas", r["giro"] is not None and torto(r["giro"], 0) < 5, r["giro"])
    conferir("lança alto, para o malabarismo", alto[0] > 180, round(alto[0]))
    conferir("com a coluna de fogo", "NS_ColunaDeBrasa" in r["efeitos"], sorted(r["efeitos"]))
    sumir(quais)


# ── Os poderes do Shen ────────────────────────────────────────────────────────────────────────────────────────
def onda_de_pedra():
    yield from com_tudo("shen")
    p = e["long"]
    r = yield from poder(0, 0.9)
    conferir("parado, RT dá a Tempestade", "especial" in r["golpes"], sorted(r["golpes"]))
    yield from esperar_livre(p)
    por(p, X, 0, 0)
    quais, marcas = fortes((300, 0), (480, 20), (660, -20)), laje()
    vezes, olhar = perdas(quais)
    r = yield from poder(1, 1.6, fotos=(0.36, 0.55, 0.80), a_cada=olhar)
    conferir("para a frente, a Racha-Montanha, por 35 de chi", "rachaMontanha" in r["golpes"] and r["chi"] == 35, (sorted(r["golpes"]), r["chi"]))
    conferir("a onda sai na hora em que o bastão bate", bool(r["onde"]) and abs(r["onde"][0][0] - 0.35) < 0.06, r["onde"][0][0] if r["onde"] else None)
    altura = [round(q.z) for _, q in r["onde"]]
    conferir("corre rente ao chão", bool(altura) and all(45 < z < 75 for z in altura[1:]), (min(altura or [0]), max(altura or [0])))
    conferir("passa pelos três, uma vez em cada um", sorted(vezes.values()) == [1, 1, 1], sorted(vezes.values()))
    conferir("racha o caminho e levanta pedra", laje() - marcas >= 4 and "NS_OndaDePedra" in r["efeitos"], (laje() - marcas, sorted(r["efeitos"])))
    sumir(quais)
    yield from ate(lambda: not voando(), 3.0)


def eco_volta():
    p = e["long"]
    for andando in (0, -1, 1):       # parado; depois recuando e de lado, com o bastão no ar
        yield from esperar_livre(p)
        por(p, X, 0, 0)
        yield from quadros(0.5)     # o analógico da volta anterior solta, e a memória do olhar com ele
        por(p, X, 0, 0)
        quais, visto = fortes((420, 0)), dict(na_mao=[], negou=None)
        vezes, olhar = perdas(quais)

        def seguir(t):
            olhar(t)
            visto["na_mao"].append((t, bastao().is_visible(), combate(p).esta_com_o_bastao_no_ar()))
            if est(p) == "LIVRE" and andando:
                apertar("Mover", *((-1.0, 0.0) if andando < 0 else (0.0, 1.0)))
        r = yield from poder(-1, 2.2, fotos=(0.28, 0.50, 0.90) if not andando else (), a_cada=seguir)
        como = {0: "parado", -1: "recuando", 1: "de lado"}[andando]
        no_ar_ = [t for t, _, voa in visto["na_mao"] if voa]
        conferir("%s: para trás, o Bastão Eco, por 40 de chi" % como, "bastaoEco" in r["golpes"] and r["chi"] == 40, (sorted(r["golpes"]), r["chi"]))
        conferir("%s: acerta na ida e na volta" % como, list(vezes.values()) == [2], list(vezes.values()))
        conferir("%s: o da mão some só enquanto o outro voa" % como, bool(no_ar_) and all(na_mao != voa for _, na_mao, voa in visto["na_mao"][2:]),
                 [(round(t, 2), m, v) for t, m, v in visto["na_mao"][2:] if m == v][:4])
        conferir("%s: volta para a mão" % como, bool(no_ar_) and 0.6 < no_ar_[-1] < 1.9 and not combate(p).esta_com_o_bastao_no_ar(), round(no_ar_[-1], 2) if no_ar_ else None)
        if not andando:
            longe = max((q - r["comeco"]).length() for _, q in r["onde"])
            conferir("vai até uns 7 m", 620 < longe < 860, round(longe))
        sumir(quais)
    combate(p).carregar_estado(vida(p), 100, 0)


# ── A Fúria ───────────────────────────────────────────────────────────────────────────────────────────────────
def pedir_furia(chi):
    p = e["long"]
    yield from esperar_livre(p)
    combate(p).carregar_estado(vida(p), chi, 0)
    for n in range(4):
        apertar("Furia")
        if n == 2:
            apertar("Especial")
        yield


def a_furia():
    yield from com_tudo("long")
    p = e["long"]
    som_ = p.get_editor_property("som")
    r_ = rastro_de(p)
    conferir("a Fúria está montada", bool(r_.get_editor_property("material_da_furia") and r_.get_editor_property("efeito_da_furia") and som_.get_editor_property("coracao")
                                         and len(som_.get_editor_property("furia_acende"))), "aura, brilho e sons")
    s = fortes((100, 0))[0]
    comum = yield from um_soco(p, s)
    yield from pedir_furia(90)
    conferir("sem o chi cheio, LT + RT não acende nem gasta", not combate(p).esta_na_furia() and combate(p).get_chi() == 90 and est(p) == "LIVRE",
             (combate(p).get_chi(), est(p)))
    antes = p.get_editor_property("character_movement").get_editor_property("max_walk_speed")
    yield from pedir_furia(100)
    comecou = agora()
    yield from quadros(0.5)
    conferir("com o chi cheio, acende", combate(p).esta_na_furia(), round(combate(p).get_furia_restante(), 1))
    conferir("com a aura e o corpo aceso", "NS_FuriaDoLong" in efeitos() and r_.get_forca_da_furia() > 0.9, (sorted(efeitos()), round(r_.get_forca_da_furia(), 2)))
    conferir("e a barra dela na tela", painel(0).get_editor_property("furia").get_visibility() == VISTO, round(combate(p).get_fracao_da_furia(), 2))
    foto("furia")
    agora_ = p.get_editor_property("character_movement").get_editor_property("max_walk_speed")
    conferir("anda 1,15 vez mais rápido", abs(agora_ / antes - 1.15) < 0.02, (round(antes), round(agora_)))
    forte = yield from um_soco(p, s)
    conferir("bate 1,5 vez mais forte", comum > 0 and abs(forte / comum - 1.5) <= 0.11, (comum, forte))
    yield from esperar_livre(p, s)
    por(p, onde(s).x - 100, onde(s).y, 0)
    chi, tinha, vistos = combate(p).get_chi(), vida(p), set()
    combate(s).iniciar_golpe("soco1")
    fim = agora() + 0.5
    while agora() < fim:
        yield
        vistos.add(est(p))
    conferir("um soco leve tira vida e não o para", vida(p) < tinha and "ATINGIDO" not in vistos, (tinha - vida(p), sorted(vistos)))
    conferir("o chi não enche nela", combate(p).get_chi() <= chi, (chi, combate(p).get_chi()))
    yield from ate(lambda: not combate(p).esta_na_furia(), 10.0)
    conferir("dura 8 s", abs(agora() - comecou - 8.0) < 0.5, round(agora() - comecou, 1))
    yield from quadros(1.8)       # a última brasa vive até 1,4 s
    conferir("e apaga inteira", r_.get_forca_da_furia() == 0.0 and "NS_FuriaDoLong" not in efeitos() and painel(0).get_editor_property("furia").get_visibility() != VISTO,
             (round(r_.get_forca_da_furia(), 2), sorted(efeitos())))
    # Morrer nela apaga na hora, e ele renasce sem.
    yield from pedir_furia(100)
    yield from quadros(0.4)
    acesa_ = combate(p).esta_na_furia()
    combate(p).carregar_estado(1.0, 100, 0)
    por(p, onde(s).x - 100, onde(s).y, 0)
    yield from quadros(0.1)
    combate(s).iniciar_golpe("chute")
    yield from ate(lambda: est(p) == "MORTO", 2.0)
    conferir("morrendo na Fúria, ela apaga", acesa_ and est(p) == "MORTO" and not combate(p).esta_na_furia(), (acesa_, est(p)))
    s.destroy_actor()
    yield from ate(lambda: corpo(0) and combate(corpo(0)).esta_vivo(), 10.0)
    conferir("e ele renasce fora dela", combate(corpo(0)).esta_vivo() and not combate(corpo(0)).esta_na_furia(), est(corpo(0)))


# ── Na história ───────────────────────────────────────────────────────────────────────────────────────────────
def so_o_primeiro():
    yield from comecar("long")
    p = e["long"]
    for rumo, nome in ((1, "para a frente"), (-1, "para trás")):
        yield from esperar_livre(p)
        por(p, X, 0, 0)
        r = yield from poder(rumo, 0.9)
        conferir("na fase 1, %s também dá o Sopro" % nome, "BP_SoproDoDragao_C" in r["tiros"] and r["golpes"] <= {"especial"}, (sorted(r["golpes"]), sorted(r["tiros"])))
        yield from quadros(1.0)
    conferir("com um desenho só", desenhos()[1:] == [False, False], desenhos())


def golpe_conjunto():
    apertar_de(1, "Entrar")
    yield from ate(lambda: len(corpos()) == 2, 3.0)
    dois = corpos()
    conferir("o segundo entrou", len(dois) == 2, len(dois))
    s = fortes((130, 0))[0]
    por(dois[0], X, 0, 0)
    por(dois[1], X + 260, 0, 180)
    yield from esperar_livre(*dois)
    for p in dois:
        combate(p).encher_chi()
    yield from quadros(0.1)
    antes = vida(s)
    apertar_de(0, "Especial")
    apertar_de(1, "Especial")
    yield from quadros(1.5)
    conferir("RT juntos, de chi cheio, ainda dá o Golpe Conjunto", antes - vida(s) > 30 and not any(combate(p).esta_na_furia() for p in dois), round(antes - vida(s)))


PARTES = {"poderesDoLong": (parado_e_sopro, garra_atravessa, coluna_lanca), "poderesDoShen": (onda_de_pedra, eco_volta), "furia": (a_furia,),
          "fase1": (so_o_primeiro, golpe_conjunto)}

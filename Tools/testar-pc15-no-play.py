# PUNHOS DE SHAOLIN — o Lobo-Raiz, a Alma Presa e o Guarda da Torre, jogados sozinhos (PC-15, passo 6), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc12-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc15-no-play.py".
# -cenas diz a parte: lobo, alma, guarda (cada golpe na hora da tabela, o jeito de cada um, a queda e a morte) ou bando (8 lobos contra
# quatro monges, com o tempo de cada quadro em Saved/Profiling/CSV).
import math
import sys

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc12-no-play.py", encoding="utf-8").read())
CARTAO = "pc15"
CONTROLES.update(aperto=1, lobo=1, som=1, alma=1, guarda=1, bando=4, ronda=1, primeiros=4, primeirosB=4)
DELES = {"LoboRaiz": "loboRaiz", "AlmaPresa": "almaPresa", "GuardaDaTorre": "guardaDaTorre"}
CLA.update({n: unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in DELES})
LINHAS = {l["Name"]: l for l in csv.DictReader(open(PASTA + "Data/Golpes.csv", encoding="utf-8"))}


def efeitos():
    return {n.get_asset().get_name() for n in do_mundo(unreal.NiagaraComponent) if n.is_active() and n.get_asset()}


def corpo(jogador):
    c = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), jogador)
    return c.get_controlled_pawn() if c else None


def lados():
    """O ponto mais baixo e os quatro apoios do lobo."""
    return {o: ponto(e["a"], o) for o in ("hand_l", "hand_r", "ball_l", "ball_r")}


def tocou(nome=""):
    """Quantas vezes tocou cada voz do lobo desde o começo da fase: {versão: vezes}."""
    luta = next(l for l in do_mundo(unreal.PDSSubsistemaLuta))
    return {str(k): v for k, v in luta.get_editor_property("sons_tocados").items() if str(k).startswith("S_Lobo_" + nome)}


def do_som():
    """As vozes novas: cada uma na sua hora, sorteada, e o bando que ronda com um rosnado por vez."""
    a, p = e["a"], e["long"]
    listas = {c: len(a.get_editor_property("som").get_editor_property(c)) for c in ("voz_de_dor", "voz_de_morte", "voz_de_ronda")}
    conferir("tem voz de dor, de morte e de ronda", listas == {"voz_de_dor": 4, "voz_de_morte": 2, "voz_de_ronda": 5}, listas)
    for golpe, longe, sons in (("soco1", 110, ("Rosna", "Morde")), ("investida", 380, ("Salta", "Morde"))):
        antes = {s: sum(tocou(s).values()) for s in sons}
        yield from golpe_dele(golpe, longe, 0.16)
        yield from quadros(0.6)
        mais_ = {s: sum(tocou(s).values()) - antes[s] for s in sons}
        conferir("%s: cada voz uma vez" % golpe, all(v == 1 for v in mais_.values()), mais_)
    yield from frente_a_frente(1100)
    antes = sum(tocou("Pata").values())
    a.set_editor_property("ia_ligada", True)
    yield from quadros(0.9)
    a.set_editor_property("ia_ligada", False)
    patas = sum(tocou("Pata").values()) - antes
    conferir("no galope, as patas soam", 5 <= patas <= 30, patas)
    yield from frente_a_frente(110)
    antes = sum(tocou("Gane").values())
    apertar("Soco")
    yield from quadros(0.8)
    conferir("apanhou, ganiu uma vez", sum(tocou("Gane").values()) - antes == 1, tocou("Gane"))
    # cinco lobos soltos, e o Long que não morre
    for n in range(4):
        chamar(X + 500 + 60 * n, -200.0 + 130 * n, 180.0, "LoboRaiz")
    for i in vivos():
        i.set_editor_property("ia_ligada", True)
    antes, horas, fim, houve = sum(tocou("Ronda").values()), [], agora() + 32.0, 0
    while agora() < fim:
        yield
        if vida(p) < 60:
            combate(p).restaurar()
        quantos = sum(tocou("Ronda").values()) - antes
        if quantos > houve:
            houve = quantos
            horas.append(agora())
    vaos = [round(b - a_, 1) for a_, b in zip(horas, horas[1:])]
    conferir("o bando rosna rondando", len(horas) >= 4, len(horas))
    conferir("um por vez, com 3 s ou mais entre eles", bool(vaos) and min(vaos) >= 2.9, vaos)
    conferir("e sem repetir a mesma versão", len(tocou("Ronda")) >= 3, tocou("Ronda"))
    for i in vivos():
        i.set_editor_property("ia_ligada", False)
        if i != a:
            i.destroy_actor()
    combate(p).restaurar()
    antes = sum(tocou("Morre").values())
    yield from morre(True)
    conferir("morreu com a voz de morte, uma vez", sum(tocou("Morre").values()) - antes == 1, tocou("Morre"))


def nascer(quem):
    def cena():
        yield from ate_a_luta("long")
        e["ate"] = agora() + 400.0
        yield from quadros(1.0)
        dele = {str(k): v.get_name() for k, v in e["diretor"].get_editor_property("inimigos").items()}
        conferir("o diretor do Pátio o conhece", dele.get(DELES[quem]) == "BP_%s_C" % quem, dele)
        e["quem"], e["a"] = quem, chamar(X + 500, 0.0, 180.0, quem)
        yield from quadros(1.0)
        a = e["a"]
        corpo_ = malha(a).get_editor_property("skeletal_mesh_asset")
        conferir("com o corpo dele", bool(corpo_) and corpo_.get_name() == "SK_" + quem, corpo_ and corpo_.get_name())
        mudos = [c for c in ("impacto_de_pancada", "impacto_de_corte", "pano", "osso") if not len(a.get_editor_property("som").get_editor_property(c))]
        conferir("apanha e se mexe com som", not mudos, mudos)
        pes = [round(ponto(a, "ball_" + l).z) for l in "lr"]
        conferir("de pé no chão", all(-4 < z < 16 for z in pes), pes)
        foto("parado")
        yield from quadros(0.3)
    return cena


def frente_a_frente(longe):
    a, p = e["a"], e["long"]
    a.set_editor_property("ia_ligada", False)
    combate(p).restaurar()
    combate(a).restaurar()
    yield from esperar_livre(p, a)
    p.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 0))
    a.teleport(unreal.Vector(X + longe, 0, ALTURA + 8), unreal.Rotator(0, 0, 180))
    yield from quadros(0.3)
    # o corpo comprido do lobo sai de lado quando encosta no do monge: cada um se vira para onde o outro ficou
    vai = onde(a) - onde(p)
    giro = math.degrees(math.atan2(vai.y, vai.x))
    p.set_actor_rotation(unreal.Rotator(0, 0, giro), True)
    a.set_actor_rotation(unreal.Rotator(0, 0, giro + 180), True)


def golpe_dele(golpe, longe, foto_em, minimo=-6.0):
    """O golpe toca o gesto dele, acerta na hora da tabela, tira o que ela diz e não enterra ninguém."""
    a, p, linha = e["a"], e["long"], LINHAS["%s.%s" % (DELES[e["quem"]], golpe)]
    yield from frente_a_frente(longe)
    gesto, antes, r = combate(a).get_editor_property("montagens")[golpe], vida(p), dict(quando=None, tocou=False, fundo=99.0, visto=set(), saiu=None, estados=set())
    if not combate(a).iniciar_golpe(golpe):
        raise RuntimeError("%s não começou %s: %s" % (e["quem"], golpe, est(a)))
    comeco_, fotografei = agora(), False
    while agora() < comeco_ + float(linha["Total"]) + (1.4 if linha["Projetil"] else 0.12):
        yield
        t = agora() - comeco_
        r["tocou"] |= malha(a).get_anim_instance().montage_is_playing(gesto)
        r["visto"] |= efeitos()
        r["estados"].add(est(p))
        r["fundo"] = min([r["fundo"]] + [ponto(a, o).z for o in ("ball_l", "ball_r", "hand_l", "hand_r")])
        if r["quando"] is None and vida(p) < antes:
            r["quando"], r["tirou"] = round(t, 2), round(antes - vida(p), 1)
        if linha["Projetil"] and r["saiu"] is None and [q for q in do_mundo(unreal.PDSProjetil) if unreal.SystemLibrary.is_valid(q)]:
            r["saiu"] = round(t, 2)
        if not fotografei and t >= foto_em:
            fotografei = True
            foto(golpe)
    de, ate_ = float(linha["Inicio"]), float(linha["Inicio"]) + float(linha["Ativo"])
    certo = r["quando"] is not None and (r["quando"] > de if linha["Projetil"] else de - 0.03 <= r["quando"] <= ate_ + 0.10)
    conferir("%s: o gesto toca e ele acerta na hora" % golpe, r["tocou"] and certo, (r["tocou"], r["quando"], de))
    conferir("tira %s" % linha["Dano"], abs(r.get("tirou", 0) - float(linha["Dano"])) <= 1.0, r.get("tirou"))
    if linha["Derruba"] == "True":
        conferir("e derruba", bool(r["estados"] & {"LANCADO", "CAIDO"}), sorted(r["estados"]))
    conferir("sem pé nem mão enterrados", r["fundo"] > minimo, round(r["fundo"], 1))
    return r


def cai_e_levanta():
    a, p = e["a"], e["long"]
    yield from frente_a_frente(120)
    saiu, longe = combate(p).iniciar_golpe("chute"), round(distancia(a, p))
    visto, fotografou, fundo, fim = [], set(), 99.0, agora() + 6.0
    while agora() < fim and not (visto and visto[-1] == "LIVRE" and "LEVANTANDO" in visto):
        yield
        s = est(a)
        if s == "CAIDO":
            fundo = min(fundo, ponto(a, "pelvis").z, ponto(a, "head").z)
        if not visto or visto[-1] != s:
            visto.append(s)
        if s in ("LANCADO", "CAIDO", "LEVANTANDO") and s not in fotografou:
            fotografou.add(s)
            yield from quadros(0.12)
            foto(s.lower())
    conferir("o chute o derruba, e ele levanta", [s for s in visto if s in CAIDOS] == list(CAIDOS) and visto[-1] == "LIVRE", (visto, "chute saiu: %s, a %s cm" % (saiu, longe)))
    conferir("caído, deita no chão sem afundar", -4 < fundo < 45, round(fundo))


def agarrado():
    a, p = e["a"], e["long"]
    yield from frente_a_frente(100)
    apertar("Agarrar")
    yield from ate(lambda: est(a) == "AGARRADO", 0.8)
    pego = est(a) == "AGARRADO"
    yield from quadros(0.35)
    foto("agarrado")
    conferir("o Long o agarra", pego, est(a))
    yield from quadros(2.5)
    yield from esperar_livre(a, p)


def morre(sangra):
    """O último golpe: de carne, espirra sangue; de fumaça, solta fumaça e não perde parte."""
    a, p = e["a"], e["long"]
    yield from frente_a_frente(95)
    combate(a).set_editor_property("pode_ficar_tonto", False)
    combate(a).carregar_estado(2.0, 0, 0)
    antes, visto, fim = len(partes()), set(), agora() + 3.0
    combate(p).iniciar_golpe("soco1")
    while agora() < fim and (unreal.SystemLibrary.is_valid(a) and est(a) != "MORTO" or agora() < fim - 1.6):
        yield
        visto |= efeitos()
    morto = not unreal.SystemLibrary.is_valid(a) or est(a) == "MORTO"
    conferir("morre", morto, morto)
    foto("morto")
    if sangra:
        conferir("e sangra", "NS_Sangue_Jato" in visto, sorted(visto))
    else:
        conferir("e solta fumaça azul, não sangue, sem perder parte", "NS_AlmaFerida" in visto and "NS_Sangue_Jato" not in visto and len(partes()) == antes, (sorted(visto), len(partes()) - antes))
    yield from quadros(0.4)


# ── O Lobo-Raiz ───────────────────────────────────────────────────────────────────────────────────────────
def do_tamanho_certo():
    """Cada junta no lugar que tem no corpo, vista de quem a segura. A Unreal acerta o lugar de quase todas pelo do Manny: gravado errado na animação, o
    lobo sai esticado no jogo e certo no Blender (visto em 28/12/2026: o pescoço com o dobro)."""
    sys.path.insert(0, unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools")
    sys.dont_write_bytecode = True
    import lobo
    a = e["a"]
    yield from frente_a_frente(300)
    yield from quadros(0.5)
    ficha = lobo.ler("Traje/SK_LoboRaiz.json")["esqueleto"]
    escala, tortos, malha_ = malha(a).get_world_scale().x, {}, malha(a)
    for osso, pai in lobo.PAIS.items():
        if pai not in (None, "root"):
            if malha_.get_bone_index(osso) < 0:
                tortos[osso] = "não existe"
                continue
            v = malha_.get_socket_quaternion(pai).unrotate_vector(ponto(a, osso) - ponto(a, pai))
            no_jogo, certo = (v.x / escala, v.y / escala, v.z / escala), lobo.gira(lobo.volta(ficha[pai]["r"]), lobo.soma(lobo.JUNTAS[osso], lobo.JUNTAS[pai], -1.0))
            if math.dist(no_jogo, certo) > 1.5:
                tortos[osso] = (tuple(round(x, 1) for x in no_jogo), tuple(round(x, 1) for x in certo))
    conferir("nenhum osso esticado nem encolhido", not tortos, tortos)


def a_boca(a):
    """O giro da mandíbula, contado da cabeça."""
    return malha(a).get_socket_quaternion("head").inversed() * malha(a).get_socket_quaternion("mandibula")


def do_lobo_morde():
    """Ele morde de boca aberta, e o que abriu fecha."""
    a = e["a"]
    yield from frente_a_frente(110)
    osso = malha(a).get_bone_index("mandibula")
    conferir("a mandíbula é um osso", osso >= 0, osso)
    if osso < 0:
        return
    antes, abriu, fim = a_boca(a), 0.0, agora() + 0.9
    combate(a).iniciar_golpe("soco1")
    while agora() < fim:
        yield
        boca = math.degrees(a_boca(a).angular_distance(antes))
        abriu = max(abriu, boca)
    conferir("abre a boca para morder", 25 < abriu < 70, round(abriu))
    conferir("depois fecha", boca < 12, round(boca))


def do_lobo_anda():
    """Corre atrás do Long: as quatro patas mexem, nenhuma afunda, e o lombo fica na altura do lobo."""
    a, p = e["a"], e["long"]
    yield from frente_a_frente(1100)
    a.set_editor_property("ia_ligada", True)
    vem, patas, baixo, lombo, rapido, fotografei, vento = distancia(a, p), {o: [] for o in lados()}, 99.0, [], 0.0, False, 0.0
    fim = agora() + 1.3
    while agora() < fim and distancia(a, p) > 260:
        yield
        rapido = max(rapido, a.get_velocity().length())
        vento = max(vento, a.get_editor_property("vento"))
        if a.get_velocity().length() > 500 and est(a) == "LIVRE":
            for o, v in lados().items():
                patas[o].append(v.z)
                baixo = min(baixo, v.z)
            lombo.append(ponto(a, "spine_03").z)
            if not fotografei and len(lombo) > 8:
                fotografei = True
                foto("galope")
    a.set_editor_property("ia_ligada", False)
    mexe = {o: round(max(v) - min(v)) for o, v in patas.items() if v}
    conferir("vem correndo a mais de 6 m/s", rapido > 600 and distancia(a, p) < vem - 400, (round(rapido), round(vem - distancia(a, p))))
    conferir("com o vento da corrida no pelo", vento > 0.6, round(vento, 2))
    conferir("com as quatro patas no galope", len(mexe) == 4 and all(z > 7 for z in mexe.values()), mexe)
    conferir("e nenhuma enterrada", baixo > -5, round(baixo, 1))
    conferir("de quatro: o lombo entre 38 e 105 cm", lombo and 38 < min(lombo) and max(lombo) < 105, lombo and (round(min(lombo)), round(max(lombo))))


def do_lobo():
    yield from do_tamanho_certo()
    yield from golpe_dele("soco1", 110, 0.16)
    yield from do_lobo_morde()
    yield from golpe_dele("investida", 380, 0.30)
    yield from do_lobo_anda()
    # solto, de meia distância, ele salta
    yield from frente_a_frente(420)
    a, p, saltou = e["a"], e["long"], False
    a.set_editor_property("ia_ligada", True)
    fim = agora() + 12.0
    while agora() < fim and not saltou:
        yield
        saltou = malha(a).get_anim_instance().montage_is_playing(combate(a).get_editor_property("montagens")["investida"])
        if vida(p) < 40:
            combate(p).restaurar()
        if distancia(a, p) < 200 and est(a) == "LIVRE" and est(p) == "LIVRE":
            a.teleport(unreal.Vector(onde(p).x + 420, 0, ALTURA + 8), unreal.Rotator(0, 0, 180))
    conferir("solto, de meia distância, ele salta", saltou, saltou)
    yield from cai_e_levanta()
    yield from agarrado()
    yield from morre(True)


def do_lobo_sem_cabeca():
    """Uma finalização nele: as partes que saem são as do lobo."""
    s = yield from em_posicao("LoboRaiz", chi=60)
    antes = {q.get_path_name() for q in partes()}
    id_ = next(i for i, linha in TABELA.items() if linha["Lutador"] == "long" and linha["Cortes"])
    yield from finalizar(id_, s)
    yield from quadros(3.0)
    novas = sorted(q.get_class().get_name() for q in partes() if q.get_path_name() not in antes)
    conferir("finalizado, perde partes de lobo", bool(novas) and all("LoboRaiz" in n for n in novas), novas)
    foto("partes")
    yield from quadros(0.4)


# ── A Alma Presa ──────────────────────────────────────────────────────────────────────────────────────────
def da_alma():
    a, p = e["a"], e["long"]
    usa = {m.get_name() for m in malha(a).get_materials() if m}
    conferir("é de fumaça, com os olhos acesos e a fumaça subindo", {"M_CorpoDeAlma", "M_Alma_Olhos"} <= usa and "NS_CorpoDeAlma" in efeitos(), (sorted(usa), sorted(efeitos())))
    yield from golpe_dele("soco1", 105, 0.22)
    r = yield from golpe_dele("lamento", 700, 0.75)
    conferir("a voz sai aos 0,5 s e voa com os aros", r["saiu"] is not None and abs(r["saiu"] - 0.5) < 0.06 and {"NS_Lamento", "NS_LamentoAcerta"} <= r["visto"], (r["saiu"], sorted(r["visto"])))
    # a cada dois golpes que leva, some e volta atrás de quem bateu
    golpes, sumiu, visto = 0, None, set()
    yield from frente_a_frente(95)
    while golpes < 4 and sumiu is None:
        a.set_editor_property("ia_ligada", False)
        yield from esperar_livre(p, a)
        p.teleport(unreal.Vector(onde(a).x - 95, onde(a).y, ALTURA), unreal.Rotator(0, 0, 0))
        yield
        antes, era, fim = vida(a), onde(a), agora() + 0.9
        a.set_editor_property("ia_ligada", True)
        combate(p).iniciar_golpe("soco1")
        contou = False
        while agora() < fim and sumiu is None:
            yield
            visto |= efeitos()
            if vida(a) < antes and not contou:
                contou, golpes = True, golpes + 1
            pulo, era = (onde(a) - era).length(), onde(a)
            if pulo > 90:
                sumiu = (golpes, round(pulo))
    for _ in range(6):
        visto |= efeitos()
        yield
    foto("sumiu")
    conferir("depois de dois golpes, some e volta em outro lugar, na fumaça azul", sumiu is not None and sumiu[0] == 2 and "NS_AlmaSome" in visto, (sumiu, sorted(visto)))
    lado = onde(a).x - onde(p).x
    conferir("nas costas de quem ela persegue", lado * p.get_actor_forward_vector().x < 0 or distancia(a, p) < 260, (round(lado), round(distancia(a, p))))
    yield from cai_e_levanta()
    yield from agarrado()
    yield from morre(False)


# ── O Guarda da Torre ─────────────────────────────────────────────────────────────────────────────────────
def lanca():
    return next(c for c in e["a"].get_components_by_class(unreal.PDSPecaPresa) if c.get_name() == "Lanca")


def do_guarda():
    a, p = e["a"], e["long"]
    ponta_ = lanca().get_world_transform().transform_location(unreal.Vector(0, 0, 0))
    conferir("com a lança na mão direita", (ponta_ - ponto(a, "hand_r")).length() < 22, round((ponta_ - ponto(a, "hand_r")).length(), 1))
    yield from golpe_dele("soco1", 235, 0.24)
    conferir("a lança alcança: ele acertou a mais de 2 m", distancia(a, p) > 130, round(distancia(a, p)))
    yield from golpe_dele("soco2", 200, 0.32)
    yield from golpe_dele("investida", 430, 0.36)      # avança 180 e a lança alcança 300
    # a varrida pega dos dois lados
    yield from frente_a_frente(200)
    a.teleport(onde(a), unreal.Rotator(0, 0, 0))
    yield from quadros(0.2)
    antes = vida(p)
    combate(a).iniciar_golpe("soco2")
    yield from quadros(0.6)
    conferir("a varrida pega também quem está atrás", vida(p) < antes, round(antes - vida(p), 1))
    # solto, emenda a varrida na estocada que entrou, e segura muito golpe com a lança
    yield from frente_a_frente(230)
    a.set_editor_property("ia_ligada", True)
    gestos, emendou, fim, ultimo = combate(a).get_editor_property("montagens"), False, agora() + 25.0, None
    while agora() < fim and not emendou:
        yield
        if vida(p) < 45:
            combate(p).restaurar()
        toca_ = malha(a).get_anim_instance()
        if toca_.montage_is_playing(gestos["soco1"]):
            ultimo = agora()
        emendou = ultimo is not None and agora() - ultimo < 0.35 and toca_.montage_is_playing(gestos["soco2"])
    conferir("solto, emenda a varrida na estocada", emendou, emendou)
    defendeu, socos, fim, fotografei = 0, 0, agora() + 25.0, False
    while agora() < fim and socos < 14:
        yield from esperar_livre(p)
        combate(p).restaurar()
        combate(a).restaurar()
        p.teleport(unreal.Vector(onde(a).x - 105 * (1 if onde(a).x > onde(p).x else -1), onde(a).y, ALTURA), unreal.Rotator(0, 0, 0 if onde(a).x > onde(p).x else 180))
        yield
        combate(p).iniciar_golpe("soco1")
        socos, segurou = socos + 1, False
        for _ in range(26):
            yield
            segurou |= est(a) == "DEFENDENDO"
            if segurou and not fotografei:
                fotografei = True
                foto("defesa")
        defendeu += segurou
    conferir("defende muito (0,5 por quadro da reação dá 87%)", socos >= 8 and defendeu / max(1, socos) >= 0.55, (defendeu, socos))
    yield from cai_e_levanta()
    yield from agarrado()
    yield from morre(True)


# ── O bando ───────────────────────────────────────────────────────────────────────────────────────────────
def bando():
    """A conta do cartão: 60 quadros por segundo com 8 lobos e 4 monges."""
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    for j in (1, 2, 3):
        apertar_de(j, "Entrar")
        yield from quadros(0.5)
    monges = [m for m in map(corpo, range(4)) if m]
    conferir("quatro monges", len(monges) == 4, len(monges))
    for i in vivos():       # os guardas do Pátio já estão ali
        i.destroy_actor()
    levar(X)
    for n, m in enumerate(monges):
        m.teleport(unreal.Vector(X - 60 + 40 * n, -165 + 110 * n, ALTURA), unreal.Rotator(0, 0, 0))
    for n in range(8):
        chamar(X + (380 + 70 * (n // 2)) * (1 if n % 2 else -1), -300.0 + 85 * n, 180.0 if n % 2 else 0.0, "LoboRaiz")
    conferir("oito lobos", len(vivos()) == 8, len(vivos()))
    for linha in ("r.VSync 0", "t.MaxFPS 0", "r.GPUCsvStatsEnabled 1"):
        comando(linha)
    yield from quadros(2.0)
    for i in vivos():
        i.set_editor_property("ia_ligada", True)
    yield from quadros(1.2)
    foto("bando")
    yield from quadros(0.3)
    comando("CsvProfile Start")
    fim, feridos = agora() + 12.0, set()
    while agora() < fim:
        for j, m in enumerate(monges):
            if vida(m) < 95:
                feridos.add(j)
            if vida(m) < 40:
                combate(m).restaurar()
            if int(agora() * 60) % 24 == 6 * j:
                apertar_de(j, "Soco")
        yield
    comando("CsvProfile Stop")
    yield from quadros(2.0)
    conferir("o bando chega em todo mundo", len(feridos) >= 3, sorted(feridos))
    foto("bando_no_fim")
    yield from quadros(0.3)


def primeiros_golpes():
    """Uma leva nova atrás da outra na frente dos quatro monges: os dois Longs com o Sopro, os dois Shens no soco. O primeiro golpe em cada osso cria
    a mola da reação no meio do quadro, e a animação física da engine lia ali a pose emprestada ao cálculo em paralelo: o jogo caía de vez em
    quando, visto no lamento da Alma acertando o Long (28/12/2026)."""
    yield from ate_a_luta("long")
    for j in (1, 2, 3):
        apertar_de(j, "Entrar")
        yield from quadros(0.5)
    monges = [m for m in map(corpo, range(4)) if m]
    for i in vivos():
        i.destroy_actor()
    levar(X)
    comando("TaskGraph.TaskPriorities.ParallelBlendPhysicsTask bnn")       # a mistura demora mais, e o defeito aparece mais
    comando("Log LogPunhos Verbose")       # conta as vezes em que a pose faltou (UPDSAnimacaoFisica)
    for j in (0, 2):
        combate(monges[j]).set_editor_property("chi_infinito", True)
    fim, levas, tocados = agora() + 45.0, 0, 0
    while agora() < fim:
        leva = []
        for n, m in enumerate(monges):
            m.teleport(unreal.Vector(X - 60, -270 + 180 * n, ALTURA), unreal.Rotator(0, 0, 0))
            leva.append(chamar(X + (45 if n % 2 else 190), -270.0 + 180 * n, 180.0, ("AlmaPresa", "LoboRaiz", "Sombra")[(levas + n) % 3]))
            combate(m).restaurar()
        chegou = [vida(i) for i in leva]
        yield from quadros(0.15)
        for j in range(4):
            apertar_de(j, "Soco" if j % 2 else "Especial")
        yield from quadros(0.55)
        tocados += sum(1 for i, antes in zip(leva, chegou) if not unreal.SystemLibrary.is_valid(i) or vida(i) < antes)
        for i in leva:
            if unreal.SystemLibrary.is_valid(i):
                i.destroy_actor()
        levas += 1
    conferir("cem primeiros golpes, e o jogo de pé", tocados >= 100, (levas, tocados))


def aperto():
    """Quatro lobos em cima do Long parado (dois já não o derrubam: quem morde recua): ele não fica preso, e quem levanta respira."""
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    levar(X)
    p = e["long"]
    p.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 0))
    for x, y in ((-150, 0), (150, 0), (-330, 90), (330, -90)):
        chamar(X + x, y, 0.0 if x < 0 else 180.0, "LoboRaiz").set_editor_property("ia_ligada", True)
    golpes = 0
    fim, antes, seguidos, pior, caiu, levantou, respiros, era = agora() + 15.0, vida(p), 0, 0, 0, None, [], est(p)
    ultimo = -9.0
    # quinze segundos, e mais até quarenta e cinco se a sorte dos lobos ainda não o derrubou
    while agora() < fim or not respiros and agora() < fim + 45.0:
        yield
        s = est(p)
        if vida(p) < antes:
            seguidos = seguidos + 1 if agora() - ultimo < 0.6 else 1
            pior, ultimo, golpes = max(pior, seguidos), agora(), golpes + 1
            if levantou is not None:
                respiros.append(round(agora() - levantou, 2))
                levantou = None
        if s == "LANCADO" and era != s:
            caiu, seguidos = caiu + 1, 0
        if era == "LEVANTANDO" and s == "LIVRE":
            levantou = agora()
        if vida(p) < 40:
            combate(p).restaurar()
        antes, era = vida(p), s
    conferir("no aperto, no máximo quatro golpes seguidos", caiu > 0 and pior <= 4, (pior, "caiu %d vezes" % caiu, "%d golpes em %.0f s" % (golpes, agora() - fim + 15.0)))
    conferir("e quem levanta respira mais de meio segundo", bool(respiros) and min(respiros) >= 0.55, respiros)


def perto_dos_tracos(a, b):
    """A menor distância no chão entre o corpo de dois lobos (o traço do meio, sem a grossura), de 5 em 5 cm."""
    def traco(i):
        c, f = i.get_actor_location(), i.get_actor_forward_vector()
        return [(c.x + f.x * k, c.y + f.y * k) for k in range(-10, 76, 5)]
    return min(math.hypot(p[0] - q[0], p[1] - q[1]) for p in traco(a) for q in traco(b))


def ronda():
    """Quatro lobos soltos em volta do Long: um não entra no corpo do outro, e quem anda vai de frente, com a pata presa no chão."""
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    for i in vivos():
        i.destroy_actor()
    levar(X)
    p = e["long"]
    p.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 0))
    bando_ = [chamar(X + x, y, 180.0 if x > 0 else 0.0, "LoboRaiz") for x, y in ((330, -60), (380, 60), (-330, 60), (-420, -80))]
    yield from quadros(1.0)
    for i in bando_:
        i.set_editor_property("ia_ligada", True)
    juntos = pares = de_lado = andando = 0
    escorrega, antes, fotos, colados, firme = [], {}, 0, [], {}
    fim = agora() + 14.0
    while agora() < fim:
        yield
        if vida(p) < 50:
            combate(p).restaurar()
        livres = [i for i in bando_ if est(i) == "LIVRE"]
        if agora() > fim - 11.0:
            colados.append(sum(i.get_horizontal_distance_to(p) < 230.0 for i in bando_))
        for n, i in enumerate(livres):
            for outro in livres[n + 1:]:
                pares += 1
                juntos += perto_dos_tracos(i, outro) < 34.0      # dois raios de 26, com um terço de folga para o pelo
        agora_ = {}
        for i in livres:
            v, f = i.get_velocity(), i.get_actor_forward_vector()
            rapidez = math.hypot(v.x, v.y)
            if rapidez > 200:
                andando += 1
                de_lado += (v.x * f.x + v.y * f.y) / rapidez < 0.7
                for o in ("hand_l", "hand_r", "ball_l", "ball_r"):
                    q = ponto(i, o)
                    agora_[(i, o)] = (q.x, q.y, q.z, rapidez, agora())
        for chave, q in agora_.items():
            a = antes.get(chave)
            baixo = 17.0 if chave[1].startswith("hand") else 8.0
            # Só no passo firme: na arrancada o parado ainda se mistura ao andar.
            firme[chave] = firme.get(chave, 0) + 1 if a and abs(q[3] - a[3]) < 0.02 * q[3] else 0
            if firme[chave] > 8 and q[2] < baixo and a[2] < baixo and q[4] > a[4]:
                escorrega.append(math.hypot(q[0] - a[0], q[1] - a[1]) / (q[4] - a[4]) / q[3])
        antes = agora_
        if fotos < 4 and agora() > fim - 12.0 + 3.0 * fotos:
            fotos += 1
            foto("ronda%d" % fotos)
    escorrega.sort()
    meio = escorrega[len(escorrega) // 2] if escorrega else 9.0
    conferir("um lobo quase nunca entra no corpo do outro", pares > 200 and juntos < 0.05 * pares, (juntos, pares))
    media = sum(colados) / max(1, len(colados))
    conferir("quem espera a vez não cola no monge", 0.3 < media < 2.4, round(media, 2))
    conferir("quem anda vai de frente", andando > 100 and de_lado < 0.12 * andando, (de_lado, andando))
    conferir("a pata que pisa quase não patina", len(escorrega) > 100 and meio < 0.35, (len(escorrega), round(meio, 2)))


PARTES = {"som": (nascer("LoboRaiz"), do_som), "ronda": (ronda,), "aperto": (aperto,), "lobo": (nascer("LoboRaiz"), do_lobo, do_lobo_sem_cabeca), "alma": (nascer("AlmaPresa"), da_alma), "guarda": (nascer("GuardaDaTorre"), do_guarda), "bando": (bando,), "primeiros": (primeiros_golpes,), "primeirosB": (primeiros_golpes,)}

# PUNHOS DE SHAOLIN — as 13 armadilhas jogadas sozinhas (PC-16, passo 5), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc12-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc16-no-play.py".
# -cenas diz a parte: quemCai (jogar o clã em cada uma, os pontos e o texto na tela), noMonge (o que elas fazem com quem anda),
# relogio (raio, troncos e ritual), naFase (as do Pátio) ou cheio (a conta de quadros com oito inimigos e quatro monges).
# Os lugares são os do Tools/planta_das_armadilhas.py, na galeria L_Armadilhas.
import csv
import sys

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc12-no-play.py", encoding="utf-8").read())
sys.path.insert(0, PASTA + "Tools/")
import planta_das_armadilhas as planta      # noqa: E402
CARTAO = "pc16"
CONTROLES.update(quemCai=1, noMonge=1, relogio=1, naFase=1, cheio=4)
CLA["MestreSombra"] = unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_MestreSombra.BP_MestreSombra_C")
NUMEROS = {l["Name"]: l for l in csv.DictReader(open(PASTA + "Data/Armadilhas.csv", encoding="utf-8"))}
X = planta.INICIO + 2850.0      # entre o sino e as estacas: lugar vazio, onde nasce quem é chamado


def na_galeria():
    """A galeria com o Long, aberta da tela de escolha, sem começar a história."""
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    if monge() != "long":
        yield from tecla("direita")
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Armadilhas")
    yield from esperar_mapa("L_Armadilhas")
    e["long"], e["sombras"], e["ate"] = corpo(0), [], agora() + 400.0
    yield from quadros(1.0)
    todas = {str(a.get_editor_property("id_da_armadilha")): a for a in do_mundo(unreal.PDSArmadilhaDoCenario)}
    conferir("as 13 estão na galeria", set(todas) == set(NUMEROS), sorted(set(NUMEROS) ^ set(todas)))
    e["armadilhas"] = todas
    olhar_de()


def olhar_de(inclinacao=-15.0, longe=1000.0):
    """Sem diretor na galeria, a câmera é o braço do lutador, que olha de cima (28 graus) e corta o sino e o vitral."""
    braco = e["long"].get_editor_property("braco_da_camera")
    braco.set_relative_rotation(unreal.Rotator(0, inclinacao, -90), False, True)
    braco.set_editor_property("target_arm_length", longe)


def efeitos(nome):
    return [c for c in do_mundo(unreal.NiagaraComponent) if c.is_active() and c.get_asset() and c.get_asset().get_name() == nome]


def por_em_pe(p, x, y, giro=0.0):
    p.teleport(unreal.Vector(x, y, ALTURA), unreal.Rotator(0, 0, giro))


def limpar():
    for i in vivos():
        i.destroy_actor()
    combate(e["long"]).restaurar()


def jogar_em(id_, longe=330.0, giro=0.0, quem="Sombra", segundos=1.6, y=0.0, sempre=lambda s: None, pronto=lambda: ()):
    """O Long agarra alguém e o joga na armadilha, de `longe` cm do meio dela. Devolve o que se viu."""
    p, alvo = e["long"], planta.ONDE[id_]
    rumo = unreal.Vector(1, 0, 0) if giro == 0.0 else unreal.Vector(0, -1, 0)
    dele = (alvo[0] - rumo.x * longe, alvo[1] - rumo.y * longe + y)
    yield from esperar_livre(p)
    s = chamar(X + 100, 0.0, 180.0, quem)
    por_em_pe(p, *dele, giro)
    s.teleport(unreal.Vector(dele[0] + rumo.x * 95, dele[1] + rumo.y * 95, ALTURA), unreal.Rotator(0, 0, giro + 180))
    combate(p).carregar_estado(100.0, 0, 0)
    yield from quadros(0.3)
    r = dict(antes=vida(s), estados=[], textos=set(), efeitos=set(), partiu=onde(s), caminho=[], s=s)
    yield from pronto()
    apertar("Agarrar")
    yield from quadros(0.3)
    r["agarrou"] = est(s) == "AGARRADO"
    apertar("Soco")
    fim, fotografou, t = agora() + segundos, False, tela(unreal.PDSTelaDaLuta)
    while agora() < fim:
        yield
        for c in do_mundo(unreal.NiagaraComponent):
            if c.get_asset():
                r["efeitos"].add(c.get_asset().get_name())
        if unreal.SystemLibrary.is_valid(s):
            r["caminho"].append(ponto(s, "pelvis"))      # a cápsula fica onde morreu; quem cai é o corpo
            if not r["estados"] or r["estados"][-1] != est(s):
                r["estados"].append(est(s))
            r["vida"] = vida(s)
        sempre(s)
        escrito = t.get_editor_property("estilo1") if t else None
        if escrito and escrito.is_visible():
            r["textos"].add(str(escrito.get_text()))
            if not fotografou:
                fotografou = True
                foto(id_)
    r["pontos"] = combate(p).get_pontos()
    return r


def milhar(n):
    return "{:,}".format(n).replace(",", ".")


def pontuou(id_, r):
    n = int(NUMEROS[id_]["PontosDeEstilo"])
    conferir("%s: quem jogou ganha pelo menos os %d pontos" % (id_, n), r["agarrou"] and r["pontos"] >= n, (r["agarrou"], r["pontos"]))
    conferir("%s: e o texto de estilo sobe na tela" % id_, any("ESTILO" in t and t.startswith("+") for t in r["textos"]), sorted(r["textos"]))


# ── Jogar o clã ───────────────────────────────────────────────────────────────────────────────────────────
def as_que_matam():
    for id_, efeito in (("estacas", "NS_Arm_Lascas"), ("espetos", "NS_Arm_Ferro")):
        r = yield from jogar_em(id_)
        conferir("%s: matam a Sombra na hora" % id_, r["vida"] <= 0, (r["antes"], r["vida"], r["estados"]))
        conferir("%s: lascas e sangue" % id_, {efeito, "NS_Sangue_Jato"} <= r["efeitos"], sorted(r["efeitos"]))
        pontuou(id_, r)
        limpar()


def as_que_ferem():
    for id_, efeito in (("braseiro", "NS_Arm_Espalha"), ("correntes", "NS_Arm_Ferro")):
        r = yield from jogar_em(id_, quem="Garra")
        conferir("%s: tira pelo menos o da tabela e não mata" % id_, 0 < r["vida"] <= r["antes"] - int(NUMEROS[id_]["DanoNoVoo"]), (r["antes"], r["vida"], r["estados"]))
        conferir("%s: o efeito aparece" % id_, efeito in r["efeitos"], sorted(r["efeitos"]))
        if id_ == "correntes":
            meio = planta.ONDE[id_][0]
            conferir("correntes: fica enroscada nelas", abs(r["caminho"][-1].x - meio) < 160 and r["caminho"][-1].z > 60, (round(r["caminho"][-1].x - meio), round(r["caminho"][-1].z)))
        pontuou(id_, r)
        limpar()


def o_sino():
    p, (x, y, _) = e["long"], planta.ONDE["sino"]
    perto = [chamar(x - 300, -150.0), chamar(x + 300, -150.0)]
    longe = chamar(x + 760, 200.0)
    chefe = chamar(x - 330, -100.0, 0.0, "MestreSombra")
    yield from quadros(0.5)
    visto = {"perto": [set(), set()], "longe": set(), "chefe": set()}

    def olhar(_):
        for c, v in zip(perto, visto["perto"]):
            v.add(est(c))
        visto["longe"].add(est(longe))
        visto["chefe"].add(est(chefe))
    r = yield from jogar_em("sino", 330.0, -90.0, "Garra", sempre=olhar)
    conferir("sino: deixa tontos os que estão em volta", all("TONTO" in v for v in visto["perto"]), [sorted(v) for v in visto["perto"]])
    conferir("sino: quem está a 7 m não sente", "TONTO" not in visto["longe"], sorted(visto["longe"]))
    conferir("sino: o chefe cambaleia", visto["chefe"] - {"LIVRE"}, sorted(visto["chefe"]))
    conferir("sino: a onda aparece", "NS_Arm_OndaDoSino" in r["efeitos"], sorted(r["efeitos"]))
    pontuou("sino", r)
    limpar()


def o_vitral():
    a = e["armadilhas"]["vitral"]
    r = yield from jogar_em("vitral", 340.0, -90.0, "Garra")
    conferir("vitral: quebra, com os cacos", not a.get_editor_property("malha").is_visible() and "NS_Arm_Cacos" in r["efeitos"], sorted(r["efeitos"]))
    conferir("vitral: tira pelo menos 25", r["vida"] <= r["antes"] - 25, (r["antes"], r["vida"]))
    pontuou("vitral", r)
    limpar()
    yield from quadros(1.5)
    r = yield from jogar_em("vitral", 340.0, -90.0, "Garra")
    conferir("vitral: quebrado, não faz mais nada", not r["textos"] and "NS_Arm_Cacos" not in r["efeitos"], (sorted(r["textos"]), r["antes"], r["vida"]))
    limpar()


def os_vaos():
    for id_, longe, giro in (("abismo", 1000.0, 0.0), ("beirada", 700.0, -90.0)):
        r = yield from jogar_em(id_, longe, giro, segundos=2.6)
        fundo = min(c.z for c in r["caminho"])
        conferir("%s: quem é jogado morre e segue caindo no vão" % id_, r["vida"] <= 0 and fundo < -300, (r["antes"], r["vida"], round(fundo), r["estados"]))
        pontuou(id_, r)
        limpar()


def a_escadaria():
    x = planta.ONDE["escadaria"][0]
    p = e["long"]
    s = chamar(X + 100, 0.0, 180.0, "Garra")
    p.teleport(unreal.Vector(x - 480, 0, ALTURA + planta.ALTO), unreal.Rotator(0, 0, 0))
    s.teleport(unreal.Vector(x - 385, 0, ALTURA + planta.ALTO), unreal.Rotator(0, 0, 180))
    combate(p).carregar_estado(100.0, 0, 0)
    yield from quadros(0.3)
    antes, passos, ultimo = vida(s), 0, vida(s)
    apertar("Agarrar")
    yield from quadros(0.3)
    apertar("Soco")
    fim = agora() + 3.0
    while agora() < fim:
        yield
        if vida(s) < ultimo:
            passos, ultimo = passos + 1, vida(s)
    conferir("escadaria: rola até o pé, com um golpe por degrau", passos >= 2 and onde(s).z < ALTURA + 30 and onde(s).x > x + 100,
             (passos, antes, vida(s), round(onde(s).x - x), round(onde(s).z)))
    log("medida: a queda na escadaria tirou %.0f em %d batidas" % (antes - vida(s), passos))
    foto("escadaria")
    yield from quadros(0.3)
    limpar()


def o_mestre_nas_estacas():
    """Ele não se agarra: vai pelo chute."""
    p, x = e["long"], planta.ONDE["estacas"][0]
    m = chamar(X + 100, 0.0, 180.0, "MestreSombra")
    m.teleport(unreal.Vector(x - 300, 0, 110), unreal.Rotator(0, 0, 180))
    por_em_pe(p, x - 430, 0)
    yield from quadros(0.4)
    antes, efeitos_ = vida(m), set()
    combate(p).iniciar_golpe("chute")
    fim = agora() + 1.8
    while agora() < fim:
        yield
        efeitos_ |= {c.get_asset().get_name() for c in do_mundo(unreal.NiagaraComponent) if c.get_asset()}
    conferir("estacas: o Mestre só leva o dano", "NS_Arm_Lascas" in efeitos_ and 30 <= antes - vida(m) < 120 and est(m) != "MORTO", (antes, vida(m), est(m)))
    limpar()


def sem_sangue_nas_estacas():
    j = jogo()
    o = j.get_opcoes()
    o.sangue = False
    j.definir_opcoes(o)
    yield from quadros(3.0)     # o sangue das cenas de antes acaba
    r = yield from jogar_em("estacas")
    conferir("com o sangue desligado, só as lascas", "NS_Arm_Lascas" in r["efeitos"] and not any("Sangue" in n for n in r["efeitos"]), sorted(r["efeitos"]))
    o.sangue = True
    j.definir_opcoes(o)
    limpar()


# ── No monge ──────────────────────────────────────────────────────────────────────────────────────────────
def andando():
    p = e["long"]
    for id_, certo in (("estacas", 0), ("braseiro", 8), ("espetos", 12)):
        limpar()
        x, y, _ = planta.ONDE[id_]
        por_em_pe(p, x, y)
        fim = agora() + 1.5
        while agora() < fim:        # parado no meio dela: a primeira vez na hora e outra um segundo depois
            yield
        conferir("%s: em 1,5 s dentro, o monge perde %d" % (id_, certo), round(100 - vida(p)) == certo, round(100 - vida(p), 1))
        por_em_pe(p, X, 0)
        yield from quadros(0.6)


def as_raizes():
    p, (x, y, _) = e["long"], planta.ONDE["raizes"]
    limpar()
    a = e["armadilhas"]["raizes"]
    pecas = lambda: len(a.get_components_by_class(unreal.StaticMeshComponent))
    havia = pecas()
    por_em_pe(p, x - 100, y)
    comeco, solto, saiu = agora(), None, 0
    while agora() < comeco + 3.0 and solto is None:
        apertar("Mover", 1.0)
        yield
        saiu = max(saiu, pecas() - havia)
        if agora() - comeco > 0.2 and p.get_velocity().length() > 100:
            solto = agora() - comeco
        if saiu and not e.get("fotografou_raiz") and agora() - comeco > 0.4:
            e["fotografou_raiz"] = True
            foto("raizes")
    conferir("raízes: prendem por perto de 1,2 s", solto and 1.0 <= solto <= 1.6, solto and round(solto, 2))
    conferir("raízes: uma se fecha no pé dele", saiu == 1, saiu)
    por_em_pe(p, x - 100, y)
    fim, andou = agora() + 0.7, 0.0
    while agora() < fim:
        apertar("Mover", 1.0)
        yield
        andou = max(andou, p.get_velocity().length())
    conferir("raízes: não prendem de novo antes de 4 s", andou > 300, round(andou))
    conferir("raízes: a do pé já voltou para a terra", pecas() == havia, pecas() - havia)
    por_em_pe(p, X, 0)


def o_monge_nos_vaos():
    p = e["long"]
    for id_ in ("abismo", "beirada"):
        limpar()
        x, y, z = planta.ONDE[id_]
        por_em_pe(p, x, y)
        fundo, fim = 999, agora() + 2.0
        while agora() < fim:
            yield
            fundo = min(fundo, onde(p).z)
        v = planta.VOLTA[id_]
        conferir("%s: o monge cai e volta pela beirada, vivo" % id_, fundo < 60 and vida(p) > 0 and abs(onde(p).x - x) < 120 and abs(onde(p).y - (y + v[1])) < 120 and onde(p).z > 80,
                 (round(fundo), vida(p), round(onde(p).x - x), round(onde(p).y - y), round(onde(p).z)))


# ── As que andam no relógio ───────────────────────────────────────────────────────────────────────────────
def no_relogio():
    p = e["long"]
    for id_, marca, golpe, aviso in (("raio", "NS_Arm_Marca", "NS_Arm_RaioCai", 1.2), ("ritual", "NS_Arm_Chamado", "NS_Arm_Queima", 2.0), ("troncos", "NS_Arm_Treme", None, 1.5)):
        limpar()
        x, y, _ = planta.ONDE[id_]
        por_em_pe(p, x, 0)
        a = e["armadilhas"][id_]
        ciclo, dano = float(NUMEROS[id_]["Ciclo"]), float(NUMEROS[id_]["DanoDoRaio"])
        yield from ate(lambda: not efeitos(marca), 4.0)
        combate(p).restaurar()
        fim, acendeu, caiu, quedas, ultima = agora() + ciclo + 3.5, None, None, [], vida(p)
        while agora() < fim:
            yield
            if acendeu is None and efeitos(marca):
                acendeu = agora()
                yield from quadros(aviso * 0.7)
                foto(id_ + "_aviso")
            veio = efeitos(golpe) if golpe else a.get_editor_property("tronco").is_visible()
            if acendeu and caiu is None and veio:
                caiu = agora()
                foto(id_)
            if vida(p) < ultima - 0.5:
                quedas.append(round(ultima - vida(p)))
                if caiu and len(quedas) == 1:
                    fim = min(fim, agora() + 2.5)
            ultima = vida(p)
        conferir("%s: o aviso acende %.1f s antes" % (id_, aviso), acendeu and caiu and abs(caiu - acendeu - aviso) < 0.15, acendeu and caiu and round(caiu - acendeu, 2))
        conferir("%s: pega o monge uma vez só, com %.0f" % (id_, dano), quedas == [round(dano)], quedas)
        yield from esperar_livre(p)


# ── Na fase 1 ─────────────────────────────────────────────────────────────────────────────────────────────
def abrir_caminho(x):
    """Leva o Long a x: a arena de cada onda só solta quem a vence, então o clã de cada uma cai para fora do mundo."""
    d = do_mundo(unreal.PDSDiretorDaFase)[0]
    fundo = do_mundo(unreal.WorldSettings)[0].get_editor_property("kill_z") - 500.0
    log("o fundo do mundo: %.0f" % fundo)
    for luta, onde_e in enumerate((1300, 2900, 3900, 4700)):
        if x > onde_e + 1100:
            levar(onde_e + 10)
            yield from quadros(0.5)
            fim = agora() + 25.0
            while d.get_onda() <= luta and agora() < fim:
                for i in vivos():
                    i.teleport(unreal.Vector(onde(i).x, 0, fundo), unreal.Rotator(0, 0, 0))
                yield from quadros(0.2)
            conferir("no Pátio: a luta %d acaba" % (luta + 1), d.get_onda() > luta and not d.esta_trancada(), (d.get_onda(), len(vivos())))
    levar(x)
    yield from quadros(1.0)


def no_patio():
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)
    postas = sorted(str(a.get_editor_property("id_da_armadilha")) for a in do_mundo(unreal.PDSArmadilhaDoCenario))
    conferir("no Pátio: dois braseiros, o sino, as duas estacas e a escadaria", postas == ["braseiro", "braseiro", "escadaria", "estacas", "estacas", "sino"], postas)
    global X
    X = 700.0
    p = e["long"]
    for id_, (x, y, _), efeito in ((i, l, f) for (i, l, _g), f in zip(planta.FASE_1[:3], ("NS_Arm_Espalha", "NS_Arm_Espalha", "NS_Arm_OndaDoSino"))):
        yield from abrir_caminho(x)
        for i in vivos():
            i.set_editor_property("ia_ligada", False)
            if abs(onde(i).x - x) < 260:
                i.teleport(unreal.Vector(x + 700, 200, ALTURA), unreal.Rotator(0, 0, 180))
        s = chamar(700.0, 0.0, 180.0, "Garra")
        combate(p).restaurar()
        p.teleport(unreal.Vector(x, y + 340, ALTURA), unreal.Rotator(0, 0, -90))
        s.teleport(unreal.Vector(x, y + 245, ALTURA), unreal.Rotator(0, 0, 90))
        yield from quadros(0.3)
        apertar("Agarrar")
        yield from quadros(0.3)
        apertar("Soco")
        visto, fim = set(), agora() + 1.4
        while agora() < fim:
            yield
            visto |= {c.get_asset().get_name() for c in do_mundo(unreal.NiagaraComponent) if c.get_asset()}
            if efeito in visto and e.get("vi") != (id_, x):
                e["vi"] = (id_, x)
                foto("fase_" + id_)
        conferir("no Pátio, em x %d: %s pega quem é jogado nela" % (x, id_), efeito in visto, sorted(visto))
        s.destroy_actor()
        yield from esperar_livre(p)


# ── Quadros por segundo ───────────────────────────────────────────────────────────────────────────────────
def com_todos():
    yield from na_galeria()
    for j in (1, 2, 3):
        apertar_de(j, "Entrar")
        yield from quadros(0.5)
    monges = corpos()
    conferir("quatro monges", len(monges) == 4, len(monges))
    x = (planta.ONDE["raio"][0] + planta.ONDE["ritual"][0]) / 2.0
    for n in range(8):
        chamar(x + (330 + 60 * (n // 2)) * (1 if n % 2 else -1), -300.0 + 85 * n, 180.0 if n % 2 else 0.0)
    for n, m in enumerate(monges):
        por_em_pe(m, x - 60 + 40 * n, -165 + 110 * n)
    conferir("oito inimigos", len(vivos()) == 8, len(vivos()))
    for linha in ("r.VSync 0", "t.MaxFPS 0", "r.GPUCsvStatsEnabled 1"):
        comando(linha)
    yield from quadros(2.0)
    for i in vivos():
        i.set_editor_property("ia_ligada", True)
    comando("CsvProfile Start")
    fim = agora() + 14.0
    while agora() < fim:
        for j, m in enumerate(monges):
            if vida(m) < 40:
                combate(m).restaurar()
            if int(agora() * 60) % 24 == 6 * j:
                apertar_de(j, "Soco")
        yield
    comando("CsvProfile Stop")
    yield from quadros(2.0)
    foto("cheio")
    yield from quadros(0.3)


PARTES = {"quemCai": (na_galeria, as_que_matam, as_que_ferem, o_sino, o_vitral, os_vaos, a_escadaria, o_mestre_nas_estacas, sem_sangue_nas_estacas),
          "noMonge": (na_galeria, andando, as_raizes, o_monge_nos_vaos), "relogio": (na_galeria, no_relogio), "naFase": (no_patio,), "cheio": (com_todos,)}

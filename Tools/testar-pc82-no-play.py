# PUNHOS DE SHAOLIN — o Arqueiro, a flecha, a caveira e a armadura do Bruto, jogados sozinhos (PC-82, passo 6), com o veredito no
# log ([SOMBRA]). Usa os ajudantes do Tools/testar-pc12-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc82-no-play.py".
# -cenas diz a parte: arqueiro (o tiro, a esquiva, o bloco na frente, a distância, o soco, as quedas), mortesDoLong e mortesDoShen (as
# quatro finalizações de cada um nele), chefe (a caveira do Feiticeiro e a armadura do Bruto) ou muitos (2 Brutos, 2 Arqueiros e
# 4 Sombras ao mesmo tempo, com o tempo de cada quadro em Saved/Profiling/CSV).
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc12-no-play.py", encoding="utf-8").read())
CARTAO = "pc82"
CONTROLES.update(arqueiro=1, mortesDoLong=1, mortesDoShen=1, chefe=1, muitos=1)
CLA.update({n: unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("Arqueiro", "Feiticeiro")})
CUBO = unreal.load_asset("/Engine/BasicShapes/Cube")
LONGE = 800.0       # no meio da faixa em que ele atira (de 600 a 1050)


def por(ator, x, y, giro):
    ator.teleport(unreal.Vector(x, y, ALTURA), unreal.Rotator(0, 0, giro))


def voando():
    return [q for q in do_mundo(unreal.PDSProjetil) if unreal.SystemLibrary.is_valid(q) and q.get_editor_property("malha").is_visible()]


def efeitos():
    return {n.get_asset().get_name() for n in do_mundo(unreal.NiagaraComponent) if n.is_active() and n.get_asset()}


def flecha_na_mao(a):
    return malha(a).get_socket_transform("weapon_r").scale3d.x > 0.5


def comecar(quem="long"):
    yield from ate_a_luta(quem)
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)


def frente_a_frente(quem, longe):
    """O Long em X, inteiro, e alguém do clã a `longe` cm, os dois se olhando."""
    p = e["long"]
    combate(p).restaurar()
    yield from esperar_livre(p)
    p.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 0))
    a = chamar(X + longe, 0.0, 180.0, quem)
    yield from quadros(0.4)
    return a


def lancar(a, golpe, no_caminho=lambda q, t: None, fotos=()):
    """Um disparo, do começo do gesto até o projétil sumir. `no_caminho(projetil, segundos)` corre a cada quadro do voo."""
    p, fotos = e["long"], list(fotos)
    r = dict(saiu=None, de=None, classe=None, some=None, altura=None, na_mao=[], efeitos=set(), vida=vida(p), quando=None)
    havia, dela = {q.get_path_name() for q in voando()}, None
    if not combate(a).iniciar_golpe(golpe):
        raise RuntimeError("%s não começou %s: %s" % (a.get_name(), golpe, est(a)))
    comeco_ = agora()
    while agora() < comeco_ + 4.0:
        yield
        t = agora() - comeco_
        if a.get_class().get_name() == "BP_Arqueiro_C" and t < 0.94:
            r["na_mao"].append((round(t, 2), flecha_na_mao(a)))
        novas = [q for q in voando() if q.get_path_name() not in havia]
        r["efeitos"] |= efeitos()
        if novas:
            dela = novas[0]
            if r["saiu"] is None:
                r.update(saiu=round(t, 2), classe=dela.get_class().get_name(), de=round((onde(dela) - ponto(a, "hand_l")).length()), altura=round(onde(dela).z))
            r["some"] = onde(dela)
            no_caminho(dela, t)
        elif dela and r["quando"] is None:
            r["quando"] = t
        if fotos and t >= fotos[0]:
            fotos.pop(0)
            foto(golpe)
        if r["quando"] and t > r["quando"] + 0.25:
            break
    r["tirou"] = round(r["vida"] - vida(p), 1)
    return r


# ── O Arqueiro ───────────────────────────────────────────────────────────────────────────────────
def conhecido():
    yield from comecar()
    dele = {str(k): v.get_name() for k, v in e["diretor"].get_editor_property("inimigos").items()}
    conferir("o diretor do Pátio conhece o Arqueiro", dele.get("arqueiro") == "BP_Arqueiro_C", dele)
    a = yield from frente_a_frente("Arqueiro", LONGE)
    corpo_ = malha(a).get_editor_property("skeletal_mesh_asset")
    conferir("com o corpo e o arco dele", bool(corpo_) and corpo_.get_name() == "SK_Arqueiro", corpo_ and corpo_.get_name())
    mudos = [c for c in ("impacto_de_pancada", "impacto_de_corte", "pano", "osso") if not len(a.get_editor_property("som").get_editor_property(c))]
    conferir("apanha e se mexe com som", not mudos, mudos)
    yield from quadros(1.0)
    pes = [round(min(ponto(a, "ball_" + l).z, ponto(a, "foot_" + l).z)) for l in "lr"]
    conferir("parado, de pé no chão, com a flecha na mão", all(-3 < z < 16 for z in pes) and flecha_na_mao(a), (pes, flecha_na_mao(a)))
    foto("parado")
    e["a"] = a


def o_tiro():
    a = e["a"]
    r = yield from lancar(a, "flecha", fotos=(0.40, 0.62, 1.10))
    conferir("a flecha é a dele", r["classe"] == "BP_Flecha_C", r["classe"])
    conferir("sai na hora da tabela, da mão do arco", r["saiu"] and abs(r["saiu"] - 0.45) <= 0.05 and r["de"] < 60, (r["saiu"], "a %s cm da mão" % r["de"]))
    conferir("voa na altura do peito", r["altura"] and 105 < r["altura"] < 165, r["altura"])
    conferir("acerta o Long parado e tira 8", 7 <= r["tirou"] <= 9, r["tirou"])
    conferir("deixa um fio no ar e lascas onde bate", {"NS_RastroDaFlecha", "NS_FlechaAcerta"} <= r["efeitos"], sorted(r["efeitos"]))
    soltou = [t for t, tem in r["na_mao"] if not tem]
    voltou = [t for t, tem in r["na_mao"] if tem and soltou and t > soltou[0]]
    conferir("a da mão some quando ele solta e volta da aljava", bool(soltou and voltou) and abs(soltou[0] - 0.46) <= 0.05 and 0.55 < voltou[0] < 0.75,
             (soltou[:1], voltou[:1]))
    yield from esperar_livre(a, e["long"])


def a_esquiva():
    """O passo leva o Long de encontro à flecha: intocável, ela passa por ele e segue."""
    a, p, pulou = e["a"], e["long"], []
    por(p, X, 0, 0)

    def passo(q, t):
        if not pulou and onde(q).x - onde(p).x < 300:
            pulou.append(combate(p).esquivar(unreal.Vector(1, 0, 0)))
    r = yield from lancar(a, "flecha", passo)
    passou = round(onde(p).x - r["some"].x) if r["some"] else None
    conferir("quem esquiva não leva a flecha, e ela segue", pulou == [True] and r["tirou"] == 0 and passou and passou > 250, (pulou, r["tirou"], passou))
    yield from esperar_livre(a, p)


def o_bloco():
    """Um portão que se fecha entre os dois segura a flecha. Não existe ator de portão: é um bloco que se mexe."""
    a, p = e["a"], e["long"]
    por(p, X, 0, 0)
    havia = {b.get_path_name() for b in do_mundo(unreal.StaticMeshActor)}
    comando("summon /Script/Engine.StaticMeshActor")
    bloco = [b for b in do_mundo(unreal.StaticMeshActor) if b.get_path_name() not in havia][0]
    peca = bloco.get_editor_property("static_mesh_component")
    peca.set_mobility(unreal.ComponentMobility.MOVABLE)
    peca.set_static_mesh(CUBO)
    peca.set_collision_profile_name("BlockAllDynamic")
    peca.set_editor_property("generate_overlap_events", True)       # o ator de malha solto nasce sem; a flecha só acha peça móvel por aqui
    bloco.set_actor_scale3d(unreal.Vector(0.4, 3.0, 3.0))
    bloco.set_actor_location(unreal.Vector(X + 400, 380, 150), False, True)

    def fechar_(q, t):
        bloco.set_actor_location(unreal.Vector(X + 400, max(0.0, 380 - (t - 0.30) * 2600), 150), False, True)
    fim = agora() + 0.05
    while agora() < fim:
        yield
    r = yield from lancar(a, "flecha", fechar_, fotos=(0.75,))
    onde_ = round(r["some"].x - X) if r["some"] else None
    conferir("o bloco que se fecha segura a flecha", r["tirou"] == 0 and onde_ and 395 < onde_ < 480, (r["tirou"], onde_))
    bloco.destroy_actor()
    yield from esperar_livre(a)


def guarda_a_distancia():
    a, p = e["a"], e["long"]
    por(p, X, 0, 0)
    a.teleport(unreal.Vector(X + 1450, 0, ALTURA), unreal.Rotator(0, 0, 180))
    a.set_editor_property("ia_ligada", True)
    yield from ate(lambda: distancia(a, p) <= 1050, 4.0)
    conferir("de longe, ele chega até poder atirar", distancia(a, p) <= 1055, round(distancia(a, p)))
    tiros, batia, inicio = [], False, agora()
    while agora() < inicio + 15.0:
        yield
        if vida(p) < 40:
            combate(p).restaurar()
        bate = est(a) == "ATACANDO"
        if bate and not batia:
            tiros.append(round(distancia(a, p)))
        batia = bate
    conferir("e atira sem parar, sempre de 6 a 10,5 m", 3 <= len(tiros) <= 15 and all(595 <= d <= 1055 for d in tiros), tiros)
    a.teleport(unreal.Vector(X + 330, 0, ALTURA), unreal.Rotator(0, 0, 180))
    de = agora()
    yield from ate(lambda: distancia(a, p) >= 600, 4.0)
    conferir("de quem chega perto, ele foge", distancia(a, p) >= 595, "%d cm em %.1f s" % (distancia(a, p), agora() - de))
    # Correndo atrás: o Long é mais rápido e o alcança.
    yield from ate(lambda: est(a) == "LIVRE", 3.0)      # no meio do tiro ele não sai do lugar
    menor, x0, fim, fez = 9999.0, onde(a).x, agora() + 6.0, []
    while agora() < fim and menor > 130:
        ate_ele = onde(a) - onde(p)      # o analógico para cima é -Y
        longe = max(1.0, (ate_ele.x ** 2 + ate_ele.y ** 2) ** 0.5)
        apertar("Mover", ate_ele.x / longe, -ate_ele.y / longe)
        menor = min(menor, distancia(a, p))
        if not fez or fez[-1][1:] != (est(a), est(p)):
            fez.append((round(agora() - fim + 6.0, 2), est(a), est(p)))
        yield
    log("na corrida: %s" % fez)
    conferir("mas o Long, correndo, o alcança", menor <= 130, (round(menor), "ele recuou %d cm" % (onde(a).x - x0)))
    foto("alcancado")
    a.set_editor_property("ia_ligada", False)
    yield from esperar_livre(a, p)


def de_perto():
    a, p = e["a"], e["long"]
    combate(p).restaurar()
    por(p, X, 0, 0)
    a.teleport(unreal.Vector(X + 95, 0, ALTURA), unreal.Rotator(0, 0, 180))
    yield from quadros(0.2)
    antes = vida(p)
    combate(a).iniciar_golpe("soco1")
    yield from quadros(0.20)
    foto("soco")
    yield from quadros(0.25)
    conferir("de perto, a pancada com o arco tira 5", 4 <= antes - vida(p) <= 6, round(antes - vida(p), 1))
    yield from esperar_livre(a, p)


def cai_e_levanta():
    a, p = e["a"], e["long"]
    combate(a).restaurar()
    yield from esperar_livre(a, p)
    por(p, X, 0, 0)
    a.teleport(unreal.Vector(X + 130, 0, ALTURA), unreal.Rotator(0, 0, 180))
    yield from quadros(0.2)
    combate(p).iniciar_golpe("chute")
    visto, fotografou, fim = [], set(), agora() + 6.0
    while agora() < fim and not (visto and visto[-1] == "LIVRE" and "LEVANTANDO" in visto):
        yield
        s = est(a)
        if not visto or visto[-1] != s:
            visto.append(s)
        if s in ("LANCADO", "CAIDO", "LEVANTANDO") and s not in fotografou:
            fotografou.add(s)
            yield from quadros(0.12)
            foto(s.lower())
    conferir("o chute o derruba, e ele levanta", [s for s in visto if s in CAIDOS] == list(CAIDOS) and visto[-1] == "LIVRE", visto)
    yield from quadros(0.4)
    conferir("de pé de novo, com a flecha na corda", flecha_na_mao(a), flecha_na_mao(a))
    a.destroy_actor()


# ── As finalizações nele ──────────────────────────────────────────────────────────────────────────
def mortes():
    quem = "long" if e["parte"] == "mortesDoLong" else "shen"
    yield from comecar(quem)
    for id_ in [i for i, linha in TABELA.items() if linha["Lutador"] == quem]:
        s = yield from em_posicao("Arqueiro", chi=60)
        antes = {q.get_path_name() for q in partes()}
        yield from conferir_finalizacao(id_, s, "Arqueiro")
        novas = sorted(q.get_class().get_name() for q in partes() if q.get_path_name() not in antes)
        conferir("%s: as partes são do Arqueiro" % TABELA[id_]["Nome"], len(novas) == len(TABELA[id_]["Cortes"].split()) and all("Arqueiro" in n for n in novas), novas)
        s.destroy_actor()
        yield from quadros(0.3)


# ── A caveira do Feiticeiro e a armadura do Bruto ────────────────────────────────────────────────────
def a_caveira():
    yield from comecar()
    f, p = (yield from frente_a_frente("Feiticeiro", LONGE)), e["long"]
    luzes = []

    def olhar_(q, t):
        luz = q.get_editor_property("luz")
        luzes.append((luz.get_light_color(), luz.get_editor_property("intensity"), luz.get_editor_property("cast_shadows")))

    def queimado():
        return len([d for d in do_mundo(unreal.DecalComponent) if d.get_decal_material() and d.get_decal_material().get_name() == "M_Sopro_Queimado"])
    antes = queimado()
    r = yield from lancar(f, "caveira", olhar_, fotos=(0.55, 0.75, 1.02))
    conferir("a caveira é a dele", r["classe"] == "BP_Caveira_C", r["classe"])
    cor, forca, sombra = luzes[0] if luzes else (unreal.LinearColor(), 0.0, True)
    conferir("a luz é verde, fraca e sem sombra", cor.g > cor.r * 1.5 and cor.g > cor.b * 1.5 and max(l[1] for l in luzes or [(0, 0)]) < 9000 and not sombra,
             (round(cor.r, 2), round(cor.g, 2), round(cor.b, 2), round(forca)))
    conferir("acerta, tira 14 e derruba", 13 <= r["tirou"] <= 15 and est(p) in CAIDOS, (r["tirou"], est(p)))
    conferir("com rastro e estouro", {"NS_RastroDaCaveira", "NS_CaveiraEstoura"} <= r["efeitos"], sorted(r["efeitos"]))
    conferir("e queima o chão embaixo", queimado() == antes + 1, queimado() - antes)
    f.destroy_actor()
    yield from esperar_livre(p)


def a_armadura():
    """Golpe leve não para o Bruto no meio do golpe dele; fora do golpe, para. A pancada derruba."""
    p = e["long"]
    b = yield from frente_a_frente("Bruto", 120)
    combate(b).iniciar_golpe("pancada")
    yield from quadros(0.05)
    antes, estados = vida(b), set()
    combate(p).iniciar_golpe("soco1")
    fim = agora() + 0.40
    while agora() < fim:
        yield
        estados.add(est(b))
    conferir("o soco leve machuca, e o golpe do Bruto não para", vida(b) < antes and estados == {"ATACANDO"}, (round(antes - vida(b), 1), sorted(estados)))
    de_pe = vida(p)
    yield from ate(lambda: est(p) in CAIDOS, 0.6)
    conferir("a pancada dele derruba o Long", est(p) in CAIDOS and vida(p) < de_pe, (est(p), round(de_pe - vida(p), 1)))
    yield from esperar_livre(p, b)
    por(p, X, 0, 0)
    b.teleport(unreal.Vector(X + 120, 0, 125), unreal.Rotator(0, 0, 180))
    yield from quadros(0.2)
    combate(p).iniciar_golpe("soco1")
    yield from ate(lambda: est(b) == "ATINGIDO", 0.3)
    conferir("fora do golpe, o soco leve o para", est(b) == "ATINGIDO", est(b))
    b.destroy_actor()


# ── Oito ao mesmo tempo ───────────────────────────────────────────────────────────────────────────
def muitos():
    """A conta do cartão: 60 quadros por segundo com 2 Brutos, 2 Arqueiros e 4 Sombras. O tempo sai no CSV do perfilador."""
    yield from comecar()
    p = e["long"]
    for i in vivos():       # os guardas do Pátio já estão ali
        i.destroy_actor()
    levar(X)
    for n, (quem, x, y) in enumerate((("Bruto", 300, 150), ("Bruto", -320, -120), ("Arqueiro", 850, 100), ("Arqueiro", 900, -200), ("Sombra", 200, -250),
                                      ("Sombra", -250, 200), ("Sombra", 420, -60), ("Sombra", -450, 40))):
        chamar(X + x, float(y), 180.0 if x > 0 else 0.0, quem)
    conferir("oito em tela", len(vivos()) == 8, len(vivos()))
    for linha in ("r.VSync 0", "t.MaxFPS 0", "r.GPUCsvStatsEnabled 1"):
        comando(linha)
    yield from quadros(2.0)
    for i in vivos():
        i.set_editor_property("ia_ligada", True)
    yield from quadros(1.0)
    foto("oito")
    yield from quadros(0.3)
    comando("CsvProfile Start")
    fim, tiros = agora() + 12.0, set()
    while agora() < fim:
        if vida(p) < 40:
            combate(p).restaurar()
        if int(agora() * 60) % 20 == 0:
            tiros |= {q.get_class().get_name() for q in voando()}
            apertar("Soco")
        yield
    comando("CsvProfile Stop")
    yield from quadros(2.0)
    conferir("os oito lutaram, com flechas no ar", "BP_Flecha_C" in tiros, sorted(tiros))
    foto("oito_no_fim")
    yield from quadros(0.3)


PARTES = {"arqueiro": (conhecido, o_tiro, a_esquiva, o_bloco, guarda_a_distancia, de_perto, cai_e_levanta), "mortesDoLong": (mortes,), "mortesDoShen": (mortes,),
          "chefe": (a_caveira, a_armadura), "muitos": (muitos,)}

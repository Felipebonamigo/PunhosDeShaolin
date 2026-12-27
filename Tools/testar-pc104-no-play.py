# PUNHOS DE SHAOLIN — as finalizações que usam o cenário, jogadas sozinhas (PC-104), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc16-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc104-no-play.py".
# -cenas diz a parte: noLugar (as cinco da tabela, na galeria L_Armadilhas), regrasDoLugar (longe, para trás, a de chi, chefe, sem sangue)
# ou noBambuzal (nas estacas, nas raízes e nos braseiros da fase 2).
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc16-no-play.py", encoding="utf-8").read())
CARTAO = "pc104"
CONTROLES.update(noLugar=1, regrasDoLugar=1, noBambuzal=1)
X = planta.INICIO + 5800.0      # daqui até as raízes ninguém é arremessado em cima de outra armadilha
DO_LUGAR = {l["Lugar"]: l for l in TABELA.values() if l["Lugar"]}
BATE = {"estacas": "NS_Arm_Lascas", "espetos": "NS_Arm_Ferro", "braseiro": "NS_Arm_Espalha"}
do_jogo = lambda: unreal.GameplayStatics.get_time_seconds(mundo_do_jogo())


def tonto_perto(id_, longe=None, chi=0, quem="Sombra"):
    """O Long e um tonto, na frente da armadilha da galeria. `longe`: cm do meio dela até o tonto."""
    p, (ax, ay, _) = e["long"], planta.ONDE[id_]
    pela_frente = ay < -300                      # o sino fica na beira: chega-se pela frente
    longe = longe or (planta.CAIXA[id_][1 if pela_frente else 0] + 190)
    rumo = (0, -1) if pela_frente else (1, 0)
    giro = -90.0 if pela_frente else 0.0
    yield from esperar_livre(p)
    combate(p).restaurar()
    s = chamar(X + 95, 180.0, 180.0, quem)
    yield from quadros(0.3)
    x, y = ax - rumo[0] * longe, ay - rumo[1] * longe
    yield from deixar_tonto(s, x, y, giro + 180)
    p.teleport(unreal.Vector(x - rumo[0] * 95, y - rumo[1] * 95, ALTURA), unreal.Rotator(0, 0, giro))
    combate(p).carregar_estado(100.0, chi, 0)
    yield from quadros(0.15)
    return s


def olhar(s, armadilha, nome, botao="Agarrar"):
    """Pede a finalização e anota o que se vê até o monge voltar a lutar."""
    p, linha = e["long"], DO_LUGAR[str(armadilha.get_editor_property("id_da_armadilha"))]
    ponto_ = unreal.MathLibrary.transform_location(armadilha.get_actor_transform(), armadilha.get_editor_property("ponto_da_finalizacao"))
    r = dict(nomes=set(), efeitos=set(), pulo=0.0, morte=None, chegou=None, pontos=combate(p).get_pontos(), partes=len(partes()), fundo=999.0, chi=combate(p).get_chi())
    escrito, fotos = tela(unreal.PDSTelaDaLuta), [0.3, 0.75, 1.15, 1.4, 2.2]
    apertar(botao)
    yield from ate(lambda: est(p) == "FINALIZANDO", 0.3)
    r["pegou"], comeco, fim, antes = est(p) == "FINALIZANDO", do_jogo(), agora() + 10.0, (onde(p), onde(s))
    while est(p) == "FINALIZANDO" and agora() < fim:
        yield
        t = do_jogo() - comeco
        if r["morte"] is None:
            r["pulo"] = max(r["pulo"], (onde(p) - antes[0]).length(), (onde(s) - antes[1]).length())
            antes = (onde(p), onde(s))
        r["fundo"] = min(r["fundo"], ponto(p, "foot_l").z, ponto(p, "foot_r").z)
        if est(s) == "MORTO" and r["morte"] is None:
            r["morte"], r["chegou"] = round(t, 2), round((onde(s) - ponto_).length())
        if escrito.get_editor_property("finalizacao").get_visibility() != unreal.SlateVisibility.COLLAPSED:
            r["nomes"].add(str(escrito.get_editor_property("nome_da_finalizacao").get_text()))
        r["efeitos"] |= {n.get_asset().get_name() for n in do_mundo(unreal.NiagaraComponent) if n.get_asset()}
        if fotos and t >= fotos[0]:
            fotos.pop(0)
            foto(nome)
    r["ganho"], r["partes"], r["linha"] = combate(p).get_pontos() - r["pontos"], len(partes()) - r["partes"], linha
    r["fim"] = (est(p), round(lenta(), 2))
    yield from quadros(1.0)
    r["corpo"] = ponto(s, "spine_03") if unreal.SystemLibrary.is_valid(s) else None
    r["longe"] = round((unreal.Vector(r["corpo"].x, r["corpo"].y, 0) - unreal.Vector(ponto_.x, ponto_.y, 0)).length()) if r["corpo"] else None
    foto(nome + "_fim")
    yield from quadros(0.4)
    return r


def conferir_no_lugar(s, armadilha, nome):
    id_ = str(armadilha.get_editor_property("id_da_armadilha"))
    r = yield from olhar(s, armadilha, nome)
    linha = r["linha"]
    conferir("%s: sai com o botão de agarrar" % nome, r["pegou"], (est(e["long"]), est(s)))
    if not r["pegou"]:
        return
    conferir("%s: o nome na tela" % nome, r["nomes"] == {linha["Nome"].upper()}, r["nomes"])
    conferir("%s: morre na hora da tabela, em cima do lugar" % nome, r["morte"] is not None and abs(r["morte"] - float(linha["Morte"])) <= 0.06 and r["chegou"] <= 25, (r["morte"], r["chegou"]))
    conferir("%s: ninguém pula de um lugar para outro" % nome, r["pulo"] < 40, round(r["pulo"]))
    conferir("%s: cada parte da tabela" % nome, r["partes"] == len(linha["Cortes"].split()), r["partes"])
    if id_ in BATE:
        conferir("%s: o efeito da armadilha" % nome, BATE[id_] in r["efeitos"], sorted(r["efeitos"]))
    conferir("%s: os pontos" % nome, r["ganho"] >= 500 + int(linha["Pontos"]), r["ganho"])
    prende = armadilha.get_editor_property("segura_o_corpo")
    conferir("%s: o corpo %s" % (nome, "fica preso nela" if prende else "cai ali perto"), r["longe"] is not None and r["longe"] < (90 if prende else 260), (r["longe"], r["corpo"] and round(r["corpo"].z)))
    conferir("%s: o monge não afunda e tudo volta ao normal" % nome, r["fundo"] > -12 and r["fim"] == ("LIVRE", 1.0), (round(r["fundo"]), r["fim"]))


def nas_cinco():
    for id_ in DO_LUGAR:
        s = yield from tonto_perto(id_)
        yield from conferir_no_lugar(s, e["armadilhas"][id_], id_)
        s.destroy_actor()
        yield from quadros(0.3)


def as_regras():
    p, a = e["long"], e["armadilhas"]["estacas"]
    x = planta.ONDE["estacas"][0]
    nome = lambda: str(tela(unreal.PDSTelaDaLuta).get_editor_property("nome_da_finalizacao").get_text())

    s = yield from tonto_perto("estacas", planta.CAIXA["estacas"][0] + 420)
    apertar("Agarrar")
    yield from quadros(0.4)
    conferir("longe das estacas, é a do monge", est(p) == "FINALIZANDO" and nome() == TABELA["coiceDoDragao"]["Nome"].upper(), (est(p), nome()))
    yield from esperar_livre(p)
    s.destroy_actor()

    s = yield from tonto_perto("estacas", chi=60)
    apertar("Especial")
    yield from quadros(0.4)
    conferir("a de chi continua a do monge, mesmo perto", est(p) == "FINALIZANDO" and nome() == TABELA["brasaInterior"]["Nome"].upper(), (est(p), nome()))
    yield from esperar_livre(p)
    s.destroy_actor()

    s = yield from tonto_perto("estacas")
    yield from pedir("tras", s, 0.2)
    yield from quadros(0.4)
    conferir("para trás é a do monge, mesmo perto", est(p) == "FINALIZANDO" and nome() == TABELA["raizArrancada"]["Nome"].upper(), (est(p), nome()))
    yield from esperar_livre(p)
    s.destroy_actor()

    # Sem sangue: acontece do mesmo jeito, sem jato.
    j = jogo()
    o = j.get_opcoes()
    o.sangue = False
    j.definir_opcoes(o)
    s = yield from tonto_perto("estacas")
    yield from quadros(2.0)
    if est(s) != "TONTO":
        s.destroy_actor()
        s = yield from tonto_perto("estacas")
    r = yield from olhar(s, a, "sem_sangue")
    conferir("sem sangue, ele voa do mesmo jeito e não jorra", r["pegou"] and r["morte"] and not any("Sangue" in n for n in r["efeitos"]), sorted(r["efeitos"]))
    o.sangue = True
    j.definir_opcoes(o)
    s.destroy_actor()


def nas_da_fase():
    yield from na_galeria()
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Fase2_Floresta")
    yield from esperar_mapa("L_Fase2_Floresta")
    yield from quadros(1.0)
    p = e["long"] = corpo(0)
    e["ate"] = agora() + 400.0
    d = do_mundo(unreal.PDSDiretorDaFase)[0]
    d.set_actor_tick_enabled(False)              # sem as ondas: só o lugar
    controle(0).set_view_target_with_blend(p)    # e com ele parado quem mostra é o braço do monge
    olhar_de()
    todas = [a for a in do_mundo(unreal.PDSArmadilhaDoCenario) if str(a.get_editor_property("id_da_armadilha")) in DO_LUGAR
             and not a.get_editor_property("apagada")]       # os fogos das tendas só acendem com a Grão-Presa
    conferir("o Bambuzal tem oito lugares de finalização", len(todas) == 8, [str(a.get_editor_property("id_da_armadilha")) for a in todas])
    vistos = set()
    for a in todas:
        id_ = str(a.get_editor_property("id_da_armadilha"))
        if id_ in vistos:
            continue
        vistos.add(id_)
        meio = onde(a)
        yield from esperar_livre(p)
        combate(p).restaurar()
        p.teleport(no_chao(meio.x, meio.y + 420, meio.z), unreal.Rotator(0, 0, 0))
        yield from quadros(0.5)
        s = chamar_aqui(p)
        yield from quadros(0.4)
        yield from deixar_tonto(s, meio.x, meio.y + 300, 90.0)
        s.teleport(no_chao(meio.x, meio.y + 300, meio.z), unreal.Rotator(0, 0, 90))      # a mata sobe e desce: na altura daqui
        p.teleport(no_chao(meio.x, meio.y + 395, meio.z), unreal.Rotator(0, 0, -90))
        yield from quadros(0.15)
        log("medida: %s em x %d; o monge %s, o alvo %s a %d cm, com %s de vida" % (id_, meio.x, est(p), est(s), distancia(p, s), vida(s)))
        yield from conferir_no_lugar_da_fase(s, a, "bambuzal_" + id_)
        if unreal.SystemLibrary.is_valid(s):
            s.destroy_actor()


def no_chao(x, y, perto):
    """De pé ali, seja qual for a altura da mata."""
    bate = unreal.SystemLibrary.line_trace_single(mundo_do_jogo(), unreal.Vector(x, y, perto + 150), unreal.Vector(x, y, perto - 400), unreal.TraceTypeQuery.TRACE_TYPE_QUERY1,
                                                  False, corpos() + vivos(), unreal.DrawDebugTrace.NONE, True)
    alto = bate.to_tuple()[4].z if bate else perto
    log("medida: chão em (%d, %d) a %d, armadilha a %d: %s" % (x, y, alto, perto, bate.to_tuple()[9].get_name() if bate and bate.to_tuple()[9] else None))
    return unreal.Vector(x, y, alto + 95)


def chamar_aqui(p):
    havia = set(vivos())
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")
    novo = [i for i in vivos() if i not in havia][0]
    novo.set_editor_property("ia_ligada", False)
    novo.teleport(onde(p) + unreal.Vector(95, 0, 0), unreal.Rotator(0, 0, 180))
    return novo


def conferir_no_lugar_da_fase(s, a, nome):
    r = yield from olhar(s, a, nome)
    conferir("%s: sai e ele morre em cima do lugar" % nome, r["pegou"] and r["morte"] and r["chegou"] <= 25, (r["pegou"], r["morte"], r["chegou"]))
    conferir("%s: ninguém pula" % nome, r["pulo"] < 40, round(r["pulo"]))
    conferir("%s: volta a lutar" % nome, r["fim"] == ("LIVRE", 1.0), r["fim"])


PARTES = {"noLugar": (na_galeria, nas_cinco), "regrasDoLugar": (na_galeria, as_regras), "noBambuzal": (nas_da_fase,)}

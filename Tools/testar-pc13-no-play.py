# PUNHOS DE SHAOLIN — os chefes das fases e o Golpe Conjunto, jogados sozinhos (PC-13, passo 8), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc12-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc13-no-play.py".
# -cenas diz a parte: graoPresa, gigante ou feiticeiro (cada golpe na hora da tabela, o grito, a fúria e o fim de cada um; no
# Feiticeiro também a sombra, a transformação, a proteção e o Conjunto sozinho) ou conjunto (os dois monges juntos).
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc12-no-play.py", encoding="utf-8").read())
CARTAO = "pc13"
CONTROLES.update(graoPresa=1, gigante=1, feiticeiro=1, conjunto=2)
CLA.update({n: unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("GraoPresa", "Gigante", "Feiticeiro")})
ETAPA = unreal.PDSEtapaDoChefe
LINHAS = {}
for tabela_ in ("Golpes", "GolpesDosChefes"):
    for linha_ in csv.DictReader(open(PASTA + "Data/%s.csv" % tabela_, encoding="utf-8")):
        LINHAS[linha_["Name"]] = linha_
FICHA = {l["Name"]: l for l in csv.DictReader(open(PASTA + "Data/Chefes.csv", encoding="utf-8"))}


def luta():
    return [s for s in unreal.ObjectIterator(unreal.PDSSubsistemaLuta) if s.get_world() == mundo_do_jogo()][0]


def efeitos():
    return {n.get_asset().get_name() for n in do_mundo(unreal.NiagaraComponent) if n.is_active() and n.get_asset()}


def etapa(c):
    return c.get_etapa_do_chefe()


def meia_altura(ator):
    return ator.get_editor_property("capsule_component").get_scaled_capsule_half_height()


def comecar(quem="long"):
    yield from ate_a_luta(quem)
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)


def chamar_chefe(quem, x):
    """Como o `chamar`, com altura para o Gigante não bater no piso ao nascer."""
    havia, p, aqui = set(vivos()), e["long"], onde(e["long"])
    p.teleport(unreal.Vector(X - 350, -200, 260), p.get_actor_rotation())
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (quem, quem))
    p.teleport(aqui, p.get_actor_rotation())
    novos = [i for i in vivos() if i not in havia]
    if len(novos) != 1:
        raise RuntimeError("o %s não nasceu" % quem)
    novos[0].set_editor_property("ia_ligada", False)
    novos[0].teleport(unreal.Vector(x, 0, meia_altura(novos[0]) + 3), unreal.Rotator(0, 0, 180))
    return novos[0]


def frente_a_frente(c, longe):
    p = e["long"]
    combate(p).restaurar()
    yield from esperar_livre(p, c)
    p.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 0))
    c.teleport(unreal.Vector(X + longe, 0, meia_altura(c) + 3), unreal.Rotator(0, 0, 180))
    yield from quadros(0.25)


def bater(c):
    """Um soco do Long, colado no chefe. Devolve quanto tirou e os efeitos que apareceram."""
    p = e["long"]
    yield from frente_a_frente(c, 95 + meia_altura(c) * 0.3)
    antes, visto = vida(c), set()
    combate(p).iniciar_golpe("soco1")
    for _ in range(24):
        yield
        visto |= efeitos()
    yield from esperar_livre(p)
    return round(antes - vida(c), 1), visto


def deixar_com(c, parte):
    combate(c).carregar_estado(max(1.0, combate(c).get_editor_property("vida_maxima") * parte), 0, 0)


# ── Um chefe qualquer ─────────────────────────────────────────────────────────────────────────────────────
def nascer(quem, id_):
    yield from comecar()
    c = e["chefe"] = chamar_chefe(quem, X + 400)
    e["id"], e["quem"] = id_, quem
    yield from quadros(1.0)
    corpo_ = malha(c).get_editor_property("skeletal_mesh_asset")
    conferir("%s: com o corpo dele e as etapas da tabela" % quem, bool(corpo_) and corpo_.get_name() == "SK_" + quem and c.tem_etapas(), corpo_ and corpo_.get_name())
    pes = [round(min(ponto(c, "ball_" + l).z, ponto(c, "foot_" + l).z)) for l in "lr"]
    conferir("de pé no chão", all(-4 < z < 26 for z in pes), pes)
    mudos = [n for n in ("impacto_de_pancada", "impacto_de_corte", "pano", "osso") if not len(c.get_editor_property("som").get_editor_property(n))]
    conferir("apanha e se mexe com som", not mudos, mudos)
    foto("parado")
    yield from quadros(0.3)


def golpe_do_chefe(golpe, aparece=(), foto_em=None):
    """O golpe acerta na hora da tabela, com o gesto dele, sem pé enterrado, e tira o que a tabela diz."""
    c, p, linha = e["chefe"], e["long"], LINHAS["%s.%s" % (e["id"], golpe)]
    projetil = linha["Projetil"]
    longe = 700.0 if projetil else max(130.0, min(float(linha["Alcance"]) * 0.65, 260.0)) + float(linha["Avanco"]) * float(linha["Ativo"]) * 0.5      # avança só na janela do acerto
    yield from frente_a_frente(c, longe)
    gesto = combate(c).get_editor_property("montagens")[golpe]
    antes, quando, tocou, visto, fundo, voou, fotografei = vida(p), None, False, set(), 99.0, None, foto_em is None
    if not combate(c).iniciar_golpe(golpe):
        raise RuntimeError("%s não começou %s: %s" % (e["quem"], golpe, est(c)))
    comeco_, limite = agora(), float(linha["Total"]) + (0.8 if projetil else 0.1)
    while agora() < comeco_ + limite:
        yield
        t = agora() - comeco_
        tocou |= malha(c).get_anim_instance().montage_is_playing(gesto)
        visto |= efeitos()
        fundo = min([fundo] + [ponto(c, o).z for o in ("foot_l", "foot_r", "ball_l", "ball_r", "hand_l", "hand_r")])
        if quando is None and vida(p) < antes:
            quando = round(t, 2)
        for q in do_mundo(unreal.PDSProjetil):
            if voou is None and unreal.SystemLibrary.is_valid(q):
                voou = (round(t, 2), q.get_class().get_name())
        if not fotografei and t >= foto_em:
            fotografei = True
            foto(golpe)
    inicio, ativo = float(linha["Inicio"]), float(linha["Ativo"])
    certo = quando is not None and (inicio < quando if projetil else inicio - 0.03 <= quando <= inicio + ativo + 0.10)
    conferir("%s.%s: o gesto toca e ele acerta na hora" % (e["id"], golpe), tocou and certo, (tocou, quando, inicio))
    conferir("tira %s" % linha["Dano"], abs((antes - vida(p)) - float(linha["Dano"])) <= 1.0, round(antes - vida(p), 1))
    if projetil:
        conferir("o que voa sai aos %s s" % linha["Inicio"], voou is not None and abs(voou[0] - inicio) < 0.06, voou)
    if aparece:
        conferir("e aparece", set(aparece) <= visto, sorted(visto))
    conferir("sem pé nem mão enterrados", fundo > -6.0, round(fundo, 1))


def grito():
    """Na metade da vida: grita, joga longe na hora em que o gesto abre, ninguém o toca, e volta mais rápido."""
    c, p, ficha = e["chefe"], e["long"], FICHA[e["id"]]
    yield from frente_a_frente(c, 210)
    antes = c.get_editor_property("character_movement").get_editor_property("max_walk_speed")
    deixar_com(c, float(ficha["FuriaEm"]) - 0.01)
    yield from ate(lambda: etapa(c) == ETAPA.GRITANDO, 1.0)
    gritou, comeco_, voou, visto, intocavel = etapa(c) == ETAPA.GRITANDO, agora(), None, set(), True
    fotografei = False
    while etapa(c) == ETAPA.GRITANDO and agora() < comeco_ + 4.0:
        yield
        visto |= efeitos()
        intocavel &= combate(c).esta_intocavel()
        if voou is None and p.get_velocity().length() > 300:
            voou = round(agora() - comeco_, 2)
        if voou and not fotografei and agora() - comeco_ > voou + 0.12:
            fotografei = True
            foto("grito")
    dura, abre = agora() - comeco_, c.get_editor_property("estouro_do_grito")
    conferir("com metade da vida, grita pelo tempo da tabela, e ninguém o toca", gritou and intocavel and abs(dura - float(ficha["Grito"])) < 0.12, (gritou, intocavel, round(dura, 2)))
    conferir("e o monge voa na hora em que o gesto abre", voou is not None and abs(voou - abre) < 0.10 and distancia(p, c) > 350, (voou, round(abre, 2), round(distancia(p, c))))
    conferir("com ar e poeira", "NS_Grito" in visto, sorted(visto))
    depois = c.get_editor_property("character_movement").get_editor_property("max_walk_speed")
    conferir("na fúria, mais rápido", etapa(c) == ETAPA.FURIA and abs(depois / antes - float(ficha["RapidezNaFuria"])) < 0.02, (str(etapa(c)), round(depois / antes, 2)))
    yield from esperar_livre(p)


# ── A Grão-Presa ──────────────────────────────────────────────────────────────────────────────────────────
def a_presa():
    yield from nascer("GraoPresa", "graoPresa")
    for golpe, aparece, quando in (("soco1", ("NS_LaminasNoAr",), 0.20), ("soco2", ("NS_LaminasNoAr",), 0.20), ("investida", ("NS_LaminasNoAr",), 0.20), ("pancada", ("NS_MontanhaQueCai",), 0.62)):
        yield from golpe_do_chefe(golpe, aparece, quando)
    yield from grito()
    yield from golpe_do_chefe("salto", ("NS_LaminasNoAr", "NS_MontanhaQueCai"), 0.36)
    yield from golpe_do_chefe("retalho", ("NS_LaminasNoAr",), 0.12)
    tirou, visto = yield from bater(e["chefe"])
    conferir("sangra", tirou > 0 and "NS_Sangue_Jato" in visto, (tirou, sorted(visto)))
    c = e["chefe"]
    combate(c).set_editor_property("pode_ficar_tonto", False)      # aqui só a morte: tonta, ela pede a cena final (PC-23)
    deixar_com(c, 0.001)
    yield from bater(c)
    yield from ate(lambda: est(c) == "MORTO", 3.0)
    conferir("no fim, ela morre", est(c) == "MORTO", est(c))
    foto("morta")
    yield from quadros(0.3)


# ── O Gigante ─────────────────────────────────────────────────────────────────────────────────────────────
def o_gigante():
    yield from nascer("Gigante", "gigante")
    for golpe, aparece, quando in (("soco1", (), 0.42), ("pancada", ("NS_MontanhaQueCai",), 0.68)):
        yield from golpe_do_chefe(golpe, aparece, quando)
    c, p = e["chefe"], e["long"]
    tirou, visto = yield from bater(c)
    conferir("bate-se nele e saem lascas, não sangue", tirou > 0 and "NS_Lascas" in visto and "NS_Sangue_Jato" not in visto, (tirou, sorted(visto)))
    yield from grito()
    yield from golpe_do_chefe("pisada", ("NS_MontanhaQueCai",), 0.76)
    yield from golpe_do_chefe("pedra", ("NS_RastroDaPedra",), 0.72)
    de_pe, partes_antes = ponto(c, "pelvis").z, len(partes())
    deixar_com(c, 0.001)
    yield from bater(c)
    yield from ate(lambda: etapa(c) == ETAPA.RENDIDO and not c.esta_na_cena_final(), 9.0)
    yield from quadros(2.6)
    conferir("no fim, ele se rende", etapa(c) == ETAPA.RENDIDO and est(c) == "MORTO", (str(etapa(c)), est(c)))
    conferir("de joelhos, no lugar, sem perder parte", ponto(c, "pelvis").z < de_pe * 0.72 and len(partes()) == partes_antes, (round(de_pe), round(ponto(c, "pelvis").z), len(partes())))
    foto("rendido")
    yield from quadros(3.0)
    conferir("e continua ajoelhado", unreal.SystemLibrary.is_valid(c) and ponto(c, "pelvis").z < de_pe * 0.72, round(ponto(c, "pelvis").z))
    yield from esperar_livre(p)
    p.teleport(unreal.Vector(onde(c).x - 160, 0, ALTURA), unreal.Rotator(0, 0, 0))
    fim = agora() + 1.6
    while agora() < fim:
        apertar("Mover", 1.0)
        yield
    conferir("e o monge passa por ele", onde(p).x > onde(c).x + 60, round(onde(p).x - onde(c).x))


# ── O Feiticeiro ──────────────────────────────────────────────────────────────────────────────────────────
def materiais(c):
    return {m.get_name() for m in malha(c).get_materials() if m}


def o_feiticeiro():
    yield from nascer("Feiticeiro", "feiticeiro")
    c = e["chefe"]
    conferir("começa feito de sombra, com fumaça", c.esta_vestido_de_sombra() and materiais(c) == {"M_CorpoDeSombra"} and "NS_CorpoDeSombra" in efeitos(),
             (c.esta_vestido_de_sombra(), sorted(materiais(c)), sorted(efeitos())))
    for golpe, aparece, quando in (("soco1", (), 0.16), ("chama", ("NS_ChamaDasAlmas",), 0.52), ("caveira", ("NS_RastroDaCaveira",), 0.50)):
        yield from golpe_do_chefe(golpe, aparece, quando)
    tirou, visto = yield from bater(c)
    conferir("ferido, solta fumaça, não sangue", tirou > 0 and "NS_SombraFerida" in visto and "NS_Sangue_Jato" not in visto, (tirou, sorted(visto)))
    yield from grito()
    yield from golpe_do_chefe("raio", ("NS_RastroDoRaio",), 0.56)


def a_transformacao():
    c, p = e["chefe"], e["long"]
    deixar_com(c, 0.00625)      # 4 de vida: com 1, o piso dele, já se transformaria sem o soco
    yield from frente_a_frente(c, 95 + meia_altura(c) * 0.3)
    combate(p).iniciar_golpe("soco1")
    yield from ate(lambda: etapa(c) == ETAPA.TRANSFORMANDO, 2.0)
    conferir("no fim da primeira vida, ele se transforma em vez de morrer", etapa(c) == ETAPA.TRANSFORMANDO and combate(c).esta_vivo(), (str(etapa(c)), est(c)))
    comeco_, alto, intocavel, visto, fotos, sombra_ate = agora(), 0.0, True, set(), [1.8, 4.6, 5.9, 6.1], None
    while agora() < comeco_ + 8.0 and (etapa(c) == ETAPA.TRANSFORMANDO or fotos):
        yield
        t = agora() - comeco_
        alto = max(alto, ponto(c, "pelvis").z)
        visto |= efeitos()
        if etapa(c) == ETAPA.TRANSFORMANDO:
            intocavel &= combate(c).esta_intocavel()
        if sombra_ate is None and not c.esta_vestido_de_sombra():
            sombra_ate = round(t, 2)
        if fotos and t >= fotos[0]:
            foto("transforma_%d" % (fotos.pop(0) * 10))
    conferir("leva os 6 s, sobe do chão, e ninguém o toca", sombra_ate is not None and abs(sombra_ate - 6.0) < 0.15 and alto > 150 and intocavel, (sombra_ate, round(alto), intocavel))
    conferir("com a fumaça que roda e o estouro", {"NS_Transformacao", "NS_CorpoDeVolta"} <= visto, sorted(visto))
    conferir("volta de carne, com a vida cheia", not c.esta_vestido_de_sombra() and "M_CorpoDeSombra" not in materiais(c) and vida(c) >= combate(c).get_editor_property("vida_maxima") - 1,
             (sorted(materiais(c))[:3], round(vida(c))))
    yield from quadros(2.2)
    conferir("e a fumaça da sombra acaba", "NS_CorpoDeSombra" not in efeitos(), sorted(efeitos()))
    tirou, visto = yield from bater(c)
    conferir("agora sangra", tirou > 0 and "NS_Sangue_Jato" in visto, (tirou, sorted(visto)))


def a_protecao():
    c, p = e["chefe"], e["long"]
    fim = agora() + 12.0
    while etapa(c) != ETAPA.PROTEGIDO and agora() < fim:      # pode gritar no caminho
        if combate(c).esta_vivo() and not combate(c).esta_intocavel():
            deixar_com(c, 0.14)
        yield
    yield from quadros(0.6)
    casca = c.get_esfera_da_protecao()
    conferir("com 15% da vida, ergue a proteção", etapa(c) == ETAPA.PROTEGIDO and casca is not None and combate(c).esta_protegido(), str(etapa(c)))
    aviso = unreal.WidgetLibrary.get_all_widgets_of_class(mundo_do_jogo(), unreal.PDSBarraDoChefe, False)
    conferir("a barra diz PROTEGIDO", bool(aviso) and str(aviso[0].get_editor_property("aviso").get_text()) == "PROTEGIDO" and aviso[0].get_editor_property("aviso").get_render_opacity() > 0.9,
             aviso and str(aviso[0].get_editor_property("aviso").get_text()))
    foto("protegido")
    yield from quadros(0.3)
    tirou, _ = yield from bater(c)
    conferir("golpe nenhum passa", tirou == 0 and etapa(c) == ETAPA.PROTEGIDO, tirou)
    combate(p).carregar_estado(100.0, 0, 0)
    yield from quadros(3.3)
    conferir("o chi do monge volta a encher em até 3 s", combate(p).get_chi() >= 100, combate(p).get_chi())


def sozinho():
    c, p = e["chefe"], e["long"]
    yield from frente_a_frente(c, 420)
    combate(p).encher_chi()
    yield from quadros(0.1)
    apertar("Especial")
    r = yield from ver_o_conjunto(p)
    conferir("sozinho, o outro monge entra ao lado e sai no fim", r["parceiro"] and "BP_Cena_Shen" in r["parceiro"] and not luta().get_parceiro_de_cena(), r["parceiro"])
    yield from ate(lambda: est(c) == "MORTO" and not c.esta_na_cena_final(), 9.0)
    conferir("e a proteção quebra: ele cai de vez", est(c) == "MORTO" and etapa(c) == ETAPA.VENCIDO and c.get_esfera_da_protecao() is None, (est(c), str(etapa(c))))
    foto("vencido")
    yield from quadros(0.3)


def ver_o_conjunto(p):
    """Acompanha o Golpe Conjunto do pedido até 0,5 s depois do estouro, e confere a coluna."""
    comeco_, r, fotos = agora(), dict(coluna=None, sumiu=None, parceiro=None, visto=set(), alto=0.0, toca=False), [0.55, 0.95, 1.24, 1.45]
    gesto = combate(p).get_editor_property("montagem_do_conjunto")
    while agora() < comeco_ + 2.0:
        yield
        t = agora() - comeco_
        coluna_, outro = luta().get_coluna_do_conjunto(), luta().get_parceiro_de_cena()
        r["visto"] |= efeitos()
        r["toca"] |= malha(p).get_anim_instance().montage_is_playing(gesto)
        if coluna_:
            r["coluna"] = r["coluna"] or round(t, 2)
            caixa, meia = coluna_.get_actor_bounds(False)
            r["alto"] = max(r["alto"], caixa.z + meia.z)
        elif r["coluna"] and r["sumiu"] is None:
            r["sumiu"] = round(t, 2)
        if outro:
            r["parceiro"] = outro.get_class().get_name()
        if fotos and t >= fotos[0]:
            foto("conjunto_%d" % (fotos.pop(0) * 100))
    conferir("o Conjunto: o gesto toca, a coluna rompe aos 0,4 s e estoura a 1,2 s",
             r["toca"] and r["coluna"] is not None and abs(r["coluna"] - 0.40) < 0.10 and r["sumiu"] is not None and abs(r["sumiu"] - 1.20) < 0.10, (r["toca"], r["coluna"], r["sumiu"]))
    conferir("com 3,3 m de pedra, fogo e estouro", 300 < r["alto"] < 380 and {"NS_ConjuntoErgue", "NS_ConjuntoEstoura"} <= r["visto"], (round(r["alto"]), sorted(r["visto"])))
    yield from quadros(0.6)
    return r


# ── Os dois monges ────────────────────────────────────────────────────────────────────────────────────────
def os_dois():
    yield from comecar()
    p = e["long"]
    apertar_de(1, "Entrar")
    yield from quadros(0.5)
    outro = corpo(1)
    if not outro:
        raise RuntimeError("o segundo jogador não entrou")
    quem = [chamar(X + 380 + 120 * n, y, 180.0) for n, y in enumerate((-120.0, 60.0, 0.0))]
    p.teleport(unreal.Vector(X, -70, ALTURA), unreal.Rotator(0, 0, 0))
    outro.teleport(unreal.Vector(X, 70, ALTURA), unreal.Rotator(0, 0, 0))
    yield from quadros(1.0)
    combate(p).encher_chi()
    combate(outro).encher_chi()
    antes = [vida(s) for s in quem]
    apertar("Especial")
    yield from quadros(0.15)
    apertar_de(1, "Especial")
    yield
    r = yield from ver_o_conjunto(outro)
    conferir("com os dois, ninguém entra em cena", r["parceiro"] is None, r["parceiro"])
    conferir("e todos os inimigos apanham", all(est(s) == "MORTO" or vida(s) < a for s, a in zip(quem, antes)), [est(s) for s in quem])
    conferir("os dois gastam o chi", max(combate(p).get_chi(), combate(outro).get_chi()) < 60, (combate(p).get_chi(), combate(outro).get_chi()))


PARTES = {"graoPresa": (a_presa,), "gigante": (o_gigante,), "feiticeiro": (o_feiticeiro, a_transformacao, a_protecao, sozinho), "conjunto": (os_dois,)}

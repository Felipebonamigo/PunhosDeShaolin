# PUNHOS DE SHAOLIN — as oito finalizações jogadas sozinhas (PC-12, passo 5), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc10-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc12-no-play.py".
# -cenas diz a parte: long ou shen (as quatro de cada um: a escolhida, a hora e o lado de cada parte, a que distância o golpe
# passou, a câmera, o nome, os efeitos), limites (sem chi, beira, Garra, Bruto, sangue desligado, dois jogadores, sair no meio)
# ou arena (o tonto jogado contra a parede da arena continua ao alcance).
# Os comandos entram pela ação do jogo (o direcional 0,15 s antes do botão, como na mão de quem joga).
import csv

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc10-no-play.py", encoding="utf-8").read())
CARTAO = "pc12"
CONTROLES.update(long=1, shen=1, limites=2, arena=1)
CLA = {n: unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("Sombra", "Garra", "Bruto")}
X = 700.0       # antes da primeira onda, no chão do pátio (z = 0)
TABELA = {linha["Id"]: linha for linha in csv.DictReader(open(PASTA + "Data/Finalizacoes.csv", encoding="utf-8"))}
OSSOS = {"cabeca": "head", "bracoDireito": "upperarm_r", "bracoEsquerdo": "upperarm_l", "pernaDireita": "thigh_r", "pernaEsquerda": "thigh_l"}
ATE = {"head": "neck_01", "upperarm_r": "lowerarm_r", "upperarm_l": "lowerarm_l", "thigh_r": "calf_r", "thigh_l": "calf_l"}
MEMBROS = ("hand_l", "hand_r", "foot_l", "foot_r", "ball_l", "ball_r")
NO_CHAO = MEMBROS + ("head", "pelvis", "spine_03", "lowerarm_l", "lowerarm_r", "calf_l", "calf_r")
DEDOS = ("middle_03_l", "middle_03_r")
BASTAO = (-51.0, 130.0)     # as duas pontas, contadas da mão
APARECE = {"coiceDoDragao": {"NS_RastroDeFogo"}, "garrasDoTigre": {"NS_GarraDeFogo"}, "raizArrancada": {"NS_RastroDeFogo"},
           "brasaInterior": {"NS_SoproCarga", "NS_BrasaNaPalma", "NS_BrasaPorDentro", "NS_BrasaPelaBoca"},
           "golpeDoPilao": {"NS_RastroDoBastao", "NS_PoeiraDoBastao"}, "moinhoDeBambu": {"NS_RastroDoBastao"}, "quebraJoelho": {"NS_RastroDoBastao"},
           "montanhaQueCai": {"NS_RastroDoBastao", "NS_PoeiraDoBastao", "NS_MontanhaQueCai"}}


def apertar(nome, x=1.0, y=0.0):
    """O analógico daqui aponta para o mundo (x para a frente da fase, y para o fundo): o do jogo vale pela câmera, que no passeio
    do PC-100 já não olha de lado."""
    if nome in ("Mover", "Direcional"):
        rumo = math.atan2(-y, x) - math.radians(unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0).get_camera_rotation().yaw)
        x, y = math.hypot(x, y) * math.sin(rumo), math.hypot(x, y) * math.cos(rumo)
    apertar_de(0, nome, x, y)


def malha(ator):
    return ator.get_editor_property("mesh")


def ponto(ator, osso):
    return malha(ator).get_socket_location(osso)


def partes():
    return [p for p in do_mundo(unreal.PDSParteArrancada) if unreal.SystemLibrary.is_valid(p) and "BP_Pedaco" not in p.get_class().get_name()]


def laje():
    return len([d for d in do_mundo(unreal.DecalComponent) if d.get_decal_material() and d.get_decal_material().get_name() == "M_Montanha_Rachadura"])


def lenta():
    return unreal.GameplayStatics.get_global_time_dilation(mundo_do_jogo())


def chamar(x, y=0.0, giro=180.0, quem="Sombra"):
    """Mais um do clã, parado e sem pensar."""
    havia = set(vivos())
    # Ele nasce colado no monge, na altura dele: o Bruto bateria no piso, e outro, em quem já está ali. Nasce num canto vazio.
    p, aqui = e["long"], onde(e["long"])
    p.teleport(unreal.Vector(X - 350, -250, ALTURA + 60), p.get_actor_rotation())
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (quem, quem))
    p.teleport(aqui, p.get_actor_rotation())
    novo = [i for i in vivos() if i not in havia][0]
    novo.set_editor_property("ia_ligada", False)
    novo.teleport(unreal.Vector(x, y, 125 if quem == "Bruto" else ALTURA), unreal.Rotator(0, 0, giro))
    return novo


def deixar_tonto(s, x, y=0.0, giro=180.0):
    """Do jeito do jogo: com pouca vida, agarrado e arremessado, ele levanta tonto. Depois vai para (x, y)."""
    p = e["long"]
    combate(p).restaurar()
    combate(s).carregar_estado(17.0, 0, 0)
    p.teleport(unreal.Vector(onde(s).x - 95, onde(s).y, ALTURA), unreal.Rotator(0, 0, 0))
    yield from quadros(0.1)
    if str(s.get_class().get_name()).startswith("BP_Bruto"):       # este só se agarra tonto: cai de um golpe forte
        while est(s) != "TONTO" and agora() < e["ate"]:
            if est(p) == "LIVRE" and est(s) == "LIVRE":
                combate(s).carregar_estado(28.0, 0, 0)
                p.teleport(unreal.Vector(onde(s).x - 130, onde(s).y, ALTURA), unreal.Rotator(0, 0, 0))
                combate(p).iniciar_golpe("chute")
            yield
    else:
        apertar("Agarrar")
        yield from quadros(0.3)
        apertar("Soco")
        yield from ate(lambda: est(s) == "TONTO", 6.0)
    yield from esperar_livre(p)
    if est(s) != "TONTO":
        raise RuntimeError("o alvo não ficou tonto: %s, com %s de vida" % (est(s), vida(s)))
    s.teleport(unreal.Vector(x, y, onde(s).z), unreal.Rotator(0, 0, giro))


def pedir(comando_, s, segura=0.15):
    """O direcional vai `segura` segundos antes do botão e fica até a finalização começar."""
    p = e["long"]
    rumo = {"frente": 1.0, "tras": -1.0}.get(comando_, 0.0) * (1.0 if onde(s).x > onde(p).x else -1.0)
    # Em tempo de jogo: com o quadro fixo de 1/60 e a máquina folgada, o jogo anda mais depressa que o relógio.
    do_jogo = lambda: unreal.GameplayStatics.get_time_seconds(mundo_do_jogo())
    comeco, relogio = do_jogo(), agora()
    while rumo and do_jogo() < comeco + segura:
        apertar("Mover", rumo)
        yield
    if rumo:
        apertar("Mover", rumo)
        log("medida: %.2f s de jogo em %.2f s de relógio" % (do_jogo() - comeco, agora() - relogio))
        log("medida: %s, no botão ele está a %d cm do alvo, andando a %d cm/s; %s, %s" % (comando_, distancia(p, s), p.get_velocity().length(), est(p), est(s)))
    apertar("Especial" if comando_ == "especial" else "Agarrar")
    yield


def no_segmento(a, b, n):
    return [a + (b - a) * (i / (n - 1.0)) for i in range(n)]


def arma(p):
    """O que bate: as mãos e os pés ou, no Shen, o bastão inteiro."""
    peca = [c for c in p.get_components_by_class(unreal.PDSPecaPresa) if "Bastao" in c.get_name()]
    if peca:
        t = peca[0].get_world_transform()
        return no_segmento(*(unreal.MathLibrary.transform_location(t, unreal.Vector(0, 0, z)) for z in BASTAO), 19)
    return [ponto(p, m) for m in MEMBROS + DEDOS]       # em garra, quem chega primeiro são os dedos, a 15 cm do pulso


def quanto_falta(p, s, osso):
    """Do que bate até a parte, em cm, de meio a meio (o corpo tem uns 10 cm de carne em volta do osso)."""
    parte = no_segmento(ponto(s, osso), ponto(s, ATE[osso]), 5)
    return min((a - b).length() for a in parte for b in arma(p))


def na_tela(lugar):
    t, q = unreal.WidgetLayoutLibrary.get_viewport_size(mundo_do_jogo()), unreal.GameplayStatics.project_world_to_screen(controle(0), lugar)
    return bool(q) and 0 < q.x < t.x and 0 < q.y < t.y


def finalizar(id_, s, segura=0.15):
    """Pede a finalização e anota o que se vê até o monge voltar a lutar."""
    p, linha, camera = e["long"], TABELA[id_], e["diretor"].get_editor_property("camera")
    r = dict(cortes=[], morte=None, lenta=[], nomes=set(), aparece=set(), fundo=(99.0, ""), longe=9999, fora=0, tapado=0, quadros=0, laje=0, distancia=0)
    minha = combate(p).get_editor_property("montagens_das_finalizacoes")[id_]
    anim, fotos = malha(p).get_anim_instance(), [float(linha["Morte"]) * 0.55, float(linha["Morte"]) + 0.03, float(linha["Duracao"]) - 0.12]
    faltava, laje_antes, escrito = {o: 999.0 for o in ATE}, laje(), tela(unreal.PDSTelaDaLuta)
    r["antes"] = (combate(p).get_pontos(), combate(p).get_chi(), len(partes()))
    yield from pedir(linha["Comando"], s, segura)
    yield from ate(lambda: est(p) == "FINALIZANDO", 0.2)
    if est(p) != "FINALIZANDO":
        log("medida: não saiu; o monge está %s a %d cm, e o alvo, %s" % (est(p), distancia(p, s), est(s)))
    r["pegou"] = est(p) == "FINALIZANDO" and anim.montage_is_playing(minha)
    r["toca"], r["distancia"] = [m.get_name() for m in combate(p).get_editor_property("montagens_das_finalizacoes").values() if anim.montage_is_playing(m)], round(distancia(p, s))
    fim, ja = agora() + 9.0, set()
    while r["pegou"] and est(p) == "FINALIZANDO" and agora() < fim:
        t = anim.montage_get_position(minha)
        r["quadros"] += 1
        r["chi"] = min(r.get("chi", 100), combate(p).get_chi())
        for osso in ATE:
            if osso in ja:
                continue
            if malha(s).is_bone_hidden_by_name(osso):
                ja.add(osso)
                r["cortes"].append((osso, round(t, 2), round(faltava[osso])))
            else:
                faltava[osso] = quanto_falta(p, s, osso)
        if r["morte"] is None and est(s) == "MORTO":
            r["morte"] = round(t, 2)
        if lenta() < 0.5:
            r["lenta"].append(t)
        if escrito.get_editor_property("finalizacao").get_visibility() != unreal.SlateVisibility.COLLAPSED:
            r["nomes"].add(str(escrito.get_editor_property("nome_da_finalizacao").get_text()))
        r["aparece"] |= {n.get_asset().get_name() for n in do_mundo(unreal.NiagaraComponent) if n.is_active() and n.get_asset()}
        for quem in (p, s):
            for osso in NO_CHAO:
                if osso not in ja:
                    r["fundo"] = min(r["fundo"], (round(ponto(quem, osso).z, 1), "%s de %s aos %.2f s" % (osso, "quem bate" if quem == p else "quem cai", t)))
        if t > 0.5:
            olho = camera.get_world_location()
            r["longe"] = min(r["longe"], round((olho - (ponto(p, "pelvis") + ponto(s, "pelvis")) * 0.5).length()))
            r["fora"] += not all(na_tela(ponto(quem, osso)) for quem in (p, s) for osso in ("head", "pelvis", "foot_l", "foot_r"))
            bate = unreal.SystemLibrary.line_trace_single(mundo_do_jogo(), olho, ponto(s, "spine_03"), unreal.TraceTypeQuery.TRACE_TYPE_QUERY1, False,
                                                          [p, s] + partes(), unreal.DrawDebugTrace.NONE, True)
            r["tapado"] += bate is not None
        if fotos and t >= fotos[0]:
            fotos.pop(0)
            foto(id_)
        yield
    r["fim"], r["laje"] = (est(p), round(lenta(), 2)), laje() - laje_antes
    yield from quadros(0.1)
    r["depois"] = (combate(p).get_pontos(), combate(p).get_chi(), len(partes()))
    return r


def conferir_finalizacao(id_, s, quem="Sombra", mede=True, segura=0.15):
    linha = TABELA[id_]
    nome = "%s%s" % (linha["Nome"], "" if quem == "Sombra" else " em quem é " + quem)
    r = yield from finalizar(id_, s, segura)
    conferir("%s: sai com o comando dela" % nome, r["pegou"], r["toca"])
    if not r["pegou"]:
        return r
    conferir("%s: o par a 1 m" % nome, abs(r["distancia"] - 100) <= 6, r["distancia"])
    pedidos = [(OSSOS[c.split(":")[1]], float(c.split(":")[0])) for c in linha["Cortes"].split()]
    certos = sorted(o for o, _ in pedidos) == sorted(o for o, _, _ in r["cortes"]) and all(abs(t - dict(pedidos)[o]) <= 0.05 for o, t, _ in r["cortes"])
    conferir("%s: cada parte na sua hora" % nome, certos, r["cortes"] or "sem cortes")
    conferir("%s: a morte no golpe final" % nome, r["morte"] is not None and abs(r["morte"] - float(linha["Morte"])) <= 0.05, r["morte"])
    if mede and pedidos and id_ != "montanhaQueCai":       # nesta, quem parte o corpo é o tremor do chão
        conferir("%s: o golpe passa pela parte" % nome, all(d <= 26 for _, _, d in r["cortes"]), [(o, d) for o, _, d in r["cortes"]])
    de, por_ = float(linha["LentaEm"]), float(linha["LentaPor"])
    visto = (round(min(r["lenta"]), 2), round(max(r["lenta"]), 2)) if r["lenta"] else None
    conferir("%s: câmera lenta só no mais forte" % nome, visto and abs(visto[0] - de) <= 0.05 and abs(visto[1] - de - por_) <= 0.06, visto)
    conferir("%s: e tudo volta ao normal no fim" % nome, r["fim"] == ("LIVRE", 1.0), r["fim"])
    conferir("%s: o nome na tela" % nome, r["nomes"] == {linha["Nome"].upper()}, r["nomes"])
    conferir("%s: os efeitos dela" % nome, APARECE[id_] <= r["aparece"], sorted(APARECE[id_] - r["aparece"]) or "todos")
    conferir("%s: ninguém entra no chão" % nome, r["fundo"][0] > -4.0 * malha(s).get_world_scale().z, r["fundo"])
    conferir("%s: a câmera chega perto, com os dois inteiros e nada na frente" % nome, r["longe"] < 660 and r["fora"] <= 3 and not r["tapado"],
             "%d cm, %d de %d quadros com alguém cortado, %d tapados" % (r["longe"], r["fora"], r["quadros"], r["tapado"]))
    ganho = r["depois"][0] - r["antes"][0]
    conferir("%s: os pontos" % nome, ganho >= 500 + int(linha["Pontos"]), ganho)
    if int(linha["Chi"]):
        conferir("%s: gasta 50 de chi" % nome, r["chi"] == r["antes"][1] - 50, (r["antes"][1], r["chi"]))        # no fim, o pergaminho que o morto larga já pode ter dado mais
    else:
        conferir("%s: não gasta chi" % nome, r["depois"][1] >= r["antes"][1], (r["antes"][1], r["depois"][1]))
    if id_ in ("montanhaQueCai", "golpeDoPilao"):
        conferir("%s: a laje racha" % nome, r["laje"] == 1, r["laje"])
    log("medida: %s, golpe a %s cm; câmera a %d cm; o mais baixo: %s" % (nome, [d for _, _, d in r["cortes"]], r["longe"], r["fundo"]))
    # O corpo fica como caiu: nem levanta nem afunda.
    yield from quadros(0.8)
    alto = [round(ponto(s, o).z) for o in ("pelvis", "spine_03")]
    conferir("%s: o corpo fica no chão" % nome, all(-4 < a < 62 for a in alto), alto)
    return r


# ── As quatro de cada monge ───────────────────────────────────────────────────────────────────────────────
def as_quatro():
    yield from ate_a_luta(e["parte"])
    p = e["long"]
    ids = [i for i, linha in TABELA.items() if linha["Lutador"] == e["parte"]]
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)
    for n, id_ in enumerate(ids + [ids[1]]):
        s = chamar(X + 95)
        yield from quadros(0.3)
        # A última repete a de frente, com os lados trocados: o monge vem da direita.
        lado = -1.0 if n == len(ids) else 1.0
        yield from deixar_tonto(s, X + 90 * lado, 0.0, 180 if lado > 0 else 0)
        p.teleport(unreal.Vector(X, 0, ALTURA), unreal.Rotator(0, 0, 0 if lado > 0 else 180))
        combate(p).carregar_estado(combate(p).get_vida(), 60, 0)
        yield from quadros(0.1)
        # Para trás ele se afasta enquanto segura: 0,2 s é a mão de quem não tem pressa.
        yield from conferir_finalizacao(id_, s, segura=0.2 if TABELA[id_]["Comando"] == "tras" else 0.15)
        s.destroy_actor()
        yield from quadros(0.3)


# ── O que não pode dar errado ─────────────────────────────────────────────────────────────────────────────
def em_posicao(quem="Sombra", x=X, y=0.0, longe=90.0, giro=0.0, chi=0):
    """O Long em (x, y) olhando para `giro` e um tonto à frente dele. Devolve o tonto."""
    p, rumo = e["long"], unreal.Vector(1, 0, 0) if giro == 0.0 else unreal.Vector(0, 1, 0)
    s = chamar(X + 95, 0.0, 180.0, quem)
    yield from quadros(0.3)
    yield from deixar_tonto(s, x + rumo.x * longe, y + rumo.y * longe, giro + 180)
    p.teleport(unreal.Vector(x, y, ALTURA), unreal.Rotator(0, 0, giro))
    combate(p).carregar_estado(combate(p).get_vida(), chi, 0)
    yield from quadros(0.1)
    return s


def sem_chi():
    yield from ate_a_luta("long")
    e["ate"] = agora() + 400.0
    yield from quadros(1.0)
    p = e["long"]
    s = yield from em_posicao(chi=45)
    yield from pedir("especial", s)
    yield from quadros(0.1)
    conferir("com 45 de chi, o especial perto do tonto é o Sopro", est(p) == "ATACANDO" and combate(p).get_chi() <= 15, (est(p), combate(p).get_chi()))
    yield from esperar_livre(p)
    s.destroy_actor()


def na_beira():
    """De frente para a balaustrada, com o tonto encostado nela: ele fica, e quem recua é o monge."""
    p = e["long"]
    s = yield from em_posicao(y=375.0, longe=68.0, giro=90.0)
    apertar("Agarrar")
    yield from quadros(0.2)
    visto = (est(p), round(distancia(p, s)), round(onde(s).y))
    conferir("na beira, ninguém entra na parede e o par fica a 1 m", visto[0] == "FINALIZANDO" and abs(visto[1] - 100) <= 8 and visto[2] < 460, visto)
    foto("na_beira")
    yield from ate(lambda: est(p) == "LIVRE", 8.0)
    s.destroy_actor()


def nos_outros():
    s = yield from em_posicao("Garra")
    antes = {q.get_path_name() for q in partes()}
    yield from conferir_finalizacao("garrasDoTigre", s, "Garra")
    novas = sorted(q.get_class().get_name() for q in partes() if q.get_path_name() not in antes)
    conferir("e as partes são da Garra", len(novas) == 3 and all("Garra" in n for n in novas), novas)
    s.destroy_actor()
    # Um terço mais alto do que o par previu: aqui só se mede quanto o golpe erra.
    s = yield from em_posicao("Bruto")
    yield from conferir_finalizacao("coiceDoDragao", s, "Bruto", mede=False)
    s.destroy_actor()


def ninguem_atrapalha():
    """Outra Sombra batendo no monge durante a finalização: não tira vida nem interrompe."""
    p = e["long"]
    s = yield from em_posicao(chi=60)
    outra = chamar(X - 85, 0.0, 0.0)
    combate(outra).set_editor_property("chi_infinito", True)
    antes, vezes_ = vida(p), 0
    yield from pedir("frente", s, 0.0)
    fim = agora() + 6.0
    while est(p) == "FINALIZANDO" and agora() < fim:
        if est(outra) == "LIVRE":
            vezes_ += bool(combate(outra).iniciar_golpe("soco1"))
        yield
    conferir("apanhando no meio, o monge termina e não perde vida", vezes_ >= 2 and vida(p) == antes and est(s) == "MORTO", (vezes_, antes, vida(p), est(s)))
    s.destroy_actor()
    outra.destroy_actor()


def com_dois():
    """O segundo jogador perto: a câmera aproxima sem o cortar; longe, ela não o abandona."""
    p, camera = e["long"], e["diretor"].get_editor_property("camera")
    apertar_de(1, "Entrar")
    yield from quadros(0.4)
    outro = corpo(1)
    if not outro:
        raise RuntimeError("o segundo jogador não entrou")
    for longe, chega_perto in ((260.0, True), (900.0, False)):
        s = yield from em_posicao()
        outro.teleport(unreal.Vector(X - longe, 0, ALTURA), unreal.Rotator(0, 0, 0))
        yield from quadros(1.2)
        normal = longe_da_camera()
        apertar("Agarrar")
        yield from quadros(0.3)
        menor, cortado = 9999.0, 0
        while est(p) == "FINALIZANDO":
            menor = min(menor, (camera.get_world_location() - onde(p)).length())
            cortado += bool(fora_da_tela([outro]))
            yield
        conferir("com o outro a %d cm, a câmera %s" % (longe, "aproxima" if chega_perto else "fica no grupo"), (menor < normal - 100) == chega_perto, (round(normal), round(menor)))
        conferir("e ele continua na tela", cortado <= 3, cortado)
        yield from quadros(1.5)
        conferir("no fim ela volta para o grupo", abs(longe_da_camera() - normal) < 40, (round(normal), round(longe_da_camera())))
        s.destroy_actor()
    outro.teleport(unreal.Vector(X - 300, 0, ALTURA), unreal.Rotator(0, 0, 0))


def sem_sangue():
    j = jogo()
    o = j.get_opcoes()
    o.sangue = False
    j.definir_opcoes(o)
    p = e["long"]
    s = yield from em_posicao()
    antes = len(partes())
    apertar("Mover", 1.0)
    apertar("Agarrar")
    yield from quadros(0.2)
    fez = est(p)
    yield from ate(lambda: est(p) == "LIVRE", 8.0)
    inteiro = not any(malha(s).is_bone_hidden_by_name(osso) for osso in ATE)
    conferir("sem sangue, a finalização acontece, e o corpo cai inteiro", fez == "FINALIZANDO" and est(s) == "MORTO" and inteiro and len(partes()) == antes,
             (fez, est(s), inteiro, len(partes()) - antes))
    foto("sem_sangue")
    o.sangue = True
    j.definir_opcoes(o)
    s.destroy_actor()


def sair_no_meio():
    """Volta ao menu na câmera lenta: o jogo não pode ficar lento."""
    p = e["long"]
    s = yield from em_posicao()
    apertar("Agarrar")
    yield from ate(lambda: lenta() < 0.5, 5.0)
    conferir("no meio, o jogo está lento", lenta() < 0.5, round(lenta(), 2))
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Menu")
    yield from quadros(0.5)
    yield from esperar_mapa("L_Menu")
    conferir("no menu, a velocidade é a normal", lenta() == 1.0, lenta())


def na_parede_da_arena():
    """Jogado para fora da arena trancada, o tonto ficaria onde o monge não chega: ele para na parede, dos dois lados."""
    yield from ate_a_luta("shen")
    e["ate"] = agora() + 400.0
    # A primeira luta que tranca a tela é a do Quebra-Portão: quem vem antes dela é tirado do caminho.
    p, d, meio = e["long"], e["diretor"], 4700.0
    while d.get_onda() < 3:
        p.teleport(unreal.Vector((1310, 2910, 3910)[d.get_onda()], 0, ALTURA), unreal.Rotator(0, 0, 0))
        yield from quadros(1.0)
        for i in vivos():
            i.destroy_actor()
        yield from quadros(0.2)
    p.teleport(unreal.Vector(meio + 12, 0, ALTURA), unreal.Rotator(0, 0, 0))
    yield from ate(lambda: d.esta_trancada() and len(vivos()) >= 3, 12.0)
    conferir("a luta do Quebra-Portão trancou a arena", d.esta_trancada() and len(vivos()) >= 3, len(vivos()))
    s = [i for i in vivos() if "Sombra" in i.get_name()][0]
    for i in vivos():
        if i != s:
            i.destroy_actor()
    s.set_editor_property("ia_ligada", False)
    for lado in (-1.0, 1.0):
        yield from esperar_livre(p)
        yield from ate(lambda: est(s) == "LIVRE", 8.0)
        combate(s).carregar_estado(17.0, 0, 0)
        p.teleport(unreal.Vector(meio + 1000 * lado, 0, ALTURA), unreal.Rotator(0, 0, 0 if lado > 0 else 180))
        s.teleport(unreal.Vector(meio + 1100 * lado, 0, ALTURA), unreal.Rotator(0, 0, 180 if lado > 0 else 0))
        yield from quadros(0.3)
        combate(p).iniciar_golpe("soco3")
        longe, fim = 0.0, agora() + 8.0       # a parede fica a 1200; medido no meio do quadro, soma um quadro de voo
        while est(s) != "TONTO" and agora() < fim:
            longe = max(longe, (onde(s).x - meio) * lado)
            yield
        conferir("jogado para %s, ele não passa da parede e levanta tonto" % ("a direita" if lado > 0 else "a esquerda"),
                 est(s) == "TONTO" and longe <= 1220, (est(s), round(longe)))
        fim = agora() + 2.5
        while est(s) == "TONTO" and distancia(p, s) > 150 and agora() < fim:
            apertar("Mover", lado)
            yield
        conferir("e o monge o alcança", est(s) == "TONTO" and distancia(p, s) <= 150, (est(s), round(distancia(p, s))))
        yield from quadros(3.0)


PARTES = {"arena": (na_parede_da_arena,), "long": (as_quatro,), "shen": (as_quatro,), "limites": (sem_chi, na_beira, nos_outros, ninguem_atrapalha, com_dois, sem_sangue, sair_no_meio)}

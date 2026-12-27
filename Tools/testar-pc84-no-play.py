# PUNHOS DE SHAOLIN — a Cisterna dos Selos jogada sozinha (PC-84), com o veredito no log ([SOMBRA]). Usa os ajudantes do
# Tools/testar-pc105-no-play.py e roda igual a ele. -cenas diz a parte: lugares (o chão, as fotos e o caminho andado do começo ao fim), comportas
# (bater, uma sequência vale uma vez, resolver, a porta), aguaDoTempo (a dica aos 40 s e a porta aos 90 s) e comportasDosQuatro.
import unreal

RAIZ_84 = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
exec(open(RAIZ_84 + "Tools/testar-pc105-no-play.py", encoding="utf-8").read())
import csv      # noqa: E402
import planta_da_cisterna as planta      # noqa: E402
CARTAO = "pc84"
ONDE_ = [float(l["Distancia"]) for l in csv.DictReader(open(RAIZ_84 + "Data/Ondas.csv", encoding="utf-8")) if l["Fase"] == "3"]
exec("def na_cisterna" + open(RAIZ_84 + "Tools/testar-pc83-no-play.py", encoding="utf-8").read().split("def na_floresta")[1].split("def piso_em")[0]
     .replace("L_Fase2_Floresta", "L_Fase3_Poco"))


def lugares():
    yield from na_cisterna()
    p, sem_chao = e["long"], []
    for eixo in range(0, planta.FIM, 300):
        for lado in (-250, 0, 250):
            if planta.chao(eixo, lado) < planta.altura(eixo) - 30:
                continue
            z, _ = piso_em(eixo, lado)
            if z is None or abs(z - planta.chao(eixo, lado)) > 12:
                sem_chao.append((eixo, lado, z and round(z - planta.chao(eixo, lado))))
    conferir("há chão no caminho inteiro", not sem_chao, sem_chao[:8])
    for eixo in (300, 1500, 2850, 4270, 5400, 6600, 7800, 9400):
        for i in todos():
            i.destroy_actor()
        por_no(p, eixo)
        yield from quadros(2.0)
        foto("em_%05d" % eixo)
        yield from quadros(0.3)


def nas_comportas(quantos=1):
    yield from na_cisterna(quantos)
    yield from ir_para_a_luta(2)
    c = e["cisterna"] = do_mundo(unreal.PDSCisterna)[0]
    e["ate"] = agora() + 300.0
    for n, q in enumerate(corpos()):
        por_no(q, planta.COMPORTAS[0] - 250 - 70 * n, (-100, 100, 0, 200)[n])
    yield from ate(c.esta_acordada, 3.0)
    conferir("perto da primeira roda, o puzzle acorda", c.esta_acordada(), c.esta_acordada())
    yield from quadros(1.5)


def cheias():
    return [e["cisterna"].camara_cheia(k) for k in range(4)]


def bater_na(k, golpes=1):
    """Vai até a roda e bate de frente para ela."""
    p = e["long"]
    eixo, lado = planta.RODAS[k]
    por_no(p, eixo, lado + 105, -90)
    yield from quadros(0.3)
    for _ in range(golpes):
        apertar("Soco")
        yield from quadros(0.3)
    yield from quadros(0.6)


def comportas():
    yield from nas_comportas()
    c, p = e["cisterna"], e["long"]
    por_no(p, 4270, 60)
    yield from quadros(2.5)
    log("cheias: %s" % cheias())
    foto("chegada")
    yield from quadros(0.3)
    faltam, antes = c.get_faltam(), cheias()
    conferir("de duas a três batidas para sair", 2 <= faltam <= 3, (faltam, antes))
    yield from bater_na(3, 3)
    conferir("uma sequência de socos vira a última uma vez", cheias() == antes[:3] + [not antes[3]], (antes, cheias()))
    foto("roda")
    yield from quadros(1.0)
    yield from bater_na(3)
    conferir("de novo, volta ao que era", cheias() == antes, (antes, cheias()))
    # Do outro lado da porta não se chega andando.
    por_no(p, planta.PORTA - 200)
    yield from ir_no_caminho(p, planta.PORTA + 200, 2.0)
    conferir("a porta fechada segura", eixo_de(p) < planta.PORTA, eixo_de(p))
    yield from quadros(1.2)
    foto("porta")
    alto = c.get_editor_property("agua").get_world_location().z
    for k in range(4):
        # Da primeira para a última: cheia, bate nela.
        if cheias()[k]:
            yield from bater_na(k)
            yield from quadros(0.8)
    conferir("esvaziando da primeira à última, resolve, com prêmio", c.esta_aberta() and c.teve_premio(), cheias())
    yield from ate(c.da_passagem, 12.0)
    baixo = c.get_editor_property("agua").get_world_location().z
    conferir("a água desceu e a porta também", c.da_passagem() and baixo < alto - 20, (round(alto), round(baixo)))
    por_no(p, 4270, 60)
    yield from quadros(2.5)
    foto("aberta")
    yield from quadros(0.3)
    por_no(p, planta.PORTA - 200)
    yield from ir_no_caminho(p, planta.PORTA + 200, 3.0)
    conferir("e o caminho segue", eixo_de(p) >= planta.PORTA + 180, eixo_de(p))


def agua_do_tempo():
    yield from nas_comportas()
    c, comecou = e["cisterna"], agora() - 1.5
    yield from ate(lambda: c.get_comporta_da_dica() >= 0, 45.0)
    conferir("aos 40 s, uma roda acende", 37 < agora() - comecou < 43, round(agora() - comecou))
    foto("dica")
    yield from ate(c.esta_aberta, 60.0)
    conferir("aos 90 s, abre sozinha, sem prêmio", c.esta_aberta() and not c.teve_premio() and 87 < agora() - comecou < 93, round(agora() - comecou))


def comportas_dos_quatro():
    yield from nas_comportas(4)
    yield from quadros(1.0)
    conferir("todos na tela", not fora_da_tela(corpos()), fora_da_tela(corpos()))
    foto("quatro")


def longe_no_vao():
    """O abismo pega também quem é jogado longe da beira: o monge volta logo e o inimigo morre ali, valendo."""
    yield from na_cisterna()
    d, p = e["diretor"], e["long"]
    yield from ate(lambda: not d.esta_na_historia(), 45.0)
    passaram = []
    for eixo in (2900, 9000, 9400, 9800):
        for lado in (-900, -1500, -2100):
            por_no(p, eixo)
            yield from quadros(0.6)
            x, y = planta.no_mapa(eixo, lado)
            p.teleport(unreal.Vector(x, y, planta.altura(eixo) + 200), unreal.Rotator(0, 0, 0))
            fundo_, fim = 0.0, agora() + 2.6
            while agora() < fim:
                fundo_ = min(fundo_, onde(p).z - planta.altura(eixo))
                yield
            if fundo_ < -700 or onde(p).z < planta.altura(eixo):
                passaram.append((eixo, lado, round(fundo_)))
    conferir("o monge jogado longe volta sem ir ao fundo do mundo", not passaram, passaram)
    por_no(p, 1500)
    yield from ate(lambda: len(todos()) > 0, 5.0)
    i = todos()[0]
    x, y = planta.no_mapa(2900, -1500)
    i.teleport(unreal.Vector(x, y, planta.altura(2900) + 200), unreal.Rotator(0, 0, 0))
    fundo_, fim = 0.0, agora() + 1.5
    while agora() < fim and unreal.SystemLibrary.is_valid(i) and combate(i) and vida(i) > 0:
        fundo_ = min(fundo_, onde(i).z)
        yield
    conferir("o inimigo jogado longe morre no vão", (not unreal.SystemLibrary.is_valid(i) or vida(i) <= 0) and fundo_ > planta.altura(2900) - 700, round(fundo_))


def inteira(quantos=1):
    """Do começo ao Gigante, lutando e batendo nas rodas. O robô só soca e não esquiva: a vida dele é reposta, e a do Gigante, cortada no fim."""
    yield from na_cisterna(quantos)
    p, d, vistas, tranca, parado_em, do_chefe = e["long"], e["diretor"], {}, set(), (0.0, agora()), None
    c = do_mundo(unreal.PDSCisterna)[0]
    e["cisterna"] = c
    comecou = agora()
    e["ate"] = agora() + 640.0
    while d.get_onda() < 5 and agora() - comecou < 560.0:
        n = d.get_onda()
        for q in corpos():
            if combate(q) and 0 < vida(q) < 50:
                combate(q).carregar_estado(90.0, 60, 0)
        if d.esta_trancada():
            tranca.add(n)
        if vivos():
            if n not in vistas:
                vistas[n] = [round(agora() - comecou), sorted(i.get_class().get_name()[3:-2] for i in vivos())]
                yield from quadros(1.2)
                foto("luta_%d" % (n + 1))
            gigante = [i for i in vivos() if "Gigante" in i.get_name()]
            do_chefe = do_chefe or (agora() if gigante else None)
            if gigante and agora() - do_chefe > 45.0 and vida(gigante[0]) > 60:
                combate(gigante[0]).carregar_estado(60.0, 0, 0)
            yield from (lutar_os_quatro(1.0) if quantos > 1 else lutar(1.0))
        elif c.esta_acordada() and not c.esta_aberta() and eixo_de(p) > planta.COMPORTAS[0] - 300:
            for k in range(4):
                if cheias()[k]:
                    yield from bater_na(k)
                    yield from quadros(0.8)
            log("comportas aos %d s: %s" % (agora() - comecou, cheias()))
            for n_, q in enumerate(corpos()):
                por_no(q, planta.PORTA - 150 - 80 * n_, (0, 170, -50, 90)[n_])
        elif quantos > 1:
            fim = agora() + 0.3
            while agora() < fim:
                for n_, q in enumerate(corpos()):
                    # Nenhum deles perto da beira: a trilha estreita só vai até 90 cm do meio.
                    x, y = planta.no_mapa(eixo_de(q) + 250.0, (0, 170, -50, 90)[n_])
                    rumo = math.atan2(y - onde(q).y, x - onde(q).x) - math.radians(rumo_da_camera())
                    apertar_de(n_, "Mover", math.sin(rumo), math.cos(rumo))
                yield
        else:
            yield from ir_no_caminho(p, planta.FIM, 0.3)
        if abs(eixo_de(p) - parado_em[0]) > 60 or vivos():
            parado_em = (eixo_de(p), agora())
        elif agora() - parado_em[1] > 20.0:
            conferir("o robô não empaca", False, (eixo_de(p), n, d.esta_trancada(), len(todos())))
            break
    log("lutas: %s; trancaram: %s; em %d s" % (vistas, sorted(tranca), agora() - comecou))
    conferir("as cinco lutas acontecem", len(vistas) >= 5, vistas)
    conferir("a fase chega ao fim", d.get_onda() >= 5, (d.get_onda(), eixo_de(p), len(vivos())))


def beira():
    """O Gigante pisa: a laje mais perto treme, cai, e quem estava nela volta ao caminho. O meio nunca cai."""
    yield from na_cisterna()
    classe = getattr(unreal, "PDSBeiraQueCai", None)
    da_sala = do_mundo(classe) if classe else []
    conferir("a sala do Gigante tem a beira solta", len(da_sala) == 1, len(da_sala))
    if not da_sala:
        return
    b, p = da_sala[0], e["long"]
    yield from ir_para_a_luta(4)
    por_no(p, ONDE_[4] + 20)
    e["ate"] = agora() + 260.0
    yield from ate(lambda: any("Gigante" in i.get_name() for i in vivos()), 12.0)
    g = [i for i in vivos() if "Gigante" in i.get_name()][0]
    for i in vivos():
        if i != g:
            i.destroy_actor()
    total = b.get_lajes_de_pe()
    conferir("as cinco lajes começam de pé", total == 5, total)
    yield from ate(lambda: not e["diretor"].esta_na_historia(), 20.0)
    lajes, caiu_com_ela = list(b.get_editor_property("lajes")), False
    # A pisada é golpe da fúria (Data/Chefes.csv): antes de meia vida, a beira aguenta.
    yield from quadros(6.0)
    conferir("antes da fúria, a beira aguenta", b.get_lajes_de_pe() == total and b.get_tremendo() < 0, b.get_lajes_de_pe())
    combate(g).carregar_estado(250.0, 0, 0)
    comecou = agora()
    while b.get_lajes_de_pe() > total - 3 and agora() - comecou < 150.0 and unreal.SystemLibrary.is_valid(g):
        if combate(p) and vida(p) < 60:
            combate(p).carregar_estado(90.0, 60, 0)
        treme = b.get_tremendo()
        if treme >= 0:
            log("aos %d s, a laje %d treme" % (agora() - comecou, treme))
            foto("treme_%d" % treme)
            if not caiu_com_ela:
                # O Gigante espera longe: um golpe dele tirava o monge da laje antes da hora.
                gx, gy = planta.no_mapa(planta.LAJES[treme] + (900 if treme < 3 else -900), 250)
                g.teleport(unreal.Vector(gx, gy, onde(g).z + 20), g.get_actor_rotation())
                # No canto da laje mais longe do Gigante: em cima dele não se cabe.
                cantos = [(planta.LAJES[treme] + d, lado) for d in (-100, 100) for lado in (-370, -490)]
                x, y = max((planta.no_mapa(*c) for c in cantos), key=lambda c: math.dist(c, (onde(g).x, onde(g).y)))
                # A altura é a do tampo: debaixo da laje, o chão da planta é o fundo do vão.
                p.teleport(unreal.Vector(x, y, planta.altura(planta.LAJES[treme]) + ALTURA), unreal.Rotator(0, 0, 0))
                yield from quadros(0.1)
                conferir("a laje que treme ainda segura", onde(p).z > planta.altura(planta.LAJES[treme]) + 60 and math.dist((onde(p).x, onde(p).y), planta.no_mapa(planta.LAJES[treme], planta.LADO_DAS_LAJES)) < 230,
                         (round(onde(p).z), eixo_de(p)))
            antes = b.get_lajes_de_pe()
            fundo_ = []

            def soltou():
                fundo_.append(onde(p).z)
                return b.get_lajes_de_pe() < antes
            yield from ate(soltou, 3.0)
            fim = agora() + 0.35
            while agora() < fim:
                fundo_.append(onde(p).z)
                yield
            foto("cai_%d" % treme)
            if not caiu_com_ela:
                caiu_com_ela = True
                fim = agora() + 4.0
                while agora() < fim:
                    fundo_.append(onde(p).z)
                    yield
                x, y = planta.no_mapa(eixo_de(p))
                longe = math.dist((x, y), (onde(p).x, onde(p).y))
                voltou = longe < 300 and onde(p).z > planta.altura(eixo_de(p)) + 40
                conferir("quem estava na laje cai com ela e volta ao caminho", planta.altura(planta.LAJES[treme]) - 500 < min(fundo_) < planta.altura(planta.LAJES[treme]) + 60 and voltou      # 60: abaixo da altura de quem está de pé
                        ,
                         (round(min(fundo_)), round(longe), round(onde(p).z)))
            conferir("a laje %d sumiu no vão" % treme, onde(lajes[treme]).z < planta.altura(planta.LAJES[treme]) - 30, round(onde(lajes[treme]).z))
        yield from quadros(0.1)
    conferir("cada pisada leva uma laje", b.get_lajes_de_pe() <= total - 3 and sum(onde(l).z < planta.altura(k) - 30 for l, k in zip(lajes, planta.LAJES)) == total - b.get_lajes_de_pe(),
             b.get_lajes_de_pe())
    conferir("o Gigante continua na sala", unreal.SystemLibrary.is_valid(g) and onde(g).z > planta.altura(eixo_de(g)) - 60, round(onde(g).z) if unreal.SystemLibrary.is_valid(g) else None)
    buracos = [e_ for e_ in range(8400, 10400, 100) for l_ in (-250, 0, 250) if piso_em(e_, l_)[0] is None]
    conferir("o meio do caminho nunca cai", not buracos, buracos[:6])
    foto("no_fim")
    yield from quadros(0.3)


def inteira_dos_quatro():
    yield from inteira(4)


def falas_das_almas():
    """As almas falam diante dos rostos dos mestres, com o grupo andando, e não na entrada."""
    yield from na_cisterna()
    d, p, ouvidas = e["diretor"], e["long"], []

    def olhar():
        if falando() and escrito() not in ouvidas:
            ouvidas.append(escrito())
    fim = agora() + 14.0
    while agora() < fim:
        olhar()
        yield
    conferir("na entrada, só a conversa dos dois", len(ouvidas) == 2 and not any("Sessenta anos" in t for t in ouvidas), ouvidas)
    yield from ir_para_a_luta(4)
    ouvidas.clear()
    por_no(p, 7100)
    yield from ate(lambda: not d.esta_trancada(), 5.0)
    yield from ir_no_caminho(p, 7900, 6.0, olhar)
    foto("rostos")
    fim = agora() + 9.0
    while agora() < fim:
        olhar()
        yield
    conferir("diante dos rostos, as almas falam", len(ouvidas) == 2 and "Sessenta anos" in ouvidas[0], ouvidas)


def medida_dos_quatro():
    """O cerco e o Gigante com quatro monges, com o tempo de cada quadro gravado. O robô fica quieto: ele roda na linha do jogo e, lutando, custa
    mais que o jogo inteiro (24 dos 28 ms, medido em 27/12/2026)."""
    yield from na_cisterna(4)
    for n in (3, 4):
        yield from ir_para_a_luta(n)
        for k, q in enumerate(corpos()):
            por_no(q, ONDE_[n] + 40 - 90 * k, (0, 170, -120, 90)[k])
        yield from ate(lambda: len(vivos()) >= 4, 12.0)
        yield from ate(lambda: not e["diretor"].esta_na_historia(), 20.0)
        for q in corpos():
            combate(q).carregar_estado(100.0, 60, 0)
        comando("CsvProfile Start")
        yield from quadros(9.0)
        comando("CsvProfile Stop")
        yield from quadros(2.0)
        conferir("na luta %d, os inimigos em campo" % (n + 1), len(vivos()) >= 4, len(vivos()))


PARTES.clear()
PARTES.update({"lugares": (lugares,), "comportas": (comportas,), "inteira": (inteira,), "beira": (beira,), "falasDasAlmas": (falas_das_almas,), "medidaDosQuatro": (medida_dos_quatro,), "longeNoVao": (longe_no_vao,), "inteiraDosQuatro": (inteira_dos_quatro,), "aguaDoTempo": (agua_do_tempo,), "comportasDosQuatro": (comportas_dos_quatro,)})
CONTROLES.clear()
CONTROLES.update(falasDasAlmas=1, medidaDosQuatro=4, longeNoVao=1, beira=1, inteira=1, inteiraDosQuatro=4, lugares=1, comportas=1, aguaDoTempo=1, comportasDosQuatro=4)

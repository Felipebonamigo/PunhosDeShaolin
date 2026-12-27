# PUNHOS DE SHAOLIN — a Torre do Feiticeiro jogada sozinha (PC-85), com o veredito no log ([SOMBRA]). Usa os ajudantes do Tools/testar-pc105-no-play.py
# e roda igual a ele. -cenas diz a parte: lugares (o chão e as fotos), selos (cada golpe no seu, a porta), seloErrado (o raio e o golpe que sobra numa
# luta), seloDoTempo (a dica aos 40 s e a porta aos 90 s), selosDosQuatro, longeNoVao, tempestade, inteira, inteiraDosQuatro e medidaDosQuatro.
import unreal

RAIZ_85 = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
exec(open(RAIZ_85 + "Tools/testar-pc105-no-play.py", encoding="utf-8").read())
import csv      # noqa: E402
import planta_da_torre as planta      # noqa: E402
CARTAO = "pc85"
ONDE_ = [float(l["Distancia"]) for l in csv.DictReader(open(RAIZ_85 + "Data/Ondas.csv", encoding="utf-8")) if l["Fase"] == "4"]
exec("def na_torre" + open(RAIZ_85 + "Tools/testar-pc83-no-play.py", encoding="utf-8").read().split("def na_floresta")[1].split("def piso_em")[0]
     .replace("L_Fase2_Floresta", "L_Fase4_Torre"))


def lugares():
    yield from na_torre()
    p, sem_chao = e["long"], []
    for eixo in range(0, planta.FIM, 300):
        for lado in (-250, 0, 250):
            if planta.chao(eixo, lado) < planta.altura(eixo) - 30:
                continue
            z, _ = piso_em(eixo, lado)
            if z is None or abs(z - planta.chao(eixo, lado)) > 12:
                sem_chao.append((eixo, lado, z and round(z - planta.chao(eixo, lado))))
    conferir("há chão no caminho inteiro", not sem_chao, sem_chao[:8])
    for eixo in (300, 1500, 2750, 4150, 5400, 6300, 7350, 8950):
        for i in todos():
            i.destroy_actor()
        por_no(p, eixo)
        yield from quadros(2.0)
        foto("em_%05d" % eixo)
        yield from quadros(0.3)


def na_porta(quantos=1):
    yield from na_torre(quantos)
    yield from ir_para_a_luta(2)
    d = e["porta"] = do_mundo(unreal.PDSPortaDosSelos)[0]
    e["ate"] = agora() + 300.0
    for n, q in enumerate(corpos()):
        por_no(q, planta.PORTA - 520 - 70 * n, (0, 180, -180, 320)[n])
    yield from ate(d.esta_acordada, 3.0)
    conferir("perto da porta, o puzzle acorda com o primeiro selo", d.esta_acordada() and d.get_selo_aceso() == 0, d.get_selo_aceso())
    yield from quadros(1.0)


def diante(k, longe=125):
    """O Long de frente para o selo k."""
    p, (eixo, lado) = e["long"], planta.SELOS[k]
    por_no(p, eixo - longe, lado, 0)
    yield from quadros(0.35)


def jogar_no(k):
    """Agarra quem estiver mais perto e joga no selo k."""
    p, porta = e["long"], e["porta"]
    eixo, lado = planta.SELOS[k]
    for _ in range(4):
        if porta.get_selo_aceso() != k:
            return
        yield from ate(lambda: len(vivos()) > 0, 5.0)
        if not vivos():
            return
        i = min(vivos(), key=lambda q: distancia(p, q))
        # Quem está à frente, entre o monge e a porta, é quem voa nela.
        por_no(p, eixo - 330, lado, 0)
        x, y = planta.no_mapa(eixo - 250, lado)
        i.teleport(unreal.Vector(x, y, onde(p).z), unreal.Rotator(0, 0, planta.rumo(eixo) + 180))
        yield from quadros(0.15)
        apertar("Agarrar")
        yield from quadros(0.3)
        apertar("Soco")
        yield from quadros(1.2)


def quebrar(k):
    porta = e["porta"]
    if k == 2:
        yield from jogar_no(2)
        return
    for _ in range(4):
        if porta.get_selo_aceso() != k:
            return
        yield from diante(k)
        apertar(("Soco", "Chute", None, "Especial")[k])
        yield from quadros(0.9)


def selos():
    yield from na_porta()
    porta, p = e["porta"], e["long"]
    foto("chegada")
    yield from quadros(0.3)
    por_no(p, planta.PORTA - 220, 0)
    yield from ir_no_caminho(p, planta.PORTA + 200, 1.5)
    conferir("a porta fechada segura", eixo_de(p) < planta.PORTA, round(eixo_de(p)))
    yield from quebrar(0)
    conferir("um soco quebra o primeiro", porta.get_selo_aceso() == 1 and porta.get_erros() == 0, (porta.get_selo_aceso(), porta.get_erros()))
    foto("segundo")
    yield from quebrar(1)
    conferir("um chute quebra o segundo", porta.get_selo_aceso() == 2 and porta.get_erros() == 0, (porta.get_selo_aceso(), porta.get_erros()))
    yield from ate(lambda: len(vivos()) > 0, 6.0)
    conferir("do terceiro sai uma Sombra", [i.get_class().get_name() for i in vivos()] == ["BP_Sombra_C"], [i.get_name() for i in vivos()])
    foto("terceiro")
    yield from quebrar(2)
    conferir("jogada nele, ela quebra o terceiro", porta.get_selo_aceso() == 3, (porta.get_selo_aceso(), porta.get_erros()))
    for i in todos():
        i.destroy_actor()
    combate(p).carregar_estado(100.0, 0, 0)
    yield from quadros(0.3)
    conferir("no quarto ninguém fica sem chi", combate(p).get_chi() >= 40, combate(p).get_chi())
    yield from diante(3, 260)
    foto("quarto")
    yield from quebrar(3)
    conferir("um poder quebra o quarto, com prêmio", porta.esta_aberta() and porta.teve_premio(), (porta.get_selo_aceso(), porta.get_erros()))
    yield from ate(porta.da_passagem, 6.0)
    por_no(p, planta.PORTA - 300)
    yield from quadros(1.0)
    foto("aberta")
    yield from ir_no_caminho(p, planta.PORTA + 200, 3.0)
    conferir("e o caminho segue", eixo_de(p) >= planta.PORTA + 180, round(eixo_de(p)))


def raios():
    """As armadilhas em jogo; a que já saiu ainda aparece na lista até a limpeza da memória."""
    return sum(unreal.SystemLibrary.is_valid(a) for a in do_mundo(unreal.PDSArmadilhaDoCenario))


def selo_errado():
    yield from na_porta()
    porta, p = e["porta"], e["long"]
    antes = raios()
    yield from diante(0)
    apertar("Chute")
    yield from quadros(0.7)
    conferir("o golpe errado conta e chama um raio", porta.get_erros() == 1 and porta.get_selo_aceso() == 0 and raios() == antes + 1,
             (porta.get_erros(), raios() - antes))
    foto("aviso_do_raio")
    vida_ = vida(p)
    yield from quadros(1.6)
    conferir("quem fica embaixo leva o raio", vida(p) < vida_, (vida_, vida(p)))
    yield from quadros(1.0)
    conferir("e o raio cai uma vez só", raios() == antes, raios() - antes)
    combate(p).carregar_estado(100.0, 60, 0)
    yield from diante(0)
    apertar("Chute")
    yield from quadros(0.6)
    por_no(p, planta.PORTA - 700, 200)
    vida_ = vida(p)
    yield from quadros(2.0)
    conferir("quem sai a tempo não leva", vida(p) >= vida_ and porta.get_erros() == 2, (vida_, vida(p), porta.get_erros()))
    yield from diante(1)
    apertar("Chute")
    yield from quadros(0.7)
    conferir("bater num selo apagado não faz nada", porta.get_erros() == 2 and porta.get_selo_aceso() == 0, porta.get_erros())


def selo_do_tempo():
    yield from na_porta()
    porta, comecou = e["porta"], agora() - 1.0
    yield from ate(porta.mostra_a_dica, 45.0)
    conferir("aos 40 s, a dica acende", 37 < agora() - comecou < 43, round(agora() - comecou))
    foto("dica")
    yield from ate(porta.esta_aberta, 60.0)
    conferir("aos 90 s, abre sozinha, sem prêmio", porta.esta_aberta() and not porta.teve_premio() and 87 < agora() - comecou < 93, round(agora() - comecou))


def selos_dos_quatro():
    yield from na_porta(4)
    yield from quadros(1.0)
    conferir("todos na tela", not fora_da_tela(corpos()), fora_da_tela(corpos()))
    foto("quatro")
    yield from quadros(0.3)


def longe_no_vao():
    """A beirada pega também quem é jogado longe: o monge volta logo e o inimigo morre ali, valendo."""
    yield from na_torre()
    d, p = e["diretor"], e["long"]
    yield from ate(lambda: not d.esta_na_historia(), 45.0)
    passaram = []
    for eixo, _, _ in planta.BEIRADAS[:1] + planta.BEIRADAS[1:]:
        for lado in (-800, -1500, -2300):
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


def tempestade():
    """Os clarões vêm espaçados, cada um com no máximo duas batidas, e o céu acompanha."""
    yield from na_torre()
    t, picos, sobe, antes = do_mundo(unreal.PDSTempestade)[0], [], False, 0.0
    fim = agora() + 32.0
    while agora() < fim:
        c = t.get_clarao()
        if c > 0.1 and c > antes and not sobe:
            sobe = True
            picos.append(agora())
        elif c < antes:
            sobe = False
        antes = c
        yield
    por_segundo = max([sum(a <= b < a + 1.0 for b in picos) for a in picos] or [0])
    conferir("clareia, e nunca mais de duas vezes por segundo", len(picos) >= 2 and por_segundo <= 2, (len(picos), por_segundo))


def porta_fechada_dos_quatro():
    """Com a porta da arena fechada, ninguém luta do lado de fora, nem com os monges encostados nela."""
    yield from na_torre(4)
    d = e["diretor"]
    for a in do_mundo(unreal.PDSPortaDosSelos) + do_mundo(unreal.PDSSeloDaPorta):
        a.destroy_actor()
    yield from ir_para_a_luta(2)
    for n, q in enumerate(corpos()):
        por_no(q, 5300 - 90 * n, (0, 170, -150, 300)[n])
    fim = agora() + 20.0
    while not d.esta_trancada() and agora() < fim:
        yield from ir_no_caminho(e["long"], ONDE_[2] + 40, 0.25)
    yield from quadros(1.0)
    lajes = sorted(eixo_de(b) for b in do_mundo(unreal.PDSBarreira))
    comecou, fora, pior = agora(), {}, 0.0
    e["ate"] = agora() + 60.0
    while agora() - comecou < 32.0 and vivos():
        for q in corpos():
            if combate(q) and 0 < vida(q) < 60:
                combate(q).carregar_estado(100.0, 60, 0)
        yield from lutar_os_quatro(0.25)
        for i in vivos():
            quanto = max(lajes[0] - eixo_de(i), eixo_de(i) - lajes[1])
            if agora() - comecou > 9.0 and quanto > 40:
                fora[i.get_name()], pior = fora.get(i.get_name(), 0) + 1, max(pior, quanto)
    foto("porta_fechada")
    conferir("depois de fechada a porta, ninguém fica do lado de fora", len(lajes) == 2 and not fora, ([round(v) for v in lajes], fora, round(pior), round(agora() - comecou)))


def protegido():
    """O Feiticeiro de proteção erguida (só o Golpe Conjunto o derruba), ou None."""
    return next((i for i in vivos() if "Feiticeiro" in i.get_name() and combate(i).esta_protegido()), None)


def pedir_o_conjunto():
    """Espera o chi encher sozinho e aperta o poder, um só ou todos juntos, como manda a dica da tela."""
    grupo, fim = corpos(), agora() + 6.0
    while agora() < fim and not all(combate(q) and combate(q).get_chi() >= 100 and est(q) == "LIVRE" for q in grupo[:2]):
        yield
    for n in range(len(grupo)):
        apertar_de(n, "Especial")
    yield from quadros(2.0)


def inteira(quantos=1):
    """Do começo ao Feiticeiro, lutando e quebrando os selos. O robô só soca e não esquiva: a vida dele é reposta, e a do chefe, cortada no fim."""
    yield from na_torre(quantos)
    p, d, vistas, tranca, parado_em, do_chefe, conjuntos = e["long"], e["diretor"], {}, set(), (0.0, agora()), None, 0
    porta = e["porta"] = do_mundo(unreal.PDSPortaDosSelos)[0]
    comecou = agora()
    e["ate"] = agora() + 560.0
    while d.get_onda() < 4 and agora() - comecou < 500.0:
        n = d.get_onda()
        for q in corpos():
            if combate(q) and 0 < vida(q) < 50:
                combate(q).carregar_estado(90.0, 60, 0)
        if d.esta_trancada():
            tranca.add(n)
        nos_selos = porta.esta_acordada() and not porta.esta_aberta() and eixo_de(p) > planta.PORTA - 900
        if nos_selos and porta.get_selo_aceso() >= 0:
            k = porta.get_selo_aceso()
            yield from quebrar(k)
            log("selo %d aos %d s: agora %d, erros %d" % (k, agora() - comecou, porta.get_selo_aceso(), porta.get_erros()))
            if porta.esta_aberta():
                for i in vivos():
                    combate(i).carregar_estado(1.0, 0, 0)
        elif vivos():
            if n not in vistas:
                vistas[n] = [round(agora() - comecou), sorted(i.get_class().get_name()[3:-2] for i in vivos())]
                yield from quadros(1.2)
                foto("luta_%d" % (n + 1))
            chefe = [i for i in vivos() if "Feiticeiro" in i.get_name()]
            do_chefe = do_chefe or (agora() if chefe else None)
            if chefe and agora() - do_chefe > 20.0 and vida(chefe[0]) > 60:
                combate(chefe[0]).carregar_estado(60.0, 0, 0)
            if protegido():
                conjuntos += 1
                yield from pedir_o_conjunto()
            else:
                yield from (lutar_os_quatro(1.0) if quantos > 1 else lutar(1.0))
        elif quantos > 1:
            fim = agora() + 0.3
            while agora() < fim:
                for n_, q in enumerate(corpos()):
                    x, y = planta.no_mapa(eixo_de(q) + 250.0, (60, 190, 0, 300)[n_])
                    rumo = math.atan2(y - onde(q).y, x - onde(q).x) - math.radians(rumo_da_camera())
                    apertar_de(n_, "Mover", math.sin(rumo), math.cos(rumo))
                yield
        else:
            yield from ir_no_caminho(p, planta.FIM, 0.3)
        if abs(eixo_de(p) - parado_em[0]) > 60 or vivos() or d.esta_na_historia():
            parado_em = (eixo_de(p), agora())
        elif agora() - parado_em[1] > 20.0:
            conferir("o robô não empaca", False, (round(eixo_de(p)), n, d.esta_trancada(), len(todos()), porta.get_selo_aceso()))
            break
    log("lutas: %s; trancaram: %s; em %d s" % (vistas, sorted(tranca), agora() - comecou))
    conferir("as quatro lutas acontecem", len(vistas) >= 4, vistas)
    conferir("só tranca nos vitrais e no chefe", tranca <= {2, 3}, sorted(tranca))
    log("pedidos do Golpe Conjunto: %d" % conjuntos)
    conferir("a fase chega ao fim", d.get_onda() >= 4, (d.get_onda(), round(eixo_de(p)), len(vivos())))


def inteira_dos_quatro():
    yield from inteira(4)


def medida_dos_quatro():
    """Os vitrais e o Feiticeiro com quatro monges, com o tempo de cada quadro gravado. O robô fica quieto: ele roda na linha do jogo e, lutando, custa
    mais que o jogo inteiro (24 dos 28 ms, medido em 27/12/2026)."""
    yield from na_torre(4)
    do_mundo(unreal.PDSPortaDosSelos)[0].destroy_actor()
    for n in (2, 3):
        yield from ir_para_a_luta(n)
        for k, q in enumerate(corpos()):
            por_no(q, ONDE_[n] + 60 - 90 * k, (0, 170, -120, 90)[k])
        yield from ate(lambda: len(vivos()) >= (4 if n == 2 else 1), 12.0)
        yield from ate(lambda: not e["diretor"].esta_na_historia(), 20.0)
        for q in corpos():
            combate(q).carregar_estado(100.0, 60, 0)
        comando("CsvProfile Start")
        yield from quadros(9.0)
        comando("CsvProfile Stop")
        yield from quadros(2.0)
        conferir("na luta %d, os inimigos em campo" % (n + 1), len(vivos()) >= (4 if n == 2 else 1), len(vivos()))


PARTES.clear()
PARTES.update({"lugares": (lugares,), "selos": (selos,), "seloErrado": (selo_errado,), "seloDoTempo": (selo_do_tempo,), "selosDosQuatro": (selos_dos_quatro,), "longeNoVao": (longe_no_vao,),
               "tempestade": (tempestade,), "portaFechadaDosQuatro": (porta_fechada_dos_quatro,), "inteira": (inteira,), "inteiraDosQuatro": (inteira_dos_quatro,), "medidaDosQuatro": (medida_dos_quatro,)})
CONTROLES.clear()
CONTROLES.update({k: 4 if k.endswith("DosQuatro") else 1 for k in PARTES})

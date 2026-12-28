# PUNHOS DE SHAOLIN — a prova do caminho contínuo jogada sozinha (PC-99), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc12-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc99-no-play.py".
# -cenas diz a parte: sinos (errar, acertar e descer até o bambuzal, sozinho), tempo (ninguém toca: a dica e o portão que cede),
# quatro (os quatro monges na curva, e o tempo de quadro enquanto o bambuzal carrega) e luta1 a luta3 (as ondas lutadas de verdade: o
# sorteio muda a cada partida, por isso três).
import math
import sys

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc12-no-play.py", encoding="utf-8").read())
sys.path.insert(0, PASTA + "Tools/")
import planta_do_caminho as planta      # noqa: E402
CARTAO = "pc99"
CONTROLES.update(sinos=1, tempo=1, quatro=4)


def na_prova(quantos=1):
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    if monge() != "long":
        yield from tecla("direita")
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_ProvaDoCaminho")
    yield from esperar_mapa("L_ProvaDoCaminho")
    for j in range(1, quantos):
        apertar_de(j, "Entrar")
        yield from quadros(0.5)
    entrar_em_campo()
    e["portao"], e["ate"] = do_mundo(unreal.PDSPortaoDosSinos)[0], agora() + 400.0
    e["sinos"] = {s.get_editor_property("nota"): s for s in do_mundo(unreal.PDSSinoDoPortao)}
    conferir("um portão e três sinos", sorted(e["sinos"]) == [0, 1, 2], sorted(e["sinos"]))
    conferir("quem joga está em campo", len(corpos()) == quantos, len(corpos()))


def por_no(p, eixo, lado=0.0, giro=0.0):
    x, y = planta.no_mapa(eixo, lado)
    p.teleport(unreal.Vector(x, y, planta.altura(eixo) + ALTURA), unreal.Rotator(0, 0, planta.rumo(eixo) + giro))


def eixo_de(p):
    """Quanto este já andou: o ponto do caminho mais perto dele."""
    o = onde(p)
    return min(range(0, int(planta.FIM), 25), key=lambda k: math.dist(planta.no_mapa(k), (o.x, o.y)))


def mandam_seguir():
    return tela(unreal.PDSTelaDaLuta).get_editor_property("siga").get_visibility() == VISTO


def rumo_da_camera():
    return e["diretor"].get_editor_property("camera").get_world_rotation().yaw


def ir_no_caminho(p, ate_o_eixo, segundos, cada_quadro=lambda: None):
    """Anda com o analógico, que é medido pela câmera: também prova que "para a frente" segue a curva."""
    fim = agora() + segundos
    while agora() < fim and eixo_de(p) < ate_o_eixo:
        x, y = planta.no_mapa(eixo_de(p) + 250.0)
        rumo = math.atan2(y - onde(p).y, x - onde(p).x) - math.radians(rumo_da_camera())
        apertar_de(0, "Mover", math.sin(rumo), math.cos(rumo))
        cada_quadro()
        yield


def vencer_quem_veio():
    for _ in range(4):
        for i in vivos():
            yield from derrubar_aqui(i)
    yield from ate(lambda: not vivos(), 3.0)


def derrubar_aqui(i):
    """Quem entra pela beira ainda está fora do alcance do Long, que a arena segura: ele é que vem para a frente do Long."""
    p = e["long"]
    combate(p).restaurar()
    yield from esperar_livre(p)
    if not combate(i).esta_vivo():
        return
    o = onde(p)
    for giro in (0, 180, 90, -90):
        dx, dy = 110 * math.cos(math.radians(giro)), 110 * math.sin(math.radians(giro))
        if i.teleport(unreal.Vector(o.x + dx, o.y + dy, o.z + 8), unreal.Rotator(0, 0, giro + 180)):
            p.set_actor_rotation(unreal.Rotator(0, 0, giro), False)
            break
    yield
    combate(i).carregar_estado(1.0, 0, 0)
    combate(p).iniciar_golpe("soco1")
    yield from ate(lambda: not combate(i).esta_vivo(), 1.0)


def primeira_onda():
    d = e["diretor"]
    por_no(e["long"], 1262)
    yield from ate(lambda: len(vivos()) >= 3, 12.0)
    conferir("a primeira onda tranca no pátio", d.esta_trancada() and len(vivos()) >= 3, len(vivos()))
    lugares = [(round(onde(i).x), round(onde(i).z)) for i in vivos()]
    conferir("todos nascem no chão, longe do portão", all(x < planta.PORTAO - 150 and z < 160 for x, z in lugares), lugares)
    conferir("com luta, o portão dorme", not e["portao"].esta_acordado(), e["portao"].esta_acordado())
    dormir()
    yield from vencer_quem_veio()
    yield from ate(lambda: not d.esta_trancada(), 8.0)
    conferir("vencida, a arena abre", not d.esta_trancada(), d.esta_trancada())


def tocar(nota):
    """De frente para o sino, um soco de verdade."""
    p = e["long"]
    yield from esperar_livre(p)
    eixo = [s for s in planta.SINOS if s[0] == nota][0][1]
    por_no(p, eixo, planta.LADO_DO_SINO + 95, -90)
    yield from quadros(0.15)
    apertar("Soco")
    yield from quadros(0.7)


def sinos():
    yield from na_prova()
    portao, d, p = e["portao"], e["diretor"], e["long"]
    foto("patio")
    yield from primeira_onda()
    por_no(p, 2000)
    yield from ate(portao.esta_acordado, 2.0)
    conferir("vencida a luta, o portão acorda", portao.esta_acordado(), portao.esta_acordado())
    yield from quadros(2.5)
    virou = rumo_da_camera() + 90.0
    por_no(p, 2550)
    yield from quadros(2.5)
    virou = rumo_da_camera() + 90.0
    conferir("a câmera vira para mostrar o portão", 25 < virou < 60, round(virou))
    foto("portao")
    yield from quadros(0.3)
    conferir("com o portão fechado, a tela não manda seguir", not mandam_seguir(), mandam_seguir())

    yield from tocar(0)
    conferir("o grave é o primeiro", portao.get_passo() == 1, portao.get_passo())
    apertar("Soco")
    yield from quadros(0.7)
    conferir("bater nele de novo não estraga", (portao.get_passo(), portao.get_erros()) == (1, 0), (portao.get_passo(), portao.get_erros()))
    yield from tocar(2)
    conferir("o agudo fora da hora recomeça a melodia", (portao.get_passo(), portao.get_erros()) == (0, 1), (portao.get_passo(), portao.get_erros()))
    yield from ate(lambda: len(vivos()) == 2, 3.0)
    conferir("e chama dois Sombras", len(vivos()) == 2, len(vivos()))
    conferir("sem trancar a arena", not d.esta_trancada(), d.esta_trancada())
    dormir()
    yield from vencer_quem_veio()
    yield from quadros(1.3)
    for n in range(3):
        yield from tocar(n)
        if n < 2:
            conferir("certo: %d" % (n + 1), portao.get_passo() == n + 1, portao.get_passo())
    conferir("na ordem, abre com prêmio", portao.esta_aberto() and portao.teve_premio(), (portao.esta_aberto(), portao.teve_premio()))
    yield from ate(portao.lugar_seguinte_pronto, 20.0)
    conferir("o bambuzal carregou", portao.lugar_seguinte_pronto(), portao.lugar_seguinte_pronto())
    yield from ate(portao.da_passagem, 5.0)
    conferir("as folhas abriram", portao.da_passagem(), portao.da_passagem())
    foto("aberto")
    yield from quadros(0.1)
    conferir("aberto, manda", mandam_seguir(), mandam_seguir())
    itens = len(do_mundo(unreal.PDSItem))
    conferir("o pergaminho está no chão", itens >= 1, itens)
    yield from quadros(0.3)

    # A descida, no analógico.
    por_no(p, 2800, 60)
    yield from quadros(1.5)         # o teleporte: a câmera leva uns quadros para chegar
    vistos = []

    def olhar():
        vistos.append((eixo_de(p), onde(p).z - planta.altura(eixo_de(p)), fora_da_tela([p])))
        if len(vistos) in (330, 520, 700):
            foto("descida")
    yield from ir_no_caminho(p, 6500, 26.0, olhar)
    conferir("andando, chega ao pé da escada", eixo_de(p) >= 6450, eixo_de(p))
    pior = max(abs(z - 92) for _, z, _ in vistos)
    conferir("sempre com o pé no degrau", pior < 45, round(pior))
    fora = [k for k, _, f in vistos if f]
    conferir("sempre na tela", not fora, fora[:3])
    yield from ir_no_caminho(p, 8220, 8.0)
    yield from ate(lambda: len(vivos()) >= 3, 8.0)
    conferir("no bambuzal, a segunda onda tranca", d.esta_trancada() and len(vivos()) >= 3, len(vivos()))
    yield from quadros(2.0)
    rumo = (rumo_da_camera() + 360) % 360
    conferir("e a câmera volta a ser de lado, um quarto de volta depois", abs(rumo - 180) < 6, round(rumo))
    alturas = [round(onde(i).z - planta.BAIXO) for i in vivos()]
    conferir("os lobos nascem no chão da mata", all(0 < z < 160 for z in alturas), alturas)
    foto("bambuzal")
    dormir()
    yield from vencer_quem_veio()
    yield from ate(lambda: not d.esta_trancada(), 8.0)
    conferir("vencida, o caminho segue", not d.esta_trancada(), d.esta_trancada())


def tempo():
    yield from na_prova()
    portao, p = e["portao"], e["long"]
    yield from primeira_onda()
    por_no(p, 2000)
    yield from ate(portao.esta_acordado, 2.0)
    comecou = agora()
    yield from ate(lambda: portao.get_sino_da_dica() >= 0, 60.0)
    conferir("aos 40 s, a dica acende no grave", (portao.get_sino_da_dica(), 38 < agora() - comecou < 42) == (0, True), round(agora() - comecou, 1))
    yield from quadros(0.5)
    foto("dica")
    yield from ate(portao.esta_aberto, 60.0)
    conferir("aos 90 s, abre sozinho e sem prêmio", (87 < agora() - comecou < 92, portao.teve_premio()) == (True, False), round(agora() - comecou, 1))
    yield from ate(portao.da_passagem, 6.0)
    conferir("e dá passagem", portao.da_passagem(), portao.da_passagem())


def escondidos(quem):
    """Quem está atrás de um poste do portão ou de uma folha que ficou em pé. Nada disso tem colisão: a conta é na planta, vista de cima."""
    olho = e["diretor"].get_editor_property("camera").get_world_location()
    tapam = [((planta.PORTAO, y - r), (planta.PORTAO, y + r)) for y, r in ((280, 27), (513, 21))]
    if e["portao"].get_editor_property("folha_direita").get_editor_property("relative_location").z > -250:
        tapam.append(((planta.PORTAO, -240), (planta.PORTAO, 240)))

    def lado(a, b, c):
        return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])

    def cruza(a, b, c, d):
        return lado(a, b, c) * lado(a, b, d) < 0 and lado(c, d, a) * lado(c, d, b) < 0
    return [c.get_name() for c in quem if any(cruza((olho.x, olho.y), (onde(c).x, onde(c).y), *s) for s in tapam)]


def quatro():
    yield from na_prova(4)
    portao, d = e["portao"], e["diretor"]
    yield from primeira_onda()
    for linha in ("r.VSync 0", "t.MaxFPS 0"):
        comando(linha)
    # Longe do portão, para assentar; a medida pega a chegada, que é quando o bambuzal começa a carregar.
    for n, c in enumerate(corpos()):
        por_no(c, 2150 + 70 * n, -150 + 100 * n)
    comando("CsvProfile Start")
    yield from ate(portao.lugar_seguinte_pronto, 25.0)
    conferir("o bambuzal carregou", portao.lugar_seguinte_pronto(), portao.lugar_seguinte_pronto())
    yield from quadros(3.0)
    comando("CsvProfile Stop")
    for n in range(3):
        yield from tocar(n)
    yield from ate(portao.da_passagem, 6.0)
    conferir("aberto", portao.da_passagem(), portao.da_passagem())
    fora, tapados = set(), set()
    for eixo in range(2900, 7400, 350):
        for n, c in enumerate(corpos()):
            por_no(c, eixo + 160 * n, (-260, 220, -60, 330)[n])
        yield from quadros(1.3)
        for quem in fora_da_tela(corpos()):
            fora.add((eixo, quem))
    # A passagem: o grupo junto, de palmo em palmo.
    for eixo in range(2900, 3700, 100):
        for n, c in enumerate(corpos()):
            por_no(c, eixo + 70 * n, (-120, 110, -30, 170)[n])
        yield from quadros(1.0)
        if eixo == 3200:
            foto("passagem")
            yield from quadros(0.2)
        some = escondidos(corpos())
        if len(some) > 2:           # um poste tapa um ou dois por um instante, com a câmera do passeio; o grupo não pode sumir
            tapados.add((eixo, len(some)))
    conferir("na curva inteira, os quatro na tela", not fora, sorted(fora)[:6])
    conferir("e o portão nunca tapa três ou mais", not tapados, sorted(tapados))


def vivos():
    """Um corpo que está saindo do mapa ainda aparece na lista, já sem o combate."""
    return [i for i in do_mundo(unreal.PDSInimigo) if combate(i) and combate(i).esta_vivo()]


def ir_ate(eixo, lado, segundos=6.0):
    """Anda até um ponto do caminho, no analógico."""
    p, fim, alvo = e["long"], agora() + segundos, planta.no_mapa(eixo, lado)
    while agora() < fim and math.dist(alvo, (onde(p).x, onde(p).y)) > 45:
        rumo = math.atan2(alvo[1] - onde(p).y, alvo[0] - onde(p).x) - math.radians(rumo_da_camera())
        apertar_de(0, "Mover", math.sin(rumo), math.cos(rumo))
        yield


def lutar(segundos):
    """O Long vai ao mais perto e bate, até não sobrar ninguém."""
    p, fim, n = e["long"], agora() + segundos, 0
    while agora() < fim and vivos():
        if vida(p) < 45:
            combate(p).carregar_estado(80.0, 60, 0)
        i = min(vivos(), key=lambda q: distancia(p, q))
        rumo = math.atan2(onde(i).y - onde(p).y, onde(i).x - onde(p).x) - math.radians(rumo_da_camera())
        if distancia(p, i) > 125:
            apertar_de(0, "Mover", math.sin(rumo), math.cos(rumo))
        else:
            apertar_de(0, "Mover", 0.3 * math.sin(rumo), 0.3 * math.cos(rumo))
            n += 1
            if n % 16 == 0:
                apertar("Chute" if n % 80 == 0 else "Soco")
        yield
    yield from quadros(0.8)


def beirada():
    """No limite aberto da arena do bambuzal: o lobo que morde e recua não fica além dele, onde o monge não chega."""
    yield from na_prova()
    p, d, portao = e["long"], e["diretor"], e["portao"]
    yield from primeira_onda()
    por_no(p, 2500)
    yield from ate(portao.esta_acordado, 3.0)
    for n in range(3):
        yield from tocar(n)
    yield from ate(portao.da_passagem, 15.0)
    por_no(p, 7900)
    yield from ir_no_caminho(p, 8220, 6.0)
    lobos_ = lambda: [i for i in vivos() if "LoboRaiz" in i.get_name()]      # os do Pátio, que ficaram para trás, não contam
    yield from ate(lambda: len(lobos_()) >= 3, 6.0)
    lobo_, *outros = lobos_()
    for i in outros:
        i.destroy_actor()
    lobo_.set_editor_property("ia_ligada", False)
    a, b = planta.no_mapa(8220, 0), planta.no_mapa(8320, 0)
    rumo = unreal.Vector(b[0] - a[0], b[1] - a[1], 0).normal()
    no_rumo = lambda q: onde(q).x * rumo.x + onde(q).y * rumo.y
    fim, parado, era = agora() + 15.0, 0, 0.0
    while agora() < fim and parado < 20:         # anda até o limite segurar
        p.add_movement_input(rumo, 1.0)
        yield
        parado, era = parado + 1 if abs(no_rumo(p) - era) < 0.5 else 0, no_rumo(p)
    limite = no_rumo(p)
    la = onde(p) + rumo * 140.0
    lobo_.teleport(unreal.Vector(la.x, la.y, la.z + 10.0), unreal.Rotator(0, 0, 0))
    lobo_.set_editor_property("ia_ligada", True)
    alem, fim = [], agora() + 14.0
    while agora() < fim:
        yield
        if vida(p) < 50:
            combate(p).carregar_estado(80.0, 60, 0)
        if est(lobo_) == "LIVRE":
            alem.append(no_rumo(lobo_) - limite)
    alem.sort()
    conferir("a arena segue trancada e o Long no limite dela", d.esta_trancada() and parado >= 20, round(limite))
    conferir("o lobo que recua não fica onde o monge não chega", len(alem) > 100 and -400.0 < alem[-1] < 200.0, (len(alem), round(alem[-1])))


def de_verdade():
    """As duas ondas com o clã pensando e o Long andando até eles: ninguém pode ficar onde não se chega, com a arena trancada."""
    yield from na_prova()
    p, d, portao = e["long"], e["diretor"], e["portao"]
    yield from ir_ate(1270, 0, 8.0)
    yield from ate(lambda: len(vivos()) >= 3, 5.0)
    yield from lutar(60.0)
    conferir("a onda do pátio se vence lutando", not vivos() and not d.esta_trancada(),
             [(i.get_name(), round(onde(i).x), round(onde(i).y), round(onde(i).z)) for i in vivos()])
    por_no(p, 2500)
    yield from ate(portao.esta_acordado, 3.0)
    for n in range(3):
        yield from tocar(n)
    yield from ate(portao.da_passagem, 15.0)
    por_no(p, 7900)
    yield from ir_no_caminho(p, 8220, 6.0)
    yield from ate(lambda: len(vivos()) >= 3, 6.0)
    yield from lutar(100.0)       # três lobos juntos não dão folga a um robô que não esquiva
    conferir("a do bambuzal também", not vivos() and not d.esta_trancada(),
             [(i.get_name(), round(onde(i).x), round(onde(i).y), round(onde(i).z)) for i in vivos()])


def arremesso():
    """O corpo jogado também toca: um Sombra agarrado e atirado no sino grave."""
    yield from na_prova()
    p, portao = e["long"], e["portao"]
    yield from primeira_onda()
    grave = [s for s in planta.SINOS if s[0] == 0][0][1]
    por_no(p, grave, 60, -90)
    yield from ate(portao.esta_acordado, 3.0)
    e["diretor"].chamar_reforco("sombra", 1)
    yield from ate(lambda: bool(vivos()), 3.0)
    s = vivos()[0]
    dormir()
    yield from esperar_livre(p)
    por_no(p, grave, 60, -90)
    s.teleport(unreal.Vector(grave, -35, ALTURA), unreal.Rotator(0, 0, 90))
    yield from quadros(0.3)
    apertar("Agarrar")
    yield from quadros(0.3)
    conferir("agarrou, e o sino ainda não tocou", est(s) == "AGARRADO" and portao.get_passo() == 0, (est(s), portao.get_passo()))
    apertar("Soco")
    yield from ate(lambda: portao.get_passo() == 1, 2.0)
    conferir("o corpo jogado toca o sino", portao.get_passo() == 1, (portao.get_passo(), round(onde(s).y)))


CONTROLES.update(arremesso=1)
CONTROLES.update(luta1=1, luta2=1, luta3=1)
PARTES = {"beirada": (beirada,), "sinos": (sinos,), "tempo": (tempo,), "quatro": (quatro,), "arremesso": (arremesso,), "luta1": (de_verdade,), "luta2": (de_verdade,), "luta3": (de_verdade,)}

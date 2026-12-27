# PUNHOS DE SHAOLIN — o Bambuzal da Névoa jogado sozinho (PC-83), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc99-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc83-no-play.py".
# -cenas diz a parte: chao (o terreno e as armadilhas no lugar), ondas (as cinco, uma a uma, e o fim só depois da Grão-Presa), andar (o caminho
# inteiro no analógico), quatro (a onda maior com quatro monges e o tempo de quadro) e luta1 a luta3 (a fase inteira lutada de verdade).
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc99-no-play.py", encoding="utf-8").read())
import planta_da_floresta as planta      # noqa: E402
CARTAO = "pc83"
CONTROLES.clear()
CONTROLES.update(chao=1, ondas=1, andar=1, quatro=4, luta1=1, luta2=1, luta3=1)
ONDAS = [(1125, {"BP_LoboRaiz": 3}), (2750, {"BP_Sombra": 2, "BP_Arqueiro": 1}), (4500, {"BP_LoboRaiz": 2, "BP_Garra": 1, "BP_Arqueiro": 1}),
         (6250, {"BP_Bruto": 1, "BP_Sombra": 2}), (8000, {"BP_LoboRaiz": 2, "BP_GraoPresa": 1})]


def por_no(p, eixo, lado=0.0, giro=0.0):
    x, y = planta.no_mapa(eixo, lado)
    p.teleport(unreal.Vector(x, y, planta.chao(eixo, lado) + ALTURA), unreal.Rotator(0, 0, planta.rumo(eixo) + giro))


def na_floresta(quantos=1):
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    if monge() != "long":
        yield from tecla("direita")
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Fase2_Floresta")
    yield from esperar_mapa("L_Fase2_Floresta")
    for j in range(1, quantos):
        apertar_de(j, "Entrar")
        yield from quadros(0.5)
    entrar_em_campo()
    e["ate"] = agora() + 700.0
    conferir("quem joga está em campo", len(corpos()) == quantos, len(corpos()))


def piso_em(eixo, lado):
    x, y = planta.no_mapa(eixo, lado)
    z = planta.altura(eixo)
    bateu = unreal.SystemLibrary.line_trace_single(mundo_do_jogo(), unreal.Vector(x, y, z + 180), unreal.Vector(x, y, z - 300), unreal.TraceTypeQuery.ECC_VISIBILITY
                                                   if hasattr(unreal.TraceTypeQuery, "ECC_VISIBILITY") else unreal.TraceTypeQuery.TRACE_TYPE_QUERY1,
                                                   False, corpos(), unreal.DrawDebugTrace.NONE, True)
    return (bateu.to_tuple()[4].z, bateu.to_tuple()[9].get_actor_label() if hasattr(bateu.to_tuple()[9], 'get_actor_label') else str(bateu.to_tuple()[9])) if bateu else (None, '')


def chao():
    yield from na_floresta()
    ruins = []
    for eixo in range(0, 10001, 125):
        for lado in (-440, -220, 0, 220, 440):
            z, quem = piso_em(eixo, lado)
            if z is None or abs(z - planta.chao(eixo, lado)) > 6:
                ruins.append((eixo, lado, z and round(z - planta.chao(eixo, lado)), quem))
    conferir("o chão está onde a planta diz, de ponta a ponta", not ruins, (len(ruins), ruins[:6]))
    armadilhas = do_mundo(unreal.PDSArmadilhaDoCenario)
    conferir("as armadilhas da planta", len(armadilhas) == len(planta.ARMADILHAS), len(armadilhas))
    for eixo in (100, 1900, 3150, 4600, 5500, 7300, 9500):
        por_no(e["long"], eixo)
        yield from quadros(2.2)
        foto("lugar_%d" % eixo)
        yield from quadros(0.4)
        if vivos():
            yield from vencer_quem_veio()


def quem_veio():
    conta = {}
    for i in vivos():
        nome = i.get_class().get_name().replace("_C", "")
        conta[nome] = conta.get(nome, 0) + 1
    return conta


def concluiu():
    e["concluiu"] += 1


def ondas():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    e["concluiu"] = 0
    d.ao_fase_concluida.add_callable(concluiu)
    for n, (onde_, quem) in enumerate(ONDAS):
        por_no(p, onde_ - 60)
        yield from quadros(1.2)
        conferir("onda %d: antes dela, o caminho está livre" % (n + 1), not d.esta_trancada() and not vivos(), (d.esta_trancada(), quem_veio()))
        por_no(p, onde_ + 20)
        yield from ate(lambda: len(vivos()) >= sum(quem.values()), 14.0)
        conferir("onda %d: tranca, e vem quem a tabela diz" % (n + 1), d.esta_trancada() and quem_veio() == quem, quem_veio())
        dormir()
        yield from quadros(1.6)
        alturas = []
        for i in vivos():
            k = eixo_de(i)
            alturas.append(round(onde(i).z - planta.altura(k)))
        conferir("onda %d: todos no chão" % (n + 1), all(20 < z < 190 for z in alturas), alturas)
        fora = fora_da_tela([p])
        conferir("onda %d: o monge na tela" % (n + 1), not fora, fora)
        foto("onda_%d" % (n + 1))
        yield from quadros(0.3)
        for _ in range(12):
            if not vivos():
                break
            yield from vencer_quem_veio()
        if n < 4:
            yield from ate(lambda: not d.esta_trancada(), 8.0)
            conferir("onda %d: vencida, abre" % (n + 1), not d.esta_trancada(), (d.esta_trancada(), quem_veio()))
    yield from ate(lambda: not d.esta_trancada(), 12.0)
    conferir("a Grão-Presa caiu e a fase ainda não acabou", e["concluiu"] == 0, e["concluiu"])
    yield from ir_no_caminho(p, 9300, 9.0)
    foto("caverna")
    yield from ir_no_caminho(p, 9990, 9.0)
    yield from ate(lambda: e["concluiu"], 4.0)
    conferir("na boca da caverna, a fase conclui", e["concluiu"] == 1, (e["concluiu"], eixo_de(p)))


def andar():
    """O caminho inteiro a pé, com cada onda vencida num sopro: o pé no chão e o monge na tela, sempre."""
    yield from na_floresta()
    p, vistos = e["long"], []

    def olhar():
        k = eixo_de(p)
        vistos.append((k, onde(p).z - planta.altura(k), bool(fora_da_tela([p]))))
    fim = agora() + 110.0
    while eixo_de(p) < 9000 and agora() < fim:
        yield from ir_no_caminho(p, 9000, 1.0, olhar)
        if e["diretor"].esta_trancada():
            yield from ate(lambda: bool(vivos()), 5.0)
            yield from vencer_quem_veio()
    conferir("a pé, chega ao fim", eixo_de(p) >= 8950, eixo_de(p))
    alto = [(k, round(z)) for k, z, _ in vistos if not 55 < z < 125]
    conferir("sempre com o pé no chão", not alto, (len(alto), alto[:5]))
    conferir("sempre na tela", not [k for k, _, f in vistos if f], [k for k, _, f in vistos if f][:4])


def quatro():
    yield from na_floresta(4)
    d = e["diretor"]
    for linha in ("r.VSync 0", "t.MaxFPS 0"):
        comando(linha)
    for n, c in enumerate(corpos()):
        por_no(c, 4350 + 60 * n, -230 + 150 * n)
    yield from ate(lambda: len(vivos()) >= 6, 14.0)
    conferir("com quatro, vêm sete", len(vivos()) >= 6, quem_veio())
    comando("CsvProfile Start")
    yield from lutar_os_quatro(22.0)
    comando("CsvProfile Stop")
    foto("quatro")
    yield from quadros(0.4)
    conferir("os quatro na tela", not fora_da_tela(corpos()), fora_da_tela(corpos()))


def lutar_os_quatro(segundos):
    fim, k = agora() + segundos, 0
    while agora() < fim and vivos():
        k += 1
        for n, c in enumerate(corpos()):
            i = min(vivos(), key=lambda q: distancia(c, q), default=None)
            if not i or not combate(c):
                break
            if vida(c) < 45:
                combate(c).carregar_estado(80.0, 60, 0)
            forca = 1.0 if distancia(c, i) > 125 else 0.3
            rumo = math.atan2(onde(i).y - onde(c).y, onde(i).x - onde(c).x) - math.radians(rumo_da_camera())
            apertar_de(n, "Mover", forca * math.sin(rumo), forca * math.cos(rumo))
            if forca < 1 and k % 16 == 4 * n:
                apertar_de(n, "Chute" if k % 80 == 4 * n else "Soco")
        yield


def de_verdade():
    """A fase inteira com o clã pensando: nenhuma onda pode ficar presa, e o tempo de cada uma diz o ritmo."""
    yield from na_floresta()
    p, d, tempos, comecou = e["long"], e["diretor"], [], agora()
    for n, (onde_, quem) in enumerate(ONDAS):
        andou = agora()
        yield from ir_no_caminho(p, onde_ + 30, 14.0)
        yield from ate(lambda: len(vivos()) >= sum(quem.values()), 14.0)
        chegou = agora()
        yield from lutar(75.0 if n < 4 else 150.0)
        tempos.append((round(chegou - andou, 1), round(agora() - chegou, 1)))
        yield from ate(lambda: not d.esta_trancada(), 12.0)      # a queda do chefe tem câmera lenta antes de abrir
        conferir("a onda %d se vence lutando" % (n + 1), not vivos() and not d.esta_trancada(),
                 [(i.get_name(), round(vida(i)), eixo_de(i), round(onde(i).z - planta.altura(eixo_de(i)))) for i in vivos()])
        if vivos():
            return
    log("RITMO (andando, lutando), por onda: %s; ao todo %.0f s" % (tempos, agora() - comecou))


PARTES = {"chao": (chao,), "ondas": (ondas,), "andar": (andar,), "quatro": (quatro,), "luta1": (de_verdade,), "luta2": (de_verdade,), "luta3": (de_verdade,)}

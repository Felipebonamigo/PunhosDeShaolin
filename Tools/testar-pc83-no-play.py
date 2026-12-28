# PUNHOS DE SHAOLIN — o Bambuzal da Névoa jogado sozinho (PC-83), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc99-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc83-no-play.py".
# -cenas diz a parte: chao (o terreno e as armadilhas no lugar), andar (o caminho inteiro no analógico) e quatro (o cerco com quatro monges e o
# tempo de quadro). As lutas da fase, no formato do caminho vivo, são do Tools/testar-pc105-no-play.py.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc99-no-play.py", encoding="utf-8").read())
import planta_da_floresta as planta      # noqa: E402
CARTAO = "pc83"
CONTROLES.clear()
CONTROLES.update(chao=1, andar=1, quatro=4)


todos = vivos


def vivos():
    """Só quem já notou o grupo: os que ainda comem, conversam ou vigiam mais adiante não são desta luta."""
    return [i for i in todos() if not i.esta_distraido()]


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
    mastros = [p["onde"] for p in planta.PECAS if p["nome"] == "SM_Mastro"]
    soltas = [p["onde"] for p in planta.PECAS if p["nome"] == "SM_Estandarte"
              and not any(abs(p["onde"][2] - m[2] - 434) < 5 and abs(p["onde"][0] - m[0]) + abs(p["onde"][1] - m[1]) < 20 for m in mastros)]
    conferir("toda bandeira pende do alto de um mastro", mastros and not soltas, soltas)
    armadilhas = do_mundo(unreal.PDSArmadilhaDoCenario)
    conferir("as armadilhas da planta", len(armadilhas) == len(planta.ARMADILHAS) + sum(len(x[6]) for x in planta.TENDAS), len(armadilhas))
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


def andar():
    """O caminho inteiro a pé, com cada onda vencida num sopro: o pé no chão e o monge na tela, sempre."""
    yield from na_floresta()
    p, vistos = e["long"], []

    def olhar():
        k = eixo_de(p)
        # Quem é lançado por um golpe sai do chão: a altura só vale com o monge de pé.
        vistos.append((k, onde(p).z - planta.altura(k) if est(p) == "LIVRE" else 90.0, bool(fora_da_tela([p]))))
    fim = agora() + 260.0      # a névoa das três trilhas (PC-101) só se abre sozinha aos 90 s
    while eixo_de(p) < 9000 and agora() < fim:
        yield from ir_no_caminho(p, 9000, 1.0, olhar)
        if e["diretor"].esta_trancada() or vivos():
            yield from ate(lambda: bool(vivos()), 5.0)
            yield from vencer_quem_veio()
    conferir("a pé, chega ao fim", eixo_de(p) >= 8950, eixo_de(p))
    alto = [(k, round(z)) for k, z, _ in vistos if not 55 < z < 125]
    conferir("sempre com o pé no chão", not alto, (len(alto), alto[:5]))
    # A trilha errada devolve o monge ao começo dela num salto: a câmera tem meio segundo para alcançar.
    seguidos, pior = 0, (0, 0)
    for k, _, f in vistos:
        seguidos = seguidos + 1 if f else 0
        pior = max(pior, (seguidos, k))
    conferir("nunca fora da tela por mais de meio segundo", pior[0] <= 30, pior)


def quatro():
    yield from na_floresta(4)
    d = e["diretor"]
    for linha in ("r.VSync 0", "t.MaxFPS 0"):
        comando(linha)
    # Pelo chão, até a emboscada e o cerco: os lobos e os guardas ficam para trás e desistem.
    for eixo in (3300, 4000, 4650):
        for n, c in enumerate(corpos()):
            por_no(c, eixo + 40 * n, -230 + 150 * n)
        yield from quadros(1.0)
        dormir()
        if not d.esta_trancada():
            yield from vencer_quem_veio()
    for i in vivos():
        i.set_editor_property("ia_ligada", True)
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


PARTES = {"chao": (chao,), "andar": (andar,), "quatro": (quatro,)}

# PUNHOS DE SHAOLIN — o Pátio do Templo no ritmo do caminho vivo, jogado sozinho (PC-100), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc105-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc100-no-play.py".
# -cenas diz a parte: guardas (a ronda que não olha), telhado (a emboscada ao lado do sino), aviso (a Garra corre e volta com o Quebra-Portão),
# calado (derrubada antes, ela não volta), vigas (o fogo fecha e abre a arena), falasDoPatio (as conversas e o sino errado), inteira, emenda e emendaDosQuatro
# (do Pátio ao Bambuzal sem carregar mapa), e as metades com um (umA, umB) e com quatro (quatroNoPatioA, quatroNoPatioB).
import types

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc105-no-play.py", encoding="utf-8").read())
CARTAO = "pc100"
# A planta do Pátio é uma reta; só o fim sobe, para o terraço.
planta = types.SimpleNamespace(FIM=9000, no_mapa=lambda eixo, lado=0.0: (float(eixo), float(lado)), rumo=lambda eixo: 0.0,
                               altura=lambda eixo: 120.0 if eixo > 8400 else 0.0, chao=lambda eixo, lado=0.0: 120.0 if eixo > 8400 else 0.0)
LUTAS = [linha for linha in csv.DictReader(open(PASTA + "Data/Ondas.csv", encoding="utf-8")) if linha["Fase"] == "1"]
ONDE_ = [float(l["Distancia"]) for l in LUTAS]
QUANTAS, TRANCAM, FIM, CHEGADA = 5, (3, 4), 8990, "o terraço"


def na_floresta(quantos=1):
    """O mesmo nome do teste do Bambuzal, para as partes de lá servirem aqui; a cena 1.1 passa antes de tudo."""
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    if monge() != "long":
        yield from tecla("direita")
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Fase1_Patio")
    yield from esperar_mapa("L_Fase1_Patio")
    for j in range(1, quantos):
        apertar_de(j, "Entrar")
        yield from quadros(0.5)
    entrar_em_campo()
    e["ate"] = agora() + 700.0
    yield from ate(lambda: not e["diretor"].esta_na_historia(), 45.0)
    conferir("quem joga está em campo", len(corpos()) == quantos and not e["diretor"].esta_na_historia(), len(corpos()))


def nomes():
    return sorted(i.get_class().get_name()[3:-2] for i in vivos())


def guardas():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    por_no(p, 600)          # a 7 m: na ronda, de frente, eles enxergam a 6,2 m
    yield from quadros(1.5)
    conferir("dois guardas de ronda", len([i for i in quietos_agora() if eixo_de(i) < 1700]) == 2, [eixo_de(i) for i in quietos_agora()])
    foto("ronda")
    yield from quadros(2.0)
    conferir("a 7 m, ainda não viram", not vivos(), quem_veio())
    yield from ir_no_caminho(p, 1300, 3.0)
    yield from ate(lambda: len(vivos()) == 2, 3.0)
    conferir("encostando, os dois notam, sem trancar", len(vivos()) == 2 and d.esta_na_luta_solta() and not d.esta_trancada(), quem_veio())
    yield from lutar(45.0)
    yield from ate(lambda: d.get_onda() == 1, 2.0)
    conferir("vencidos", d.get_onda() == 1, d.get_onda())


def telhado():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    yield from ir_para_a_luta(1)
    por_no(p, ONDE_[1] - 120)
    yield from quadros(1.0)
    conferir("antes, o pátio parece vazio", not vivos(), quem_veio())
    yield from ir_no_caminho(p, ONDE_[1] + 20, 3.0)
    yield from ate(lambda: len(vivos()) == 3, 2.0)
    altos = [round(onde(i).z) for i in vivos()]
    yield from quadros(0.4)
    foto("telhado")
    conferir("três Sombras saltam do alto", len(altos) == 3 and max(altos) > 250, altos)
    yield from ate(lambda: all(onde(i).z < 150 for i in vivos()), 4.0)
    conferir("caem dentro do pátio, sem trancar", all(abs(onde(i).y) < 470 for i in vivos()) and not d.esta_trancada(), [round(onde(i).y) for i in vivos()])


def ate_o_aviso():
    yield from na_floresta()
    yield from ir_para_a_luta(2)
    por_no(e["long"], 3150)
    yield from quadros(0.8)
    garras = [i for i in quietos_agora() if "Garra" in i.get_name()]
    conferir("uma Garra só, olhando para cá", len(garras) == 1, len(garras))
    return garras[0]


def aviso():
    garra = yield from ate_o_aviso()
    d, p = e["diretor"], e["long"]
    yield from ir_no_caminho(p, 3330, 2.0)
    yield from ate(garra.esta_fugindo, 2.0)
    conferir("ela vê o grupo e não ataca: foge", garra.esta_fugindo(), eixo_de(garra))
    foto("fuga")
    antes = eixo_de(garra)
    yield from quadros(1.6)
    foto("fugindo")
    conferir("correndo para dentro do templo", eixo_de(garra) > antes + 250, (antes, eixo_de(garra)))
    yield from ate(lambda: not unreal.SystemLibrary.is_valid(garra), 9.0)
    conferir("some longe da vista, e a luta dela acaba", not vivos() and d.get_onda() == 3, (quem_veio(), d.get_onda()))
    por_no(p, ONDE_[3] + 20)
    yield from ate(lambda: len(vivos()) == 4, 4.0)
    conferir("avisado, o Quebra-Portão vem com ela e duas Sombras", nomes() == ["Bruto", "Garra", "Sombra", "Sombra"], nomes())
    chefe = d.get_chefe_menor()
    conferir("com o nome dele", bool(chefe) and "PORT" in str(chefe.get_nome_na_tela()).upper(), chefe and str(chefe.get_nome_na_tela()))


def calado():
    garra = yield from ate_o_aviso()
    d, p = e["diretor"], e["long"]
    yield from ir_no_caminho(p, 3330, 2.0)
    yield from ate(garra.esta_fugindo, 2.0)
    o = onde(garra)
    p.teleport(unreal.Vector(o.x - 110, o.y, o.z), unreal.Rotator(0, 0, 0))
    combate(garra).carregar_estado(1.0, 0, 0)
    combate(p).iniciar_golpe("soco1")
    yield from ate(lambda: not vivos(), 2.0)
    conferir("alcançada no susto, cai", not vivos(), quem_veio())
    yield from quadros(1.0)
    por_no(p, ONDE_[3] + 20)
    yield from ate(lambda: len(vivos()) >= 3, 4.0)
    yield from quadros(1.0)
    conferir("sem o aviso, o Quebra-Portão vem sem a Garra", nomes() == ["Bruto", "Sombra", "Sombra"], nomes())


def vigas():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    yield from ir_para_a_luta(3)
    por_no(p, ONDE_[3] + 20)
    yield from ate(lambda: len(barreiras()) == 2, 2.0)
    conferir("o Quebra-Portão tranca o pátio", d.esta_trancada() and len(barreiras()) == 2, (d.esta_trancada(), len(barreiras())))
    por_no(p, ONDE_[3] - 700)
    yield from ate(lambda: all(b.esta_de_pe() for b in barreiras()), 8.0)
    conferir("e as vigas caem dos dois lados", len(barreiras()) == 2 and all(b.esta_de_pe() for b in barreiras()), len(barreiras()))
    dormir()
    yield from quadros(1.2)
    foto("vigas_1")
    por_no(p, ONDE_[3] + 850)
    yield from quadros(1.6)
    foto("vigas_2")
    yield from vencer_quem_veio()
    yield from ate(lambda: not d.esta_trancada() and not barreiras(), 6.0)
    conferir("vencido, o fogo se apaga e o caminho abre", not barreiras() and not d.esta_trancada(), (len(barreiras()), quem_veio()))


def falas_do_patio():
    yield from na_floresta()
    d, p, ouvidas = e["diretor"], e["long"], []

    def olhar():
        if falando() and escrito() not in ouvidas:
            ouvidas.append(escrito())

    def esperar(segundos):
        fim = agora() + segundos
        while agora() < fim:
            olhar()
            yield
    yield from ir_no_caminho(p, 520, 4.0, olhar)
    yield from esperar(7.0)
    conferir("falam das lanternas, andando", len([o for o in ouvidas if "lanternas" in o or "apagar" in o]) == 2 and not d.esta_na_historia(), ouvidas)
    yield from ir_para_a_luta(1)
    sino = do_mundo(unreal.PDSSomDoCaminho)[0]
    conferir("o sino espera", sino.get_tocados() == 0, sino.get_tocados())
    por_no(p, 1980)
    yield from esperar(9.0)
    conferir("o sino toca quatro vezes, e Shen estranha", sino.get_tocados() == 4 and len([o for o in ouvidas if "Jin" in o]) == 2, (sino.get_tocados(), ouvidas))
    yield from ir_para_a_luta(4)
    por_no(p, 5480)
    yield from esperar(9.5)
    conferir("a voz de Kuro vem do salão", len([o for o in ouvidas if "Kuro" in o or "voz" in o or "gente vai" in o]) == 3, ouvidas)


def camera_agora():
    c = e["diretor"].get_editor_property("camera")
    o, r = c.get_world_location(), c.get_world_rotation()
    return (o.x, o.y, o.z, r.yaw)


def quem_manda():
    return [d for d in do_mundo(unreal.PDSDiretorDaFase) if unreal.SystemLibrary.is_valid(d) and not d.esta_dormindo()]


def trocar_de_diretor(classe_da_passagem, segundos):
    """Espera outro diretor assumir e mede o maior pulo da câmera, em cm e em graus, no quadro da troca."""
    velho, antes, pulo = e["diretor"], camera_agora(), None
    fim = agora() + segundos
    while agora() < fim:
        yield
        manda = quem_manda()
        if len(manda) == 1 and manda[0] != velho:
            e["diretor"] = manda[0]
            depois = camera_agora()
            pulo = (round(math.dist(antes[:3], depois[:3])), round(abs((depois[3] - antes[3] + 180) % 360 - 180), 1))
            break
        antes = camera_agora()
    conferir("outro diretor assume, um só", pulo is not None and e["diretor"].get_editor_property("passagem") == classe_da_passagem, (pulo, len(quem_manda())))
    conferir("e a câmera não pula", pulo is not None and pulo[0] < 60 and pulo[1] < 5, pulo)


def emenda(quantos=1):
    """O Pátio vencido, a passagem com os sinos e o começo do Bambuzal, sem nenhum mapa abrir."""
    global planta, ONDE_
    yield from na_floresta(quantos)
    d, p, mapa_ = e["diretor"], e["long"], mapa()
    yield from ir_para_a_luta(4)
    por_no(p, ONDE_[4] + 20)
    yield from ate(d.esta_trancada, 20.0)
    yield from ate(lambda: vivos() and not d.esta_na_historia(), 60.0)
    dormir()
    yield from vencer_quem_veio()
    yield from ate(lambda: not d.esta_trancada(), 10.0)
    for n, c in enumerate(corpos()):
        por_no(c, 8500 + 60 * n, (0, -170, 170, 90)[n])
    yield from quadros(1.5)
    foto("terraco")
    e["concluiu"] = 0
    d.ao_fase_concluida.add_callable(concluiu)
    yield from ir_no_caminho(p, 8980, 6.0)
    yield from ate(d.esta_no_santuario, 60.0)
    conferir("vencida, o santuário abre", d.esta_no_santuario(), (e["concluiu"], d.esta_no_santuario()))
    yield from quadros(1.5)
    for n in range(quantos):
        d.seguir_do_santuario(n)
    yield from trocar_de_diretor(True, 15.0)
    d = e["diretor"]
    conferir("sem abrir mapa nenhum, já na fase 2", (mapa(), jogo().get_fase_atual()) == (mapa_, 2), (mapa(), jogo().get_fase_atual()))
    conferir("todos seguem em campo", len(corpos()) == quantos and not d.esta_na_historia(), len(corpos()))
    if e.get("medir"):
        comando("CsvProfile Start")
    yield from quadros(1.0)
    foto("passagem")
    conferir("na passagem, o nome do Bambuzal ainda não aparece", str(tela(unreal.PDSTelaDaLuta).get_editor_property("aviso").get_text()) != "BAMBUZAL DA NÉVOA",
             str(tela(unreal.PDSTelaDaLuta).get_editor_property("aviso").get_text()))

    # Os sinos, do grave ao agudo, no analógico a partir do terraço.
    import planta_da_passagem as nova
    dx, dy, dz = nova.ONDE_NO_PATIO

    def no_mapa_(eixo, lado=0.0):
        x, y = nova.no_mapa(eixo - nova.RECUO, lado)
        return x + dx, y + dy
    planta = types.SimpleNamespace(FIM=nova.COMPRIMENTO, no_mapa=no_mapa_, rumo=lambda k: nova.rumo(k - nova.RECUO), altura=lambda k: nova.altura_do_caminho(k - nova.RECUO) + dz,
                                   chao=lambda k, _: nova.altura_do_caminho(k - nova.RECUO) + dz)
    portao = do_mundo(unreal.PDSPortaoDosSinos)[0]
    vistos = []

    def olhar():
        vistos.append((eixo_de(p), fora_da_tela(corpos())))
    for n, c in enumerate(corpos()[1:]):       # perto: o limite do grupo segura quem se adianta
        por_no(c, 900 + nova.RECUO, (-170, 170, 90)[n])
    yield from ir_no_caminho(p, 1700 + nova.RECUO, 6.0, olhar)
    conferir("do terraço aos sinos se vai andando", eixo_de(p) >= 1650 + nova.RECUO, eixo_de(p))
    foto("sinos")
    for n, c in enumerate(corpos()[1:]):
        por_no(c, 1600 + 100 * n + nova.RECUO, 150)
    vida_ = vida(p)
    for nota, eixo, _, _ in sorted(nova.SINOS):
        yield from esperar_livre(p)
        por_no(p, eixo + nova.RECUO, nova.LADO_DO_SINO + 95, -90)
        yield from quadros(0.15)
        apertar("Soco")
        yield from quadros(0.8)
    yield from ate(portao.da_passagem, 40.0)
    conferir("os três sinos abrem o portão, com o Bambuzal pronto", portao.da_passagem() and portao.lugar_seguinte_pronto(), (portao.get_passo(), portao.da_passagem()))
    foto("aberto")
    for n, c in enumerate(corpos()):
        por_no(c, 2850 + nova.RECUO, (0, -170, 170, 90)[n])
    yield from quadros(1.5)
    if quantos > 1:
        # Com um para trás, a fase não troca.
        por_no(p, 5400 + nova.RECUO)
        for n, c in enumerate(corpos()[1:]):
            por_no(c, 5000 + nova.RECUO, (-170, 170, 90)[n])
        yield from quadros(1.0)             # a câmera alcança quem o teste levou 21 m adiante
        yield from ir_no_caminho(p, nova.COMPRIMENTO - 150, 12.0, olhar)
        yield from quadros(1.0)
        conferir("com o resto na escada, ainda é a passagem", quem_manda() == [d], eixo_de(p))
        for n, c in enumerate(corpos()[1:]):
            por_no(c, nova.COMPRIMENTO - 270, (-170, 170, 90)[n])
        por_no(p, nova.COMPRIMENTO - 270)
        yield from quadros(2.5)             # a câmera alcança quem o teste levou; daqui, um passo e a fase troca
        for n, c in enumerate(corpos()):
            por_no(c, nova.COMPRIMENTO - 190, (0, -170, 170, 90)[n])
    else:
        quadro_ = [0]

        def descer():
            olhar()
            quadro_[0] += 1
            if quadro_[0] % 200 == 0:
                foto("descida")
        para = 330 if e.get("caindo") else 260
        yield from ir_no_caminho(p, nova.COMPRIMENTO - para, 30.0, descer)
        conferir("desce a escadaria inteira", eixo_de(p) >= nova.COMPRIMENTO - para - 40, eixo_de(p))
        foto("chegando")
        if e.get("caindo"):
            # A fase troca com o monge no ar: lançado para a frente, antes da linha da troca.
            conferir("antes do salto, ainda é a passagem", quem_manda() == [d], eixo_de(p))
            giro = math.radians(nova.rumo(nova.COMPRIMENTO - 400))
            p.launch_character(unreal.Vector(420 * math.cos(giro), 420 * math.sin(giro), 1000), True, True)
        else:
            apertar("Mover", 0.0, 1.0)
    if quantos == 1:
        antes, velho, pulo = camera_agora(), d, None
        fim = agora() + 15.0
        while agora() < fim and pulo is None:
            x, y = no_mapa_(eixo_de(p) + 200.0)
            rumo = math.atan2(y - onde(p).y, x - onde(p).x) - math.radians(rumo_da_camera())
            apertar_de(0, "Mover", math.sin(rumo), math.cos(rumo))
            yield
            manda = quem_manda()
            if len(manda) == 1 and manda[0] != velho:
                e["diretor"] = manda[0]
                if e.get("caindo"):
                    conferir("a troca pega o monge no ar", p.get_movement_component().is_falling(), round(onde(p).z))
                depois = camera_agora()
                pulo = (round(math.dist(antes[:3], depois[:3])), round(abs((depois[3] - antes[3] + 180) % 360 - 180), 1))
            antes = camera_agora()
        conferir("no Bambuzal, o diretor dele assume e a câmera não pula", pulo is not None and pulo[0] < 60 and pulo[1] < 5, pulo)
    else:
        yield from trocar_de_diretor(False, 15.0)
    d = e["diretor"]
    foto("bambuzal")
    conferir("ainda no mesmo mapa, com a mesma vida", mapa() == mapa_ and vida(p) == vida_, (mapa(), vida(p), vida_))
    yield from quadros(1.5)
    foto("bambuzal")
    fora = [k for k, f in vistos if f]
    conferir("sempre na tela", not fora, fora[:3])
    lobos = [i for i in quietos_agora() if "Lobo" in i.get_name()]
    conferir("e os lobos já comem adiante", len(lobos) == (3 if quantos == 1 else 6), len(lobos))
    pecas = len([a for a in do_mundo(unreal.StaticMeshActor) if unreal.SystemLibrary.is_valid(a)])
    p.teleport(lobos[0].get_actor_location() + unreal.Vector(0, 250, 40), unreal.Rotator(0, 0, -90))
    yield from ate(lambda: bool(vivos()), 6.0)
    dormir()
    yield from vencer_quem_veio()
    yield from ate(lambda: d.get_onda() >= 1, 5.0)
    yield from quadros(4.0)
    sobram = len([a for a in do_mundo(unreal.StaticMeshActor) if unreal.SystemLibrary.is_valid(a)])
    conferir("vencida a primeira luta, o Pátio e a passagem saem da memória", sobram < pecas - 400, (pecas, sobram))
    conferir("e o grupo segue de pé no Bambuzal", len(corpos()) == quantos and quem_manda() == [d], (len(corpos()), round(onde(p).z)))


def emenda_na_queda():
    """A mesma troca, com o monge no ar."""
    e["caindo"] = True
    yield from emenda(1)


def medida(quantos):
    """A mesma emenda sem foto nenhuma (ela prende o jogo), com o tempo de cada quadro gravado do puzzle dos sinos aos lobos."""
    global foto
    foto = lambda nome: None        # noqa: E731
    e["medir"] = True
    import planta_da_passagem       # noqa: F401  (abrir a planta leva 0,6 s: fora da medida)
    yield from emenda(quantos)
    comando("CsvProfile Stop")
    yield from quadros(2.0)


NOVAS = {"emenda": (emenda,), "emendaDosQuatro": (lambda: emenda(4),), "emendaNaQueda": (emenda_na_queda,), "medida": (lambda: medida(1),), "medidaDosQuatro": (lambda: medida(4),), "guardas": (guardas,), "telhado": (telhado,), "aviso": (aviso,), "calado": (calado,), "vigas": (vigas,), "falasDoPatio": (falas_do_patio,),
         "inteira": (de_verdade_mesmo,), "umA": (lambda: de_verdade_mesmo(1, 0, 4),), "umB": (lambda: de_verdade_mesmo(1, 4),),
         "quatroNoPatioA": (lambda: de_verdade_mesmo(4, 0, 4),), "quatroNoPatioB": (lambda: de_verdade_mesmo(4, 4),)}
PARTES.clear()
PARTES.update(NOVAS)
CONTROLES.clear()
CONTROLES.update({n: 4 if "uatro" in n else 1 for n in NOVAS})

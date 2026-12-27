# PUNHOS DE SHAOLIN — o vídeo do Pátio no caminho vivo e da ligação com o Bambuzal (PC-100): o Long atravessa a fase 1, vence o Mestre Sombra, passa
# pelo santuário, toca os três sinos, desce a escadaria e chega aos lobos, sem nenhum mapa abrir (-cenas=video); e os quatro, da emboscada ao
# Quebra-Portão (-cenas=videoDosQuatro). Usa a gravação e o jogador do Tools/gravar-pc105.py com as lutas do Tools/testar-pc100-no-play.py.
import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
DO_83 = open(RAIZ_ + "Tools/gravar-pc83.py", encoding="utf-8").read().replace("Tools/testar-pc83-no-play.py", "Tools/testar-pc100-no-play.py")
DO_105 = open(RAIZ_ + "Tools/gravar-pc105.py", encoding="utf-8").read()
exec(DO_83)
exec("def usar_o_poder" + DO_105.split("def usar_o_poder")[1].split("def video()")[0])
exec("def video_dos_quatro" + DO_105.split("def video_dos_quatro")[1].split("PARTES =")[0].replace("por_no(c, 2150 + 60 * n", "por_no(c, 560 + 60 * n"))
LIMITE = 470.0
import planta_das_armadilhas       # noqa: E402
DO_PATIO = [(id_, x, y) for id_, (x, y, *_), _ in planta_das_armadilhas.FASE_1]


def as_de_perto(eixo):
    """As armadilhas a até 9 m da luta, sem a escadaria, que fica no fim."""
    return tuple(a for a in DO_PATIO if abs(a[1] - eixo) < 900 and a[0] != "escadaria")


def andar_ate(p, eixo, segundos):
    fim = agora() + segundos
    while agora() < fim and eixo_de(p) < eixo:
        yield from ir_no_caminho(p, eixo, 0.2)


def video():
    global planta
    yield from na_floresta()
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p, d, usos, do_chefe = e["long"], e["diretor"], [], None
    e["ate"] = agora() + 460.0
    yield from quadros(6.0)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(0.6)
    while not d.esta_no_santuario() and agora() - e["comeco"] < 330.0:
        n = d.get_onda()
        if d.esta_na_historia():
            yield
            continue
        yield from usar_o_poder(p)
        if vivos() and n == 4:
            # O robô só sabe socar: passado um minuto, o Mestre chega ao fim da luta com a vida que teria contra quem joga bem.
            do_chefe = do_chefe or agora()
            mestre = [i for i in vivos() if "Mestre" in i.get_name()]
            if mestre and agora() - do_chefe > 45.0 and vida(mestre[0]) > 70:
                combate(mestre[0]).carregar_estado(70.0, 0, 0)
            if vida(p) < 45:
                combate(p).carregar_estado(80.0, 60, combate(p).get_pontos())
            yield from lutar(1.5)
        elif vivos() and as_de_perto(eixo_de(p)):
            usos += yield from usando_o_cenario(as_de_perto(eixo_de(p)), 9.0)
            yield from usar_o_poder(p)
            yield from lutar(4.0)
        elif vivos():
            yield from lutar(0.8)
        else:
            yield from ir_no_caminho(p, 8990, 0.2)
    conferir("chega ao santuário", d.esta_no_santuario(), (eixo_de(p), d.get_onda()))
    marca("santuário")
    yield from quadros(3.5)
    d.seguir_do_santuario(0)
    yield from trocar_de_diretor(True, 15.0)
    marca("passagem")
    import planta_da_passagem as nova
    dx, dy, dz = nova.ONDE_NO_PATIO

    def no_mapa_(eixo, lado=0.0):
        x, y = nova.no_mapa(eixo - nova.RECUO, lado)
        return x + dx, y + dy
    planta = types.SimpleNamespace(FIM=nova.COMPRIMENTO, no_mapa=no_mapa_, rumo=lambda k: nova.rumo(k - nova.RECUO), altura=lambda k: nova.altura_do_caminho(k - nova.RECUO) + dz,
                                   chao=lambda k, _: nova.altura_do_caminho(k - nova.RECUO) + dz)
    yield from andar_ate(p, 1500 + nova.RECUO, 8.0)
    portao = do_mundo(unreal.PDSPortaoDosSinos)[0]
    for nota, eixo, _, _ in sorted(nova.SINOS):
        # De frente para o sino, andando até ele.
        x, y = no_mapa_(eixo + nova.RECUO, nova.LADO_DO_SINO + 95)
        fim = agora() + 6.0
        while agora() < fim and math.dist((onde(p).x, onde(p).y), (x, y)) > 25:
            andar_para(p, x, y, 1.0 if math.dist((onde(p).x, onde(p).y), (x, y)) > 150 else 0.4)
            yield
        sx, sy = no_mapa_(eixo + nova.RECUO, nova.LADO_DO_SINO)
        for _ in range(6):
            andar_para(p, sx, sy, 0.3)
            yield
        apertar("Soco")
        marca("sino %d, passo %d" % (nota, portao.get_passo()))
        yield from quadros(1.0)
    yield from ate(portao.da_passagem, 12.0)
    marca("portão aberto: %s" % portao.da_passagem())
    yield from quadros(0.8)
    for eixo, lado in ((2300, 0), (2800, 0)):
        x, y = no_mapa_(eixo + nova.RECUO, lado)
        fim = agora() + 6.0
        while agora() < fim and math.dist((onde(p).x, onde(p).y), (x, y)) > 80:
            andar_para(p, x, y)
            yield
    manda = e["diretor"]
    fim = agora() + 40.0
    while agora() < fim and quem_manda() == [manda]:
        x, y = no_mapa_(eixo_de(p) + 200.0)
        andar_para(p, x, y)
        yield
    conferir("chega ao Bambuzal", quem_manda() != [manda], eixo_de(p))
    e["diretor"] = quem_manda()[0]
    marca("Bambuzal")
    import planta_da_floresta
    do_bambuzal = e["diretor"]
    fim = agora() + 16.0
    while agora() < fim:
        if vivos():
            yield from usar_o_poder(p)
            yield from lutar(1.0)
            continue
        lobos = quietos_agora()
        if lobos:
            alvo = min(lobos, key=lambda q: distancia(p, q))
            andar_para(p, onde(alvo).x, onde(alvo).y)
        yield
    guardar_o_som()
    log("usou o cenário: %s" % usos)
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"video": (video,), "videoDosQuatro": (video_dos_quatro,)}

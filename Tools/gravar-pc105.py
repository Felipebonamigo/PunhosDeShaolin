# PUNHOS DE SHAOLIN — o vídeo do caminho vivo no Bambuzal (PC-105): o Long atravessa a fase inteira, da conversa na descida à boca da caverna,
# usando o cenário nas lutas; e os quatro, do riacho ao cerco da árvore velha (-cenas=videoDosQuatro).
# Usa a gravação e o jogador do Tools/gravar-pc83.py com as lutas do Tools/testar-pc105-no-play.py; roda como eles, com -cenas=video.
import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
DO_83 = open(RAIZ_ + "Tools/gravar-pc83.py", encoding="utf-8").read().replace("Tools/testar-pc83-no-play.py", "Tools/testar-pc105-no-play.py")
exec(DO_83)
LIMITE = 470.0
# Por luta: as armadilhas perto de onde o Long espera por quem vem. Sem nenhuma, luta-se onde se está.
ONDE_LUTA = {0: (("estacas", 1820, -385),), 1: (("raizes", 2700, 150),), 2: (("raizes", 4050, -230),), 3: (("estacas", 5230, -385),), 4: (),
             5: (("estacas", 7420, -390),), 6: (("braseiro", 8790, -430), ("raizes", 8435, -260)), 7: (("braseiro", 8080, -430), ("raizes", 8435, -260))}


def usar_o_poder(p):
    """Com dois ou mais por perto (ou um grande), solta um poder: a garra para a frente, a coluna de brasa para trás e o do lugar, em rodízio."""
    perto = [i for i in vivos() if distancia(p, i) < 380]
    if est(p) != "LIVRE" or not (len(perto) > 1 or [i for i in perto if vida(i) > 100]) or agora() < e.get("poder_em", 0.0):
        return
    e["poder_em"], e["vez"] = agora() + 11.0, e.get("vez", 0) + 1
    combate(p).carregar_estado(max(60.0, vida(p)), 90, combate(p).get_pontos())
    i = min(perto, key=lambda q: distancia(p, q))
    lado = 1 if onde(i).x >= onde(p).x else -1
    p.set_actor_rotation(unreal.Rotator(0, 0, 0 if lado > 0 else 180), False)
    if e["vez"] % 3:
        for _ in range(2):
            apertar("Mover", float(lado))
            yield
    apertar("Especial")
    marca("poder %d" % (e["vez"] % 3))
    yield from quadros(1.0)


def video():
    yield from na_floresta()
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p, d, usos, vistas = e["long"], e["diretor"], [], set()
    e["ate"] = agora() + 450.0
    yield from quadros(9.0)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(1.0)
    while not (d.get_onda() >= 8 and d.esta_na_historia()) and agora() - e["comeco"] < 400.0:
        n = d.get_onda()
        yield from usar_o_poder(p)
        if vivos() and n in ONDE_LUTA and ONDE_LUTA[n]:
            if n not in vistas:
                vistas.add(n)
                marca("luta %d" % (n + 1))
            usos += yield from usando_o_cenario(ONDE_LUTA[n], 11.0)
            yield from usar_o_poder(p)
            yield from lutar(7.0)       # e vai atrás de quem fica de longe
        elif vivos():
            vistas.add(n)
            # Na corrida, corre: só para para bater em quem o alcança.
            if d.esta_na_corrida() and min(distancia(p, i) for i in vivos()) > 160:
                yield from ir_no_caminho(p, 10000, 0.2)
            else:
                yield from lutar(0.8)
        else:
            yield from ir_no_caminho(p, 10000, 0.2)
    yield from ate(falando, 5.0)
    yield from quadros(9.0)         # a última cena
    guardar_o_som()
    conferir("chegou à caverna", eixo_de(p) >= 9850 and d.get_onda() == 8, (eixo_de(p), d.get_onda(), len(vivos())))
    conferir("passou pelas oito lutas", len(vistas) >= 7, sorted(vistas))
    log("usou o cenário: %s" % usos)
    log("FIM em %.1f s" % (agora() - e["comeco"]))


def video_dos_quatro():
    yield from na_floresta(4)
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p = e["long"]
    for n, c in enumerate(corpos()):
        por_no(c, 2150 + 60 * n, -200 + 130 * n)
    yield from quadros(8.0)
    yield from abrir_com_som()
    e["comeco"] = agora()
    fim = agora() + 75.0
    while agora() < fim and e["diretor"].get_onda() < 4:
        if vivos():
            yield from lutar_os_quatro(1.0)
            continue
        for n, c in enumerate(corpos()):
            x, y = planta.no_mapa(eixo_de(c) + 260.0, (-170, 170, -60, 60)[n])
            r = rumo_para(c, x, y)
            apertar_de(n, "Mover", math.sin(r), math.cos(r))
        yield
    yield from quadros(1.5)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"video": (video,), "videoDosQuatro": (video_dos_quatro,)}

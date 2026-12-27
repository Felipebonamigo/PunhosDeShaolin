# PUNHOS DE SHAOLIN — o vídeo do puzzle da névoa (PC-101): o Long chega às três bocas, entra numa errada, a névoa o devolve com dois lobos, ele
# luta, repara na lanterna que pende contra o vento e acerta. Roda como o Tools/gravar-pc105.py, com -cenas=video.
import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
DO_83 = open(RAIZ_ + "Tools/gravar-pc83.py", encoding="utf-8").read().replace("Tools/testar-pc83-no-play.py", "Tools/testar-pc101-no-play.py")
DO_105 = open(RAIZ_ + "Tools/gravar-pc105.py", encoding="utf-8").read()
exec(DO_83)
exec("def usar_o_poder" + DO_105.split("def usar_o_poder")[1].split("def video()")[0])
LIMITE = 150.0


def ate_a_boca(trilha, antes, segundos=8.0):
    """Anda até ficar de frente para a boca, a tantos cm dela."""
    p, fim = e["long"], agora() + segundos
    x, y = planta.no_mapa(planta.NEVOA - antes, lado_da(trilha))
    while agora() < fim and math.dist((onde(p).x, onde(p).y), (x, y)) > 40:
        andar_para(p, x, y)
        yield


def atravessar(trilha):
    p, n, erros = e["long"], e["nevoa"], e["nevoa"].get_erros()
    fim = agora() + 4.0
    while agora() < fim and not n.esta_aberto() and n.get_erros() == erros:
        andar_para(p, *planta.no_mapa(eixo_de(p) + 250.0, lado_da(trilha)))
        yield


def video():
    yield from na_floresta()
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p = e["long"]
    yield from ir_para_a_luta(1)
    n = e["nevoa"] = do_mundo(unreal.PDSCaminhoDaNevoa)[0]
    e["ate"] = agora() + 140.0
    por_no(p, planta.NEVOA - 1150, 0)
    yield from quadros(3.0)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(0.5)
    yield from ate_a_boca(1, 520)
    certa = n.get_certa()
    # A errada mais perto do meio: ele vai sem reparar.
    errada = 1 if certa != 1 else 2
    marca("chega às bocas; a certa é a %d" % certa)
    yield from quadros(3.5)
    yield from ate_a_boca(errada, 260)
    yield from atravessar(errada)
    marca("errou %d" % n.get_erros())
    yield from ate(lambda: len(vivos()) == 2, 3.0)
    fim = agora() + 25.0
    while vivos() and agora() < fim:
        yield from usar_o_poder(p)
        yield from lutar(0.8)
    marca("venceu os lobos: %s" % (not vivos()))
    yield from quadros(1.8)
    yield from ate_a_boca(1, 620)
    marca("repara nas lanternas")
    yield from quadros(5.0)
    yield from ate_a_boca(certa, 260)
    yield from atravessar(certa)
    marca("abriu: %s" % n.esta_aberto())
    conferir("errou uma vez e acertou", n.esta_aberto() and n.get_erros() == 1 and n.teve_premio(), n.get_erros())
    yield from ir_no_caminho(p, planta.NEVOA + 520, 4.0)
    yield from quadros(2.0)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"video": (video,)}

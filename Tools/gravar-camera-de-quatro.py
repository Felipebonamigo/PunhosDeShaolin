# PUNHOS DE SHAOLIN — a câmera de dois a quatro (Nucleo/PDSCamera.h) em vídeo: quatro monges andam, abrem-se, lutam e seguem. Roda como o
# Tools/gravar-pc84.py, com -cenas=bambuzal4, riacho4 (depois da névoa) ou cisterna4. São robôs que só socam, com a vida reposta.
import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
exec(open(RAIZ_ + "Tools/gravar-pc84.py", encoding="utf-8").read())
import planta_da_cisterna      # noqa: E402
import planta_da_floresta      # noqa: E402
LIMITE = 200.0
FILA = (0, 170, -110, 90)


def andar_todos(segundos, abre=1.0, ate_o_eixo=1e9):
    fim = agora() + segundos
    while agora() < fim and not vivos() and eixo_de(corpos()[0]) < ate_o_eixo:
        for n, q in enumerate(corpos()):
            x, y = planta.no_mapa(eixo_de(q) + 250.0, FILA[n] * abre)
            rumo = math.atan2(y - onde(q).y, x - onde(q).x) - math.radians(rumo_da_camera())
            # Um corre mais que o outro: o grupo se estica e se junta.
            forca = 1.0 - 0.09 * n * (1 + math.sin(agora() * 0.8))
            apertar_de(n, "Mover", forca * math.sin(rumo), forca * math.cos(rumo))
        yield


def quatro_no_caminho(lugar, abrir, comeca, segundos, da_luta=0):
    global planta, ONDE_
    planta = lugar
    if da_luta:
        ONDE_ = [float(l["Distancia"]) for l in csv.DictReader(open(RAIZ_ + "Data/Ondas.csv", encoding="utf-8")) if l["Fase"] == "2"]
    yield from abrir(4)
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    d = e["diretor"] = [x for x in do_mundo(unreal.PDSDiretorDaFase) if not x.esta_dormindo()][0]
    yield from ate(lambda: not d.esta_na_historia(), 45.0)
    if da_luta:
        yield from ir_para_a_luta(da_luta)
    for n, q in enumerate(corpos()):
        por_no(q, comeca - 80 * n, FILA[n])
    yield from quadros(3.0)
    yield from abrir_com_som()
    e["comeco"], e["ate"] = agora(), agora() + segundos + 30
    while agora() - e["comeco"] < segundos:
        if vivos():
            yield from lutar_os_quatro(1.0)
        else:
            yield from andar_todos(0.5, 1.0 + 0.6 * math.sin(agora() * 0.5))
    conferir("os quatro na tela no fim", not fora_da_tela(corpos()), fora_da_tela(corpos()))
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES.clear()
PARTES.update(riacho4=(lambda: quatro_no_caminho(planta_da_floresta, na_floresta, 2700, 70.0, 1),),
              bambuzal4=(lambda: quatro_no_caminho(planta_da_floresta, na_floresta, 500, 55.0),),
              cisterna4=(lambda: quatro_no_caminho(planta_da_cisterna, na_cisterna, 700, 55.0),))
CONTROLES.update(riacho4=4, bambuzal4=4, cisterna4=4)

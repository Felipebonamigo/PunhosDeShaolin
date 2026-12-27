# PUNHOS DE SHAOLIN — compara câmeras com quatro monges na mesma tela, dentro do jogo. Roda como o Tools/testar-pc84-no-play.py; -cenas=cisterna ou
# bambuzal. Para cada lugar, arrumação do grupo e câmera: uma foto e uma linha CAMERA no log com o que se mede.
import unreal

RAIZ_C = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
exec(open(RAIZ_C + "Tools/testar-pc84-no-play.py", encoding="utf-8").read())
import planta_da_cisterna      # noqa: E402
import planta_da_floresta      # noqa: E402

CORPO = 90.0            # cm do meio do corpo aos pés, e à cabeça
MEIA_LARGURA = 0.52057  # a da câmera do jogo (55 graus)
# nome: (giro para a frente do caminho, inclinação, distância mínima, meia largura vista por cm)
CAMERAS = {
    "lado": (0, -28, 900, MEIA_LARGURA),
    "tresQuartos": (35, -24, 800, MEIA_LARGURA),
    "tresQuartosAlta": (35, -33, 850, MEIA_LARGURA),
    "diagonal": (55, -30, 800, MEIA_LARGURA),
    "costas": (85, -34, 800, MEIA_LARGURA),
}
# (no eixo, de lado) de cada monge.
GRUPOS = {
    "juntos": ((0, 0), (-130, 120), (110, -130), (-60, -170)),
    "emFila": ((-600, 40), (-200, -60), (200, 60), (600, -40)),
    "abertos": ((-60, -400), (60, -140), (-40, 140), (50, 400)),
    "misturados": ((-500, -260), (420, 240), (-100, 260), (500, -300)),
}


def olhar_de(giro, inclinacao, rumo):
    r = unreal.Rotator(0, inclinacao, rumo - 90 + giro)
    return r, unreal.MathLibrary.get_forward_vector(r), unreal.MathLibrary.get_right_vector(r), unreal.MathLibrary.get_up_vector(r)


def na_imagem(ponto, camera, eixos, meia):
    f, d, c = eixos
    v = ponto - camera
    fundo = v.dot(f)
    return v.dot(d) / (fundo * meia), v.dot(c) / (fundo * meia * 9 / 16), fundo


def medir(lugar, grupo, nome, rumo):
    quem = corpos()
    cam = e["diretor"].get_editor_property("camera")
    meio = sum((onde(q) for q in quem), unreal.Vector()) * (1.0 / len(quem))
    if nome == "hoje":
        meia, camera, r = MEIA_LARGURA, cam.get_world_location(), cam.get_world_rotation()
        eixos = tuple(f(r) for f in (unreal.MathLibrary.get_forward_vector, unreal.MathLibrary.get_right_vector, unreal.MathLibrary.get_up_vector))
    else:
        giro, inclinacao, minima, meia = CAMERAS[nome]
        r, *eixos = olhar_de(giro, inclinacao, rumo)

        def cabe(longe):
            de = meio - eixos[0] * longe
            for q in quem:
                for z in (-CORPO, CORPO):
                    x, y, fundo = na_imagem(onde(q) + unreal.Vector(0, 0, z), de, eixos, meia)
                    if fundo < 200 or abs(x) > 0.86 or not -0.86 < y < 0.74:
                        return False
            return True
        longe = minima
        while longe < 3000 and not cabe(longe):
            longe += 10
        camera = meio - eixos[0] * longe
        cam.set_world_location_and_rotation(camera, r, False, False)
    caixas = []
    for q in quem:
        x, alto, fundo = na_imagem(onde(q) + unreal.Vector(0, 0, CORPO), camera, eixos, meia)
        _, baixo, _ = na_imagem(onde(q) - unreal.Vector(0, 0, CORPO), camera, eixos, meia)
        largo = 32.0 / (fundo * meia)
        caixas.append((x - largo, x + largo, baixo, alto, fundo))
    tapado = 0.0
    for a in caixas:
        for b in caixas:
            if b[4] < a[4]:
                comum = max(0.0, min(a[1], b[1]) - max(a[0], b[0])) * max(0.0, min(a[3], b[3]) - max(a[2], b[2]))
                tapado = max(tapado, comum / ((a[1] - a[0]) * (a[3] - a[2])))
    atras = 0
    for q in quem:
        bateu = unreal.SystemLibrary.line_trace_single(mundo_do_jogo(), camera, onde(q), unreal.TraceTypeQuery.TRACE_TYPE_QUERY1, False, quem,
                                                       unreal.DrawDebugTrace.NONE, True)
        atras += bool(bateu)
    # O caminho adiante: até quantos metros à frente do grupo o chão está na imagem.
    veem = 0
    for metros in range(1, 31):
        x, y = planta.no_mapa(e["eixo"] + 100 * metros)
        px, py, fundo = na_imagem(unreal.Vector(x, y, planta.altura(e["eixo"] + 100 * metros)), camera, eixos, meia)
        if fundo < 0 or abs(px) > 1 or abs(py) > 1:
            break
        veem = metros
    dentro = sum(1 for c in caixas if c[0] > -1 and c[1] < 1 and c[2] > -1 and c[3] < 1)
    log("CAMERA;%s;%s;%s;%.0f;%.1f;%.0f;%d;%d;%d" % (lugar, grupo, nome, (camera - meio).length(), min(c[3] - c[2] for c in caixas) * 50, tapado * 100,
                                                    atras, dentro, veem))


def comparar(lugar, abrir, mapa_do_lugar, eixos):
    global planta
    planta = mapa_do_lugar
    yield from abrir(4)
    d = e["diretor"] = [x for x in do_mundo(unreal.PDSDiretorDaFase) if not x.esta_dormindo()][0]
    yield from ate(lambda: not d.esta_na_historia(), 45.0)
    for eixo in eixos:
        for grupo, lugares_ in GRUPOS.items():
            for i in todos():
                i.destroy_actor()
            e["eixo"] = eixo
            for q, (de, lado) in zip(corpos(), lugares_):
                por_no(q, eixo + de, lado)
            d.set_actor_tick_enabled(True)
            yield from quadros(3.5)
            for i in todos():
                i.destroy_actor()
            d.set_actor_tick_enabled(False)
            for nome in ["hoje"] + list(CAMERAS):
                medir("%s%d" % (lugar, eixo), grupo, nome, planta.rumo(eixo))
                yield from quadros(0.5)
                foto("%s%05d_%s_%s" % (lugar, eixo, grupo, nome))
                yield from quadros(0.3)
    conferir("comparou", True, "")


PARTES.clear()
PARTES.update(cisterna=(lambda: comparar("cisterna", na_cisterna, planta_da_cisterna, (1500, 9400)),),
              bambuzal=(lambda: comparar("bambuzal", na_floresta, planta_da_floresta, (1500, 7700)),))
CONTROLES.clear()
CONTROLES.update(cisterna=4, bambuzal=4)

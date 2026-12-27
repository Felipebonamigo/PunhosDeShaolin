# PUNHOS DE SHAOLIN — o vídeo da Cisterna dos Selos (PC-84): o Long joga a fase inteira, das almas do túmulo ao Gigante, com o puzzle das quatro
# comportas e a beira que desmorona. Roda como o Tools/gravar-pc101.py, com -cenas=video. A vida do Long é reposta, e a do Gigante, encurtada.
import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
DO_83 = open(RAIZ_ + "Tools/gravar-pc83.py", encoding="utf-8").read().replace("Tools/testar-pc83-no-play.py", "Tools/testar-pc84-no-play.py")
DO_105 = open(RAIZ_ + "Tools/gravar-pc105.py", encoding="utf-8").read()
exec(DO_83)
exec("def usar_o_poder" + DO_105.split("def usar_o_poder")[1].split("def video()")[0])
LIMITE = 330.0


def ate_a_roda(k):
    """Anda até a roda e bate de frente para ela, uma vez."""
    p, (eixo, lado), fim = e["long"], planta.RODAS[k], agora() + 6.0
    x, y = planta.no_mapa(eixo, lado + 105)
    while agora() < fim and math.dist((onde(p).x, onde(p).y), (x, y)) > 35:
        andar_para(p, x, y)
        yield
    p.set_actor_rotation(unreal.Rotator(0, 0, planta.rumo(eixo) - 90), False)
    yield from quadros(0.25)
    apertar("Soco")
    yield from quadros(1.6)


def lutar_ate_o_fim(segundos):
    p, fim = e["long"], agora() + segundos
    while vivos() and agora() < fim:
        yield from usar_o_poder(p)
        yield from lutar(0.8)


def video():
    yield from na_cisterna()
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p, d = e["long"], e["diretor"]
    c = e["cisterna"] = do_mundo(unreal.PDSCisterna)[0]
    b = do_mundo(unreal.PDSBeiraQueCai)[0]
    yield from ate(lambda: not d.esta_na_historia(), 45.0)
    yield from quadros(2.0)
    yield from abrir_com_som()
    e["comeco"], e["ate"] = agora(), agora() + 300.0
    viu = set()
    while d.get_onda() < 5 and agora() - e["comeco"] < 270.0:
        if d.esta_na_historia():
            yield
            continue
        if vivos():
            if d.get_onda() not in viu:
                viu.add(d.get_onda())
                marca("luta com onda %d" % d.get_onda())
            g = [i for i in vivos() if "Gigante" in i.get_name()]
            if g and "gigante" not in viu:
                viu.add("gigante")
                e["chefe_desde"] = agora()
            # Doze segundos inteiro; depois, em fúria: a beira começa a cair. Com três lajes no fundo, ele está por um fio.
            if g and agora() - e["chefe_desde"] > 12.0 and vida(g[0]) > 260:
                combate(g[0]).carregar_estado(255.0, 0, 0)
                marca("o Gigante em fúria")
            if g and b.get_lajes_de_pe() <= 2 and vida(g[0]) > 45:
                combate(g[0]).carregar_estado(40.0, 0, 0)
                marca("três lajes no vão")
            yield from lutar_ate_o_fim(2.0)
        elif c.esta_acordada() and not c.esta_aberta():
            marca("as comportas: %s" % cheias())
            yield from quadros(1.5)
            for k in range(4):
                if cheias()[k]:
                    yield from ate_a_roda(k)
            marca("resolveu: %s" % c.esta_aberta())
            yield from ate(c.da_passagem, 10.0)
        else:
            yield from ir_no_caminho(p, planta.FIM, 0.25)
    conferir("a fase chega ao fim", d.get_onda() >= 5, d.get_onda())
    yield from quadros(5.0)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"video": (video,)}

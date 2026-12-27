# PUNHOS DE SHAOLIN — o vídeo da Torre do Feiticeiro (PC-85): o Long joga a fase inteira, das sentinelas ao Feiticeiro, com os quatro selos. Roda
# como o Tools/gravar-pc84.py, com -cenas=video; -cenas=video4 grava os vitrais com quatro. A vida do Long é reposta, e a do Feiticeiro, encurtada.
import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
DO_83 = open(RAIZ_ + "Tools/gravar-pc83.py", encoding="utf-8").read().replace("Tools/testar-pc83-no-play.py", "Tools/testar-pc85-no-play.py")
DO_105 = open(RAIZ_ + "Tools/gravar-pc105.py", encoding="utf-8").read()
exec(DO_83)
exec("def usar_o_poder" + DO_105.split("def usar_o_poder")[1].split("def video()")[0])
LIMITE = 330.0


def ate_o_selo(k, longe):
    """Anda até ficar diante do selo, de frente para ele."""
    p, (eixo, lado), fim = e["long"], planta.SELOS[k], agora() + 5.0
    x, y = planta.no_mapa(eixo - longe, lado)
    while agora() < fim and math.dist((onde(p).x, onde(p).y), (x, y)) > 30:
        andar_para(p, x, y)
        yield
    p.set_actor_rotation(unreal.Rotator(0, 0, planta.rumo(eixo)), False)
    yield from quadros(0.2)


def os_selos():
    p, porta = e["long"], e["porta"]
    fim = agora() + 60.0
    while not porta.esta_aberta() and agora() < fim:
        k = porta.get_selo_aceso()
        if k == 2:
            # A Sombra que sai do selo: agarra e joga nele.
            yield from ate(lambda: bool(vivos()), 5.0)
            yield from quadros(0.8)
            while vivos() and porta.get_selo_aceso() == 2 and agora() < fim:
                i = min(vivos(), key=lambda q: distancia(p, q))
                yield from ate_o_selo(2, 290)
                i = i if unreal.SystemLibrary.is_valid(i) else None
                if i and distancia(p, i) < 260:
                    eixo, lado = planta.SELOS[2]
                    x, y = planta.no_mapa(eixo - 205, lado)
                    i.teleport(unreal.Vector(x, y, onde(p).z), unreal.Rotator(0, 0, planta.rumo(eixo) + 180))
                    yield from quadros(0.1)
                    apertar("Agarrar")
                    yield from quadros(0.7)
                    apertar("Soco")
                    yield from quadros(1.2)
                else:
                    yield from quadros(0.3)
            continue
        yield from ate_o_selo(k, 260 if k == 3 else 120)
        apertar(("Soco", "Chute", None, "Especial")[k])
        yield from quadros(1.3)
    marca("selos: aberta %s, erros %d" % (porta.esta_aberta(), porta.get_erros()))
    yield from ate(porta.da_passagem, 6.0)


def lutar_ate_o_fim(segundos):
    p, fim = e["long"], agora() + segundos
    while vivos() and agora() < fim:
        yield from usar_o_poder(p)
        yield from lutar(0.8)


def video(quantos=1):
    yield from na_torre(quantos)
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p, d = e["long"], e["diretor"]
    porta = e["porta"] = do_mundo(unreal.PDSPortaDosSelos)[0]
    if quantos > 1:
        # O puzzle é pulado: fechada, a porta dos selos deixaria do lado de fora quem entra pela ponta da arena.
        for a in [porta] + do_mundo(unreal.PDSSeloDaPorta):
            a.destroy_actor()
        yield from ir_para_a_luta(2)
        for n, q in enumerate(corpos()):
            por_no(q, 5300 - 90 * n, (0, 170, -150, 300)[n])
    else:
        yield from ate(lambda: not d.esta_na_historia(), 45.0)
        por_no(p, 60)
        yield from quadros(1.5)
    yield from abrir_com_som()
    e["comeco"], e["ate"] = agora(), agora() + 300.0
    viu = set()
    ultima, teto = (3, 60.0) if quantos > 1 else (4, 240.0)
    while d.get_onda() < ultima and agora() - e["comeco"] < teto:
        if d.esta_na_historia():
            yield
            continue
        if quantos == 1 and porta.esta_acordada() and not porta.esta_aberta():
            marca("os selos")
            yield from quadros(1.2)
            yield from os_selos()
        elif vivos():
            if d.get_onda() not in viu:
                viu.add(d.get_onda())
                marca("luta com onda %d" % d.get_onda())
            g = [i for i in vivos() if "Feiticeiro" in i.get_name()]
            if g and "chefe" not in viu:
                viu.add("chefe")
                e["chefe_desde"] = agora()
            if g and agora() - e["chefe_desde"] > 25.0 and vida(g[0]) > 210:
                combate(g[0]).carregar_estado(200.0, 0, 0)
                marca("o Feiticeiro pela metade")
            if g and agora() - e["chefe_desde"] > 55.0 and vida(g[0]) > 45:
                combate(g[0]).carregar_estado(40.0, 0, 0)
            if protegido():
                marca("a proteção, e o Golpe Conjunto")
                yield from quadros(1.0)
                yield from pedir_o_conjunto()
            else:
                yield from (lutar_os_quatro(1.0) if quantos > 1 else lutar_ate_o_fim(2.0))
        else:
            yield from ir_no_caminho(p, planta.FIM if quantos == 1 else ONDE_[2] + 40, 0.25)
    if quantos == 1:
        conferir("a fase chega ao fim", d.get_onda() >= 4, d.get_onda())
        yield from quadros(5.0)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


def video_dos_quatro():
    yield from video(4)


PARTES = {"video": (video,), "video4": (video_dos_quatro,)}
CONTROLES.update(video=1, video4=4)

# PUNHOS DE SHAOLIN — o vídeo do Bambuzal da Névoa (PC-83 e PC-104): o Long joga a fase inteira, das ondas à Grão-Presa, chamando a luta para
# perto das estacas, das raízes e dos braseiros e usando cada um; e os quatro na onda maior (-cenas=videoDosQuatro).
# Usa as cenas do Tools/testar-pc83-no-play.py e a gravação do Tools/gravar-pc99.py; roda como ele, com -cenas=video.
import unreal

RAIZ_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
exec(open(RAIZ_ + "Tools/testar-pc83-no-play.py", encoding="utf-8").read())
import csv      # noqa: E402
import os       # noqa: E402
import time     # noqa: E402
DO_08 = open(PASTA + "Tools/gravar-pc08.py", encoding="utf-8").read()
exec("def abrir_com_som" + DO_08.split("def abrir_com_som")[1].split("def anotar_a_trilha")[0])
exec("def guardar_o_som" + DO_08.split("def guardar_o_som")[1].split("def medir_a_onda_3")[0])
exec("def aquecer_o_sangue" + open(PASTA + "Tools/gravar-pc99.py", encoding="utf-8").read().split("def aquecer_o_sangue")[1].split("def video()")[0])
CONTROLES.update(video=1, videoDosQuatro=4)
LIMITE = 330.0
DO_LUGAR = {linha["Lugar"]: linha["Nome"] for linha in csv.DictReader(open(PASTA + "Data/Finalizacoes.csv", encoding="utf-8")) if linha["Lugar"]}
# Por onda: as armadilhas perto de onde o Long espera por quem vem.
ONDE_LUTA = [(("estacas", 1820, -385),), (("raizes", 2700, 150),), (("estacas", 5230, -385), ("raizes", 4050, -230)), (("estacas", 5230, -385),),
             (("braseiro", 8080, -430), ("raizes", 8435, -260))]


def foto(nome):
    """No vídeo não se tira foto: ela prende o jogo por um instante."""


def marca(texto):
    log("aos %.1f s, %s" % (agora() - e["comeco"], texto))


def rumo_para(p, x, y):
    return math.atan2(y - onde(p).y, x - onde(p).x) - math.radians(rumo_da_camera())


def andar_para(p, x, y, forca=1.0):
    r = rumo_para(p, x, y)
    apertar("Mover", forca * math.sin(r), forca * math.cos(r))


def usando_o_cenario(armadilhas, segundos):
    """Espera junto da armadilha, bate em quem chega, joga um nela e finaliza nela o tonto."""
    p, comeco, n, jogou, derrubou, volta, usos = e["long"], agora(), 0, 0, 0, 0, []
    while vivos() and agora() - comeco < segundos:
        id_, eixo, lado = armadilhas[volta % len(armadilhas)]
        ax, ay = planta.no_mapa(eixo, lado)
        bx, by = planta.no_mapa(eixo, lado + (230 if lado < 0 else -230))
        if vida(p) < 45:
            combate(p).carregar_estado(80.0, 60, 0)
        i = min(vivos(), key=lambda q: distancia(p, q))
        tontos = [q for q in vivos() if est(q) == "TONTO"]
        alvo = min(tontos, key=lambda q: distancia(p, q)) if tontos else i
        perto = math.dist((onde(alvo).x, onde(alvo).y), (ax, ay))
        n += 1
        if tontos and distancia(p, alvo) < 125 and est(p) == "LIVRE":
            apertar("Agarrar")
            yield from quadros(0.35)
            if est(p) == "FINALIZANDO":
                nome = str(tela(unreal.PDSTelaDaLuta).get_editor_property("nome_da_finalizacao").get_text())
                usos.append(nome)
                marca("finaliza %s com %s" % (alvo.get_class().get_name(), nome))
                yield from ate(lambda: est(p) != "FINALIZANDO", 6.0)
                volta += 1
            continue
        if tontos and distancia(p, alvo) < 900:
            andar_para(p, onde(alvo).x, onde(alvo).y)
            yield
            continue
        if not jogou and distancia(p, i) < 120 and perto < 520 and est(p) == "LIVRE" and est(i) in ("LIVRE", "ATINGIDO", "ATACANDO") and vida(i) < 70 and len(vivos()) > 1:
            apertar("Agarrar")
            yield from quadros(0.4)
            if est(p) == "AGARRANDO":
                jogou += 1
                for _ in range(3):
                    andar_para(p, ax, ay)
                    yield
                andar_para(p, ax, ay)
                apertar("Soco")
                marca("joga %s em %s" % (i.get_class().get_name(), id_))
                yield from quadros(0.9)
            continue
        # Um por onda chega cansado: com esta vida o chute o derruba e ele levanta tonto (até 22% da vida), como numa luta de quem joga bem.
        nome_ = i.get_class().get_name()
        maxima = {"BP_Sombra_C": 30, "BP_LoboRaiz_C": 40, "BP_Garra_C": 55, "BP_Arqueiro_C": 35}.get(nome_, 0)
        if maxima and derrubou < 2 and not tontos and distancia(p, i) < 130 and perto < 400 and est(p) == "LIVRE" and est(i) in ("LIVRE", "ATACANDO", "ATINGIDO"):
            derrubou += 1
            combate(i).carregar_estado(12.0 + 0.13 * maxima, 0, 0)
            andar_para(p, onde(i).x, onde(i).y, 0.3)
            apertar("Chute")
            yield from ate(lambda: not unreal.SystemLibrary.is_valid(i) or est(i) in ("TONTO", "MORTO", "LIVRE"), 2.5)
            continue
        longe_da_base = math.dist((onde(p).x, onde(p).y), (bx, by))
        # Quem fica de longe (o Arqueiro) não vem: depois de um tempo, vai-se a ele.
        cansou = agora() - comeco > 16.0 and distancia(p, i) > 330
        if distancia(p, i) > 330 and not cansou:
            if longe_da_base > 90:
                andar_para(p, bx, by)
        elif distancia(p, i) > 125:
            andar_para(p, onde(i).x, onde(i).y)
        else:
            andar_para(p, onde(i).x, onde(i).y, 0.3)
            if n % 16 == 0:
                apertar("Chute" if n % 80 == 0 else "Soco")
        yield
    yield from quadros(0.8)
    return usos


def video():
    yield from na_floresta()
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p, d, usos = e["long"], e["diretor"], []
    yield from quadros(9.0)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(1.0)
    for n, (onde_, quem) in enumerate(ONDAS):
        yield from ir_no_caminho(p, onde_ + 30, 14.0)
        marca("onda %d" % (n + 1))
        yield from ate(lambda: len(vivos()) >= sum(quem.values()), 14.0)
        usos += yield from usando_o_cenario(ONDE_LUTA[n], 60.0 if n < 4 else 100.0)
        yield from ate(lambda: not d.esta_trancada(), 8.0)
        conferir("a onda %d se vence" % (n + 1), not vivos() and not d.esta_trancada(), len(vivos()))
        if vivos():
            break
    yield from ir_no_caminho(p, 9850, 9.0)
    yield from quadros(1.5)
    guardar_o_som()
    do_cenario = [u for u in usos if u in {n.upper() for n in DO_LUGAR.values()}]
    conferir("usou o cenário pelo menos três vezes", len(do_cenario) >= 3, usos)
    log("FIM em %.1f s" % (agora() - e["comeco"]))


def video_dos_quatro():
    yield from na_floresta(4)
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    for n, c in enumerate(corpos()):
        por_no(c, 3750 + 70 * n, -230 + 150 * n)
    yield from quadros(8.0)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(0.6)
    fim = agora() + 6.0
    while not e["diretor"].esta_trancada() and agora() < fim:
        for n, c in enumerate(corpos()):
            x, y = planta.no_mapa(eixo_de(c) + 260.0, -230 + 150 * n)
            r = rumo_para(c, x, y)
            apertar_de(n, "Mover", math.sin(r), math.cos(r))
        yield
    yield from ate(lambda: len(vivos()) >= 6, 14.0)
    conferir("com quatro, vêm sete", len(vivos()) >= 6, quem_veio())
    yield from lutar_os_quatro(45.0)
    yield from quadros(1.5)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"video": (video,), "videoDosQuatro": (video_dos_quatro,)}

# PUNHOS DE SHAOLIN — o vídeo dos quatro na mesma tela (PC-10, passo 8): 2 Long e 2 Shen, cada um com o robô do PC-05.
# Aproveita o Tools/gravar-pc08.py e roda igual a ele, com -ExecCmds="py Tools/gravar-pc10.py". Os controles são fingidos.
# As duas primeiras ondas saem antes de gravar. O vídeo ("ROTEIRO") é: três andam até a onda maior, o quarto entra com
# Start no meio dela, o grupo se espalha e se junta, e o Mestre Sombra os recebe. O log dá os quadros da onda maior.
import types

import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"
exec(open(PASTA + "gravar-pc08.py", encoding="utf-8").read())
exec("def controle" + open(PASTA + "testar-pc10-no-play.py", encoding="utf-8").read().split("def controle")[1].split("def entrar_em_campo")[0])
ACOES["Entrar"] = unreal.load_asset(ENTRADA + "IA_Entrar")
# O chi que o especial pede e quando vale a pena: o Sopro do Long vai longe, a Tempestade do Shen é em volta.
ESPECIAL = {"long": (30, lambda d, juntas: 260 < d < 700), "shen": (35, lambda d, juntas: juntas > 1)}
robos, socorros = {}, [0] * 4


def quem_e(c):
    return str(combate(c).get_editor_property("lutador")).lower()


def dele(jogador):
    """O robô deste jogador: as mesmas funções, com o monge, os botões e o sorteio dele."""
    g = dict(globals())
    g.update(e={"long": corpo(jogador), "sombras": []}, apertar=lambda nome, x=1.0, y=0.0: apertar_de(jogador, nome, x, y), sorte=random.Random(7 + jogador))
    g["CHI_DO_ESPECIAL"], g["VALE_O_ESPECIAL"] = ESPECIAL[quem_e(corpo(jogador))]
    for f in (ir, de_frente, robo):
        g[f.__name__] = types.FunctionType(f.__code__, g, f.__name__, f.__defaults__)

    def dos_dele():
        """Cada um cuida de quem está mais perto dele que dos outros; sem ninguém, ajuda no resto."""
        todos = vivas()
        meus = [i for i in todos if min(corpos(), key=lambda c: distancia(i, c)) == g["e"]["long"]]
        return meus or todos
    g["vivas"] = dos_dele
    return g


def lutar():
    """Um quadro de luta: cada robô faz o seu, e quem está para cair ganha vida (os socorros vão para o diário)."""
    for n in range(4):
        c = corpo(n)
        if not c or not combate(c).esta_vivo():
            robos.pop(n, None)
            continue
        if vida(c) < 15:
            socorros[n] += 1
            combate(c).carregar_estado(60.0, combate(c).get_chi(), combate(c).get_pontos())
        if n not in robos:
            robos[n] = dele(n)["robo"](agora() + 200.0, 0.0)
        if next(robos[n], "acabou") == "acabou":
            robos.pop(n)


def andar(*rumos):
    """Um quadro andando: para cada jogador, para que lado (None: parado)."""
    for n, rumo in enumerate(rumos):
        if rumo is not None and corpo(n):
            meio = (-160, 160, 60, -60)[n]      # cada um na sua faixa do caminho
            apertar_de(n, "Mover", rumo, max(-0.5, min(0.5, (onde(corpo(n)).y - meio) / 100.0)))


def passar_ondas(quantas):
    """As primeiras ondas saem de cena antes de o vídeo começar."""
    d = e["diretor"]
    for tranca in (1262, 2887)[:quantas]:
        corpo(0).teleport(unreal.Vector(tranca, 0, 95), unreal.Rotator(0, 0, 0))
        yield from ate(d.esta_trancada, 2.0)
        yield from quadros(4.0)
        while d.esta_trancada():
            for i in vivas():
                i.destroy_actor()
            yield from quadros(0.2)


def tudo():
    d = e["diretor"]
    for linha in ("DisableAllScreenMessages", "pds.Controles 4", "r.VSync 0", "t.MaxFPS 60"):
        comando(linha)
    yield from quadros(1.0)
    for n in (1, 2):
        apertar_de(n, "Entrar")
        yield from quadros(0.3)
    yield from passar_ondas(2)
    yield from quadros(3.0)
    for n, x in enumerate((3420, 3300, 3180)):
        corpo(n).teleport(unreal.Vector(x, (-160, 160, 60)[n], 100), unreal.Rotator(0, 0, 0))
        combate(corpo(n)).restaurar()
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    comeco = agora()
    medida.append([])
    yield from quadros(1.0)
    while not d.esta_trancada() and agora() < comeco + 12.0:
        andar(1.0, 1.0, 1.0)
        yield
    luta, na_onda, entrou = agora(), len(medida[0]), None
    while d.esta_trancada() and agora() < luta + 60.0:
        if entrou is None and agora() > luta + 9.0:
            apertar_de(3, "Entrar")
            entrou = agora()
            log("aos %.1f s o quarto aperta Start" % (entrou - comeco))
        lutar()
        yield
    relatar("onda maior, com o teto de 60 fps", medida[0][na_onda:])
    robos.clear()
    log("aos %.1f s a onda acaba, e o grupo se espalha" % (agora() - comeco))
    # Dois correm na frente e dois ficam: a câmera se afasta. Depois os de trás alcançam, e ela volta.
    for segundos, rumos in ((3.2, (1.0, 1.0, None, None)), (3.4, (None, None, 1.0, 1.0))):
        for _ in quadros(segundos):
            andar(*rumos)
            yield
    while not d.esta_trancada() and agora() < comeco + 90.0:
        andar(1.0, 1.0, 1.0, 1.0)
        yield
    log("aos %.1f s chega a onda do Mestre" % (agora() - comeco))
    for _ in quadros(36.0):
        lutar()
        yield
    guardar_o_som()
    log("FIM em %.1f s: vidas %s, socorros %s" % (agora() - comeco, [d.get_vidas(c) for c in corpos()], socorros))

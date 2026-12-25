# PUNHOS DE SHAOLIN — o vídeo do menu, da escolha e do Shen em campo (PC-09, passo 8), jogado pelo teclado e pelo robô do PC-05.
# Aproveita o Tools/testar-pc09-no-play.py e roda como ele, sem o -UseFixedTimeStep e com -ResX=1920 -ResY=1080, em dois trechos:
#   -cenas=video       numa pasta de salvos vazia: título, menu, dificuldade, escolha do Shen e as duas primeiras ondas
#   -cenas=continuar   na pasta em que a parte "fase" do teste venceu a fase 1: o jogo aberto de novo, com o Continuar no menu
# O log diz quando gravar ("ROTEIRO") e quando parar ("FIM"); o ffmpeg junta os dois. O som sai em Saved/Gravacao, como no
# Tools/gravar-pc08.py: a tela e o som começam no mesmo quadro.
import os
import random
import time

import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())


def trecho_de(arquivo, de, ate_):
    return de + open(PASTA + "Tools/" + arquivo, encoding="utf-8").read().split(de)[1].split(ate_)[0]


exec(open(PASTA + "Tools/testar-pc09-no-play.py", encoding="utf-8").read())
exec(trecho_de("gravar-pc05.py", "def ir(alvo", "def vivas"))
exec(trecho_de("gravar-pc05.py", "def robo(", "def tudo"))
exec(trecho_de("gravar-pc07.py", "PASSOS_DA_CENA =", "\n"))
exec(trecho_de("gravar-pc08.py", "def vivas(", "def tudo"))
ASSENTAR, LIMITE = 12.0, 100.0
sorte = random.Random(11)
CHI_DO_ESPECIAL, VALE_O_ESPECIAL = 35, lambda d, juntas: d < 210      # a Tempestade do Bastão é em volta do corpo


def esperar_e(segundos, *teclas_):
    yield from quadros(segundos)
    for nome in teclas_:
        yield from tecla(nome)


def abrir_no_menu():
    """O menu é interface, e o escuro da câmera não o cobre: ele some até o som começar."""
    menu().set_render_opacity(0.0)
    yield from abrir_com_som()
    menu().set_render_opacity(1.0)


def video():
    yield from quadros(ASSENTAR)
    yield from abrir_no_menu()
    comeco = agora()
    yield from esperar_e(5.5, "espaco")
    for nome in ("baixo", "baixo", "cima", "cima"):
        yield from esperar_e(0.55, nome)
    yield from esperar_e(0.8, "enter")
    for nome in ("cima", "baixo"):
        yield from esperar_e(0.7, nome)
    yield from esperar_e(0.7, "enter")
    yield from esperar_e(3.5, "direita")
    yield from esperar_e(3.0, "enter")
    yield from esperar_mapa("L_Fase1_Patio")
    entrar_em_campo()
    log("aos %.1f s, o Shen em campo" % (agora() - comeco))
    combate(e["long"]).carregar_estado(120.0, 60, 0)      # a primeira Tempestade sai logo na primeira onda
    yield from quadros(1.5)
    socorros = yield from jogar(48.0, lambda: e["diretor"].get_onda() >= 2)
    yield from quadros(1.5)
    guardar_o_som()
    log("FIM em %.1f s: vida %.0f, socorros %d" % (agora() - comeco, vida(e["long"]), socorros))


def continuar():
    yield from quadros(ASSENTAR)
    yield from abrir_no_menu()
    yield from esperar_e(2.5, "espaco")
    yield from quadros(3.5)
    guardar_o_som()
    log("FIM: a primeira linha é %s" % acesa())


PARTES = {"video": (video,), "continuar": (continuar,)}

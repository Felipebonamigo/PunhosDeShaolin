# PUNHOS DE SHAOLIN — o vídeo do santuário (PC-17, PC-50 e PC-96): dois no mesmo teclado vencem a fase 1, escolhem cada um a sua
# habilidade, compram melhorias, um volta atrás para comprar mais, e os dois seguem. Usa o Tools/testar-pc17-no-play.py e roda como o
# Tools/gravar-pc12.py, com -cenas=video, abrindo pelo menu. O log diz o começo ("ROTEIRO") e o "FIM"; o som sai em Saved/Gravacao.
import os
import time

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc17-no-play.py", encoding="utf-8").read())
DO_08 = open(PASTA + "Tools/gravar-pc08.py", encoding="utf-8").read()
exec("def abrir_com_som" + DO_08.split("def abrir_com_som")[1].split("def anotar_a_trilha")[0])
exec("def guardar_o_som" + DO_08.split("def guardar_o_som")[1].split("def medir_a_onda_3")[0])
CONTROLES.update(video=0)
LIMITE = 125.0
# (tecla, segundos até a próxima): setas, Z e V são do jogador 1; WASD, J e U, do jogador 2.
APERTOS = (("D", 1.4), ("direita", 1.4), ("esquerda", 1.0), ("Z", 1.2), ("J", 1.4), ("baixo", 0.7), ("Z", 1.8), ("S", 0.5), ("S", 0.4), ("S", 0.4), ("S", 0.7), ("J", 1.8),
           ("V", 2.0), ("V", 0.9), ("baixo", 0.4), ("baixo", 0.4), ("baixo", 0.7), ("Z", 2.0), ("U", 1.6), ("V", 1.5))


def foto(nome):
    """No vídeo não se tira foto: ela prende o jogo por um instante."""


def video():
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate_a_luta("long")
    d = e["diretor"]
    yield from ondas()          # com um só: a conta de inimigos que a cena espera é a dele
    yield from tecla("J")
    yield from quadros(2.2)
    combate(e["long"]).carregar_estado(100.0, 0, 26000)
    yield from abrir_com_som()
    e["comeco"], e["ate"] = agora(), agora() + 300.0
    yield from fim_da_fase()
    yield from ate(d.esta_no_santuario, 40.0)
    log("aos %.1f s, o santuário" % (agora() - e["comeco"]))
    yield from quadros(3.5)
    for nome, depois in APERTOS:
        yield from tecla(nome)
        yield from quadros(depois)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"video": (video,)}

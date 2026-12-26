# PUNHOS DE SHAOLIN — o vídeo das armadilhas (PC-16, passo 6), na galeria L_Armadilhas: as 13, uma atrás da outra, com o Long jogando o
# clã nelas ou caindo ele mesmo. Entre uma e outra a tela escurece. Usa as cenas do Tools/testar-pc16-no-play.py e a gravação do
# Tools/gravar-pc08.py; roda como o Tools/gravar-pc12.py, com -cenas=video, abrindo pelo menu.
# O log diz o começo ("ROTEIRO"), cada armadilha e o "FIM"; o som sai em Saved/Gravacao.
import os
import time

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc16-no-play.py", encoding="utf-8").read())
DO_08 = open(PASTA + "Tools/gravar-pc08.py", encoding="utf-8").read()
exec("def abrir_com_som" + DO_08.split("def abrir_com_som")[1].split("def anotar_a_trilha")[0])
exec("def guardar_o_som" + DO_08.split("def guardar_o_som")[1].split("def medir_a_onda_3")[0])
CONTROLES.update(video=1)
LIMITE, ASSENTAR, ESCURO = 125.0, 10.0, 0.25


def foto(nome):
    """No vídeo não se tira foto: ela prende o jogo por um instante."""


def camera():
    return unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0)


def escurecer():
    camera().start_camera_fade(0.0, 1.0, ESCURO, unreal.LinearColor(0, 0, 0, 1), False, True)
    yield from quadros(ESCURO + 0.05)
    limpar()


def clarear():
    # O vão e o que fica no chão se veem de cima; o que é alto, mais de lado.
    # O abismo começa a 6 m do monge: só cabe na tela de mais longe.
    olhar_de(*{"abismo": (-32.0, 1750.0), "beirada": (-34.0, 1100.0), "raizes": (-26.0, 950.0)}.get(e["agora"].split(",")[0], (-15.0, 950.0)))
    yield from quadros(0.55)        # a câmera anda atrás do monge com atraso: chega ainda no escuro
    camera().start_camera_fade(1.0, 0.0, ESCURO, unreal.LinearColor(0, 0, 0, 1), False, False)
    log("aos %.1f s, %s" % (agora() - e["comeco"], e["agora"]))
    yield from quadros(0.7)


def jogada(id_, longe=330.0, giro=0.0, quem="Sombra", depois=2.0, em_volta=()):
    e["agora"] = id_
    yield from escurecer()
    x, y, _ = planta.ONDE[id_]
    for dx, dy, outro in em_volta:
        chamar(x + dx, dy, 180.0 if dx > 0 else 0.0, outro)
    yield from jogar_em(id_, longe, giro, quem, depois, pronto=clarear)


def na_escadaria():
    e["agora"] = "escadaria"
    yield from escurecer()
    x, p = planta.ONDE["escadaria"][0], e["long"]
    s = chamar(X + 100, 0.0, 180.0, "Garra")
    p.teleport(unreal.Vector(x - 480, 0, ALTURA + planta.ALTO), unreal.Rotator(0, 0, 0))
    s.teleport(unreal.Vector(x - 385, 0, ALTURA + planta.ALTO), unreal.Rotator(0, 0, 180))
    yield from clarear()
    apertar("Agarrar")
    yield from quadros(0.3)
    apertar("Soco")
    yield from quadros(2.8)


def preso_nas_raizes():
    e["agora"] = "raizes"
    yield from escurecer()
    x, p = planta.ONDE["raizes"][0], e["long"]
    por_em_pe(p, x - 420, 0)
    yield from clarear()
    fim = agora() + 3.6
    while agora() < fim:
        apertar("Mover", 0.8)
        yield


def no_relogio_de(id_, marca, com, depois):
    """Espera o aviso acender e fica: um sai a tempo, e quem é do clã leva."""
    e["agora"] = id_
    yield from escurecer()
    x, p = planta.ONDE[id_][0], e["long"]
    por_em_pe(p, x - 30, 60)
    for dx, dy in com:
        chamar(x + dx, dy, 180.0 if dx > 0 else 0.0)
    olhar_de(-24.0 if id_ == "ritual" else -15.0, 1050.0)
    yield from ate(lambda: not efeitos(marca), 5.0)
    # O relógio delas é longo: a tela só abre quando falta pouco para o aviso.
    yield from ate(lambda: bool(efeitos(marca)), 12.0)
    camera().start_camera_fade(1.0, 0.0, 0.15, unreal.LinearColor(0, 0, 0, 1), False, False)
    log("aos %.1f s, %s" % (agora() - e["comeco"], id_))
    yield from quadros(0.55)
    fim = agora() + depois
    while agora() < fim:
        if id_ != "troncos" and onde(p).x > x - 330:
            apertar("Mover", -1.0)
        yield


def cair_no_vao():
    """O monge também cai: volta pela beirada."""
    e["agora"] = "beirada, com o monge"
    yield from escurecer()
    x, _, _ = planta.ONDE["beirada"]
    p = e["long"]
    por_em_pe(p, x, 60, -90)
    yield from clarear()
    fim = agora() + 2.4
    while agora() < fim:
        if onde(p).z > 60 and agora() < fim - 1.4:
            apertar("Mover", 0.0, 1.0)
        yield


def video():
    yield from na_galeria()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    e["ate"] = agora() + 400.0
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from jogada("braseiro", quem="Garra")
    yield from jogada("sino", giro=-90.0, quem="Garra", depois=2.6, em_volta=((-300, -170, "Sombra"), (300, -140, "Sombra"), (410, -300, "Sombra")))
    yield from jogada("estacas", depois=2.2)
    yield from jogada("espetos", depois=2.2)
    yield from jogada("correntes", quem="Garra", depois=2.6)
    yield from jogada("vitral", 340.0, -90.0, "Garra", 2.2)
    yield from preso_nas_raizes()
    yield from no_relogio_de("raio", "NS_Arm_Marca", ((70, -30), (-40, -70)), 2.6)
    yield from no_relogio_de("ritual", "NS_Arm_Chamado", ((90, -60), (-90, 70), (0, -120)), 3.2)
    yield from jogada("abismo", 1000.0, depois=2.6)
    yield from cair_no_vao()
    yield from jogada("beirada", 700.0, -90.0, depois=2.4)
    yield from no_relogio_de("troncos", "NS_Arm_Treme", ((120, -90), (220, 120)), 4.2)
    yield from na_escadaria()
    yield from quadros(1.0)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


PARTES = {"video": (video,)}

# PUNHOS DE SHAOLIN — o vídeo da prova do caminho contínuo (PC-99): o Long vence a onda do pátio, toca os três sinos, desce a escadaria em
# curva e luta no bambuzal, sem corte nem tela de carregamento. Usa as cenas do Tools/testar-pc99-no-play.py e a gravação do
# Tools/gravar-pc08.py; roda como o Tools/gravar-pc12.py, com -cenas=video.
import os
import time

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc99-no-play.py", encoding="utf-8").read())
DO_08 = open(PASTA + "Tools/gravar-pc08.py", encoding="utf-8").read()
exec("def abrir_com_som" + DO_08.split("def abrir_com_som")[1].split("def anotar_a_trilha")[0])
exec("def guardar_o_som" + DO_08.split("def guardar_o_som")[1].split("def medir_a_onda_3")[0])
CONTROLES.update(video=1)
LIMITE = 150.0


def foto(nome):
    """No vídeo não se tira foto: ela prende o jogo por um instante."""


def marca(texto):
    log("aos %.1f s, %s" % (agora() - e["comeco"], texto))


def tocar_andando(nota):
    eixo = [s for s in planta.SINOS if s[0] == nota][0][1]
    yield from ir_ate(eixo, planta.LADO_DO_SINO + 95)
    yield from esperar_livre(e["long"])
    e["long"].set_actor_rotation(unreal.Rotator(0, 0, -90), False)
    apertar("Soco")
    marca("sino %d" % nota)
    yield from quadros(0.9)


def aquecer_o_sangue():
    """Pelo editor, o material de uma mancha só carrega quando ela aparece: a primeira saía verde. No executável já vai pronto."""
    for nome in ("C:/Program",
                 "Files/Git/Game/PunhosDeShaolin/Efeitos/M_Sangue_Gota",
                 "/Game/PunhosDeShaolin/Efeitos/M_Sangue_Nevoa",
                 "/Game/PunhosDeShaolin/Efeitos/M_Sangue_Poca",
                 "/Game/PunhosDeShaolin/Efeitos/M_Sangue_Respingo"):
        m = unreal.load_asset(nome)
        if m and m.get_base_material().get_editor_property("material_domain") == unreal.MaterialDomain.MD_DEFERRED_DECAL:
            unreal.GameplayStatics.spawn_decal_at_location(mundo_do_jogo(), m, unreal.Vector(20, 40, 40), unreal.Vector(300, 0, 0), unreal.Rotator(0, -90, 0), 3.0)


def video():
    yield from na_prova()
    aquecer_o_sangue()
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    p, portao = e["long"], e["portao"]
    yield from quadros(8.0)
    por_no(p, 250)
    yield from quadros(1.5)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(0.6)
    yield from ir_ate(1270, 0)
    marca("primeira onda")
    yield from ate(lambda: len(vivos()) >= 3, 5.0)
    yield from lutar(24.0)
    marca("o portão")
    yield from ir_ate(2400, 60)
    yield from ate(portao.esta_acordado, 3.0)
    yield from quadros(3.4)         # a melodia inteira
    for nota in range(3):
        yield from tocar_andando(nota)
    yield from ate(portao.da_passagem, 8.0)
    marca("aberto")
    yield from ir_ate(2950, 0)
    yield from ir_no_caminho(p, 8220, 30.0)
    marca("bambuzal")
    yield from ate(lambda: len(vivos()) >= 3, 6.0)
    yield from lutar(20.0)
    yield from quadros(1.5)
    guardar_o_som()
    log("FIM em %.1f s" % (agora() - e["comeco"]))


def video_dos_quatro():
    """Os quatro descem a escadaria juntos até a mata, cada um pelo seu lado do caminho."""
    yield from na_prova(4)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    aquecer_o_sangue()
    portao, lados = e["portao"], (-230, 190, -40, 330)
    yield from primeira_onda()
    for n, c in enumerate(corpos()):        # os quatro: o limite do grupo segura quem vai sozinho
        por_no(c, 2150 + 70 * n, -150 + 100 * n)
    yield from ate(portao.lugar_seguinte_pronto, 25.0)
    for n in range(3):
        yield from tocar(n)
        conferir("tocou o sino %d" % n, portao.get_passo() > n or portao.da_passagem(), (portao.get_passo(), [round(eixo_de(c)) for c in corpos()]))
    yield from ate(portao.da_passagem, 15.0)
    conferir("o portão abriu", portao.da_passagem(), portao.get_passo())
    for n, c in enumerate(corpos()):
        por_no(c, 2950 - 110 * n, lados[n] * 0.6)
    yield from quadros(8.0)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(0.5)
    fim, fora = agora() + 24.0, 0
    while agora() < fim and min(eixo_de(c) for c in corpos()) < 7900:
        for n, c in enumerate(corpos()):
            no_portao = 2600 < eixo_de(c) < 3500
            x, y = planta.no_mapa(eixo_de(c) + 260.0, lados[n] * (0.5 if no_portao else 1.0))
            rumo = math.atan2(y - onde(c).y, x - onde(c).x) - math.radians(rumo_da_camera())
            apertar_de(n, "Mover", math.sin(rumo), math.cos(rumo))
        fora += bool(fora_da_tela(corpos()))
        yield
    conferir("os quatro chegaram à mata", min(eixo_de(c) for c in corpos()) >= 7900, [round(eixo_de(c)) for c in corpos()])
    marca("na mata")
    yield from ate(lambda: len(vivos()) >= 4, 5.0)
    fim, k = agora() + 12.0, 0
    while agora() < fim and vivos():
        k += 1
        for n, c in enumerate(corpos()):
            i = min(vivos(), key=lambda q: distancia(c, q), default=None)
            if not i:
                break
            if vida(c) < 45:
                combate(c).carregar_estado(80.0, 60, 0)
            forca = 1.0 if distancia(c, i) > 125 else 0.3
            rumo = math.atan2(onde(i).y - onde(c).y, onde(i).x - onde(c).x) - math.radians(rumo_da_camera())
            apertar_de(n, "Mover", forca * math.sin(rumo), forca * math.cos(rumo))
            if forca < 1 and k % 16 == 4 * n:
                apertar_de(n, "Chute" if k % 80 == 4 * n else "Soco")
        yield
    yield from quadros(1.5)
    guardar_o_som()
    conferir("andando, os quatro na tela", fora == 0, fora)
    log("FIM em %.1f s" % (agora() - e["comeco"]))


CONTROLES.update(videoDosQuatro=4)
PARTES = {"video": (video,), "videoDosQuatro": (video_dos_quatro,)}

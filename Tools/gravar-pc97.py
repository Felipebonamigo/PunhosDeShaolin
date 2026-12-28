# PUNHOS DE SHAOLIN — o vídeo do Rastro de Brasa (PC-97), na primeira arena do Pátio: o Sopro sozinho, os Sombras que atravessam o fogo e
# o bando de lobos. Aproveita o Tools/gravar-pc82.py e roda como ele, com -cenas=brasa. O som sai em Saved/Gravacao.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc82.py", encoding="utf-8").read())
CONTROLES.update(brasa=1)
CLA = [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("Sombra", "LoboRaiz")]


def soprar():
    """O Long para, com chi, virado para o fim da arena, e sopra."""
    p = e["long"]
    yield from esperar_livre(p)
    p.teleport(onde(p), unreal.Rotator(0, 0, 0))
    combate(p).carregar_estado(max(vida(p), 70.0), 60, combate(p).get_pontos())
    yield from quadros(0.1)
    apertar("Especial")


def leva(quem, lugares, limite):
    p = e["long"]
    for x, y in lugares:
        entrar(quem, onde(p).x + x, float(y))
    log("aos %.1f s, entram %d %s" % (agora() - e["comeco"], len(lugares), quem))
    yield from quadros(0.35)
    yield from soprar()
    yield from quadros(3.2)          # eles atravessam o corredor
    yield from lutar(limite, lambda: len(vivas()) <= 1)


def video():
    # Do menu, como no teste: no Pátio já aberto, esperar o Pátio de novo passaria na hora, com o Long velho.
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    if monge() != "long":
        yield from tecla("direita")
    j = jogo()
    j.abrir_fase(2)                 # o primeiro santuário já abriu: dá para escolher; ela troca de mapa, e o vídeo é no Pátio
    log("a habilidade: %s" % j.escolher_habilidade(0, "rastroDeBrasa"))
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Fase1_Patio")
    yield from esperar_mapa("L_Fase1_Patio")
    entrar_em_campo()
    p = e["long"]
    e["ate"] = agora() + 400.0
    yield from ate(lambda: not quem_dirige().esta_na_historia(), 45.0)
    e["diretor"].set_editor_property("fase", 0)
    levar(ARENA + 12)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate(lambda: len(vivas()) >= 2, 12.0)
    da_onda = list(vivas())
    for i in da_onda:               # ficam longe, sem brigar, para a arena seguir trancada
        i.set_editor_property("ia_ligada", False)
        i.teleport(unreal.Vector(ARENA + 1150, 520.0 if onde(i).y > 0 else -520.0, ALTURA), unreal.Rotator(0, 0, 180))
    levar(ARENA - 600)
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(0.8)
    yield from soprar()
    yield from quadros(4.6)
    for i in da_onda[1:]:
        i.destroy_actor()
    yield from leva("Sombra", ((800, -60), (930, 60), (1050, -20)), 9.0)
    for i in vivas():
        if i != da_onda[0]:
            i.destroy_actor()
    yield from esperar_livre(p)
    levar(ARENA - 600)
    yield from quadros(0.6)
    yield from leva("LoboRaiz", ((900, -70), (1000, 70), (1100, 0)), 9.0)
    yield from quadros(1.5)
    guardar_o_som()
    log("FIM em %.1f s: vida %.0f" % (agora() - e["comeco"], vida(p)))


PARTES = {"brasa": (video,)}

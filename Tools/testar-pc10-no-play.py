# PUNHOS DE SHAOLIN — até 4 monges na mesma tela, jogado sozinho (PC-10, passo 7), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc09-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc10-no-play.py".
# -cenas diz a parte: grupo (quatro escolhidos no menu), entrada (um sozinho, e quem chega com Start no meio da luta) ou
# teclado (nenhum controle: dois no mesmo teclado, com teclas de verdade).
# Os controles são fingidos (pds.Controles): aqui se conferem a conta e a luta; o aparelho, só na mão.
import math

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc09-no-play.py", encoding="utf-8").read())
CARTAO = "pc10"
CONTROLES.update(grupo=4, piso=4, entrada=4, teclado=0)
ACOES["Entrar"] = unreal.load_asset(ENTRADA + "IA_Entrar")
VISTO = unreal.SlateVisibility.HIT_TEST_INVISIBLE


def controle(jogador):
    return unreal.GameplayStatics.get_player_controller_from_id(mundo_do_jogo(), jogador)


def corpo(jogador):
    """O lutador do jogador (0 a 3), ou None se ele está fora."""
    c = controle(jogador)
    return c.get_controlled_pawn() if c else None


def corpos():
    return [c for c in map(corpo, range(4)) if c]


def entrar_em_campo():
    e["long"], e["diretor"], e["sombras"] = corpo(0), do_mundo(unreal.PDSDiretorDaFase)[0], []


def quem_e(jogador):
    return str(combate(corpo(jogador)).get_editor_property("lutador")).lower()


def painel(jogador):
    return tela(unreal.PDSTelaDaLuta).get_editor_property("painel%d" % (jogador + 1))


def convidados():
    """Os jogadores (0 a 3) com "Aperte Start" no canto."""
    return [n for n in range(4) if painel(n).get_editor_property("convite").get_visibility() == VISTO]


def por_em(*lugares):
    """Cada monge no seu (x, y), virado para a frente da fase."""
    for c, (x, y) in zip(corpos(), lugares):
        c.teleport(unreal.Vector(x, y, ALTURA), unreal.Rotator(0, 0, 0))


def longe_da_camera():
    """A distância da câmera ao que ela olha, com o grupo todo na linha do meio."""
    camera = e["diretor"].get_editor_property("camera")
    return abs(camera.get_world_location().y) / math.cos(math.radians(camera.get_world_rotation().pitch))


def fora_da_tela(quem):
    """Quem não aparece inteiro."""
    t, fora = unreal.WidgetLayoutLibrary.get_viewport_size(mundo_do_jogo()), []
    for ator in quem:
        pontos = [unreal.GameplayStatics.project_world_to_screen(controle(0), onde(ator) + unreal.Vector(0, 0, z)) for z in (-85, 85)]
        if not all(p and 0 < p.x < t.x and 0 < p.y < t.y for p in pontos):
            fora.append(ator.get_name())
    return fora


def fim_do_piso():
    """(até onde a borda de baixo da tela enxerga o chão, até onde vai o piso), no lado da câmera, em cm."""
    t = unreal.WidgetLayoutLibrary.get_viewport_size(mundo_do_jogo())
    vista = []
    for x in (1, t.x / 2, t.x - 1):
        de, rumo = unreal.GameplayStatics.deproject_screen_to_world(controle(0), unreal.Vector2D(x, t.y - 1))
        vista.append(de.y - rumo.y * de.z / rumo.z)
    lajes = [a.static_mesh_component.get_world_location().y for a in do_mundo(unreal.StaticMeshActor)
             if a.static_mesh_component.static_mesh and a.static_mesh_component.static_mesh.get_name() == "SM_Lajes"]
    return round(max(vista)), round(max(lajes)) + 200


# ── Os quatro, desde o menu ───────────────────────────────────────────────────────────────────────────────
def lado_a_lado():
    j = jogo()
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    # O botão de cada controle não dá para apertar daqui: eles entram pela mesma função que ele chama.
    for n in (1, 2, 3):
        j.entrar_jogador(n)
    yield from quadros(1.0)
    ids = [monge(n) for n in range(4)]
    conferir("na escolha, cada um entra no monge seguinte", ids == ["long", "shen", "long", "shen"], ids)
    foto("escolha")
    for n in range(4):
        j.confirmar_monge(n)
    yield from esperar_mapa("L_Fase1_Patio")
    entrar_em_campo()
    conferir("os quatro estão na luta", len(corpos()) == 4, len(corpos()))
    conferir("cada um com o monge que escolheu", [quem_e(n) for n in range(4)] == ids, [quem_e(n) for n in range(4)])
    partidas = {str(p.get_editor_property("player_start_tag")): p for p in do_mundo(unreal.PlayerStart)}
    desvio = [round(distancia(corpo(n), partidas[str(n + 1)])) for n in range(4)]
    conferir("cada um na sua partida", max(desvio) < 30, desvio)
    perto = min(distancia(a, b) for a in corpos() for b in corpos() if a != b)
    conferir("ninguém dentro do outro", perto > 70, round(perto))
    cheios = [painel(n).get_editor_property("faixa").get_visibility() == VISTO for n in range(4)]
    conferir("um painel para cada um, sem convite", all(cheios) and not convidados(), (cheios, convidados()))
    marcas = [painel(n).get_editor_property("marca").get_editor_property("color_and_opacity") for n in range(4)]
    cores = [(round(c.r, 2), round(c.g, 2), round(c.b, 2)) for c in marcas]
    conferir("cada painel na sua cor", len(set(cores)) == 4, cores)
    yield from quadros(1.0)
    foto("partida")
    yield from quadros(0.3)     # a foto sai um pouco depois do pedido


def onda_maior():
    d, luta = e["diretor"], do_mundo(unreal.PDSSubsistemaLuta)[0]
    por_em((1262, 0), (700, 300), (1100, -300), (1800, 300))
    yield from ate(lambda: len(vivos()) == 5, 12.0)
    conferir("com quatro, três Sombras a mais", d.esta_trancada() and len(vivos()) == 5, len(vivos()))
    yield from quadros(1.5)
    alvos, fichas, fugiu, fotografou = set(), 0, set(), False
    comecou = agora()
    while agora() < comecou + 7.0:
        yield
        fichas = max(fichas, luta.get_atacantes())
        alvos |= {i.get_alvo().get_name() for i in vivos() if i.get_alvo()}
        fugiu |= set(fora_da_tela(corpos()))
        if not fotografou and agora() > comecou + 3.0:
            fotografou = True
            foto("onda")
    conferir("os inimigos se dividem entre os monges", len(alvos) >= 3, sorted(alvos))
    conferir("as fichas de ataque continuam duas", 1 <= fichas <= 2, fichas)
    conferir("na arena, nenhum monge sai da tela", not fugiu, sorted(fugiu))
    dormir()
    for _ in range(3):      # quem estava defendendo segura o primeiro soco
        for i in vivos():
            yield from derrubar(i)
    yield from ate(lambda: not d.esta_trancada(), 10.0)
    conferir("a arena abre", not d.esta_trancada(), d.esta_trancada())


def camera_do_grupo():
    for c in corpos():
        combate(c).restaurar()
    yield from esperar_livre(*corpos())
    juntos = ((1500, 0), (1600, 0), (1700, 0), (1800, 0))
    por_em(*juntos)
    yield from quadros(2.5)
    conferir("juntos, a câmera fica perto", 880 < longe_da_camera() < 960, round(longe_da_camera()))
    foto("juntos")
    yield from quadros(0.3)     # a foto sai um pouco depois do pedido
    por_em((1420, 0), (1900, 0), (2350, 0), (2800, 0))
    yield from quadros(2.5)
    conferir("espalhados, ela se afasta", 1480 < longe_da_camera() < 1650, round(longe_da_camera()))
    conferir("e todos cabem na tela", not fora_da_tela(corpos()), fora_da_tela(corpos()))
    foto("espalhados")
    yield from quadros(0.3)     # a foto sai um pouco depois do pedido
    por_em(*juntos)
    yield from quadros(2.5)
    conferir("juntos de novo, ela volta", 880 < longe_da_camera() < 960, round(longe_da_camera()))


def ninguem_foge():
    por_em((1500, 0), (1300, 0), (1400, -200), (1400, 200))
    for _ in quadros(3.5):
        apertar("Mover", 1.0, 0.0)
        yield
    longe = onde(corpo(0)).x - onde(corpo(1)).x
    conferir("quem corre sozinho para no limite do grupo", 1300 < longe < 1415, round(longe))
    conferir("ainda na tela, como o último", not fora_da_tela(corpos()), fora_da_tela(corpos()))


def quem_cai_volta():
    """O terceiro cai longe dos outros e volta junto deles."""
    c = corpo(2)
    por_em((1500, 0), (1600, 0), (2500, 0), (1700, 0))
    yield from quadros(0.3)
    e["long"], tinham = c, [e["diretor"].get_vidas(x) for x in corpos()]
    yield from morrer()
    e["long"] = corpo(0)
    yield from ate(lambda: combate(c).esta_vivo(), 4.0)
    meio = sum(onde(x).x for x in corpos() if x != c) / 3
    conferir("volta perto do grupo, que pode ter andado", combate(c).esta_vivo() and abs(onde(c).x - meio) < 300, (round(meio), round(onde(c).x)))
    ficaram = [e["diretor"].get_vidas(x) for x in corpos()]
    conferir("com uma vida a menos, só ele", [a - b for a, b in zip(tinham, ficaram)] == [0, 0, 1, 0], (tinham, ficaram))


def piso_ate_a_borda():
    """Espalhados em cada trecho entre as ondas: a câmera recua ao máximo, e o piso tem de encher a tela."""
    d = e["diretor"]
    for tranca, trechos in ((1262, (1420,)), (2887, (2950, 3200)), (4637, (4750, 5180))):
        por_em(*((tranca, y) for y in (-240, -80, 80, 240)))
        yield from ate(d.esta_trancada, 3.0)
        yield from quadros(4.0)
        while d.esta_trancada():
            for i in vivos():
                i.destroy_actor()
            yield from quadros(0.2)
        for x in trechos:
            por_em((x, 0), (x + 480, 0), (x + 930, 0), (x + 1380, 0))
            yield from quadros(2.5)
            vista, piso = fim_do_piso()
            conferir("espalhados em %d, o piso passa da borda de baixo da tela" % x, vista < piso, (vista, piso))
    foto("piso")
    yield from quadros(0.3)


# ── Um sozinho, e quem chega ──────────────────────────────────────────────────────────────────────────────
def chega(jogador, quem):
    antes = convidados()
    conferir("o canto do jogador %d convida" % (jogador + 1), jogador in antes, antes)
    apertar_de(jogador, "Entrar")
    yield from quadros(0.2)
    c = corpo(jogador)
    if not c:
        raise RuntimeError("o Start do jogador %d não o pôs na luta" % (jogador + 1))
    conferir("com Start, o jogador %d entra de %s" % (jogador + 1, quem), quem_e(jogador) == quem, quem_e(jogador))
    outros = [x for x in corpos() if x != c]
    meio = sum(onde(x).x for x in outros) / len(outros)
    conferir("perto do grupo e intocável", abs(onde(c).x - meio) < 300 and combate(c).esta_intocavel(), (round(onde(c).x - meio), combate(c).esta_intocavel()))
    foto("entrou_%d" % (jogador + 1))
    yield from quadros(0.8)
    conferir("o convite dele some e o painel aparece", jogador not in convidados() and painel(jogador).get_editor_property("faixa").get_visibility() == VISTO, convidados())


def no_meio_da_luta():
    yield from ate_a_luta("long")
    d, texto_ = e["diretor"], painel(1).get_editor_property("convite")
    yield from quadros(1.0)
    conferir("um jogador, e os outros três cantos convidam", (len(corpos()), convidados()) == (1, [1, 2, 3]), (len(corpos()), convidados()))
    conferir("com as palavras certas", str(texto_.get_text()) == "Aperte Start para entrar", texto_.get_text())
    foto("convite")
    levar(1240)     # longe do trecho do portão, onde a câmera abre
    yield from quadros(2.5)
    conferir("com um só, a câmera fica perto", 880 < longe_da_camera() < 960, round(longe_da_camera()))
    yield from chega(1, "shen")
    levar(1262)
    yield from ate(lambda: len(vivos()) == 3, 12.0)
    conferir("com dois, uma Sombra a mais", len(vivos()) == 3, len(vivos()))
    dormir()
    # O quarto entra antes do terceiro, com a arena trancada.
    yield from chega(3, "long")
    conferir("dentro da arena", d.esta_trancada() and 62 <= onde(corpo(3)).x <= 2462, round(onde(corpo(3)).x))
    yield from chega(2, "long")
    conferir("ninguém mais a convidar", not convidados(), convidados())


# ── Dois no mesmo teclado ─────────────────────────────────────────────────────────────────────────────────
def age(c):
    return est(c) if est(c) != "LIVRE" else "NO AR" if c.get_movement_component().is_falling() else "ANDANDO" if c.get_velocity().length() > 100 else ""


def durante(nome, segundos=0.15):
    """O que cada um dos dois fez enquanto a tecla estava apertada: (o Long, o Shen)."""
    fez = (set(), set())
    for _ in tecla(nome, segundos):
        for f, c in zip(fez, corpos()):
            f.add(age(c))
        yield
    yield from esperar_livre(*corpos())
    yield from quadros(0.5)
    return [sorted(f - {""}) for f in fez]


def dois_no_teclado():
    yield from ate_a_luta("long")
    yield from quadros(1.0)
    conferir("sem controle nenhum, ninguém é convidado", not convidados(), convidados())
    x = onde(e["long"]).x
    yield from tecla("D", 0.4)
    conferir("sozinho, o D não anda com o Long", abs(onde(e["long"]).x - x) < 5, round(onde(e["long"]).x - x))
    yield from tecla("direita", 0.4)
    conferir("a seta anda", onde(e["long"]).x > x + 80, round(onde(e["long"]).x - x))
    yield from tecla("J")
    yield from quadros(0.3)
    if len(corpos()) != 2:
        raise RuntimeError("o J não pôs o jogador 2 na luta")
    conferir("o J faz o jogador 2 entrar, de Shen", quem_e(1) == "shen", quem_e(1))
    yield from quadros(2.2)     # os 2 s intocável
    por_em((600, -250), (600, 250))
    for c in corpos():
        combate(c).set_editor_property("chi_infinito", True)
    yield from quadros(0.4)
    foto("dois_no_teclado")
    for botao, do_um, do_dois, faz in (("anda", "direita", "D", "ANDANDO"), ("soca", "Z", "J", "ATACANDO"), ("chuta", "X", "K", "ATACANDO"), ("solta o especial", "C", "L", "ATACANDO"),
                                       ("defende", "B", "I", "DEFENDENDO"), ("pula", "espaco", "H", "NO AR")):
        for n, qual in enumerate((do_um, do_dois)):
            fez = yield from durante(qual)
            conferir("%s %s com o jogador %d, e só com ele" % (qual, botao, n + 1), fez[n] == [faz] and not fez[1 - n], fez)
    for n, qual in enumerate(("V", "U")):
        c = corpo(n)
        por_em((600, -250), (600, 250))
        alvo = chamar(710, (-250, 250)[n])
        yield from quadros(0.4)
        yield from tecla(qual)
        yield from quadros(0.25)
        conferir("%s agarra com o jogador %d" % (qual, n + 1), (est(c), est(alvo)) == ("AGARRANDO", "AGARRADO"), (est(c), est(alvo)))
        alvo.destroy_actor()
        yield from esperar_livre(c)
    for parada in (True, False):
        yield from tecla("esc")
        yield from quadros(0.3)
        visto = unreal.GameplayStatics.is_game_paused(mundo_do_jogo())
        conferir("o Esc para a luta" if parada else "e o Esc a traz de volta", visto == parada, visto)


PARTES = {"grupo": (lado_a_lado, onda_maior, camera_do_grupo, ninguem_foge, quem_cai_volta), "piso": (lado_a_lado, piso_ate_a_borda), "entrada": (no_meio_da_luta,), "teclado": (dois_no_teclado,)}

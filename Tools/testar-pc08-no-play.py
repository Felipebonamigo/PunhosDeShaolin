# PUNHOS DE SHAOLIN — o Pátio do Templo jogado sozinho do começo ao fim (PC-08, passo 5), com o veredito no log ([SOMBRA]).
# Usa os ajudantes dos testes do PC-05 e do PC-07 e roda igual a eles, com -ExecCmds="py Tools/testar-pc08-no-play.py"
# Os inimigos ficam sem pensar e com 1 de vida: aqui se confere a fase (ondas, vidas, itens, telas), não a luta.
# Primeiro perde o jogo de propósito, porque o "Tentar de novo" reabre o mapa; depois joga a fase até o fim.
import math

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc07-no-play.py", encoding="utf-8").read())
MAPA = "/Game/PunhosDeShaolin/Mapas/L_Fase1_Patio"
ACOES["Pausar"] = unreal.load_asset(ENTRADA + "IA_Pausar")
ALTURA = 95     # o meio do corpo do monge acima do chão, com folga
# (onde começa, se tranca, quem luta), de Data/Ondas.csv com um jogador. A Garra que avisa cai antes de fugir, então a quarta luta vem sem ela.
ONDAS = [(1300, False, ["sombra"] * 2), (2900, False, ["sombra"] * 3), (3900, False, ["garra"]), (4700, True, ["bruto", "sombra", "sombra"]),
         (6625, True, ["mestresombra", "sombra", "sombra"])]


def foto(nome):
    e["fotos"] += 1
    unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, "pc08_%02d_%s.png" % (e["fotos"], nome))


def vivos():
    # Um corpo que está saindo do mapa ainda aparece na lista, já sem o combate.
    return [i for i in do_mundo(unreal.PDSInimigo) if combate(i) and combate(i).esta_vivo()]


def tela(classe):
    return [t for t in do_mundo(classe) if t.is_in_viewport()][0]


def dormir():
    for i in vivos():
        i.set_editor_property("ia_ligada", False)


def levar(x, y=0.0):
    """Põe o Long no chão em x (no terraço, 120 mais alto)."""
    e["long"].teleport(unreal.Vector(x, y, ALTURA + (122 if x > 8430 else 0)), unreal.Rotator(0, 0, 0))


def derrubar(inimigo):
    """Um soco do Long em quem ficou com 1 de vida; o chefe acaba na cena final, que se fecha sozinha."""
    long_, p = e["long"], onde(inimigo)
    combate(long_).restaurar()
    yield from esperar_livre(long_)
    # Do lado que estiver vago: o teleporte recusa um lugar com alguém dentro.
    for dx, dy, giro in ((-110, 0, 0), (110, 0, 180), (0, -110, 90), (0, 110, -90)):
        if long_.teleport(unreal.Vector(p.x + dx, p.y + dy, ALTURA), unreal.Rotator(0, 0, giro)):
            break
    yield
    combate(inimigo).carregar_estado(1.0, 0, 0)
    combate(long_).iniciar_golpe("soco1")
    yield from ate(lambda: not combate(inimigo).esta_vivo(), 1.0)


def comeco():
    d, t = e["diretor"], tela(unreal.PDSTelaDaLuta)
    yield from quadros(0.6)
    conferir("o nome da fase aparece", str(t.get_editor_property("aviso").get_text()) == "PÁTIO DO TEMPLO", t.get_editor_property("aviso").get_text())
    painel = [t.get_editor_property("painel%d" % n).get_editor_property("faixa").get_visibility() for n in (1, 2, 3, 4)]
    conferir("só o painel do jogador 1", [v != unreal.SlateVisibility.COLLAPSED for v in painel] == [True, False, False, False], painel)
    conferir("cinco lutas, três vidas", (d.get_total_de_ondas(), d.get_vidas(e["long"])) == (5, 3), (d.get_total_de_ondas(), d.get_vidas(e["long"])))
    conferir("nada trancado no começo", not d.esta_trancada(), d.esta_trancada())
    foto("portao")
    # A conta que põe todos na tela supõe esta largura vista (MeiaLarguraPorDistancia); a janela do Play não é 16:9.
    quem, camera = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0), unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0)
    giro, (largura, altura) = camera.get_camera_rotation(), quem.get_viewport_size()
    beira = unreal.GameplayStatics.project_world_to_screen(quem, camera.get_camera_location() + unreal.MathLibrary.get_forward_vector(giro) * 1000
                                                           + unreal.MathLibrary.get_right_vector(giro) * 520.57, False)
    conferir("a largura vista é a da conta da câmera", bool(beira) and abs(beira.x - largura) < 4, (beira and round(beira.x), "de %dx%d" % (largura, altura)))
    # Visto no primeiro vídeo: a caixa de acerto do ensaio desenhada na tela e o milhar à inglesa ("5,210").
    conferir("sem a caixa de acerto na tela", not combate(e["long"]).get_editor_property("mostrar_acerto"), combate(e["long"]).get_editor_property("mostrar_acerto"))
    combate(e["long"]).carregar_estado(100.0, 0, 12345)
    yield from quadros(0.2)
    pontos = str(t.get_editor_property("painel1").get_editor_property("pontos").get_text())
    conferir("milhar com ponto", pontos == "12.345", pontos)
    combate(e["long"]).carregar_estado(100.0, 0, 0)


def sons():
    """Os vídeos até o PC-07 saíram mudos: as listas de som dos lutadores estavam vazias, e o pátio não tinha ambiente."""
    lutadores = {"long": e["long"]}
    lutadores.update({str(k): unreal.get_default_object(v) for k, v in e["diretor"].get_editor_property("inimigos").items()})
    mudos = ["%s: %s" % (n, c) for n, p in lutadores.items() for c in ("impacto_de_pancada", "pano", "bloqueio", "osso")
             if not len(p.get_editor_property("som").get_editor_property(c))]
    conferir("a pancada se ouve em todos", len(lutadores) >= 5 and not mudos, (sorted(lutadores), mudos))
    tocando_ = [str(a.get_actor_label()) for a in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.AmbientSound)
                if a.get_editor_property("audio_component").is_playing()]
    conferir("a noite toca, com o fogo perto dos braseiros", len(tocando_) >= 2, sorted(tocando_))
    yield


def fundo():
    """A serra de malha sumia na névoa e o céu ficava chapado: agora é pintura, e o quadro nunca pode passar da beira dela."""
    cartoes = {str(a.get_actor_label()): a for a in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.StaticMeshActor)
               if str(a.get_actor_label()).startswith("Fundo_")}
    conferir("os dezesseis cartões do fundo", len(cartoes) == 16, sorted(cartoes))       # com os que fecham os lados (Tools/fundo_em_volta.py)
    camera, passou = unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0), []

    def pintado(de, raio):
        """Se este raio bate em algum cartão: eles são planos de 1 m, no tamanho da escala."""
        for a in cartoes.values():
            t_ = a.get_actor_transform()
            p, q = (unreal.MathLibrary.inverse_transform_location(t_, x) for x in (de, de + raio * 1000))
            k = p.z / (p.z - q.z) if abs(p.z - q.z) > 1e-6 else -1
            if k > 0 and abs(p.x + k * (q.x - p.x)) <= 50 and abs(p.y + k * (q.y - p.y)) <= 50:
                return True
        return False
    for x in (60, 900, 2500, 3500, 5900, 8700) if cartoes else ():
        levar(x)
        yield from quadros(2.5)
        foto("fundo_%d" % x)
        de, giro, meio = camera.get_camera_location(), camera.get_camera_rotation(), math.tan(math.radians(camera.get_fov_angle() / 2))
        frente, direita, cima = (getattr(unreal.MathLibrary, "get_%s_vector" % v)(giro) for v in ("forward", "right", "up"))
        for lado in (-1, 0, 1):
            if not pintado(de, frente + direita * (lado * meio) + cima * (meio * 9 / 16)):
                passou.append((x, lado))
    conferir("no alto da tela, há sempre céu pintado", cartoes and not passou, passou)


def beiras():
    """Ninguém sai do caminho: nem andando, nem jogado por cima da balaustrada (o Bruto caiu atrás dela no primeiro vídeo)."""
    long_ = e["long"]
    yield from ate(lambda: not e["diretor"].esta_na_historia(), 45.0)       # a cena de abertura prende o monge
    for nome, sinal in (("do fundo", -1), ("da câmera", 1)):
        levar(700, 380 * sinal)
        yield from quadros(0.2)
        fim = agora() + 0.8
        while agora() < fim:
            # O analógico anda pela câmera, que no passeio olha para a frente (PC-100): aqui se quer o lado do caminho.
            giro = math.radians(unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0).get_camera_rotation().yaw)
            apertar("Mover", sinal * math.cos(giro), sinal * math.sin(giro))
            yield
        conferir("andando, para na beira %s" % nome, 380 < sinal * onde(long_).y < 460, round(onde(long_).y))
        levar(700, 380 * sinal)
        long_.launch_character(unreal.Vector(0, 1500 * sinal, 1100), True, True)
        yield from quadros(2.0)
        conferir("jogado pelo ar, cai dentro da beira %s" % nome, sinal * onde(long_).y < 460 and onde(long_).z < 130, (round(onde(long_).y), round(onde(long_).z)))
    yield from esperar_livre(long_)


def corpo_e_marca():
    """Vistos no vídeo: a Sombra morta subia uns 5 m e sumia pelo alto da tela, e o Sopro na parede deixava nela um retângulo escuro."""
    long_, conhecidos = e["long"], set(vivos())
    levar(600)
    unreal.SystemLibrary.execute_console_command(mundo_do_jogo(), "summon /Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")
    yield from quadros(0.3)
    s = [i for i in vivos() if i not in conhecidos][0]
    s.set_editor_property("ia_ligada", False)
    s.teleport(unreal.Vector(710, 0, ALTURA), unreal.Rotator(0, 0, 180))
    combate(s).carregar_estado(1.0, 0, 0)
    combate(long_).iniciar_golpe("soco1")
    yield from ate(lambda: not combate(s).esta_vivo(), 1.5)
    de, inicio, alto, no_ar, p = onde(s), agora(), 0.0, 0.0, onde(s)
    while agora() < inicio + 3.0:
        yield
        p = s.get_editor_property("mesh").get_socket_location("pelvis")
        alto, no_ar = max(alto, p.z), agora() - inicio if p.z > 60 else no_ar
    longe = math.hypot(p.x - de.x, p.y - de.y)
    conferir("o morto voa baixo e cai logo", 95 < alto < 260 and no_ar < 1.3 and longe < 900,      # de 769 a 810 cm, conforme o corpo rola
             "sobe a %d cm, %.1f s no ar, cai a %d cm" % (alto, no_ar, longe))
    s.destroy_actor()
    long_.teleport(unreal.Vector(200, -300, ALTURA), unreal.Rotator(0, 0, -90))
    combate(long_).carregar_estado(100.0, 100, 0)
    yield from quadros(0.4)
    apertar("Especial")
    marcas = {}
    fim = agora() + 2.0
    while agora() < fim:
        yield
        for d in unreal.ObjectIterator(unreal.DecalComponent):
            if d.get_world() == mundo_do_jogo() and d.get_decal_material():
                marcas[d.get_name()] = (str(d.get_decal_material().get_name()), round(d.get_world_location().z))
    conferir("o Sopro na parede não deixa marca em pé", combate(long_).get_chi() < 100 and all(z < 40 for _, z in marcas.values()), (combate(long_).get_chi(), marcas))
    combate(long_).carregar_estado(100.0, 0, 0)


def cantos(n, tranca):
    """Nos quatro cantos da arena o monge aparece inteiro: no vídeo, ele sumia pela metade na beira da frente."""
    quem = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0)
    largura, altura = quem.get_viewport_size()
    for x in (tranca - 1180, tranca + 1180):
        for y in (-400, 400):
            levar(x, y)
            yield from quadros(1.5)     # a câmera assenta
            p = onde(e["long"])
            corpo = [unreal.GameplayStatics.project_world_to_screen(quem, unreal.Vector(p.x + dx, p.y, p.z + dz), False) for dx in (-45, 45) for dz in (-90, 90)]
            conferir("luta %d: inteiro na tela no canto (%d, %d)" % (n + 1, x - tranca, y),
                     all(c and 0 <= c.x <= largura and 0 <= c.y <= altura for c in corpo),
                     ("em (%d, %d)" % (p.x - tranca, p.y), [(round(c.x), round(c.y)) for c in corpo if c], "de %dx%d" % (largura, altura)))


def quem_e_ele(i):
    return str(i.get_editor_property("id_do_lutador")).lower()


def acordados():
    return [i for i in vivos() if not i.esta_distraido()]


def ondas():
    """As cinco lutas do Pátio, cada uma do seu jeito (PC-100): duas trancam a tela, e nas outras se passa andando."""
    d, t = e["diretor"], tela(unreal.PDSTelaDaLuta)
    for n, (onde_e, tranca, quem) in enumerate(ONDAS):
        luta = "luta %d" % (n + 1)
        levar(onde_e - 900)
        yield from quadros(0.4)
        conferir("%s: antes do ponto, livre" % luta, not d.esta_trancada() and d.get_onda() == n, (d.esta_trancada(), d.get_onda()))
        # Longe do posto dos guardas; e a Garra que avisa só vê quem está na frente dela.
        levar(*{0: (onde_e + 10, 330), 2: (onde_e - 450, -60)}.get(n, (onde_e + 10, 0)))
        yield from ate(lambda: len(acordados()) >= len(quem), 20.0)
        if tranca:      # quem nasce fora da arena entra antes de dormir: lá fora o Long não o alcança
            yield from ate(lambda: all(abs(onde(i).x - onde_e) < 1000 for i in acordados()), 8.0)
        dormir()
        yield from ate(lambda: d.esta_trancada() == tranca, 1.0)
        conferir("%s: %s" % (luta, "tranca" if tranca else "não tranca"), d.esta_trancada() == tranca, d.esta_trancada())
        vieram = acordados()
        conferir("%s: vem quem a tabela diz" % luta, sorted(map(quem_e_ele, vieram)) == sorted(quem), sorted(map(quem_e_ele, vieram)))
        yield from quadros(2.5)     # quem cai do telhado chega ao chão
        conferir("%s: todos no chão e longe das beiras" % luta, all(-5 < onde(i).z - i.get_editor_property("capsule_component").get_scaled_capsule_half_height() < 40
                 and abs(onde(i).y) < 440 for i in vieram), [(round(onde(i).y), round(onde(i).z)) for i in vieram])
        foto("onda%d" % (n + 1))
        if tranca:
            # Pela faixa mais vazia: quem dorme no meio do caminho pararia o Long antes da beira.
            levar(onde_e + 1500, max(range(-380, 381, 20), key=lambda y: min(abs(onde(i).y - y) for i in vieram)))
            yield from quadros(0.5)
            # A beira fica a 1200; quem está parado nela é empurrado uns centímetros por quem encosta.
            conferir("%s: a arena segura o Long" % luta, onde(e["long"]).x < onde_e + 1215, round(onde(e["long"]).x))
        if n == 4:
            yield from cantos(n, onde_e)
        restam = sorted(vieram, key=lambda i: quem_e_ele(i) in ("mestresombra", "bruto"))
        for k, i in enumerate(restam):
            if tranca:
                conferir("%s: segue trancada com %d de pé" % (luta, len(restam) - k), d.esta_trancada(), d.esta_trancada())
            yield from derrubar(i)
        yield from ate(lambda: not d.esta_trancada() and d.get_onda() > n, 10.0)
        conferir("%s: acaba quando cai o último" % luta, not d.esta_trancada() and not acordados(), (d.esta_trancada(), len(acordados())))
        if tranca:
            yield from quadros(0.3)
            siga = t.get_editor_property("siga").get_visibility() != unreal.SlateVisibility.COLLAPSED
            conferir("%s: aparece o SIGA" % luta, siga, siga)
        if n == 0:
            yield from itens()


def itens():
    long_ = e["long"]
    pasta = "/Game/PunhosDeShaolin/Itens/"
    for nome, antes, depois in (("BP_Cha", (50.0, 0), (85.0, 0)), ("BP_Pergaminho", (100.0, 10), (100.0, 70))):
        yield from esperar_livre(long_)
        for caido in do_mundo(unreal.PDSItem):      # o que as Sombras da onda 1 largaram, por sorteio
            caido.destroy_actor()
        levar(1600)
        combate(long_).carregar_estado(antes[0], antes[1], 0)
        yield
        unreal.SystemLibrary.execute_console_command(mundo_do_jogo(), "summon %s%s.%s_C" % (pasta, nome, nome))
        yield
        item = do_mundo(unreal.PDSItem)[-1]
        item.set_actor_location(unreal.Vector(onde(long_).x, onde(long_).y, 2), False, True)
        yield from quadros(0.3)
        visto = (round(combate(long_).get_vida(), 1), combate(long_).get_chi())
        conferir("%s faz efeito" % nome, visto == depois, visto)


def morrer():
    """Uma Sombra chamada só para isto derruba o Long, que está com 1 de vida."""
    long_ = e["long"]
    combate(long_).carregar_estado(1.0, 0, 0)
    conhecidos = set(vivos())
    unreal.SystemLibrary.execute_console_command(mundo_do_jogo(), "summon /Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")
    yield from quadros(0.2)
    s = [i for i in vivos() if i not in conhecidos][0]
    s.set_editor_property("ia_ligada", False)
    p = onde(long_)
    s.teleport(unreal.Vector(p.x + 110, p.y, p.z), unreal.Rotator(0, 0, 180))
    combate(s).iniciar_golpe("soco1")
    yield from ate(lambda: not combate(long_).esta_vivo(), 1.5)
    conferir("o Long cai", not combate(long_).esta_vivo(), combate(long_).get_vida())
    s.destroy_actor()


def pausa():
    """O Esc para a luta e o Esc a traz de volta, com a palavra na tela: sem isso, sair da janela pausaria sem volta."""
    mundo, aviso = mundo_do_jogo(), tela(unreal.PDSTelaDaLuta).get_editor_property("aviso")
    for parada in (True, False):
        apertar("Pausar")
        # Pausado, o relógio do mundo para: aqui se conta em tempo do editor. A palavra entra e sai aos poucos.
        fim, visto = e["t"] + 3.0, None
        while e["t"] < fim and visto != (parada, parada):
            yield
            na_tela = str(aviso.get_text()) == "PAUSA" and aviso.get_visibility() != unreal.SlateVisibility.COLLAPSED
            visto = (unreal.GameplayStatics.is_game_paused(mundo), na_tela)
        conferir("a pausa para a luta" if parada else "e a traz de volta", visto == (parada, parada), visto)


def cair_e_voltar():
    d, long_ = e["diretor"], e["long"]
    levar(400)      # longe dos guardas da primeira luta
    yield from quadros(0.3)
    for restam in (2, 1):
        yield from morrer()
        yield from ate(lambda: combate(long_).esta_vivo(), 3.0)
        conferir("renasce com a vida cheia e %d vida(s)" % restam, combate(long_).get_vida() == 100.0 and d.get_vidas(long_) == restam,
                 (combate(long_).get_vida(), d.get_vidas(long_)))
        yield from quadros(2.8)     # os 2,5 s intocável


def fim_de_jogo():
    """Sem vidas: a tela abre depois da queda e o botão reabre a fase, com tudo do zero."""
    antigo, t = mundo_do_jogo(), tela(unreal.PDSFimDeJogo)
    tudo_ = t.get_editor_property("tudo")
    conferir("antes de perder, a tela fica escondida", tudo_.get_visibility() == unreal.SlateVisibility.COLLAPSED, tudo_.get_visibility())
    yield from morrer()
    yield from quadros(1.0)
    conferir("a tela espera a queda", opaca(tudo_) == 0.0, round(opaca(tudo_), 2))
    yield from ate(lambda: opaca(tudo_) == 1.0, 4.0)
    conferir("FIM DE JOGO na tela", opaca(tudo_) == 1.0 and str(t.get_editor_property("titulo").get_text()) == "FIM DE JOGO", round(opaca(tudo_), 2))
    conferir("sem vida, o Long não volta", not combate(e["long"]).esta_vivo(), combate(e["long"]).get_vida())
    foto("fim_de_jogo")
    yield
    yield
    botao = t.get_editor_property("tentar")
    conferir("o botão já está escolhido, para o controle", botao.has_keyboard_focus(), botao.has_keyboard_focus())
    botao.on_clicked.broadcast()
    # O relógio do mundo recomeça com o mapa: aqui se conta em tempo do editor.
    limite = e["t"] + 30.0
    while e["t"] < limite and (not mundo_do_jogo() or mundo_do_jogo() == antigo or agora() < 1.0):
        yield
    if mundo_do_jogo() == antigo:
        raise RuntimeError("o Tentar de novo não reabriu a fase")
    achar_atores()
    d = e["diretor"]
    visto = (combate(e["long"]).get_vida(), d.get_vidas(e["long"]), d.get_onda(), round(onde(e["long"]).x))
    conferir("recomeça do zero, no portão", visto[:2] == (100.0, 3) and not d.esta_trancada() and visto[3] < 300, visto)


def fim_da_fase():
    d, t = e["diretor"], tela(unreal.PDSTelaDaLuta)
    e["concluiu"] = 0
    d.ao_fase_concluida.add_callable(concluiu)
    levar(8060)
    yield from quadros(0.2)
    # A subida é andando: os degraus têm de deixar passar.
    fim = agora() + 2.0
    while agora() < fim and onde(e["long"]).x < 8500:
        apertar("Mover", 1.0, 0.0)
        yield
    conferir("sobe a escada andando", onde(e["long"]).x > 8430 and onde(e["long"]).z > 200, (round(onde(e["long"]).x), round(onde(e["long"]).z)))
    conferir("ainda não acabou", e["concluiu"] == 0, e["concluiu"])
    levar(8830)
    yield from ate(lambda: e["concluiu"], 1.0)
    conferir("a fase conclui no terraço, uma vez", e["concluiu"] == 1, e["concluiu"])
    yield from quadros(0.4)
    conferir("FASE CONCLUÍDA na tela", str(t.get_editor_property("aviso").get_text()) == "FASE CONCLUÍDA", t.get_editor_property("aviso").get_text())
    foto("concluida")
    yield from quadros(0.3)


def concluiu():
    e["concluiu"] += 1


def tudo():
    pedidas = unreal.SystemLibrary.get_command_line().partition("-cenas=")[2].split(" ")[0].split(",")      # -cenas=comeco,sons roda só essas
    # O fundo passeia pela fase inteira: vem depois das ondas, para não acordar nenhuma no meio das outras cenas.
    for cena in (comeco, sons, beiras, corpo_e_marca, pausa, cair_e_voltar, fim_de_jogo, ondas, fundo, fim_da_fase):
        if pedidas == [""] or cena.__name__ in pedidas:
            yield from cena()
    log("RESULTADO: %d falha(s)" % e["falhas"])


def achar_atores():
    mundo = mundo_do_jogo()
    long_ = unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSLutador)
    diretor = [d for d in unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSDiretorDaFase) if not d.esta_dormindo()]     # o da passagem dorme
    if (len(long_), len(diretor)) != (1, 1):
        raise RuntimeError("esperava 1 Long e 1 diretor no Play; achei %d e %d" % (len(long_), len(diretor)))
    e["long"], e["diretor"], e["sombras"] = long_[0], diretor[0], []

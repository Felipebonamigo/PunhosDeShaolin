# PUNHOS DE SHAOLIN — a luta do Mestre Sombra jogada sozinha (PC-07, passos 5 e 6), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc05-no-play.py, com o mapa e os atores daqui, e roda igual a ele, com
#   -ExecCmds="py Tools/testar-pc07-no-play.py"
import re

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc05-no-play.py",
          encoding="utf-8").read())
MAPA = "/Game/PunhosDeShaolin/Mapas/L_PatioMestre"
ACOES["Agarrar"] = unreal.load_asset(ENTRADA + "IA_Agarrar")
A = "/Game/PunhosDeShaolin/Animacoes/"
GRITO, CENA, FUGA = (unreal.load_asset(A + n) for n in ("AM_Mestre_Grito", "AM_Mestre_Cena", "AM_Mestre_Fuga"))
FUMACA = unreal.load_asset("/Game/PunhosDeShaolin/Efeitos/NS_FumacaDeSombra")
FEITICEIRO = unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_Feiticeiro.BP_Feiticeiro_C")   # o summon só acha classe já carregada
Y = -220.0


def foto(nome):
    e["fotos"] += 1
    unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, "pc07_%02d_%s.png" % (e["fotos"], nome))


ENTRADAS = []


def apertar_de(jogador, nome, x=1.0, y=0.0):
    """O botão de um jogador (0 a 3). Com o modo de luta, os quatro existem desde o começo, na ordem em que nasceram.
    A lista fica guardada: procurá-la entre todos os objetos a cada quadro custava 10 ms, e a medida da luta saía com o peso do robô."""
    if len(ENTRADAS) <= jogador or not unreal.SystemLibrary.is_valid(ENTRADAS[jogador]):
        ENTRADAS[:] = [s for s in unreal.ObjectIterator(unreal.EnhancedInputLocalPlayerSubsystem) if not s.get_name().startswith("Default__")]
        ENTRADAS.sort(key=lambda s: int(re.sub(r"\D", "", s.get_outer().get_name()) or 0))
    ENTRADAS[jogador].inject_input_vector_for_action(ACOES[nome], unreal.Vector(x, y, 0), [], [])


def apertar(nome, x=1.0, y=0.0):
    apertar_de(0, nome, x, y)


def vida(a):
    return combate(a).get_vida()


def etapa(chefe):
    return str(chefe.get_etapa_do_chefe()).split(".")[-1].split(":")[0]


def tocando(ator, montagem_):
    return bool(ator.get_editor_property("mesh").get_anim_instance().montage_is_playing(montagem_))


def por_mestre(x, y, giro):
    e["mestre"].teleport(unreal.Vector(x, y, 104), unreal.Rotator(0, 0, giro))


def do_mundo(classe):
    return [o for o in unreal.ObjectIterator(classe) if not o.get_name().startswith("Default__") and o.get_world() == mundo_do_jogo()]


def fumacas():
    return len([n for n in do_mundo(unreal.NiagaraComponent) if n.get_asset() == FUMACA and n.is_active()])


def opaca(peca):
    return peca.get_render_opacity() if peca.get_visibility() != unreal.SlateVisibility.COLLAPSED else 0.0


def ate(condicao, segundos):
    fim = agora() + segundos
    while agora() < fim and not condicao():
        yield


def preparar(distancia_=140.0, x=0.0, y=Y, giro=0.0):
    """O Long em (x, y) e o Mestre na frente dele, inteiros e sem pensar; as duas Sombras longe."""
    long_, m = e["long"], e["mestre"]
    pensar()
    recompor()
    yield from esperar_livre(long_, m)
    for s, onde_ in zip(e["sombras"], (-1000, 1000)):
        por(s, onde_, -700, 0)
    # O teleporte leva a corrida junto: sem parar, ele deslizava até encostar no Long.
    for a in (long_, m):
        a.get_editor_property("character_movement").stop_movement_immediately()
    # O Mestre sai antes: o teleporte recusa um lugar com alguém dentro.
    por_mestre(-x if abs(x) > 300 else 700, -500, 0)
    por(long_, x, y, giro)
    frente = long_.get_actor_forward_vector()
    por_mestre(x + frente.x * distancia_, y + frente.y * distancia_, giro + 180)
    yield from quadros(0.25)


def socar(vezes_, colado=False):
    """Socos soltos (sem emendar), um de cada vez; devolve quanto cada um tirou do Mestre. Quem defende recua 25 cm por
    golpe: `colado` o traz de volta para o alcance antes de cada um."""
    long_, m, tirou = e["long"], e["mestre"], []
    for _ in range(vezes_):
        yield from esperar_livre(long_)
        if colado:
            por_mestre(140, Y, 180)
        antes = vida(m)
        combate(long_).iniciar_golpe("soco1")
        yield from quadros(0.3)
        tirou.append(round(antes - vida(m), 1))
        yield from ate(lambda: est(m) in ("LIVRE", "DEFENDENDO"), 0.6)
    return tirou


# ── As cenas ──────────────────────────────────────────────────────────────────────────────────────────────
def vestidos():
    """O capuz, o manto e a faixa seguem o osso deles (e não ficam no chão, na origem da malha)."""
    longe = {}
    for q in e["sombras"]:
        for p in q.get_components_by_class(unreal.PDSPecaPresa):
            d = p.get_world_location() - q.mesh.get_socket_location(p.get_editor_property("osso"))
            longe["%s/%s" % (q.get_name(), p.get_name())] = round(d.length())
    conferir("a roupa está no corpo", len(longe) == 9 and max(longe.values()) < 25, longe)


def entrada():
    """O nome grande por 2 s e a barra com o nome, uma vez só na tela dos quatro."""
    barras = [b for b in do_mundo(unreal.PDSBarraDoChefe) if b.is_in_viewport()]
    conferir("uma barra só, com quatro jogadores", len(barras) == 1, len(barras))
    b = e["barra"] = barras[0]
    faixa, grande = b.get_editor_property("faixa"), b.get_editor_property("nome_grande")
    conferir("a barra diz o nome do chefe", str(b.get_editor_property("nome").get_text()) == "Mestre Sombra",
             b.get_editor_property("nome").get_text())
    foto("entrada")
    conferir("o nome entra grande", opaca(grande) > 0.9 and opaca(faixa) > 0.9, (round(opaca(grande), 2), round(opaca(faixa), 2)))
    yield from ate(lambda: opaca(grande) == 0.0, 3.0)
    conferir("o nome grande sai depois de 2 s", opaca(grande) == 0.0 and 1.8 < agora() < 2.4, "%.2f s" % agora())
    conferir("a barra fica, cheia", opaca(faixa) == 1.0 and b.get_editor_property("vida").get_editor_property("percent") == 1.0, opaca(faixa))


def tres_golpes():
    long_, m = e["long"], e["mestre"]
    yield from preparar()
    combate(m).definir_defesa(True)
    defendidos = yield from socar(4, colado=True)
    combate(m).definir_defesa(False)
    e["sumidas"] = []
    pensar(2)
    yield from quadros(0.15)
    conferir("golpe defendido não conta", not e["sumidas"] and all(0 < d <= 1.5 for d in defendidos), (defendidos, len(e["sumidas"])))
    yield from preparar()
    tirou = yield from socar(3)
    conferir("três socos que passam", tirou == [5.0] * 3, tirou)
    yield from esperar_livre(long_)
    barra = e["barra"]
    conferir("a barra desce com a vida", abs(barra.get_editor_property("vida").get_editor_property("percent") - vida(m) / 320.0) < 0.01,
             round(barra.get_editor_property("vida").get_editor_property("percent"), 3))
    pensar(2)
    yield from ate(lambda: e["sumidas"], 0.5)
    pensar()
    conferir("no terceiro ele some", len(e["sumidas"]) == 1, len(e["sumidas"]))
    d = onde(m) - onde(long_)
    longe = (d.x * d.x + d.y * d.y) ** 0.5
    conferir("reaparece atrás do Long, a 2,2 m", d.dot(long_.get_actor_forward_vector()) < -0.9 * longe and 190 < longe < 260, round(longe))
    conferir("e olhando para ele", (d * -1.0).normal().dot(m.get_actor_forward_vector()) > 0.95, round(m.get_actor_rotation().yaw))
    conferir("fumaça nos dois pontos", fumacas() == 2, fumacas())
    yield
    yield
    foto("sumiu")
    yield from quadros(0.4)


def na_parede():
    """O Long de costas para o muro da frente (y = 140): atrás dele não cabe, ele aparece de lado."""
    long_, m = e["long"], e["mestre"]
    yield from preparar(y=70.0, giro=-90.0)
    yield from socar(3)
    yield from esperar_livre(long_)
    e["sumidas"] = []
    pensar(2)
    yield from ate(lambda: e["sumidas"], 0.5)
    pensar()
    p = onde(m)
    conferir("com parede atrás, aparece de lado e dentro da arena", len(e["sumidas"]) == 1 and abs(p.x) > 150 and p.y < 140,
             (round(p.x), round(p.y)))


def estrela_solta():
    """Uma estrela por vez, sem a IA: a hora de sair, o giro, o dano e a defesa."""
    long_, m = e["long"], e["mestre"]
    for defende in (False, True):
        yield from preparar(620.0)
        antes, comeco, saiu, girou = vida(long_), agora(), None, []
        combate(m).iniciar_golpe("shuriken")
        while agora() < comeco + 1.3:
            if defende:
                apertar("Defender")
            yield
            voando = [p for p in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSProjetil)]
            if voando and saiu is None:
                saiu = agora() - comeco
            if voando:
                girou.append(voando[0].get_editor_property("malha").get_editor_property("relative_rotation").yaw)
                if len(girou) == 6 and not defende:
                    foto("estrela")
        perdeu = round(antes - vida(long_), 1)
        if defende:
            conferir("a defesa segura a estrela (20% de 10)", perdeu == 2.0, perdeu)
        else:
            conferir("a estrela sai aos 0,3 s", saiu is not None and 0.26 < saiu < 0.36, saiu)
            conferir("a estrela gira no voo", len(set(round(g) for g in girou)) > 4, len(girou))
            conferir("a estrela tira 10", perdeu == 10.0, perdeu)


def pensando():
    """O Long parado, a IA ligada: de longe ele atira; de perto emenda os três socos e o terceiro lança."""
    long_, m = e["long"], e["mestre"]
    yield from preparar(850.0, x=-420.0)
    pensar(2)
    estrelas, vistas, danos, seguidas, lancou, antes, fim = 0, set(), [], False, False, vida(long_), agora() + 16.0
    while agora() < fim and not (estrelas and lancou):
        yield
        for p in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSProjetil):
            if p.get_name() not in vistas:
                vistas.add(p.get_name())
                estrelas += 1
        if vida(long_) < antes:
            danos.append(round(antes - vida(long_), 1))
            seguidas = seguidas or danos[-3:] == [7.0, 7.0, 12.0]
        lancou = lancou or (seguidas and est(long_) in CAIDOS)
        antes = vida(long_)
        if antes < 45 and est(long_) == "LIVRE":
            combate(long_).restaurar()
            antes = vida(long_)
        # Sem estrela ainda: longe de novo, para ele ter o que atirar.
        if not estrelas and distancia(long_, m) < 300 and est(m) == "LIVRE" and est(long_) == "LIVRE":
            por_mestre(430, Y, 180)
    pensar()
    conferir("de longe atira estrelas", estrelas > 0, estrelas)
    conferir("de perto emenda 7, 7 e 12", seguidas, danos)
    conferir("o terceiro soco lança o Long", lancou, est(long_))


def defende_e_nao_se_agarra():
    long_, m = e["long"], e["mestre"]
    yield from preparar(90.0)
    juntos = 0
    apertar("Agarrar")
    for _ in quadros(0.5):
        juntos += est(long_) == "AGARRANDO" or est(m) == "AGARRADO"
        yield
    conferir("não dá para agarrar o Mestre", juntos == 0, juntos)
    defesas, tentativas = 0, 14
    for _ in range(tentativas):
        yield from preparar(130.0)
        pensar(2)
        apertar("Soco")
        defendeu = False
        for _ in quadros(0.3):
            defendeu = defendeu or est(m) == "DEFENDENDO"
            yield
        defesas += defendeu
        # A guarda que sobrou (0,55 s) desce com ele pensando: parado no meio dela, ele começaria a próxima vez já
        # defendendo. O Long espera longe e fora da linha, para a estrela que ele atirar não estragar a próxima.
        por_mestre(700, Y, 180)
        por(long_, -900, -500, 0)
        yield from quadros(0.6)
        yield from ate(lambda: est(m) != "DEFENDENDO", 1.5)
        pensar()
    conferir("às vezes ele defende", 0 < defesas < tentativas, "%d de %d" % (defesas, tentativas))


def furia():
    long_, m = e["long"], e["mestre"]
    yield from preparar(130.0)
    combate(m).carregar_estado(165.0, 0, 0)
    combate(long_).iniciar_golpe("chute")
    voou = no_ar_ao_gritar = False
    comeco = agora()
    while agora() < comeco + 5.0 and etapa(m) != "GRITANDO":
        yield
        voou = voou or est(m) == "LANCADO"
        # O chute o joga a 5 m, e o grito alcança 2,5 m: o Long vai atrás dele, como quem persegue a queda.
        if voou:
            por(long_, onde(m).x - 130, onde(m).y, 0)
    movimento = m.get_editor_property("character_movement")
    no_ar_ao_gritar = movimento.is_falling()
    conferir("cruzou os 50%: cai primeiro e só depois grita", voou and etapa(m) == "GRITANDO" and not no_ar_ao_gritar,
             (voou, etapa(m), no_ar_ao_gritar))
    comeco, antes, tocou, alto = agora(), onde(long_), False, 0.0
    while etapa(m) == "GRITANDO" and agora() < comeco + 2.0:
        yield
        tocou = tocou or tocando(m, GRITO)
        alto = max(alto, onde(long_).z - antes.z)
        if agora() - comeco > 0.2 and "gritou" not in e:
            e["gritou"] = True
            foto("grito")
    conferir("o gesto do grito toca", tocou, tocou)
    d = onde(long_) - antes
    conferir("o grito empurra quem está perto", alto > 15 and (d.x * d.x + d.y * d.y) ** 0.5 > 100, (round(alto), round((d.x * d.x + d.y * d.y) ** 0.5)))
    conferir("0,8 s de grito e entra a fúria", etapa(m) == "FURIA" and 0.7 < agora() - comeco < 0.95, "%.2f s, %s" % (agora() - comeco, etapa(m)))
    conferir("na fúria ele corre 25% mais", round(movimento.get_editor_property("max_walk_speed")) == 766, round(movimento.get_editor_property("max_walk_speed")))
    # A rasteira da fúria pega dos dois lados: aqui o Long está nas costas dele.
    yield from preparar(150.0)
    por_mestre(150, Y, 0)
    antes = vida(long_)
    combate(m).iniciar_golpe("rasteira")
    yield from quadros(0.18)
    foto("rasteira")
    yield from quadros(0.25)
    conferir("a rasteira derruba até quem está nas costas", antes - vida(long_) == 12.0 and est(long_) in CAIDOS, (antes - vida(long_), est(long_)))
    yield from quadros(0.6)


def fuga():
    long_, m = e["long"], e["mestre"]
    luta = do_mundo(unreal.PDSSubsistemaLuta)[0]
    yield from preparar()
    combate(m).carregar_estado(4.0, 0, 0)
    combate(long_).iniciar_golpe("soco1")
    estados, etapas, tocou, comeco = set(), [], set(), agora()
    sumiu = None
    while agora() < comeco + 9.0 and sumiu is None:
        yield
        if not unreal.SystemLibrary.is_valid(m):
            break
        if m.get_editor_property("hidden"):
            sumiu = agora() - comeco
        else:
            estados.add(est(m))
        if not etapas or etapas[-1] != etapa(m):
            etapas.append(etapa(m))
        for nome, montagem_ in (("cena", CENA), ("fuga", FUGA)):
            if tocando(m, montagem_):
                if nome not in tocou:
                    e["comecou_" + nome] = agora()
                tocou.add(nome)
        for nome, quando in (("cena", 0.7), ("fuga", 1.05)):
            if "comecou_" + nome in e and agora() > e["comecou_" + nome] + quando and nome + "_foto" not in e:
                e[nome + "_foto"] = True
                foto(nome)
    conferir("no fim ele não fica tonto nem morre", not estados & {"TONTO", "MORTO", "FINALIZADO"}, sorted(estados))
    conferir("a cena final e a fuga tocam", tocou == {"cena", "fuga"}, sorted(tocou))
    conferir("foge na fumaça (golpe, 2,6 s de cena e 1,5 s de fuga)", sumiu is not None and 4.0 < sumiu < 5.5, (sumiu, etapas))
    conferir("a fumaça cobre a saída", fumacas() == 1, fumacas())
    yield
    yield
    foto("fugiu")
    conferir("o chefe sai da luta", luta.get_chefe() is None, luta.get_chefe())
    yield from quadros(2.2)
    conferir("a barra some depois da queda", opaca(e["barra"].get_editor_property("faixa")) == 0.0, opaca(e["barra"].get_editor_property("faixa")))
    conferir("o Long volta a andar", est(long_) == "LIVRE", est(long_))


def feiticeiro():
    """Ensaio, sem arte: chama duas Sombras aos 66% e aos 33% da vida e some para longe."""
    long_ = e["long"]
    combate(long_).restaurar()
    por(long_, 0, Y, 0)
    conhecidos = set(unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo))
    unreal.SystemLibrary.execute_console_command(mundo_do_jogo(), "summon /Game/PunhosDeShaolin/Lutadores/BP_Feiticeiro.BP_Feiticeiro_C")
    yield from quadros(0.3)
    f = [a for a in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo) if a not in conhecidos][0]
    conferir("a barra volta com o nome dele", "Feiticeiro" in str(e["barra"].get_editor_property("nome").get_text()),
             e["barra"].get_editor_property("nome").get_text())
    for fracao in (0.66, 0.33):
        f.set_editor_property("ia_ligada", False)
        yield from esperar_livre(long_, f)
        por(long_, 0, Y, 0)
        f.teleport(unreal.Vector(140, Y, 110), unreal.Rotator(0, 0, 180))
        combate(f).carregar_estado(640.0 * fracao + 2.0, 0, 0)
        yield from quadros(0.2)
        # Dos 66% aos 33% ele cruza a metade: grita (ninguém encosta), empurra o Long e só então segue a luta.
        yield from ate(lambda: etapa(f) != "GRITANDO", 2.0)
        yield from esperar_livre(long_, f)
        por(long_, 0, Y, 0)
        f.teleport(unreal.Vector(140, Y, 110), unreal.Rotator(0, 0, 180))
        yield from quadros(0.4)      # depois do grito ele ainda fica 0,2 s sem poder ser tocado
        antes = set(unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo))
        combate(long_).iniciar_golpe("soco1")
        yield from quadros(0.45)
        yield from esperar_livre(f)
        f.set_editor_property("ia_ligada", True)
        yield from ate(lambda: len(unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo)) > len(antes), 0.6)
        f.set_editor_property("ia_ligada", False)
        novos = [a for a in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo) if a not in antes]
        conferir("aos %d%% chama duas Sombras e some para longe" % round(fracao * 100), len(novos) == 2 and distancia(f, long_) > 400,
                 (len(novos), round(distancia(f, long_))))
        for n in novos:
            n.set_editor_property("ia_ligada", False)
    foto("feiticeiro")
    yield from quadros(0.3)


def tudo():
    """Todas as cenas; com -cenas=furia,feiticeiro na linha de comando, só essas (para acertar uma sem esperar as outras)."""
    pedidas = re.search(r"-cenas=([\w,]+)", unreal.SystemLibrary.get_command_line())
    pensar()
    vestidos()
    for cena in (entrada, tres_golpes, na_parede, estrela_solta, pensando, defende_e_nao_se_agarra, furia, fuga, feiticeiro):
        if not pedidas or cena.__name__ in pedidas.group(1).split(","):
            yield from cena()
    log("RESULTADO: %d falha(s)" % e["falhas"])


def ao_sumir(de, para):
    e["sumidas"].append((agora(), de.x, para.x))


def achar_atores():
    mundo = mundo_do_jogo()
    long_ = unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSLutador)
    inimigos = unreal.GameplayStatics.get_all_actors_of_class(mundo, unreal.PDSInimigo)
    chefes = [i for i in inimigos if str(i.get_editor_property("id_do_lutador")).lower() == "mestresombra"]
    if (len(long_), len(inimigos), len(chefes)) != (1, 3, 1):
        raise RuntimeError("esperava 1 Long, 2 Sombras e o Mestre no Play; achei %d, %d inimigos e %d chefe" % (len(long_), len(inimigos), len(chefes)))
    e["long"], e["mestre"] = long_[0], chefes[0]
    # O Mestre por último: pensar(2) liga só a IA dele.
    e["sombras"] = sorted((i for i in inimigos if i is not chefes[0] and i != chefes[0]), key=lambda s: s.get_name()) + [chefes[0]]
    e["sumidas"] = []
    e["mestre"].ao_teleportar.add_callable(ao_sumir)
    combate(e["long"]).set_editor_property("mostrar_acerto", False)
    # O Long que nasce pelo modo de luta vem com a câmera da classe; a do pátio é mais perto e mais baixa (PC-02).
    braco = e["long"].get_editor_property("braco_da_camera")
    braco.set_editor_property("target_arm_length", 750.0)
    braco.set_editor_property("target_offset", unreal.Vector(0, 0, 60))
    braco.set_relative_rotation(unreal.Rotator(0, -13, -90), False, False)

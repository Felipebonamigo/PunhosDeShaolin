# PUNHOS DE SHAOLIN — o caminho vivo no Bambuzal jogado sozinho (PC-105), com o veredito no log ([SOMBRA]). Regras em docs/caminho-vivo.md.
# Usa os ajudantes do Tools/testar-pc83-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc105-no-play.py".
# -cenas diz a parte: quietos (os lobos que comem: veem, avisam e largam), guarda (o riacho e o Arqueiro no posto), emboscada (caem do bambu, e
# quem fica para trás some), corrida (troncos e lobos até o Bruto), cerco (as raízes fecham e abrem), chefes (o Bruto dos Troncos, o acampamento e a
# Grão-Presa com as tendas), falas (as conversas andando), luta1 a luta3 (a fase inteira de verdade), lutaDosQuatro (idem, com quatro) e as metades
# dela, para rodar ao mesmo tempo: metadeA, metadeB, quatroA e quatroB.
import csv

import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc83-no-play.py", encoding="utf-8").read())
CARTAO = "pc105"
CONTROLES.clear()
CONTROLES.update(quietos=1, guarda=1, emboscada=1, corrida=1, cerco=1, chefes=1, falas=1, luta1=1, luta2=1, luta3=1, lutaDosQuatro=4, metadeA=1, metadeB=1, quatroA=4, quatroB=4)
LUTAS = [linha for linha in csv.DictReader(open(PASTA + "Data/Ondas.csv", encoding="utf-8")) if linha["Fase"] == "2"]
ONDE_ = [float(l["Distancia"]) for l in LUTAS]


def barreiras():
    """Só as que ainda existem: a destruída segue na memória até a limpeza do motor."""
    return [b for b in do_mundo(unreal.PDSBarreira) if unreal.SystemLibrary.is_valid(b)]


def quietos_agora():
    return [i for i in todos() if i.esta_distraido()]


def ir_para_a_luta(n):
    """Direto para a luta n: passa pelos gatilhos sem lutar, e quem ficou para trás desiste."""
    d, p = e["diretor"], e["long"]
    while d.get_onda() < n:
        por_no(p, min(ONDE_[d.get_onda()] + 40, ONDE_[n] - 300))
        yield from quadros(0.4)
        dormir()
        if d.get_onda() < n:
            yield from vencer_quem_veio()
            yield from quadros(0.6)
        if d.esta_trancada():
            yield from ate(lambda: not d.esta_trancada(), 6.0)


def quietos():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    yield from quadros(0.5)
    lobos = quietos_agora()
    lobos = [i for i in lobos if "Lobo" in i.get_name()]
    conferir("três lobos já estão lá, comendo", len(lobos) == 3 and all(1200 < eixo_de(i) < 1650 for i in lobos), [eixo_de(i) for i in lobos])
    conferir("e a tela não trancou", not d.esta_trancada() and not d.esta_na_luta_solta(), d.esta_trancada())
    por_no(p, 620)
    yield from quadros(1.5)
    comendo = lambda: [i for i in quietos_agora() if "Lobo" in i.get_name()]       # noqa: E731
    conferir("de longe, seguem comendo", len(comendo()) == 3, len(comendo()))
    foto("lobos_comendo")
    antes = agora()
    yield from ir_no_caminho(p, 1000, 4.0)
    yield from ate(lambda: not comendo(), 3.0)
    conferir("de perto, um vê e avisa os outros", not comendo() and d.esta_na_luta_solta(), (len(comendo()), round(agora() - antes, 1)))
    conferir("sem trancar a tela", not d.esta_trancada(), d.esta_trancada())
    yield from quadros(0.7)
    foto("lobos_notaram")
    yield from lutar(45.0)
    yield from ate(lambda: d.get_onda() == 1, 2.0)
    conferir("vencidos, a próxima luta espera", not vivos() and d.get_onda() == 1, (d.get_onda(), quem_veio()))


def guarda():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    yield from ir_para_a_luta(1)
    por_no(p, 2300)
    yield from quadros(1.0)
    guardas = sorted(i.get_class().get_name() for i in quietos_agora())
    conferir("dois Sombras e um Arqueiro guardam o riacho", guardas == ["BP_Arqueiro_C", "BP_Sombra_C", "BP_Sombra_C"], guardas)
    foto("guardas")
    arqueiro = [i for i in quietos_agora() if "Arqueiro" in i.get_name()][0]
    por_no(p, 2780, 0)
    yield from ate(lambda: not quietos_agora(), 4.0)
    conferir("os três acordam", not quietos_agora() and d.esta_na_luta_solta() and not d.esta_trancada(), len(quietos_agora()))
    posto = onde(arqueiro)        # de quando acordou: antes disso ele faz a ronda
    por_no(p, 3050, 0)
    yield from quadros(3.0)
    andou = math.dist((posto.x, posto.y), (onde(arqueiro).x, onde(arqueiro).y))
    conferir("o Arqueiro atira do posto, sem sair dele", andou < 160, round(andou))
    foto("arqueiro_no_posto")
    yield from lutar(60.0)
    conferir("e a passagem se vence", d.get_onda() >= 2, (d.get_onda(), quem_veio()))


def emboscada():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    yield from ir_para_a_luta(2)
    por_no(p, ONDE_[2] - 120)
    yield from quadros(1.0)
    conferir("antes, a trilha parece vazia", not vivos(), quem_veio())
    yield from ir_no_caminho(p, ONDE_[2] + 20, 3.0)
    yield from ate(lambda: len(vivos()) == 3, 2.0)
    altos = [round(onde(i).z - planta.altura(eixo_de(i))) for i in vivos()]
    conferir("três Sombras caem do bambu", len(altos) == 3 and max(altos) > 250, altos)
    yield from quadros(0.45)
    foto("caindo")
    yield from ate(lambda: all(onde(i).z - planta.altura(eixo_de(i)) < 150 for i in vivos()), 4.0)
    conferir("e chegam ao chão vivas, perto dele", len(vivos()) == 3 and all(distancia(p, i) < 1000 for i in vivos()), [round(distancia(p, i)) for i in vivos()])
    conferir("sem trancar", d.esta_na_luta_solta() and not d.esta_trancada(), d.esta_trancada())
    # Quem passa correndo não as arrasta para sempre: longe para trás, desistem.
    dormir()
    por_no(p, 7000)
    yield from ate(lambda: not [i for i in vivos() if eixo_de(i) < 4600], 3.0)
    conferir("quem ficou longe para trás desiste", not [i for i in vivos() if eixo_de(i) < 4600], [eixo_de(i) for i in vivos()])


def cerco():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    yield from ir_para_a_luta(3)
    por_no(p, ONDE_[3] + 20)
    yield from ate(lambda: len(barreiras()) == 2, 2.0)
    conferir("a árvore velha tranca a trilha", d.esta_trancada(), d.esta_trancada())
    yield from ate(lambda: all(b.esta_de_pe() for b in barreiras()), 8.0)
    raizes = barreiras()
    conferir("e as raízes sobem dos dois lados", len(raizes) == 2 and all(b.esta_de_pe() for b in raizes), len(raizes))
    por_no(p, ONDE_[3] - 700)
    dormir()
    yield from quadros(1.6)
    foto("raizes_1")
    por_no(p, ONDE_[3] + 900)
    yield from quadros(1.6)
    foto("raizes_2")
    yield from vencer_quem_veio()
    yield from ate(lambda: not d.esta_trancada() and not barreiras(), 6.0)
    conferir("vencida, elas descem", not barreiras() and not d.esta_trancada(),
             (len(barreiras()), d.esta_trancada(), [(i.get_name(), round(vida(i)), eixo_de(i), est(i)) for i in todos()]))


def rolando():
    return [a for a in do_mundo(unreal.PDSArmadilhaDoCenario) if a.get_editor_property("tronco").is_visible()]


def corrida():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    yield from ir_para_a_luta(4)
    por_no(p, ONDE_[4] - 150)
    yield from quadros(8.0)
    conferir("fora da corrida, nenhum tronco rola", not rolando() and not d.esta_na_corrida(), len(rolando()))
    yield from ir_no_caminho(p, ONDE_[4] + 30, 3.0)
    yield from quadros(0.2)
    conferir("começa a corrida, com os lobos atrás", d.esta_na_corrida() and vivos() and all(eixo_de(i) < eixo_de(p) for i in vivos()), [eixo_de(i) for i in vivos()])
    yield from ate(lambda: bool(rolando()), 4.0)
    conferir("os troncos vêm logo", bool(rolando()), len(rolando()))
    yield from quadros(0.5)
    foto("troncos")
    yield from ir_no_caminho(p, ONDE_[5] + 30, 8.0)
    yield from quadros(1.0)
    bruto = d.get_chefe_menor()
    conferir("no fim dela, o Bruto dos Troncos tranca", d.esta_trancada() and bool(bruto) and bruto.eh_chefe_menor(), str(bruto))
    conferir("e a corrida acabou", not d.esta_na_corrida(), d.esta_na_corrida())


def chefes():
    yield from na_floresta()
    d, p = e["diretor"], e["long"]
    e["concluiu"] = 0
    d.ao_fase_concluida.add_callable(concluiu)
    yield from ir_para_a_luta(5)
    por_no(p, ONDE_[5] + 20)
    yield from ate(lambda: bool(d.get_chefe_menor()), 3.0)
    bruto = d.get_chefe_menor()
    conferir("o Bruto aguenta mais que os comuns", combate(bruto).get_editor_property("vida_maxima") > 250, combate(bruto).get_editor_property("vida_maxima"))
    yield from quadros(1.5)
    foto("bruto_dos_troncos")
    conferir("com a barra e o nome dele", "TRONCOS" in str(bruto.get_nome_na_tela()).upper(), str(bruto.get_nome_na_tela()))
    yield from ate(lambda: bool(rolando()), 12.0)
    conferir("com ele de pé, os troncos vêm", bool(rolando()), len(rolando()))
    foto("tronco_do_bruto")
    por_no(p, 7920)         # a beira da arena dele passa do ponto da conversa do acampamento
    yield from quadros(1.5)
    conferir("trancado com o Bruto, o acampamento não puxa conversa", d.esta_trancada() and not (falando() and "Kuro" in escrito()), escrito())
    dormir()
    combate(p).restaurar()
    yield from vencer_quem_veio()
    yield from ate(lambda: not d.esta_trancada(), 12.0)
    conferir("vencido, a trilha abre", not d.esta_trancada() and d.get_onda() == 6, (d.get_onda(), quem_veio()))

    por_no(p, 7915, 0)
    yield from quadros(1.5)
    conferir("o acampamento não sabe do grupo", len(quietos_agora()) == 4, (len(quietos_agora()), quem_veio()))
    foto("acampamento")
    conferir("e conversa quando se chega perto", falando() and "Kuro" in escrito(), escrito())
    por_no(p, 8330, -150)
    yield from ate(lambda: not quietos_agora(), 3.0)
    dormir()
    yield from vencer_quem_veio()
    yield from quadros(1.0)
    tendas = do_mundo(unreal.PDSPecaQueCai)
    conferir("até ali, as três tendas de pé", len(tendas) == 3 and not [t for t in tendas if t.caiu()], len(tendas))
    por_no(p, ONDE_[7] + 20)
    yield from ate(lambda: len([t for t in tendas if t.caiu()]) == 1, 4.0)
    conferir("a Grão-Presa chega derrubando uma", len([t for t in tendas if t.caiu()]) == 1 and d.esta_trancada(), len([t for t in tendas if t.caiu()]))
    yield from quadros(1.0)
    foto("chegada")
    chefe = max(vivos(), key=vida)
    combate(chefe).carregar_estado(0.51 * combate(chefe).get_editor_property("vida_maxima"), 0, 0)
    yield from ate(lambda: distancia(p, chefe) < 700, 8.0)
    for _ in range(20):
        if len([t for t in tendas if t.caiu()]) == 3:
            break
        o = onde(chefe)
        p.teleport(unreal.Vector(o.x - 95, o.y, o.z + 5), unreal.Rotator(0, 0, 0))
        combate(p).restaurar()
        combate(p).iniciar_golpe("soco1")
        yield from quadros(0.6)
    conferir("na fúria, caem as outras duas", len([t for t in tendas if t.caiu()]) == 3, (len([t for t in tendas if t.caiu()]), round(vida(chefe))))
    por_no(p, 8200)
    yield from quadros(1.2)
    foto("arena_em_chamas")
    dormir()
    for _ in range(14):
        if not vivos():
            break
        yield from vencer_quem_veio()
    yield from ate(lambda: not d.esta_trancada(), 12.0)
    conferir("vencida, a fase ainda não acabou", not d.esta_trancada() and not vivos() and e["concluiu"] == 0, (quem_veio(), e["concluiu"]))
    ouvidas = set()
    ouvir = lambda: ouvidas.add(escrito()) if falando() else None       # noqa: E731
    yield from ir_no_caminho(p, 9990, 12.0, ouvir)
    yield from ate(lambda: ouvir() or e["concluiu"], 20.0)
    conferir("na boca da caverna, a fase conclui", e["concluiu"] == 1, (e["concluiu"], eixo_de(p)))
    conferir("e a última cena fala na tela", len([o for o in ouvidas if "medo" in o or "Devagar" in o or "ningu" in o]) == 3, sorted(ouvidas))
    foto("fim")


def falando():
    return tela(unreal.PDSTelaDaLuta).get_editor_property("caixa_da_fala").get_visibility() == VISTO


def escrito():
    t = tela(unreal.PDSTelaDaLuta)
    return "%s: %s" % (t.get_editor_property("quem_esta_falando").get_text(), t.get_editor_property("texto_da_fala").get_text())


def falas():
    yield from na_floresta()
    d, p, ouvidas, acende = e["diretor"], e["long"], [], []

    def olhar():
        if falando():
            acende.append(round(tela(unreal.PDSTelaDaLuta).get_editor_property("caixa_da_fala").get_render_opacity(), 2))
        if falando() and escrito() not in ouvidas:
            ouvidas.append(escrito())
    yield from ir_no_caminho(p, 600, 6.0, olhar)
    conferir("a conversa começa andando", falando() and not d.esta_na_historia(), ouvidas)
    foto("conversa")
    fim = agora() + 11.0
    while agora() < fim:
        olhar()
        yield
    conferir("e segue até o fim, uma fala por vez", len(ouvidas) >= 2, ouvidas)
    # No quadro em que a caixa aparece, a tela ainda não calculou o lugar das linhas: o nome sairia por cima da fala.
    conferir("a legenda só acende com as linhas no lugar", acende[:1] == [0.0] and acende[2] == 1.0, acende[:3])
    yield from ate(lambda: not falando(), 8.0)
    conferir("depois some", not falando(), escrito())
    por_no(p, 1050)
    yield from ate(d.esta_na_luta_solta, 4.0)
    aviso = str(tela(unreal.PDSTelaDaLuta).get_editor_property("aviso").get_text())
    conferir("a tela não conta ondas", "ONDA" not in aviso, aviso)


def lutar(segundos):
    """Como gente: tira primeiro os pequenos que atrapalham (o Arqueiro de longe), depois o grande; soco em sequência e chute no fim."""
    p, fim, n = e["long"], agora() + segundos, 0
    while agora() < fim and vivos():
        if vida(p) < 45:
            combate(p).carregar_estado(80.0, 60, 0)
        i = min(vivos(), key=lambda q: distancia(p, q) + (900 if vida(q) > 100 else 0))
        rumo = math.atan2(onde(i).y - onde(p).y, onde(i).x - onde(p).x) - math.radians(rumo_da_camera())
        longe = distancia(p, i) > 125
        apertar_de(0, "Mover", *(q * (1.0 if longe else 0.3) for q in (math.sin(rumo), math.cos(rumo))))
        if not longe:
            n += 1
            if n % 12 == 0:
                apertar("Chute" if n % 48 == 0 else "Soco")
        yield
    if not vivos():
        yield from quadros(0.8)


# O que muda de uma fase para outra (o Tools/testar-pc100-no-play.py troca): quantas lutas, as que trancam, até onde se anda e o nome do fim.
QUANTAS, TRANCAM, FIM, CHEGADA = 8, (3, 5, 7), 10000, "a caverna"


def lado_da_boca():
    """O meio da boca certa do puzzle da névoa (PC-101), enquanto ele está fechado e o grupo chega nele; senão, None."""
    nevoas = do_mundo(unreal.PDSCaminhoDaNevoa) if hasattr(planta, "NEVOA") else []
    if not nevoas or nevoas[0].esta_aberto() or not planta.NEVOA - 900 < eixo_de(e["long"]) < planta.NEVOA + 400:
        return None
    return (nevoas[0].get_certa() - 1) * planta.BOCA


def de_verdade_mesmo(quantos=1, da_luta=0, ate_a_luta=None):
    """Com todos pensando, de uma luta até outra: nada pode prender o jogo, e a tela tranca só nas lutas de TRANCAM."""
    ate_a_luta = ate_a_luta or QUANTAS
    yield from na_floresta(quantos)
    if da_luta:
        yield from ir_para_a_luta(da_luta)
        for n, c in enumerate(corpos()):
            por_no(c, ONDE_[da_luta] - 300, (0, -170, 170, 90)[n])
    p, d, tempos, trancas, comecou, antes = e["long"], e["diretor"], [], 0, agora(), False
    e["ate"] = agora() + 560.0
    e["concluiu"] = 0
    d.ao_fase_concluida.add_callable(concluiu)
    onda, desde = -1, agora()
    visto = agora()
    # Basta um chegar à caverna: a fase conclui e o jogo passa à cena e ao resultado.
    while not e["concluiu"] and d.get_onda() < ate_a_luta + (ate_a_luta == QUANTAS) and agora() < comecou + 420.0:
        if d.esta_na_historia():        # a cena do chefe: espera, e o tempo dela não conta na luta
            desde = agora()
            yield
            continue
        if agora() - visto > 5.0:
            visto = agora()
            log("PASSO onda %d, Long em %d/%d vida %d: %s" % (d.get_onda(), eixo_de(p), onde(p).y, vida(p), [(i.get_name()[3:-2], round(vida(i)), eixo_de(i), round(onde(i).y), est(i)) for i in vivos()]))
        if d.get_onda() != onda:
            tempos.append((onda, round(agora() - desde, 1)))
            onda, desde = d.get_onda(), agora()
        if d.esta_trancada() and not antes:
            trancas += 1
        antes = d.esta_trancada()
        if agora() - desde > (240.0 if onda == QUANTAS - 1 else 150.0):       # a Grão-Presa sozinha com o robô, que só dá soco, leva uns 3 min
            break
        if vivos():
            if quantos > 1:
                yield from lutar_os_quatro(1.0)
            else:
                yield from lutar(1.0)
        elif quantos > 1 or lado_da_boca() is not None:
            boca = lado_da_boca()
            for n, c in enumerate(corpos()):
                x, y = planta.no_mapa(eixo_de(c) + 250.0, (-170, 170, -60, 60)[n] if boca is None else boca + (-30, 30, -10, 10)[n])
                rumo = math.atan2(y - onde(c).y, x - onde(c).x) - math.radians(rumo_da_camera())
                apertar_de(n, "Mover", math.sin(rumo), math.cos(rumo))
            yield
        else:
            yield from ir_no_caminho(p, FIM, 0.25)
    devem = sum(1 for n in TRANCAM if da_luta <= n < ate_a_luta)
    if ate_a_luta == QUANTAS:
        yield from ate(lambda: e["concluiu"], 25.0)
    conferir("joga-se da luta %d até %s" % (da_luta + 1, CHEGADA if ate_a_luta == QUANTAS else "a luta %d" % (ate_a_luta + 1)),
             e["concluiu"] == 1 if ate_a_luta == QUANTAS else d.get_onda() >= ate_a_luta, (eixo_de(p), d.get_onda(), [(i.get_name(), round(vida(i)), eixo_de(i), est(i)) for i in vivos()]))
    conferir("a tela trancou só onde devia", trancas == devem, (trancas, devem))
    log("RITMO (luta, segundos): %s; ao todo %.0f s" % (tempos, agora() - comecou))


PARTES = {"quietos": (quietos,), "guarda": (guarda,), "emboscada": (emboscada,), "cerco": (cerco,), "corrida": (corrida,), "chefes": (chefes,), "falas": (falas,),
          "luta1": (de_verdade_mesmo,), "luta2": (de_verdade_mesmo,), "luta3": (de_verdade_mesmo,), "lutaDosQuatro": (lambda: de_verdade_mesmo(4),),
          "metadeA": (lambda: de_verdade_mesmo(1, 0, 5),), "metadeB": (lambda: de_verdade_mesmo(1, 5),),
          "quatroA": (lambda: de_verdade_mesmo(4, 0, 5),), "quatroB": (lambda: de_verdade_mesmo(4, 5),)}

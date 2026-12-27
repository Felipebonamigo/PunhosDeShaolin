# PUNHOS DE SHAOLIN — o caminho da névoa jogado sozinho (PC-101), com o veredito no log ([SOMBRA]). Usa os ajudantes do
# Tools/testar-pc105-no-play.py e roda igual a ele. -cenas diz a parte: trilhas (errar, os lobos, acertar), terceiroErro (só devolve),
# tempo (a dica aos 40 s e a névoa que cede aos 90 s) e nevoaDosQuatro (vale a trilha do primeiro, e o grupo volta junto).
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc105-no-play.py", encoding="utf-8").read())
CARTAO = "pc101"


def lado_da(trilha):
    return (trilha - 1) * planta.BOCA


def na_clareira(quantos=1):
    yield from na_floresta(quantos)
    yield from ir_para_a_luta(1)
    e["nevoa"] = do_mundo(unreal.PDSCaminhoDaNevoa)[0]
    e["ate"] = agora() + 300.0
    for n, c in enumerate(corpos()):
        por_no(c, planta.NEVOA - 750 - 60 * n, (0, -170, 170, 90)[n])
    yield from ate(e["nevoa"].esta_acordado, 3.0)
    conferir("perto das três bocas, o puzzle acorda", e["nevoa"].esta_acordado(), e["nevoa"].esta_acordado())
    yield from quadros(1.5)


def entrar(trilha):
    """Anda de verdade pela boca: teleporte não escolhe trilha."""
    p = e["long"]
    por_no(p, planta.NEVOA - 220, lado_da(trilha))
    yield from quadros(0.4)
    fim, foi = agora() + 2.5, eixo_de(p)
    while agora() < fim and not e["nevoa"].esta_aberto() and eixo_de(p) >= foi - 100:
        x, y = planta.no_mapa(eixo_de(p) + 250.0, lado_da(trilha))
        rumo = math.atan2(y - onde(p).y, x - onde(p).x) - math.radians(rumo_da_camera())
        apertar("Mover", math.sin(rumo), math.cos(rumo))
        yield
    yield from quadros(0.3)


def trilhas():
    yield from na_clareira()
    n, p = e["nevoa"], e["long"]
    lanternas = list(n.get_editor_property("lanternas"))
    lados = [l.get_editor_property("relative_rotation").roll for l in lanternas]
    certa = n.get_certa()
    conferir("só a certa pende para o outro lado", [i for i in range(3) if lados[i] * lados[(i + 1) % 3] < 0 and lados[i] * lados[(i + 2) % 3] < 0] == [certa],
             ([round(v) for v in lados], certa))
    foto("bocas")
    conferir("fechada, a tela não manda seguir", not mandam_seguir(), mandam_seguir())
    errada = (certa + 1) % 3
    yield from entrar(errada)
    conferir("a errada devolve ao começo", eixo_de(p) < planta.NEVOA - 450 and n.get_erros() == 1, (eixo_de(p), n.get_erros()))
    yield from ate(lambda: len(vivos()) == 2, 3.0)
    conferir("com dois lobos", len(vivos()) == 2, quem_veio())
    foto("lobos")
    dormir()
    yield from vencer_quem_veio()
    yield from entrar(certa)
    conferir("a certa abre, com prêmio", n.esta_aberto() and n.teve_premio(), (n.esta_aberto(), n.get_erros()))
    yield from quadros(2.3)
    foto("dissipada")
    yield from ir_no_caminho(p, planta.NEVOA + 400, 4.0)
    conferir("e o caminho segue", eixo_de(p) >= planta.NEVOA + 350, eixo_de(p))


def terceiro_erro():
    yield from na_clareira()
    n = e["nevoa"]
    errada = (n.get_certa() + 2) % 3
    for vez in range(3):
        yield from entrar(errada)
        yield from quadros(1.0)
        conferir("erro %d: %s" % (vez + 1, "lobos" if vez < 2 else "só devolve"), n.get_erros() == vez + 1 and len(vivos()) == (2 if vez < 2 else 0), (n.get_erros(), quem_veio()))
        dormir()
        yield from vencer_quem_veio()


def tempo():
    yield from na_clareira()
    n, comecou = e["nevoa"], agora() - 1.5
    yield from ate(lambda: n.get_trilha_da_dica() >= 0, 45.0)
    conferir("aos 40 s, a certa brilha", n.get_trilha_da_dica() == n.get_certa() and 37 < agora() - comecou < 43, round(agora() - comecou))
    foto("dica")
    yield from ate(n.esta_aberto, 60.0)
    conferir("aos 90 s, a névoa cede, sem prêmio", n.esta_aberto() and not n.teve_premio() and 87 < agora() - comecou < 93, round(agora() - comecou))


def quatro_na_nevoa():
    yield from na_clareira(4)
    n = e["nevoa"]
    foto("quatro")
    for k, c in enumerate(corpos()):
        por_no(c, planta.NEVOA - 300 - 40 * k, (0, -170, 170, 90)[k])
    yield from entrar((n.get_certa() + 1) % 3)
    eixos = [eixo_de(c) for c in corpos()]
    conferir("um erra, e os quatro voltam juntos", n.get_erros() == 1 and max(eixos) < planta.NEVOA - 450, eixos)
    yield from quadros(1.0)
    conferir("todos na tela", not fora_da_tela(corpos()), fora_da_tela(corpos()))


PARTES.clear()
PARTES.update({"trilhas": (trilhas,), "terceiroErro": (terceiro_erro,), "tempo": (tempo,), "nevoaDosQuatro": (quatro_na_nevoa,)})
CONTROLES.clear()
CONTROLES.update(trilhas=1, terceiroErro=1, tempo=1, nevoaDosQuatro=4)

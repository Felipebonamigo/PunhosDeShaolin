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


def bocas_fora_da_tela():
    """As lanternas que não se veem inteiras: sem as três à vista, não há o que comparar."""
    controle, fora = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0), []
    largo, alto = controle.get_viewport_size()
    for k, l in enumerate(e["nevoa"].get_editor_property("lanternas")):
        lugar = controle.project_world_location_to_screen(l.get_world_location() + unreal.Vector(0, 0, -40), False)
        if not lugar or not (0.03 * largo < lugar.x < 0.97 * largo and 0.03 * alto < lugar.y < 0.9 * alto):
            fora.append((k, lugar and (round(lugar.x), round(lugar.y))))
    return fora


def entrar(trilha):
    """Anda de verdade pela boca: teleporte não escolhe trilha."""
    p = e["long"]
    por_no(p, planta.NEVOA - 220, lado_da(trilha))
    yield from quadros(0.4)
    fim, foi = agora() + 2.5, eixo_de(p)
    while agora() < fim and not e["nevoa"].esta_aberto() and eixo_de(p) >= foi - 100:
        x, y = planta.no_mapa(eixo_de(p) + 250.0, lado_da(trilha))
        rumo = math.atan2(y - onde(p).y, x - onde(p).x) - math.radians(rumo_da_camera())
        apertar_de(0, "Mover", math.sin(rumo), math.cos(rumo))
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
    yield from quadros(1.0)
    conferir("as três lanternas na tela", not bocas_fora_da_tela(), bocas_fora_da_tela())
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
    yield from quadros(2.5)
    densas = [round(v.get_editor_property("radial_fog_extinction"), 1) for v in n.get_editor_property("nevoas")]
    conferir("e a névoa dela rareia", [i for i in range(3) if densas[i] < 0.5] == [n.get_certa()], densas)
    foto("dica")
    yield from ate(n.esta_aberto, 60.0)
    conferir("aos 90 s, a névoa cede, sem prêmio", n.esta_aberto() and not n.teve_premio() and 87 < agora() - comecou < 93, round(agora() - comecou))


def quatro_na_nevoa():
    yield from na_clareira(4)
    n = e["nevoa"]
    yield from quadros(1.0)
    conferir("com os quatro, as três lanternas na tela", not bocas_fora_da_tela(), bocas_fora_da_tela())
    foto("quatro")
    for k, c in enumerate(corpos()):
        por_no(c, planta.NEVOA - 300 - 40 * k, (0, -170, 170, 90)[k])
    yield from entrar((n.get_certa() + 1) % 3)
    eixos = [eixo_de(c) for c in corpos()]
    conferir("um erra, e os quatro voltam juntos", n.get_erros() == 1 and max(eixos) < planta.NEVOA - 450, eixos)
    yield from quadros(1.0)
    conferir("todos na tela", not fora_da_tela(corpos()), fora_da_tela(corpos()))


def acessivel():
    """Texto no maior tamanho, sem clarão, sem tremor, sem câmera lenta, com legenda de som e as cores para daltônicos, com os quatro."""
    j = jogo()
    o = j.get_opcoes()
    o.tamanho_do_texto, o.claroes, o.tremor, o.camera_lenta, o.legendas_de_som = 1.6, False, False, False, True
    o.paleta = unreal.PDSPaletaDosJogadores.DALTONISMO
    j.definir_opcoes(o)
    yield from na_clareira(4)
    n = e["nevoa"]
    yield from quadros(1.0)
    conferir("as três lanternas na tela", not bocas_fora_da_tela(), bocas_fora_da_tela())
    controle = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0)
    largo, alto = controle.get_viewport_size()
    tapadas = [k for k, l in enumerate(n.get_editor_property("lanternas"))
               if not 0.17 * alto < controle.project_world_location_to_screen(l.get_world_location(), False).y < 0.66 * alto]
    conferir("entre as barras de vida e a legenda", not tapadas, tapadas)
    foto("acessivel")
    yield from quadros(5.0)
    foto("acessivel_sem_fala")


PARTES.clear()
PARTES.update({"trilhas": (trilhas,), "terceiroErro": (terceiro_erro,), "tempo": (tempo,), "nevoaDosQuatro": (quatro_na_nevoa,), "acessivel": (acessivel,)})
CONTROLES.clear()
CONTROLES.update(trilhas=1, terceiroErro=1, tempo=1, nevoaDosQuatro=4, acessivel=4)

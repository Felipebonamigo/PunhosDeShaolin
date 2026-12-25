# PUNHOS DE SHAOLIN — o agarrão jogado sozinho (PC-06, passo 5), com o veredito no log ([SOMBRA]).
# Usa o mapa, os atores e os ajudantes do Tools/testar-pc05-no-play.py e roda igual a ele, com
#   -ExecCmds="py Tools/testar-pc06-no-play.py"
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc05-no-play.py",
          encoding="utf-8").read())
ACOES["Agarrar"] = unreal.load_asset(ENTRADA + "IA_Agarrar")
SEGURANDO = unreal.load_asset("/Game/PunhosDeShaolin/Animacoes/AM_Pose_Segurando")
PRESO = unreal.load_asset("/Game/PunhosDeShaolin/Animacoes/AM_Pose_Agarrado")


def foto(nome):
    e["fotos"] += 1
    unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, "pc06_%02d_%s.png" % (e["fotos"], nome))


def vida(a):
    return combate(a).get_vida()


def tocando(ator, montagem_):
    return bool(ator.get_editor_property("mesh").get_anim_instance().montage_is_playing(montagem_))


def preparar(*lugares, x=0.0, y=-200.0, giro=0.0):
    """O Long em (x, y); cada Sombra em (dx, dy) dele, de frente. Sem lugar, a Sombra vai para longe."""
    long_, sombras = e["long"], e["sombras"]
    pensar()
    recompor()
    yield from esperar_livre(long_, *sombras)
    longe = [(-1050, -560), (1050, -560), (1050, 60)]
    # Todas saem antes: o teleporte recusa um lugar com alguém dentro.
    for s, lugar in zip(sombras, longe):
        por(s, *lugar, 0)
    por(long_, x, y, giro)
    for i, s in enumerate(sombras):
        if i < len(lugares):
            por(s, x + lugares[i][0], y + lugares[i][1], giro + 180)
    combate(long_).carregar_estado(100.0, 0, 0)
    yield from quadros(0.3)


def ate(condicao, segundos):
    fim = agora() + segundos
    while agora() < fim and not condicao():
        yield


def teclas():
    """O `apertar` põe a ação direto na entrada: só esta cena vê se o botão de verdade está ligado nela."""
    imc = unreal.load_asset(ENTRADA + "IMC_Luta")
    ligadas = {str(m.get_editor_property("key").get_editor_property("key_name"))
               for m in imc.get_editor_property("default_key_mappings").get_editor_property("mappings")
               if m.get_editor_property("action") == ACOES["Agarrar"]}
    conferir("B no controle e I no teclado agarram", ligadas == {"Gamepad_FaceButton_Right", "I"}, sorted(ligadas))
    yield


def no_vazio():
    long_ = e["long"]
    yield from preparar()
    apertar("Agarrar")
    yield
    yield
    conferir("agarrar no vazio dá soco", est(long_) == "ATACANDO", est(long_))
    yield from quadros(0.6)


def joelhadas():
    long_, s = e["long"], e["sombras"][0]
    yield from preparar((110, 0))
    apertar("Agarrar")
    yield from quadros(0.25)
    conferir("agarra a Sombra da frente", (est(long_), est(s)) == ("AGARRANDO", "AGARRADO"), (est(long_), est(s)))
    conferir("prende a 85 cm, de frente", 80 <= distancia(long_, s) <= 90, round(distancia(long_, s)))
    conferir("os dois na pose do agarrão", tocando(long_, SEGURANDO) and tocando(s, PRESO), (tocando(long_, SEGURANDO), tocando(s, PRESO)))
    foto("segurando")
    antes, tirou, menor, aperta = vida(s), [], 999.0, True
    # Martelando o chute por 0,9 s: só cabem três joelhadas de 0,32 s.
    comecou = agora()
    while agora() < comecou + 0.9:
        # Um quadro sim, um não: injetado em todos, vale como botão segurado, não martelado.
        if aperta:
            apertar("Chute")
        aperta = not aperta
        yield
        menor = min(menor, distancia(long_, s))
        if vida(s) < antes:
            tirou.append((round(agora() - comecou, 2), round(antes - vida(s), 1)))
            antes = vida(s)
            if len(tirou) == 2:
                foto("joelhada")
    conferir("três joelhadas de 7, sem encavalar", [d for _, d in tirou] == [7.0] * 3
             and all(b[0] - a[0] >= 0.3 for a, b in zip(tirou, tirou[1:])), tirou)
    conferir("a joelhada enche o chi", combate(long_).get_chi() > 0, combate(long_).get_chi())
    conferir("ninguém entra em ninguém", menor > 75, round(menor))
    yield from quadros(0.35)
    conferir("depois da joelhada os dois voltam à pose do agarrão", est(long_) == "AGARRANDO" and tocando(long_, SEGURANDO) and tocando(s, PRESO),
             (est(long_), tocando(long_, SEGURANDO), tocando(s, PRESO)))
    chi = combate(long_).get_chi()
    # Três joelhadas e a queda matam a Sombra (21 + 12 de 30), e as cenas seguintes precisam dela viva.
    combate(s).carregar_estado(30.0, 0, 0)
    apertar("Chute")
    yield
    yield
    conferir("a quarta joelhada arremessa", est(s) == "ARREMESSADO", est(s))
    yield from quadros(0.6)
    conferir("o arremesso não enche o chi", combate(long_).get_chi() <= chi, (chi, combate(long_).get_chi()))
    yield from quadros(1.0)


def solta_sozinho():
    long_, s = e["long"], e["sombras"][0]
    yield from preparar((110, 0))
    apertar("Agarrar")
    yield
    yield
    comecou = agora()
    yield from ate(lambda: est(long_) != "AGARRANDO", 4.0)
    conferir("sem fazer nada, solta em 2,2 s", 2.0 <= agora() - comecou <= 2.4, round(agora() - comecou, 2))
    conferir("e os dois ficam livres", (est(long_), est(s)) == ("LIVRE", "LIVRE"), (est(long_), est(s)))


def arremesso():
    """Dois companheiros na linha: o preso passa por eles, derruba os dois e cai."""
    long_, (s, a, b) = e["long"], e["sombras"]
    yield from preparar((110, 0), (330, 20), (520, -20), x=-950.0)      # longe da parede: o baque nela tira mais 6
    apertar("Agarrar")
    yield from quadros(0.3)
    antes = [vida(x) for x in (s, a, b)]
    saiu = onde(s)
    apertar("Soco")
    vistos, fotografou, caiu_em = [False, False], False, None
    for _ in quadros(1.6):
        yield
        for i, x in enumerate((a, b)):
            vistos[i] = vistos[i] or est(x) in CAIDOS
        if est(s) == "ARREMESSADO" and distancia(s, saiu_ator(saiu)) > 200 and not fotografou:
            fotografou = True
            foto("arremesso")
        if caiu_em is None and est(s) == "CAIDO":
            caiu_em = onde(s)
    perdeu = [round(v - vida(x)) for v, x in zip(antes, (s, a, b))]
    conferir("derruba os dois do caminho", all(vistos), vistos)
    conferir("o atropelo tira 10 e a queda 12", perdeu == [12, 10, 10], perdeu)
    log("medida: o arremessado caiu a %.0f cm de onde saiu" % (caiu_em.x - saiu.x if caiu_em else -1))


class saiu_ator:
    """Um ponto com cara de ator, para o `distancia`."""
    def __init__(self, ponto):
        self.ponto = ponto

    def get_actor_location(self):
        return self.ponto


def para_tras():
    long_, s = e["long"], e["sombras"][0]
    yield from preparar((110, 0))
    apertar("Agarrar")
    yield from quadros(0.3)
    for _ in range(3):
        apertar("Mover", -1.0, 0.0)
        yield
    apertar("Mover", -1.0, 0.0)
    apertar("Agarrar")
    yield
    yield
    conferir("jogado para trás, sai pelas costas do Long", est(s) == "ARREMESSADO" and onde(s).x < onde(long_).x - 60,
             "%s, %.0f cm" % (est(s), onde(s).x - onde(long_).x))
    yield from quadros(0.3)
    conferir("e voa para trás", onde(s).x < onde(long_).x - 300, round(onde(s).x - onde(long_).x))
    yield from quadros(1.2)


def solta_se_apanha():
    long_, (s, outra) = e["long"], e["sombras"][:2]
    yield from preparar((110, 0), (-120, 0))
    por(outra, -120, -200, 0)
    apertar("Agarrar")
    yield from quadros(0.3)
    combate(outra).iniciar_golpe("soco1")
    yield from quadros(0.5)
    conferir("apanhando de outra, o Long solta a presa", est(long_) != "AGARRANDO" and est(s) != "AGARRADO" and vida(long_) < 100,
             (est(long_), est(s), vida(long_)))
    yield from quadros(0.6)


def caida_na_frente():
    long_, (s, outra) = e["long"], e["sombras"][:2]
    yield from preparar((110, 0), (600, 0))
    apertar("Agarrar")
    yield from quadros(0.2)
    apertar("Soco")
    yield from ate(lambda: est(s) == "CAIDO", 2.0)
    yield from esperar_livre(long_)
    por(s, 60, -240, 180)
    por(outra, 110, -170, 180)
    yield
    combate(outra).restaurar()
    if est(s) != "CAIDO" or est(outra) != "LIVRE":
        conferir("montar a cena da caída", False, (est(s), est(outra)))
        return
    apertar("Agarrar")
    yield
    yield
    conferir("com uma caída na frente, agarra a de pé atrás dela", est(outra) == "AGARRADO",
             (est(s), est(outra), round(distancia(long_, outra))))
    yield from quadros(0.3)


def na_parede():
    """Segurando contra a parede invisível do fundo (y = -600, meio metro de espessura)."""
    long_, s = e["long"], e["sombras"][0]
    yield from preparar((0, -105), y=-440.0, giro=-90.0)
    apertar("Agarrar")
    yield from quadros(0.4)
    conferir("a presa não entra na parede", est(s) == "AGARRADO" and onde(s).y > -580, "%s, y %.0f" % (est(s), onde(s).y))
    yield from quadros(2.2)


def finalizacao():
    long_, (s, outra) = e["long"], e["sombras"][:2]
    yield from preparar((110, 0))
    combate(s).carregar_estado(17.0, 0, 0)
    apertar("Agarrar")
    yield from quadros(0.2)
    apertar("Soco")
    yield from ate(lambda: est(s) == "TONTO", 5.0)
    conferir("com 17 de vida, levanta tonta (sobram 5)", est(s) == "TONTO" and round(vida(s)) == 5, (est(s), vida(s)))
    yield from esperar_livre(long_)
    por(long_, onde(s).x - 110, onde(s).y, 0)
    por(outra, onde(s).x - 230, onde(s).y, 0)
    combate(long_).carregar_estado(100.0, 0, 0)
    yield
    pontos = combate(long_).get_pontos()
    apertar("Agarrar")
    yield
    yield
    comecou, morreu, fotografou = agora(), None, False
    conferir("agarrar na tonta finaliza", (est(long_), est(s)) == ("FINALIZANDO", "FINALIZADO"), (est(long_), est(s)))
    combate(outra).iniciar_golpe("soco1")
    while agora() < comecou + 3.0 and est(long_) == "FINALIZANDO":
        yield
        if morreu is None and est(s) == "MORTO":
            morreu = agora() - comecou
        if morreu is not None and not fotografou:
            fotografou = True
            foto("finalizacao")
    conferir("ela morre perto de 1,0 s", morreu is not None and 0.85 <= morreu <= 1.15, morreu and round(morreu, 2))
    conferir("ninguém machuca o Long na finalização", vida(long_) == 100.0, vida(long_))
    conferir("a finalização enche o chi todo", combate(long_).get_chi() == 100, combate(long_).get_chi())
    ganhou = combate(long_).get_pontos() - pontos
    conferir("dá 500 pontos e o dobro da Sombra (100)", ganhou == 700, ganhou)


def tudo():
    pensar()
    yield from quadros(0.5)
    for cena in (teclas, no_vazio, joelhadas, solta_sozinho, arremesso, para_tras, solta_se_apanha, caida_na_frente, na_parede, finalizacao):
        yield from cena()
    log("RESULTADO: %d falha(s)" % e["falhas"])

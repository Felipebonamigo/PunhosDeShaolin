# PUNHOS DE SHAOLIN — o Sopro do Dragão jogado sozinho (PC-04, passo 7), com o veredito no log ([SOMBRA]).
# Usa o mapa, os atores e os ajudantes do Tools/testar-pc05-no-play.py; aqui só moram as cenas do Sopro. Roda igual:
#   UnrealEditor.exe PunhosDeShaolin.uproject -UseFixedTimeStep -FPS=60 -ExecCmds="py Tools/testar-pc04-no-play.py" ^
#     -ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc05-no-play.py",
          encoding="utf-8").read())

CHAO = -200.0   # a faixa do pátio onde se luta


def foto(nome):
    e["fotos"] += 1
    unreal.AutomationLibrary.take_high_res_screenshot(1920, 1080, "pc04_%02d_%s.png" % (e["fotos"], nome))


def no_mundo(classe):
    return [o for o in unreal.ObjectIterator(classe)
            if o.get_world() == mundo_do_jogo() and unreal.SystemLibrary.is_valid(o)]


def efeitos(nome):
    """Quantos Niagara com esse nome estão acesos no jogo."""
    return sum(1 for c in no_mundo(unreal.NiagaraComponent)
               if c.is_active() and c.get_editor_property("asset") and c.get_editor_property("asset").get_name() == nome)


def tiros():
    return unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSProjetil)


def preparar(distancia_=600.0, giro=180.0, lado=0.0, chi=100):
    """O Long olhando para +X e uma Sombra parada à frente; as outras duas fora do caminho."""
    long_, sombras = e["long"], e["sombras"]
    pensar()
    recompor()
    yield from esperar_livre(long_, *sombras)
    por(long_, -300, CHAO, 0)
    por(sombras[0], -300 + distancia_, CHAO + lado, giro)
    por(sombras[1], -1000, -500, 0)
    por(sombras[2], 1000, -560, 180)
    combate(long_).carregar_estado(100.0, chi, 0)
    yield from quadros(0.3)


def sem_chi():
    long_ = e["long"]
    yield from preparar(chi=29)
    apertar("Especial")
    saiu = False
    for _ in quadros(0.6):
        saiu = saiu or est(long_) == "ATACANDO" or bool(tiros())
        yield
    conferir("com 29 de chi o Sopro não sai", not saiu and combate(long_).get_chi() == 29, combate(long_).get_chi())


def acerto():
    long_, s = e["long"], e["sombras"][0]
    yield from preparar(chi=30)
    combo, onde_estava = combate(long_).get_combo(), onde(s)
    apertar("Especial")
    comecou, saida, carga, voo, estouro, marca, classe, chi, altura = agora(), None, 0, 0, 0, 0, "", None, 0.0
    deitado = levou = 0
    for _ in quadros(1.6):
        yield
        carga = max(carga, efeitos("NS_SoproCarga"))
        voo = max(voo, efeitos("NS_SoproDoDragao"))
        estouro = max(estouro, efeitos("NS_SoproImpacto"))
        marca = max(marca, sum(1 for d in no_mundo(unreal.DecalComponent)
                               if d.get_decal_material() and d.get_decal_material().get_name() == "M_Sopro_Queimado"))
        if tiros() and saida is None:
            saida, classe, altura = agora() - comecou, tiros()[0].get_class().get_name(), onde(tiros()[0]).z
            chi = combate(long_).get_chi()
        if est(s) == "CAIDO" and not deitado:
            deitado = combate(s).get_vida()
    conferir("saindo, o chi cai de 30 para 0", chi == 0, chi)
    conferir("o projétil é o BP_SoproDoDragao", classe == "BP_SoproDoDragao_C", classe)
    conferir("o disparo vem com as mãos (0,22 s)", saida is not None and 0.18 <= saida <= 0.28, saida and round(saida, 3))
    conferir("sai da altura do peito", 100 < altura < 170, round(altura))
    conferir("brilho nas mãos, fogo no ar, estouro e queimado no chão", min(carga, voo, estouro, marca) >= 1, (carga, voo, estouro, marca))
    conferir("tira 22 e derruba", bool(deitado) and round(30 - deitado) == 22, deitado)
    conferir("empurra para longe do Long", onde(s).x > onde_estava.x + 20, round(onde(s).x - onde_estava.x))
    conferir("acertar com o Sopro não enche o chi", combate(long_).get_chi() == 0, combate(long_).get_chi())
    conferir("mas conta no combo", combate(long_).get_combo() == combo + 1 or combate(long_).get_combo() == 1,
             "%d, depois %d" % (combo, combate(long_).get_combo()))


def caido():
    """Um segundo Sopro com a Sombra no chão passa por cima."""
    long_, s = e["long"], e["sombras"][0]
    yield from preparar(450.0)
    apertar("Especial")
    fim = agora() + 1.2
    while agora() < fim and est(s) != "CAIDO":
        yield
    antes = combate(s).get_vida()
    yield from esperar_livre(long_)
    apertar("Especial")
    segurou = 0
    for _ in quadros(0.45):
        segurou += est(s) == "CAIDO"
        yield
    log("medida: %d quadros no chão com o segundo Sopro no ar" % segurou)
    if est(s) == "CAIDO":
        conferir("caída, a Sombra não leva o segundo Sopro", combate(s).get_vida() == antes, (antes, combate(s).get_vida()))
    else:
        log("a Sombra levantou antes de o segundo Sopro chegar: a conferência ficou com o núcleo")
    yield from quadros(1.0)


def defesa(nome, giro, lado, minimo, maximo):
    long_, s = e["long"], e["sombras"][0]
    yield from preparar(giro=giro, lado=lado)
    combate(s).definir_defesa(True)
    yield
    antes, estava, longe = combate(s).get_vida(), onde(s), None
    apertar("Especial")
    for _ in quadros(1.0):
        yield
        d = onde(s) - estava
        if combate(s).get_vida() < antes and longe is None:
            longe = 0
        if longe is not None:
            longe += 1
            ultimo = d
    combate(s).definir_defesa(False)
    perdeu = round(antes - combate(s).get_vida(), 2)
    conferir("%s: leva de %s a %s" % (nome, minimo, maximo), minimo <= perdeu <= maximo, perdeu)
    if longe is not None:
        log("medida: %s, empurrado %.0f para trás e %.0f para o lado" % (nome, ultimo.x, ultimo.y))
        if lado:
            conferir("de raspão, vai para trás e não de lado", ultimo.x > abs(ultimo.y), "%.0f e %.0f" % (ultimo.x, ultimo.y))


def cancela():
    """Soco que acertou, e o especial antes de o soco acabar."""
    long_, s = e["long"], e["sombras"][0]
    yield from preparar(130.0)
    antes = combate(s).get_vida()
    apertar("Soco")
    comecou = agora()
    while agora() < comecou + 0.4 and combate(s).get_vida() == antes:
        yield
    # Só o fim do soco cancela (depois dos 0,14 s da parte que acerta): antes disso o botão não vale.
    yield from quadros(0.11)
    acertou = agora() - comecou
    conferir("o soco ainda corre quando o Especial é apertado", est(long_) == "ATACANDO", est(long_))
    apertar("Especial")
    saida = None
    while agora() < comecou + 1.2 and saida is None:
        yield
        if combate(long_).get_chi() <= 75:
            saida = agora() - comecou
    conferir("o Sopro cancela o fim do soco que acertou", combate(s).get_vida() < antes and saida is not None and saida - acertou < 0.05,
             "apertado em %.2f s, saiu em %s s" % (acertou, saida and round(saida, 2)))
    yield from quadros(1.0)


def parede():
    """Sem ninguém na frente ele estoura na parede ou some no fim da vida, e não sobra tiro no mapa."""
    long_ = e["long"]
    yield from preparar(lado=-300.0)
    apertar("Especial")
    yield from quadros(5.0)
    conferir("não sobra Sopro no mapa", not tiros(), len(tiros()))


def retratos():
    long_, s = e["long"], e["sombras"][0]
    yield from preparar(520.0)
    apertar("Especial")
    yield from quadros(0.15)
    foto("carga")
    while not tiros():
        yield
    yield from quadros(0.17)
    foto("voo")
    while est(s) == "LIVRE":
        yield
    yield from quadros(0.05)
    foto("estouro")
    yield from quadros(0.5)
    foto("queimado")
    yield from quadros(0.3)


def tudo():
    pensar()
    yield from quadros(0.5)
    yield from sem_chi()
    yield from acerto()
    yield from caido()
    yield from defesa("defendendo de frente", 180.0, 0.0, 4.0, 4.5)
    yield from defesa("defendendo de costas", 0.0, 0.0, 22.0, 22.0)
    yield from defesa("defendendo, de raspão", 180.0, 55.0, 4.0, 4.5)
    yield from cancela()
    yield from parede()
    yield from retratos()
    log("RESULTADO: %d falha(s)" % e["falhas"])

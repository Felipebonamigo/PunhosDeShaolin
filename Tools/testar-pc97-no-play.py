# PUNHOS DE SHAOLIN — as habilidades do Long, jogadas sozinhas (PC-97), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc14-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc97-no-play.py".
# -cenas diz a parte: brasa (sem a habilidade, com ela, quem pisa e quem não pode queimar) ou brasaDosQuatro (dois Longs com ela, dois
# monges sem, e os corredores cruzados).
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc14-no-play.py", encoding="utf-8").read())
CARTAO = "pc97"
CONTROLES.update(brasa=1, brasaDosQuatro=4)


def rastros():
    return [r for r in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSRastroDeBrasa) if unreal.SystemLibrary.is_valid(r)]


def no_patio(escolhe):
    """O Pátio como fase 2 (o primeiro santuário já abriu), com o Long e a habilidade escolhida ou não."""
    yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    yield from ir_para("Normal")
    if monge() != "long":
        yield from tecla("direita")
    j = jogo()
    j.abrir_fase(2)
    if escolhe:
        conferir("dá para escolher o Rastro de Brasa", j.escolher_habilidade(0, "rastroDeBrasa"), j.get_santuarios_abertos())
    unreal.GameplayStatics.open_level(mundo_do_jogo(), "L_Fase1_Patio")
    yield from esperar_mapa("L_Fase1_Patio")
    entrar_em_campo()
    e["ate"] = agora() + 400.0
    yield from ate(lambda: not quem_dirige().esta_na_historia(), 45.0)
    for i in vivos():
        i.destroy_actor()
    e["diretor"].set_editor_property("fase", 0)
    yield from quadros(0.5)
    por(e["long"], X, 0, 0)


def soprar(p, dura=1.2, a_cada=lambda t: None, fotos=()):
    r = yield from poder(0, dura, a_cada=a_cada, fotos=fotos)
    return r


def so_com_ela():
    yield from no_patio(False)
    yield from soprar(e["long"])
    conferir("sem a habilidade, o Sopro não deixa fogo no chão", not rastros(), len(rastros()))
    yield from quadros(1.0)
    j = jogo()
    conferir("escolhida no meio da fase 2, vale", j.escolher_habilidade(0, "rastroDeBrasa") and j.tem_habilidade(0, "rastroDeBrasa"), j.get_habilidade_escolhida(0, 1))


def o_corredor():
    p, visto = e["long"], dict(pontos=0, efeitos=set())
    yield from esperar_livre(p)
    por(p, X, 0, 0)

    def olhar(t):
        visto["pontos"] = max([visto["pontos"]] + [r.get_pontos_acesos() for r in rastros()])
        visto["efeitos"] |= efeitos()
    comecou = agora()
    yield from soprar(p, 1.6, olhar, (0.35, 0.6, 1.2))
    conferir("com ela, o Sopro deixa um corredor", len(rastros()) == 1 and 10 <= visto["pontos"] <= 17, (len(rastros()), visto["pontos"]))
    conferir("em chamas", "NS_RastroDeBrasa" in visto["efeitos"], sorted(visto["efeitos"]))
    r = rastros()[0]
    pes = onde(p).z - 90.0
    conferir("no meio dele há fogo; ao lado, não", r.esta_no_fogo(unreal.Vector(X + 400, 0, pes)) and not r.esta_no_fogo(unreal.Vector(X + 400, 130, pes)),
             (round(pes), r.get_pontos_acesos()))
    conferir("quem pula passa por cima", not r.esta_no_fogo(unreal.Vector(X + 400, 0, pes + 90)), None)
    yield from ate(lambda: agora() > comecou + 2.9, 3.0)
    foto("brasa_esfria")
    yield from ate(lambda: not rastros() or rastros()[0].get_pontos_acesos() == 0, 4.0)
    conferir("apaga em perto de 3 s", 3.0 < agora() - comecou < 5.0, round(agora() - comecou, 1))
    foto("brasa_cinza")
    yield from ate(lambda: not rastros(), 5.0)
    conferir("e some", not rastros(), len(rastros()))


def quem_pisa():
    p = e["long"]
    yield from esperar_livre(p)
    por(p, X, 0, 0)
    yield from soprar(p, 0.75)
    # Pisa depois que o fogo passou: cai no corredor, de pé.
    s, fora = fortes((380, 0), (380, 220))
    vezes, olhar = perdas([s, fora])
    estados, tinha = set(), vida(s)
    inicio = agora()
    while agora() < inicio + 1.75:
        yield
        olhar(0)
        estados.add(est(s))
        por(s, X + 380, 0, 180) if est(s) == "LIVRE" and abs(onde(s).y) > 60 else None
    conferir("quem pisa é interrompido e continua queimando", "ATINGIDO" in estados and 3 <= vezes[s] <= 5, (sorted(estados), vezes[s], round(tinha - vida(s), 1)))
    conferir("quem está ao lado não", vezes[fora] == 0, vezes[fora])
    foto("brasa_pisou")
    sumir([s, fora])
    yield from ate(lambda: not rastros(), 6.0)


def morre_no_fogo():
    p = e["long"]
    yield from esperar_livre(p)
    por(p, X, 0, 0)
    yield from soprar(p, 0.75)
    pontos = combate(p).get_pontos()
    s = chamar(X + 380, 0.0)
    combate(s).carregar_estado(2.0, 0, 0)
    yield from ate(lambda: not unreal.SystemLibrary.is_valid(s) or not combate(s).esta_vivo(), 2.0)
    conferir("quem morre no fogo morre pelo Long", (not unreal.SystemLibrary.is_valid(s) or not combate(s).esta_vivo()) and combate(p).get_pontos() > pontos,
             (pontos, combate(p).get_pontos()))
    yield from ate(lambda: not rastros(), 6.0)


def o_monge_nao():
    p = e["long"]
    yield from esperar_livre(p)
    por(p, X, 0, 0)
    yield from soprar(p, 0.75)
    por(p, X + 300, 0, 0)
    tinha = vida(p)
    yield from quadros(1.2)
    conferir("o fogo não fere o monge", vida(p) == tinha, (tinha, vida(p)))
    yield from ate(lambda: not rastros(), 6.0)


def cruzados():
    yield from no_patio(True)
    for n in (1, 2, 3):
        apertar_de(n, "Entrar")
        yield from quadros(0.4)
    yield from ate(lambda: len(corpos()) == 4, 4.0)
    quatro = corpos()
    conferir("os quatro em campo", len(quatro) == 4, len(quatro))
    j = jogo()
    donos = [n for n in range(4) if quem_e(n) == "long"]
    for n in donos:
        j.escolher_habilidade(n, "rastroDeBrasa")
    conferir("cada jogador tem a sua escolha", all(j.tem_habilidade(n, "rastroDeBrasa") == (n in donos) for n in range(4)), donos)
    for n, (x, y, giro) in enumerate(((0, 0, 0), (400, -400, 90), (-300, 300, 0), (-300, -300, 0))):
        por(quatro[n], X + x, y, giro)
    yield from esperar_livre(*quatro)
    for n in donos:
        combate(quatro[n]).carregar_estado(vida(quatro[n]), 60, 0)
    for n in donos:
        apertar_de(n, "Especial")
    yield from quadros(0.8)
    conferir("um corredor por Long", len(rastros()) == len(donos), (len(rastros()), donos))
    foto("brasa_cruzada")
    s = fortes((400, 0))[0]
    vezes, olhar = perdas([s])
    inicio = agora()
    while agora() < inicio + 1.4:
        yield
        olhar(0)
    conferir("no cruzamento, queima uma vez só por batida", 2 <= vezes[s] <= 4, vezes[s])


PARTES = {"brasa": (so_com_ela, o_corredor, quem_pisa, morre_no_fogo, o_monge_nao), "brasaDosQuatro": (cruzados,)}

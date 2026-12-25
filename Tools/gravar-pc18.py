# PUNHOS DE SHAOLIN — o vídeo da esquiva (PC-18, passo 6), na primeira arena do Pátio: o Long cercado por cinco Sombras.
# Aproveita o Tools/gravar-pc82.py e roda como ele, com -cenas=video. Quem luta é um robô: soca pelo analógico direito para o lado de
# quem estiver perto e esquiva de parte dos golpes, no último instante; quando sai a perfeita, o soco seguinte é o contra-ataque.
# O log diz o começo ("ROTEIRO"), quantas esquivas, perfeitas e contra-ataques saíram e o "FIM"; o som sai em Saved/Gravacao.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc82.py", encoding="utf-8").read())
ACOES["Direcional"] = unreal.load_asset(ENTRADA + "IA_Direcional")
SOMBRA = unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")
EM_VOLTA = ((420, 60), (-430, -40), (260, -260), (-250, 240), (60, 300))
NO_ULTIMO = 0.12        # s depois de a Sombra começar: o soco dela pega aos 0,18
sorte = random.Random(18)


def para_o_lado(p, s):
    """O passo que sai da frente do golpe, para o lado em que há mais chão."""
    d = virado_para(s, p)
    lado = 1 if d.x * onde(p).y >= 0 else -1        # as beiras do caminho estão em Y
    de_lado = unreal.Vector(d.y * lado, -d.x * lado, 0)
    return de_lado if abs(onde(p).x + de_lado.x * 400 - ARENA) < 900 else unreal.Vector(-de_lado.x, -de_lado.y, 0)


def cercado(limite):
    p, fim, comecou, vistos = e["long"], agora() + limite, {}, set()
    proximo, chegam, quantas, brilhava, ultima = agora() + 0.4, [], len(vivas()), False, None
    conta = dict(esquivas=0, perfeitas=0, contra=0, socos=0, socorros=0)
    while agora() < fim:
        yield
        t, quais = agora(), vivas()
        chegam += [t + 1.2] * (quantas - len(quais))
        quantas = len(quais)
        if chegam and t > chegam[0]:
            chegam.pop(0)
            entrar("Sombra", max(ARENA - 1000, min(ARENA + 1000, onde(p).x + sorte.choice((-700, 700)))), sorte.uniform(-250, 250))
            quais = vivas()
            quantas = len(quais)
        if vida(p) < 25:
            conta["socorros"] += 1
            combate(p).carregar_estado(75.0, combate(p).get_chi(), combate(p).get_pontos())
        no_contra = combate(p).esta_no_contra()
        if no_contra != brilhava:
            conta["perfeitas" if no_contra else "contra"] += 1
        brilhava = no_contra
        vem = None
        for s in quais:
            nome = s.get_path_name()
            if est(s) != "ATACANDO":
                comecou.pop(nome, None)
                vistos.discard(nome)
            elif nome not in comecou:
                comecou[nome] = t
                if distancia(s, p) > 190 or sorte.random() < 0.2:        # este ele deixa vir
                    vistos.add(nome)
            if nome in comecou and nome not in vistos:
                vem = s
        if vem:         # espera o golpe chegar perto, e só então sai
            if t - comecou[vem.get_path_name()] >= NO_ULTIMO:
                vistos.add(vem.get_path_name())
                conta["esquivas"] += bool(est(p) in ("LIVRE", "DEFENDENDO") and combate(p).esquivar(para_o_lado(p, vem)))
            continue
        de_pe = sorted((s for s in quais if est(s) not in CAIDOS), key=lambda s: distancia(s, p))
        if not de_pe or est(p) not in ("LIVRE", "ATACANDO"):
            continue
        perto = [s for s in de_pe if distancia(s, p) < 165]
        if not perto:
            ir(de_pe[0], 0.8)
        elif t > proximo:
            alvo = next((s for s in perto if s != ultima), perto[0])       # um soco para cada lado
            d = virado_para(p, alvo)
            apertar("Direcional", d.x, -d.y)
            ultima, proximo = alvo, t + (0.30 if len(perto) > 1 else 0.24)
            conta["socos"] += 1
    return conta


def video():
    yield from ate_a_luta("long")
    p = e["long"]
    levar(ARENA + 12)
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from ate(lambda: len(vivas()) >= 2, 12.0)
    for i in vivas():
        i.destroy_actor()
    levar(ARENA)
    for x, y in EM_VOLTA:
        entrar("Sombra", ARENA + x, float(y)).set_editor_property("ia_ligada", False)
    yield from quadros(ASSENTAR)
    yield from abrir_com_som()
    e["comeco"] = agora()
    yield from quadros(1.0)
    for i in vivas():
        i.set_editor_property("ia_ligada", True)
    conta = yield from cercado(56.0)
    yield from quadros(1.5)
    guardar_o_som()
    log("FIM em %.1f s: vida %.0f, %s" % (agora() - e["comeco"], vida(p), conta))


PARTES = {"video": (video,)}

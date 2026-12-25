# PUNHOS DE SHAOLIN — monta o Arqueiro, a flecha e a caveira do Feiticeiro (depois do montar-pc12.py).
# Antes, fora da Unreal, o corpo com o arco, as partes que o corte arranca, a flecha que voa, a caveira e os sons:
#   blender -b --factory-startup -P Tools/blender/vestir.py -- tudo quem=arqueiro       →  Art/Arqueiro/Traje
#   blender -b --factory-startup -P Tools/blender/cortar-corpo.py                        →  Art/Pecas/SM_Arqueiro_* e SM_Toco_Arqueiro_*
#   blender -b --factory-startup -P Tools/blender/modelar-pecas.py                       →  Art/Pecas/SM_Flecha.fbx e SM_Caveira.fbx
#   python Tools/gerar-sons.py                                                           →  Art/Sons/*.wav
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc82.py
# A malha dele (SK_Arqueiro) quem faz é o montar-trajes.py, que roda antes do montar-pc11.py: ele refaz o pano sem o sangue.
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Lutadores/  BP_Arqueiro (o diretor do Pátio passa a conhecê-lo)
#   Animacoes/  A_/AM_Arqueiro_*, BS_Arqueiro e ABP_Arqueiro: porte, tiro, empurrão, quedas e o que ele sofre nas finalizações
#   Efeitos/    SM_Flecha, BP_Flecha e os efeitos dela; SM_Caveira, BP_Caveira e os dela
#   Partes/     o que o corte arranca dele, como nos outros do clã
#   Sons/       os do arco, da flecha e da caveira
# O arco, a corda e a flecha na mão são da malha dele (Tools/blender/vestir.py): a corda anda com o osso weapon_l e a flecha,
# com o weapon_r. As poses são contas nossas sobre o Manny, vistas antes no Blender (Tools/blender/ver-golpes.py).
import json

import unreal

DO_12 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc12.py", encoding="utf-8").read()
exec(DO_12.split("import unreal\n", 1)[1].split("# O que é refeito do zero")[0])       # as funções do montar-pc09.py e de quem ele herda
for velho in ("NS_RastroDaFlecha", "NS_FlechaAcerta", "NS_RastroDaCaveira", "NS_CaveiraEstoura"):
    if os.path.exists(CONTEUDO + "Efeitos/" + velho + ".uasset"):       # antes de a Unreal carregar: o delete_asset derruba o commandlet
        os.remove(CONTEUDO + "Efeitos/" + velho + ".uasset")

# ── 1. As peças e os sons ─────────────────────────────────────────────────────────────────────────────────
SK_ARQUEIRO = "/Game/PunhosDeShaolin/Personagens/Arqueiro/SK_Arqueiro"
if not biblioteca.does_asset_exist(SK_ARQUEIRO):
    raise RuntimeError("falta o SK_Arqueiro: rodar antes o montar-trajes.py com -Quem=Arqueiro")
DAS_PECAS = json.load(open(RAIZ + "Art/Pecas/pecas.json", encoding="utf-8"))
sm_flecha, sm_caveira = (peca_de_fora(n, EFEITOS, DAS_PECAS[n]["lado"]) for n in ("SM_Flecha", "SM_Caveira"))
SOM = {n: importar("Art/Sons/%s.wav" % n, SONS, n) for n in ("S_Arco_Puxa", "S_Arco_Solta", "S_Flecha_Acerto", "S_Caveira_Lancar", "S_Caveira_Estoura")}
for onda in SOM.values():       # o volume das opções vale para eles também
    onda.set_editor_property("sound_class_object", carregar(SONS + "/SC_Efeitos"))
    biblioteca.save_loaded_asset(onda)
SOM.update({n: carregar(SONS + "/" + n) for n in ("S_Pano_1", "S_Pano_2", "S_Perna_Vento", "S_Folego_Solta", "S_Corpo_Cai", "S_Brasa_Por_Dentro", "S_Sopro_Impacto")})

# ── 2. As poses (o rosto olha para +Y; a esquerda é +X; cm e segundos) ────────────────────────────────────
exec(trecho("montar-pc12.py", "# ── 2. As poses", "# 1. Coice do Dragão"))      # as mãos, os pés, os trilhos de uma cena e quem está tonto
exec(trecho("montar-pc09.py", "# ── 4. Guarda, agarrão", "def so_na_direita"))    # poses_de
# As contas são feitas nas medidas dele: os ombros são mais estreitos e os braços mais curtos do que os do Manny, e a mão tem de
# cair na corda. A Unreal põe cada osso à distância que ele tem do pai no corpo de quem se mexe; aqui essa conta é feita antes, e
# desfeita na hora de gravar.
JUNTAS = json.load(open(PASTA + "../Art/Arqueiro/Traje/SK_Arqueiro.json", encoding="utf-8"))["esqueleto"]


def medida(osso):
    dele = JUNTAS.get(osso)
    no_manny = 95.92 if osso == "pelvis" else math.sqrt(dot(em_pe[osso][0], em_pe[osso][0]))
    if not dele or osso.startswith(("weapon", "ik_", "root")) or no_manny < 0.01:
        return 1.0
    return math.dist(dele["p"], JUNTAS[dele["pai"]]["p"]) / no_manny


MEDIDA = {osso: medida(osso) for osso in em_pe}


def nas_medidas(pose, k=1):
    """As distâncias do Manny viram as dele (k = 1) ou voltam a ser as do Manny (k = -1)."""
    return {o: (tuple(x * MEDIDA.get(o, 1.0) ** k for x in v[0]), *v[1:]) for o, v in pose.items()}


gravar_no_manny, pose_do_manny = gravar, pose_de
TORNOZELO = JUNTAS["foot_l"]["p"][2] + 0.4


def gravar(nome, dura, quadro):
    return gravar_no_manny(nome, dura, lambda t: nas_medidas(quadro(t), -1))


def pose_de(caminho, fracao):
    return nas_medidas(pose_do_manny(caminho, fracao))


# O arco, em cm, como o vestir.py o fez: a flecha encaixa na corda a ENCAIXE do meio do punho, e a corda solta passa a FOLGA dele.
ENCAIXE, FOLGA, FLECHA = 5.0, 14.6, 80.0


def da_mao_dela(osso, mao):
    """O lugar de descanso do osso da arma, contado da mão."""
    volta = ao_contrario(JUNTAS[mao]["r"])
    return girar(volta, mais(JUNTAS[osso]["p"], JUNTAS[mao]["p"], -1.0)), vezes(volta, JUNTAS[osso]["r"])


CORDA, SETA = da_mao_dela("weapon_l", "hand_l"), da_mao_dela("weapon_r", "hand_r")
base, em_pe = ({**nas_medidas(p), "weapon_l": CORDA, "weapon_r": (*SETA, (0.0, 0.0, 0.0))} for p in (base, em_pe))


def arco_de(pose):
    """(o meio do punho do arco, para onde vai a ponta de cima, para onde ele aponta), no espaço do corpo."""
    p, r = no_corpo(pose, "hand_l", "l")
    para = [girar(r, tuple(-x for x in v)) for v in (NO_PUNHO, NA_MAO, ATRAVES)]
    return mais(p, para[0]), para[1], para[2]


def por_a_flecha(pose, entalhe, para, inteira=1.0):
    """A flecha com o entalhe nesse ponto e a ponta para lá. Ela é da mão direita: o osso é contado de lá."""
    p, r = no_corpo(pose, "hand_r", "r")
    para = unidade(para)
    lado = unidade(cruz(para, (0.0, 0.0, 1.0) if abs(para[2]) < 0.95 else (1.0, 0.0, 0.0)))
    volta = ao_contrario(r)
    pose["weapon_r"] = (girar(volta, mais(entalhe, p, -1.0)), vezes(volta, levar([(-1, 0, 0), (0, 1, 0), (0, 0, -1)], (para, lado, cruz(para, lado)))),
                        (inteira,) * 3)
    return pose


def no_punho(pose, inteira=1.0):
    """A flecha segura como uma vara, na mão direita fechada, com a ponta para o lado do polegar."""
    onde, para = bastao_de(pose)
    return por_a_flecha(pose, mais(onde, para, -12.0), para, inteira)


def na_corda(pose, puxa, cotovelo=(-0.75, -0.55, -0.35), inteira=1.0):
    """A mão direita fecha na corda e a leva `puxa` cm para trás; a flecha sai dela e passa por cima da mão do arco, do lado do
    polegar. A corda vai até onde a mão chegou de verdade."""
    punho, sobe, frente = arco_de(pose)
    solta = mais(mais(punho, sobe, ENCAIXE), frente, -FOLGA)
    pose = pegar(pose, "r", mais(solta, frente, -puxa), sobe, cotovelo)
    entalhe = bastao_de(pose)[0]
    volta = ao_contrario(no_corpo(pose, "hand_l", "l")[1])
    pose["weapon_l"] = (mais(CORDA[0], girar(volta, mais(entalhe, solta, -1.0))), CORDA[1])
    apoio = mais(mais(punho, sobe, ENCAIXE - 0.5), cruz(sobe, frente), 2.2)
    return por_a_flecha(pose, entalhe, mais(apoio, entalhe, -1.0), inteira)


def no_porte(pose, puxa=6.0):
    """Pronto para atirar: o arco baixo, atravessado na frente da barriga, com a flecha já na corda."""
    onde, para = no_peito(pose, (6.0, 32.0, -34.0), (-0.50, 0.34, 0.80))
    pose = fechar_dedos(fechar_dedos(dict(pose), "l", 1.0, 0.0), "r", 1.0, 0.0)
    pose = pegar(pose, "l", onde, para, (0.80, -0.35, -0.50), no_peito(pose, (0, 0, 0), (-0.25, 0.80, -0.55))[1])
    return na_corda(pose, puxa)


def longe_do_capuz(pose, onde, para, folga=19.0):
    """O arco que passaria pela cabeça vira para a esquerda dele, só o bastante para passar por fora do capuz."""
    p, r = (0.0, 0.0, 0.0), (0.0, 0.0, 0.0, 1.0)
    for o in CORRENTE + ["neck_01", "neck_02", "head"]:
        p, r = mais(p, girar(r, pose[o][0])), vezes(r, pose[o][1])
    ate, esquerda = mais(mais(p, girar(r, (6.0, 4.0, 0.0))), onde, -1.0), girar(no_corpo(pose, "clavicle_l", "l")[1], (1.0, 0.0, 0.0))

    def virado(graus):
        return girar(giro(unidade(cruz(para, esquerda)), graus), para)

    def passa(graus):
        v = virado(graus)
        return math.dist(ate, tuple(x * max(0.0, min(68.0, dot(ate, v))) for x in v)) >= folga
    if math.dist(ate, (0, 0, 0)) < folga or passa(0.0):
        return para
    de, a = 0.0, next((float(g) for g in range(4, 92, 4) if passa(g)), 90.0)
    for _ in range(8):
        meio = (de + a) / 2
        de, a = (de, meio) if passa(meio) else (meio, a)
    return virado(a)


def segurar_o_arco(pose, frente=1.0):
    """A mão esquerda fecha no arco onde a pose a deixou, com ele um pouco em pé; perto do chão, deita: não entra no piso.
    `frente` é quanto ele pode apontar para a frente e para trás: 0 o deixa ao lado do corpo, longe de quem está na frente."""
    p, r = no_corpo(pose, "hand_l", "l")
    onde = mais(p, girar(r, tuple(-x for x in NO_PUNHO)))
    para = mais(girar(r, tuple(-x for x in NA_MAO)), (0.0, 0.0, 0.6))
    para = unidade((para[0], para[1] * frente, para[2]))
    teto = max(0.0, min(0.95, (onde[2] - 5.0) / 66.0))
    if abs(para[2]) > teto:
        reto = unidade((para[0], para[1], 0.0)) if abs(para[2]) < 0.99 else (0.0, 1.0, 0.0)
        para = mais(tuple(x * math.sqrt(1 - teto * teto) for x in reto), (0.0, 0.0, 1.0), math.copysign(teto, para[2]))
    para = longe_do_capuz(pose, onde, para)
    ombro, dobra = (no_corpo(pose, o, "l")[0] for o in ("upperarm_l", "lowerarm_l"))
    aponta = mais(p, dobra, -1.0)           # a curva dele também deita: rente ao piso, o arco aponta para o lado, e não para baixo
    aponta = (aponta[0], aponta[1], aponta[2] * max(0.0, min(1.0, (onde[2] - 12.0) / 25.0)))
    pose = fechar_dedos(dict(pose), "l", 1.0, 0.0)
    pose = pegar(pose, "l", onde, para, mais(dobra, tuple((a + b) / 2 for a, b in zip(ombro, p)), -1.0), aponta)
    pose.update(weapon_l=CORDA, weapon_r=(*SETA, (0.0, 0.0, 0.0)))
    return pose


def com_o_arco(nome, chaves, entrada=0.04, saida=0.12, segurar=False):
    """Uma cena dele. Além dos trilhos do corpo: mao_e é o punho do arco (o lugar, a ponta de cima, para onde aponta, o cotovelo);
    `corda` diz quanto a mão direita está nela (0 a 1) e `puxa`, quantos cm; `flecha`, o tamanho dela (0: sem flecha)."""
    def acabar(pose, vale):
        v = vale("mao_e", da_mao(pose))
        pose = pegar(fechar_dedos(pose, "l", 1.0, 0.0), "l", v[:3], v[3:6], v[9:12], v[6:9])
        pose["weapon_l"] = CORDA
        livre, presa, inteira = no_punho(pose), vale("corda")[0], vale("flecha")[0]
        if presa > 0:
            pose = na_corda(fechar_dedos(dict(pose), "r", 1.0, 0.0), vale("puxa")[0], vale("cotovelo"))
            if presa < 1:
                pose = entre(livre, pose, presa)
        else:
            pose = livre
        pose["weapon_r"] = (*pose["weapon_r"][:2], (inteira,) * 3)
        return pose
    chaves = [(0.0, "reto", {**PORTE, **chaves[0][2]})] + list(chaves[1:])
    return montagem("AM_Arqueiro_" + nome, gravar("A_Arqueiro_" + nome, *quadros(chaves, "r", acabar)), entrada, saida, segurar)


def arco(de, x, y, z, sobe, frente, cotovelo):
    return (de, x, y, z, *sobe, *frente, *cotovelo)


# De onde toda cena sai e aonde volta: o mesmo porte do andar, com as pernas de quem está plantado.
PORTE = dict(bacia=(0, 0, 87), quadril=(16, 0, 0), tronco=(-10, 7, 0), pe_e=chao(13, 18, -6), pe_d=chao(-15, -16, 52),
             mao_e=arco("peito", 6, 32, -34, (-0.50, 0.34, 0.80), (-0.25, 0.80, -0.55), (0.80, -0.35, -0.50)),
             mao_d=peito(-4, 14, -34, (0.2, 0.9, 0.0), (0.9, 0.0, -0.3), (-0.75, -0.55, -0.35)),
             corda=(1,), puxa=(6,), flecha=(1,), cotovelo=(-0.75, -0.55, -0.35), dedos=(1, 0, 1, 0))
# De lado para o alvo, o braço do arco esticado nele, e a mão da corda na frente da boca: o capuz é largo, e do lado do rosto ela
# entraria nele.
MIRA = dict(bacia=(0, -4, 84), quadril=(56, 0, 0), tronco=(-10, 0, 0), olha=(0.92,), pe_e=chao(6, 25, -46), pe_d=chao(-8, -25, 86),
            mao_e=arco("alvo", -8, 65, 141, (-0.14, 0.0, 0.99), (0.08, 0.99, 0), (0.55, 0.1, -0.82)), cotovelo=(-0.75, -0.45, 0.55))
# O tiro: sobe o arco já puxando, segura um instante, solta aos 0,45 s (o Inicio da tabela) e busca outra flecha na aljava, que
# passa por fora do ombro direito, com a ponta por cima.
flecha = com_o_arco("Flecha", [
    (0.00, "reto", {}),
    (0.16, "sai", dict(bacia=(0, -2, 86), quadril=(38, 0, 0), tronco=(-12, 3, 0), pe_e=chao(9, 22, -28), pe_d=chao(-11, -22, 72), puxa=(10,),
                       mao_e=arco("alvo", 0, 49, 126, (-0.32, 0.15, 0.92), (-0.02, 0.98, -0.18), (0.70, -0.1, -0.68)))),
    (0.33, "chega", dict(**MIRA, puxa=(34,), treme=(0,))),
    (0.45, "reto", dict(**{**MIRA, "bacia": (0, -5, 84)}, puxa=(36,), corda=(1,), flecha=(1,), treme=(0.35,), dedos=(1, 0, 1, 0),
                        mao_d=peito(-6, 26, 10, (0.8, 0.5, 0.0), (0.5, -0.8, -0.3), (-0.75, -0.45, 0.55)))),
    # soltou: a mão abre e escapa para trás da orelha; o arco cai um pouco para a frente na mão
    (0.4667, "reto", dict(puxa=(0,), corda=(0,), flecha=(0,), treme=(0.5,), dedos=(1, 0, 0.25, 0))),
    (0.53, "chega", dict(mao_e=arco("alvo", -7, 66, 139, (-0.16, 0.30, 0.94), (0.06, 0.95, -0.30), (0.55, 0.1, -0.82)), treme=(0,), tronco=(-4, -2, 0),
                         mao_d=peito(-32, 2, 14, (0.3, 0.5, 0.8), (0.8, -0.5, 0.0), (-0.8, -0.3, 0.3)))),
    # a mão fecha na flecha, com o polegar para o fundo da aljava
    (0.64, "suave", dict(bacia=(0, -3, 86), quadril=(40, 0, 0), tronco=(-8, 4, 0), dedos=(1, 0, 0.7, 0), flecha=(0,),
                         mao_e=arco("alvo", 4, 50, 118, (-0.36, 0.36, 0.86), (-0.06, 0.90, -0.42), (0.75, -0.1, -0.62)),
                         mao_d=peito(-20, -14, 30, (0.60, -0.74, 0.30), (0.66, 0.67, 0.33), (-0.80, 0.55, 0.20)))),
    (0.67, "reto", dict(dedos=(1, 0, 1, 0), flecha=(1,), mao_d=peito(-21, -13, 33, (0.60, -0.74, 0.30), (0.66, 0.67, 0.33), (-0.80, 0.55, 0.20)))),
    (0.74, "reto", dict(mao_d=peito(-30, 10, 34, (0.30, 0.80, 0.47), (0.915, -0.255, -0.15), (-0.90, 0.20, -0.30)))),
    (0.83, "reto", dict(mao_d=peito(-16, 30, -8, (0.93, 0.12, -0.35), (0.27, 0.41, 0.87), (-0.80, -0.20, -0.50)), corda=(0,), olha=(0.85,),
                        mao_e=arco("alvo", 8, 42, 100, (-0.50, 0.36, 0.79), (-0.20, 0.84, -0.50), (0.80, -0.3, -0.55)))),
    (0.95, "suave", dict(PORTE, puxa=(6,)))])
# Quem chega perto leva a ponta do arco: ele sobe para trás do ombro esquerdo e desce para a frente, com a flecha na outra mão.
A_FLECHA_ATRAS = dict(corda=(0,), mao_d=peito(-27, -4, -30, (0.35, 0.55, -0.75), (0.90, -0.40, 0.15), (-0.7, -0.7, -0.1)))
soco1 = com_o_arco("Soco1", [
    (0.00, "reto", {}),
    (0.05, "reto", dict(mao_e=arco("alvo", 20, 34, 110, (0.12, 0.10, 0.99), (-0.10, 0.99, -0.10), (0.85, 0.0, -0.5)))),
    (0.11, "reto", dict(A_FLECHA_ATRAS, bacia=(0, -3, 85), quadril=(40, 0, 0), tronco=(-18, 2, 0),
                        mao_e=arco("alvo", 19, 24, 134, (0.02, -0.55, 0.83), (-0.12, 0.83, 0.54), (0.85, 0.2, -0.5)))),
    (0.18, "reto", dict(A_FLECHA_ATRAS, bacia=(0, 9, 84), quadril=(2, 0, 0), tronco=(6, 10, 0), pe_e=chao(13, 32, -4), pe_d=chao(-15, -18, 40),
                        mao_e=arco("alvo", 19, 52, 122, (-0.22, 0.90, 0.38), (-0.12, 0.36, -0.92), (0.75, 0.0, -0.65)))),
    (0.28, "chega", dict(A_FLECHA_ATRAS, bacia=(0, 11, 84), quadril=(-12, 0, 0), tronco=(14, 10, 0),
                         mao_e=arco("alvo", 19, 50, 106, (-0.20, 0.95, -0.22), (-0.10, -0.24, -0.96), (0.75, -0.1, -0.65)))),
    (0.50, "suave", dict(PORTE))])
# O tranco já está no primeiro quadro: o golpe do outro acabou de acertar.
atingido = com_o_arco("Atingido", [
    (0.00, "reto", dict(bacia=(0, -8, 85), quadril=(20, 0, 0), tronco=(-14, -8, 0), cabeca=(-10, 0, 0), puxa=(2,), pe_d=chao(-18, -30, 45),
                        mao_e=arco("peito", 12, 30, -26, (-0.40, 0.30, 0.86), (-0.25, 0.85, -0.45), (0.80, -0.35, -0.50)))),
    (0.07, "chega", dict(bacia=(0, -18, 80), quadril=(26, 0, 0), tronco=(-20, -20, 4), cabeca=(-18, 0, 0), puxa=(0,), pe_d=chao(-19, -38, 45),
                         mao_e=arco("peito", 18, 28, -20, (-0.30, 0.20, 0.93), (-0.20, 0.90, -0.35), (0.80, -0.35, -0.50)))),
    (0.42, "suave", dict(PORTE, cabeca=(0, 0, 0)))], 0.02, 0.12)


def de_outro(nome, dura, quadro, entrada, saida, segurar, frente=1.0):
    return montagem("AM_Arqueiro_" + nome, gravar("A_Arqueiro_" + nome, dura, lambda t: segurar_o_arco(quadro(t), frente)), entrada, saida, segurar)


# Preso, no ar, no chão e morrendo ele não larga o arco: as poses são as dos outros, com a mão esquerda fechada nele.
do_agarrao = poses_de("montar-pc06.py", "# ── 2. As poses", "# ── 3. Nos lutadores")
agarrado = de_outro("Agarrado", *do_agarrao["A_Pose_Agarrado"], 0.08, 0.15, True, 0.0)
finalizado = de_outro("Finalizado", *do_agarrao["A_Sombra_Finalizado"], 0.10, 0.10, True, 0.0)
das_quedas = poses_de("montar-pc03-poses.py", "# ── 1. As poses", "poses = {")
no_ar_ = de_outro("NoAr", *das_quedas["A_Pose_NoAr"], 0.06, 0.10, True)
caido = de_outro("Caido", *das_quedas["A_Pose_Caido"], 0.08, 0.10, True)
levantando = de_outro("Levantar", *das_quedas["A_Pose_Levantar"], 0.05, 0.12, True)
tonto_ = de_outro("Tonto", *das_quedas["A_Pose_Tonto"], 0.20, 0.15, True, 0.3)
dos_pares = poses_de("montar-pc12.py", "# ── 2. As poses", "# ── 3. O fogo do Long")
morrendo = {nome.split("_")[2]: de_outro(nome.split("_")[2], *dos_pares[nome], 0.10, 0.15, True, 0.0) for nome in dos_pares if nome.startswith("A_Sombra_")}

# ── 3. Andar e correr com o arco ─────────────────────────────────────────────────────────────────────────────
# Os mesmos passos do Shen (montar-pc09.py), com o porte daqui: o arco baixo e a flecha na corda.
exec(trecho("montar-pc09.py", "# ── 6. Andar, correr e pular com o bastão", "# ── 7. O vento").replace("_Shen", "_Arqueiro").replace("abp_shen", "abp_arqueiro"))

# ── 4. A flecha e a caveira ───────────────────────────────────────────────────────────────────────────────────
exec(trecho("montar-pc09.py", "# ── 7. O vento e a poeira do bastão", "m_rastro = material("))      # RAJADA, ADITIVO, o ruído e o caco
exec("class Fita" + DO_09.split("class Fita")[1].split("# Presa na mão")[0])
exec("class Luz" + DO_12.split("class Luz")[1].split("# A brasa por dentro")[0])                # e APAGA, a curva do clarão que morre
m_fio, m_faisca, m_poeira, m_lasca, m_chama, m_brasa, m_fita, m_brilho = (carregar(EFEITOS + "/" + n) for n in (
    "M_Bastao_Fio", "M_Estrela_Faisca", "M_Bastao_Poeira", "M_Bastao_Lasca", "M_Sopro_Chama", "M_Sopro_Brasa", "M_Fogo_Fita", "M_Fogo_Brilho"))


def em_outra_cor(texto, *trocas):
    """O mesmo material de outro script, com outras cores."""
    for de, para in trocas:
        if texto.count(de) != 1:
            raise RuntimeError("não achei a cor %s" % de)
        texto = texto.replace(de, para)
    return texto


# A fumaça da caveira é a do Mestre, verde-escura; o caco é o do chão, cor de osso velho.
exec(em_outra_cor(trecho("montar-pc07.py", "# ── 3. A fumaça", "ADITIVO = dict("), ("float3(0.022, 0.008, 0.042)", "float3(0.006, 0.046, 0.013)"),
                  ("float3(0.018, 0.014, 0.024)", "float3(0.010, 0.019, 0.011)"), ("float3(0.15, 0.12, 0.18)", "float3(0.080, 0.140, 0.070)")))
exec("def de_caco" + em_outra_cor(DO_09.split("def de_lasca")[1].split("\n\n\n")[0], ("0.10, 0.085, 0.07", "0.17, 0.20, 0.13")))
m_fumaca = material("M_Caveira_Fumaca", de_nuvem, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT,
                    translucency_lighting_mode=unreal.TranslucencyLightingMode.TLM_SURFACE)
m_caco = material("M_Caveira_Caco", de_caco, blend_mode=unreal.BlendMode.BLEND_MASKED)


def de_brasa_viva(m):
    """O fogo que mora dentro do osso: nunca parado, com o meio mais claro do que a beira."""
    vista = no(m, unreal.MaterialExpressionFresnel, -700, 0, exponent=1.5, base_reflect_fraction=0.0)
    treme = "float t = 0.82 + 0.18 * sin(Tempo * 23) * sin(Tempo * 9.1 + 1.7); return lerp(float3(1, 0.42, 0.10), float3(0.9, 0.10, 0.01), saturate(Beira)) * 16 * t;"
    me.connect_material_property(conta(m, treme, TRES, {"Beira": (vista, ""), "Tempo": (no(m, unreal.MaterialExpressionTime, -700, 120), "")}, 0), "",
                                 unreal.MaterialProperty.MP_EMISSIVE_COLOR)


m_brasa_viva = material("M_Caveira_Brasa", de_brasa_viva, shading_model=unreal.MaterialShadingModel.MSM_UNLIT)
osso_dela = tinta("MI_CaveiraOsso", (0.060, 0.078, 0.046), (0.10, 0.90, 0.24), 0.6, pasta=EFEITOS)       # a beira verde é o que a separa da noite
haste, fio, pena, ponta = (tinta(n, *cores, pasta=EFEITOS) for n, cores in (
    ("MI_FlechaHaste", ((0.075, 0.026, 0.014), (0.40, 0.22, 0.10), 0.5)), ("MI_FlechaFio", ((0.30, 0.010, 0.010), (0.5, 0.05, 0.03), 0.6)),
    ("MI_FlechaPena", ((0.55, 0.50, 0.41), (0.70, 0.64, 0.52), 0.85)), ("MI_FlechaPonta", ((0.52, 0.53, 0.56), (0.0, 0.0, 0.0), 0.28, 1.0))))

# A flecha corta o ar: um fio claro atrás dela e mais nada. A luz é só dos poderes.
s = sistema("NS_RastroDaFlecha")
Fita(s, "Fio", m_fio, 4.0, 0.13, onde="Engine.Owner.SystemXAxis * -30.0", quantos=90.0, forca=0.8)
ns_rastro_da_flecha = fechar(s)

s = sistema("NS_FlechaAcerta")
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=14).corpo(
    (0.25, 0.6), (1.2, 3.4), 3.0, (120.0, 420.0), peso=-980.0, freio=0.5)
Emissor(s, "Faiscas", "OmnidirectionalBurst", m_faisca).por(RAJADA, Spawn_Count=9).corpo(
    (0.10, 0.26), (1.2, 2.4), 2.0, (160.0, 520.0), peso=-600.0, freio=1.6)
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=5).corpo(
    (0.3, 0.6), (18.0, 34.0), 4.0, (20.0, 90.0), freio=2.0, cresce=(0.8, 1.8), forca=0.6)
ns_flecha_acerta = fechar(s)

# A caveira se desfaz enquanto voa: a fumaça fica para trás, os olhos riscam o ar e as brasas caem.
s = sistema("NS_RastroDaCaveira")
Emissor(s, "Fumaca", "Fountain", m_fumaca).por("SpawnRate", SpawnRate=75.0).corpo(
    (0.30, 0.80), (28.0, 54.0), 9.0, (0.0, 40.0), peso=45.0, cresce=(0.9, 1.7), forca=0.9).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset="Engine.Owner.SystemXAxis * -10.0")
Emissor(s, "Linguas", "Fountain", m_chama).por("SpawnRate", SpawnRate=80.0).corpo(
    (0.10, 0.24), (9.0, 20.0), 7.0, (0.0, 50.0), peso=200.0, cresce=(1.0, 0.35), forca=0.8).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset="Engine.Owner.SystemXAxis * -6.0 - Engine.Owner.SystemZAxis * 8.0")
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=80.0).corpo(
    (0.3, 0.85), (1.2, 2.8), 9.0, (20.0, 120.0), peso=-140.0, freio=1.2)
for n, lado in enumerate((-4.7, 4.7)):
    Fita(s, "Olho%d" % (n + 1), m_fita, 5.0, 0.17, onde="Engine.Owner.SystemXAxis * 8.0 + Engine.Owner.SystemYAxis * %.1f" % lado, quantos=90.0, forca=1.6)
ns_rastro_da_caveira = fechar(s)

s = sistema("NS_CaveiraEstoura")
Emissor(s, "Clarao", "OmnidirectionalBurst", m_brilho).por(RAJADA, Spawn_Count=1).corpo((0.14, 0.14), (125.0, 140.0), 0.5, (0.0, 1.0), forca=APAGA)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=26).corpo(
    (0.35, 1.0), (45.0, 100.0), 14.0, (80.0, 420.0), peso=40.0, freio=3.4, cresce=(0.8, 2.0), forca=0.9)
Emissor(s, "Chamas", "OmnidirectionalBurst", m_chama).por(RAJADA, Spawn_Count=14).corpo(
    (0.12, 0.30), (20.0, 42.0), 8.0, (80.0, 320.0), peso=120.0, freio=3.0, cresce=(0.8, 1.2))
Emissor(s, "Cacos", "OmnidirectionalBurst", m_caco).por(RAJADA, Spawn_Count=22).corpo(
    (0.5, 1.0), (2.5, 7.0), 8.0, (220.0, 700.0), peso=-980.0, freio=0.4)
Emissor(s, "Brasas", "OmnidirectionalBurst", m_brasa).por(RAJADA, Spawn_Count=40).corpo(
    (0.3, 0.9), (1.3, 3.0), 8.0, (160.0, 640.0), peso=-420.0, freio=1.5)
Luz(s, "Luz", 0.26, 420.0, 400.0, APAGA)
ns_caveira_estoura = fechar(s)

DE_VOAR = {}
for id_, nome, malha, tintas, tamanho, esfera, voo, estouro, campos in (
        ("flecha", "BP_Flecha", sm_flecha, [haste, fio, pena, ponta], 1.0, 16.0, ns_rastro_da_flecha, ns_flecha_acerta,
         dict(intensidade_da_luz=0.0, som_de_disparo=SOM["S_Arco_Solta"], som_de_impacto=SOM["S_Flecha_Acerto"])),
        ("caveira", "BP_Caveira", sm_caveira, [osso_dela, m_brasa_viva], 1.15, 30.0, ns_rastro_da_caveira, ns_caveira_estoura,
         dict(intensidade_da_luz=6000.0, tremeluzir=0.35, som_de_disparo=SOM["S_Caveira_Lancar"], som_de_impacto=SOM["S_Caveira_Estoura"],
              marca_no_chao=carregar(EFEITOS + "/M_Sopro_Queimado"), raio_da_marca=80.0))):
    bp, padrao = blueprint(nome, EFEITOS, unreal.PDSProjetil)
    if len(malha.get_editor_property("static_materials")) != len(tintas):
        raise RuntimeError("%s tem %d materiais, e são %d tintas" % (nome, len(malha.get_editor_property("static_materials")), len(tintas)))
    por_campos(padrao.get_editor_property("malha"), static_mesh=malha, override_materials=tintas, relative_scale3d=unreal.Vector(tamanho, tamanho, tamanho))
    padrao.get_editor_property("esfera").set_editor_property("sphere_radius", esfera)
    padrao.get_editor_property("efeito").set_editor_property("asset", voo)
    por_campos(padrao, efeito_de_impacto=estouro, **campos)
    if id_ == "caveira":
        por_campos(padrao.get_editor_property("luz"), light_color=unreal.Color(r=96, g=255, b=112, a=255), attenuation_radius=650.0)
    guardar(bp)
    DE_VOAR[id_] = bp.generated_class()

# ── 5. Cada som na sua hora ───────────────────────────────────────────────────────────────────────────────────
exec("def avisos(" + DO_09.split("def avisos(")[1].split("\n\n\n")[0])
exec("def soa(" + DO_09.split("def soa(")[1].split("\n\n\n")[0])
exec("def toca(" + DO_12.split("def toca(")[1].split("\n\n\n")[0])
ns_por_dentro, ns_pela_boca = (carregar(EFEITOS + "/" + n) for n in ("NS_BrasaPorDentro", "NS_BrasaPelaBoca"))
exec(trecho("montar-pc12.py", "# Quem cai:", "for nome, am in zip(NA_QUEDA"))
if set(morrendo) != set(NA_QUEDA):
    raise RuntimeError("as mortes do Arqueiro não são as do montar-pc12.py: %s" % sorted(set(morrendo) ^ set(NA_QUEDA)))
for nome, am in morrendo.items():
    avisos(am, *NA_QUEDA[nome])
# O arco range enquanto verga; quem o solta é a flecha (SomDeDisparo). Depois, a mão na aljava.
avisos(flecha, toca("S_Arco_Puxa", 0.06, 0.8), toca("S_Pano_1", 0.02, 0.5), toca("S_Pano_2", 0.60, 0.6))
avisos(soco1, *soa("S_Perna_Vento", 0.10), toca("S_Folego_Solta", 0.16, 0.6))

# ── 6. O Arqueiro ─────────────────────────────────────────────────────────────────────────────────────────────
bp_arqueiro, padrao = blueprint("BP_Arqueiro", LUTADORES, unreal.PDSInimigo)
corpo_de_manny(padrao, None, 1.0)
por_campos(padrao.get_editor_property("mesh"), skeletal_mesh_asset=carregar(SK_ARQUEIRO), override_materials=[], anim_class=abp_arqueiro.generated_class())
por_campos(padrao, id_do_lutador="arqueiro")
E = unreal.PDSEstado
DOS_MONGES = {nome: quem for quem, nomes in (("long", ("CoiceDoDragao", "GarrasDoTigre", "RaizArrancada", "BrasaInterior")),
                                             ("shen", ("GolpeDoPilao", "MoinhoDeBambu", "QuebraJoelho", "MontanhaQueCai"))) for nome in nomes}
por_campos(
    padrao.get_editor_property("combate"), montagens={"flecha": flecha, "soco1": soco1}, projeteis={"flecha": DE_VOAR["flecha"]},
    osso_do_projetil="hand_l", montagem_atingido=atingido, montagem_finalizado=finalizado,
    poses={estado: por_campos(unreal.PDSPose(), montagem=m) for estado, m in (
        (E.AGARRADO, agarrado), (E.ARREMESSADO, no_ar_), (E.LANCADO, no_ar_), (E.CAIDO, caido), (E.MORTO, caido), (E.LEVANTANDO, levantando), (E.TONTO, tonto_))},
    montagens_ao_ser_finalizado={"%s.%s" % (DOS_MONGES[nome], nome[0].lower() + nome[1:]): am for nome, am in morrendo.items()})
dar_som(padrao)
guardar(bp_arqueiro)

# O corte e o sangue dele são os dos outros do clã (montar-pc11.py).
PARTES = "/Game/PunhosDeShaolin/Partes"
DO_CLA = ("Arqueiro",)
m_carne, m_osso, m_respingo, m_poca, ns_jato, ns_toco, ns_queima, ns_pingo = (carregar(EFEITOS + "/" + n) for n in (
    "M_Carne", "M_Osso", "M_Sangue_Respingo", "M_Sangue_Poca", "NS_Sangue_Jato", "NS_Sangue_Toco", "NS_Queima", "NS_Sangue_Pingo"))
exec(trecho("montar-pc11.py", "# ── 3. As partes", "unreal.log(").replace('(*DO_CLA, "Long", "Shen")', "DO_CLA"))

# ── 7. Quem os chama ──────────────────────────────────────────────────────────────────────────────────────────
bp_feiticeiro = carregar(LUTADORES + "/BP_Feiticeiro")
dele = unreal.get_default_object(bp_feiticeiro.generated_class()).get_editor_property("combate")
dele.set_editor_property("projeteis", {**{str(k): v for k, v in dele.get_editor_property("projeteis").items()}, "caveira": DE_VOAR["caveira"]})
guardar(bp_feiticeiro)
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_Fase1_Patio")
diretor = unreal.GameplayStatics.get_actor_of_class(mundo, unreal.PDSDiretorDaFase)
diretor.set_editor_property("inimigos", {**{str(k): v for k, v in diretor.get_editor_property("inimigos").items()}, "arqueiro": bp_arqueiro.generated_class()})
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_Fase1_Patio"):
    raise RuntimeError("não consegui salvar o L_Fase1_Patio")

unreal.log_warning("[PC-82] Arqueiro montado: %d mortes, %d partes, a flecha e a caveira." % (len(morrendo), len(partes["Arqueiro"])))

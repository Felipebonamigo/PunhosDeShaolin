# PUNHOS DE SHAOLIN — monta o menu, a escolha do monge e o Shen com o bastão (depois do montar-pc08.py).
# Antes, fora da Unreal, o bastão, o pedestal e os sons:
#   blender -b --factory-startup -P Tools/blender/modelar-pecas.py      →  Art/Pecas/SM_Bastao.fbx e SM_Pedestal.fbx
#   python Tools/gerar-sons.py                                          →  Art/Sons/*.wav
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc09.py
# Pode rodar de novo: refaz tudo, inclusive o L_Menu. Quem rodar de novo o montar-pc07.py ou o montar-pc08.py roda este depois:
# eles refazem o BP_ModoDeLuta só com o Long e a WBP_FimDeJogo sem o "Voltar ao menu".
# Cria em Content/PunhosDeShaolin:
#   Lutadores/  SM_Bastao, as cores dele, MI_PanoDoShen e BP_Shen (o BP_ModoDeLuta passa a conhecê-lo)
#   Animacoes/  os golpes, a guarda, as quedas e os passos do Shen (A_Shen_* e AM_Shen_*), BS_Shen e ABP_Shen; a espera e a
#               saudação dos dois monges no menu
#   Efeitos/    M_Bastao_*, NS_RastroDoBastao, NS_TempestadeDoBastao e NS_PoeiraDoBastao
#   Interface/  WBP_LinhaDoMenu, WBP_Menu e BP_HudDoMenu (e a WBP_FimDeJogo ganha o "Voltar ao menu")
#   Sons/       os do bastão e os do menu, SC_Musica, SC_Efeitos e SM_Opcoes (o volume das opções)
#   Templo/     SM_Pedestal          Mapas/  L_Menu, BP_ModoDoMenu e BP_InstanciaDoJogo
# O corpo do Shen é o do montar-trajes.py, se já estiver pronto; senão, o Manny, provisório. O bastão e os movimentos são nossos.
import csv
import os

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
# Só as funções e os nomes de pasta: poses, materiais, Niagara, corpo do Manny, interface e mapa.
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
TEMPLO, PATIO = "/Game/PunhosDeShaolin/Templo", "/Game/PunhosDeShaolin/Patio"
for velho in ("Efeitos/NS_RastroDoBastao", "Efeitos/NS_TempestadeDoBastao", "Efeitos/NS_PoeiraDoBastao", "Interface/WBP_LinhaDoMenu",
              "Interface/WBP_Menu"):
    if os.path.exists(CONTEUDO + velho + ".uasset"):
        os.remove(CONTEUDO + velho + ".uasset")
PINCEL = {n: carregar(INTERFACE + "/" + n) for n in ("T_Pincelada", "T_PinceladaFina", "T_Circulo", "T_Seta", "T_Mancha")}
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
exec("def ator" + DO_08.split("def ator")[1].split("for n, p in enumerate(planta.PECAS)")[0])

# ── 1. O bastão, o pedestal e os sons ─────────────────────────────────────────────────────────────────────


def com_cores(malha, cores):
    """Cada encaixe de material da malha vem com o nome que tinha no Blender."""
    for i, encaixe in enumerate(malha.get_editor_property("static_materials")):
        malha.set_material(i, cores[str(encaixe.get_editor_property("material_slot_name"))])
    biblioteca.save_loaded_asset(malha)
    return malha


sm_bastao = com_cores(peca_de_fora("SM_Bastao", LUTADORES, 181.0), {
    "MadeiraClara": tinta("MI_BastaoMadeira", (0.30, 0.17, 0.075), aspereza=0.42),
    "Bronze": tinta("MI_BastaoBronze", (0.55, 0.33, 0.12), aspereza=0.35, metal=1.0),
    "Couro": tinta("MI_BastaoCouro", (0.055, 0.025, 0.014), aspereza=0.7)})
sm_pedestal = peca_de_fora("SM_Pedestal", TEMPLO, 160.0)
por_campos(sm_pedestal.get_editor_property("body_setup"), collision_trace_flag=unreal.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
com_cores(sm_pedestal, {"Pedra": carregar(PATIO + "/M_PC02_PedraSeca")})
SOM = {n: importar("Art/Sons/%s.wav" % n, SONS, n) for n in (
    "S_Bastao_Vento", "S_Bastao_Chao", "S_Tempestade", "S_Menu_Passar", "S_Menu_Escolher")}

base = pose_de("/Rifle/MF_Rifle_Idle_ADS", 0.0)
em_pe = {**base, **pose_de("/Unarmed/MM_Idle", 0.0)}      # os ossos corretivos do braço vêm da guarda

# ── 2. O bastão nas mãos ──────────────────────────────────────────────────────────────────────────────────
# O bastão tem 180 cm e fica preso na mão direita, a 50 cm do pé dele; a esquerda corre por ele. No espaço da mão do Manny
# (os números da direita; a esquerda é tudo com o sinal trocado): para os dedos, do mindinho ao indicador, e a palma.
PE, PONTA = 50.0, 130.0
DEDOS, NOS, PALMA = (-0.9940, -0.1070, 0.0200), (0.0342, -0.1330, 0.9905), (-0.1033, 0.9853, 0.1359)
NO_PUNHO = tuple(8.2 * f - 0.7 * k + 3.0 * p for f, k, p in zip(DEDOS, NOS, PALMA))
# O bastão cruza a palma um pouco para os dedos, como numa lança apontada: o punho dobra menos.
_s, _c = math.sin(math.radians(24)), math.cos(math.radians(24))
NA_MAO = tuple(k * _c + f * _s for f, k in zip(DEDOS, NOS))
ATRAVES = tuple(f * _c - k * _s for f, k in zip(DEDOS, NOS))


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def mais(a, b, k=1.0):
    return tuple(x + k * y for x, y in zip(a, b))


def unidade(a):
    n = math.sqrt(dot(a, a))
    return tuple(x / n for x in a)


def cruz(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def ao_contrario(q):
    return (-q[0], -q[1], -q[2], q[3])


def levar(de, para):
    """A rotação que leva três eixos (perpendiculares) em outros três."""
    m = [[sum(p[i] * d[j] for d, p in zip(de, para)) for j in range(3)] for i in range(3)]
    t = m[0][0] + m[1][1] + m[2][2]
    if t > 0:
        s = math.sqrt(t + 1) * 2
        return ((m[2][1] - m[1][2]) / s, (m[0][2] - m[2][0]) / s, (m[1][0] - m[0][1]) / s, s / 4)
    i = max(range(3), key=lambda n: m[n][n])
    j, k = (i + 1) % 3, (i + 2) % 3
    s = math.sqrt(1 + m[i][i] - m[j][j] - m[k][k]) * 2
    q = [0.0] * 4
    q[i], q[j], q[k], q[3] = s / 4, (m[j][i] + m[i][j]) / s, (m[k][i] + m[i][k]) / s, (m[k][j] - m[j][k]) / s
    return tuple(q)


def pegar(pose, lado, ponto, direcao, cotovelo, frente=None):
    """Fecha a mão no bastão: o punho em `ponto`, o polegar para `direcao` e o cotovelo caindo para `cotovelo`. Os nós dos dedos
    ficam para onde vai o antebraço, ou para `frente`."""
    sinal = 1.0 if lado == "r" else -1.0
    ombro = no_corpo(pose, "upperarm_" + lado, lado)[0]
    l1, l2 = (math.sqrt(dot(p, p)) for p in (pose["lowerarm_" + lado][0], pose["hand_" + lado][0]))
    d = unidade(direcao)
    antebraco = unidade(mais(ponto, ombro, -1.0))
    for _ in range(12):
        segue = frente or antebraco
        atraves = unidade(mais(segue, d, -dot(segue, d)))
        palma = cruz(atraves, d) if lado == "r" else cruz(d, atraves)
        mao = levar([tuple(sinal * x for x in v) for v in (NA_MAO, ATRAVES, PALMA)], (d, atraves, palma))
        punho = mais(ponto, girar(mao, tuple(sinal * x for x in NO_PUNHO)), -1.0)
        alcance = mais(punho, ombro, -1.0)
        longe = max(abs(l1 - l2) + 1.0, min((l1 + l2) * 0.998, math.sqrt(dot(alcance, alcance))))
        reto = unidade(alcance)
        a = (l1 * l1 - l2 * l2 + longe * longe) / (2 * longe)
        fora = unidade(mais(cotovelo, reto, -dot(cotovelo, reto)))
        no_cotovelo = mais(mais(ombro, reto, a), fora, math.sqrt(max(0.0, l1 * l1 - a * a)))
        punho = mais(ombro, reto, longe)
        antebraco = unidade(mais(punho, no_cotovelo, -1.0))
    pose = apontar(pose, "upperarm_", "lowerarm_", lado, mais(no_cotovelo, ombro, -1.0))
    pose = apontar(pose, "lowerarm_", "hand_", lado, antebraco)
    pai = no_corpo(pose, "lowerarm_" + lado, lado)[1]
    pose["hand_" + lado] = (pose["hand_" + lado][0], vezes(ao_contrario(pai), mao))
    return pose


def mao_em(pose, lado, ponto, dedos, palma, cotovelo):
    """A mão com a palma em `ponto`: os dedos para `dedos`, a palma virada para `palma` e o cotovelo caindo para `cotovelo`."""
    sinal = 1.0 if lado == "r" else -1.0
    dedos = unidade(dedos)
    palma = unidade(mais(palma, dedos, -dot(palma, dedos)))
    nos = cruz(palma, dedos) if lado == "r" else cruz(dedos, palma)
    mao = levar([tuple(sinal * x for x in v) for v in (DEDOS, NOS, PALMA)], (dedos, nos, palma))
    ombro = no_corpo(pose, "upperarm_" + lado, lado)[0]
    l1, l2 = (math.sqrt(dot(p, p)) for p in (pose["lowerarm_" + lado][0], pose["hand_" + lado][0]))
    alcance = mais(mais(mais(ponto, dedos, -8.2), palma, -3.0), ombro, -1.0)
    longe = max(abs(l1 - l2) + 1.0, min((l1 + l2) * 0.998, math.sqrt(dot(alcance, alcance))))
    reto = unidade(alcance)
    a = (l1 * l1 - l2 * l2 + longe * longe) / (2 * longe)
    fora = unidade(mais(cotovelo, reto, -dot(cotovelo, reto)))
    no_cotovelo = mais(mais(ombro, reto, a), fora, math.sqrt(max(0.0, l1 * l1 - a * a)))
    pose = apontar(pose, "upperarm_", "lowerarm_", lado, mais(no_cotovelo, ombro, -1.0))
    pose = apontar(pose, "lowerarm_", "hand_", lado, mais(mais(ombro, reto, longe), no_cotovelo, -1.0))
    pai = no_corpo(pose, "lowerarm_" + lado, lado)[1]
    pose["hand_" + lado] = (pose["hand_" + lado][0], vezes(ao_contrario(pai), mao))
    return pose


def bastao_de(pose):
    """(onde a mão direita pega, para onde a ponta aponta), no espaço do corpo."""
    p, r = no_corpo(pose, "hand_r", "r")
    return mais(p, girar(r, NO_PUNHO)), girar(r, NA_MAO)


def fechar_as_maos(pose):
    """Os dedos da direita, fechados no punho do fuzil; o indicador larga o gatilho e copia o médio."""
    pose = dict(pose)
    for osso, (p, r) in base.items():
        if osso.endswith("_r") and osso.split("_")[0] in ("thumb", "index", "middle", "ring", "pinky"):
            if osso.startswith("index_0"):
                r = base[osso.replace("index", "middle")][1]
            for lado in "lr":
                o = osso[:-1] + lado
                pose[o] = (pose.get(o, base[o])[0], r)
    return pose


COTOVELOS = ((-0.62, -0.35, -0.70), (0.55, -0.30, -0.78))


def com_bastao(corpo, ponto, direcao, esquerda, cotovelos=COTOVELOS):
    """Põe o bastão no lugar e as duas mãos nele; `esquerda` é a quantos cm da direita ela pega (None: a mão fica solta)."""
    pose = pegar(corpo, "r", ponto, direcao, cotovelos[0])
    if esquerda is None:
        return pose
    onde, para = bastao_de(pose)
    return pegar(pose, "l", mais(onde, para, esquerda), para, cotovelos[1])


def no_peito(pose, ponto, direcao):
    """Um lugar contado do peito (a esquerda, a frente e o alto dele) vira um lugar do corpo."""
    p, r = no_corpo(pose, "spine_05", "r")
    gira = vezes(r, ao_contrario(no_corpo(em_pe, "spine_05", "r")[1]))
    return mais(p, girar(gira, ponto)), girar(gira, direcao)


def no_porte(pose, ponto=(-19.0, 24.0, -30.0), direcao=(0.62, 0.22, 0.75), esquerda=50.0):
    """O bastão atravessado na frente do peito, com as duas mãos: anda, corre, cai e apanha com ele assim."""
    onde, para = no_peito(pose, ponto, direcao)
    return com_bastao(fechar_as_maos(pose), onde, para, esquerda)

# ── 3. Os golpes do Shen (o rosto olha para +Y; a esquerda é +X; cm e segundos) ───────────────────────────
RITMOS = {"suave": suave, "sai": lambda t: t * t, "chega": lambda t: 1 - (1 - t) ** 2, "reto": lambda t: t}
TORNOZELO = 8.6     # a altura do osso do pé quando a sola está no chão


def curvar(a, b, t):
    """Gira de uma direção para a outra pelo caminho mais curto, no mesmo passo o tempo todo."""
    a, b = unidade(a), unidade(b)
    ang = math.acos(max(-1.0, min(1.0, dot(a, b))))
    if ang < 1e-4:
        return b
    return tuple((math.sin((1 - t) * ang) * x + math.sin(t * ang) * y) / math.sin(ang) for x, y in zip(a, b))


def pisar(pose, lado, x, y, aponta, alto=0.0):
    """O pé no chão em (x, y), com a ponta virada `aponta` graus para fora, e o joelho para onde o pé aponta."""
    sinal = 1.0 if lado == "l" else -1.0
    g = math.radians(aponta)
    frente = (sinal * math.sin(g), math.cos(g), 0.0)
    quadril = no_corpo(pose, "thigh_" + lado, lado)[0]
    l1, l2 = (math.sqrt(dot(p, p)) for p in (pose["calf_" + lado][0], pose["foot_" + lado][0]))
    alcance = mais((x, y, TORNOZELO + alto), quadril, -1.0)
    longe = min((l1 + l2) * 0.998, math.sqrt(dot(alcance, alcance)))
    reto = unidade(alcance)
    a = (l1 * l1 - l2 * l2 + longe * longe) / (2 * longe)
    dobra = unidade(mais(mais(frente, (0, 0, 0.25)), reto, -dot(mais(frente, (0, 0, 0.25)), reto)))
    joelho = mais(mais(quadril, reto, a), dobra, math.sqrt(max(0.0, l1 * l1 - a * a)))
    tornozelo = mais(quadril, reto, longe)
    calcanhar = max(0.0, tornozelo[2] - TORNOZELO - alto)       # a perna não chega: o calcanhar sobe
    return perna(pose, lado, mais(joelho, quadril, -1.0), mais(tornozelo, joelho, -1.0),
                 mais(tuple(v * 15.2 for v in frente), (0, 0, -6.0 - 0.9 * calcanhar)))


def olhar(pose, quanto=0.85):
    """O rosto volta para a frente quando o tronco torce: metade no pescoço, o resto na cabeça."""
    pose = dict(pose)
    corrente = CORRENTE + ["neck_01", "neck_02", "head"]
    for osso, parte in (("neck_01", 0.5), ("head", 1.0)):
        r, alvo = (0.0, 0.0, 0.0, 1.0), (0.0, 0.0, 0.0, 1.0)
        for o in corrente[:corrente.index(osso)]:
            r = vezes(r, pose[o][1])
        for o in corrente[:corrente.index(osso) + 1]:
            alvo = vezes(alvo, em_pe[o][1])
        meu = pose[osso][1]
        pose[osso] = (pose[osso][0], misturar(meu, vezes(ao_contrario(r), alvo), parte * quanto))
    return pose


# O corpo de cada instante, em números: tronco torcido (+ para a esquerda) e curvado, bacia (lado, frente, alto) e cada pé
# (lado, frente, quanto aponta para fora).
def corpo(torcido=0.0, curvado=0.0, bacia=(0, 0, 90), esq=(17, 24, 15), dir_=(-17, -20, 40), alto=(0, 0)):
    return (torcido, curvado, *bacia, *esq, *dir_, *alto)


def posar(n):
    p = tombar(tronco(fechar_as_maos(base), n[0], n[1]), 0.0, n[4], -n[3])
    p["pelvis"] = (mais(p["pelvis"][0], (n[2] - p["pelvis"][0][0], 0, 0)), p["pelvis"][1])
    return olhar(pisar(pisar(p, "l", *n[5:8], n[11]), "r", *n[8:11], n[12]))


def golpe(nome, chaves, saida=0.10, segurar=False, voltas=None, entrada=0.03):
    """Uma montagem de bastão. Cada chave: (segundo, corpo, onde a direita pega, para onde vai a ponta, a quantos cm dela
    pega a esquerda, ritmo até a chave). Tudo anda em números, e pernas e mãos acham o chão e o bastão de novo em cada
    quadro. `voltas` é o giro do corpo inteiro em volta de si (graus) em cada segundo."""
    dura = chaves[-1][0]

    def quadro(t):
        agora = t * dura
        i = next((k for k in range(1, len(chaves)) if agora <= chaves[k][0] + 1e-6), len(chaves) - 1)
        (t0, c0, p0, d0, e0, _), (t1, c1, p1, d1, e1, ritmo) = chaves[i - 1], chaves[i]
        u = RITMOS[ritmo](min(1.0, (agora - t0) / (t1 - t0)))
        meio = [tuple(a + (b - a) * u for a, b in zip(x, y)) for x, y in ((c0, c1), (p0, p1))]
        pose = com_bastao(posar(meio[0]), meio[1], curvar(d0, d1, u), e0 + (e1 - e0) * u)
        if voltas:
            (x, y, z), r = pose["pelvis"]
            g = giro((0, 0, 1), voltas(agora))
            pose["pelvis"] = (girar(g, (x, y, z)), vezes(g, r))
        return pose
    return montagem("AM_Shen_" + nome, gravar("A_Shen_" + nome, dura, quadro), entrada, saida, segurar)


FIRME = dict(bacia=(0, 0, 88), esq=(17, 26, 12), dir_=(-18, -24, 45))
AVANCO = dict(bacia=(0, 16, 78), esq=(16, 62, 6), dir_=(-18, -44, 40))
NA_GUARDA = (corpo(-12, 8, **FIRME), (-20.0, 14.0, 94.0), (0.20, 0.82, 0.53), 52.0)

# 1. De cima para baixo: a ponta desce do alto do ombro direito até o peito do outro.
soco1 = golpe("Soco1", [
    (0.00, corpo(-26, 0, **FIRME), (-22, 16, 122), (-0.10, 0.10, 0.99), 42, "reto"),
    (0.06, corpo(-8, 8, **FIRME), (-16, 38, 126), (-0.06, 0.72, 0.70), 42, "sai"),
    (0.11, corpo(16, 16, **AVANCO), (-8, 60, 110), (0.06, 0.99, -0.05), 40, "reto"),
    (0.17, corpo(20, 18, **AVANCO), (-6, 60, 104), (0.10, 0.97, -0.20), 40, "chega"),
    (0.30, corpo(26, 12, **FIRME), (0, 40, 108), (0.62, 0.76, 0.02), 40, "suave")])
# 2. A volta, na altura do peito: da esquerda para a direita, com a cintura.
soco2 = golpe("Soco2", [
    (0.00, corpo(32, 10, **FIRME), (2, 38, 112), (0.86, 0.50, 0.06), 40, "reto"),
    (0.06, corpo(14, 12, **AVANCO), (-6, 54, 112), (0.45, 0.89, 0.04), 40, "sai"),
    (0.11, corpo(-14, 14, **AVANCO), (-16, 56, 112), (-0.22, 0.97, 0.03), 38, "reto"),
    (0.17, corpo(-34, 12, **AVANCO), (-28, 42, 108), (-0.80, 0.60, 0.02), 36, "chega"),
    (0.30, corpo(-38, 14, **FIRME), (-32, 12, 100), (-0.80, 0.20, -0.36), 36, "suave")])
# 3. O que lança: a ponta sai de trás, raspa o chão pelo lado direito e sobe na frente até passar da cabeça.
soco3 = golpe("Soco3", [
    (0.00, corpo(-38, 16, (0, -4, 80), (17, 26, 12), (-20, -26, 45)), (-34, 6, 92), (-0.66, -0.50, -0.46), 34, "reto"),
    (0.07, corpo(-26, 24, (0, 8, 70), (16, 50, 6), (-20, -36, 45)), (-30, 30, 78), (-0.66, 0.62, -0.50), 34, "sai"),
    (0.12, corpo(-4, 18, (0, 16, 74), (16, 62, 6), (-18, -44, 40)), (-16, 56, 92), (-0.10, 0.99, -0.16), 38, "reto"),
    (0.20, corpo(20, -4, (0, 20, 88), (16, 60, 6), (-16, -28, 40)), (-6, 50, 140), (0.05, 0.42, 0.90), 42, "chega"),
    (0.32, corpo(22, -8, (0, 20, 90), (16, 60, 6), (-16, -24, 40)), (-6, 42, 146), (0.10, 0.16, 0.98), 42, "chega"),
    (0.50, *NA_GUARDA, "suave")])
# Varrida: agacha com o bastão atrás do ombro direito e gira uma volta inteira para a esquerda, com ele rente ao chão. A ponta
# cruza a frente aos 0,15 s, que é quando a tabela acerta, e segue por trás até fechar a volta.
RASO = dict(bacia=(0, 0, 52), esq=(24, 34, 20), dir_=(-34, -30, 60))
chute = golpe("Chute", [
    (0.00, corpo(-24, 14, (0, 0, 74), (18, 28, 14), (-24, -26, 50)), (-32, 8, 78), (-0.86, -0.20, -0.36), 34, "reto"),
    (0.05, corpo(-36, 28, **RASO), (-34, 6, 52), (-0.76, -0.58, -0.28), 34, "sai"),
    (0.16, corpo(-34, 30, **RASO), (-34, 8, 50), (-0.76, -0.58, -0.27), 34, "reto"),
    (0.34, corpo(-10, 32, **RASO), (-22, 40, 48), (-0.30, 0.90, -0.27), 34, "suave"),
    (0.42, corpo(0, 24, (0, 0, 64), (20, 32, 16), (-28, -28, 52)), (-20, 36, 66), (0.10, 0.96, -0.20), 40, "chega"),
    (0.55, *NA_GUARDA, "suave")], voltas=lambda s: -360.0 * max(0.0, min(1.0, (s - 0.04) / 0.32)))
# No ar: a machadada, com os joelhos recolhidos.
AR = dict(bacia=(0, 0, 92), esq=(14, 22, 5), dir_=(-14, -22, 10))
chute_aereo = golpe("ChuteAereo", [
    (0.00, corpo(-8, -14, **AR, alto=(34, 26)), (-12, 6, 158), (-0.05, -0.55, 0.83), 34, "reto"),
    (0.06, corpo(-4, -4, **AR, alto=(38, 30)), (-12, 26, 162), (-0.05, 0.35, 0.94), 36, "sai"),
    (0.13, corpo(4, 26, **AR, alto=(34, 24)), (-10, 52, 118), (0.0, 0.95, -0.30), 40, "reto"),
    (0.20, corpo(6, 34, **AR, alto=(30, 20)), (-10, 46, 96), (0.02, 0.80, -0.60), 40, "chega"),
    (0.45, corpo(4, 28, **AR, alto=(26, 14)), (-12, 42, 96), (0.05, 0.84, -0.54), 40, "suave")])
# Estocada: recolhe o bastão no quadril e o empurra inteiro, com o corpo atrás.
LONGE = dict(bacia=(0, 24, 70), esq=(15, 84, 4), dir_=(-17, -62, 38))
investida = golpe("Investida", [
    (0.00, corpo(-34, 6, **FIRME), (-26, -12, 100), (0.10, 0.99, 0.06), 58, "reto"),
    (0.05, corpo(-36, 10, **AVANCO), (-26, -8, 98), (0.10, 0.99, 0.06), 58, "suave"),
    (0.11, corpo(30, 24, **LONGE), (-6, 74, 108), (0.0, 1.0, 0.02), 22, "sai"),
    (0.32, corpo(32, 26, **LONGE), (-6, 78, 106), (0.0, 1.0, 0.0), 20, "chega"),
    (0.55, *NA_GUARDA, "suave")])
# Tempestade do Bastão: três voltas com o bastão aberto na altura do peito, que sobe e desce; no fim, a ponta para na frente.
GIRA = dict(bacia=(0, 0, 78), esq=(24, 20, 25), dir_=(-24, -20, 50))
def _onda(n): return (-16, 48, 112 + (16 if n % 2 else -12)), (-0.30, 0.95, 0.10 if n % 2 else -0.14)
especial = golpe("Especial", [
    (0.00, corpo(-40, 6, **GIRA), (-32, 14, 104), (-0.92, 0.10, 0.10), 34, "reto"),
    (0.09, corpo(-36, 4, **GIRA), (-22, 40, 106), (-0.72, 0.68, -0.05), 32, "sai")]
    + [(0.10 + 0.125 * n, corpo(-18, -2 if n % 2 else 10, **GIRA), *_onda(n), 30, "suave") for n in range(5)]
    + [(0.66, corpo(18, 18, **AVANCO), (-6, 58, 104), (0.04, 0.99, -0.08), 40, "chega"),
       (0.75, *NA_GUARDA, "suave")], voltas=lambda s: 1080.0 * suave(max(0.0, min(1.0, (s - 0.04) / 0.58))), saida=0.12)
# Pisão: no caído, o bastão inteiro do alto até o chão.
pisao = golpe("Pisao", [
    (0.00, corpo(-14, -4, **FIRME), (-16, 22, 140), (-0.05, 0.10, 0.99), 40, "reto"),
    (0.10, corpo(-6, -12, (0, 6, 92), (17, 34, 10), (-18, -24, 45)), (-12, 14, 164), (-0.05, -0.50, 0.86), 36, "chega"),
    (0.18, corpo(8, 38, (0, 18, 66), (18, 58, 8), (-20, -42, 42)), (-8, 66, 58), (0.0, 0.95, -0.33), 40, "sai"),
    (0.32, corpo(8, 40, (0, 18, 65), (18, 58, 8), (-20, -42, 42)), (-8, 66, 56), (0.0, 0.95, -0.32), 40, "suave"),
    (0.55, *NA_GUARDA, "suave")])

# ── 4. Guarda, agarrão, quedas e passos com o bastão ──────────────────────────────────────────────────────
def poses_de(arquivo, de, ate):
    """As animações que outro script de montagem grava, sem gravar nada: {nome: (segundos, quadro)}."""
    feitas = {}
    g = dict(globals(), gravar=lambda nome, dura, quadro: feitas.setdefault(nome, (dura, quadro)) and nome, montagem=lambda nome, *_: nome)
    g["animar"] = lambda nome, quadros, *_: g["gravar"]("A_" + nome, quadros[-1][0], por_quadros(quadros))
    exec(trecho(arquivo, de, ate), g)
    return feitas


def so_na_direita(pose):
    """A mão esquerda fica com o que a pose manda; a direita segura o bastão de pé, ao lado."""
    return com_bastao(fechar_as_maos(pose), (-36.0, 14.0, 104.0), (-0.06, -0.22, 0.97), None)


def de_outro(nome, dura, quadro, com, entrada, saida, segurar):
    return montagem("AM_Shen_" + nome, gravar("A_Shen_" + nome, dura, lambda t: com(quadro(t))), entrada, saida, segurar)


# Defesa: o bastão atravessado na altura do rosto, aberto nas duas mãos. O tranco recua o corpo e volta.
DEFESA = (corpo(-6, 4, (0, -4, 84), (19, 26, 15), (-20, -28, 45)), (-30.0, 38.0, 122.0), (0.88, 0.10, 0.46), 60.0)
TRANCO = (corpo(-10, -8, (0, -12, 82), (19, 26, 15), (-20, -28, 45)), (-30.0, 24.0, 124.0), (0.90, 0.04, 0.42), 60.0)
defesa = golpe("Defesa", [(0.0, *DEFESA, "reto"), (0.4, *DEFESA, "reto")], 0.10, True, entrada=0.05)
bloqueio = golpe("Bloqueio", [(0.0, *DEFESA, "reto"), (0.04, *TRANCO, "chega"), (0.25, *DEFESA, "suave")], 0.08, entrada=0.02)

# A finalização de reserva: afasta com o pé do bastão, gira por cima da cabeça e racha em 1,0 s (a hora da morte na tabela).
finalizar = golpe("Finalizar", [
    (0.00, corpo(-20, 8, **FIRME), (-28, 18, 100), (0.30, 0.10, 0.95), 46, "reto"),
    (0.16, corpo(20, 14, **AVANCO), (-20, 34, 118), (0.10, -0.86, 0.50), 40, "sai"),
    (0.40, corpo(-20, -6, **FIRME), (-14, 18, 156), (-0.95, 0.05, 0.30), 36, "suave"),
    (0.58, corpo(-6, -10, **FIRME), (-10, 20, 166), (0.10, -0.95, 0.28), 34, "reto"),
    (0.74, corpo(10, -10, **FIRME), (-8, 18, 168), (0.90, 0.10, 0.42), 34, "reto"),
    (0.88, corpo(0, -16, (0, 8, 94), (17, 34, 8), (-18, -20, 45)), (-10, 12, 172), (-0.05, -0.42, 0.91), 36, "chega"),
    (1.00, corpo(8, 36, **AVANCO), (-8, 68, 66), (0.0, 0.97, -0.24), 40, "sai"),
    (1.28, corpo(8, 38, **AVANCO), (-8, 68, 62), (0.0, 0.97, -0.24), 40, "chega"),
    (1.60, *NA_GUARDA, "suave")], 0.15, entrada=0.08)

do_agarrao = poses_de("montar-pc06.py", "# ── 2. As poses", "# ── 3. Nos lutadores")
segurando = de_outro("Segurando", *do_agarrao["A_Pose_Segurando"], so_na_direita, 0.08, 0.12, True)
joelhada = de_outro("Joelhada", *do_agarrao["A_Long_Joelhada"], so_na_direita, 0.04, 0.08, False)
arremessar = de_outro("Arremessar", *do_agarrao["A_Long_Arremessar"], so_na_direita, 0.03, 0.12, False)
agarrado = de_outro("Agarrado", *do_agarrao["A_Pose_Agarrado"], no_porte, 0.08, 0.15, True)
finalizado = de_outro("Finalizado", *do_agarrao["A_Sombra_Finalizado"], no_porte, 0.10, 0.10, True)

das_quedas = poses_de("montar-pc03-poses.py", "# ── 1. As poses", "poses = {")
no_ar = de_outro("NoAr", *das_quedas["A_Pose_NoAr"], no_porte, 0.06, 0.10, True)
caido = de_outro("Caido", *das_quedas["A_Pose_Caido"], no_porte, 0.08, 0.10, True)
levantando = de_outro("Levantar", *das_quedas["A_Pose_Levantar"], no_porte, 0.05, 0.12, True)
tonto = de_outro("Tonto", *das_quedas["A_Pose_Tonto"], no_porte, 0.20, 0.15, True)

# ── 5. Apanhar, e os gestos do menu ───────────────────────────────────────────────────────────────────────
# O tranco já está no primeiro quadro: o golpe do outro acabou de acertar.
atingido = golpe("Atingido", [
    (0.00, corpo(-8, -8, (0, -8, 85), (17, 26, 12), (-20, -30, 45)), (-24, 20, 100), (0.52, 0.34, 0.78), 52, "reto"),
    (0.07, corpo(-18, -20, (0, -18, 80), (17, 26, 12), (-20, -38, 45)), (-27, 8, 102), (0.60, 0.10, 0.79), 52, "chega"),
    (0.42, *NA_GUARDA, "suave")], 0.12, entrada=0.02)


ESPERA, NO_ALTO = 96.5, 65.0      # a altura da bacia de quem está em pé; quanto acima do pé do bastão a mão sobe no menu


def de_pe(curvado=0.0, cabeca=0.0, alto=ESPERA, torcido=0.0):
    """Em pé no pedestal, pés debaixo dos ombros; `curvado` é a reverência, `cabeca` baixa o rosto."""
    p = tombar(tronco(em_pe, torcido, curvado), 0.0, alto)
    p["pelvis"] = ((0.0, -0.22 * curvado, p["pelvis"][0][2]), p["pelvis"][1])
    p = pisar(pisar(p, "l", 13, 2, 14), "r", -13, 2, 14)
    return torcer(p, "neck_01", (0, 0, 1), cabeca)


def folego(t):
    return math.sin(2 * math.pi * t)


def abrir_a_esquerda(pose):
    pose.update({o: em_pe[o] for o in em_pe if o.endswith("_l") and o.split("_")[0] in ("thumb", "index", "middle", "ring", "pinky")})
    return pose


def punhos_na_cintura(t):
    """O Long espera pronto: os dois punhos recolhidos na cintura, o peito aberto."""
    p = fechar_as_maos(de_pe(-3.0 - 1.2 * folego(t), 2.0, ESPERA + 0.25 * folego(t)))
    for lado, s in (("l", 1), ("r", -1)):
        p = mao_em(p, lado, (21.0 * s, 13.0, 107.0 + 0.5 * folego(t)), (-0.12 * s, 0.96, 0.10), (-0.25 * s, 0.05, 0.97), (0.45 * s, -0.85, -0.20))
    return p


def punho_e_palma(curvado, quanto=1.0):
    """A saudação: o punho direito dentro da palma esquerda, na frente do peito, com os braços em círculo."""
    p = fechar_as_maos(de_pe(curvado, 4.0 + 0.6 * curvado))
    x, y, z = no_peito(p, (0.0, 34.0, -4.0), (0, 1, 0))[0]
    p = mao_em(p, "r", (x - 3.0, y, z), (0.80, 0.50, 0.18), (0.10, -0.20, -0.97), (-0.80, 0.0, -0.55))
    return mao_em(abrir_a_esquerda(p), "l", (x + 6.0, y + 3.0, z), (-0.42, 0.42, 0.80), (-0.80, -0.55, -0.10), (0.80, 0.0, -0.55))


def bastao_ao_lado(t, alto=0.0, curvado=0.0, cabeca=2.0):
    """O Shen espera calmo: o bastão de pé na pedra, ao lado, com a mão mais no alto dele do que na luta (NO_ALTO), e a
    esquerda aberta diante do peito. `alto` é quanto o pé do bastão sai do chão."""
    p = abrir_a_esquerda(fechar_as_maos(de_pe(1.0 + 0.9 * folego(t) + curvado, cabeca, ESPERA + 0.25 * folego(t))))
    p = pegar(p, "r", (-39.0, 20.0, PE + NO_ALTO + 0.5 + alto), (0.0, 0.0, 1.0), (-0.70, -0.45, -0.55))
    x, y, z = no_peito(p, (0.0, 21.0, -6.0), (0, 1, 0))[0]
    return mao_em(p, "l", (x + 2.0, y, z), (-0.10, 0.12, 0.98), (-0.95, -0.25, -0.05), (0.62, -0.10, -0.75))


def saudar_com_o_bastao(chaves):
    """[(segundo, alto, curvado, cabeça), ...] vira a função de 0 a 1 que o `gravar` pede."""
    def quadro(t):
        agora = t * chaves[-1][0]
        i = next((k for k in range(1, len(chaves)) if agora <= chaves[k][0] + 1e-6), len(chaves) - 1)
        a, b = chaves[i - 1], chaves[i]
        u = suave((agora - a[0]) / (b[0] - a[0]))
        return bastao_ao_lado(0.0, *(x + (y - x) * u for x, y in zip(a[1:], b[1:])))
    return quadro


ESPERAS = {
    "long": montagem("AM_Long_Espera", gravar("A_Long_Espera", 3.2, punhos_na_cintura), 0.25, 0.25, False),
    "shen": montagem("AM_Shen_Espera", gravar("A_Shen_Espera", 3.6, bastao_ao_lado), 0.25, 0.25, False)}
# O bastão bate na pedra aos 0,24 s; os dois curvam o corpo e voltam, e ficam assim até a luta começar.
SAUDACOES = {
    "long": montagem("AM_Long_Saudacao", gravar("A_Long_Saudacao", 1.3, por_quadros([
        (0.0, punhos_na_cintura(0)), (0.22, punho_e_palma(0)), (0.32, punho_e_palma(0)), (0.62, punho_e_palma(20)),
        (0.92, punho_e_palma(20)), (1.3, punho_e_palma(2))])), 0.10, 0.25, True),
    "shen": montagem("AM_Shen_Saudacao", gravar("A_Shen_Saudacao", 1.3, saudar_com_o_bastao([
        (0.0, 0, 0, 2), (0.14, 16, -3, 0), (0.24, 0, 3, 3), (0.32, 0, 3, 3), (0.62, 0, 20, 14), (0.92, 0, 20, 14), (1.3, 0, 2, 4)])), 0.10, 0.25, True)}

# ── 6. Andar, correr e pular com o bastão ─────────────────────────────────────────────────────────────────
# Os passos são os do Manny do modelo, com o bastão no porte. As marcas dos pés vão junto: é por elas que o andar casa com o correr.
QPS = 30
PASSOS = {}


def com_o_bastao(origem):
    """A animação `origem` do Manny, gravada de novo com o bastão nas mãos."""
    caminho = origem.get_path_name().split(".")[0]
    if caminho not in PASSOS:
        seq = gravar("A_Shen_" + origem.get_name().replace("MF_Unarmed_", "").replace("MM_", ""), origem.get_play_length(),
                     lambda t: no_porte({**em_pe, **pose_de(caminho[len(MANNY):], t)}))
        por_campos(seq, loop=origem.get_editor_property("loop"))
        leitura.remove_all_animation_sync_markers(seq)
        marcas = leitura.get_animation_sync_markers(origem)
        if marcas and "Pes" not in [str(f) for f in leitura.get_animation_notify_track_names(seq)]:
            leitura.add_animation_notify_track(seq, "Pes")
        for marca in marcas:
            quando = marca.get_editor_property("time") * seq.get_play_length() / origem.get_play_length()
            leitura.add_animation_sync_marker(seq, marca.get_editor_property("marker_name"), min(quando, seq.get_play_length() - 0.001), "Pes")
        biblioteca.save_loaded_asset(seq)
        PASSOS[caminho] = seq
    return PASSOS[caminho]


andar_do_manny = carregar(MANNY + "/Unarmed/BS_Idle_Walk_Run")
if not biblioteca.does_asset_exist(ANIMS + "/BS_Shen") and not biblioteca.duplicate_asset(MANNY + "/Unarmed/BS_Idle_Walk_Run", ANIMS + "/BS_Shen"):
    raise RuntimeError("não copiei o BS_Idle_Walk_Run")
andar = carregar(ANIMS + "/BS_Shen")
amostras = [amostra.copy() for amostra in andar_do_manny.get_editor_property("sample_data")]
for amostra in amostras:
    amostra.set_editor_property("animation", com_o_bastao(amostra.get_editor_property("animation")))
andar.set_editor_property("sample_data", amostras)
biblioteca.save_loaded_asset(andar)

# O mesmo cérebro de animação do Manny, trocando só o que cada nó toca.
abp_do_manny = carregar(MANNY + "/Unarmed/ABP_Unarmed")
abp_shen = criar("ABP_Shen", ANIMS, unreal.AnimBlueprint, por_campos(
    unreal.AnimBlueprintFactory(), parent_class=abp_do_manny.generated_class(),
    target_skeleton=carregar(MANNY + "/Unarmed/MM_Idle").get_editor_property("skeleton")))
unreal.BlueprintEditorLibrary.compile_blueprint(abp_shen)
leitura.add_node_asset_override(abp_shen, andar_do_manny, andar)
for nome in ("MM_Idle", "Jump/MM_Jump", "Jump/MM_Fall_Loop", "Jump/MM_Land"):
    do_manny = carregar(MANNY + "/Unarmed/" + nome)
    leitura.add_node_asset_override(abp_shen, do_manny, com_o_bastao(do_manny))
guardar(abp_shen)
QPS = 60

# ── 7. O vento e a poeira do bastão ───────────────────────────────────────────────────────────────────────
# O elemento do Shen é a montanha: vento cor de terra clara, poeira e lascas de pedra. O fogo é do Long.
ADITIVO = dict(blend_mode=unreal.BlendMode.BLEND_ADDITIVE, shading_model=unreal.MaterialShadingModel.MSM_UNLIT)
RAJADA = "SpawnBurst_Instantaneous"
GRAO = RUIDO.split("float r =")[0]
# O rastro do bastão: V vai da ponta (0) para a mão (1). Fios de vento que rareiam para dentro e um gume claro na ponta.
RASTRO = GRAO + """
float ponta = 1 - UV.y;
float fios = s.f(float2(UV.x * 1.6 - Tempo * 2, ponta * 11));
float folha = smoothstep(0.02, 0.85, ponta) * smoothstep(0.32, 0.72, fios);
float gume = smoothstep(0.86, 0.95, ponta) * (1 - smoothstep(0.975, 1, ponta));
return float3(1, 0.74, 0.42) * (folha * 0.30 + gume * 0.70) * pow(saturate(1 - Idade), 1.7) * Forca;
"""
FIO = "float m = 1 - abs(UV.y * 2 - 1); return float3(1, 0.80, 0.52) * m * m * 0.8 * pow(saturate(1 - Idade), 1.5) * Forca;"
VENTO = GRAO + """
float meio = 1 - abs(UV.y * 2 - 1);
float fios = s.f(float2(UV.x * 2.4, UV.y * 7 + Tempo * 3));
return float3(1, 0.72, 0.42) * smoothstep(0, 0.5, meio) * smoothstep(0.30, 0.75, fios) * 0.42 * pow(saturate(1 - Idade), 1.3) * Forca;
"""
# Nasce densa e se desfaz, como a fumaça do Mestre, só que é pó: mais rala e da cor do chão.
POEIRA = RUIDO + "return smoothstep(0.10 + Idade * 0.45, 0.72 + Idade * 0.45, m * 1.25 + (n - 0.5) * 0.95) * pow(1 - Idade, 0.9) * 0.55 * Forca;"
LASCA = "float2 p = UV * 2 - 1; float a = atan2(p.y, p.x) + Sorte * 6.28; return length(p) < 0.58 + 0.24 * sin(a * 3) * cos(a * 2 + Sorte * 9) ? 1 : 0;"


def de_fita(codigo):
    def montar(m):
        me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_RIBBONS)
        me.connect_material_property(conta(m, codigo, TRES, da_particula(m), 0), "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    return montar


def de_poeira(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
    cor_ = no(m, unreal.MaterialExpressionConstant3Vector, -300, -300, constant=unreal.LinearColor(0.23, 0.17, 0.11, 1))
    me.connect_material_property(cor_, "", unreal.MaterialProperty.MP_BASE_COLOR)
    me.connect_material_property(perto_some(m, conta(m, POEIRA, UM, da_particula(m), 0), 35.0, 0), "", unreal.MaterialProperty.MP_OPACITY)


def de_lasca(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_NIAGARA_SPRITES)
    cor_ = no(m, unreal.MaterialExpressionConstant3Vector, -300, -300, constant=unreal.LinearColor(0.10, 0.085, 0.07, 1))
    aspero = no(m, unreal.MaterialExpressionConstant, -300, -180, r=0.9)
    me.connect_material_property(cor_, "", unreal.MaterialProperty.MP_BASE_COLOR)
    me.connect_material_property(aspero, "", unreal.MaterialProperty.MP_ROUGHNESS)
    me.connect_material_property(conta(m, LASCA, UM, da_particula(m), 0), "", unreal.MaterialProperty.MP_OPACITY_MASK)


m_rastro = material("M_Bastao_Rastro", de_fita(RASTRO), two_sided=True, **ADITIVO)
m_fio_ = material("M_Bastao_Fio", de_fita(FIO), two_sided=True, **ADITIVO)
m_vento = material("M_Bastao_Vento", de_fita(VENTO), two_sided=True, **ADITIVO)
m_poeira = material("M_Bastao_Poeira", de_poeira, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT,
                    translucency_lighting_mode=unreal.TranslucencyLightingMode.TLM_VOLUMETRIC_NON_DIRECTIONAL)
m_lasca = material("M_Bastao_Lasca", de_lasca, blend_mode=unreal.BlendMode.BLEND_MASKED)


class Fita(Emissor):
    """Um emissor que puxa uma fita em vez de soltar pontos. `lado` é o eixo em que ela é larga; sem ele, ela olha para a câmera.
    A vida é a mesma para todos os pontos: a fita se ordena pela idade."""
    def __init__(self, s, nome, mat, largura, vida, lado=None, onde=None, quantos=70.0, no_dono=False, forca=1.0):
        super().__init__(s, nome, "Fountain", mat, no_dono)
        pedir("RemoveRenderer", rendererToRemove=ref(s, nome, desenho=0))
        pedir("AddRenderer", newRendererLocation=ref(s, nome), rendererClass={"refPath": "/Script/Niagara.NiagaraRibbonRendererProperties"})
        desenho = {"Material": {"refPath": mat.get_path_name()}, "bCastShadows": False}
        if lado:
            desenho["FacingMode"] = "CustomSideVector"
        pedir("SetRendererData", renderer=ref(s, nome, desenho=0), rendererData={"propertyValues": json.dumps(desenho)})
        self.por("SpawnRate", SpawnRate=quantos).corpo((vida, vida), (1.0, 1.0), 0.0, (0.0, 0.0), forca=forca)
        self.por("InitializeParticle", Ribbon_Width_Mode=1, Ribbon_Width=largura)
        if lado:
            self.por("InitializeParticle", Ribbon_Facing_Mode=1, Ribbon_Facing_Vector=lado)
        if onde:
            self.por("InitializeParticle", UsePositionOffset=True, Position_Offset=onde)


# Presa na mão, a 105 cm dela e com o Z ao longo do bastão: a folha cobre os últimos 45 cm. Na estocada ela fica de perfil, e
# quem aparece é o fio da ponta, que olha sempre para a câmera.
s = sistema("NS_RastroDoBastao")
Fita(s, "Folha", m_rastro, 45.0, 0.14, "Engine.Owner.SystemZAxis")
Fita(s, "Fio", m_fio_, 9.0, 0.17, onde="Engine.Owner.SystemZAxis * 24.0")
ns_rastro = fechar(s)

# Em volta do corpo inteiro, com a volta do próprio golpe (três giros em 0,58 s): o vento anda junto com a ponta do bastão.
s = sistema("NS_TempestadeDoBastao")
VOLTA = "(1.9 + 18.85 * " + degrau(-0.06, 0.52, "Emitter.Age") + " + %s)"
for n, (fase, raio, alto, larga, forca) in enumerate((("0.0", 178.0, 108.0, 40.0, 1.0), ("2.1", 192.0, 58.0, 34.0, 0.8), ("4.2", 160.0, 24.0, 30.0, 0.7))):
    a = VOLTA % fase
    Fita(s, "Vento%d" % (n + 1), m_vento, larga, 0.13, (0.0, 0.0, 1.0), "float3(cos(%s) * %.1f, sin(%s) * %.1f, %.1f)" % (a, raio, a, raio, alto),
         240.0, no_dono=True, forca=forca)
NO_ARO = "float3(cos(%s) * 150.0, sin(%s) * 150.0, 12.0)" % (VOLTA % "0.4", VOLTA % "0.4")
Emissor(s, "Poeira", "Fountain", m_poeira).por("SpawnRate", SpawnRate=70.0).corpo(
    (0.45, 0.95), (60.0, 110.0), 30.0, (60.0, 260.0), peso=60.0, freio=2.6, cresce=(0.7, 2.0), forca=0.8).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=NO_ARO)
Emissor(s, "Lascas", "Fountain", m_lasca).por("SpawnRate", SpawnRate=60.0).corpo(
    (0.4, 0.8), (2.0, 5.5), 24.0, (140.0, 460.0), peso=-980.0, freio=0.4).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=NO_ARO)
ns_tempestade = fechar(s)

s = sistema("NS_PoeiraDoBastao")
Emissor(s, "Poeira", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=18).corpo(
    (0.4, 0.95), (40.0, 85.0), 14.0, (60.0, 340.0), peso=50.0, freio=3.2, cresce=(0.7, 2.2))
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=20).corpo(
    (0.35, 0.8), (1.8, 5.0), 8.0, (160.0, 520.0), peso=-980.0, freio=0.4)
ns_poeira = fechar(s)

# O bastão no osso da mão: o Z dele vai para onde a mão aponta a ponta.
GIRO = levar(((0, 0, 1), (1, 0, 0), (0, 1, 0)), (NA_MAO, ATRAVES, cruz(NA_MAO, ATRAVES)))


def avisos(montagem_, *quais):
    """Som e efeito na hora certa: (segundo, quanto dura ou None, o som ou o efeito, os campos). As faixas são refeitas a cada vez."""
    for faixa_ in list(leitura.get_animation_notify_track_names(montagem_)):
        leitura.remove_animation_notify_track(montagem_, faixa_)
    for n, (quando, dura, oque, campos) in enumerate(quais):
        faixa_ = "Efeitos%d" % (n + 1)
        leitura.add_animation_notify_track(montagem_, faixa_)
        if dura:
            aviso = leitura.add_animation_notify_state_event(montagem_, faixa_, quando, dura, unreal.AnimNotifyState_TimedNiagaraEffect)
            por_campos(aviso, template=oque, destroy_at_end=False, **{"socket_name": "root", **campos})     # sem osso, a engine não o solta, calada
        elif isinstance(oque, unreal.NiagaraSystem):
            aviso = leitura.add_animation_notify_event(montagem_, faixa_, quando, unreal.AnimNotify_PlayNiagaraEffect)
            por_campos(aviso, template=oque, attached=False, **campos)
        elif isinstance(oque, unreal.MaterialInterface):     # uma marca no chão (PDSAvisoDeMarca)
            aviso = leitura.add_animation_notify_event(montagem_, faixa_, quando, unreal.PDSAvisoDeMarca)
            por_campos(aviso, material=oque, **campos)
        elif isinstance(oque, list):         # várias versões do mesmo som, sorteadas (PDSAvisoDeSom)
            aviso = leitura.add_animation_notify_event(montagem_, faixa_, quando, unreal.PDSAvisoDeSom)
            por_campos(aviso, sons=oque, **campos)
        else:
            aviso = leitura.add_animation_notify_event(montagem_, faixa_, quando, unreal.AnimNotify_PlaySound)
            por_campos(aviso, sound=oque, **campos)
    biblioteca.save_loaded_asset(montagem_, only_if_is_dirty=False)      # só tirar avisos não a marca como mudada


def rastro(de, ate):
    return (de, ate - de, ns_rastro, dict(socket_name="hand_r", location_offset=unreal.Vector(*mais(NO_PUNHO, NA_MAO, 105.0)),
                                          rotation_offset=unreal.Quat(*GIRO).rotator()))


def soa(nome, *quando):
    return [(q, None, SOM[nome], {}) for q in quando]


def no_chao(quando):
    """Onde a ponta bate, na frente dos pés."""
    return [(quando, None, ns_poeira, dict(location_offset=unreal.Vector(-8, 188, 4)))] + soa("S_Bastao_Chao", quando)


for golpe_, de, ate in ((soco1, 0.05, 0.17), (soco2, 0.05, 0.17), (soco3, 0.06, 0.24), (chute_aereo, 0.05, 0.20), (investida, 0.05, 0.16)):
    avisos(golpe_, rastro(de, ate), *soa("S_Bastao_Vento", de))
avisos(chute, rastro(0.06, 0.40), *soa("S_Bastao_Vento", 0.06, 0.22))
avisos(especial, rastro(0.05, 0.66), (0.10, 0.52, ns_tempestade, {}), *soa("S_Tempestade", 0.04))
avisos(pisao, rastro(0.10, 0.20), *soa("S_Bastao_Vento", 0.08), *no_chao(0.18))
avisos(finalizar, rastro(0.06, 1.02), *soa("S_Bastao_Vento", 0.06, 0.38, 0.88), *no_chao(1.0))
avisos(SAUDACOES["shen"], *soa("S_Bastao_Chao", 0.24))

# ── 8. O Shen ─────────────────────────────────────────────────────────────────────────────────────────────
# A Túnica da Montanha: gasta de tanto subir a trilha (Data/Trajes.csv).
tunica = tinta("MI_PanoDoShen", (0.085, 0.060, 0.032), (0.30, 0.17, 0.05), 0.85)
bp_long = carregar(LUTADORES + "/BP_Long")
do_long = unreal.get_default_object(bp_long.generated_class())
bp_shen, padrao = blueprint("BP_Shen", LUTADORES, unreal.PDSLutador)
corpo_de_manny(padrao, tunica, 1.04)
# O andar do Long é o afinado no PC-03; o do Shen guarda a proporção da tabela (o correr já sai dela, no componente).
with open(RAIZ + "Data/Lutadores.csv", encoding="utf-8-sig") as f:
    NA_TABELA = {linha["Name"]: float(linha["Velocidade"]) for linha in csv.DictReader(f)}
padrao.get_editor_property("character_movement").set_editor_property("max_walk_speed", round(
    do_long.get_editor_property("character_movement").get_editor_property("max_walk_speed") * NA_TABELA["shen"] / NA_TABELA["long"]))
padrao.get_editor_property("mesh").set_editor_property("anim_class", abp_shen.generated_class())
por_campos(padrao, **{c: do_long.get_editor_property(c) for c in (
    "mapa_de_controles", "acao_mover", "acao_soco", "acao_chute", "acao_especial", "acao_defender", "acao_pular", "acao_agarrar")})
E = unreal.PDSEstado
por_campos(
    padrao.get_editor_property("combate"), lutador="shen", tremor_de_acerto=do_long.get_editor_property("combate").get_editor_property("tremor_de_acerto"),
    montagens={"soco1": soco1, "soco2": soco2, "soco3": soco3, "chute": chute, "chuteAereo": chute_aereo, "investida": investida,
               "especial": especial, "joelhada": joelhada, "pisao": pisao},
    poses={estado: por_campos(unreal.PDSPose(), montagem=m) for estado, m in (
        (E.AGARRANDO, segurando), (E.AGARRADO, agarrado), (E.ARREMESSADO, no_ar), (E.LANCADO, no_ar), (E.CAIDO, caido), (E.MORTO, caido),
        (E.LEVANTANDO, levantando), (E.TONTO, tonto), (E.DEFENDENDO, defesa))},
    montagem_atingido=atingido, montagem_bloqueio=bloqueio, montagem_arremessar=arremessar, montagem_finalizar=finalizar,
    montagem_finalizado=finalizado)
dar_som(padrao)
unreal.BlueprintEditorLibrary.compile_blueprint(bp_shen)
SK_SHEN = "/Game/PunhosDeShaolin/Personagens/Shen/SK_Shen"
if biblioteca.does_asset_exist(SK_SHEN):        # o Shen vestido (montar-trajes.py), que já traz a faixa na malha
    por_campos(padrao.get_editor_property("mesh"), skeletal_mesh_asset=carregar(SK_SHEN), override_materials=[])
else:                                           # enquanto ele não vem, o Manny de túnica lisa
    vestir(bp_shen, "Faixa", sm_faixa, "spine_01", "spine_01", [tinta("MI_FaixaDoShen", (0.16, 0.075, 0.022), aspereza=0.7)])
por_campos(vestir(bp_shen, "Bastao", sm_bastao, "hand_r", "hand_r", []), relative_location=unreal.Vector(*NO_PUNHO),
           relative_rotation=unreal.Quat(*GIRO).rotator())
guardar(bp_shen)

bp_modo = carregar(MAPAS + "/BP_ModoDeLuta")
unreal.get_default_object(bp_modo.generated_class()).set_editor_property(
    "monges", {"long": bp_long.generated_class(), "shen": bp_shen.generated_class()})
guardar(bp_modo)

# ── 9. As telas ───────────────────────────────────────────────────────────────────────────────────────────


def encher(lugar_):
    lugar_.set_anchors(unreal.Anchors(unreal.Vector2D(0, 0), unreal.Vector2D(1, 1)))
    lugar_.set_offsets(unreal.Margin(0, 0, 0, 0))


def escrito(tela, nome, dentro, tamanho, espaco, c, lado=unreal.TextJustify.LEFT, quebra=0.0):
    peca_, lugar_ = tela.nova(unreal.TextBlock, nome, dentro)
    letreiro(peca_, tamanho, espaco, c, 2 if tamanho < 40 else 4)
    por_campos(peca_, justification=lado, wrap_text_at=quebra)
    return lugar_


# Uma linha: a pincelada vermelha só aparece na que tem o foco. O botão não tem desenho próprio.
linha = Tela("WBP_LinhaDoMenu", unreal.PDSLinhaDoMenu)
medida, _ = linha.nova(unreal.SizeBox, "Medida")
medida.set_width_override(640)
medida.set_height_override(66)
pilha, _ = linha.nova(unreal.Overlay, "Pilha", medida)
marca, lugar = linha.nova(unreal.Image, "Marca", pilha)
por_campos(marca, brush=de_tinta("T_Pincelada", tamanho=(600, 62)), color_and_opacity=unreal.LinearColor(*VERMELHO, 0.95))
lugar.set_horizontal_alignment(INICIO)
lugar.set_vertical_alignment(NO_MEIO)
botao, lugar = linha.nova(unreal.Button, "Botao", pilha)
lugar.set_horizontal_alignment(ENCHE)
lugar.set_vertical_alignment(ALTO)
nada, folga = pincel((0, 0, 0), 0.0, True), unreal.Margin(34, 8, 34, 8)
por_campos(botao, widget_style=por_campos(unreal.ButtonStyle(), normal=nada, hovered=nada, pressed=nada, normal_padding=folga, pressed_padding=folga,
                                          clicked_slate_sound=por_campos(unreal.SlateSound(), resource_object=SOM["S_Menu_Escolher"])))
nome_e_valor, lugar = linha.nova(unreal.HorizontalBox, "NomeEValor", botao)
lugar.set_horizontal_alignment(ENCHE)
lugar.set_vertical_alignment(NO_MEIO)
lugar = escrito(linha, "Nome", nome_e_valor, 28, 70, MARFIM)
lugar.set_size(por_campos(unreal.SlateChildSize(), value=1.0, size_rule=unreal.SlateSizeRule.FILL))
lugar.set_vertical_alignment(NO_MEIO)
escrito(linha, "Valor", nome_e_valor, 24, 60, DOURADO).set_vertical_alignment(NO_MEIO)
por_campos(unreal.get_default_object(linha.bp.generated_class()), som_de_passar=SOM["S_Menu_Passar"])
guardar(linha.bp)

# O menu: as palavras à esquerda, sobre uma mancha de tinta, e os monges à direita (quem os põe lá é a câmera do APDSPalcoDoMenu).
menu = Tela("WBP_Menu", unreal.PDSTelaDoMenu)
raiz = raiz_de(menu)
lado, lugar = menu.nova(unreal.CanvasPanel, "Lado", raiz)
encher(lugar)
imagem(menu, "Mancha", lado, "T_Mancha", (0.004, 0.003, 0.005), 0.72, (-260, 60, (1330, 960)))
coluna, lugar = menu.nova(unreal.VerticalBox, "Coluna", lado)
no_canto(lugar, (0, 0.5), 150, 0, None, (0, 0.5))
escrito(menu, "Titulo", coluna, 72, 220, MARFIM, quebra=960.0)
escrito(menu, "Subtitulo", coluna, 23, 120, DOURADO).set_padding(unreal.Margin(4, 14, 0, 44))
_, lugar = menu.nova(unreal.VerticalBox, "Linhas", coluna)
lugar.set_padding(unreal.Margin(-30, 0, 0, 0))
# A escolha: o título no alto e, embaixo, um lugar por jogador.
escolha, lugar = menu.nova(unreal.CanvasPanel, "Escolha", raiz)
encher(lugar)
no_canto(escrito(menu, "TituloDaEscolha", escolha, 34, 260, MARFIM, unreal.TextJustify.CENTER), (0.5, 0), 0, 46)     # cabe entre as lanternas
# Tinta escura por baixo dos nomes: a pedra dos pedestais, iluminada, apagava as letras.
faixa_de_tinta, lugar = menu.nova(unreal.Image, "TintaDasVagas", escolha)
por_campos(faixa_de_tinta, brush=de_tinta("T_Mancha", tamanho=(2300, 420)), color_and_opacity=unreal.LinearColor(0.004, 0.003, 0.005, 0.94))
no_canto(lugar, (0.5, 1), 0, 190, (2300, 420))
for n in range(4):
    lugar = escrito(menu, "Vaga%d" % (n + 1), escolha, 24, 50, MARFIM, unreal.TextJustify.CENTER, 440.0)
    no_canto(lugar, (0.5, 1), (n - 1.5) * 455, -26)
por_campos(unreal.get_default_object(menu.bp.generated_class()), classe_da_linha=linha.bp.generated_class(), som_de_passar=SOM["S_Menu_Passar"],
           som_de_confirmar=SOM["S_Menu_Escolher"])
guardar(menu.bp)

# O fim de jogo ganha o segundo botão. A tela é a do montar-pc08.py: abre sem refazer.
fim = Tela.abrir("WBP_FimDeJogo")
pecas = fim.pecas()
if "Menu" not in pecas:
    botao, lugar = fim.nova(unreal.Button, "Menu", pecas["Coluna"])
    lugar.set_horizontal_alignment(MEIO)
    lugar.set_padding(unreal.Margin(0, 16, 0, 0))
    por_campos(botao, widget_style=pecas["Tentar"].get_editor_property("widget_style").copy())
    escrito(fim, "TextoDoMenu", botao, 30, 120, MARFIM, unreal.TextJustify.CENTER)
    guardar(fim.bp)

# ── 10. O jogo começa no menu ─────────────────────────────────────────────────────────────────────────────
bp_hud, padrao = blueprint("BP_HudDoMenu", INTERFACE, unreal.PDSHudDaLuta)
padrao.set_editor_property("telas", [menu.bp.generated_class()])
guardar(bp_hud)
bp_modo_do_menu, padrao = blueprint("BP_ModoDoMenu", MAPAS, unreal.GameModeBase)
por_campos(padrao, default_pawn_class=None, hud_class=bp_hud.generated_class())
guardar(bp_modo_do_menu)

sc_musica, sc_efeitos = (criar(n, SONS, unreal.SoundClass, unreal.SoundClassFactory()) for n in ("SC_Musica", "SC_Efeitos"))
sm_opcoes = criar("SM_Opcoes", SONS, unreal.SoundMix, unreal.SoundMixFactory())
for asset in (sc_musica, sc_efeitos, sm_opcoes):
    biblioteca.save_loaded_asset(asset)
for caminho in biblioteca.list_assets(SONS, False):
    som = unreal.load_asset(caminho)
    if isinstance(som, unreal.SoundWave):      # ainda não há música: tudo o que toca é efeito
        som.set_editor_property("sound_class_object", sc_efeitos)
        biblioteca.save_loaded_asset(som)
bp_instancia, padrao = blueprint("BP_InstanciaDoJogo", MAPAS, unreal.PDSInstanciaDoJogo)
por_campos(padrao, mix_das_opcoes=sm_opcoes, classe_da_musica=sc_musica, classe_dos_efeitos=sc_efeitos,
           lutador_das_teclas_padrao=bp_long.generated_class())
guardar(bp_instancia)

# O pátio aprovado do PC-02, à noite, com os dois monges em cima dos pedestais, de frente para a câmera (+Y).
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_PatioNoite")
atores.destroy_actors([a for a in atores.get_all_level_actors() if isinstance(a, unreal.PDSLutador)])
monges, luzes = {}, {}
for id_, bp, x, kelvin in (("long", bp_long, -125, 3300.0), ("shen", bp_shen, 125, 4000.0)):
    parado("Pedestal_" + id_, sm_pedestal, (x, -200, 0))
    alto = unreal.get_default_object(bp.generated_class()).get_editor_property("capsule_component").get_editor_property("capsule_half_height")
    monges[id_] = ator(bp.generated_class(), "Monge_" + id_, (x, -200, 41.6 + alto + 2.0), (0, 0, 90))
    de_onde, ate_onde = unreal.Vector(x * 1.9, 60, 330), unreal.Vector(x, -200, 150)
    luz = ator(unreal.SpotLight, "Luz_" + id_, (de_onde.x, de_onde.y, de_onde.z))
    luz.set_actor_rotation(unreal.MathLibrary.find_look_at_rotation(de_onde, ate_onde), False)
    c = luz.get_component_by_class(unreal.SpotLightComponent)
    c.set_mobility(unreal.ComponentMobility.MOVABLE)
    por_campos(c, intensity_units=unreal.LightUnits.LUMENS, intensity=115.0, use_temperature=True, temperature=kelvin, attenuation_radius=700.0,
               source_radius=14.0, inner_cone_angle=12.0, outer_cone_angle=27.0, cast_shadows=True, volumetric_scattering_intensity=0.6)
    luzes[id_] = luz
# No menu a mão do Shen sobe pelo bastão (NO_ALTO): ele desce na mão o mesmo tanto, para o pé continuar na pedra.
for peca in monges["shen"].get_components_by_class(unreal.PDSPecaPresa):
    if "Bastao" in peca.get_name():
        peca.set_relative_location(unreal.Vector(*mais(NO_PUNHO, NA_MAO, -NO_ALTO)), False, False)
palco = ator(unreal.PDSPalcoDoMenu, "Palco", (0, 560, 165), (0, 0, -90))
por_campos(palco, alvo=unreal.Vector(0, -200, 125), luzes=luzes, monges=monges, esperas=ESPERAS, saudacoes=SAUDACOES,
           auto_activate_for_player=unreal.AutoReceiveInput.PLAYER0)
# A mesma noite da fase 1: o vento e os grilos.
por_campos(ator(unreal.AmbientSound, "Som_Da_Noite", (0, 0, 300)).get_editor_property("audio_component"),
           sound=carregar(SONS + "/S_Noite"), volume_multiplier=0.4, allow_spatialization=False)
mundo.get_world_settings().set_editor_property("default_game_mode", bp_modo_do_menu.generated_class())
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_Menu"):
    raise RuntimeError("não consegui salvar o L_Menu")

unreal.log_warning("[PC-09] Menu, escolha e Shen montados: %d passos com o bastão." % len(PASSOS))

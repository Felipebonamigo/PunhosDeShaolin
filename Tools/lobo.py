# PUNHOS DE SHAOLIN — os ossos e os movimentos do Lobo-Raiz (PC-15), em contas puras: sem Blender e sem Unreal. Usam:
# Tools/blender/vestir-lobo.py (o corpo e as fotos) e Tools/montar-pc15.py (as animações do jogo).
# O lobo usa os NOMES de osso do Manny: a coluna deitada, os braços como patas da frente (a clavícula é a escápula) e o pé como o
# metatarso de trás. Assim ele herda o Blueprint de animação, o sangue e o desmembramento de quem anda em duas pernas.
# O lugar das juntas é o do corpo que o TRELLIS fez (PC-106), medido nas fotos dele de lado e de frente.
# Medidas em cm, nos eixos do Manny: X para a esquerda dele, Y para a frente, Z para cima. Giros são quaternions (x, y, z, w).
#
# Os movimentos vêm de dois lugares: os do Animal Variety Pack da Fab, já passados para estes ossos, quando estão em Art/LoboRaiz/Movimentos (a licença
# não deixa publicá-los); e as contas daqui, para o que o pacote não tem e para quem não tem a pasta. LOBO_SO_CONTAS=1 ignora a pasta.
import json
import math
import os

PAIS = {"root": None, "pelvis": "root", "spine_01": "pelvis", "spine_02": "spine_01", "spine_03": "spine_02", "spine_04": "spine_03", "spine_05": "spine_04",
        "neck_01": "spine_05", "neck_02": "neck_01", "head": "neck_02"}
JUNTAS = {"root": (0, 0, 0), "pelvis": (0.0, -10.8, 74.6), "spine_01": (0.0, -3.0, 74.0), "spine_02": (0.0, 10.0, 74.6), "spine_03": (0.0, 23.1, 75.2),
          "spine_04": (0.0, 35.0, 76.7), "spine_05": (0.0, 46.9, 78.8), "neck_01": (0.0, 62.3, 81.5), "neck_02": (0.0, 74.2, 85.1), "head": (0.0, 83.7, 87.9)}
PONTA = {"head": (0.0, 114.9, 78.2)}          # para onde vai o osso que não tem filho na linha
DEPOIS = {"pelvis": "spine_01", "spine_01": "spine_02", "spine_02": "spine_03", "spine_03": "spine_04", "spine_04": "spine_05", "spine_05": "neck_01",
          "neck_01": "neck_02", "neck_02": "head"}
for l_, s_ in (("l", 1), ("r", -1)):
    for n_, pai_, p_ in (("clavicle", "spine_05", (7.0, 54.0, 84.1)), ("upperarm", "clavicle", (12.5, 68.3, 61.5)), ("lowerarm", "upperarm", (13.3, 57.0, 44.9)),
                         ("hand", "lowerarm", (13.5, 61.7, 14.6)), ("thigh", "pelvis", (10.0, -13.7, 67.5)), ("calf", "thigh", (14.5, 1.1, 41.3)), ("foot", "calf", (15.5, -20.3, 23.5)), ("ball", "foot", (17.5, -10.2, 5.1))):
        PAIS[n_ + "_" + l_] = pai_ + ("" if pai_ in ("spine_05", "pelvis") else "_" + l_)
        JUNTAS[n_ + "_" + l_] = (p_[0] * s_, p_[1], p_[2])
    for a_, b_ in (("clavicle", "upperarm"), ("upperarm", "lowerarm"), ("lowerarm", "hand"), ("thigh", "calf"), ("calf", "foot"), ("foot", "ball")):
        DEPOIS[a_ + "_" + l_] = b_ + "_" + l_
    PONTA["hand_" + l_], PONTA["ball_" + l_] = (14.4 * s_, 77.2, 3.0), (18.2 * s_, -4.2, 2.0)

# O rabo. O Manny não tem osso para ele: vão três dos que só guiam as mãos nas animações dele, que ninguém usa no lobo.
RABO = ("ik_hand_gun", "ik_hand_l", "ik_hand_r")
for n_, pai_, p_ in zip(RABO, ("pelvis", *RABO), ((0.0, -20.0, 78.0), (0.0, -29.0, 60.0), (0.0, -37.0, 39.0))):
    PAIS[n_], JUNTAS[n_] = pai_, p_
DEPOIS["ik_hand_gun"], DEPOIS["ik_hand_l"], PONTA["ik_hand_r"] = "ik_hand_l", "ik_hand_r", (0.0, -41.0, 18.0)
# A boca e as orelhas dobram em volta destes pontos. São ossos que o Manny não tem: o montar-pc15.py os põe no esqueleto, presos à cabeça.
SOLTOS = {"mandibula": ((0.0, 90.0, 78.0), (0.0, 112.0, 72.0)), "orelha_l": ((8.0, 85.0, 96.0), (10.5, 83.0, 108.0)), "orelha_r": ((-8.0, 85.0, 96.0), (-10.5, 83.0, 108.0))}
for n_, (p_, ponta_) in SOLTOS.items():
    PAIS[n_], JUNTAS[n_], PONTA[n_] = "head", p_, ponta_
# De quem cada osso pende no esqueleto do jogo, onde os do rabo não descem da bacia (o ik_hand_root fica parado na origem).
PAI_NO_JOGO = {**PAIS, "ik_hand_gun": "root", "ik_hand_l": "ik_hand_gun", "ik_hand_r": "ik_hand_gun"}


# ── Contas ────────────────────────────────────────────────────────────────────────────────────────────────
def soma(a, b, k=1.0):
    return tuple(x + y * k for x, y in zip(a, b))


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def cruz(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def unidade(v):
    t = math.sqrt(dot(v, v)) or 1.0
    return tuple(x / t for x in v)


def vezes(a, b):
    """O giro b e, depois, o a."""
    v = soma(soma(tuple(x * b[3] for x in a[:3]), b[:3], a[3]), cruz(a[:3], b[:3]))
    return (*v, a[3] * b[3] - dot(a[:3], b[:3]))


def volta(q):
    return (-q[0], -q[1], -q[2], q[3])


def gira(q, v):
    t = tuple(2 * x for x in cruz(q[:3], v))
    return soma(soma(v, t, q[3]), cruz(q[:3], t))


def giro(eixo, graus):
    s = math.sin(math.radians(graus) / 2)
    return (*(x * s for x in unidade(eixo)), math.cos(math.radians(graus) / 2))


def leva(a, b):
    """O menor giro que põe a direção a em cima da b."""
    a, b = unidade(a), unidade(b)
    return giro(cruz(a, b), math.degrees(math.acos(max(-1.0, min(1.0, dot(a, b)))))) if dot(a, b) < 0.999999 else (0.0, 0.0, 0.0, 1.0)


NADA = (0.0, 0.0, 0.0, 1.0)


def para_onde(osso):
    return unidade(soma(JUNTAS[DEPOIS[osso]] if osso in DEPOIS else PONTA[osso], JUNTAS[osso], -1.0))


def descanso(do_homem):
    """O giro de cada osso em repouso: o do homem (o esqueleto de um corpo da Epic, {osso: {"pai", "p", "r"}}), virado o menos possível para apontar para
    onde o do lobo aponta. Assim o eixo comprido de cada osso segue sendo o mesmo do Manny."""
    seguinte = {**DEPOIS, **{"ball_" + l: None for l in "lr"}}
    r = {"root": tuple(do_homem["root"]["r"])}
    for osso in PAIS:
        if osso == "root":
            continue
        if osso in RABO or osso in SOLTOS:
            r[osso] = leva(FRENTE, para_onde(osso))
            continue
        filho = {"hand_l": "middle_01_l", "hand_r": "middle_01_r"}.get(osso, seguinte.get(osso))
        dele = soma(do_homem[filho]["p"], do_homem[osso]["p"], -1.0) if filho else (0, 0, 1) if osso == "head" else (0, 1, 0)
        r[osso] = vezes(leva(dele, para_onde(osso)), tuple(do_homem[osso]["r"]))
    return r


# ── A pose ──────────────────────────────────────────────────────────────────────────────────────────────
# Uma pose são poucos números, por nome; o que faltar é o de repouso:
#   sobe, avanca, lado       a bacia, em cm
#   bacia, coluna, pescoco, cabeca    a inclinação (graus; + ergue a frente) de cada trecho, contada do anterior; a coluna se divide pelos cinco ossos
#   vira, vira_pescoco, vira_cabeca   para a esquerda dele; tomba: rola o corpo inteiro (+ para a direita dele)
#   fe, fd, te, td           onde está cada pata (frente/trás, esquerda/direita): (Y, Z) contados do lugar de repouso, no mundo; ou (X, Y, Z)
#   boca, orelhas            graus que a mandíbula abre e que as orelhas deitam para trás
#   dobra_*                  graus a mais no punho (frente) ou no jarrete (trás): + dobra a pata para trás
PATAS = {"fe": ("clavicle_l", "upperarm_l", "lowerarm_l", "hand_l"), "fd": ("clavicle_r", "upperarm_r", "lowerarm_r", "hand_r"),
         "te": (None, "thigh_l", "calf_l", "foot_l"), "td": (None, "thigh_r", "calf_r", "foot_r")}
# O corpo em repouso já tem o pescoço baixo; as poses contam o pescoço de um lobo de cabeça erguida.
DO_PESCOCO, DA_CABECA = 14.0, -8.0
LADO, FRENTE, CIMA = (1.0, 0.0, 0.0), (0.0, 1.0, 0.0), (0.0, 0.0, 1.0)


def pe_de(osso):
    """A ponta de baixo da pata em repouso: onde ela pisa."""
    return JUNTAS[osso.replace("foot", "ball")] if osso.startswith("foot") else PONTA[osso]


def armar(pose):
    """(o lugar de cada junta, o giro a mais de cada osso), no espaço do corpo."""
    if "giros" in pose:
        return do_arquivo(pose)
    v = lambda n, padrao=0.0: pose.get(n, padrao)
    D, L = {"root": NADA}, {"root": JUNTAS["root"]}
    tomba = giro(FRENTE, v("tomba"))
    D["pelvis"] = vezes(tomba, vezes(giro(CIMA, v("vira")), giro(LADO, v("bacia"))))
    L["pelvis"] = soma(JUNTAS["pelvis"], (v("lado"), v("avanca"), v("sobe")))
    for osso in ("spine_01", "spine_02", "spine_03", "spine_04", "spine_05", "neck_01", "neck_02", "head"):
        pai = PAIS[osso]
        L[osso] = soma(L[pai], gira(D[pai], soma(JUNTAS[osso], JUNTAS[pai], -1.0)))
        if osso.startswith("spine"):
            mais = vezes(giro(CIMA, v("curva") / 5), giro(LADO, v("coluna") / 5))
        elif osso == "head":
            mais = vezes(giro(CIMA, v("vira_cabeca")), giro(LADO, v("cabeca") + DA_CABECA))
        else:
            mais = vezes(giro(CIMA, v("vira_pescoco") / 2), giro(LADO, (v("pescoco") + DO_PESCOCO) / 2))
        D[osso] = vezes(D[pai], mais)
    for nome, (escapula, de_cima, do_meio, pata) in PATAS.items():
        alvo = v(nome, (0, 0))
        solta = v("solta_" + nome, 0.0)             # 1: a pata vai com o corpo (no ar, caído); 0: fica onde pisou
        pai = PAIS[escapula or de_cima]
        anda = soma(pe_de(pata), alvo if len(alvo) == 3 else (0, *alvo))
        no_corpo_ = soma(L[pai], gira(D[pai], soma(anda, JUNTAS[pai], -1.0)))
        anda = tuple(a + (b - a) * solta for a, b in zip(anda, no_corpo_))
        # a pata: em pé como em repouso, mais a dobra pedida; solta, vira com o corpo
        perto = 1.0 if dot(D[pai], NADA) >= 0 else -1.0
        com_ele = unidade(tuple(a * (1 - solta) + b * solta * perto for a, b in zip(NADA, D[pai])))
        D[pata] = vezes(com_ele, giro(LADO, -v("dobra_" + nome)))
        fim = soma(anda, gira(D[pata], soma(pe_de(pata), JUNTAS[pata], -1.0)), -1.0)      # o punho ou o jarrete
        base = pai
        if escapula:            # a escápula corre um tanto atrás da pata
            L[escapula] = soma(L[pai], gira(D[pai], soma(JUNTAS[escapula], JUNTAS[pai], -1.0)))
            atras = max(-26.0, min(26.0, (gira(volta(D[pai]), soma(fim, L[escapula], -1.0))[1] - (JUNTAS[pata][1] - JUNTAS[escapula][1])) * 0.75))
            D[escapula] = vezes(D[pai], giro(LADO, atras))
            base = escapula
        L[de_cima] = soma(L[base], gira(D[base], soma(JUNTAS[de_cima], JUNTAS[base], -1.0)))
        a, b = math.dist(JUNTAS[de_cima], JUNTAS[do_meio]), math.dist(JUNTAS[do_meio], JUNTAS[pata])
        vai = soma(fim, L[de_cima], -1.0)
        longe = max(abs(a - b) + 0.5, min(a + b - 0.3, math.sqrt(dot(vai, vai))))
        vai = unidade(vai)
        # o joelho dobra para a frente; o cotovelo, para trás
        # (o quarto de volta da própria pata, no eixo de lado do corpo: contado pela frente do corpo, o cotovelo saltava quando a pata apontava reto para lá)
        dobra = unidade(cruz(gira(D[pai], LADO), vai))
        dobra = tuple(-x for x in dobra) if escapula else dobra
        c = (a * a + longe * longe - b * b) / (2 * a * longe)
        L[do_meio] = soma(soma(L[de_cima], vai, a * c), dobra, a * math.sqrt(max(0.0, 1 - c * c)))
        L[pata] = soma(L[de_cima], vai, longe)
        for osso, filho in ((de_cima, do_meio), (do_meio, pata)):
            antes = soma(JUNTAS[filho], JUNTAS[osso], -1.0)
            base_ = D[pai] if osso == de_cima else D[de_cima]
            D[osso] = vezes(leva(gira(base_, antes), soma(L[filho], L[osso], -1.0)), base_)
        if pata.startswith("foot"):         # os dedos de trás ficam rentes ao chão enquanto a pata pisa
            dedos = "ball" + pata[4:]
            L[dedos] = soma(L[pata], gira(D[pata], soma(JUNTAS[dedos], JUNTAS[pata], -1.0)))
            D[dedos] = vezes(D[pata], giro(LADO, v("dobra_" + nome) * 0.8 * (1 - solta)))
    for n, osso in enumerate(RABO):
        D[osso] = vezes(D[PAIS[osso]], vezes(giro(CIMA, v("rabo_vira") / 3), giro(LADO, -v("rabo") / 3)))
        L[osso] = soma(L[PAIS[osso]], gira(D[PAIS[osso]], soma(JUNTAS[osso], JUNTAS[PAIS[osso]], -1.0)))
    for osso in SOLTOS:
        D[osso] = vezes(D["head"], giro(LADO, -v("boca", 4.0) if osso == "mandibula" else v("orelhas", 5.0)))
        L[osso] = soma(L["head"], gira(D["head"], soma(JUNTAS[osso], JUNTAS["head"], -1.0)))
    return L, D


def do_arquivo(pose):
    """A pose que já veio com o giro de cada osso: só falta o lugar das juntas."""
    D = pose["giros"]
    L = {"root": JUNTAS["root"], "pelvis": pose["bacia"]}
    for osso, pai in PAIS.items():
        if osso not in L:
            L[osso] = soma(L[pai], gira(D[pai], soma(JUNTAS[osso], JUNTAS[pai], -1.0)))
    return L, D


def locais(pose, R):
    """O giro de cada osso contado do pai, para gravar; R é o `descanso`."""
    L, D = armar(pose)
    G = {o: vezes(D[o], R[o]) for o in D}
    return L["pelvis"], {o: vezes(volta(G[PAI_NO_JOGO[o]]), G[o]) if PAI_NO_JOGO[o] else G[o] for o in G}


# ── Os movimentos ─────────────────────────────────────────────────────────────────────────────────────────
def misturar(a, b, k):
    if k <= 0:
        return dict(a)
    saida = {}
    for n in {*a, *b}:
        x, y = a.get(n), b.get(n)
        x, y = (tuple(0.0 for _ in y) if isinstance(y, tuple) else 0.0) if x is None else x, (tuple(0.0 for _ in x) if isinstance(x, tuple) else 0.0) if y is None else y
        if isinstance(x, tuple):
            x, y = ((0.0,) * (3 - len(x)) + tuple(x), (0.0,) * (3 - len(y)) + tuple(y))
            saida[n] = tuple(p + (q - p) * k for p, q in zip(x, y))
        else:
            saida[n] = x + (y - x) * k
    return saida


RITMO = {"reto": lambda k: k, "suave": lambda k: k * k * (3 - 2 * k), "sai": lambda k: k * k, "chega": lambda k: 1 - (1 - k) ** 2}


def nas_chaves(chaves, t):
    """chaves: [(segundo, ritmo de chegada, pose)]."""
    for (a, _, de), (b, ritmo, ate) in zip(chaves, chaves[1:]):
        if t <= b:
            return misturar(de, ate, RITMO[ritmo](max(0.0, min(1.0, (t - a) / (b - a)))))
    return dict(chaves[-1][2])


def onda(f, fase=0.0):
    return math.sin(2 * math.pi * (f + fase))


def parado(f):
    """Baixo, de cabeça à frente do corpo, farejando: 3 s."""
    r = onda(f)
    return dict(sobe=-5 + 0.5 * r, bacia=-3 + 0.4 * r, coluna=-2 + 1.0 * r, pescoco=-26 + 1.5 * r, cabeca=12 - 1.2 * onda(f, 0.1), vira_cabeca=4 * onda(f, 0.3), vira_pescoco=5 * onda(f, 0.22),
                fe=(3, 0), fd=(-6, 0), te=(-4, 0), td=(5, 0), boca=5 + 2 * r, orelhas=8 + 5 * onda(f, 0.4))


# A velocidade do chão debaixo de cada passo, em cm/s do jogo. O cérebro de animação do Manny toca o "Andar" a 300 e o "Correr" a 600; o lobo rodeia o
# monge a 350 e corre a 700 (Data/Lutadores.csv). A duração do ciclo sai daqui: a pata que pisa anda para trás tão depressa quanto o corpo avança.
ESCALA_NO_JOGO = 0.9
DO_TROTE, DO_GALOPE = dict(corre=320.0, no_chao=0.45, abre=29.0), dict(corre=650.0, no_chao=0.25, abre=37.0)


def dura_o_ciclo(p):
    return 2 * p["abre"] / (p["no_chao"] * p["corre"] / ESCALA_NO_JOGO)


def passo(f, comeca, no_chao, abre, ergue, dobra):
    """A pata num ciclo: pisa em `comeca`, fica no chão por `no_chao` indo para trás e volta pelo ar. Devolve ((Y, Z), a dobra do punho)."""
    f = (f - comeca) % 1.0
    larga = 0.26 * dobra        # o calcanhar já sobe quando a pata larga o chão
    if f < no_chao:
        k = f / no_chao
        return (abre * (1 - 2 * k), 0.0), larga * max(0.0, (k - 0.6) / 0.4) ** 2
    k = (f - no_chao) / (1 - no_chao)
    # Sai e chega andando para trás, como a pata de verdade: ela passa do ponto, para a frente e para trás, em vez de parar nele.
    beira = -0.45 * 2 * abre * (1 - no_chao) / no_chao
    k2, k3 = k * k, k * k * k
    y = (2 * k3 - 3 * k2 + 1) * -abre + (k3 - 2 * k2 + k) * beira + (3 * k2 - 2 * k3) * abre + (k3 - k2) * beira
    z = ergue * math.sin(math.pi * k ** 0.85) ** 1.2
    # dobra depressa ao largar, desdobra antes de pisar
    return (y, z), larga * (1 - k) ** 2 + dobra * math.sin(math.pi * min(1.0, k * 1.2)) ** 1.5


def ciclo(f, quando, no_chao, abre, ergue, dobra, centro=(0.0, 0.0)):
    pose = {}
    for nome, comeca in quando.items():
        frente = nome[0] == "f"
        (y, z), d = passo(f, comeca, no_chao, abre, ergue if frente else ergue * 0.8, dobra)
        pose[nome], pose["dobra_" + nome] = (y + centro[0 if frente else 1], z), d if frente else d * 0.6
    return pose


def andar(f):
    """O trote de quem ronda: as patas em diagonal, o lombo reto e a cabeça baixa, parada no ar, de olho na presa."""
    pose = ciclo(f, dict(te=0.0, fd=0.02, td=0.5, fe=0.52), DO_TROTE["no_chao"], DO_TROTE["abre"], 11, 80, (2.0, 0.0))
    pula = onda(2 * f, -0.17)            # sobe no ar, entre uma diagonal e a outra
    return dict(pose, sobe=-6 + 1.8 * pula, lado=0.8 * onda(f, 0.05), bacia=-2 + 0.8 * onda(2 * f, 0.1), coluna=-2, tomba=1.6 * onda(f, 0.05), curva=4 * onda(f, 0.2),
                vira=-1.5 * onda(f, 0.2), pescoco=-25 - 1.2 * pula, cabeca=11 + 0.8 * pula, vira_pescoco=-2.5 * onda(f, 0.2), boca=8 + 2 * pula, orelhas=7 - 4 * pula)


def correr(f):
    """O galope: as de trás empurram, o corpo se estica no ar; as da frente recebem uma depois da outra e ele se encolhe, com as de trás já debaixo da barriga."""
    pose = ciclo(f, dict(te=0.0, td=0.10, fe=0.43, fd=0.54), DO_GALOPE["no_chao"], DO_GALOPE["abre"], 19, 95, (2.0, 7.0))
    estica = onda(f, 0.25 - 0.38)        # 1 esticado no ar, -1 encolhido
    empina = onda(f, 0.25 - 0.22)        # a frente alta enquanto as de trás empurram
    coluna = 10 * estica - 5
    bacia = -0.55 * coluna + 5 * empina - 3
    pescoco = -21 - 0.75 * coluna - 11 * empina
    # a cabeça fica quase parada enquanto o corpo trabalha embaixo dela
    return dict(pose, sobe=-6 - 3.5 * onda(2 * f, 0.25 - 0.34), avanca=-3 * estica, bacia=bacia, coluna=coluna, pescoco=pescoco, cabeca=-16 + 2.5 * empina - (bacia + coluna + pescoco),
                tomba=2 * onda(f, 0.1), curva=3 * onda(f, 0.15), boca=13 + 3 * estica, orelhas=21 + 5 * empina)


NO_AR = dict(boca=10, orelhas=18, fe=(26, 14), fd=(20, 20), te=(-26, 12), td=(-20, 16), dobra_fe=25, dobra_fd=45, dobra_te=75, dobra_td=60, solta_fe=1, solta_fd=1, solta_te=1, solta_td=1)
PRONTO = parado(0.0)
COLHIDO = dict(boca=6, orelhas=16, fe=(-12, 22), fd=(-8, 26), te=(12, 16), td=(8, 20), dobra_fe=95, dobra_fd=100, dobra_te=25, dobra_td=25, solta_fe=1, solta_fd=1, solta_te=1, solta_td=1)
DEITADO = dict(COLHIDO, tomba=88, sobe=-57, lado=-8, bacia=0, coluna=-10, pescoco=-8, cabeca=4, fe=(6, 16), fd=(-10, 10), te=(-10, 6), td=(4, 14))

# (nome, segundos, chaves ou função, segurar no fim)
CENAS = {
    # Data/Golpes.csv: a mordida acerta de 0,12 a 0,22 s de 0,40
    "Mordida": (0.40, [(0.0, "reto", PRONTO), (0.07, "chega", dict(PRONTO, avanca=-9, sobe=-10, bacia=2, pescoco=-8, cabeca=24, boca=36, orelhas=22)),
                       (0.14, "sai", dict(PRONTO, avanca=20, sobe=-8, bacia=-4, coluna=6, pescoco=-24, cabeca=-6, vira_cabeca=10, fe=(18, 0), fd=(12, 0))),
                       (0.22, "chega", dict(PRONTO, avanca=18, sobe=-9, bacia=-4, coluna=4, pescoco=-34, cabeca=-14, vira_cabeca=-22, vira_pescoco=-14, fe=(18, 0), fd=(12, 0))),
                       (0.40, "suave", PRONTO)], False),
    # o salto acerta de 0,18 a 0,46 s de 0,75, com o corpo no ar a 1300 cm/s
    "Salto": (0.75, [(0.0, "reto", PRONTO), (0.12, "chega", dict(PRONTO, avanca=-14, sobe=-20, bacia=7, coluna=-12, pescoco=-10, cabeca=14, orelhas=22)),
                     (0.21, "sai", dict(NO_AR, sobe=16, avanca=10, bacia=20, coluna=10, pescoco=-26, cabeca=0)),
                     (0.36, "suave", dict(NO_AR, sobe=30, avanca=14, bacia=-2, coluna=8, pescoco=-30, cabeca=-10, boca=38, orelhas=24)),
                     (0.50, "sai", dict(COLHIDO, sobe=6, avanca=8, bacia=-16, coluna=-8, pescoco=-10, cabeca=8, fe=(14, 4), fd=(8, 6), dobra_fe=10, dobra_fd=15)),
                     (0.58, "chega", dict(PRONTO, avanca=6, sobe=-18, bacia=-8, coluna=-12, pescoco=-14, cabeca=14, fe=(14, 0), fd=(6, 0), te=(14, 0), td=(20, 0))),
                     (0.75, "suave", PRONTO)], False),
    "Atingido": (0.35, [(0.0, "reto", PRONTO), (0.06, "chega", dict(PRONTO, avanca=-10, sobe=-9, bacia=5, coluna=-8, pescoco=8, cabeca=26, vira_cabeca=-28, vira_pescoco=-22, tomba=7)),
                        (0.35, "suave", PRONTO)], False),
    "Lancado": (0.60, [(0.0, "reto", dict(PRONTO, pescoco=6, cabeca=20)), (0.10, "chega", dict(COLHIDO, sobe=0, bacia=24, coluna=-14, pescoco=14, cabeca=16, tomba=18, boca=34, orelhas=24)),
                       (0.60, "suave", dict(COLHIDO, sobe=-10, bacia=10, coluna=-18, pescoco=2, cabeca=10, tomba=72, lado=-4, boca=14, orelhas=16))], True),
    # preso pelo pescoço: em pé nas patas de trás, com as da frente no ar
    "Agarrado": (0.50, [(0.0, "reto", dict(PRONTO, bacia=20, sobe=0)), (0.12, "chega", dict(bacia=52, sobe=-6, avanca=-6, coluna=10, pescoco=-36, cabeca=-22, fe=(10, 12), fd=(16, 6), te=(2, 0),
                                                td=(12, 0), dobra_fe=60, dobra_fd=80, solta_fe=1, solta_fd=1, boca=32, orelhas=26)),
                        (0.50, "suave", dict(bacia=54, sobe=-7, avanca=-6, coluna=7, pescoco=-34, cabeca=-26, fe=(2, 10), fd=(20, 10), te=(2, 0), td=(12, 0), dobra_fe=85, dobra_fd=55, solta_fe=1,
                                             solta_fd=1, boca=20, orelhas=22))], True),
    "Caido": (0.40, [(0.0, "reto", dict(DEITADO, sobe=-50, tomba=76)), (0.12, "sai", dict(DEITADO, pescoco=-22)), (0.40, "suave", DEITADO)], True),
    "Levantar": (0.60, [(0.0, "reto", DEITADO), (0.24, "suave", dict(PRONTO, sobe=-41, tomba=30, bacia=-6, pescoco=-4, cabeca=6, te=(16, 0), td=(22, 0), fe=(6, 0), fd=(2, 0))),
                        (0.44, "suave", dict(PRONTO, sobe=-16, bacia=-6, pescoco=-10, cabeca=8, curva=10)), (0.60, "suave", PRONTO)], False),
    "Morto": (0.90, [(0.0, "reto", PRONTO), (0.18, "chega", dict(PRONTO, sobe=-20, bacia=-7, coluna=-8, pescoco=-26, cabeca=-6, tomba=16, vira_cabeca=20)),
                     (0.52, "sai", dict(DEITADO, sobe=-55, tomba=80)), (0.62, "chega", dict(DEITADO, sobe=-56, pescoco=-24, cabeca=-8)), (0.90, "suave", dict(DEITADO, pescoco=-18, cabeca=-4))], True),
}


def tonto(f):
    """Cambaleia de cabeça baixa: 1,6 s."""
    return dict(sobe=-13 + 1.5 * onda(2 * f), bacia=-3, coluna=-8, pescoco=-46 + 4 * onda(f, 0.2), cabeca=4, vira_cabeca=14 * onda(f, 0.1), vira_pescoco=16 * onda(f), lado=3.5 * onda(f, 0.05),
                tomba=5 * onda(f, 0.08), curva=8 * onda(f, 0.5), boca=12 + 4 * onda(2 * f), orelhas=16 + 5 * onda(f, 0.3), fe=(9, 0), fd=(-4, 0), te=(-6, 0), td=(6, 0))


def cair(f):
    return dict(NO_AR, sobe=8, bacia=-6 + 2 * onda(f), coluna=4, pescoco=-20, cabeca=2, boca=12, orelhas=20 + 4 * onda(f), fe=(20, 6 + 2 * onda(f)), fd=(14, 10))


LACOS = {"Parado": (3.0, parado), "Andar": (dura_o_ciclo(DO_TROTE), andar), "Correr": (dura_o_ciclo(DO_GALOPE), correr), "Tonto": (1.6, tonto), "NoAr": (0.60, cair)}


# ── Os movimentos da Fab ─────────────────────────────────────────────────────────────────────────────────
PASTA_DA_FAB = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "Art", "LoboRaiz", "Movimentos")
DA_FAB = ("Parado", "Andar", "Correr", "Mordida", "Salto", "Atingido", "Caido", "Levantar", "Morto")
DOS_SOLTOS = os.path.join(os.path.dirname(PASTA_DA_FAB), "Soltas.json")          # a boca e as orelhas nesses movimentos, em graus, quadro a quadro: conta nossa
RABO_SOLTO = (0.35, 0.60, 0.80)      # quanto do balanço do rabo do pacote cada osso do nosso faz: pouco na raiz, que é grossa e vinca, e mais na ponta


def entre(a, b, k):
    """O giro a k do caminho de a até b, pelo lado mais curto."""
    perto = 1.0 if dot(a, b) >= 0 else -1.0
    return unidade(tuple(x * (1 - k) + y * k * perto for x, y in zip(a, b)))


# Quando cada pata pisa nos passos do pacote: (de onde a onde do ciclo, em 24 avos). No galope dele a pata patina no apoio.
PISA = {"Andar": (320.0, dict(fe=(12.5, 21.5), fd=(1.0, 10.0), te=(1.0, 10.0), td=(12.5, 21.5))),
        "Correr": (650.0, dict(fd=(21.4, 25.8), fe=(25.0, 29.4), te=(3.6, 9.0), td=(7.4, 12.8)))}


def ponta_da_pata(q, pata):
    """Onde a pata pisa: a ponta de baixo dela, e não a junta, que sobe e desce com a dobra."""
    L, D = armar(q)
    return soma(L[pata], gira(D[pata], soma(pe_de(pata), JUNTAS[pata], -1.0)))


def firmar(m, corre, pisa):
    """No apoio, a pata anda para trás na velocidade do jogo e fica no chão; no ar, o acerto passa aos poucos de um apoio ao outro."""
    quadros, sobra = m["quadros"], 0.0
    n = len(quadros) - 1
    rapidez = corre / ESCALA_NO_JOGO * m["dura"] / 24.0          # cm por 24 avos do ciclo
    for nome, (de, ate) in pisa.items():
        escapula, de_cima, do_meio, pata = PATAS[nome]
        onde = [ponta_da_pata(q, pata) for q in quadros]
        em = lambda f: soma(tuple(x * (1 - f % 1) for x in onde[int(f) % n]), onde[(int(f) + 1) % n], f % 1)
        meio, chao = em((de + ate) / 2 * n / 24.0), pe_de(pata)[2]
        certo = lambda h, y: (0.0, meio[1] - rapidez * (h - (de + ate) / 2) - y[1], chao - y[2])
        no_fim, no_comeco = certo(ate, em(ate * n / 24.0)), certo(de, em(de * n / 24.0))
        for k, q in enumerate(quadros):
            h = (k * 24.0 / n - de) % 24.0
            if h <= ate - de:
                falta = certo(de + h, onde[k])
            else:
                u = (h - (ate - de)) / (24.0 - (ate - de))
                u = u * u * (3 - 2 * u)
                falta = tuple(a + (b - a) * u for a, b in zip(no_fim, no_comeco))
                falta = (falta[0], falta[1], max(falta[2], chao - onde[k][2]))      # nem no ar entra no chão
            sobra = max(sobra, dobrar_ate(q, de_cima, do_meio, pata, falta))
    m["sobra"] = sobra


def dobrar_ate(q, de_cima, do_meio, pata, falta):
    """Leva o punho ou o jarrete `falta` cm adiante, dobrando a perna no mesmo plano. Devolve quanto ficou sem alcançar."""
    L, D = do_arquivo(q)
    fim = soma(L[pata], falta)
    a, b = math.dist(JUNTAS[de_cima], JUNTAS[do_meio]), math.dist(JUNTAS[do_meio], JUNTAS[pata])
    vai = soma(fim, L[de_cima], -1.0)
    cheio = math.sqrt(dot(vai, vai))
    longe, vai = max(abs(a - b) + 0.5, min(a + b - 0.3, cheio)), unidade(vai)
    joelho = soma(L[do_meio], L[de_cima], -1.0)
    joelho = unidade(soma(joelho, vai, -dot(joelho, vai)))
    c = (a * a + longe * longe - b * b) / (2 * a * longe)
    meio = soma(soma(L[de_cima], vai, a * c), joelho, a * math.sqrt(max(0.0, 1 - c * c)))
    for osso, era, vira in ((de_cima, soma(L[do_meio], L[de_cima], -1.0), soma(meio, L[de_cima], -1.0)),
                            (do_meio, soma(L[pata], L[do_meio], -1.0), soma(soma(L[de_cima], vai, longe), meio, -1.0))):
        q["giros"][osso] = vezes(leva(era, vira), D[osso])
    return cheio - longe


def ler_da_fab():
    lidos = {}
    if os.environ.get("LOBO_SO_CONTAS") or not os.path.isdir(PASTA_DA_FAB):
        return lidos
    for nome in DA_FAB:
        with open(os.path.join(PASTA_DA_FAB, nome + ".json"), encoding="utf-8") as f:
            lidos[nome] = json.load(f)
    with open(DOS_SOLTOS, encoding="utf-8") as f:
        soltos = json.load(f)
    # O rabo do pacote conta o giro desde o esticado para trás, e o nosso, desde o caído: vale o quanto ele sai do lugar que tem no Parado.
    contado = lambda q, n: vezes(volta(tuple(q["giros"]["pelvis"])), tuple(q["rabo"]["rabo_%d" % n]))
    caido = {n: volta(contado(lidos["Parado"]["quadros"][0], n)) for n in (1, 3, 5)}
    for nome, m in lidos.items():
        for k, q in enumerate(m["quadros"]):
            q["bacia"], q["giros"] = tuple(q["bacia"]), {o: tuple(g) for o, g in q["giros"].items()}
            for osso, n, solto in zip(RABO, (1, 3, 5), RABO_SOLTO):
                q["giros"][osso] = vezes(q["giros"]["pelvis"], entre(NADA, vezes(contado(q, n), caido[n]), solto))
            for osso in SOLTOS:
                graus = -soltos[nome]["boca"][k] if osso == "mandibula" else soltos[nome][osso][k]
                q["giros"][osso] = vezes(q["giros"]["head"], giro(LADO, graus))
    for nome, (corre, pisa) in PISA.items():
        firmar(lidos[nome], corre, pisa)
    return lidos


FAB = ler_da_fab()


def no_arquivo(m, t):
    quadros = m["quadros"]
    k = max(0.0, min(1.0, t / m["dura"])) * (len(quadros) - 1)
    i = min(int(k), len(quadros) - 2)
    a, b, k = quadros[i], quadros[i + 1], k - i
    return {"bacia": tuple(x + (y - x) * k for x, y in zip(a["bacia"], b["bacia"])), "giros": {o: entre(a["giros"][o], b["giros"][o], k) for o in PAIS}}


def quadro(nome, t):
    """A pose do movimento no segundo t."""
    if nome in FAB:
        dura = FAB[nome]["dura"]
        return no_arquivo(FAB[nome], t % dura if nome in LACOS and t > dura else t)
    if nome in LACOS:
        dura, f = LACOS[nome]
        return f((t / dura) % 1.0)
    return nas_chaves(CENAS[nome][1], t)


def duracao(nome):
    return FAB[nome]["dura"] if nome in FAB else (LACOS.get(nome) or CENAS[nome])[0]

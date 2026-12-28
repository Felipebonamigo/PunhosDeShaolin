# PUNHOS DE SHAOLIN — os ossos e os movimentos do Lobo-Raiz (PC-15), em contas puras: sem Blender e sem Unreal. Usam:
# Tools/blender/vestir-lobo.py (o corpo e as fotos) e Tools/montar-pc15.py (as animações do jogo).
# O lobo usa os NOMES de osso do Manny: a coluna deitada, os braços como patas da frente (a clavícula é a escápula) e o pé como o
# metatarso de trás. Assim ele herda o Blueprint de animação, o sangue e o desmembramento de quem anda em duas pernas.
# O lugar das juntas é o do corpo que o TRELLIS fez (PC-106), medido nas fotos dele de lado e de frente.
# Medidas em cm, nos eixos do Manny: X para a esquerda dele, Y para a frente, Z para cima. Giros são quaternions (x, y, z, w).
import math

PAIS = {"root": None, "pelvis": "root", "spine_01": "pelvis", "spine_02": "spine_01", "spine_03": "spine_02", "spine_04": "spine_03", "spine_05": "spine_04",
        "neck_01": "spine_05", "neck_02": "neck_01", "head": "neck_02"}
JUNTAS = {"root": (0, 0, 0), "pelvis": (0.0, -10.5, 64.4), "spine_01": (0.0, -3.1, 67.2), "spine_02": (0.0, 9.8, 67.2), "spine_03": (0.0, 22.6, 67.2),
          "spine_04": (0.0, 37.4, 68.1), "spine_05": (0.0, 52.1, 69.9), "neck_01": (0.0, 70.5, 73.6), "neck_02": (0.0, 81.5, 78.2), "head": (0.0, 92.6, 82.8)}
PONTA = {"head": (0.0, 120.2, 71.8)}          # para onde vai o osso que não tem filho na linha
DEPOIS = {"pelvis": "spine_01", "spine_01": "spine_02", "spine_02": "spine_03", "spine_03": "spine_04", "spine_04": "spine_05", "spine_05": "neck_01",
          "neck_01": "neck_02", "neck_02": "head"}
for l_, s_ in (("l", 1), ("r", -1)):
    for n_, pai_, p_ in (("clavicle", "spine_05", (5.5, 57.6, 79.1)), ("upperarm", "clavicle", (10.1, 70.5, 60.7)), ("lowerarm", "upperarm", (11.0, 60.4, 42.3)),
                         ("hand", "lowerarm", (11.0, 63.6, 17.5)), ("thigh", "pelvis", (8.3, -8.6, 60.7)), ("calf", "thigh", (12.0, 2.4, 40.5)), ("foot", "calf", (13.3, -16.9, 22.1)), ("ball", "foot", (13.8, -8.6, 4.6))):
        PAIS[n_ + "_" + l_] = pai_ + ("" if pai_ in ("spine_05", "pelvis") else "_" + l_)
        JUNTAS[n_ + "_" + l_] = (p_[0] * s_, p_[1], p_[2])
    for a_, b_ in (("clavicle", "upperarm"), ("upperarm", "lowerarm"), ("lowerarm", "hand"), ("thigh", "calf"), ("calf", "foot"), ("foot", "ball")):
        DEPOIS[a_ + "_" + l_] = b_ + "_" + l_
    PONTA["hand_" + l_], PONTA["ball_" + l_] = (12.4 * s_, 74.2, 3.2), (15.2 * s_, -0.4, 2.3)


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
        com_ele = D[pai] if solta >= 0.5 else giro(FRENTE, 0)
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
        dobra = gira(D[pai], (0.0, -1.0 if escapula else 1.0, 0.0))
        dobra = unidade(soma(dobra, vai, -dot(dobra, vai)))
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
            D[dedos] = vezes(D[pata], giro(LADO, v("dobra_" + nome) * (0.0 if solta >= 0.5 else 0.8)))
    return L, D


def locais(pose, R):
    """O giro de cada osso contado do pai, para gravar; R é o `descanso`."""
    L, D = armar(pose)
    G = {o: vezes(D[o], R[o]) for o in D}
    return L["pelvis"], {o: vezes(volta(G[PAIS[o]]), G[o]) if PAIS[o] else G[o] for o in G}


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
                fe=(3, 0), fd=(-6, 0), te=(-4, 0), td=(5, 0))


def passo(f, comeca, no_chao, abre, ergue, dobra):
    """A pata num ciclo: fica no chão de `comeca` por `no_chao`, indo para trás, e volta pelo ar."""
    f = (f - comeca) % 1.0
    if f < no_chao:
        return (abre * (1 - 2 * f / no_chao), 0.0), 0.0
    k = (f - no_chao) / (1 - no_chao)
    return (-abre * math.cos(math.pi * k), ergue * math.sin(math.pi * k)), dobra * math.sin(math.pi * min(1.0, k * 1.15))


def ciclo(f, quando, no_chao, abre, ergue, dobra):
    pose = {}
    for nome, comeca in quando.items():
        (y, z), d = passo(f, comeca, no_chao, abre * (1.0 if nome[0] == "f" else 0.95), ergue, dobra)
        pose[nome], pose["dobra_" + nome] = (y, z), d if nome[0] == "f" else d * 0.55
    return pose


def andar(f):
    """O passo de quem espreita, uma pata de cada vez."""
    return dict(ciclo(f, dict(te=0.0, fe=0.25, td=0.5, fd=0.75), 0.64, 17, 8, 55), sobe=-6 + 0.8 * onda(2 * f), bacia=-3 + 0.8 * onda(2 * f, 0.1), coluna=-2,
                pescoco=-24 + 2 * onda(2 * f, 0.25), cabeca=11 - 2 * onda(2 * f, 0.3), curva=5 * onda(f), vira_pescoco=-4 * onda(f), lado=0.8 * onda(f, 0.25))


def correr(f):
    """O galope: as de trás empurram juntas, o corpo se estica no ar, as da frente recebem e ele se encolhe."""
    junta = onda(f, 0.06)               # + encolhido, com as de trás debaixo da barriga
    pose = ciclo(f, dict(te=0.02, td=0.12, fe=0.46, fd=0.60), 0.27, 34, 17, 85)
    return dict(pose, sobe=-5 + 5 * onda(2 * f, -0.12), avanca=0.0, bacia=9 * onda(f, 0.30) - 2, coluna=-20 * junta - 2, pescoco=-22 + 10 * junta, cabeca=12 + 4 * junta)


NO_AR = dict(fe=(26, 14), fd=(20, 20), te=(-26, 12), td=(-20, 16), dobra_fe=25, dobra_fd=45, dobra_te=75, dobra_td=60, solta_fe=1, solta_fd=1, solta_te=1, solta_td=1)
PRONTO = parado(0.0)
COLHIDO = dict(fe=(-12, 22), fd=(-8, 26), te=(12, 16), td=(8, 20), dobra_fe=95, dobra_fd=100, dobra_te=25, dobra_td=25, solta_fe=1, solta_fd=1, solta_te=1, solta_td=1)
DEITADO = dict(COLHIDO, tomba=88, sobe=-48, lado=-8, bacia=0, coluna=-10, pescoco=-8, cabeca=4, fe=(6, 16), fd=(-10, 10), te=(-10, 6), td=(4, 14))

# (nome, segundos, chaves ou função, segurar no fim)
CENAS = {
    # Data/Golpes.csv: a mordida acerta de 0,12 a 0,22 s de 0,40
    "Mordida": (0.40, [(0.0, "reto", PRONTO), (0.07, "chega", dict(PRONTO, avanca=-9, sobe=-10, bacia=2, pescoco=-8, cabeca=24)),
                       (0.14, "sai", dict(PRONTO, avanca=20, sobe=-8, bacia=-4, coluna=6, pescoco=-24, cabeca=-6, vira_cabeca=10, fe=(18, 0), fd=(12, 0))),
                       (0.22, "chega", dict(PRONTO, avanca=18, sobe=-9, bacia=-4, coluna=4, pescoco=-34, cabeca=-14, vira_cabeca=-22, vira_pescoco=-14, fe=(18, 0), fd=(12, 0))),
                       (0.40, "suave", PRONTO)], False),
    # o salto acerta de 0,18 a 0,46 s de 0,75, com o corpo no ar a 1300 cm/s
    "Salto": (0.75, [(0.0, "reto", PRONTO), (0.12, "chega", dict(PRONTO, avanca=-14, sobe=-20, bacia=7, coluna=-12, pescoco=-10, cabeca=14)),
                     (0.21, "sai", dict(NO_AR, sobe=16, avanca=10, bacia=20, coluna=10, pescoco=-26, cabeca=0)),
                     (0.36, "suave", dict(NO_AR, sobe=30, avanca=14, bacia=-2, coluna=8, pescoco=-30, cabeca=-10)),
                     (0.50, "sai", dict(COLHIDO, sobe=6, avanca=8, bacia=-16, coluna=-8, pescoco=-10, cabeca=8, fe=(14, 4), fd=(8, 6), dobra_fe=10, dobra_fd=15)),
                     (0.58, "chega", dict(PRONTO, avanca=6, sobe=-18, bacia=-8, coluna=-12, pescoco=-14, cabeca=14, fe=(14, 0), fd=(6, 0), te=(14, 0), td=(20, 0))),
                     (0.75, "suave", PRONTO)], False),
    "Atingido": (0.35, [(0.0, "reto", PRONTO), (0.06, "chega", dict(PRONTO, avanca=-10, sobe=-9, bacia=5, coluna=-8, pescoco=8, cabeca=26, vira_cabeca=-28, vira_pescoco=-22, tomba=7)),
                        (0.35, "suave", PRONTO)], False),
    "Lancado": (0.60, [(0.0, "reto", dict(PRONTO, pescoco=6, cabeca=20)), (0.10, "chega", dict(COLHIDO, sobe=0, bacia=24, coluna=-14, pescoco=14, cabeca=16, tomba=18)),
                       (0.60, "suave", dict(COLHIDO, sobe=-10, bacia=10, coluna=-18, pescoco=2, cabeca=10, tomba=72, lado=-4))], True),
    # preso pelo pescoço: em pé nas patas de trás, com as da frente no ar
    "Agarrado": (0.50, [(0.0, "reto", dict(PRONTO, bacia=20, sobe=0)), (0.12, "chega", dict(bacia=52, sobe=-6, avanca=-6, coluna=10, pescoco=-36, cabeca=-22, fe=(10, 12), fd=(16, 6), te=(2, 0),
                                                td=(12, 0), dobra_fe=60, dobra_fd=80, solta_fe=1, solta_fd=1)),
                        (0.50, "suave", dict(bacia=54, sobe=-7, avanca=-6, coluna=7, pescoco=-34, cabeca=-26, fe=(2, 10), fd=(20, 10), te=(2, 0), td=(12, 0), dobra_fe=85, dobra_fd=55, solta_fe=1,
                                             solta_fd=1))], True),
    "Caido": (0.40, [(0.0, "reto", dict(DEITADO, sobe=-41, tomba=76)), (0.12, "sai", dict(DEITADO, pescoco=-22)), (0.40, "suave", DEITADO)], True),
    "Levantar": (0.60, [(0.0, "reto", DEITADO), (0.24, "suave", dict(PRONTO, sobe=-34, tomba=30, bacia=-6, pescoco=-4, cabeca=6, te=(16, 0), td=(22, 0), fe=(6, 0), fd=(2, 0))),
                        (0.44, "suave", dict(PRONTO, sobe=-16, bacia=-6, pescoco=-10, cabeca=8, curva=10)), (0.60, "suave", PRONTO)], False),
    "Morto": (0.90, [(0.0, "reto", PRONTO), (0.18, "chega", dict(PRONTO, sobe=-20, bacia=-7, coluna=-8, pescoco=-26, cabeca=-6, tomba=16, vira_cabeca=20)),
                     (0.52, "sai", dict(DEITADO, sobe=-46, tomba=80)), (0.62, "chega", dict(DEITADO, sobe=-47, pescoco=-24, cabeca=-8)), (0.90, "suave", dict(DEITADO, pescoco=-18, cabeca=-4))], True),
}


def tonto(f):
    """Cambaleia de cabeça baixa: 1,6 s."""
    return dict(sobe=-13 + 1.5 * onda(2 * f), bacia=-3, coluna=-8, pescoco=-46 + 4 * onda(f, 0.2), cabeca=4, vira_cabeca=14 * onda(f, 0.1), vira_pescoco=16 * onda(f), lado=3.5 * onda(f, 0.05),
                tomba=5 * onda(f, 0.08), curva=8 * onda(f, 0.5), fe=(9, 0), fd=(-4, 0), te=(-6, 0), td=(6, 0))


def cair(f):
    return dict(NO_AR, sobe=8, bacia=-6 + 2 * onda(f), coluna=4, pescoco=-20, cabeca=2, fe=(20, 6 + 2 * onda(f)), fd=(14, 10))


LACOS = {"Parado": (3.0, parado), "Andar": (0.90, andar), "Correr": (0.44, correr), "Tonto": (1.6, tonto), "NoAr": (0.60, cair)}


def quadro(nome, t):
    """A pose do movimento no segundo t."""
    if nome in LACOS:
        dura, f = LACOS[nome]
        return f((t / dura) % 1.0)
    return nas_chaves(CENAS[nome][1], t)


def duracao(nome):
    return (LACOS.get(nome) or CENAS[nome])[0]

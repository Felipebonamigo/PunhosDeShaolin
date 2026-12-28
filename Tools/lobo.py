# PUNHOS DE SHAOLIN — os ossos e os movimentos do Lobo-Raiz (PC-106), em contas puras: sem Blender e sem Unreal. Usam:
# Tools/montar-pc15.py (o corpo e as animações do jogo), Tools/testar-pc15-no-play.py e Tools/conferir-lobo.py.
# O corpo, os ossos e os movimentos são os do lobo do Animal Variety Pack da Fab, com pelo, cipós e olhos nossos. A licença não deixa publicá-los: o
# Tools/blender/vestir-lobo.py os escreve em Art/LoboRaiz (fora do Git), e aqui só fica como lê-los.
# O lobo usa os NOMES de osso do Manny: a coluna deitada, os braços como patas da frente (a clavícula é a escápula), o foot como o jarrete e o ball como a
# pata de trás. Assim ele herda o Blueprint de animação, o sangue e o desmembramento de quem anda em duas pernas.
# Medidas em cm, nos eixos do Manny: X para a esquerda dele, Y para a frente, Z para cima. Giros são quaternions (x, y, z, w).
import json
import math
import os

PASTA = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "Art", "LoboRaiz")
RABO = tuple("rabo_%d" % n for n in range(1, 7))
# De quem cada osso pende no corpo.
PAIS = {"root": None, "pelvis": "root", "spine_01": "pelvis", "spine_02": "spine_01", "spine_03": "spine_02", "spine_04": "spine_03", "spine_05": "spine_04",
        "neck_01": "spine_05", "neck_02": "neck_01", "pescoco_3": "neck_02", "head": "pescoco_3", "mandibula": "head"}
for l_ in "lr":
    for n_, pai_ in (("clavicle", "spine_05"), ("upperarm", "clavicle"), ("lowerarm", "upperarm"), ("hand", "lowerarm"), ("dedos", "hand"),
                     ("thigh", "pelvis"), ("calf", "thigh"), ("foot", "calf"), ("ball", "foot")):
        PAIS[n_ + "_" + l_] = pai_ + ("" if pai_ in ("spine_05", "pelvis") else "_" + l_)
for n_, pai_ in zip(RABO, ("pelvis", *RABO)):
    PAIS[n_] = pai_
# Os que o Manny não tem: o montar-pc15.py os põe no fim do esqueleto que todos usam.
SOLTOS = ("pescoco_3", "mandibula", "dedos_l", "dedos_r", *RABO)
# De quem cada um pende no esqueleto do jogo: lá a cabeça é filha do segundo osso do pescoço, e o terceiro, que o lobo tem a mais, fica do lado.
PAI_NO_JOGO = {**PAIS, "head": "neck_02"}
# O osso do pacote que faz cada papel. A coluna do Manny tem três ossos a mais: eles andam duros com o de trás.
DO_PACOTE = {"root": "root", "pelvis": "Pelvis", "spine_01": "Spine", "spine_02": "Spine", "spine_03": "Spine1", "spine_04": "Spine1", "spine_05": "Spine1",
             "neck_01": "Neck", "neck_02": "Neck1", "pescoco_3": "Neck2", "head": "Head", "mandibula": "Ponytail1",
             **{a + "_" + l.lower(): l + "-" + b for l in "LR" for a, b in (("clavicle", "Clavicle"), ("upperarm", "UpperArm"), ("lowerarm", "Forearm"), ("hand", "Hand"),
                                                                       ("dedos", "Finger0"), ("thigh", "Thigh"), ("calf", "Calf"), ("foot", "HorseLink"), ("ball", "Foot"))},
             **{n: "Tail" + str(k or "") for k, n in enumerate(RABO)}}
# Para onde aponta o eixo comprido de cada osso.
DEPOIS = {"pelvis": "spine_01", "spine_01": "spine_02", "spine_02": "spine_03", "spine_03": "spine_04", "spine_04": "spine_05", "spine_05": "neck_01", "neck_01": "neck_02",
          "neck_02": "pescoco_3", "pescoco_3": "head", **{a + l: b + l for l in ("_l", "_r") for a, b in (
              ("clavicle", "upperarm"), ("upperarm", "lowerarm"), ("lowerarm", "hand"), ("hand", "dedos"), ("thigh", "calf"), ("calf", "foot"), ("foot", "ball"))},
          **dict(zip(RABO, RABO[1:]))}
# (os que o jogo segura na última pose) e (os que se repetem)
SEGURA, LACOS = ("Lancado", "Agarrado", "Caido", "Morto"), ("Parado", "Andar", "Correr", "Tonto", "NoAr")
CENAS = ("Mordida", "Salto", "Atingido", "Lancado", "Agarrado", "Caido", "Levantar", "Morto")
# O galope do pacote dura 0,33 s, o ritmo de quem corre a 650 cm/s; o lobo corre a 700 (Data/Lutadores.csv), e um pouco mais depressa a pata não patina.
DURA = {"Correr": 0.30}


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


def entre(a, b, k):
    """O giro a k do caminho de a até b, pelo lado mais curto."""
    perto = 1.0 if dot(a, b) >= 0 else -1.0
    return unidade(tuple(x * (1 - k) + y * k * perto for x, y in zip(a, b)))


# ── O corpo e os movimentos, de Art/LoboRaiz ──────────────────────────────────────────────────────────────
def ler(arquivo):
    with open(os.path.join(PASTA, arquivo), encoding="utf-8") as f:
        return json.load(f)


TEM = os.path.exists(os.path.join(PASTA, "ossos.json"))
JUNTAS = {n: tuple(p) for n, p in ler("ossos.json").items()} if TEM else {}
_LIDOS = {}


# O galope do pacote escorrega: na pisada as patas de trás andavam a menos da metade do que o corpo corre, e as da frente, a mais. O jogo toca o andar a
# 300 cm/s e a corrida a 700, com o lobo a 0,9 do tamanho. PISA: em que parte do ciclo cada pata carrega o peso.
CORPO = {"Andar": 300.0 / 0.9, "Correr": 700.0 / 0.9}
PISA = {"dedos_l": (0.0, 0.15), "dedos_r": (0.85, 1.0), "ball_l": (0.14, 0.31), "ball_r": (0.29, 0.49)}
PERNA = {"dedos": ("upperarm", "lowerarm", "hand"), "ball": ("thigh", "calf", "foot")}


def sola(q, pata):
    """Onde a pata toca o chão, debaixo dos dedos."""
    onde, virou = q[pata]
    return soma(onde, gira(virou, (0.0, 5.0, -JUNTAS[pata][2])))


def firmar(quadros, avanca):
    """No apoio, a pata anda para trás no passo do corpo (`avanca` cm por ciclo) e fica no chão; no ar, o acerto passa aos poucos de um apoio ao outro."""
    n = len(quadros) - 1
    for pata, (de, ate) in PISA.items():
        onde, dura = [sola(q, pata) for q in quadros], ate - de

        def em(f):
            i = int(f * n) % n
            return tuple(a + (b - a) * (f * n % 1) for a, b in zip(onde[i], onde[i + 1]))
        meio = em((de + ate) / 2)
        certo = lambda f, y: (0.0, meio[1] - avanca * (f - dura / 2) - y[1], -y[2])          # f conta do começo do apoio
        no_comeco, no_fim = certo(0.0, em(de)), certo(dura, em(ate))
        for k, q in enumerate(quadros):
            f = (k / n - de) % 1.0
            if f <= dura:
                falta = certo(f, onde[k])
            else:
                u = (f - dura) / (1.0 - dura)
                falta = tuple(a + (b - a) * u * u * (3 - 2 * u) for a, b in zip(no_fim, no_comeco))
                falta = (0.0, falta[1], max(falta[2], -onde[k][2]))          # nem no ar entra no chão
            dobrar_ate(q, pata, falta)


def dobrar_ate(q, pata, falta):
    """Leva a pata `falta` cm adiante, dobrando a perna no mesmo plano."""
    lado = pata[-2:]
    cima, meio, baixo = (o + lado for o in PERNA[pata[:-2]])
    a, b = math.dist(JUNTAS[cima], JUNTAS[meio]), math.dist(JUNTAS[meio], JUNTAS[baixo])
    raiz, vai = q[cima][0], soma(soma(q[baixo][0], falta), q[cima][0], -1.0)
    longe, vai = max(abs(a - b) + 0.5, min(a + b - 0.3, math.sqrt(dot(vai, vai)))), unidade(vai)
    joelho = soma(q[meio][0], raiz, -1.0)
    joelho = unidade(soma(joelho, vai, -dot(joelho, vai)))
    c = (a * a + longe * longe - b * b) / (2 * a * longe)
    novo, fim = soma(soma(raiz, vai, a * c), joelho, a * math.sqrt(max(0.0, 1 - c * c))), soma(raiz, vai, longe)
    andou = soma(fim, q[baixo][0], -1.0)
    q[cima] = (raiz, vezes(leva(soma(q[meio][0], raiz, -1.0), soma(novo, raiz, -1.0)), q[cima][1]))
    q[meio] = (novo, vezes(leva(soma(q[baixo][0], q[meio][0], -1.0), soma(fim, novo, -1.0)), q[meio][1]))
    q[baixo], q[pata] = (fim, q[baixo][1]), (soma(q[pata][0], andou), q[pata][1])


def movimento(nome):
    """{"dura": s, "quadros": [{osso: (o lugar da junta, o giro a mais que o do repouso)}]}, no espaço do corpo."""
    if nome not in _LIDOS:
        m = ler("Movimentos/%s.json" % nome)
        _LIDOS[nome] = {"dura": DURA.get(nome, m["dura"]), "quadros": [{o: (tuple(x[:3]), tuple(x[3:])) for o, x in q.items()} for q in m["quadros"]]}
        if nome in CORPO:
            firmar(_LIDOS[nome]["quadros"], CORPO[nome] * _LIDOS[nome]["dura"])
    return _LIDOS[nome]


def duracao(nome):
    return movimento(nome)["dura"]


def quadro(nome, t):
    """A pose do movimento no segundo t: {osso: (lugar, giro a mais)}."""
    m = movimento(nome)
    quadros, dura = m["quadros"], m["dura"]
    k = max(0.0, min(1.0, (t % dura if nome in LACOS and t > dura else t) / dura)) * (len(quadros) - 1)
    i = min(int(k), len(quadros) - 2)
    a, b, k = quadros[i], quadros[i + 1], k - i
    return {o: (tuple(x + (y - x) * k for x, y in zip(a[o][0], b[o][0])), entre(a[o][1], b[o][1], k)) for o in PAIS}


def descanso(do_homem):
    """O giro de cada osso em repouso: o do homem (o esqueleto de um corpo da Epic, {osso: {"pai", "p", "r"}}), virado o menos possível para apontar para
    onde o do lobo aponta. Assim o eixo comprido de cada osso segue sendo o mesmo do Manny."""
    r = {"root": tuple(do_homem["root"]["r"])}
    for osso in PAIS:
        para = soma(JUNTAS[DEPOIS[osso]], JUNTAS[osso], -1.0) if osso in DEPOIS else (0.0, 1.0, 0.0)
        if osso in SOLTOS:
            r[osso] = leva((0.0, 1.0, 0.0), para)
        elif osso != "root":
            filho = {"hand_l": "middle_01_l", "hand_r": "middle_01_r", "neck_02": "head"}.get(osso, DEPOIS.get(osso))
            dele = soma(do_homem[filho]["p"], do_homem[osso]["p"], -1.0) if filho else (0, 0, 1) if osso == "head" else (0, 1, 0)
            r[osso] = vezes(leva(dele, para), tuple(do_homem[osso]["r"]))
    return r


def locais(pose, R):
    """{osso: (lugar, giro)} contados de quem o segura no jogo, para gravar; R é o `descanso`."""
    G = {o: vezes(d, R[o]) for o, (_, d) in pose.items()}
    saida = {}
    for o, pai in PAI_NO_JOGO.items():
        solto = volta(G[pai]) if pai else None
        saida[o] = (gira(solto, soma(pose[o][0], pose[pai][0], -1.0)), vezes(solto, G[o])) if pai else (pose[o][0], G[o])
    return saida

# PUNHOS DE SHAOLIN — a planta da Cisterna dos Selos (fase 3, PC-84), no ritmo do docs/caminho-vivo.md. Só dados, sem Unreal nem Blender: o
# Tools/blender/modelar-cisterna.py faz daqui a caverna e o Tools/blender/ver-cisterna.py mostra pela câmera do jogo.
# Medidas da Unreal, em cm, por (eixo, lado): a câmera fica à direita e o cenário, à esquerda (lado negativo).
#
#   0 a 12 m      a garganta: a descida do Bambuzal, com a luz verde ficando para trás
#   12 a 22 m     o túmulo aberto, com duas Almas Presas em volta
#   22 a 36 m     a beira do abismo: a trilha estreita e o Arqueiro do outro lado do vão
#   36 a 50 m     a cisterna das quatro comportas (o puzzle)
#   50 a 60 m     o lodo que a água deixa, de onde saltam as Garras
#   60 a 74 m     a sala das correntes, que as grades fecham dos dois lados
#   74 a 84 m     os rostos dos mestres na parede
#   84 a 103 m    a sala do selo, sobre o vão: o Gigante
import bisect
import math
import random

sorte = random.Random(84)
FIM, ANTES, DEPOIS = 10585, -1600, 11900
PASSO, BEIRA, INCLINACAO, LUZ_DOS_LUTADORES = 25, 480, -14.0, 3.4
RUMOS = [(ANTES, 0), (700, 0), (2200, 26), (3600, 26), (5300, -8), (DEPOIS, -8)]
ALTURAS = [(ANTES, 420), (-100, 200), (1150, 0), (2300, -50), (3600, -50), (4300, -180), (7650, -180), (8500, -270), (DEPOIS, -270)]
# O que há à esquerda do caminho: até onde vai o vão, quanto ele desce e a que distância fica a parede.
FUNDOS = [(ANTES, 0), (2100, 0), (2450, -1700), (3350, -1700), (3650, -170), (4950, -170), (5150, -45), (5950, -45), (6150, 0), (8050, 0), (8350, -1900), (DEPOIS, -1900)]
PAREDES = [(ANTES, 700), (1000, 660), (1500, 980), (2150, 1050), (2650, 2500), (3250, 2500), (3750, 1650), (4850, 1650), (5250, 950), (6000, 860), (7300, 780), (8050, 820),
           (8700, 2700), (DEPOIS, 2700)]
MORDIDA = (2650, 3150, 90)                    # a trilha estreita: entre estes eixos o vão entra até este lado (à esquerda dele, cai-se)
# (início, fim, distância a mais, inclinação a mais, giro para a frente)
TRECHOS = [(-600, 900, 200, 4, 32), (2200, 3500, 550, 4, 26), (3650, 4900, 450, 3, 0), (7450, 8300, 250, 5, 34), (8500, 10900, 500, 4, 26)]
TETO_DO_GIRO = {3650: 12}                      # no trecho das comportas a câmera fica de lado: as quatro quedas-d'água estão na parede do fundo
TROCAS = 8500                                 # daqui em diante, a sala do selo


def _entre(pontos, x):
    k = max(1, min(len(pontos) - 1, bisect.bisect_right([p[0] for p in pontos], x)))
    (x0, v0), (x1, v1) = pontos[k - 1], pontos[k]
    return v0 + (v1 - v0) * max(0.0, min(1.0, (x - x0) / (x1 - x0)))


def macio(a, b, x):
    t = max(0.0, min(1.0, (x - a) / float(b - a)))
    return t * t * (3 - 2 * t)


def _media(pontos, x, janela):
    return sum(_entre(pontos, x + janela * k / 8.0) for k in range(-8, 9)) / 17.0


# atalho: a mesma conta de curva da planta_da_floresta.py; quando a terceira planta curva entrar (a Torre), juntar num módulo só.
_EIXOS = list(range(ANTES, DEPOIS + PASSO, PASSO))
_RUMO = [_media(RUMOS, e, 250) for e in _EIXOS]
_ALTO = [_media(ALTURAS, e, 350) for e in _EIXOS]
_FUNDO = [_media(FUNDOS, e, 110) for e in _EIXOS]
_PAREDE = [_media(PAREDES, e, 200) for e in _EIXOS]
_PONTOS = [(0.0, 0.0)]
for _a, _b in zip(_RUMO, _RUMO[1:]):
    _r = math.radians((_a + _b) / 2)
    _PONTOS.append((_PONTOS[-1][0] + PASSO * math.cos(_r), _PONTOS[-1][1] + PASSO * math.sin(_r)))
_zero = _PONTOS[_EIXOS.index(0)]
_PONTOS = [(x - _zero[0], y - _zero[1]) for x, y in _PONTOS]


def _em(lista, eixo):
    t = max(0.0, min(len(lista) - 1.001, (eixo - ANTES) / float(PASSO)))
    k = int(t)
    return lista[k] + (lista[k + 1] - lista[k]) * (t - k)


def rumo(eixo):
    return _em(_RUMO, eixo)


def altura(eixo):
    return _em(_ALTO, eixo)


rampa = altura


def fundo(eixo):
    return _em(_FUNDO, eixo)


def parede(eixo):
    return _em(_PAREDE, eixo)


def no_mapa(eixo, lado=0.0):
    r = math.radians(rumo(eixo))
    return _em([p[0] for p in _PONTOS], eixo) - lado * math.sin(r), _em([p[1] for p in _PONTOS], eixo) + lado * math.cos(r)


def _onda(a, b, n):
    return (math.sin(a / 137.0 + n) * math.cos(b / 171.0 - 1.7 * n) + 0.5 * math.sin(a / 61.0 - b / 83.0 + 2.3 * n)) / 1.5


# A beira da arena do Gigante: aqui a pedra firme acaba antes, e lajes soltas tapam o que falta. Cada pisada dele derruba uma
# (Nucleo/PDSBeira.h). Os dois abismos da sala já passam por baixo delas.
SOLTA = (8620, 10180, 300)
LAJE = (SOLTA[1] - SOLTA[0]) / 5.0
LAJES = [SOLTA[0] + LAJE * (k + 0.5) for k in range(5)]
LADO_DAS_LAJES = -420


def beira(eixo):
    """Até que distância, à esquerda, a pedra é firme."""
    a, b, ate = MORDIDA
    morde = macio(a - 130, a, eixo) * (1 - macio(b, b + 130, eixo))
    solta = macio(SOLTA[0] - 30, SOLTA[0], eixo) * (1 - macio(SOLTA[1], SOLTA[1] + 30, eixo))
    firme = 545 + 25 * _onda(eixo * 2.3, 0, 3.0)
    return firme - morde * (545 + ate - 180) - solta * (firme - SOLTA[2])


def chao(eixo, lado):
    """Liso onde se luta; à esquerda, o vão e depois a parede; do lado da câmera, uma queda no escuro."""
    z = altura(eixo) + 1.2 * _onda(eixo * 3.1, lado * 3.1, 1.0)
    if lado >= 0:
        return z - macio(545, 760, lado) * (240 + 0.25 * -fundo(eixo) + 40 * _onda(eixo, lado, 4.0))
    d, b, p = -lado, beira(eixo), parede(eixo) + 90 * _onda(eixo * 1.4, 0, 5.0)
    z += macio(b, b + 55 + 0.03 * -fundo(eixo), d) * (fundo(eixo) + 14 * _onda(eixo * 1.7, lado * 1.7, 2.0))
    sobe = macio(p, p + 330, d)
    return z + sobe * (1500 - 0.75 * fundo(eixo)) + macio(p - 160, p + 40, d) * 60 + 120 * sobe * _onda(eixo * 1.3, lado * 1.3, 7.0)


PECAS, BLOCOS, LUZES, FOGOS, FUNDO, BEIRAS = [], [], [], [], [], []


def peca(nome, eixo, lado, z=0.0, giro=0.0, escala=1.0, solida=False, tomba=0.0, no_chao=True):
    """Com `no_chao` falso, a altura é contada do caminho (o que pende ou sai da parede)."""
    x, y = no_mapa(eixo, lado)
    PECAS.append(dict(nome=nome, onde=(x, y, (chao(eixo, lado) if no_chao else altura(eixo)) + z), giro=giro + rumo(eixo), escala=escala, tomba=tomba, solida=solida))


def bloco(eixo, lado, z, tamanho, material="Pedra"):
    """Uma caixa de pedra, com a base a tantos cm do zero do mapa (e não do chão): a água é plana."""
    x, y = no_mapa(eixo, lado)
    BLOCOS.append(dict(onde=(x, y, z), giro=rumo(eixo), tamanho=tamanho, material=material))


def luz(eixo, lado, z, lumens, raio, cor):
    x, y = no_mapa(eixo, lado)
    LUZES.append(dict(onde=(x, y, altura(eixo) + z), lumens=lumens, kelvin=6500, raio=raio, fogo=False, sombra=False, cor=cor))


AZUL, VERDE = (0.22, 0.52, 1.0), (0.35, 1.0, 0.42)


def alma(eixo, lado, z, escala=1.0, lumens=700, raio=1100):
    """A única luz do lugar: quem morreu selando o poço."""
    peca("SM_Alma", eixo, lado, z, sorte.uniform(0, 360), escala, no_chao=False)
    luz(eixo, lado + 45, z + 60 * escala, lumens, raio, AZUL)


# ── A pedra toda: estalagmites ao pé da parede e na beira, ossos no caminho ────────────────────────────────
for k in range(95):
    eixo = -700 + 12000 * (k + sorte.random()) / 95
    lado = -(parede(eixo) - sorte.uniform(-60, 190))
    if fundo(eixo) > -100 and not 7450 < eixo < 8250:
        peca("SM_Estalagmite", eixo, lado, -15, sorte.uniform(0, 360), sorte.uniform(0.6, 1.9))
for k in range(60):
    eixo = -400 + 11200 * (k + sorte.random()) / 60
    lado = sorte.choice((-1, 1)) * sorte.uniform(495, 535)
    if chao(eixo, lado) > altura(eixo) - 20:
        peca("SM_Rochedo", eixo, lado, -8, sorte.uniform(0, 360), sorte.uniform(0.10, 0.26))
for eixo, lado, e in ((900, -520, 1.0), (1350, -600, 1.2), (1980, 470, 0.9), (2380, -470, 1.0), (5080, -500, 1.1), (5700, 460, 0.9), (6900, -500, 1.0), (8250, 470, 1.0)):
    peca("SM_Ossos", eixo, lado, 0, sorte.uniform(0, 360), e)

# ── 1. A garganta: a última luz verde, atrás ────────────────────────────────────────────────
luz(-700, -200, 420, 1500, 1700, VERDE)
alma(420, -640, 190, 0.8)
alma(1020, -620, 150, 0.9)

# ── 2. O túmulo aberto ────────────────────────────────────────────────────────────
peca("SM_Tumulo", 1700, -640, 0, 6)
peca("SM_Tumulo", 1290, -820, 0, -14)
peca("SM_Tumulo", 2090, -860, 0, 20)
alma(1700, -640, 175, 1.3, 1300, 1500)
alma(2080, -900, 260, 0.8)

# ── 3. A beira do abismo: os pilares de uma ponte que caiu, e almas subindo do fundo ──────────────────────────────────
for eixo, lado, z, e in ((2560, -1150, -900, 1.5), (2920, -1330, -760, 1.7), (3260, -1120, -960, 1.4)):
    peca("SM_PilarPartido", eixo, lado, z, sorte.uniform(0, 360), e, no_chao=False)
for eixo, lado, z, e in ((2480, -900, -240, 1.0), (2760, -1700, 80, 1.5), (3010, -780, -420, 0.9), (3180, -1950, 330, 1.7), (3380, -1250, -80, 1.1)):
    alma(eixo, lado, z, e, 1500, 1900)

# ── 4. A cisterna das quatro comportas ───────────────────────────────────────────────────
COMPORTAS = [3850, 4130, 4410, 4690]
AGUA = (3560, 5060, -125)                      # (de onde, até onde, a altura da água cheia): no caminho, até o joelho
LADO_DA_COMPORTA = -700
DESCE = 100                                    # cm da cheia à vazia
RODAS = [(eixo, -430) for eixo in COMPORTAS]   # a roda de ferro de cada comporta, à beira do caminho
PORTA = 5075                                   # a porta de ferro do fim, que segura a água
for k, eixo in enumerate(COMPORTAS):
    # Logo atrás da roda dela: de longe, na parede, não se via qual estava cheia.
    peca("SM_Comporta", eixo, LADO_DA_COMPORTA, -160, 0, 0.75, no_chao=False)
    alma(eixo + 140, -1330, 330, 0.7, 900, 1200)
alma(4270, -930, 60, 1.1, 1100, 1500)
luz(PORTA - 330, -330, 190, 900, 1000, AZUL)   # a porta de ferro, que sem isto some no escuro
for k in range(12):                            # a mureta do lado da câmera e, no fim, a represa até a parede: a água tem de parar em algum lugar
    bloco(3960 + 100 * k, 585, -290, (136, 46, 172))
for k in range(6):
    bloco(PORTA, -680 - 200 * k, -300, (60, 204, 205))

# ── 5. O lodo ─────────────────────────────────────────────────────────────────────────
alma(5350, -760, 170, 0.9)
alma(5820, -720, 210, 0.8)

# ── 6. A sala das correntes ──────────────────────────────────────────────────────────────────────
GRADES = (5500, 7900)                         # onde as grades sobem quando o cerco começa
for eixo, lado, e in ((6080, -590, 1.0), (6420, -700, 1.2), (6760, -600, 1.1), (7060, -690, 1.0)):
    peca("SM_CorrentePendurada", eixo, lado, 1000, sorte.uniform(0, 360), e, no_chao=False)
for eixo in (6250, 6950):
    peca("SM_PilarPartido", eixo, -760, -40, sorte.uniform(0, 360), 0.62)
alma(6400, -640, 260, 1.0, 1100, 1400)
alma(6990, -650, 200, 0.9, 1000, 1300)

# ── 7. Os rostos dos mestres do selo ─────────────────────────────────────────────────────────────────────────
for k, eixo in enumerate((7560, 7820, 8080)):
    peca("SM_RostoDoMestre", eixo, -parede(eixo) + 60, 60 + 30 * (k % 2), sorte.uniform(-6, 6), (1.0, 1.18, 0.95)[k], no_chao=False)
    luz(eixo + 60, -520, 90, 480, 900, AZUL)

# ── 8. A sala do selo ─────────────────────────────────────────────────────────────────────────────────
for eixo, lado, z, e in ((8900, -1500, -1100, 1.9), (8250, -1900, -900, 2.0), (10250, -1500, -1150, 1.9)):
    peca("SM_PilarPartido", eixo, lado, z, sorte.uniform(0, 360), e, no_chao=False)
peca("SM_Selo", 9450, -2250, -330, 0, 1.0, no_chao=False)
luz(9450, -1850, 120, 5200, 3000, AZUL)
for eixo, lado, z, e in ((8700, -950, -120, 1.0), (9150, -1150, 200, 1.3), (9950, -1150, 170, 1.3), (10400, -950, -90, 1.0)):
    alma(eixo, lado, z, e, 1300, 1700)

# Os pontos do caminho do diretor, um a cada metro e meio.
# ── As armadilhas: (id, eixo, lado, giro). O vão fica do lado de lá da beira que ele abre; quem cai volta em terra firme. ──────────────
# O abismo vai da beira até a parede do outro lado: (eixo, lado do meio, meia largura). Mais estreito, quem era jogado longe passava por fora
# da caixa e só parava no fim do mundo; o inimigo morria sem valer.
ABISMOS = [(eixo, -(beira(eixo) + 40 + parede(eixo)) / 2, (parede(eixo) - beira(eixo) - 40) / 2) for eixo in (2900, 9000, 9800)]
ARMADILHAS = [("espetos", 6420, -290, 0), ("espetos", 7000, 270, 0), ("correntes", 6080, -390, 0), ("correntes", 6760, -390, 0)]
NO_VAO = -160
KILLZ = -1500

# A parede invisível dos lados e das pontas. Diante dos vãos ela se abre: é por ali que se cai.
ABERTAS = [(eixo - 390, eixo + 390) for eixo, _, _ in ABISMOS]
for _e in range(-400, FIM + 50, 150):
    for _lado in (-1, 1):
        if _lado < 0 and any(a < _e + 150 and _e < b for a, b in ABERTAS):
            continue
        _d = min(BEIRA + 25, beira(_e) - 30, beira(_e + 150) - 30) if _lado < 0 else BEIRA + 25
        a, b = no_mapa(_e, _lado * _d), no_mapa(_e + 150, _lado * _d)
        BEIRAS.append(dict(onde=((a[0] + b[0]) / 2, (a[1] + b[1]) / 2, altura(_e) + 400), tamanho=(math.dist(a, b) + 40, 50, 1300),
                           giro=math.degrees(math.atan2(b[1] - a[1], b[0] - a[0]))))
for _e in (-400, FIM + 40):
    _x, _y = no_mapa(_e)
    BEIRAS.append(dict(onde=(_x, _y, altura(_e) + 400), tamanho=(50, 1060, 1300), giro=rumo(_e)))

# O chão do lado da câmera, que as almas da parede não alcançam.
for _e in range(200, FIM, 650):
    # Na sala do selo a parede fica longe: sem mais luz aqui, o Gigante era só um vulto.
    luz(_e, 330, 260 if _e > 8300 else 230, 1500 if _e > 8300 else 170, 1300 if _e > 8300 else 800, AZUL)

CAMINHO = [(*no_mapa(e_), altura(e_)) for e_ in [150.0 * k for k in range(int(FIM / 150) + 1)] + [float(FIM)]]


def fora_do_que_pode():
    """O que o docs/plantas-das-fases.md e o diretor não aceitam: ladeira, curva e arena torta."""
    erros = []
    for e_ in range(0, FIM, 50):
        ladeira = abs(math.degrees(math.atan2(altura(e_ + 50) - altura(e_), 50)))
        giro = abs(rumo(e_ + 50) - rumo(e_))
        if ladeira > 35 or giro and 50 / math.radians(giro) < 600:
            erros.append((e_, round(ladeira), round(giro, 1)))
    for centro in (6700, 9300):
        giros = [rumo(centro + d) for d in range(-1200, 1201, 50)]
        ladeira = max(abs(math.degrees(math.atan2(altura(centro + d + 50) - altura(centro + d), 50))) for d in range(-1200, 1200, 50))
        if max(giros) - min(giros) > 30 or ladeira > 8:
            erros.append(("arena", centro, round(max(giros) - min(giros)), round(ladeira, 1)))
    return erros


if __name__ == "__main__":
    print("[CISTERNA] %d peças, %d luzes; fora do que pode: %s" % (len(PECAS), len(LUZES), fora_do_que_pode() or "nada"))

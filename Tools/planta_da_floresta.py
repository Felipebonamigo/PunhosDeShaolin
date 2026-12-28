# PUNHOS DE SHAOLIN — a planta do Bambuzal da Névoa (fase 2, PC-83). Só dados, sem Unreal nem Blender: o Tools/blender/modelar-floresta.py faz
# daqui o terreno, o Tools/blender/ver-floresta.py mostra pela câmera do jogo e o Tools/montar-pc83.py põe no mapa.
# Medidas da Unreal, em cm. Tudo se põe por (eixo, lado), como na planta_do_caminho.py: a câmera fica à direita e o cenário, à esquerda.
#
#   0 a 24 m      o pé da escadaria: a trilha entra na mata, e três lobos comem um cervo no meio dela
#   24 a 38 m     o riacho raso que corta a trilha, com duas Sombras e um Arqueiro de guarda
#   38 a 54 m     a emboscada, e a árvore velha, tomada pela corrupção, que fecha a trilha com raízes
#   54 a 80 m     a encosta dos troncos: corre-se deles até quem os solta, o Bruto dos Troncos
#   80 a 98 m     o acampamento do clã, na baixada, e a Grão-Presa, que derruba as tendas
# (as lutas estão na Data/Ondas.csv e o desenho, no docs/caminho-vivo.md)
#   98 m          a boca da caverna, de onde se desce para a Cisterna
import bisect
import math
import random

from fundo_em_volta import cercar

sorte = random.Random(83)
FIM, ANTES, DEPOIS = 10085, -1600, 11400            # o caminho do diretor vai de 0 a FIM; o terreno, um pouco além dos dois lados
PASSO = 25
BEIRA = 480
INCLINACAO = -14.0
LUZ_DOS_LUTADORES = 3.0
# O rumo (graus) e a altura em cada ponto do caminho; no meio, reto e depois amaciado. A arena pede até 30 graus de giro e 8 de ladeira em 24 m.
RUMOS = [(ANTES, 0), (1300, 0), (3500, -25), (4100, -25), (8000, 19), (DEPOIS, 19)]
ALTURAS = [(ANTES, 0), (1400, 0), (2900, -120), (3500, -120), (6000, 70), (6700, 70), (8200, -100), (DEPOIS, -100)]
RIACHO, LARGO_DO_RIACHO, FUNDO_DO_RIACHO, AGUA = 3150, 170, 24, -9      # onde cruza, meia largura, quanto afunda e a flor d'água
# (início, fim, distância a mais, inclinação a mais, giro para a frente). O segundo mostra as três bocas da névoa de frente.
TRECHOS = [(-600, 900, 250, 4, 30), (1500, 2600, 450, 5, 82), (2600, 2850, 200, 3, 34), (3500, 4350, 300, 4, 28), (5100, 6100, 150, 2, 34), (6900, 7850, 350, 5, 30), (8900, 10400, 450, 5, 38)]
# (id, eixo, lado, giro): o giro é contado do rumo do caminho. O tronco rola da encosta para o lado da câmera.
# Os dois braseiros são os do acampamento: aqui só entra a caixa, encostada na beira da luta.
ARMADILHAS = [("estacas", 1820, -385, 180), ("raizes", 2700, 150, 0), ("raizes", 4050, -230, 40), ("estacas", 5230, -385, 180), ("troncos", 5850, 0, 90),
              ("troncos", 6250, 0, 90), ("troncos", 6830, 0, 90), ("estacas", 7420, -390, 180), ("raizes", 8435, -260, 20), ("braseiro", 8080, -430, 0), ("braseiro", 8790, -430, 0)]
# Quando cada tronco rola: (o quando, em que ponto do ciclo começa). Os da corrida roncam assim que ela começa; o do meio é do Bruto.
TRONCOS = {5850: ("NA_CORRIDA", 0.80), 6250: ("NA_CORRIDA", 0.62), 6830: ("NO_CHEFE_MENOR", 0.45)}
# As tendas que caem com a Grão-Presa: (eixo, lado, giro, escala, quando, espera em s, os fogos que ficam no chão da arena).
TENDAS = [(7780, -745, 8, 1.0, "FURIA_DO_CHEFE", 0.9, ((7860, -250),)), (8420, -745, -8, 1.1, "FURIA_DO_CHEFE", 0.1, ((8440, -170), (8330, -330))),
          (9060, -745, -14, 0.95, "CHEGADA_DO_CHEFE", 0.0, ((9130, -300),))]
# O que ainda não tem peça (PC-39, as armas; PC-61, as relíquias): o lugar já fica marcado aqui.
ARMAS = [("galhoNodoso", 2250, 260), ("jarroDeBarro", 7700, -330), ("bastaoDeTreino", 8900, 300)]
RELIQUIAS = [("diarioDoBatedor", 3450, -440), ("sementeVerde", 4750, -450)]


def _entre(pontos, x):
    k = max(1, min(len(pontos) - 1, bisect.bisect_right([p[0] for p in pontos], x)))
    (x0, v0), (x1, v1) = pontos[k - 1], pontos[k]
    return v0 + (v1 - v0) * max(0.0, min(1.0, (x - x0) / (x1 - x0)))


def macio(a, b, x):
    t = max(0.0, min(1.0, (x - a) / float(b - a)))
    return t * t * (3 - 2 * t)


def _media(pontos, x, janela):
    return sum(_entre(pontos, x + janela * k / 8.0) for k in range(-8, 9)) / 17.0


_EIXOS = list(range(ANTES, DEPOIS + PASSO, PASSO))
_RUMO = [_media(RUMOS, e, 250) for e in _EIXOS]
_ALTO = [_media(ALTURAS, e, 350) for e in _EIXOS]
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
    """A altura do caminho, sem o vão do riacho."""
    return _em(_ALTO, eixo)


rampa = altura


def no_mapa(eixo, lado=0.0):
    """(x, y) deste ponto do caminho."""
    r = math.radians(rumo(eixo))
    return _em([p[0] for p in _PONTOS], eixo) - lado * math.sin(r), _em([p[1] for p in _PONTOS], eixo) + lado * math.cos(r)


def _onda(a, b, n):
    """Um relevo barato e sempre igual, de -1 a 1."""
    return (math.sin(a / 137.0 + n) * math.cos(b / 171.0 - 1.7 * n) + 0.5 * math.sin(a / 61.0 - b / 83.0 + 2.3 * n)) / 1.5


def riacho(lado):
    """O eixo em que o meio do riacho passa, a este lado: ele cruza a trilha torto e serpenteia na mata."""
    return RIACHO + 0.22 * lado + 70 * math.sin(lado / 420.0)


def leito(eixo, lado):
    """1 no fundo do riacho, 0 fora dele."""
    return 1.0 - macio(LARGO_DO_RIACHO * 0.55, LARGO_DO_RIACHO * 1.5, abs(eixo - riacho(lado)) + 34 * _onda(eixo * 2.6, lado * 2.6, 6.0))


def chao(eixo, lado):
    """A altura do terreno: liso na trilha, com barranco e morro à esquerda e uma queda baixa do lado da câmera."""
    z = altura(eixo)
    fora = macio(500, 760, abs(lado))
    z += 1.4 * _onda(eixo * 3.1, lado * 3.1, 1.0) * (1 - fora)
    if lado < 0:
        encosta = macio(5350, 5750, eixo) * (1 - macio(7050, 7500, eixo))           # de onde os troncos descem
        z += fora * (28 + 18 * _onda(eixo, lado, 2.0)) + macio(700, 2300, -lado) * (190 + 90 * _onda(eixo / 2.0, lado / 2.0, 3.0))
        z += encosta * macio(505, 1150, -lado) * 190
        z -= macio(8900, 9600, eixo) * macio(520, 1500, -lado) * 60                  # perto da caverna, abre
    else:
        z -= macio(520, 1300, lado) * (70 + 20 * _onda(eixo, lado, 4.0))
    molha = leito(eixo, lado)
    if molha > 0:
        z += molha * ((altura(RIACHO) - FUNDO_DO_RIACHO - 0.02 * lado * (lado < -500) + 3 * _onda(eixo * 5, lado * 5, 5.0)) - z)
    return z


PECAS, BLOCOS, LUZES, FOGOS, BEIRAS = [], [], [], [], []


def peca(nome, eixo, lado, z=0.0, giro=0.0, escala=1.0, solida=False, tomba=0.0):
    x, y = no_mapa(eixo, lado)
    PECAS.append(dict(nome=nome, onde=(x, y, chao(eixo, lado) + z), giro=giro + rumo(eixo), escala=escala, tomba=tomba, solida=solida))


def bloco(eixo, lado, z, tamanho, material, giro=0.0):
    """O zero é o meio da base; o X do tamanho vai ao longo do caminho."""
    x, y = no_mapa(eixo, lado)
    BLOCOS.append(dict(onde=(x, y, altura(eixo) + z), tamanho=tamanho, material=material, giro=giro + rumo(eixo)))


def luz(eixo, lado, z, lumens, kelvin, raio, fogo=False, sombra=False, cor=None):
    x, y = no_mapa(eixo, lado)
    LUZES.append(dict(onde=(x, y, chao(eixo, lado) + z), lumens=lumens, kelvin=kelvin, raio=raio, fogo=fogo, sombra=sombra, cor=cor))


def braseiro(eixo, lado, sombra=True):
    peca("SM_Braseiro", eixo, lado, 0, sorte.uniform(0, 360))
    x, y = no_mapa(eixo, lado)
    FOGOS.append((x, y, chao(eixo, lado) + 92, 1.0))
    luz(eixo, lado + 12, 150, 750, 2100, 1500, fogo=True, sombra=sombra)


def pedra_acesa(eixo, lado, tomba=0.0):
    peca("SM_LanternaDePedra", eixo, lado, 0, sorte.uniform(-25, 25), tomba=tomba)
    if not tomba:
        luz(eixo, lado + 26, 120, 170, 2400, 650, fogo=True)


VERDE, AZUL = (0.35, 1.0, 0.42), (0.30, 0.55, 1.0)

# ── A mata inteira: bambu atrás, aberto nas clareiras; do lado da câmera, só capim e pedra baixa ─────────────────────────
CLAREIRAS = [(3150, 260, 900), (4600, 520, 1050), (6050, 480, 1400), (6830, 420, 1500), (8250, 900, 1250), (10250, 700, 1500)]      # (eixo, meio comprimento, até que lado)


def na_clareira(eixo, lado):
    return any(abs(eixo - e_) < meio and -lado < fundo for e_, meio, fundo in CLAREIRAS)


for k in range(520):
    eixo = -900 + 12000 * (k + sorte.random()) / 520
    lado = -(590 + 2000 * sorte.random() ** 1.35)
    if not na_clareira(eixo, lado) and leito(eixo, lado) < 0.2:
        peca("SM_Bambu", eixo, lado, -6, sorte.uniform(0, 360), sorte.uniform(0.95, 1.65))
for k in range(330):
    eixo, longe = -600 + 11400 * (k + sorte.random()) / 330, sorte.choice((-1, -1, -1, 1))
    lado = longe * sorte.uniform(430, 1050)
    if leito(eixo, lado) < 0.6:
        peca("SM_Capim", eixo, lado, -2, sorte.uniform(0, 360), sorte.uniform(0.6, 1.6))
for k in range(70):
    eixo = -500 + 11000 * (k + sorte.random()) / 70
    peca("SM_Rochedo", eixo, sorte.choice((-1, -1, 1)) * sorte.uniform(500, 760), -8, sorte.uniform(0, 360), sorte.uniform(0.12, 0.36))
for k in range(15):                                                       # as pedras maiores, entre o bambu e a trilha
    eixo = 500 + 9000 * (k + 0.2 + 0.6 * sorte.random()) / 15
    if not na_clareira(eixo, -650) and leito(eixo, -650) < 0.2:
        peca("SM_Rochedo", eixo, -sorte.uniform(640, 800), -14, sorte.uniform(0, 360), sorte.uniform(0.9, 1.9))
for k in range(9):                                                        # bambu quebrado pela passagem do clã e dos bichos
    eixo = 1500 + 8000 * (k + sorte.random()) / 9
    if leito(eixo, -620) < 0.2:
        peca("SM_BambuCaido", eixo, -sorte.uniform(600, 700), 0, sorte.uniform(-40, 40), sorte.uniform(0.9, 1.2))

# ── 1. O pé da escadaria: as duas últimas lanternas do templo, e uma no chão ────────────────────────────────────────────
for k in range(9):                                                        # a escada por onde se veio, atrás de quem começa
    bloco(-520 - 100 * k, 0, 15 * k - 45, (108, 1160, 61), "Pedra")
    for lado in (-388, 0, 388):
        x, y = no_mapa(-520 - 100 * k, lado)
        PECAS.append(dict(nome="SM_Lajes", onde=(x, y, altura(0) + 15 * k + 16), giro=sorte.choice((0, 180)), escala=0.97, tomba=0.0, solida=False))
pedra_acesa(-380, -545)
pedra_acesa(560, -560)
pedra_acesa(1180, -650, tomba=78)
peca("SM_Cervo", 1413, 0, 0, 24)                                          # o que os lobos comem
for eixo, lado in ((300, -1250), (1250, -1400), (2150, -1150)):
    luz(eixo, lado, 100, 800, 6500, 1700, cor=VERDE)

# ── 2. O riacho ────────────────────────────────────────────────────────────
for k in range(34):
    lado = sorte.choice((-1, -1, 1)) * sorte.uniform(500, 1500)
    peca("SM_Rochedo", riacho(lado) + sorte.choice((-1, 1)) * sorte.uniform(110, 260), lado, -10, sorte.uniform(0, 360), sorte.uniform(0.18, 0.7))
peca("SM_Rochedo", riacho(-900) - 230, -900, -20, 30, 1.8)
peca("SM_Rochedo", riacho(-1050) + 270, -1050, -20, 200, 2.3)
luz(riacho(-1150), -1150, 120, 1500, 6500, 1900, cor=VERDE)
luz(riacho(-420) - 60, -520, 210, 260, 6500, 900, cor=VERDE)
pedra_acesa(2560, -560)

# ── 3. A árvore velha, tomada pela corrupção ───────────────────────────────────────────────
peca("SM_ArvoreVelha", 4600, -930, -12, 12, 1.15)
peca("SM_ArvoreVelha", 5480, -1700, -12, 150, 0.9)
peca("SM_ArvoreVelha", 1850, -1750, -12, 80, 0.95)
luz(4600, -640, 190, 1300, 6500, 1300, cor=VERDE)
luz(4350, -1350, 160, 900, 6500, 1700, cor=VERDE)
luz(5480, -1400, 200, 800, 6500, 1500, cor=VERDE)
pedra_acesa(3850, -560)
pedra_acesa(5600, -560)

# ── 4. A encosta dos troncos ─────────────────────────────────────────────────────
for onde_ in TRONCOS:
    for n, (lado, z) in enumerate(((-1010, 34), (-1130, 34), (-1070, 98))):   # a pilha de onde eles se soltam
        peca("SM_Tronco", onde_, lado, z, 0, 1.0)
luz(6050, -1300, 260, 900, 6500, 1700, cor=VERDE)
for d in (-330, 330):
    peca("SM_Rochedo", 6830 + d, -700, -14, sorte.uniform(0, 360), 1.3)
luz(6830, -1450, 260, 900, 6500, 1700, cor=VERDE)
luz(6830, -560, 260, 330, 2700, 900)
pedra_acesa(6320, -560)

# ── 5. O acampamento do clã, na baixada ────────────────────────────────────────────────
braseiro(8080, -600)
braseiro(8790, -590)
peca("SM_Tambor", 8290, -640, 0, 15)
peca("SM_SuporteDeArmas", 7500, -640, 0, -8)
for eixo, lado in ((7650, -700), (9180, -640)):
    peca("SM_Mastro", eixo, lado)
    peca("SM_Estandarte", eixo + 6, lado + 6, 434)
for eixo, lado, nome in ((8010, -720, "SM_VasoGrande"), (8150, -740, "SM_Vaso"), (8900, -700, "SM_Vaso"), (8640, -700, "SM_VasoGrande")):
    peca(nome, eixo, lado, 0, sorte.uniform(0, 360))
luz(8420, -1500, 160, 900, 6500, 1700, cor=VERDE)

# ── 6. A boca da caverna: a luz azul das almas sobe lá de dentro ───────────────────────────────────────────
for eixo, lado, z, e in ((10290, -800, -20, 3.4), (10420, 640, -160, 3.0), (10620, -330, 430, 3.0), (10620, 330, 410, 2.8), (10800, -760, 120, 4.0),
                         (10700, 700, -40, 3.8), (10150, -1050, -20, 2.6), (10980, 0, 640, 4.4), (11200, -620, 0, 3.6), (11200, 640, 0, 3.6)):
    peca("SM_Rochedo", eixo, lado, z, sorte.uniform(0, 360), e)
luz(11050, 0, 120, 1500, 9000, 1300, cor=AZUL)
luz(10450, 0, 160, 380, 9000, 900, cor=AZUL)
pedra_acesa(9620, -560)
pedra_acesa(9950, -430)

# ── O caminho da névoa (PC-101): três bocas de trilha numa trave de madeira, com uma lanterna em cada. O ator é o PDSCaminhoDaNevoa. ──
NEVOA, BOCA = 2350, 337
for _k in range(4):
    _l = (_k - 1.5) * BOCA
    bloco(NEVOA, _l, -20, (15, 15, 345), "Madeira")
    if _k in (1, 2):                                                      # a moita que separa uma boca da outra
        for _d, _e in ((40, 0.34), (135, 0.42), (240, 0.36)):
            peca("SM_Rochedo", NEVOA + _d, _l, -10, 73 * _d + 120 * _k, _e)
        for _d in (70, 190):
            peca("SM_Capim", NEVOA + _d, _l + 22, 0, 40 * _d, 1.3)
bloco(NEVOA, 0, 325, (17, 3 * BOCA + 90, 19), "Madeira")

# ── A mata do lado de cá (PC-100): a câmera do passeio olha para a frente e vê os dois lados. Fica atrás de onde a câmera anda, e some
# perto das arenas, em que ela recua e olha de lado. Sorteio próprio, para não mexer no que já está plantado. ───────────────────
ARENAS = (4600, 6750, 9150)
_perto = random.Random(100)
for k in range(300):
    eixo, lado = -700 + 11600 * (k + _perto.random()) / 300, 1180 + 560 * _perto.random()
    if all(abs(eixo - a) > 1500 for a in ARENAS) and leito(eixo, lado) < 0.2:
        peca("SM_Bambu", eixo, lado, -6, _perto.uniform(0, 360), _perto.uniform(1.0, 1.6))
for k in range(26):
    eixo, lado = -500 + 11000 * (k + _perto.random()) / 26, _perto.uniform(1080, 1300)
    if all(abs(eixo - a) > 1500 for a in ARENAS):
        peca("SM_Rochedo", eixo, lado, -16, _perto.uniform(0, 360), _perto.uniform(0.7, 1.7))

# ── As beiras da luta, invisíveis, dos dois lados do caminho ─────────────────────────────────────
for _e in range(-450, FIM, 300):
    for _lado in (-1, 1):
        a, b = no_mapa(_e, _lado * (BEIRA + 25)), no_mapa(_e + 300, _lado * (BEIRA + 25))
        BEIRAS.append(dict(onde=((a[0] + b[0]) / 2, (a[1] + b[1]) / 2, altura(_e) + 400), tamanho=(math.dist(a, b) + 60, 50, 1300),
                           giro=math.degrees(math.atan2(b[1] - a[1], b[0] - a[0]))))
for _e in (-400, FIM + 40):
    x, y = no_mapa(_e)
    BEIRAS.append(dict(onde=(x, y, altura(_e) + 400), tamanho=(50, 1060, 1300), giro=rumo(_e)))

# O fundo do pátio: a noite e a serra mais longe, por cima da mata.
# Fecha os quatro lados: a passagem do Pátio para cá (PC-100) usa este mesmo fundo, e nela a câmera dá a volta.
FUNDO = cercar((("T_Noite", -68900, 16600, 96000, 1), ("T_Serra_0", -58900, 7500, 70000, 2), ("T_Serra_1", -33900, 2200, 42000, 2),
                ("T_Serra_2", -18900, 400, 24000, 2)), 4800, (0, 1, 2, 3))

# Os pontos do caminho do diretor, um a cada metro e meio.
CAMINHO = [(*no_mapa(e_), altura(e_)) for e_ in [150.0 * k for k in range(int(FIM / 150) + 1)] + [float(FIM)]]

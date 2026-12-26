# PUNHOS DE SHAOLIN — a planta da prova do caminho contínuo (PC-99): o fim do pátio, a descida em curva e o começo do bambuzal. Só dados,
# sem Unreal nem Blender: o Tools/blender/ver-caminho.py mostra pela câmera do jogo, e o Tools/montar-pc99.py põe no mapa.
# Medidas da Unreal, em cm. Tudo se põe por (eixo, lado), como o diretor da fase mede: eixo é quanto se andou no caminho e lado, para a
# direita dele. A câmera fica à direita; o cenário, à esquerda (lado negativo).
import math
import random

sorte = random.Random(99)
RETA, RAIO = 3500, 1900                     # o pátio; e a curva de 90 graus para a esquerda, que é a descida
ARCO = RAIO * math.pi / 2
FIM = 10085                                  # o fim do bambuzal; a fase (Data/Fases.csv, a 20) mede 10000
PORTAO = 3200                               # a onda do pátio entra até 2800: mais perto, nascia gente no telhado dele
DEGRAUS, PISO, SUBIDA, PRIMEIRO = 26, 100, 15, 3700         # de 3700 a 6300: 390 cm abaixo do pátio
BAIXO = -DEGRAUS * SUBIDA
CORTE = 5100                                # daqui em diante, tudo é do mapa que carrega durante o puzzle
BEIRA = 480
INCLINACAO = -14.0
LUZ_DOS_LUTADORES = 3.2
# (início, fim, distância a mais, inclinação a mais, giro para a frente)
TRECHOS = [(-600, 1400, 400, 6, 0), (2000, 3050, 350, 5, 38), (3800, 6400, 500, 3, 35), (6600, 10000, 150, 2, 0)]
# (nota, eixo, escala, altura do gancho): fora de ordem no muro, e o tamanho já diz qual é o grave.
SINOS = [(2, 1830, 0.50, 205), (0, 2330, 1.0, 262), (1, 2830, 0.72, 232)]
LADO_DO_SINO = -420


def altura(eixo):
    """O chão em que se pisa, de degrau em degrau."""
    if eixo < PRIMEIRO:
        return 0.0
    return -float(SUBIDA) * min(DEGRAUS, int((eixo - PRIMEIRO) // PISO) + 1)


def rampa(eixo):
    """O caminho do diretor: a mesma descida, lisa."""
    return BAIXO * min(1.0, max(0.0, (eixo - PRIMEIRO) / float(DEGRAUS * PISO)))


def rumo(eixo):
    return -90.0 * min(1.0, max(0.0, (eixo - RETA) / ARCO))


def no_mapa(eixo, lado=0.0):
    """(x, y) deste ponto do caminho."""
    if eixo <= RETA:
        return float(eixo), float(lado)
    a = min(math.pi / 2, (eixo - RETA) / RAIO)
    r = RAIO + lado
    x, y = RETA + r * math.sin(a), -RAIO + r * math.cos(a)
    return x, y - max(0.0, eixo - RETA - ARCO)


class Lugar:
    """O que vai num mapa."""
    def __init__(self):
        self.PECAS, self.BLOCOS, self.LUZES, self.FOGOS, self.BEIRAS = [], [], [], [], []


PATIO, BAMBUZAL = Lugar(), Lugar()


def de(eixo):
    return PATIO if eixo < CORTE else BAMBUZAL


def peca(nome, eixo, lado, z=0.0, giro=0.0, escala=1.0, solida=False, chao=None):
    x, y = no_mapa(eixo, lado)
    de(eixo).PECAS.append(dict(nome=nome, onde=(x, y, (altura(eixo) if chao is None else chao) + z), giro=giro + rumo(eixo), escala=escala,
                               tomba=0.0, solida=solida))


def bloco(eixo, lado, z, tamanho, material, giro=0.0, chao=None, lugar=None):
    """O zero é o meio da base; o X do tamanho vai ao longo do caminho."""
    x, y = no_mapa(eixo, lado)
    (lugar or de(eixo)).BLOCOS.append(dict(onde=(x, y, (altura(eixo) if chao is None else chao) + z), tamanho=tamanho, material=material,
                                           giro=giro + rumo(eixo)))


def luz(eixo, lado, z, lumens, kelvin, raio, fogo=False, sombra=False, cor=None):
    x, y = no_mapa(eixo, lado)
    de(eixo).LUZES.append(dict(onde=(x, y, altura(eixo) + z), lumens=lumens, kelvin=kelvin, raio=raio, fogo=fogo, sombra=sombra, cor=cor))


def braseiro(eixo, lado):
    peca("SM_Braseiro", eixo, lado, 0, sorte.uniform(0, 360))
    x, y = no_mapa(eixo, lado)
    de(eixo).FOGOS.append((x, y, altura(eixo) + 92, 1.0))
    luz(eixo, lado + 12, 150, 750, 2100, 1500, fogo=True, sombra=True)


def pedra_acesa(eixo, lado):
    peca("SM_LanternaDePedra", eixo, lado)
    luz(eixo, lado + 26, 120, 170, 2400, 650, fogo=True)


def poste(eixo, lado):
    peca("SM_Poste", eixo, lado)
    for d in (-80, 80):
        peca("SM_LanternaDoFestival", eixo + d, lado, 288, sorte.uniform(0, 360))
    luz(eixo, lado + 30, 240, 420, 2600, 1100, fogo=True)


def muro(e0, e1, lado, alto=310):
    bloco((e0 + e1) / 2, lado, 0, (e1 - e0, 44, alto), "Reboco")
    bloco((e0 + e1) / 2, lado + 26, 0, (e1 - e0, 14, 70), "Pedra")
    quantas = max(1, round((e1 - e0) / 200))
    for k in range(quantas):
        peca("SM_CapaDoMuro", e0 + (e1 - e0) / quantas * (k + 0.5), lado, alto + 12)


# ── 1. O fim do pátio (0 a 37 m) ────────────────────────────────────────────────
for i in range(-3, 8):
    for j in range(8):          # para o lado da câmera, até onde ela enxerga recuada para quatro
        peca("SM_Lajes", 200 + 400 * i, -600 + 400 * j, 0, sorte.choice((0, 90, 180, 270)))
bloco(1000, 500, -45, (4400, 4200, 32), "Terra")
muro(-1200, PORTAO, -640)
bloco(PORTAO, -590, 0, (44, 150, 310), "Reboco")                             # do muro ao portão
poste(300, -560)
poste(1420, -560)
braseiro(820, -560)
pedra_acesa(3060, -560)
for eixo, lado, nome in ((90, -560, "SM_VasoGrande"), (520, -570, "SM_Vaso"), (1010, -560, "SM_BonecoDeTreino")):
    peca(nome, eixo, lado, 0, sorte.uniform(-20, 20))
for eixo, lado, e in ((-820, -420, 1.5), (-900, 60, 1.9), (-780, 420, 1.2)):      # a ponta de onde se vem
    peca("SM_Rochedo", eixo, lado, 0, sorte.uniform(0, 360), e)
for eixo, lado in ((-760, -560), (-900, -180), (-980, 260)):
    peca("SM_Bambu", eixo, lado, 0, sorte.uniform(0, 360))
for eixo, lado in ((150, -900), (700, -980), (1500, -920), (2150, -1000), (2600, -900), (3100, -960)):       # por cima do muro
    peca("SM_Bambu", eixo, lado, 0, sorte.uniform(0, 360), 1.25)
# A trave de cada sino, encostada no muro.
for nota, eixo, escala, alto in SINOS:
    for d in (-1, 1):
        bloco(eixo + d * (80 * escala + 14), LADO_DO_SINO - 75, 0, (16, 16, alto + 26), "Laca")
    bloco(eixo, LADO_DO_SINO - 75, alto + 26, (170 * escala + 90, 20, 18), "Laca")
    bloco(eixo, LADO_DO_SINO - 37, alto + 6, (14, 90, 14), "Laca")              # o braço que o traz para perto de quem luta
    luz(eixo, LADO_DO_SINO + 120, 300, 120, 2600, 520)
peca("SM_PortaoVazado", PORTAO, 0, 0, 90, 1.3)
luz(2940, 140, 400, 520, 2700, 950)                                          # o portão é o que se procura: não pode ficar no escuro

# ── 2. A descida em curva (37 a 63 m) ──────────────────────────────────────────────
# O patamar entre o portão e o primeiro degrau, até a curva abrir.
bloco(3410, 0, -45, (560, 1400, 40), "Pedra", giro=0)
for eixo, z in ((3300, 0), (3510, -1.5)):
    for lado in (-600, -200, 200, 600):
        peca("SM_Lajes", eixo, lado, z, sorte.choice((0, 90, 180, 270)), solida=True)
for k in range(DEGRAUS + 1):
    # Cada degrau é uma laje comprida que passa por baixo da anterior: na beira de fora da curva não sobra vão.
    eixo = PRIMEIRO + PISO * (k + 0.5)
    chao = -SUBIDA * min(k + 1, DEGRAUS)
    fundo = 400 if k < DEGRAUS else 300
    bloco(eixo - (fundo - PISO) / 2 * 0.72, 0, -66, (fundo * 0.8, 1160, 61), "Pedra", chao=chao)
    for lado in (-388, 0, 388):     # as lajes do pátio, com a beira na ponta do degrau; o resto entra debaixo do de cima
        peca("SM_Lajes", eixo + 58 - 194, lado, 0, sorte.choice((0, 90, 180, 270)), 0.97, True, chao=chao)
    if k % 2 == 0:          # a guia de pedra da beira de cá
        bloco(eixo + 40, 610, -60, (270, 46, 96), "Pedra", chao=chao)
    # A encosta dos dois lados, mais baixa que a escada; à esquerda ela cai para o vale.
    bloco(eixo - 60, -1200, -190, (330, 1300, 150), "Terra", chao=chao)
    bloco(eixo - 60, 1150, -170, (420, 1200, 130), "Terra", chao=chao)
    if k % 2:
        for lado in (-1180, -800, 830, 1220):
            peca("SM_ChaoDaMata", eixo - 60, lado, -39, sorte.choice((0, 90, 180, 270)), 1.05, chao=chao)
for k, eixo in enumerate(range(3850, 6400, 420)):
    pedra_acesa(eixo, -545)
    if k % 2:
        peca("SM_Rochedo", eixo + 170, -760, -60, sorte.uniform(0, 360), sorte.uniform(0.9, 1.5))
for k in range(46):                                                          # a mata que engrossa conforme se desce
    eixo = 3800 + 2600 * (k + sorte.random()) / 46
    peca("SM_Bambu", eixo, -sorte.uniform(680, 1500), -60, sorte.uniform(0, 360), sorte.uniform(0.95, 1.35))
for eixo, lado, e in ((4000, -1250, 2.0), (4700, -1400, 2.4), (5400, -1300, 2.2), (6000, -1150, 1.8)):
    peca("SM_Rochedo", eixo, lado, -80, sorte.uniform(0, 360), e)

# ── 3. O começo do bambuzal (63 a 100 m) ─────────────────────────────────────────────
bloco(8350, -700, -40, (4300, 5200, 40), "Terra", chao=BAIXO)
for k in range(8):                                                           # a terra que recebe o pé da escada, dentro da curva
    bloco(5950 + 60 * k, 0, -44 - k, (900, 3000, 40), "Terra", chao=BAIXO)
for i in range(10):
    for j in range(7):
        peca("SM_ChaoDaMata", 6490 + 400 * i, -1500 + 400 * j, 0.5, sorte.choice((0, 90, 180, 270)), chao=BAIXO)
for k in range(150):                                                         # o capim, mais junto do bambu que da luta
    longe = sorte.choice((-1, -1, -1, 1))
    peca("SM_Capim", 6450 + 3550 * (k + sorte.random()) / 150, longe * sorte.uniform(400, 1000), 0, sorte.uniform(0, 360), sorte.uniform(0.6, 1.5))
for k in range(26):                                                          # pedra miúda na beira da trilha
    peca("SM_Rochedo", 6450 + 3500 * (k + sorte.random()) / 26, sorte.choice((-1, -1, 1)) * sorte.uniform(400, 640), -8, sorte.uniform(0, 360), sorte.uniform(0.12, 0.34))
for k in range(150):
    eixo = 6450 + 3500 * (k + sorte.random()) / 150
    peca("SM_Bambu", eixo, -(560 + 1900 * sorte.random() ** 1.5), 0, sorte.uniform(0, 360), sorte.uniform(0.95, 1.5))
for k in range(44):                                                          # a ponta do trecho, fechada
    peca("SM_Bambu", 10060 + 420 * sorte.random(), -1500 + 2600 * (k + sorte.random()) / 44, 0, sorte.uniform(0, 360), sorte.uniform(1.1, 1.5))
for eixo, lado, e in ((6750, -620, 1.3), (7700, -700, 1.7), (8550, -640, 1.2), (9400, -760, 1.9), (10100, -300, 1.6), (10140, 260, 1.5)):
    peca("SM_Rochedo", eixo, lado, -10, sorte.uniform(0, 360), e)
for eixo in (6950, 8150, 9250):
    pedra_acesa(eixo, -540)
VERDE = (0.35, 1.0, 0.42)                                                    # a corrupção, no fundo da mata
for eixo, lado in ((7200, -1150), (8400, -1350), (9500, -1000)):
    luz(eixo, lado, 90, 900, 6500, 1700, cor=VERDE)

# ── As beiras da luta, invisíveis, dos dois lados do caminho ─────────────────────────────────────
_e = -300
while _e < FIM:
    _p = 150 if RETA - 150 < _e < RETA + ARCO else 600
    for lado in (-1, 1):
        a, b = no_mapa(_e, lado * (BEIRA + 25)), no_mapa(_e + _p, lado * (BEIRA + 25))
        de(_e).BEIRAS.append(dict(onde=((a[0] + b[0]) / 2, (a[1] + b[1]) / 2, altura(_e + _p) + 400),
                                  tamanho=(math.dist(a, b) + 60, 50, 1300), giro=math.degrees(math.atan2(b[1] - a[1], b[0] - a[0]))))
    _e += _p
for _e in (-300, FIM - 60):
    x, y = no_mapa(_e)
    de(_e).BEIRAS.append(dict(onde=(x, y, altura(_e) + 400), tamanho=(50, 1060, 1300), giro=rumo(_e)))

# O fundo do pátio e da descida: só as serras de longe, que as de perto ficariam no meio da mata.
FUNDO = [dict(nome="T_Noite", x=3800, y=-68900, topo=16600, largura=140000, repete=96000)]
for _n, (_y, _topo, _largura, _repete) in enumerate(((-58900, 7500, 120000, 70000), (-33900, 2200, 84000, 42000), (-18900, 400, 56000, 24000))):
    FUNDO.append(dict(nome="T_Serra_%d" % _n, x=5000, y=_y, topo=_topo, largura=_largura, repete=_repete))

# Os pontos do caminho do diretor, um a cada metro e meio.
CAMINHO = [(*no_mapa(e_), rampa(e_)) for e_ in [150.0 * k for k in range(int(FIM / 150) + 1)] + [float(FIM)]]

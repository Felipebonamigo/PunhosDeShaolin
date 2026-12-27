# PUNHOS DE SHAOLIN — a planta da Torre do Feiticeiro (fase 4, PC-85), no ritmo do docs/caminho-vivo.md. Só dados, sem Unreal nem Blender: o
# Tools/blender/modelar-torre.py faz daqui o penhasco, a ponte e a torre, e o Tools/blender/ver-torre.py mostra pela câmera do jogo.
# Medidas da Unreal, em cm, por (eixo, lado): a câmera fica à direita e o cenário, à esquerda (lado negativo).
#
#   0 a 10 m      a saída do poço, no penhasco: a torre aparece inteira num clarão
#   10 a 20 m     os dois Guardas da Torre de sentinela
#   20 a 35 m     a ponte, com metade caída no mar de nuvens
#   35 a 46 m     o terraço e a porta dos quatro selos (o puzzle)
#   46 a 70 m     a galeria dos vitrais, que a porta fecha de novo
#   70 a 78 m     a escada em curva
#   78 a 101 m    o terraço do ritual, no alto: o Feiticeiro
import math
import random

from trilho import Trilho, macio, onda

sorte = random.Random(85)
FIM, ANTES, DEPOIS = 10230, -1600, 10830
BEIRA, INCLINACAO, LUZ_DOS_LUTADORES, LUA = 480, -14.0, 5.5, 0.8
RUMOS = [(ANTES, 8), (900, 8), (2000, 24), (3500, 24), (4700, 14), (7050, -12), (7750, -26), (9000, -40), (DEPOIS, -40)]
ALTURAS = [(ANTES, -230), (-200, -60), (900, 0), (2000, 40), (3450, 60), (4300, 110), (7140, 110), (7690, 440), (DEPOIS, 440)]
PENHASCO, PORTA, ESCADA, TERRACO = 2080, 4560, 7060, 7700      # onde cada pedaço começa (o penhasco: onde acaba)
# (início, fim, distância a mais, inclinação a mais, giro para a frente)
TRECHOS = [(-600, 1100, 350, 6, 30), (2100, 3500, 450, 3, 26), (3700, 4560, 200, 2, 34), (7000, 7800, 350, 6, 30), (7900, 10400, 500, 4, 26)]
TETO_DO_GIRO = {}

_trilho = Trilho(ANTES, DEPOIS, RUMOS, ALTURAS, 110)
rumo, altura, no_mapa = _trilho.rumo, _trilho.altura, _trilho.no_mapa
rampa = altura
DIREITA = 560


def beira(eixo):
    """Até que distância, à esquerda, há piso."""
    if eixo < PENHASCO:
        return 545 + 25 * onda(eixo * 2.3, 0, 3.0)
    if eixo < 3480:
        # A ponte: a metade de lá caiu, e no meio falta mais um pedaço.
        falta = macio(2230, 2330, eixo) * (1 - macio(3260, 3360, eixo))
        morde = macio(2540, 2640, eixo) * (1 - macio(3020, 3120, eixo))
        return 560 - falta * 270 - morde * 170 + falta * 26 * onda(eixo * 4.7, 0, 5.0)
    return 560


def chao(eixo, lado):
    z = altura(eixo)
    if eixo < PENHASCO:
        z += 1.2 * onda(eixo * 3.1, lado * 3.1, 1.0)
        if lado >= 0:
            return z - macio(545, 760, lado) * (700 + 60 * onda(eixo, lado, 4.0))
        d, b = -lado, beira(eixo)
        # Primeiro a encosta de onde se sai; depois ela acaba, e do lado de lá só há nuvens.
        encosta = 1 - macio(700, 1150, eixo)
        sobe = macio(b + 60, b + 520, d) * (820 + 160 * onda(eixo * 1.4, lado * 1.4, 7.0))
        cai = -macio(b, b + 160, d) * (1100 + 0.9 * (d - b))
        return z + sobe * encosta + cai * (1 - encosta)
    return z if -beira(eixo) <= lado <= DIREITA else z - 3000


PECAS, BLOCOS, LUZES, FOGOS, FUNDO, BEIRAS = [], [], [], [], [], []


def peca(nome, eixo, lado, z=0.0, giro=0.0, escala=1.0, solida=False, tomba=0.0, no_chao=False):
    """A altura é contada do caminho; com `no_chao`, do chão daquele ponto."""
    x, y = no_mapa(eixo, lado)
    PECAS.append(dict(nome=nome, onde=(x, y, (chao(eixo, lado) if no_chao else altura(eixo)) + z), giro=giro + rumo(eixo), escala=escala, tomba=tomba, solida=solida))


def luz(eixo, lado, z, lumens, raio, cor, fogo=False):
    x, y = no_mapa(eixo, lado)
    LUZES.append(dict(onde=(x, y, altura(eixo) + z), lumens=lumens, kelvin=1900 if fogo else 6500, raio=raio, fogo=fogo, sombra=False, cor=None if fogo else cor))


ROXO, VERDE, AZUL = (0.42, 0.40, 1.0), (0.18, 1.0, 0.36), (0.55, 0.72, 1.0)
VIDROS = ((1.0, 0.55, 0.15), (0.95, 0.12, 0.14), (0.25, 0.45, 1.0), (0.2, 0.9, 0.5))


def braseiro(eixo, lado, z=0.0, e=1.0):
    """O fogo da guarda, abrigado do vento."""
    peca("SM_Braseiro", eixo, lado, z, sorte.uniform(0, 360), e, solida=True)
    x, y = no_mapa(eixo, lado)
    FOGOS.append((x, y, altura(eixo) + z + 92 * e, e))
    luz(eixo, lado, z + 150 * e, 5200, 1100, None, True)


# ── O que está em volta: o mar de nuvens é do ator da tempestade; daqui saem os picos que o furam ─────────────────────────────────
for eixo, lado, z, e in ((900, -6200, -2500, 1.5), (3000, -7800, -2700, 2.0), (4300, -5600, -2600, 1.1), (7600, -7600, -2700, 1.8), (9300, -6400, -2700, 1.3), (10900, -5200, -2700, 1.6),
                         (12500, -3000, -2700, 1.9)):
    x, y = no_mapa(min(eixo, DEPOIS), lado)
    PECAS.append(dict(nome="SM_Pico", onde=(x + max(0, eixo - DEPOIS), y, z), giro=sorte.uniform(0, 360), escala=e, tomba=0.0, solida=False))

# ── 1. A saída do poço ────────────────────────────────────────────────────────────
for k in range(26):
    eixo, lado = -500 + 2500 * (k + sorte.random()) / 26, sorte.choice((-1, 1)) * sorte.uniform(495, 540)
    peca("SM_Rochedo", eixo, lado, -8, sorte.uniform(0, 360), sorte.uniform(0.14, 0.42), no_chao=True)
luz(-420, -260, 150, 1500, 1200, (0.22, 0.52, 1.0))       # a última luz das almas, lá embaixo
luz(500, -250, 330, 2600, 1500, ROXO)

# ── 2. As sentinelas: dois braseiros e os estandartes do clã na cabeceira da ponte ─────────────────────────
braseiro(1360, -470)
braseiro(2010, -490)
for eixo, lado in ((1900, -520), (1500, -525)):
    peca("SM_Mastro", eixo, lado)
    peca("SM_Estandarte", eixo + 6, lado + 6, 434)
peca("SM_SuporteDeArmas", 1690, -505, 0, 4, solida=True)

# ── 3. A ponte ───────────────────────────────────────────────────────────────────────────
for eixo, lado, e in ((2150, -150, 1.0), (2790, 330, 1.0), (3430, -150, 1.0)):
    peca("SM_PilarDaPonte", eixo, lado, -95, 0, e)
for eixo in (2140, 2400, 2660, 2920, 3180, 3440):          # o parapeito do lado da câmera ficou; o de lá, só nas cabeceiras
    peca("SM_ParapeitoDaTorre" if eixo != 2660 else "SM_ParapeitoPartido", eixo, DIREITA - 14, 0, 180)
for eixo in (2150, 3420):
    peca("SM_ParapeitoPartido", eixo, -546, 0, 0)
luz(2350, -700, 260, 5200, 1800, ROXO)
luz(3050, -800, 260, 5200, 1800, ROXO)
for eixo in (2300, 2900, 3400):          # a ponte é escura: sem estas, as Sombras somem nela
    luz(eixo, 330, 360, 3200, 1200, AZUL)

# ── 4. O terraço e a porta dos quatro selos ──────────────────────────────────────────────────────────────
SELOS = [(PORTA - 45, lado) for lado in (-360, -120, 120, 360)]      # na ordem em que acendem: da esquerda para a direita na tela
ALTURA_DO_SELO, GIRO_DO_SELO = 150, 65                  # virados um pouco para a câmera
for eixo in (3700, 3960, 4220):
    peca("SM_ParapeitoDaTorre", eixo, DIREITA - 14, 0, 180)
for eixo in (3700, 3960):
    peca("SM_ParapeitoDaTorre", eixo, -546, 0, 0)
peca("SM_PilastraDaPorta", PORTA, -690, 0, 0)
peca("SM_TocoDaPorta", PORTA, 680, 0, 0)
peca("SM_CorpoDaTorre", 6300, -3300, -1500, 0)
braseiro(4330, -500)
luz(4300, 60, 330, 2600, 1100, ROXO)

# ── 5. A galeria dos vitrais ───────────────────────────────────────────────────────────────
VAO = 480                                      # de uma pilastra à outra
JANELAS = [4830 + VAO * k for k in range(5)]
VITRAIS = [JANELAS[1], JANELAS[3]]             # nestes dois joga-se gente: são a armadilha
for k, eixo in enumerate(JANELAS):
    peca("SM_ParedeDoVitral", eixo, -620, 0, 0)
    if eixo not in VITRAIS:
        peca("SM_Vitral", eixo, -612, 170, 0)
    luz(eixo, -470, 200, 2300, 760, VIDROS[k % 4])
    luz(eixo + VAO / 2, 260, 300, 1100, 900, AZUL)
for k in range(6):
    peca("SM_PilastraDaTorre", JANELAS[0] - VAO / 2 + VAO * k, -600, 0, 0)
for k in range(9):
    eixo = 4780 + 262 * k
    peca("SM_ParapeitoPartido" if k in (2, 5, 6) else "SM_ParapeitoDaTorre", eixo, DIREITA - 14, 0, 180)

# ── 6. A escada: as janelas daqui já não têm vidro ─────────────────────────────────────────────────────
for eixo in (7230, 7640):
    peca("SM_ParedeDaEscada", eixo, -625, 0, 0)
luz(7400, -420, 330, 3400, 1300, AZUL)

# ── 7. O terraço do ritual ─────────────────────────────────────────────────────────────────────
CIRCULO = 9010
for eixo in (7900, 8650, 9300, 10050):
    peca("SM_Obelisco", eixo, -650, -40, 0, 1.0)
for k in range(9):
    eixo = 7950 + 262 * k
    peca("SM_ParapeitoPartido" if k in (1, 4, 7) else "SM_ParapeitoDaTorre", eixo, DIREITA - 14, 0, 180)
peca("SM_CirculoDoRitual", CIRCULO, 0, 0.6, 0)
peca("SM_Redemoinho", CIRCULO + 250, -3000, -900, 0)
peca("SM_AltarDaPedra", CIRCULO + 250, -1700, -260, 0)
luz(CIRCULO, -1700, 500, 30000, 4200, VERDE)
luz(CIRCULO, -420, 330, 5200, 1500, VERDE)
for eixo in (8150, 9750):
    luz(eixo, -300, 330, 4200, 1500, ROXO)

# ── As armadilhas: (id, eixo, lado, giro, desfase) ──────────────────────────────────────────────
ARMADILHAS = [("raio", 2440, 250, 0, 0.0), ("raio", 3200, 60, 0, 0.5), ("raio", 8250, 200, 0, 0.2), ("raio", 9700, -120, 0, 0.7), ("ritual", CIRCULO, 0, 0, 0.0)]
ARMADILHAS += [("vitral", eixo, -585, 0, 0.0) for eixo in VITRAIS]
# A beirada: do piso para fora, larga, para pegar também quem é jogado longe: (eixo, lado do meio, meia largura).
LONGE = 2600
BEIRADAS = [(eixo, -(beira(eixo) + 40 + LONGE) / 2, (LONGE - beira(eixo) - 40) / 2) for eixo in (2830, 8280, 9670)]
NO_VAO = -160
KILLZ, NUVENS = -1500, -900

# A parede invisível dos lados e das pontas. Diante dos vãos ela se abre: é por ali que se cai.
ABERTAS = [(eixo - 390, eixo + 390) for eixo, _, _ in BEIRADAS]
# Passa do fim: quem entra na arena do chefe pela ponta nasce além dela.
MURO = FIM + 400
for _e in range(-400, MURO, 150):
    for _lado in (-1, 1):
        if _lado < 0 and any(a < _e + 150 and _e < b for a, b in ABERTAS):
            continue
        _d = min(BEIRA + 25, beira(_e) - 30, beira(_e + 150) - 30) if _lado < 0 else BEIRA + 25
        a, b = no_mapa(_e, _lado * _d), no_mapa(_e + 150, _lado * _d)
        BEIRAS.append(dict(onde=((a[0] + b[0]) / 2, (a[1] + b[1]) / 2, altura(_e) + 400), tamanho=(math.dist(a, b) + 40, 50, 1300),
                           giro=math.degrees(math.atan2(b[1] - a[1], b[0] - a[0]))))
for _e in (-400, MURO):
    _x, _y = no_mapa(_e)
    BEIRAS.append(dict(onde=(_x, _y, altura(_e) + 400), tamanho=(50, 1060, 1300), giro=rumo(_e)))

# Os pontos do caminho do diretor, um a cada metro e meio.
CAMINHO = [(*no_mapa(e_), altura(e_)) for e_ in [150.0 * k for k in range(int(FIM / 150) + 1)] + [float(FIM)]]


def fora_do_que_pode():
    return _trilho.fora_do_que_pode(FIM, (5850, 9010))


if __name__ == "__main__":
    print("[TORRE] %d peças, %d luzes; fora do que pode: %s" % (len(PECAS), len(LUZES), fora_do_que_pode() or "nada"))

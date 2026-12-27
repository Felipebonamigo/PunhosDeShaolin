# PUNHOS DE SHAOLIN — a planta do Pátio do Templo (fase 1, L_Fase1_Patio): o que vai em cada lugar. Só dados, sem Unreal
# nem Blender: o Tools/blender/ver-patio.py mostra como fica pela câmera do jogo, e o montar-pc08.py põe no mapa.
# Medidas da Unreal, em cm: a fase anda para +X (0 a 9000), a câmera fica em +Y olhando para -Y, a luta vai de -450 a 450
# em Y. As ondas trancam em 1250, 2875, 4625 e 6625 (24 m de arena); a fase acaba em 8800, no terraço.
import random

from fundo_em_volta import cercar

sorte = random.Random(8)
BEIRA = 480     # a luta vai daqui a -daqui em Y: paredes invisíveis seguram os corpos (a estrela e as partes passam)
PECAS, BLOCOS, LUZES, FOGOS = [], [], [], []
ALTO = 120      # o piso do templo e do terraço: oito degraus de 15
# (início, fim, distância a mais, inclinação a mais): onde a câmera se abre para mostrar o lugar.
INCLINACAO = -14.0
LUZ_DOS_LUTADORES = 3.2     # a luz que vem do lado da câmera e só pega em quem luta; a lua tem 5
TRECHOS = [(-600, 800, 400, 6), (2350, 3700, 300, 5), (5350, 6400, 400, 6), (8350, 9300, 200, 4)]


def peca(nome, x, y, z=0.0, giro=0.0, escala=1.0, tomba=0.0, solida=True):
    """`giro` em graus, em volta do Z. `tomba`: giro em volta do X da peça, no sentido do Blender (90 deita para trás)."""
    PECAS.append(dict(nome=nome, onde=(x, y, z), giro=giro, escala=escala, tomba=tomba, solida=solida))


def bloco(x, y, z, tamanho, material, giro=0.0):
    """O zero é o meio da base."""
    BLOCOS.append(dict(onde=(x, y, z), tamanho=tamanho, material=material, giro=giro))


def luz(x, y, z, lumens, kelvin, raio, fogo=False, sombra=False):
    LUZES.append(dict(onde=(x, y, z), lumens=lumens, kelvin=kelvin, raio=raio, fogo=fogo, sombra=sombra))


def braseiro(x, y, z=0.0):
    peca("SM_Braseiro", x, y, z, sorte.uniform(0, 360))
    FOGOS.append((x, y, z + 92, 1.0))
    luz(x, y + 12, z + 150, 750, 2100, 1500, fogo=True, sombra=True)


def poste(x, y, z=0.0):
    peca("SM_Poste", x, y, z)
    for lado in (-80, 80):
        peca("SM_LanternaDoFestival", x + lado, y, z + 288, sorte.uniform(0, 360), 1.0, solida=False)
    luz(x, y + 30, z + 240, 420, 2600, 1100, fogo=True)


def pedra_acesa(x, y, z=0.0):
    peca("SM_LanternaDePedra", x, y, z)
    luz(x, y + 26, z + 120, 170, 2400, 650, fogo=True)


def estandarte(x, y, z=0.0):
    peca("SM_Mastro", x, y, z)
    peca("SM_Estandarte", x + 6, y + 6, z + 434, solida=False)


def varal(x, y, z):
    """Oito metros de corda com sete lanternas pequenas."""
    peca("SM_Varal", x, y, z, solida=False)
    for k in range(1, 8):
        t = k / 8.0
        peca("SM_LanternaDoFestival", x + 800 * (t - 0.5), y, z - 62 * (1 - (2 * t - 1) ** 2), sorte.uniform(0, 360), 0.62, solida=False)


def muro(x0, x1, y, alto=310):
    bloco((x0 + x1) / 2, y, 0, (x1 - x0, 44, alto), "Reboco")
    bloco((x0 + x1) / 2, y + 26, 0, (x1 - x0, 14, 70), "Pedra")
    quantas = max(1, round((x1 - x0) / 200))
    passo = (x1 - x0) / quantas
    for k in range(quantas):
        peca("SM_CapaDoMuro", x0 + passo * (k + 0.5), y, alto + 12, solida=False)


def balaustrada(x0, x1, y, z=0.0):
    quantas = max(1, round((x1 - x0) / 200))
    for k in range(quantas):
        peca("SM_Balaustrada", x0 + 200 * (k + 0.5), y, z)
    peca("SM_PilarDaBalaustrada", x0 + 200 * quantas, y, z)


def fachada(x0, x1, y, z, portas, passo=440):
    """Parede com janelas acesas, colunas à frente e a viga; as portas ficam nos vãos de número pedido."""
    vaos = round((x1 - x0) / passo)
    bloco((x0 + x1) / 2, y - 30, z, (x1 - x0, 60, 480), "Reboco")
    bloco((x0 + x1) / 2, y + 6, z, (x1 - x0, 12, 56), "Pedra")
    bloco((x0 + x1) / 2, y + 270, z + 455, (x1 - x0 + 120, 40, 46), "Laca")
    for k in range(vaos + 1):
        peca("SM_ColunaDoSalao", x0 + passo * k, y + 270, z)
    for k in range(vaos):
        x = x0 + passo * (k + 0.5)
        if k in portas:
            peca("SM_PortaDoSalao", x, y + 10, z)
            luz(x, y + 130, z + 230, 260, 2700, 900)
        else:
            peca("SM_Janela", x, y + 10, z + 110)
            luz(x, y + 90, z + 210, 90, 2700, 600)
        peca("SM_LanternaDoFestival", x, y + 250, z + 400, sorte.uniform(0, 360), 1.15, solida=False)


# ── O chão: panos de lajes de 4 m, virados para não repetir ───────────────────────────────────────────────
for i in range(24):
    for j in range(4):
        x = -1000 + 400 * i
        if x < 8430:
            peca("SM_Lajes", x, -600 + 400 * j, 0, sorte.choice((0, 90, 180, 270)), solida=False)

for x in range(4200, 8200, 400):                                             # e até a parede, onde ela recua
    peca("SM_Lajes", x + 200, -1000, 0, sorte.choice((0, 90, 180, 270)), solida=False)
# A terra debaixo de tudo. Do lado de fora do portão ela vai até onde o muro a esconde da câmera alta do pátio do sino; ali, acaba
# na balaustrada.
bloco(300, -850, -45, (4040, 3500, 32), "Terra")
bloco(3240, 0, -45, (1840, 1500, 32), "Terra")
bloco(4860, -130, -45, (1400, 1860, 32), "Terra")
bloco(7760, -600, -45, (4400, 2800, 32), "Terra")
# O muro dobra e entra na serra: sem este lado, a terra de fora aparecia do pátio do sino como uma laje solta no ar.
bloco(2298, -1690, 0, (44, 1840, 310), "Reboco")
for k in range(9):
    peca("SM_CapaDoMuro", 2298, -872 - 200 * k, 322, 90, solida=False)
for x, y, z, e in ((2400, -1180, -90, 1.9), (2440, -1720, -110, 2.4), (2420, -2320, -100, 2.6)):
    peca("SM_Rochedo", x, y, z, sorte.uniform(0, 360), e, solida=False)

# O fundo, pintado pelo Tools/gerar-fundo.py em cartões de pé, do mais longe ao mais perto. A câmera da luta olha para baixo do
# horizonte: o que se vê atrás da balaustrada é o vale, e por isso as serras de perto ficam lá embaixo. `topo` é a altura da
# beira de cima do cartão; a pintura mede `repete` por um quarto disso, e se repete para os lados.
LUA = dict(onde=(4700, 0, 5900), raio=1950)           # baixa e enorme, atrás do sino (no cartão da noite)
# A câmera do passeio olha para a frente (PC-100): o fundo também fecha o lado +X. As duas camadas de perto passam além da descida.
FUNDO = cercar((("T_Noite", -68900, 16600, 96000, 1), ("T_Serra_0", -58900, 7500, 70000, 2), ("T_Serra_1", -33900, 2200, 42000, 2),
                ("T_Serra_2", -18900, 400, 24000, 2), ("T_Serra_3", -9900, 0, 14000, 4), ("T_Serra_4", -5400, -250, 8000, 5)), 4500, (0, 1))

# ── 1. O portão da montanha, arrombado (0 a 23 m) ─────────────────────────────────────────────────────────
PORTAO = 900
muro(-1400, PORTAO - 420, -760)
muro(PORTAO + 420, 2320, -760)
peca("SM_Portao", PORTAO, -760)
peca("SM_FolhaDoPortao", PORTAO - 190, -745, 14, 62)                       # uma folha pendurada, a outra no chão
peca("SM_FolhaDoPortao", PORTAO + 60, -600, 9, 14, tomba=-90)
for x in (PORTAO - 470, PORTAO + 560):
    pedra_acesa(x, -600)
poste(80, -620)
poste(1880, -620)
varal(PORTAO + 780, -690, 296)
estandarte(-260, -640)
estandarte(2130, -640)
braseiro(1580, -580)
luz(PORTAO + 40, -960, 130, 800, 2000, 1300, fogo=True)                    # o incêndio do lado de fora
for x, y, tamanho in ((PORTAO + 120, -1000, 2.2), (PORTAO - 90, -1080, 1.7)):
    FOGOS.append((x, y, 18, tamanho))
    # Vigas do portão empilhadas: sem lenha embaixo, o fogo parecia solto no ar (visto no vídeo).
    for k, giro in enumerate((12, -38, 74, -8, 51, -62)):
        bloco(x + (k - 2.5) * 7 * tamanho, y + (k % 3 - 1) * 10 * tamanho, 10 * k, (84 * tamanho, 13, 13), "Madeira", giro)
for x, y, g in ((250, -660, "SM_VasoGrande"), (330, -640, "SM_Vaso"), (1720, -680, "SM_VasoGrande"), (2230, -560, "SM_Vaso")):
    peca(g, x, y, 0, sorte.uniform(0, 360))
for x, y, e in ((540, -1500, 1.2), (1420, -1420, 1.0), (760, -2300, 1.7), (2230, -980, 1.5)):     # o caminho por onde subiram
    peca("SM_Rochedo", x, y, -20, sorte.uniform(0, 360), e, solida=False)
for x, y in ((420, -1300), (620, -1850), (1330, -1700), (1560, -1250), (1180, -2600)):
    peca("SM_Bambu", x, y, 0, sorte.uniform(0, 360), solida=False)
for x, y, e in ((-900, -420, 1.5), (-980, 60, 1.9), (-860, 420, 1.2)):      # a mata fecha a ponta de onde se vem
    peca("SM_Rochedo", x, y, 0, sorte.uniform(0, 360), e)
for x, y in ((-820, -560), (-960, -180), (-1040, 260)):
    peca("SM_Bambu", x, y, 0, sorte.uniform(0, 360), solida=False)

# ── 2. O pátio do sino, na beira da serra (23 a 42 m) ─────────────────────────────────────────────────────
SINO = 3260
balaustrada(2360, SINO - 300, -640)
balaustrada(SINO + 260, 4120, -640)
peca("SM_PavilhaoDoSino", SINO, -860)
peca("SM_Sino", SINO, -860, 322)
peca("SM_Malho", SINO + 170, -850, 322, solida=False)
luz(SINO, -760, 260, 500, 2500, 1100, fogo=True, sombra=True)
peca("SM_Incensario", 2690, -580, 0, 0, 0.8)
luz(2690, -560, 150, 260, 2000, 700, fogo=True)
braseiro(3860, -540)
for x in (2420, 4060):
    pedra_acesa(x, -540)
for x, y, z, e in ((2500, -800, -70, 1.6), (2850, -960, -110, 2.0), (3700, -900, -90, 1.9), (4050, -820, -60, 1.4)):
    peca("SM_Rochedo", x, y, z, sorte.uniform(0, 360), e)
for x, y in ((2440, -850), (4000, -900)):
    peca("SM_Bambu", x, y, -60, sorte.uniform(0, 360), solida=False)

# ── 3. O pátio de treino (42 a 55 m) ──────────────────────────────────────────────────────────────────────
fachada(4260, 5140, -1000, 0, ())
peca("SM_Bambu", 5330, -820, 0, 40, solida=False)
peca("SM_Bambu", 4190, -780, 0, 210, solida=False)
muro(5140, 5460, -1000)
for x, y, g in ((4420, -590, 12), (4640, -640, -8), (4860, -590, 20)):
    peca("SM_BonecoDeTreino", x, y, 0, g)
peca("SM_SuporteDeArmas", 5110, -640, 0, -6)
peca("SM_Tambor", 5330, -600, 0, 14)
poste(4530, -780)
poste(5230, -760)
for x, y, g in ((4270, -600, "SM_VasoGrande"), (4330, -560, "SM_Vaso")):
    peca(g, x, y)

# ── 4. O templo e a escadaria de frente (55 a 81 m) ───────────────────────────────────────────────────────
TEMPLO = 6900
bloco(TEMPLO + 10, -1340, 0, (2960, 920, ALTO), "Pedra")                     # a plataforma
fachada(TEMPLO - 1320, TEMPLO + 1320, -1500, ALTO, (2, 3))
peca("SM_TelhadoDoSalao", TEMPLO, -1520, ALTO + 535, solida=False)
for x in (TEMPLO - 200, TEMPLO + 200):
    peca("SM_Escada", x, -600)
for lado in (-1, 1):
    bloco(TEMPLO + lado * 430, -740, 0, (56, 290, 100), "Pedra")
    pedra_acesa(TEMPLO + lado * 560, -790)
    braseiro(TEMPLO + lado * 640, -610)
    estandarte(TEMPLO + lado * 860 - 40, -780)
balaustrada(TEMPLO - 1460, TEMPLO - 460, -895, ALTO)
balaustrada(TEMPLO + 460, TEMPLO + 1460, -895, ALTO)
luz(TEMPLO, -560, 260, 380, 2500, 1100, fogo=True)                         # a escadaria não some no escuro
poste(5640, -700)
poste(7900, -640)

# ── 5. A subida ao terraço: a porta do Salão das Pedras (81 a 97 m) ───────────────────────────────────────
for y in (-400, 0, 400):
    peca("SM_Escada", 8150, y, 0, 90)
bloco(9130, -200, 0, (1400, 2100, ALTO), "Pedra")
for i in range(4):
    for j in range(-1, 4):
        peca("SM_Lajes", 8630 + 400 * i, -550 + 400 * j, ALTO + 1, sorte.choice((0, 90, 180, 270)), solida=False)
fachada(8480, 9800, -820, ALTO, (1,))
peca("SM_Incensario", 8560, -580, ALTO, 0, 0.7)
luz(8560, -560, ALTO + 130, 220, 2000, 650, fogo=True)
braseiro(9420, -580, ALTO)

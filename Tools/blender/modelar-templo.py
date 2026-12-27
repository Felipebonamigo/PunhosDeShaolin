# PUNHOS DE SHAOLIN — o cenário do Pátio do Templo (fase 1), feito de contas no Blender (sem asset de ninguém). A frente
# de cada peça é o -Y daqui, que na Unreal vira o lado da câmera. Medidas em cm, com o zero no chão, no meio da peça.
# Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/modelar-templo.py -- [pasta das fotos [só estas]]
# Escreve os FBX em Art/Templo/ (fora do Git). O nome de cada material é o que o montar-pc08.py troca pelo do jogo.
import math
import os
import random
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector, noise

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oficina import CM, SO_ESTAS, caixa, curva, entregar, girado, juntar, lugar, material, objeto, tubo

CORES = {   # só para as fotos daqui; no jogo entram os materiais do pátio
    "Pedra": ((0.32, 0.30, 0.27), 0.0, 0.8), "Laca": ((0.24, 0.025, 0.018), 0.0, 0.45), "Madeira": ((0.10, 0.05, 0.025), 0.0, 0.6),
    "Telha": ((0.035, 0.045, 0.055), 0.0, 0.35), "Bronze": ((0.42, 0.25, 0.10), 1.0, 0.4), "Ouro": ((0.75, 0.48, 0.15), 1.0, 0.3),
    "Papel": ((0.95, 0.35, 0.10), 0.0, 0.8), "Janela": ((0.95, 0.55, 0.22), 0.0, 0.8), "Brasa": ((1.0, 0.18, 0.03), 0.0, 0.8), "Pano": ((0.35, 0.02, 0.02), 0.0, 0.8), "Couro": ((0.55, 0.42, 0.28), 0.0, 0.6),
    "Corda": ((0.35, 0.26, 0.14), 0.0, 0.9), "Ferro": ((0.05, 0.05, 0.055), 0.8, 0.5), "Barro": ((0.20, 0.085, 0.04), 0.0, 0.25), "Terra": ((0.030, 0.021, 0.014), 0.0, 1.0),
    "Chama": ((1.0, 0.42, 0.08), 0.0, 1.0), "Bambu": ((0.16, 0.24, 0.05), 0.0, 0.4), "Folha": ((0.05, 0.12, 0.02), 0.0, 0.6), "Reboco": ((0.45, 0.38, 0.30), 0.0, 0.9)}


def feito(nome, bm, *materiais, liso=32.0):
    """Os materiais, na ordem dos índices usados na peça."""
    return objeto(nome, bm, [bpy.data.materials.get(m) or material(m, *CORES[m]) for m in materiais], liso, cenario=True)


# ── O telhado: quatro águas de telha canal, mais suaves na beira, com as pontas viradas para cima ──────────
def telhado(bm, onde, meia, meio, alto, virada=42.0, canto=150.0, passo=21.0, telha=0, madeira=1, ouro=2, caibros=True):
    """`meia` x `meio`: metade do comprido e do largo na beirada; `alto`: da beirada ao cume. O zero é o meio da beirada."""
    tb = bmesh.new()

    def z(x, y):
        dx, dy = meia - abs(x), meio - abs(y)
        d = max(0.0, min(dx, dy))
        t = d / meio
        perto = (abs(x) - (meia - canto)) if dy <= dx else (abs(y) - (meio - canto))
        return alto * (0.52 * t + 0.48 * t * t) + virada * max(0.0, perto / canto) ** 2.3 * (1 - t) ** 1.5

    def p(x, y, sobe=0.0):
        return Vector((x, y, z(x, y) + sobe))

    for eixo in (0, 1):
        comprido, fundo = (meia, meio) if eixo == 0 else (meio, meia)
        ate = meio if eixo == 0 else min(meio, meia)
        for lado in (-1, 1):
            def no(ao_longo, d, sobe=0.0):
                return p(ao_longo, lado * (fundo - d), sobe) if eixo == 0 else p(lado * (fundo - d), ao_longo, sobe)
            # O pano de baixo, entre as fileiras.
            nu, nv = max(8, int(comprido / 14)), 9
            linhas = [[tb.verts.new(no((2 * i / nu - 1) * (comprido - d), d, -1.5) * CM) for i in range(nu + 1)]
                      for d in (ate * 0.999 * j / nv for j in range(nv + 1))]
            for a, b in zip(linhas, linhas[1:]):
                for i in range(nu):
                    tb.faces.new([a[i], a[i + 1], b[i + 1], b[i]]).material_index = telha
            quantas = int(2 * comprido / passo)
            for i in range(quantas):
                x = (i - (quantas - 1) / 2) * passo
                sobe_ate = min(ate, comprido - abs(x)) - 3
                if sobe_ate < 12:
                    continue
                pontos, raios, n = [], [], max(2, round(sobe_ate / 34))
                for k in range(n):   # cada telha entra debaixo da de cima: um degrau por telha
                    a, b = -5 + (sobe_ate + 5) * k / n, -5 + (sobe_ate + 5) * (k + 1) / n
                    pontos += [no(x, a), no(x, b - 0.6)]
                    raios += [5.9, 4.9]
                tubo(tb, pontos, raios, 8, telha)
                fora = (no(x, -5) - no(x, 6)).normalized()
                tubo(tb, [no(x, -5), no(x, -5) + fora * 2.2], [6.6, 6.6], 14, telha)          # o disco da ponta
                tubo(tb, [no(x, -5) + fora * 2.0, no(x, -5) + fora * 3.0], [3.6, 2.6], 10, ouro if i % 2 else telha)
            if caibros:
                for i in range(int(2 * comprido / 42)):
                    x = (i - (int(2 * comprido / 42) - 1) / 2) * 42
                    fim = min(105.0, comprido - abs(x), ate) - 2
                    if fim > 20:
                        tubo(tb, [no(x, 5, -13), no(x, fim, -13)], [4.4, 4.4], 8, madeira)
                beira = [no(comprido * t, 4, -7) for t in (k / 14 - 1 for k in range(29))]
                tubo(tb, beira, [4.6] * len(beira), 6, madeira)
    # Os espigões: descem do cume até as pontas e viram para cima.
    for sx in (-1, 1):
        for sy in (-1, 1):
            linha = [p(sx * (meia - d), sy * (meio - d), 6) for d in (meio * k / 12 for k in range(12, -1, -1))]
            fora = (linha[-1] - linha[-2]).normalized()
            for k in range(1, 5):
                fora = (fora + Vector((0, 0, 0.34))).normalized()
                linha.append(linha[-1] + fora * 8)
            tubo(tb, linha, [8.5] * 13 + [7.5, 6.0, 4.2, 2.0], 10, telha)
    if meia > meio + 20:
        cume = meia - meio
        caixa(tb, (2 * cume + 24, 15, 26), lugar(0, 0, alto - 4), 3, telha, 2)
        for lado in (-1, 1):   # as pontas do cume, em voluta
            volta = curva([(lado * (cume - 6), 0, alto + 8), (lado * (cume + 18), 0, alto + 16), (lado * (cume + 26), 0, alto + 40),
                           (lado * (cume + 8), 0, alto + 56), (lado * (cume - 6), 0, alto + 44), (lado * (cume + 3), 0, alto + 36)], 5)
            tubo(tb, volta, [13 - 9.5 * k / (len(volta) - 1) for k in range(len(volta))], 10, telha)
    else:
        girado(tb, [(0, -6), (17, -6), (17, 4), (11, 8), (9, 14), (14, 21), (16, 29), (13, 37), (6, 43), (3, 50), (0, 58)], lugar(0, 0, alto), 20, ouro)
    juntar(bm, tb, onde)


def coluna(bm, x, y, z, alta, raio, pedra, pau, ouro):
    """Coluna de laca com base de pedra e um anel de bronze."""
    caixa(bm, (raio * 3.3, raio * 3.3, 9), lugar(x, y, z), 1.5, pedra)
    girado(bm, [(0, 0), (raio * 1.45, 0), (raio * 1.62, 5), (raio * 1.62, 9), (raio * 1.35, 15), (raio * 1.12, 17), (0, 17)], lugar(x, y, z + 9), 28, pedra)
    girado(bm, [(raio, 0), (raio * 1.03, alta * 0.4), (raio * 0.93, alta - 26), (0, alta - 26)], lugar(x, y, z + 26), 28, pau)
    girado(bm, [(raio, 0), (raio + 1.6, 1), (raio + 1.6, 6), (raio, 7)], lugar(x, y, z + 38), 28, ouro)


def misula(bm, x, y, z, pau, ouro, tamanho=1.0):
    """O feixe de encaixes que segura a beirada: três andares de braços cruzados."""
    for k in range(3):
        braco, base = (34 + 24 * k) * tamanho, z + 17 * k * tamanho
        caixa(bm, (16 * tamanho, 16 * tamanho, 7 * tamanho), lugar(x, y, base), 1.5, pau)
        for rz in (0, 90):
            caixa(bm, (braco, 9 * tamanho, 9 * tamanho), lugar(x, y, base + 7 * tamanho, rz), 2.5, pau)
            for lado in (-1, 1):
                m = lugar(x, y, base + 7 * tamanho, rz) @ lugar(lado * (braco / 2 + 0.6), 0, 1.5 * tamanho)
                caixa(bm, (1.6, 7 * tamanho, 6 * tamanho), m, 0.4, ouro)


# ── O portão da montanha: três vãos, telhado de duas alturas; as folhas são peça à parte ──────────────────
def portao(vazado=False):
    """`vazado`: o lado do +X sem a parede de tábuas, só com os postes e uma mureta. É o lado da câmera, que tapava quem passa."""
    bm = bmesh.new()
    PEDRA, LACA, MADEIRA, TELHA, OURO = range(5)
    for x in (-215, 215):
        coluna(bm, x, 0, 0, 380, 20, PEDRA, LACA, OURO)
    for x in (-395, 395):
        coluna(bm, x, 0, 0, 290, 16, PEDRA, LACA, OURO)
    for z, alto, grosso in ((300, 26, 20), (352, 24, 24)):
        caixa(bm, (470, grosso, alto), lugar(0, 0, z), 3, LACA)
    caixa(bm, (410, 8, 28), lugar(0, 0, 325), 1, MADEIRA)
    for k in range(5):   # as almofadas pintadas entre as vigas
        caixa(bm, (70, 12, 20), lugar(-160 + 80 * k, 0, 329), 3, LACA)
        caixa(bm, (52, 14, 5), lugar(-160 + 80 * k, 0, 336.5), 2, OURO)
    caixa(bm, (132, 7, 54), lugar(0, -17, 296, 0, 14), 2, OURO)          # a placa sobre a passagem, inclinada para quem chega
    caixa(bm, (120, 7, 42), lugar(0, -19, 302, 0, 14), 1, MADEIRA)
    for lado in (-1, 1):
        caixa(bm, (200, 18, 24), lugar(lado * 305, 0, 262), 3, LACA)
        for x in (lado * 260, lado * 350):
            misula(bm, x, 0, 286, LACA, OURO, 0.62)
        if vazado and lado == 1:
            caixa(bm, (150, 22, 38), lugar(305, 0, 0), 3, PEDRA)
            continue
        caixa(bm, (165, 12, 14), lugar(lado * 305, 0, 214), 2, LACA)
        caixa(bm, (160, 6, 34), lugar(lado * 305, 0, 228), 1, MADEIRA)
        for k in range(6):   # as tábuas dos vãos de lado
            caixa(bm, (26.6, 7, 200), lugar(lado * 305 - 68 + 27.2 * k, 1.0 * (k % 2), 14), 1.2, LACA)
        caixa(bm, (170, 20, 16), lugar(lado * 305, 0, 0), 2, PEDRA)
        # Os tambores de pedra ao pé da passagem.
        caixa(bm, (30, 78, 34), lugar(lado * 176, -30, 0), 3, PEDRA)
        girado(bm, [(0, -11), (27, -11), (31, -8), (31, 8), (27, 11), (0, 11)], lugar(lado * 176, -36, 66, 0, 0, 90), 36, PEDRA)
        girado(bm, [(0, -13.5), (9, -13), (12, -11), (12, 11), (9, 13), (0, 13.5)], lugar(lado * 176, -36, 66, 0, 0, 90), 24, PEDRA)
    caixa(bm, (400, 34, 16), lugar(0, 0, 0), 3, PEDRA)
    for x in (-180, -60, 60, 180):
        misula(bm, x, 0, 376, LACA, OURO, 0.85)
    telhado(bm, lugar(0, 0, 424), 330, 150, 118, 46, 140, telha=TELHA, madeira=LACA, ouro=OURO)
    for lado in (-1, 1):
        telhado(bm, lugar(lado * 336, 0, 322), 148, 118, 80, 34, 100, telha=TELHA, madeira=LACA, ouro=OURO)
    return feito("SM_PortaoVazado" if vazado else "SM_Portao", bm, "Pedra", "Laca", "Madeira", "Telha", "Ouro")


def folha_do_portao():
    """Uma folha da porta, com o zero na dobradiça (esquerda de quem olha de frente)."""
    bm = bmesh.new()
    for k in range(5):
        caixa(bm, (36.6, 8, 278), lugar(18.5 + 37 * k, 0.6 * (k % 2), 0), 1.4, 0)
    for z in (22, 128, 238):
        caixa(bm, (184, 5, 16), lugar(92.5, 6.5, z), 1, 0)
    for i in range(5):
        for j in range(7):
            girado(bm, [(5.2, 0), (4.8, 2.0), (3.2, 3.9), (0, 4.8)], lugar(18.5 + 37 * i, -3.9, 34 + 35 * j, 0, 90), 14, 1)
    girado(bm, [(0, 0), (12, 0), (12.5, 1.5), (9, 3), (6, 6), (0, 7)], lugar(166, -4, 142, 0, 90), 24, 1)
    argola = [(166 + 8.5 * math.sin(a), -12 - 2 * math.sin(a / 2), 133 + 8.5 * math.cos(a)) for a in (2 * math.pi * k / 24 for k in range(25))]
    tubo(bm, argola, [1.3] * 25, 8, 1)
    return feito("SM_FolhaDoPortao", bm, "Laca", "Bronze")


# ── O sino, o malho e o pavilhão ───────────────────────────────────────────────────────────────────────────
def sino():
    """O zero é a alça, por onde ele pende: balança em volta dela."""
    bm = bmesh.new()
    alto = 150.0
    perfil = [(0, -14), (24, -14), (33, -17), (39, -24), (43, -36), (45.5, -60), (47, -90), (50, -118), (55, -140), (58, -148), (58.5, -152),
              (57, -156), (53, -156), (50, -148), (45, -118), (41, -60), (36, -30), (0, -24)]
    girado(bm, perfil, lugar(), 64, 0)
    for z, r in ((-40, 44.6), (-46, 45.0), (-78, 47.0), (-84, 47.4), (-124, 52.6), (-130, 53.8)):
        girado(bm, [(r - 1.5, 1.6), (r + 1.3, 1.0), (r + 1.3, -1.0), (r - 1.5, -1.6)], lugar(0, 0, z), 64, 0)
    for quadro in range(4):   # os quatro quadros de botões, e as rosetas onde o malho bate
        meio = quadro * 90 + 45
        for i in range(3):
            for j in range(3):
                a = math.radians(meio + (i - 1) * 17)
                z, r = -53 - 9.4 * j, 45.6 + 0.35 * j
                m = lugar(r * math.cos(a), r * math.sin(a), z, math.degrees(a)) @ lugar(ry=90)
                girado(bm, [(3.0, -1), (3.0, 1.2), (2.0, 1.8), (1.9, 4.2), (0, 5.4)], m, 10, 0)
        a = math.radians(quadro * 90)
        m = lugar(48.6 * math.cos(a), 48.6 * math.sin(a), -104, math.degrees(a)) @ lugar(ry=90 - 3)
        girado(bm, [(12, -2), (12, 1.5), (10.5, 2.6), (9, 1.6), (6, 1.8), (4, 3.4), (0, 3.8)], m, 24, 0)
        for k in range(8):
            girado(bm, [(2.4, 0), (1.8, 1.6), (0, 2.2)], m @ lugar(7.6 * math.cos(k * math.pi / 4), 7.6 * math.sin(k * math.pi / 4), 1.2), 8, 0)
    alca = curva([(-20, 0, -15), (-17, 0, -5), (-8, 0, 1), (0, 0, 3), (8, 0, 1), (17, 0, -5), (20, 0, -15)], 5)
    tubo(bm, alca, [4.6] * len(alca), 12, 0)
    return feito("SM_Sino", bm, "Bronze")


def malho():
    """O tronco que toca o sino, pendurado por duas cordas. O zero é onde as cordas se prendem, no meio."""
    bm = bmesh.new()
    girado(bm, [(0, 0), (9.5, 0), (10.5, 2), (10.8, 60), (10.5, 148), (9.5, 150), (0, 150)], lugar(-75, 0, -150, 0, 0, 90), 24, 0)
    for x in (-66, 66):
        girado(bm, [(10.6, -4), (12, -3), (12, 3), (10.6, 4)], lugar(x, 0, -150, 0, 0, 90), 24, 2)
    for x in (-42, 42):
        laco = [(x + 12.4 * 0.12 * math.sin(3 * a), 12.4 * math.cos(a), -150 + 12.4 * math.sin(a)) for a in (2 * math.pi * k / 20 for k in range(21))]
        tubo(bm, laco, [1.5] * 21, 8, 1)
        tubo(bm, [(x, 0, -138), (x * 0.97, 0, -70), (x * 0.94, 0, 0)], [1.5] * 3, 8, 1)
    return feito("SM_Malho", bm, "Madeira", "Corda", "Bronze")


def pavilhao_do_sino():
    bm = bmesh.new()
    PEDRA, LACA, TELHA, OURO = range(4)
    caixa(bm, (460, 460, 18), lugar(0, 0, 0), 3, PEDRA)
    caixa(bm, (420, 420, 20), lugar(0, 0, 18), 3, PEDRA)
    for x in (-155, 155):
        for y in (-155, 155):
            coluna(bm, x, y, 38, 300, 15, PEDRA, LACA, OURO)
            misula(bm, x, y, 336, LACA, OURO, 0.62)
    for k in (-1, 1):
        for z, alto in ((284, 16), (318, 20)):
            caixa(bm, (350, 13, alto), lugar(0, k * 155, z), 2, LACA)
            caixa(bm, (13, 350, alto), lugar(k * 155, 0, z), 2, LACA)
        for j in range(7):   # o friso entre as vigas
            caixa(bm, (3, 6, 18), lugar(-120 + 40 * j, k * 155, 300), 0.5, OURO)
            caixa(bm, (6, 3, 18), lugar(k * 155, -120 + 40 * j, 300), 0.5, OURO)
    caixa(bm, (330, 20, 24), lugar(0, 0, 322), 3, LACA)      # a trave que carrega o sino
    telhado(bm, lugar(0, 0, 368), 250, 250, 170, 50, 150, telha=TELHA, madeira=LACA, ouro=OURO)
    return feito("SM_PavilhaoDoSino", bm, "Pedra", "Laca", "Telha", "Ouro")


# ── O muro: a capa de telha em módulo de 2 m, e o telhado comprido do salão ────────────────────────────────
def capa_do_muro():
    """Módulo de 200 cm, para um muro de até 50 cm de grossura; o zero é o alto do muro."""
    bm = bmesh.new()
    for lado in (-1, 1):
        beira, cume = Vector((0, lado * 62, -6)), Vector((0, 0, 30))
        cima = Vector((0, lado * 36, 62)).normalized()
        v = [bm.verts.new(Vector((x, 0, 0)) * CM + (ponto - cima * 2) * CM) for x, ponto in ((-100, beira), (100, beira), (100, cume), (-100, cume))]
        bm.faces.new(v).material_index = 0
        v = [bm.verts.new(Vector((x, 0, 0)) * CM + (ponto - cima * 9) * CM) for x, ponto in ((-100, beira), (100, beira), (100, cume), (-100, cume))]
        bm.faces.new(v).material_index = 0
        for k in range(10):
            x = Vector((-90 + 20 * k, 0, 0))
            pontos, raios = [], []
            for j in range(2):
                pontos += [x + beira.lerp(cume, j / 2), x + beira.lerp(cume, (j + 0.98) / 2)]
                raios += [5.8, 4.9]
            tubo(bm, pontos, raios, 8, 0)
            fora = (beira - cume).normalized()
            tubo(bm, [x + beira, x + beira + fora * 2.4], [6.5, 6.5], 14, 0)
            tubo(bm, [x + beira + fora * 2.2, x + beira + fora * 3.2], [3.4, 2.4], 10, 0)
        caixa(bm, (200, 5, 9), lugar(0, lado * 52, -15), 1, 1)
    caixa(bm, (200, 17, 20), lugar(0, 0, 22), 4, 0, 2)
    caixa(bm, (200, 56, 8), lugar(0, 0, -12), 1.5, 1)
    return feito("SM_CapaDoMuro", bm, "Telha", "Laca")


def telhado_do_salao():
    """A cobertura do templo, com 34 m de beirada e as mísulas na frente. O zero é o meio da beirada."""
    bm = bmesh.new()
    telhado(bm, lugar(), 1700, 480, 330, 75, 260, 23, telha=0, madeira=1, ouro=2)
    return feito("SM_TelhadoDoSalao", bm, "Telha", "Laca", "Ouro")


def coluna_do_salao():
    bm = bmesh.new()
    coluna(bm, 0, 0, 0, 430, 26, 0, 1, 2)
    misula(bm, 0, 0, 428, 1, 2, 1.15)
    return feito("SM_ColunaDoSalao", bm, "Pedra", "Laca", "Ouro")


# ── Pedra: balaustrada, degraus gastos, lajes, lanterna, rochedo ───────────────────────────────────────────
def balaustre(bm, x):
    caixa(bm, (19, 19, 96), lugar(x, 0, 0), 1.6, 0)
    for lado in (-1, 1):
        caixa(bm, (11, 1.6, 60), lugar(x, lado * 9.6, 18), 0.8, 0)
    girado(bm, [(0, 0), (8.5, 0), (8.5, 3), (6, 5), (7.5, 9), (9.6, 14), (9.2, 19), (6.5, 24), (3, 27), (0, 29)], lugar(x, 0, 96), 20, 0)
    for k in range(8):   # as pétalas do botão de lótus
        a = 2 * math.pi * k / 8
        petala = curva([(x + 8.6 * math.cos(a), 8.6 * math.sin(a), 101), (x + 10.8 * math.cos(a), 10.8 * math.sin(a), 109), (x + 7.6 * math.cos(a), 7.6 * math.sin(a), 118)], 3)
        tubo(bm, petala, [2.6, 3.0, 3.2, 3.2, 2.6, 1.8, 0.8][:len(petala)], 8, 0)


def balaustrada():
    """Módulo de 200 cm: um pilar na ponta esquerda e o painel até o próximo."""
    bm = bmesh.new()
    balaustre(bm, -100)
    caixa(bm, (184, 20, 12), lugar(1, 0, 0), 1.5, 0)
    caixa(bm, (182, 9, 40), lugar(0, 0, 12), 1, 0)
    for lado in (-1, 1):   # o painel lavrado: moldura e almofada
        for k in (-1, 1):
            caixa(bm, (76, 3, 26), lugar(k * 43, lado * 4.6, 19), 1.4, 0)
            caixa(bm, (58, 3, 14), lugar(k * 43, lado * 6.0, 25), 1.3, 0)
    for k in range(4):
        girado(bm, [(4.0, 0), (5.5, 3), (4.2, 8), (5.8, 13), (5.0, 17), (4.0, 20)], lugar(-66 + 44 * k, 0, 52), 14, 0)
    caixa(bm, (186, 13, 12), lugar(0, 0, 70), 3, 0, 2)
    return feito("SM_Balaustrada", bm, "Pedra")


def pilar_da_balaustrada():
    bm = bmesh.new()
    balaustre(bm, 0)
    return feito("SM_PilarDaBalaustrada", bm, "Pedra")


def escada():
    """Oito degraus de 15 x 35 cm com 4 m de largura, gastos no meio por séculos de passos. Sobe para +Y (o fundo)."""
    bm = bmesh.new()
    sorte = random.Random(7)
    for d in range(8):
        pedacos, x = [], -200.0
        while x < 199:
            largo = min(200 - x, sorte.uniform(85, 145))
            if 200 - x - largo < 40:
                largo = 200 - x
            pedacos.append((x, largo))
            x += largo
        for x0, largo in pedacos:
            tb = bmesh.new()
            nx, base, topo = 10, -4.0, 15.0 * (d + 1)
            fundo0, fundo1 = 35.0 * d - 1.5, 35.0 * (d + 1) + 6
            perfil = [(fundo0, base), (fundo0, topo - 4.4), (fundo0 + 0.6, topo - 1.4), (fundo0 + 2.8, topo), (fundo0 + 14, topo), (fundo1, topo), (fundo1, base)]
            colunas = []
            for i in range(nx + 1):
                x = x0 + 0.35 + (largo - 0.7) * i / nx
                gasto = 1.7 * math.exp(-(x / 95.0) ** 2) + 0.5 * noise.noise(Vector((x * 0.05, d * 3.1, 0)))
                coluna_ = []
                for k, (y, z) in enumerate(perfil):
                    cai = gasto * (1.0 if k in (2, 3) else 0.55 if k == 4 else 0.35 if k == 1 else 0.0)
                    recua = 0.7 * noise.noise(Vector((x * 0.13, d * 5.7, k))) if k in (1, 2) else 0.0
                    coluna_.append(tb.verts.new(Vector((x, y + recua + (cai * 0.5 if k == 2 else 0), z - cai)) * CM))
                colunas.append(coluna_)
            for a, b in zip(colunas, colunas[1:]):
                for k in range(len(perfil)):
                    j = (k + 1) % len(perfil)
                    tb.faces.new([a[k], b[k], b[j], a[j]])
            tb.faces.new(colunas[0])
            tb.faces.new(colunas[-1])
            juntar(bm, tb, None, 0)
    return feito("SM_Escada", bm, "Pedra", liso=40)


def lajes():
    """Um pano de 4 x 4 m de lajes desencontradas, cada uma um pouco fora do nível. O zero é a face de cima."""
    bm = bmesh.new()
    sorte = random.Random(5)
    for fila, (y0, fundo) in enumerate(((-200, 95), (-105, 110), (5, 90), (95, 105))):
        x, quebra = -200.0, 0
        while x < 199:
            largo = min(200 - x, sorte.choice((70, 95, 120, 140)))
            if 200 - x - largo < 45:
                largo = 200 - x
            m = lugar(x + largo / 2, y0 + fundo / 2, -12 + sorte.uniform(-0.5, 0.35), 0, sorte.uniform(-0.22, 0.22), sorte.uniform(-0.22, 0.22))
            caixa(bm, (largo - 1.1, fundo - 1.1, 12), m, 1.1, 0, 2)
            x += largo
    return feito("SM_Lajes", bm, "Pedra")


def lanterna_de_pedra():
    bm = bmesh.new()
    PEDRA, LUZ = 0, 1
    girado(bm, [(0, 0), (38, 0), (38, 10), (33, 14), (30, 20), (18, 26), (0, 26)], lugar(), 6, PEDRA)
    girado(bm, [(15, 0), (13, 8), (12, 32), (13, 56), (16, 64), (0, 64)], lugar(0, 0, 26), 24, PEDRA)
    girado(bm, [(12.4, 0), (15, 2), (15, 6), (12.4, 8)], lugar(0, 0, 54), 24, PEDRA)
    girado(bm, [(0, 0), (16, 0), (27, 8), (31, 11), (31, 17), (0, 17)], lugar(0, 0, 88), 6, PEDRA)
    for k in range(6):   # a câmara da luz: seis pilares e o fogo dentro
        a = math.radians(60 * k)
        caixa(bm, (7, 6, 30), lugar(20 * math.cos(a), 20 * math.sin(a), 104, 60 * k), 0.8, PEDRA)
    girado(bm, [(0, 0), (13, 0), (13, 27), (0, 27)], lugar(0, 0, 105), 6, LUZ)
    # O chapéu de seis pontas viradas.
    tb = bmesh.new()
    aneis = []
    for raio, z, vira in ((43, 0, 9), (44, 3.5, 10), (30, 11, 4), (17, 20, 1), (7, 28, 0)):
        aneis.append([tb.verts.new(Vector((raio * (0.91 + 0.09 * abs(math.cos(3 * a)) ** 2) * math.cos(a), raio * (0.91 + 0.09 * abs(math.cos(3 * a)) ** 2) * math.sin(a),
                                           z + vira * abs(math.cos(3 * a)) ** 5)) * CM) for a in (2 * math.pi * i / 48 for i in range(48))])
    for a, b in zip(aneis, aneis[1:]):
        for i in range(48):
            tb.faces.new([a[i], a[(i + 1) % 48], b[(i + 1) % 48], b[i]])
    tb.faces.new(aneis[0])
    tb.faces.new(aneis[-1])
    juntar(bm, tb, lugar(0, 0, 133), PEDRA)
    girado(bm, [(0, 0), (8, 0), (6, 3), (9, 8), (9, 13), (5, 18), (0, 22)], lugar(0, 0, 160), 20, PEDRA)
    return feito("SM_LanternaDePedra", bm, "Pedra", "Papel", liso=28)


def rochedo():
    bm = bmesh.new()
    bmesh.ops.create_icosphere(bm, subdivisions=5, radius=1.0)
    for v in bm.verts:
        n = v.co.normalized()
        grande = noise.fractal(n * 1.3 + Vector((3.1, 0, 0)), 1.0, 2.0, 4)
        lasca = noise.voronoi(n * 2.4)[0]
        r = 1.0 + 0.34 * grande + 0.42 * (lasca[1] - lasca[0]) + 0.05 * noise.fractal(n * 9, 1.0, 2.1, 3)
        v.co = Vector((n.x * 95 * r, n.y * 75 * r, max(-18.0, n.z * 80 * r))) * CM
    return feito("SM_Rochedo", bm, "Pedra", liso=24)


# ── O festival: lanterna de papel, poste, estandarte, tambor ───────────────────────────────────────────────
def lanterna_do_festival():
    """O zero é o gancho, por onde ela pende."""
    bm = bmesh.new()
    PAPEL, OURO, PANO = range(3)
    gomos, voltas = 14, 84
    aneis = []
    for k in range(17):
        f = math.pi * (0.13 + 0.74 * k / 16)
        aneis.append([bm.verts.new(Vector((23 * math.sin(f) * (0.94 + 0.06 * abs(math.sin(gomos * a / 2)) ** 0.7) * math.cos(a),
                                           23 * math.sin(f) * (0.94 + 0.06 * abs(math.sin(gomos * a / 2)) ** 0.7) * math.sin(a), -32 + 19 * math.cos(f))) * CM)
                      for a in (2 * math.pi * i / voltas for i in range(voltas))])
    for a, b in zip(aneis, aneis[1:]):
        for i in range(voltas):
            bm.faces.new([a[i], b[i], b[(i + 1) % voltas], a[(i + 1) % voltas]]).material_index = PAPEL
    for z in (-14.5, -49.5):
        girado(bm, [(0, -2.2), (10.5, -2.2), (11.2, -1), (11.2, 1), (10.5, 2.2), (0, 2.2)], lugar(0, 0, z), 28, OURO)
    tubo(bm, [(0, 0, 0), (0, 0, -13)], [0.5, 0.5], 6, OURO)
    girado(bm, [(0, 0), (2.4, 1), (3, 3), (2.4, 5), (0, 6)], lugar(0, 0, -58), 12, OURO)
    girado(bm, [(0, 0), (2.8, 0), (2.2, 12), (1.5, 21), (0, 21)], lugar(0, 0, -78), 18, PANO)
    return feito("SM_LanternaDoFestival", bm, "Papel", "Ouro", "Pano")


def poste():
    """Poste de 3,2 m com base de pedra e dois ganchos (a 80 cm do meio, a 2,9 m do chão)."""
    bm = bmesh.new()
    caixa(bm, (44, 44, 14), lugar(), 2, 0)
    caixa(bm, (32, 32, 22), lugar(0, 0, 14), 2.5, 0)
    girado(bm, [(8.5, 0), (8, 150), (7, 286), (0, 286)], lugar(0, 0, 36), 20, 1)
    girado(bm, [(0, 0), (9, 0), (10.5, 4), (7, 8), (8.5, 14), (5, 20), (0, 23)], lugar(0, 0, 320), 20, 2)
    caixa(bm, (186, 7, 9), lugar(0, 0, 293), 2, 1)
    for lado in (-1, 1):
        ponta = curva([(lado * 88, 0, 297), (lado * 98, 0, 299), (lado * 103, 0, 306), (lado * 98, 0, 313)], 5)
        tubo(bm, ponta, [3.6 - 2.2 * k / (len(ponta) - 1) for k in range(len(ponta))], 10, 1)
        apoio = curva([(lado * 6, 0, 262), (lado * 26, 0, 268), (lado * 44, 0, 293)], 5)
        tubo(bm, apoio, [3] * len(apoio), 8, 1)
        girado(bm, [(1.6, 0), (2.4, 1), (2.4, 4), (1.6, 5)], lugar(lado * 80, 0, 288), 10, 2)
    return feito("SM_Poste", bm, "Pedra", "Laca", "Ouro")


def mastro_do_estandarte():
    bm = bmesh.new()
    girado(bm, [(0, 0), (26, 0), (26, 8), (20, 13), (14, 26), (0, 26)], lugar(), 8, 0)
    perfil = []
    for k in range(13):   # bambu: os nós a cada 34 cm
        perfil += [(5.2 - 0.14 * k, 34 * k), (5.0 - 0.14 * k, 34 * k + 3), (4.9 - 0.14 * k, 34 * k + 30), (5.9 - 0.14 * k, 34 * k + 33)]
    girado(bm, perfil + [(0, 442)], lugar(0, 0, 20), 16, 1)
    girado(bm, [(0, 0), (4, 0), (6, 4), (3, 9), (5.5, 15), (2, 26), (0, 34)], lugar(0, 0, 460), 16, 2)
    tubo(bm, [(-6, -6, 436), (92, -6, 436)], [2.6, 2.2], 10, 1)
    girado(bm, [(0, 0), (3.6, 0), (3.6, 4), (0, 7)], lugar(92, -6, 436, 0, 0, 90), 12, 2)
    return feito("SM_Mastro", bm, "Pedra", "Bambu", "Ouro")


def pano_do_estandarte():
    """A bandeira comprida, com o UV inteiro (0 a 1, o alto em 1) para o emblema. O zero é o canto de cima, no mastro."""
    bm = bmesh.new()
    uv = bm.loops.layers.uv.new("UV")
    nu, nv, largo, alto = 14, 44, 80.0, 290.0
    grade = []
    for j in range(nv + 1):
        v = j / nv
        linha = []
        for i in range(nu + 1):
            u = i / nu
            onda = 5.5 * v ** 0.7 * math.sin(4.2 * u + 7.0 * v) + 2.6 * v * math.sin(11 * u - 5 * v)
            rasgo = 13 * max(0.0, noise.noise(Vector((u * 5.3, 1.7, 0)))) + 7 * abs(2 * u - 1) if j == nv else 0
            linha.append((bm.verts.new(Vector((largo * u * (1 - 0.03 * v), onda, -alto * v + rasgo)) * CM), (u, 1 - v)))
        grade.append(linha)
    for a, b in zip(grade, grade[1:]):
        for i in range(nu):
            cantos = [a[i], b[i], b[i + 1], a[i + 1]]
            f = bm.faces.new([c[0] for c in cantos])
            for l, c in zip(f.loops, cantos):
                l[uv].uv = c[1]
    return feito("SM_Estandarte", bm, "Pano", liso=60)


def tambor():
    bm = bmesh.new()
    LACA, COURO, OURO, MADEIRA = range(4)
    deitado = lugar(0, -42, 118, 0, -90)      # a pele de um lado olha para quem joga
    girado(bm, [(46, 0), (49, 1), (56, 18), (58.5, 42), (56, 66), (49, 83), (46, 84)], deitado, 48, LACA)
    for z, sinal in ((0, -1), (84, 1)):
        girado(bm, [(0, sinal * 1.4), (30, sinal * 1.2), (44, sinal * 0.6), (47.5, -sinal * 1.0), (50.6, -sinal * 6)], deitado @ lugar(0, 0, z), 48, COURO)
        for k in range(30):
            a = 2 * math.pi * k / 30
            m = deitado @ lugar(50.4 * math.cos(a), 50.4 * math.sin(a), z - sinal * 6.5, math.degrees(a)) @ lugar(ry=90)
            girado(bm, [(1.9, -1), (1.7, 0.6), (0, 1.7)], m, 8, OURO)
    for x in (-1, 1):
        for y in (-1, 1):
            perna = curva([(x * 30, y * 24, 74), (x * 44, y * 27, 48), (x * 46, y * 29, 20), (x * 54, y * 33, 0)], 5)
            tubo(bm, perna, [5.4] * len(perna), 10, LACA)
        caixa(bm, (8, 62, 8), lugar(x * 45, 0, 26), 1.5, LACA)
    for y in (-1, 1):
        caixa(bm, (96, 8, 8), lugar(0, y * 26, 40), 1.5, LACA)
    for k in (-1, 1):   # as baquetas, apoiadas na trave
        tubo(bm, [(k * 16 - 22, -30, 50), (k * 16 + 22, -33, 52)], [1.5, 1.3], 8, MADEIRA)
        girado(bm, [(0, -4), (3.6, -2.5), (4.2, 0), (3.6, 2.5), (0, 4)], lugar(k * 16 + 23, -33, 52, 0, 0, 90), 14, OURO)
    return feito("SM_Tambor", bm, "Laca", "Couro", "Ouro", "Madeira")


# ── O treino: boneco de madeira, suporte de armas ──────────────────────────────────────────────────────────
def boneco_de_treino():
    bm = bmesh.new()
    MADEIRA, FERRO = 0, 1
    girado(bm, [(0, 0), (10.5, 0), (11.5, 2), (11.5, 146), (10.5, 148), (0, 148)], lugar(0, 0, 14), 28, MADEIRA)
    for rz in (0, 90):
        caixa(bm, (112, 13, 13), lugar(0, 0, 0 if rz else 1, rz + 45), 2, MADEIRA)
    for k in range(4):
        a = math.radians(45 + 90 * k)
        tubo(bm, [(44 * math.cos(a), 44 * math.sin(a), 11), (10 * math.cos(a), 10 * math.sin(a), 52)], [4, 4], 8, MADEIRA)
    for z, giro in ((132, -17), (125, 17)):   # os dois braços de cima, o do meio e a perna dobrada
        m = lugar(0, 0, z, giro) @ lugar(rx=90)
        girado(bm, [(0, -16), (3.4, -16), (3.6, 4), (4.3, 22), (3.0, 42), (2.4, 46), (0, 47)], m, 16, MADEIRA)
    girado(bm, [(0, -16), (3.4, -16), (3.6, 4), (4.3, 22), (3.0, 42), (2.4, 46), (0, 47)], lugar(0, 0, 92) @ lugar(rx=90), 16, MADEIRA)
    perna = curva([(0, -4, 74), (0, -22, 71), (0, -37, 60), (0, -40, 42), (0, -47, 24)], 6)
    tubo(bm, perna, [4.6 - 1.4 * k / (len(perna) - 1) for k in range(len(perna))], 14, MADEIRA)
    for z in (30, 112, 152):
        girado(bm, [(11.4, 0), (12.3, 0.6), (12.3, 3.4), (11.4, 4)], lugar(0, 0, z), 28, FERRO)
    return feito("SM_BonecoDeTreino", bm, "Madeira", "Ferro")


def suporte_de_armas():
    """Cavalete com bastões, lanças e uma lâmina larga."""
    bm = bmesh.new()
    LACA, MADEIRA, FERRO, PANO, OURO = range(5)
    for x in (-88, 88):
        caixa(bm, (9, 9, 122), lugar(x, 0, 8), 1.5, LACA)
        caixa(bm, (12, 62, 9), lugar(x, 0, 0), 2, LACA)
        girado(bm, [(0, 0), (5, 0), (6, 3), (3.5, 7), (0, 10)], lugar(x, 0, 130), 14, OURO)
    for z, y in ((34, 4), (108, -4)):
        caixa(bm, (190, 7, 8), lugar(0, y, z), 1.5, LACA)
    armas = ("bastao", "lanca", "lamina", "lanca", "bastao", "lanca", "bastao")
    for k, tipo in enumerate(armas):
        x, comprido = -66 + 22 * k, (188, 205, 176)[("bastao", "lanca", "lamina").index(tipo)]
        m = lugar(x, 19, 0, 0, 9)
        girado(bm, [(0, 0), (1.6, 0), (1.6, comprido), (0, comprido)], m, 12, MADEIRA)
        if tipo == "bastao":
            for z in (0, comprido - 12):
                girado(bm, [(1.6, 0), (2.0, 0.4), (2.0, 11.6), (1.6, 12)], m @ lugar(0, 0, z), 12, FERRO)
            continue
        girado(bm, [(0, 0), (4.4, 1), (3.6, 8), (1.9, 15), (0, 15)], m @ lugar(0, 0, comprido - 15), 14, PANO)
        girado(bm, [(1.7, 0), (2.4, 1), (2.4, 5), (1.7, 6)], m @ lugar(0, 0, comprido - 1), 12, OURO)
        contorno = ([(0, 0), (3.6, 7), (2.6, 16), (0, 27), (-2.6, 16), (-3.6, 7)] if tipo == "lanca" else
                    [(-1.5, 0), (4, 5), (11, 20), (13, 36), (9, 50), (2, 58), (2.5, 42), (-1, 28), (-2.5, 12)])
        tb = bmesh.new()
        meio = [tb.verts.new(Vector((px * 0.25, dy, pz * 0.96 + 0.5)) * CM) for dy in (-0.55, 0.55) for px, pz in contorno]
        fio = [tb.verts.new(Vector((px, 0, pz)) * CM) for px, pz in contorno]
        n = len(contorno)
        for base in (0, n):
            tb.faces.new([meio[base + i] for i in range(n)])
            for i in range(n):
                tb.faces.new([fio[i], fio[(i + 1) % n], meio[base + (i + 1) % n], meio[base + i]])
        juntar(bm, tb, m @ lugar(0, 0, comprido + 4), FERRO)
    return feito("SM_SuporteDeArmas", bm, "Laca", "Madeira", "Ferro", "Pano", "Ouro")


# ── O salão: janela de treliça e porta; o varal de lanternas e o braseiro ──────────────────────────────────
def janela():
    """240 x 230 cm, com o papel aceso atrás da treliça. O zero é o meio da base, encostado na parede."""
    bm = bmesh.new()
    LACA, LUZ = 0, 1
    caixa(bm, (226, 3, 206), lugar(0, 1, 12), 0, LUZ)
    for lado in (-1, 1):
        caixa(bm, (14, 17, 230), lugar(lado * 113, -4, 0), 2, LACA)
        caixa(bm, (6, 9, 206), lugar(lado * 1.6, -3, 12), 1, LACA)
    caixa(bm, (262, 26, 13), lugar(0, -7, 0), 2.5, LACA)
    caixa(bm, (250, 20, 14), lugar(0, -5, 217), 2.5, LACA)
    for folha in (-1, 1):   # cada folha: uma moldura dentro da outra, ligadas por travessas
        x = folha * 54.5
        for l, a in ((104, 200), (72, 150), (40, 100)):
            for k in (-1, 1):
                caixa(bm, (3.2, 6, a), lugar(x + k * l / 2, -2.5, 115 - a / 2), 0.6, LACA)
                caixa(bm, (l + 3, 6, 3.2), lugar(x, -2.5, 115 + k * a / 2 - 1.6), 0.6, LACA)
        for k in (-1, 1):
            for z in (65, 115, 165):
                caixa(bm, (17, 5, 3), lugar(x + k * 44, -2.4, z - 1.5), 0.5, LACA)
                caixa(bm, (17, 5, 3), lugar(x + k * 28, -2.4, z - 1.5), 0.5, LACA)
            for dx in (-20, 20):
                caixa(bm, (3, 5, 26), lugar(x + dx, -2.4, 115 + k * 62.5 - 13), 0.5, LACA)
                caixa(bm, (3, 5, 26), lugar(x + dx, -2.4, 115 + k * 87 - 13), 0.5, LACA)
    return feito("SM_Janela", bm, "Laca", "Janela")


def porta_do_salao():
    """Quatro folhas, 440 x 390 cm: treliça acesa em cima, almofada lavrada embaixo."""
    bm = bmesh.new()
    LACA, LUZ, OURO, PEDRA = range(4)
    for lado in (-1, 1):
        caixa(bm, (24, 28, 390), lugar(lado * 214, -4, 0), 3, LACA)
    caixa(bm, (460, 28, 26), lugar(0, -4, 366), 3, LACA)
    caixa(bm, (452, 40, 14), lugar(0, -6, 0), 3, PEDRA)
    for f in range(4):
        x = -151.5 + 101 * f
        caixa(bm, (90, 3, 210), lugar(x, 1, 146), 0, LUZ)
        for k in (-1, 1):
            caixa(bm, (9, 10, 352), lugar(x + k * 45.5, -2, 14), 1.4, LACA)
        for z in (14, 130, 352):
            caixa(bm, (90, 10, 13), lugar(x, -2, z), 1.4, LACA)
        caixa(bm, (84, 6, 104), lugar(x, -1, 27), 1, LACA)
        caixa(bm, (66, 4, 84), lugar(x, -4.5, 37), 1.8, LACA)
        girado(bm, [(0, 0), (22, 0), (20, 2.4), (15, 3.2), (13, 1.6), (6, 2.4), (0, 3.6)], lugar(x, -6, 79, 0, 90), 28, OURO)
        for i in range(5):   # losangos
            for lado in (-1, 1):
                caixa(bm, (3, 5, 124), lugar(x, -2.4, 163 + 44 * i) @ lugar(ry=lado * 45) @ lugar(0, 0, -62), 0.5, LACA)
    # As pontas dos losangos passam da folha: some o que saiu do vão.
    for x, sinal in ((-203, -1), (203, 1)):
        bmesh.ops.bisect_plane(bm, geom=[g for g in bm.verts[:] + bm.edges[:] + bm.faces[:]], plane_co=Vector((x + sinal * 24, 0, 0)) * CM,
                               plane_no=(sinal, 0, 0), clear_outer=True)
    for k in (-1, 1):
        argola = [(k * 9 + 5 * math.sin(a), -11, 196 + 5 * math.cos(a)) for a in (2 * math.pi * j / 18 for j in range(19))]
        tubo(bm, argola, [0.9] * 19, 8, OURO)
    return feito("SM_PortaDoSalao", bm, "Laca", "Janela", "Ouro", "Pedra")


VARAL = 800.0, 62.0      # comprimento e barriga da corda; a planta pendura as lanternas nela


def varal():
    bm = bmesh.new()
    comprido, barriga = VARAL
    pontos = [(comprido * (t - 0.5), 0, -barriga * (1 - (2 * t - 1) ** 2)) for t in (k / 40 for k in range(41))]
    tubo(bm, pontos, [0.9] * 41, 6, 0)
    return feito("SM_Varal", bm, "Corda")


def braseiro():
    bm = bmesh.new()
    FERRO, BRASA = 0, 1
    girado(bm, [(0, 0), (18, 0), (36, 6), (48, 17), (53, 30), (56, 31), (56, 35), (50, 35), (45, 20), (30, 11), (0, 8)], lugar(0, 0, 62), 40, FERRO)
    for k in range(3):
        a = 2 * math.pi * k / 3 + math.pi / 6
        c, s = math.cos(a), math.sin(a)
        perna = curva([(46 * c, 46 * s, 88), (52 * c, 52 * s, 72), (38 * c, 38 * s, 46), (30 * c, 30 * s, 26), (44 * c, 44 * s, 6), (52 * c, 52 * s, 3)], 5)
        tubo(bm, perna, [4.2] * len(perna), 10, FERRO)
    girado(bm, [(31, -1.6), (34, -1.2), (34, 1.2), (31, 1.6), (31, -1.6)], lugar(0, 0, 30), 32, FERRO)
    sorte = random.Random(9)
    for k in range(46):   # carvões em brasa, amontoados
        a, r = sorte.uniform(0, 2 * math.pi), 40 * math.sqrt(sorte.random())
        tb = bmesh.new()
        bmesh.ops.create_icosphere(tb, subdivisions=1, radius=sorte.uniform(5.5, 9.5) * CM)
        for v in tb.verts:
            v.co *= sorte.uniform(0.75, 1.15)
        juntar(bm, tb, lugar(r * math.cos(a), r * math.sin(a), 88 + 11 * (1 - (r / 40) ** 2), sorte.uniform(0, 360), sorte.uniform(0, 360)), BRASA if k % 3 else FERRO)
    return feito("SM_Braseiro", bm, "Ferro", "Brasa", liso=20)


# ── O incensário, os vasos e o bambu ───────────────────────────────────────────────────────────────────────
def incensario():
    bm = bmesh.new()
    BRONZE, PEDRA, BRASA = range(3)
    girado(bm, [(0, 0), (100, 0), (100, 9), (92, 13), (92, 22), (0, 22)], lugar(), 8, PEDRA)
    girado(bm, [(0, 0), (34, 0), (58, 8), (70, 24), (73, 40), (70, 50), (72, 53), (78, 55), (78, 60), (71, 61), (66, 58), (64, 50), (0, 47)], lugar(0, 0, 70), 56, BRONZE)
    girado(bm, [(0, 0), (64.5, 0), (0, 3)], lugar(0, 0, 119), 40, BRASA)
    for z, r in ((92, 69.5), (112, 73.2)):
        girado(bm, [(r - 2, -2), (r + 1.6, -1.2), (r + 1.6, 1.2), (r - 2, 2)], lugar(0, 0, z), 56, BRONZE)
    for k in range(12):
        a = 2 * math.pi * k / 12
        m = lugar(72.4 * math.cos(a), 72.4 * math.sin(a), 102, math.degrees(a)) @ lugar(ry=90)
        girado(bm, [(5.4, -2), (5.4, 1.4), (3.6, 2.6), (2.4, 1.6), (0, 2.6)], m, 14, BRONZE)
    for k in range(3):
        a = 2 * math.pi * k / 3 - math.pi / 2
        c, s = math.cos(a), math.sin(a)
        perna = curva([(54 * c, 54 * s, 88), (70 * c, 70 * s, 72), (66 * c, 66 * s, 50), (57 * c, 57 * s, 36), (64 * c, 64 * s, 22)], 6)
        tubo(bm, perna, [15, 14.6, 14, 13.3, 12.6, 12, 11.4, 10.9, 10.4, 10, 9.6, 9.2, 8.9, 8.6, 8.4, 8.2, 8.1, 8.2, 8.6, 9.2, 10, 11, 12, 12.6, 12.8][:len(perna)], 14, BRONZE)
    for lado in (-1, 1):
        alca = curva([(lado * 72, -17, 128), (lado * 84, -19, 142), (lado * 90, -15, 168), (lado * 91, 0, 174), (lado * 90, 15, 168), (lado * 84, 19, 142), (lado * 72, 17, 128)], 5)
        tubo(bm, alca, [4.8] * len(alca), 12, BRONZE)
    sorte = random.Random(3)
    for k in range(26):   # as varetas de incenso, com a ponta acesa
        a, r = sorte.uniform(0, 2 * math.pi), 46 * math.sqrt(sorte.random())
        x, y, dx, dy, alto = r * math.cos(a), r * math.sin(a), sorte.uniform(-5, 5), sorte.uniform(-5, 5), sorte.uniform(28, 46)
        tubo(bm, [(x, y, 118), (x + dx, y + dy, 118 + alto)], [0.6, 0.5], 6, PEDRA)
        tubo(bm, [(x + dx, y + dy, 118 + alto), (x + dx * 1.05, y + dy * 1.05, 120 + alto)], [0.8, 0.5], 6, BRASA)
    return feito("SM_Incensario", bm, "Bronze", "Pedra", "Brasa")


def vaso(nome, alto, gordo, boca, tampa):
    bm = bmesh.new()
    perfil = [(0, 0), (gordo * 0.55, 0), (gordo * 0.62, alto * 0.03), (gordo * 0.80, alto * 0.24), (gordo * 0.98, alto * 0.50), (gordo, alto * 0.64),
              (gordo * 0.90, alto * 0.79), (boca * 1.06, alto * 0.88), (boca * 0.98, alto * 0.93), (boca * 1.16, alto * 0.97), (boca * 1.18, alto),
              (boca * 0.98, alto), (boca * 0.86, alto * 0.92), (gordo * 0.8, alto * 0.74), (gordo * 0.8, alto * 0.3), (0, alto * 0.1)]
    corpo = curva([(r, z, 0) for r, z in perfil[2:8]], 6)       # a barriga em curva, sem gomos
    girado(bm, perfil[:2] + [(p.x, p.y) for p in corpo] + perfil[8:], lugar(), 48, 0)
    if tampa:
        girado(bm, [(0, 0), (boca * 1.1, 0), (boca * 1.12, 1.5), (boca * 0.85, 4), (boca * 0.45, 5.5), (boca * 0.2, 6.5), (boca * 0.18, 8), (boca * 0.3, 10),
                    (boca * 0.2, 12), (0, 12.6)], lugar(0, 0, alto), 36, 0)
    corda = [(boca * 1.03 * math.cos(a), boca * 1.03 * math.sin(a), alto * 0.925) for a in (2 * math.pi * k / 36 for k in range(37))]
    tubo(bm, corda, [1.1] * 37, 8, 1)
    return feito(nome, bm, "Barro", "Corda")


def bambu():
    """Uma touceira de nove colmos, de 4 a 6 m, com a folhagem caída."""
    bm = bmesh.new()
    sorte = random.Random(11)
    for c in range(9):
        a, r = sorte.uniform(0, 2 * math.pi), sorte.uniform(8, 62)
        pe = Vector((r * math.cos(a), r * 0.7 * math.sin(a), 0))
        alto, grosso = sorte.uniform(400, 610), sorte.uniform(2.6, 4.2)
        tomba = Vector((sorte.uniform(-1, 1) + 0.9 * math.cos(a), sorte.uniform(-1, 1) + 0.6 * math.sin(a), 0)) * sorte.uniform(30, 75)

        def no_colmo(t):
            return pe + Vector((0, 0, alto * (t - 0.10 * t ** 3))) + tomba * t ** 2.2
        nos = int(alto / 31)
        pontos, raios = [], []
        for k in range(nos):
            t0, t1 = k / nos, (k + 1) / nos
            g = grosso * (1 - 0.72 * t0)
            pontos += [no_colmo(t0), no_colmo(t0 + 0.12 / nos), no_colmo(t1 - 0.1 / nos)]
            raios += [g * 1.2, g, g * 0.97]
        tubo(bm, pontos, raios, 9, 0)
        for k in range(int(nos * 0.36), nos):
            for _ in range(2 if k < nos * 0.6 else 3):
                p0, g = no_colmo(k / nos), sorte.uniform(0, 2 * math.pi)
                fora = Vector((math.cos(g), math.sin(g), sorte.uniform(0.1, 0.6)))
                comprido = sorte.uniform(28, 74)
                galho = [p0, p0 + fora * comprido * 0.5, p0 + fora * comprido - Vector((0, 0, comprido * 0.22))]
                tubo(bm, galho, [0.7, 0.5, 0.25], 4, 0)
                for _ in range(9):
                    t = sorte.uniform(0.35, 1.0)
                    base = galho[0].lerp(galho[1], t * 2) if t < 0.5 else galho[1].lerp(galho[2], t * 2 - 1)
                    f = (fora + Vector((sorte.uniform(-1, 1), sorte.uniform(-1, 1), sorte.uniform(-1.5, 0.1)))).normalized()
                    lado = f.cross(Vector((sorte.uniform(-0.6, 0.6), sorte.uniform(-0.6, 0.6), 1))).normalized()
                    l, w = sorte.uniform(13, 24), sorte.uniform(1.3, 2.1)
                    meio = base + f * l * 0.4 - Vector((0, 0, l * 0.05))
                    v = [bm.verts.new(q * CM) for q in (base, meio + lado * w, base + f * l - Vector((0, 0, l * 0.32)), meio - lado * w)]
                    bm.faces.new(v).material_index = 1
    return feito("SM_Bambu", bm, "Bambu", "Folha")


def chao_da_mata():
    """Um pano de 4 x 4 m de terra com relevo baixo e folha seca de bambu. A beira fica no zero, para um encostar no outro."""
    bm, sorte, n = bmesh.new(), random.Random(31), 26

    def z(x, y):
        beira = min(1.0, (200 - abs(x)) / 50, (200 - abs(y)) / 50)
        return max(0.0, beira) * (1.6 + 3.4 * noise.fractal(Vector((x / 85, y / 85, 3.1)), 1.0, 2.0, 4))
    pontos = [[bm.verts.new(Vector((x, y, z(x, y))) * CM) for x in (-200 + 400 * i / n for i in range(n + 1))] for y in (-200 + 400 * j / n for j in range(n + 1))]
    for a, b in zip(pontos, pontos[1:]):
        for i in range(n):
            bm.faces.new([a[i], a[i + 1], b[i + 1], b[i]])
    for _ in range(1300):
        x, y = sorte.uniform(-196, 196), sorte.uniform(-196, 196)
        if noise.noise(Vector((x / 60, y / 60, 9.0))) < sorte.uniform(-0.75, 0.25):      # em montes, com clareiras de terra
            continue
        a, l, w = sorte.uniform(0, 2 * math.pi), sorte.uniform(9, 19), sorte.uniform(1.1, 2.0)
        f, lado = Vector((math.cos(a), math.sin(a), sorte.uniform(-0.05, 0.22))), Vector((-math.sin(a), math.cos(a), sorte.uniform(-0.5, 0.5)))
        base = Vector((x, y, z(x, y) + sorte.uniform(0.3, 1.4)))
        v = [bm.verts.new(q * CM) for q in (base, base + f * l * 0.4 - lado * w, base + f * l, base + f * l * 0.4 + lado * w)]
        bm.faces.new(v).material_index = sorte.choice((1, 1, 1, 2, 2, 3))
    return feito("SM_ChaoDaMata", bm, "Terra", "Madeira", "Corda", "Folha")


def capim():
    """Uma touceira de capim da mata, de meio metro."""
    bm, sorte = bmesh.new(), random.Random(17)
    for _ in range(46):
        a, alto, sai, w = sorte.uniform(0, 2 * math.pi), sorte.uniform(26, 58), sorte.uniform(10, 42), sorte.uniform(0.9, 1.7)
        pe = Vector((sorte.uniform(-9, 9), sorte.uniform(-9, 9), -2))
        fora, lado = Vector((math.cos(a), math.sin(a), 0)), Vector((-math.sin(a), math.cos(a), 0))
        antes = None
        for k in range(6):
            t = k / 5
            meio = pe + fora * sai * t ** 1.6 + Vector((0, 0, alto * (1.35 * t - 0.6 * t * t)))
            agora = [bm.verts.new((meio + lado * s * w * (1 - t) ** 0.6) * CM) for s in (-1, 1)] if k < 5 else [bm.verts.new(meio * CM)]
            if antes:
                bm.faces.new([antes[0], antes[1], *reversed(agora)])
            antes = agora
    return feito("SM_Capim", bm, "Folha")


def vigas_em_chamas():
    """O madeirame de um telhado que veio abaixo e atravessa o pátio (o comprido é o Y): duas vigas quebradas, caibros, telhas soltas e as labaredas."""
    bm, sorte = bmesh.new(), random.Random(100)
    for y, x, comprida, rz, rx, z in ((-235, -10, 520, 4, 3, 6), (250, 14, 500, -5, -4, 4)):
        caixa(bm, (30, comprida, 30), lugar(x, y, z, rz, rx), 2.5, 0)
        for k in range(3):          # o que ainda está em brasa na madeira
            caixa(bm, (31.5, 34, 9), lugar(x, y + (k - 1) * 150, z + 9 + k * 3, rz, rx), 1.0, 1)
    for k in range(17):
        y = -440 + 55 * k
        caixa(bm, (11, sorte.uniform(90, 170), 11), lugar(sorte.uniform(-55, 55), y, sorte.uniform(0, 30), sorte.uniform(35, 145), sorte.uniform(-20, 20)), 1.0, 0)
    for _ in range(46):
        caixa(bm, (20, 27, 3), lugar(sorte.uniform(-85, 85), sorte.uniform(-470, 470), 0, sorte.uniform(0, 360), sorte.uniform(-12, 12)), 0.6, 2)
    uv = bm.loops.layers.uv.new("UV")
    for f in bm.faces:              # a mesma conta da oficina: aqui ela não a faz, por causa do UV das labaredas
        n = [abs(c) for c in f.normal]
        a, b = (0, 1) if n[2] >= max(n[0], n[1]) else (0, 2) if n[1] >= n[0] else (1, 2)
        for l in f.loops:
            l[uv].uv = (l.vert.co[a], l.vert.co[b])
    for y0, x0, e in ((-420, 6, 0.8), (-270, -20, 1.15), (-110, 14, 0.75), (60, -6, 1.2), (215, 16, 0.85), (380, -10, 1.1)):
        for k, (dx, dy, largo, alto) in enumerate(((-14, 6, 95, 120), (18, -8, 80, 95), (2, 14, 60, 70))):
            x, y, m, h = x0 + dx * e, y0 + dy * e, largo * e / 2, 14 + alto * e
            f = bm.faces.new([bm.verts.new(Vector(p) * CM) for p in ((x - m, y, 10), (x + m, y, 10), (x + m, y, h), (x - m, y, h))])
            f.material_index = 3
            for l, (u, w) in zip(f.loops, ((0, 0), (1, 0), (1, 1), (0, 1))):
                l[uv].uv = (1 - u if k % 2 else u, w)
    return feito("SM_VigasEmChamas", bm, "Madeira", "Brasa", "Telha", "Chama")


PECAS = {
    "SM_VigasEmChamas": (vigas_em_chamas, ((25, 16, 1.6), (80, 14, 1.6))),
    "SM_PortaoVazado": (lambda: portao(True), ((-20, 10, 1.7),)),
    "SM_ChaoDaMata": (chao_da_mata, ((25, 34, 1.7),)), "SM_Capim": (capim, ((20, 14, 2.0),)),
    "SM_Portao": (portao, ((0, 8, 1.7), (32, 14, 1.8))), "SM_FolhaDoPortao": (folha_do_portao, ((20, 8, 1.8),)),
    "SM_PavilhaoDoSino": (pavilhao_do_sino, ((28, 10, 1.9),)), "SM_Sino": (sino, ((20, 6, 1.9),)), "SM_Malho": (malho, ((25, 12, 1.9),)),
    "SM_CapaDoMuro": (capa_do_muro, ((25, 18, 1.8),)), "SM_TelhadoDoSalao": (telhado_do_salao, ((22, 12, 1.4),)),
    "SM_ColunaDoSalao": (coluna_do_salao, ((25, 4, 1.9),)), "SM_Balaustrada": (balaustrada, ((25, 14, 1.8),)),
    "SM_PilarDaBalaustrada": (pilar_da_balaustrada, ()), "SM_Escada": (escada, ((25, 24, 1.7),)), "SM_Lajes": (lajes, ((25, 34, 1.7),)),
    "SM_LanternaDePedra": (lanterna_de_pedra, ((20, 10, 1.9),)), "SM_Rochedo": (rochedo, ((25, 16, 1.9),)),
    "SM_LanternaDoFestival": (lanterna_do_festival, ((20, 4, 2.0),)), "SM_Poste": (poste, ((20, 6, 1.8),)),
    "SM_Mastro": (mastro_do_estandarte, ()), "SM_Estandarte": (pano_do_estandarte, ((20, 6, 1.7),)), "SM_Tambor": (tambor, ((28, 12, 2.0),)),
    "SM_BonecoDeTreino": (boneco_de_treino, ((35, 10, 1.9),)), "SM_SuporteDeArmas": (suporte_de_armas, ((22, 10, 1.8),)),
    "SM_Incensario": (incensario, ((20, 16, 1.9),)), "SM_VasoGrande": (lambda: vaso("SM_VasoGrande", 92, 37, 17, False), ((20, 14, 2.0),)),
    "SM_Vaso": (lambda: vaso("SM_Vaso", 44, 19, 9, True), ((20, 14, 2.0),)), "SM_Bambu": (bambu, ((20, 6, 1.6),)),
    "SM_Janela": (janela, ((15, 6, 1.8),)), "SM_PortaDoSalao": (porta_do_salao, ((15, 6, 1.8),)),
    "SM_Varal": (varal, ()), "SM_Braseiro": (braseiro, ((20, 22, 2.1),)),
}

if __name__ == "__main__":
    entregar([(faz(), vistas) for nome, (faz, vistas) in PECAS.items() if not SO_ESTAS or nome in SO_ESTAS], "Templo")

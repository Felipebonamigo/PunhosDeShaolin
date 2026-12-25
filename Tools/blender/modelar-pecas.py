# PUNHOS DE SHAOLIN — as peças pequenas nossas, feitas de contas no Blender (sem asset de ninguém):
#   SM_Estrela     a estrela de metal do Mestre Sombra (16 cm)
#   SM_Capuz       o capuz do clã, para prender no osso da cabeça do Manny
#   SM_Mantelete   a gola larga que cai nos ombros, por baixo do capuz (no alto do tronco)
#   SM_Faixa       a faixa da cintura, com o nó de lado e as duas pontas caídas
#   SM_Bule        o bule de barro do chá (cura)
#   SM_Pergaminho  o pergaminho enrolado (chi)
#   SM_Bastao      o bastão do Shen, de 180 cm (o zero é onde a mão direita pega, a 50 cm do pé)
#   SM_Pedestal    o pedestal de pedra com pétalas de lótus, onde os monges ficam no menu
#   SM_Flecha      a flecha do Arqueiro, de 80 cm, mais grossa do que uma de verdade (o zero é onde ela cruza o arco baixo)
#   SM_Caveira     a caveira do Feiticeiro, de boca aberta e com brasa nos olhos e na garganta (o rosto olha para +X)
# Uso, da raiz:  blender -b --factory-startup -P Tools/blender/modelar-pecas.py -- [pasta das fotos [só estas peças]]
# Escreve os FBX em Art/Pecas/ (fora do Git); quem importa é o script de montagem do cartão. Com a pasta das fotos,
# renderiza cada peça na CPU, com poucos fios, para conferir sem pesar na máquina.
import math
import os
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oficina import CM, curva, entregar, juntar, material, objeto, torno, tubo


# ── 1. A estrela: quatro lâminas curtas em volta de um anel, com o fio nas bordas ──────────────────────────
def estrela():
    bm = bmesh.new()
    pontas, furo, fio = 4, 1.15, 0.03
    # O contorno: ponta fina, cintura funda, e um dente leve no lado de trás de cada lâmina (o giro).
    contorno = []
    for i in range(pontas):
        a = 2 * math.pi * i / pontas
        for graus, raio in ((-45, 2.7), (-24, 3.1), (-7, 5.6), (0, 8.0), (4, 5.4), (16, 2.9), (30, 2.45)):
            contorno.append((a + math.radians(graus), raio))
    n = len(contorno)

    def anel(raio_de, z):
        return [bm.verts.new((raio_de(r) * CM * math.cos(a), raio_de(r) * CM * math.sin(a), z(r) * CM)) for a, r in contorno]
    grosso = 0.32
    fora_c, fora_b = anel(lambda r: r, lambda r: fio), anel(lambda r: r, lambda r: -fio)
    meio_c, meio_b = (anel(lambda r: 1.9 + (r - 1.9) * 0.42, lambda r, s=s: s * grosso) for s in (1, -1))
    furo_c, furo_b = (anel(lambda r: furo, lambda r, s=s: s * grosso) for s in (1, -1))
    for a, b in ((furo_c, meio_c), (meio_c, fora_c), (fora_c, fora_b), (fora_b, meio_b), (meio_b, furo_b), (furo_b, furo_c)):
        for i in range(n):
            j = (i + 1) % n
            bm.faces.new([a[i], a[j], b[j], b[i]])
    return objeto("SM_Estrela", bm, [material("Metal", (0.35, 0.36, 0.38), 1.0, 0.28)], 12.0)


# ── 2. O capuz: pano por fora e forro por dentro, em arco sobre o rosto e caindo nos ombros ────────────────
# O zero é a base do crânio (o osso "head" do Manny); aqui o Z sobe e o rosto olha para -Y.
def capuz():
    bm = bmesh.new()
    fatias, camadas = 56, 40
    # (altura, raio de lado, raio de trás, quanto o centro vai para trás)
    perfil = [(22.5, 0.5, 0.5, 4.0), (21.9, 4.6, 5.0, 3.6), (19.8, 8.6, 9.2, 2.8), (16.2, 11.2, 12.2, 2.0),
              (11.0, 12.4, 14.0, 1.3), (5.5, 12.4, 14.0, 1.0), (0.5, 12.0, 13.2, 1.0), (-4.5, 12.8, 13.4, 0.8),
              (-8.0, 13.6, 13.6, 0.6), (-11.0, 14.2, 13.8, 0.4)]   # o resto da queda é o mantelete
    testa, meio, queixo = 15.2, 5.0, -11.0   # onde o arco do rosto começa, onde é mais largo e onde quase fecha

    def abertura(z):
        if z >= testa:
            return 0.0
        if z >= meio:
            return 45.0 * math.sqrt(1 - ((z - meio) / (testa - meio)) ** 2)
        t = (meio - z) / (meio - queixo)
        return 45.0 - 37.0 * t * t * (3 - 2 * t)

    def no_perfil(t):
        x = t * (len(perfil) - 1)
        i = min(int(x), len(perfil) - 2)
        u, p = x - i, [perfil[max(i - 1, 0)], perfil[i], perfil[i + 1], perfil[min(i + 2, len(perfil) - 1)]]
        return [0.5 * (2 * b + (c - a) * u + (2 * a - 5 * b + 4 * c - d) * u * u + (3 * b - a - 3 * c + d) * u ** 3)
                for a, b, c, d in zip(*p)]

    def ponto(c, f, dentro):
        z, lado, tras, recuo = no_perfil(c / camadas)
        lado, tras = max(lado, 0.3), max(tras, 0.3)
        a = math.radians(abertura(z))
        g = a + (2 * math.pi - 2 * a) * f / fatias   # 0 = rosto (-Y)
        s, k = math.sin(g), -math.cos(g)
        # As dobras: fundas onde o pano cai, um fio delas atrás da cabeça.
        queda = max(0.0, min(1.0, (2.0 - z) / 14.0))
        dobra = (1 + (0.018 + 0.05 * queda) * math.sin(g * 9 + 0.6 + z * 0.05) + (0.008 + 0.035 * queda) * math.sin(g * 16 + 2.1)
                 + 0.02 * math.sin(g * 2 + 1.0) * queda)
        # A beira do arco avança e engrossa: é ela que faz a sombra sobre o rosto.
        perto = min(f, fatias - f) / fatias
        cupula = max(0.0, min(1.0, (22.0 - z) / 5.0))
        beira = math.exp(-(perto / 0.055) ** 2) * cupula * (1 - 0.75 * queda)
        casca = 0.6 if dentro else 0.0
        x = (lado * dobra - casca) * s
        y = (tras * dobra - casca) * k if k > 0 else (lado * dobra - casca) * k
        # O pano que sobra no alto cai para trás.
        sobra = math.exp(-((z - 18.0) / 3.2) ** 2) * max(0.0, k) ** 2
        return Vector((x * (1 + 0.05 * beira), y + recuo - 3.4 * beira + 2.4 * sobra, z - 1.2 * sobra + (0.5 if not dentro else 0) * beira)) * CM

    alturas = [no_perfil(c / camadas)[0] for c in range(camadas + 1)]
    grades = [[[bm.verts.new(ponto(c, f, dentro)) for f in range(fatias + 1)] for c in range(camadas + 1)] for dentro in (False, True)]
    for lado_, g in enumerate(grades):
        for c in range(camadas):
            for f in range(fatias):
                face = [g[c][f], g[c][f + 1], g[c + 1][f + 1], g[c + 1][f]]
                bm.faces.new(face if lado_ == 0 else face[::-1]).material_index = lado_
    fora, dentro = grades
    for c in range(camadas):
        if alturas[c + 1] < testa:   # acima da testa o pano é inteiro: não há beira
            for f in (0, fatias):
                bm.faces.new([fora[c][f], fora[c + 1][f], dentro[c + 1][f], dentro[c][f]])
    for f in range(fatias):
        bm.faces.new([fora[camadas][f], fora[camadas][f + 1], dentro[camadas][f + 1], dentro[camadas][f]])
    bm.faces.new(fora[0][:fatias]).material_index = 0   # o topo: um botão de 6 mm, por fora e por dentro
    bm.faces.new(dentro[0][:fatias][::-1]).material_index = 1
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.00005)
    return objeto("SM_Capuz", bm, [material("Pano", (0.02, 0.018, 0.024), 0.0, 0.85), material("Forro", (0.004, 0.003, 0.005), 0.0, 0.95)], 60.0)


# ── 2b. O mantelete: fica parado nos ombros enquanto a cabeça vira. O zero é a base do pescoço (neck_01) ────
def mantelete():
    bm = bmesh.new()
    fatias, camadas = 72, 22
    # (altura, raio de lado, raio da frente e de trás, quanto o centro vai para trás): gola de pé, ombro, queda
    perfil = [(9.0, 11.6, 11.4, 1.2), (5.0, 11.2, 11.0, 1.0), (1.5, 13.4, 12.4, 0.8), (-1.5, 18.2, 14.2, 0.4),
              (-5.0, 22.8, 15.8, 0.2), (-10.0, 25.8, 17.0, 0.0), (-17.0, 27.4, 17.8, 0.0), (-24.0, 28.6, 18.6, 0.0)]

    def ponto(c, f, dentro):
        x = c / camadas * (len(perfil) - 1)
        i = min(int(x), len(perfil) - 2)
        u, p = x - i, [perfil[max(i - 1, 0)], perfil[i], perfil[i + 1], perfil[min(i + 2, len(perfil) - 1)]]
        z, lado, fundo, recuo = [0.5 * (2 * b + (c_ - a) * u + (2 * a - 5 * b + 4 * c_ - d) * u * u + (3 * b - a - 3 * c_ + d) * u ** 3)
                                 for a, b, c_, d in zip(*p)]
        g = 2 * math.pi * f / fatias
        queda = max(0.0, min(1.0, (1.0 - z) / 22.0))
        dobra = 1 + (0.012 + 0.055 * queda) * math.sin(g * 11 + 0.8 + z * 0.03) + 0.03 * queda * math.sin(g * 19 + 1.7)
        casca = 0.6 if dentro else 0.0
        # A barra acaba em pontas gastas; na frente ela sobe um pouco.
        barra = queda ** 3 * (1.6 * math.sin(g * 7 + 0.4) + 1.1 * math.sin(g * 23) + 2.5 * max(0.0, math.cos(g)))
        return Vector(((lado * dobra - casca) * math.sin(g), -(fundo * dobra - casca) * math.cos(g) + recuo, z + barra)) * CM

    grades = [[[bm.verts.new(ponto(c, f, dentro)) for f in range(fatias)] for c in range(camadas + 1)] for dentro in (False, True)]
    for n, g in enumerate(grades):
        for c in range(camadas):
            for f in range(fatias):
                h = (f + 1) % fatias
                face = [g[c][f], g[c][h], g[c + 1][h], g[c + 1][f]]
                bm.faces.new(face if n == 0 else face[::-1]).material_index = n
    fora, dentro = grades
    for c, vira in ((0, True), (camadas, False)):
        for f in range(fatias):
            h = (f + 1) % fatias
            face = [fora[c][f], fora[c][h], dentro[c][h], dentro[c][f]]
            bm.faces.new(face[::-1] if vira else face)
    return objeto("SM_Mantelete", bm, [bpy.data.materials["Pano"], bpy.data.materials["Forro"]], 60.0)


# ── 2c. A faixa: três voltas de pano na cintura, o nó do lado esquerdo e as pontas até o joelho ─────────────
def faixa():
    bm = bmesh.new()
    fatias, camadas = 64, 14

    def volta(g, h):
        """O pano enrolado na cintura: h de 0 (embaixo) a 1 (em cima)."""
        prega = 0.55 * math.sin(h * 3 * 2 * math.pi + 0.5 * math.sin(g * 2)) + 0.25 * math.sin(g * 13 + h * 9)
        gordo = 1.1 * math.sin(math.pi * h) ** 0.5
        z = -5.5 + 11 * h + 0.9 * math.sin(g + 0.6)
        return Vector(((16.0 + prega * 0.4 + gordo) * math.sin(g), -(12.6 + prega * 0.4 + gordo) * math.cos(g), z)) * CM
    grade = [[bm.verts.new(volta(2 * math.pi * f / fatias, c / camadas)) for f in range(fatias)] for c in range(camadas + 1)]
    for c in range(camadas):
        for f in range(fatias):
            h = (f + 1) % fatias
            bm.faces.new([grade[c][f], grade[c][h], grade[c + 1][h], grade[c + 1][f]])
    # O nó: duas voltas grossas cruzadas, na frente e à esquerda dele (+X no Blender).
    a = math.radians(38)
    no = Vector((17.0 * math.sin(a), -13.6 * math.cos(a), 0.0))
    fora = Vector((math.sin(a), -math.cos(a), 0.0))
    lado = Vector((math.cos(a), math.sin(a), 0.0))
    for giro, raio in ((0.5, 2.3), (-0.7, 2.0)):
        eixo = lado * math.cos(giro) + Vector((0, 0, 1)) * math.sin(giro)
        tubo(bm, curva([no - eixo * 4.0 - fora * 0.6, no - eixo * 2.0 + fora * 1.4, no + eixo * 2.0 + fora * 1.4, no + eixo * 4.0 - fora * 0.6], 5),
             [raio * (0.55 + 0.45 * math.sin(math.pi * i / 15)) for i in range(16)], 12, 0, 0.8)
    # As pontas: fitas largas que caem retas, com uma onda e o fim cortado em diagonal.
    for desvio, comprido, larga, fase in ((-1.8, 44.0, 6.4, 0.0), (2.2, 36.0, 6.0, 1.9)):
        partes, trama, colunas = 18, [], 5
        for i in range(partes + 1):
            t = i / partes
            centro = no + lado * (desvio + 1.4 * math.sin(t * 5 + fase)) + fora * (1.2 + 1.6 * math.sin(t * 7 + fase) * t - 1.5 * t) - Vector((0, 0, 1.5 + comprido * t))
            meia = larga * 0.5 * (0.45 + 0.55 * min(1.0, t * 4))
            trama.append([bm.verts.new((centro + lado * (meia * (2 * k / colunas - 1)) + fora * (0.5 * math.sin(k * 1.9 + t * 6))
                                        - Vector((0, 0, 2.4 * k / colunas * (t > 0.97)))) * CM) for k in range(colunas + 1)])
        for u, v in zip(trama, trama[1:]):
            for k in range(colunas):
                bm.faces.new([u[k], u[k + 1], v[k + 1], v[k]])
    o = objeto("SM_Faixa", bm, [material("Seda", (0.55, 0.30, 0.04), 0.0, 0.42)], 60.0)
    e = o.modifiers.new("Espessura", "SOLIDIFY")
    e.thickness, e.offset = 0.35 * CM, 0
    bpy.context.view_layer.objects.active = o
    bpy.ops.object.modifier_apply(modifier=e.name)
    return o


# ── 3. O bule de barro: bojo baixo, bico curto, tampa com botão e alça de bambu por cima ───────────────────
def bule():
    bm = bmesh.new()
    torno(bm, [(0, 0.0), (4.4, 0.0), (4.9, 0.3), (5.1, 0.7), (7.2, 2.2), (8.3, 4.4), (8.4, 6.0), (7.6, 8.0), (5.9, 9.4),
               (4.4, 10.0), (4.2, 10.35), (3.7, 10.35), (3.6, 9.8), (0, 9.7)])
    # A tampa, com uma folga que faz a linha escura.
    torno(bm, [(0, 10.0), (3.95, 10.4), (4.15, 10.65), (4.0, 10.95), (2.9, 11.6), (1.3, 12.0), (0.75, 12.2), (0.7, 12.6), (1.25, 13.1),
               (1.3, 13.6), (0.85, 14.0), (0, 14.1)])
    bico = curva([(6.6, 0, 3.9), (9.6, 0, 5.0), (11.4, 0, 7.4), (13.2, 0, 9.6)], 6)
    tubo(bm, bico, [2.1 - 1.15 * i / (len(bico) - 1) for i in range(len(bico))], 18)
    # As orelhas de barro onde a alça prende.
    for y in (-1, 1):
        tubo(bm, curva([(0, y * 6.0, 8.6), (0, y * 7.2, 10.0), (0, y * 6.9, 11.2), (0, y * 5.6, 10.2)], 5), [0.55] * 16, 10)
    alca = curva([(0, -6.8, 10.4), (0, -7.4, 14.2), (0, -5.2, 18.6), (0, 0, 20.6), (0, 5.2, 18.6), (0, 7.4, 14.2), (0, 6.8, 10.4)], 7)
    # Os nós do bambu.
    tubo(bm, alca, [0.62 + (0.16 if i % 9 == 4 else 0.0) for i in range(len(alca))], 12, 1)
    return objeto("SM_Bule", bm, [material("Barro", (0.23, 0.075, 0.035), 0.0, 0.55), material("Bambu", (0.33, 0.21, 0.08), 0.0, 0.5)], 35.0)


# ── 4. O pergaminho: dois rolos de papel nas varas, com a fita amarrada ────────────────────────────────────
def pergaminho():
    bm = bmesh.new()

    def rolo(x, z, raio, meia):
        """Papel enrolado: a espiral aparece nas pontas."""
        voltas, passos = 4.2, 96
        perfil = []
        for i in range(passos + 1):
            t = i / passos
            a, r = t * voltas * 2 * math.pi, 0.95 + (raio - 0.95) * t
            perfil.append((x + r * math.cos(a), z + r * math.sin(a)))
        for a, b in zip(perfil, perfil[1:]):
            v = [bm.verts.new((px * CM, y * CM, pz * CM)) for (px, pz), y in ((a, -meia), (b, -meia), (b, meia), (a, meia))]
            bm.faces.new(v).material_index = 0
        # Vara com botões torneados.
        pontos = [(0.0, 0.0), (0.75, 0.0), (0.75, 1.2), (1.25, 1.6), (1.35, 2.3), (0.95, 2.9), (0.7, 3.2), (0, 3.4)]
        for lado in (-1, 1):
            tb = bmesh.new()
            torno(tb, pontos, 20)
            m = bpy.data.meshes.new("t")
            tb.transform(Matrix.Translation(Vector((x, lado * (meia - 0.9), z)) * CM) @ Matrix.Rotation(-lado * math.pi / 2, 4, "X"))
            tb.to_mesh(m)
            antes = len(bm.faces)
            bm.from_mesh(m)
            bm.faces.ensure_lookup_table()
            for f in bm.faces[antes:]:
                f.material_index = 1
            tb.free()
    rolo(0.0, 3.1, 3.1, 13.0)
    # A folha solta que acabou de desenrolar, encostada no rolo.
    folha = [(3.05, 3.1), (3.3, 1.7), (4.2, 0.6), (5.8, 0.12), (7.6, 0.25), (9.0, 0.9)]
    for a, b in zip(folha, folha[1:]):
        v = [bm.verts.new((px * CM, y * CM, pz * CM)) for (px, pz), y in ((a, -13), (b, -13), (b, 13), (a, 13))]
        bm.faces.new(v).material_index = 0
    # A fita vermelha no meio, com o laço caído.
    anel = [(3.28 * math.cos(a), 0, 3.1 + 3.28 * math.sin(a)) for a in (2 * math.pi * i / 40 for i in range(41))]
    for a, b in zip(anel, anel[1:]):
        v = [bm.verts.new(Vector((p[0], y, p[2])) * CM) for p, y in ((a, -1.3), (b, -1.3), (b, 1.3), (a, 1.3))]
        bm.faces.new(v).material_index = 2
    for y, fim in ((-0.6, -3.4), (0.6, 2.8)):
        ponta = curva([(-3.2, y, 4.2), (-4.6, y * 1.8, 3.0), (-5.0, fim * 0.7, 1.2), (-6.4, fim, 0.15)], 5)
        for a, b in zip(ponta, ponta[1:]):
            v = [bm.verts.new((p + Vector((0, d, 0))) * CM) for p, d in ((a, -0.7), (b, -0.7), (b, 0.7), (a, 0.7))]
            bm.faces.new(v).material_index = 2
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.0002)
    o = objeto("SM_Pergaminho", bm, [material("Papel", (0.62, 0.50, 0.31), 0.0, 0.8), material("Madeira", (0.09, 0.03, 0.015), 0.0, 0.4),
                                     material("Fita", (0.42, 0.012, 0.012), 0.0, 0.5)], 40.0)
    # Papel e fita são folhas: ganham espessura para não sumir de um lado.
    e = o.modifiers.new("Espessura", "SOLIDIFY")
    e.thickness = 0.06 * CM
    e.offset = 0
    bpy.context.view_layer.objects.active = o
    bpy.ops.object.modifier_apply(modifier=e.name)
    return o


# ── 5. O bastão: vara clara, mais fina na ponta, com nós, ponteiras de bronze e couro onde a mão direita pega ──
def bastao():
    bm = bmesh.new()
    pe, ponta, passos = -50.0, 130.0, 90
    nos = (-31.0, -6.0, 23.0, 57.0, 88.0, 111.0)
    pontos, raios = [], []
    for i in range(passos + 1):
        z = pe + (ponta - pe) * i / passos
        # Madeira de verdade não é régua: um arco leve, de 4 mm, e os nós do galho.
        pontos.append((0.35 * math.sin(math.pi * i / passos), 0.18 * math.sin(2.7 * math.pi * i / passos), z))
        raios.append(1.72 - 0.42 * i / passos + sum(0.16 * math.exp(-((z - n) / 1.1) ** 2) for n in nos))
    tubo(bm, pontos, raios, 20)
    for baixo, alto, r, vira in ((pe, pe + 11.0, 1.95, False), (ponta - 9.0, ponta, 1.55, True)):
        perfil = [(0, -0.5), (r * 0.8, -0.45), (r + 0.12, 0.1), (r + 0.12, 1.2), (r - 0.05, 1.5), (r - 0.05, 2.3), (r + 0.1, 2.6)]
        fim = alto - baixo
        perfil += [(r + 0.06, fim - 1.4), (r + 0.22, fim - 1.1), (r + 0.22, fim - 0.3), (r - 0.2, fim), (0, fim)]
        tb = bmesh.new()
        torno(tb, perfil, 24)
        juntar(bm, tb, Matrix.Translation((0, 0, alto * CM)) @ Matrix.Rotation(math.pi, 4, "X") if vira else Matrix.Translation((0, 0, baixo * CM)), 1)
    # A tira de couro em espiral: 5 mm de vão entre as voltas mostra a madeira.
    for de, ate in ((-13.0, 13.0), (36.0, 47.0)):
        voltas = (ate - de) / 2.0
        n = int(voltas * 18)
        espiral = [(2.0 * math.cos(2 * math.pi * voltas * k / n), 2.0 * math.sin(2 * math.pi * voltas * k / n), de + (ate - de) * k / n) for k in range(n + 1)]
        i0 = int((de - pe) / (ponta - pe) * passos)
        espiral = [((raios[i0] + 0.02) / 2.0 * x + pontos[i0][0], (raios[i0] + 0.02) / 2.0 * y + pontos[i0][1], z) for x, y, z in espiral]
        fita(bm, espiral, 1.5, 0.22, 2)
    return objeto("SM_Bastao", bm, [material("MadeiraClara", (0.50, 0.33, 0.17), 0.0, 0.42), material("Bronze", (0.62, 0.38, 0.14), 1.0, 0.3),
                                    material("Couro", (0.10, 0.028, 0.016), 0.0, 0.62)], 35.0)


def fita(bm, pontos, larga, grossa, mat):
    """Uma tira chata deitada em volta da vara: larga ao longo dela (Z), grossa para fora."""
    aneis = []
    for x, y, z in pontos:
        fora = Vector((x, y, 0)).normalized()
        c = Vector((x, y, z))
        cantos = ((0, -larga / 2), (grossa, -larga / 2 + 0.2), (grossa, larga / 2 - 0.2), (0, larga / 2))
        aneis.append([bm.verts.new((c + fora * f + Vector((0, 0, h))) * CM) for f, h in cantos])
    for a, b in zip(aneis, aneis[1:]):
        for i in range(3):
            bm.faces.new([a[i], b[i], b[i + 1], a[i + 1]]).material_index = mat
    for anel in (aneis[0], aneis[-1]):
        bm.faces.new(anel).material_index = mat


# ── 6. O pedestal: soco redondo, cintura funda e duas voltas de pétalas de lótus segurando a mesa ───────────
def pedestal():
    bm = bmesh.new()
    torno(bm, [(0, 0), (80, 0), (80, 1.2), (79, 2.2), (79, 8.5), (77.5, 10), (70, 10.4), (70, 15), (68.5, 16.4), (60, 18.5), (55, 21), (53.5, 24), (54, 29),
               (57, 33), (57, 36.5)], 72)
    # A mesa em que se pisa: uma borda de conta corrida e o meio liso.
    torno(bm, [(57, 36.5), (61.5, 37), (62.5, 38.2), (62.5, 41), (61.4, 42), (58, 42.2), (57, 41.6), (0, 41.6)], 72)
    # (quantas, giro, do raio, ao raio, de baixo, ao alto, quanto a ponta vira para fora)
    for quantas, giro_, r0, r1, z0, z1, vira in ((14, 0.0, 51.0, 60.5, 21.0, 37.2, 0.6), (14, 0.5, 52.0, 63.0, 19.0, 32.0, 1.6), (20, 0.0, 78.0, 70.5, 9.6, 17.5, -1.0)):
        for n in range(quantas):
            petala(bm, 2 * math.pi * (n + giro_) / quantas, math.pi / quantas * 0.97, r0, r1, z0, z1, vira)
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.0002)
    return objeto("SM_Pedestal", bm, [material("Pedra", (0.20, 0.19, 0.18), 0.0, 0.7)], 40.0)


def petala(bm, angulo, meia, r0, r1, z0, z1, vira, colunas=10, linhas=9):
    """Uma pétala gorda: barriga para fora, ponta em bico e a borda grossa que pega a luz."""
    grade = []
    for l in range(linhas + 1):
        v = l / linhas
        fechado = math.sqrt(max(0.0, 1.0 - v ** 3.2)) if v < 1 else 0.0
        r = r0 + (r1 - r0) * math.sin(v * math.pi / 2) + vira * v ** 4
        z = z0 + (z1 - z0) * (v ** 0.9)
        fila = []
        for c in range(colunas + 1):
            u = 2 * c / colunas - 1
            # Meio gordo, um vinco fundo no centro e a borda virada.
            gordo = 3.4 * (1 - u * u) * math.sin(math.pi * min(1.0, v * 0.85 + 0.15)) - 0.9 * math.exp(-(u / 0.12) ** 2) * (1 - v)
            a = angulo + meia * u * fechado
            fila.append(bm.verts.new(((r + gordo) * math.cos(a) * CM, (r + gordo) * math.sin(a) * CM, z * CM)))
        grade.append(fila)
    for a, b in zip(grade, grade[1:]):
        for c in range(colunas):
            quina = [a[c], a[c + 1], b[c + 1], b[c]]
            bm.faces.new(quina).material_index = 0


# ── 7. A flecha: haste escura, três penas claras e a ponta de aço em folha ─────────────────────────────────
def flecha():
    """Voa para +X, com o entalhe em -34 e a ponta em 46. De longe uma flecha de verdade some: esta tem o dobro da grossura."""
    bm = bmesh.new()
    tubo(bm, [(-34, 0, 0), (-33.2, 0, 0), (-32, 0, 0), (0, 0, 0), (38.5, 0, 0), (40.5, 0, 0)], [0.55, 0.8, 0.62, 0.62, 0.62, 0.5], 10)
    for x0, x1 in ((-32.4, -31.0), (-18.6, -17.0), (35.6, 39.0)):       # os amarrados: atrás e na frente das penas, e na base da ponta
        tubo(bm, [(x0, 0, 0), (x0 + 0.2, 0, 0), (x1 - 0.2, 0, 0), (x1, 0, 0)], [0.6, 0.82, 0.82, 0.6], 10, 1)
    for k in range(3):
        a = 2 * math.pi * k / 3 + math.pi / 2
        fora, lado = Vector((0, math.cos(a), math.sin(a))), Vector((0, -math.sin(a), math.cos(a)))
        contorno = ((-18.2, 0.4), (-20.5, 1.7), (-24.0, 2.9), (-28.0, 3.7), (-32.2, 4.3), (-30.6, 0.4))
        faces = [[bm.verts.new((Vector((x, 0, 0)) + fora * r + lado * (s * 0.09 + 0.10 * r * (x + 25) / 25)) * CM) for x, r in contorno] for s in (1, -1)]
        for f, volta in zip(faces, (1, -1)):
            bm.faces.new(f[::volta]).material_index = 2
        for i in range(len(contorno)):
            j = (i + 1) % len(contorno)
            bm.faces.new([faces[0][i], faces[1][i], faces[1][j], faces[0][j]]).material_index = 2
    # a ponta: uma folha de quatro faces, com o fio nas duas bordas
    meio, fio = ((38.6, 0.75), (40.2, 0.62), (46.0, 0.0)), ((38.8, 0.9), (39.9, 1.85), (41.6, 1.55), (46.0, 0.0))
    for s in (1, -1):
        for w in (1, -1):
            borda = [Vector((x, w * r, 0)) for x, r in fio]
            alto = [Vector((x, 0, s * h)) for x, h in meio]
            for quina in ((alto[0], borda[0], borda[1]), (alto[0], borda[1], alto[1]), (alto[1], borda[1], borda[2]), (alto[1], borda[2], borda[3])):
                bm.faces.new([bm.verts.new(q * CM) for q in quina]).material_index = 3
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.00005)
    return objeto("SM_Flecha", bm, [material("Haste", (0.10, 0.035, 0.018), 0.0, 0.4), material("Fio", (0.42, 0.012, 0.012), 0.0, 0.5),
                                    material("Pena", (0.62, 0.56, 0.46), 0.0, 0.8), material("Metal", (0.55, 0.56, 0.60), 1.0, 0.25)], 25.0)


# ── 8. A caveira do Feiticeiro: osso rachado, sobrancelha brava, a boca aberta num grito ───────────────────
def caveira():
    def bola(bm, centro, raios, giro=0.0, mat=0, partes=3):
        """Uma elipse no lugar; `giro` a inclina em volta do X, em graus."""
        tb = bmesh.new()
        bmesh.ops.create_icosphere(tb, subdivisions=partes, radius=1.0)
        juntar(bm, tb, Matrix.Translation(Vector(centro) * CM) @ Matrix.Rotation(math.radians(giro), 4, "X") @ Matrix.Diagonal((*(r * CM for r in raios), 1)), mat)

    def solto(nome, bm):
        malha = bpy.data.meshes.new(nome)
        bm.to_mesh(malha)
        bm.free()
        o = bpy.data.objects.new(nome, malha)
        bpy.context.scene.collection.objects.link(o)
        return o

    cheio, vazio = bmesh.new(), bmesh.new()
    for centro, raios in (((-2.5, 0, 5), (12.5, 9.8, 10.5)), ((5, 0, 6), (6.5, 8.2, 7)), ((9.8, 0, 1.4), (2.4, 2.2, 1.8)), ((7.2, 0, -6.2), (5.2, 4.6, 4.6)),
                          ((8.0, 0, -9.2), (4.3, 4.3, 1.9)), ((11.4, 0, -0.8), (1.5, 1.4, 2.6)), ((-3, 0, -3), (8.5, 7.4, 4.5))):
        bola(cheio, centro, raios)
    for y in (1, -1):
        bola(cheio, (8.9, y * 4.4, 2.6), (2.6, 4.1, 1.25), y * 18)          # a sobrancelha desce para o nariz: brava
        bola(cheio, (7.4, y * 6.0, -3.7), (2.9, 2.4, 1.5), y * -16)
        for k in range(9):                                                  # o arco da face: uma lâmina de pé, rente ao crânio
            u = k / 8
            bola(cheio, (7.4 - 11.6 * u, y * (7.3 + 5.6 * u * (1 - u) + 0.9 * u), -3.7 + 1.9 * u), (1.5, 0.6, 1.0), 0.0, 0, 2)
        # a queixada, caída: o ramo largo desce de trás do rosto e o corpo dela fecha no queixo
        passos = ((-3.4, 8.1, -3.2, 2.0, 0.8, 1.8), (-3.2, 8.0, -7.0, 3.0, 0.8, 2.6), (-2.6, 7.6, -11.0, 3.4, 0.9, 2.6), (-0.6, 6.9, -14.0, 3.2, 1.1, 2.4),
                  (3.0, 5.6, -15.9, 2.8, 1.2, 2.1), (6.4, 4.0, -17.2, 2.4, 1.4, 2.0), (8.8, 2.0, -18.0, 1.8, 1.8, 2.1))
        for a, b in zip(passos, passos[1:]):
            for k in range(4):
                x, l, z, rx, ry, rz = (p + (q - p) * k / 4 for p, q in zip(a, b))
                bola(cheio, (x, y * l, z), (rx, ry, rz), 0.0, 0, 2)
        bola(cheio, (9.3, 0, -18.2), (1.6, 2.6, 2.2))
        bola(vazio, (10.6, y * 4.4, -0.9), (5.4, 3.1, 2.7), y * 15)         # os olhos, as duas metades do nariz, a têmpora e a bochecha funda
        bola(vazio, (12.6, y * 0.95, -4.4), (3.0, 1.05, 2.1), y * -14)
        bola(vazio, (4.6, y * 11.6, 1.8), (4.8, 2.7, 4.2))
        bola(vazio, (6.6, y * 7.0, -8.4), (3.6, 2.3, 2.5))
    sorte = __import__("random").Random(7)                                 # rachaduras: riscos finos que descem do alto
    for de, ate in (((6, -3, 13.5), (11.6, -5.6, 5.0)), ((-3, 5, 15.2), (2.5, 9.6, 7.4)), ((-6, -4, 15), (-8, -9.6, 5.5)), ((9.5, 1.4, 11.4), (11.8, 2.9, 5.2))):
        risco = [Vector(de).lerp(Vector(ate), k / 6) + Vector([sorte.uniform(-0.8, 0.8) for _ in range(3)]) for k in range(7)]
        risco = [q + (q - Vector((-1, 0, 4))).normalized() * 0.2 for q in risco]
        tubo(vazio, risco, [0.5, 0.75, 0.85, 0.7, 0.6, 0.45, 0.2], 6)
    osso, tira = solto("Osso", cheio), solto("Tira", vazio)
    bpy.context.view_layer.objects.active = osso
    for nome, tipo, ajustes in (("Funde", "REMESH", dict(mode="VOXEL", voxel_size=0.32 * CM)), ("Amacia", "SMOOTH", dict(factor=0.5, iterations=5)),
                                ("Fura", "BOOLEAN", dict(operation="DIFFERENCE", solver="EXACT", use_self=True, object=tira)),
                                ("Fecha", "REMESH", dict(mode="VOXEL", voxel_size=0.27 * CM)), ("Gasta", "SMOOTH", dict(factor=0.5, iterations=2)),
                                ("Enxuga", "DECIMATE", dict(ratio=0.09))):
        m = osso.modifiers.new(nome, tipo)
        for campo, valor in ajustes.items():
            setattr(m, campo, valor)
        bpy.ops.object.modifier_apply(modifier=nome)
    bm = bmesh.new()
    bm.from_mesh(osso.data)
    for velho in (osso, tira):
        bpy.data.objects.remove(velho)
    for f in bm.faces:
        f.material_index = 0
    for x0, rx, ry, z, sobe, comprida in ((7.9, 3.7, 3.7, -10.6, -1, 2.0), (6.9, 2.6, 2.9, -16.6, 1, 1.8)):          # os dentes, com os caninos compridos
        for k in range(8):
            a = math.radians(-66 + 132 * k / 7)
            alto = comprida * (1.55 if k in (2, 5) else 1.0)
            tb = bmesh.new()
            torno(tb, [(0, 0), (0.62, 0), (0.60, alto * 0.45), (0.34, alto * 0.88), (0, alto)], 7)
            juntar(bm, tb, Matrix.Translation(Vector((x0 + rx * math.cos(a), ry * math.sin(a), z)) * CM) @ Matrix.Rotation(0 if sobe > 0 else math.pi, 4, "X"), 0)
    for y in (1, -1):
        bola(bm, (6.9, y * 4.1, -0.9), (1.2, 1.15, 1.05), 0.0, 1, 2)
    bola(bm, (0.5, 0, -8.4), (3.4, 3.2, 2.4), 0.0, 1, 2)
    return objeto("SM_Caveira", bm, [material("Osso", (0.10, 0.13, 0.085), 0.0, 0.55), material("Brasa", (1.0, 0.25, 0.03), 0.0, 0.5)], 50.0)


entregar(list(zip([estrela(), capuz(), mantelete(), faixa(), bule(), pergaminho(), bastao(), pedestal(), flecha(), caveira()], (((25, 40, 2.6),), ((0, 4, 2.6), (35, 12, 2.6), (150, 18, 2.6)), ((25, 15, 2.2),), ((25, 10, 2.2),), ((-35, 22, 2.8),), ((-40, 32, 2.6),), ((30, 12, 2.0),), ((20, 24, 2.3),), ((-30, 25, 1.3),), ((60, 10, 2.4), (20, 8, 2.4), (90, 5, 2.4))))), "Pecas")

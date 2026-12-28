# PUNHOS DE SHAOLIN — corta quem é do clã, já vestido, nas juntas e fecha os cortes com carne e osso: a parte que voa
# (SM_<quem>_Cabeca, _Braco_E, _Braco_D, _Perna_E, _Perna_D) e a tampa que fica no toco (SM_Toco_<quem>_*).
#   blender -b --factory-startup -P Tools/blender/cortar-corpo.py -- [pasta das fotos] [só estas peças ...]
# Lê de Art/<quem>/Traje o SK_<quem>.bin e a ficha dele, que o Tools/blender/vestir.py escreveu: é a mesma malha que o
# Tools/montar-trajes.py põe no jogo, e por isso não precisa da Unreal. A pele de baixo da roupa vem do corpo pronto da Epic que
# ele vestiu. Escreve em Art/Pecas/ (fora do Git), e o Tools/montar-pc11.py traz de lá.
#
# Cada peça sai no espaço do osso cortado: o zero é a junta e os eixos são os do osso em repouso, que é onde o jogo a
# põe (UPDSComponenteSangue::FazerCorte). O corte passa onde o pano obedece metade ao osso cortado e metade ao resto do
# corpo. Dali para o corpo fica a manga: o pano que a Unreal puxa para dentro quando esconde o osso. Ela vai com a tampa,
# e assim o toco não fica com um funil no lugar do ombro. A carne tem a largura do membro, e não a da roupa: por dentro da
# manga rasgada se vê um anel de pele e o corte.
import json
import math
import os
import sys
from types import SimpleNamespace

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from oficina import *
from alfaiate import corpo_de_prova

PASTA = os.path.join(RAIZ, "Art", "Pecas")
DO_CLA = ("Sombra", "Garra", "Bruto", "MestreSombra", "Arqueiro",       # o braço esquerdo dele leva o arco, e o direito, a flecha
          "GraoPresa", "Feiticeiro",       # o Gigante é de pedra e a Alma Presa, de fumaça: não perdem parte
          "GuardaDaTorre", "LoboRaiz")
SO_QUEM = os.environ.get("SO_QUEM")         # SO_QUEM=GuardaDaTorre,LoboRaiz: só esses, para não refazer os outros
if SO_QUEM:
    DO_CLA = tuple(SO_QUEM.split(","))
# nome: (osso cortado, os dois ossos que dão a direção do membro, raio em cm do osso à vista)
CORTES = {"Cabeca": ("head", ("neck_01", "head"), 1.9), "Braco_E": ("upperarm_l", ("upperarm_l", "lowerarm_l"), 1.5),
          "Braco_D": ("upperarm_r", ("upperarm_r", "lowerarm_r"), 1.5), "Perna_E": ("thigh_l", ("thigh_l", "calf_l"), 1.9),
          "Perna_D": ("thigh_r", ("thigh_r", "calf_r"), 1.9)}
VOLTAS, ANEIS = 48, 9
QUASE_NADA = 0.02           # peso: abaixo disso, esconder o osso não mexe com o pano
TORTO = 60.0                # graus: o corte não se afasta mais que isto do atravessado no membro
ANEL_DE_PELE = 5.0          # cm de pele à vista de cada lado do corte
DURO = ("Placas", "Laminas")
FLIP = np.diag([1.0, -1.0, 1.0])
TINTAS_DA_FOTO = {"Tunica": (0.05, 0.04, 0.06), "Capuz": (0.035, 0.03, 0.045), "Rosto": (0.12, 0.10, 0.08), "Faixa": (0.2, 0.02, 0.02), "Vivo": (0.12, 0.03, 0.03),
                  "Calca": (0.04, 0.035, 0.04), "Tiras": (0.14, 0.12, 0.10), "Placas": (0.2, 0.16, 0.12), "Laminas": (0.5, 0.5, 0.55), "Brilho": (1.0, 0.4, 0.05),
                  "Couro": (0.16, 0.08, 0.04), "Madeira": (0.10, 0.035, 0.02), "Penas": (0.5, 0.46, 0.38)}
MATERIAIS = {"Carne": material("Carne", (0.16, 0.012, 0.01), aspero=0.3), "Osso": material("Osso", (0.55, 0.47, 0.34), aspero=0.5)}


def giro(q):
    """A matriz de um quatérnio (x, y, z, w): as colunas são os eixos do osso."""
    x, y, z, w = q
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                     [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])


def familia(osso, ossos):
    """O osso e todos os que descem dele."""
    saida = {osso}
    while True:
        mais = {n for n, d in ossos.items() if d["pai"] in saida} - saida
        if not mais:
            return saida
        saida |= mais


def vestido(quem):
    """A malha do SK_<quem>.bin (a ordem está em saida(), no vestir.py), em cm da Unreal: os pontos, os pesos, os triângulos, o
    lugar de cada canto no mapa e a parte de cada triângulo."""
    pasta = os.path.join(RAIZ, "Art", quem, "Traje", "SK_" + quem + ("_1" if quem == "LoboRaiz" else ""))        # o corpo de meia distância: a peça é pequena
    ficha, dados, onde = json.load(open(pasta + ".json", encoding="utf-8")), open(pasta + ".bin", "rb").read(), 0
    k, n, v, pesos, tri, uv, de = ficha["ossos_por_ponto"], 0, [], [], [], [], []

    def lista(tipo, quantos, forma):
        nonlocal onde
        a = np.frombuffer(dados, tipo, quantos, onde)
        onde += a.nbytes
        return a.reshape(forma)
    for p in ficha["partes"]:
        m = p["pontos"]
        v.append(lista("<f4", m * 3, (m, 3)))
        lista("<f4", m * 3, (m, 3))
        lugar_ = lista("<f4", m * 2, (m, 2))
        quais, quanto = lista("u1", m * k, (m, k)), lista("<f4", m * k, (m, k))
        w = np.zeros((m, len(ficha["ossos"])), np.float32)
        np.add.at(w, (np.arange(m)[:, None], quais), quanto)
        pesos.append(w)
        t = lista("<i4", p["triangulos"] * 3, (-1, 3))
        tri.append(t + n)
        uv.append(([0, 1] + lugar_ * [1, -1])[t])
        de += [p["nome"]] * len(t)
        n += m
    return ficha, np.concatenate(v), np.concatenate(pesos), np.concatenate(tri), np.concatenate(uv), de


def cor_do_pelo(corpo):
    """A cor de cada canto das mechas do lobo, nos mapas 2 e 3, como na malha viva (montar-pc15.py). O mapa 1, o do balanço, vai zerado: a parte morta não venta."""
    ficha, _, _, tri, _, _ = corpo
    onde, cor = 0, np.zeros((sum(p["pontos"] for p in ficha["partes"]), 3))
    for p in ficha["partes"]:
        if p["nome"] == "Mecha":
            cor[onde:onde + p["pontos"]] = np.fromfile(os.path.join(RAIZ, "Art", "LoboRaiz", "Traje", "SK_LoboRaiz_1_Pelo.bin"), "<f4").reshape(-1, 4)[:, :3]
        onde += p["pontos"]
    c = cor[tri]
    # o FBX conta o mapa de baixo para cima, e a Unreal o vira na volta
    return [np.zeros((*tri.shape, 2)) + [0, 1], np.stack([c[..., 0], 1 - c[..., 1]], -1), np.stack([c[..., 2], np.ones(tri.shape)], -1)]


def malha_de(v, peso, tri, uv, materiais, outros=()):
    """Um bmesh com o peso do osso cortado em cada ponto; os pontos que a emenda do mapa repetiu viram um só. `outros`: mais mapas, canto a canto."""
    bm = bmesh.new()
    camada = bm.verts.layers.float.new("peso")
    for i in range(1 + len(outros)):
        bm.loops.layers.uv.new("UV" + str(i or ""))
    mapa, dos_outros = bm.loops.layers.uv["UV"], [bm.loops.layers.uv["UV%d" % (i + 1)] for i in range(len(outros))]
    usados, tri = np.unique(tri, return_inverse=True)
    pts = [bm.verts.new(p) for p in v[usados]]
    for p, w in zip(pts, peso[usados]):
        p[camada] = w
    for i, (t, u, m) in enumerate(zip(tri.reshape(-1, 3), uv, materiais)):
        try:
            f = bm.faces.new([pts[i] for i in t])
        except ValueError:          # dois triângulos iguais, um em cima do outro
            continue
        f.material_index, f.smooth = m, True
        for l, q in zip(f.loops, u):
            l[mapa].uv = q
        for camada_, valores in zip(dos_outros, outros):
            for l, q in zip(f.loops, valores[i]):
                l[camada_].uv = q
    bmesh.ops.remove_doubles(bm, verts=bm.verts[:], dist=1e-4)
    return bm


def bicho(corpo):
    """O lobo não veste ninguém: a pele em que se acha o corte é a da própria malha. Com a mesma cara do corpo_de_prova."""
    ficha, v, pesos, tri, _, de = corpo
    da_pele = tri[[i for i, n in enumerate(de) if n == "Pele"]]
    return SimpleNamespace(nomes=ficha["ossos"], leve=SimpleNamespace(P=pesos, v=v / [100, -100, 100], faces=da_pele))


def ruido(x, y, semente):
    """Relevo liso, por volta de -1 a 1, por soma de ondas tortas: a carne não tem direção certa."""
    sorte = np.random.default_rng(semente)
    soma = 0.0
    for k in range(9):
        t, f = sorte.uniform(0, 2 * math.pi), 0.55 + 0.28 * k
        soma = soma + np.sin((x * math.cos(t) + y * math.sin(t)) * f + sorte.uniform(0, 6.3)) / (1 + 0.45 * k)
    return soma / 2.6


def separar(bm, peso, meio_a_meio=0.5):
    """Corta a malha na linha em que o peso passa da metade e devolve os pontos dessa linha."""
    novos = set()
    for e in [e for e in bm.edges if (e.verts[0][peso] - meio_a_meio) * (e.verts[1][peso] - meio_a_meio) < 0]:
        p, q = e.verts
        novo = bmesh.utils.edge_split(e, p, (meio_a_meio - p[peso]) / (q[peso] - p[peso]))[1]
        novo[peso] = meio_a_meio
        novos.add(novo)
    for f in bm.faces[:]:
        nela = [vert for vert in f.verts if vert in novos]
        if len(nela) == 2:
            bmesh.utils.face_split(f, nela[0], nela[1])
    return np.array([vert.co for vert in novos])


def aro(pontos):
    """O raio e a altura da beira em cada direção, com `pontos` (cm) nos eixos do corte. O corpo tem camadas: vale a de
    fora; onde falta ponto, os vizinhos emendam."""
    raio = np.hypot(pontos[:, 0], pontos[:, 1])
    casa = np.floor((np.arctan2(pontos[:, 1], pontos[:, 0]) + math.pi) / (2 * math.pi) * VOLTAS).astype(int) % VOLTAS
    tem, saida = np.unique(casa), []
    de_fora = [np.flatnonzero(casa == i)[raio[casa == i].argmax()] for i in tem]
    for valor in (raio, pontos[:, 2]):
        cheio = np.interp(np.arange(VOLTAS), np.r_[tem - VOLTAS, tem, tem + VOLTAS], np.tile(valor[de_fora], 3))
        saida.append((np.roll(cheio, 1) + 2 * cheio + np.roll(cheio, -1)) / 4)
    return saida[0], saida[1], len(tem)


def tampa(bm, meio, x, y, z, raios, alturas, no_osso, raio_do_osso, semente, CARNE, OSSO):
    """A carne do corte, virada para z, com o osso quebrado em `no_osso` (cm, nos eixos do corte)."""
    uv = bm.loops.layers.uv.get("UV") or bm.loops.layers.uv.new("UV")
    ang = (np.arange(VOLTAS) + 0.5) / VOLTAS * 2 * math.pi - math.pi

    def disco(raio_de, altura_de, centro, mat, partes):
        aneis = []
        for k in range(partes):
            f = 1 - k / (partes - 1)
            quantos = 1 if k == partes - 1 else VOLTAS
            px, py = (centro[0] + raio_de(f) * np.cos(ang))[:quantos], (centro[1] + raio_de(f) * np.sin(ang))[:quantos]
            h = np.broadcast_to(altura_de(f, px, py), (VOLTAS,) if quantos > 1 else (1,)) if quantos > 1 else altura_de(f, px, py)[:1]
            aneis.append([(bm.verts.new(Vector(meio + p * x + q * y + r * z)), (p / 12, q / 12)) for p, q, r in zip(px, py, h)])
        for fora, dentro in zip(aneis, aneis[1:]):
            for i in range(VOLTAS):
                j = (i + 1) % VOLTAS
                quina = [fora[i], fora[j], dentro[0]] if len(dentro) == 1 else [fora[i], fora[j], dentro[j], dentro[i]]
                face = bm.faces.new([q[0] for q in quina])
                face.material_index, face.smooth = mat, True
                for l, q in zip(face.loops, quina):
                    l[uv].uv = q[1]

    # A pele rasgada levanta na beira; a carne afunda perto dela e estufa para o meio.
    def carne(f, px, py):
        return alturas * f * f + 0.3 * f ** 16 - 0.9 * math.sin(math.pi * f) ** 2 + 0.7 * ruido(px, py, semente) * (1 - f ** 8)

    # O osso: a parede quebrada em pontas, o tutano mais fundo.
    def osso(f, px, py):
        lasca = 0.5 * ruido(px * 2.4, py * 2.4, semente + 1)
        return np.full(len(px), -1.5) if f > 0.97 else 1.3 + lasca if f > 0.5 else np.full(len(px), 0.2)

    disco(lambda f: raios * f * (1.015 if f == 1 else 1), carne, (0, 0), CARNE, ANEIS)
    disco(lambda f: raio_do_osso * min(1.0, f * 1.06) * (1 + 0.05 * np.sin(3 * ang + semente)), osso, no_osso, OSSO, 9)


def fazer(quem, nome, corpo):
    """A parte e a tampa do toco. O lugar, a direção e a largura do corte são os da pele; o pano se rasga ali em volta."""
    ficha, v, pesos, tri, uv, de, nu = corpo
    osso, (junta_de, junta_ate), raio_do_osso = CORTES[nome]
    ossos = ficha["esqueleto"]
    junta, eixos, dela = np.array(ossos[osso]["p"], float), giro(ossos[osso]["r"]), familia(osso, ossos)
    membro = np.array(ossos[junta_ate]["p"], float) - np.array(ossos[junta_de]["p"], float)
    membro /= np.linalg.norm(membro)                        # do corpo para a ponta
    nomes = list(dict.fromkeys(de)) + ["Carne", "Osso"]
    LUVAS, CARNE, OSSO = nomes.index("Pele" if quem == "LoboRaiz" else "Luvas"), len(nomes) - 2, len(nomes) - 1

    # a pele, para achar o corte
    do_nu, v_nu = nu.leve.P[:, [i for i, n in enumerate(nu.nomes) if n in dela]].sum(1), nu.leve.v * [100, -100, 100]
    t_nu = np.array([(f[0], f[i], f[i + 1]) for f in nu.leve.faces for i in range(1, len(f) - 1)])
    t_nu = t_nu[(np.linalg.norm(v_nu - junta, axis=1) < 30)[t_nu].all(1) & (do_nu[t_nu].max(1) > QUASE_NADA)]
    pele = malha_de(v_nu, do_nu, t_nu, [((0.004, 0.004),) * 3] * len(t_nu), [LUVAS] * len(t_nu))
    p_ = pele.verts.layers.float["peso"]
    borda = separar(pele, p_)
    if len(borda) < 12:
        raise RuntimeError("%s %s: o corte quase não achou pele (%d pontos)" % (quem, nome, len(borda)))
    # O plano que melhor passa pela beira, contanto que atravesse o membro.
    z = np.linalg.svd(borda - borda.mean(0))[2][2]
    z = z if z @ membro > 0 else -z
    torto = math.degrees(math.acos(min(1.0, z @ membro)))
    if torto > TORTO:
        z = membro
    x = np.cross(z, [0.0, 1.0, 0.0] if abs(z[1]) < 0.8 else [1.0, 0.0, 0.0])
    x /= np.linalg.norm(x)
    y = np.cross(z, x)
    nos_eixos = (borda - borda.mean(0)) @ np.array([x, y, z]).T
    centro = (nos_eixos.max(0) + nos_eixos.min(0)) / 2 * [1, 1, 0]
    meio = borda.mean(0) + centro @ np.array([x, y, z])
    raios, alturas, casas = aro(nos_eixos - centro)
    # O osso quebrado sai na junta, sem encostar na pele.
    no_osso = np.array([(junta - meio) @ x, (junta - meio) @ y])
    no_osso *= min(1.0, 0.4 * raios.min() / max(np.linalg.norm(no_osso), 1e-6))
    print("[CORTE] %s, %s: %d pontos na beira em %d das %d direções, raio de %.1f a %.1f cm, altura de %.1f a %.1f, %.0f graus de torto, a %.1f cm da junta" % (
        quem, nome, len(borda), casas, VOLTAS, raios.min(), raios.max(), alturas.min(), alturas.max(), torto, (meio - junta) @ membro))
    # dela só fica um anel em volta do corte
    longe = raios.max() + 3.0
    bmesh.ops.delete(pele, geom=[f for f in pele.faces if any(abs((np.array(q.co) - meio) @ z) > ANEL_DE_PELE or np.linalg.norm(np.array(q.co) - meio) > longe + ANEL_DE_PELE
                                                              for q in f.verts)], context="FACES")

    # o pano
    obedece = pesos[:, [i for i, n in enumerate(ficha["ossos"]) if n in dela]].sum(1)
    mexe = np.where(obedece[tri].max(1) > QUASE_NADA)[0]
    bm = malha_de(v, obedece, tri[mexe], uv[mexe], [nomes.index(de[i]) for i in mexe], [x[mexe] for x in cor_do_pelo(corpo[:-1])] if quem == "LoboRaiz" else ())
    separar(bm, bm.verts.layers.float["peso"])
    if quem == "LoboRaiz":      # a pele dele já é parte da malha
        pele.free()
    else:
        juntar(bm, pele)

    leva = FLIP @ eixos.T * CM                              # da Unreal para o osso e daí para o Blender, que é como o FBX volta igual
    prontos = []
    for de_quem, lado in (("SM_%s_%s" % (quem, nome), 1), ("SM_Toco_%s_%s" % (quem, nome), -1)):
        pc = bm.copy()
        p_ = pc.verts.layers.float["peso"]
        bmesh.ops.delete(pc, geom=[f for f in pc.faces if (sum(vert[p_] for vert in f.verts) / len(f.verts) - 0.5) * lado < 0], context="FACES")
        # A carne da parte olha para o corpo; a do toco, para a ponta do membro.
        tampa(pc, meio, x, y * -lado, z * -lado, raios if lado < 0 else raios[::-1], alturas if lado < 0 else -alturas[::-1],
              no_osso * [1, -lado], raio_do_osso, 7 * list(CORTES).index(nome) + 1, CARNE, OSSO)
        for vert in pc.verts:
            vert.co = Vector(leva @ (np.array(vert.co) - junta))
        # A conta espelha (a Unreal tem o Y ao contrário) e vira as faces do avesso: as do pano já vieram viradas de lá; as da carne, não.
        bmesh.ops.reverse_faces(pc, faces=[f for f in pc.faces if f.material_index in (CARNE, OSSO)])
        pc.verts.layers.float.remove(p_)
        # só os materiais que a peça usa
        usados = sorted({f.material_index for f in pc.faces})
        for f in pc.faces:
            f.smooth = f.smooth and nomes[f.material_index] not in DURO
            f.material_index = usados.index(f.material_index)
        malha = bpy.data.meshes.new(de_quem)
        pc.to_mesh(malha)
        pc.free()
        for i in usados:
            if nomes[i] not in MATERIAIS:
                MATERIAIS[nomes[i]] = material(nomes[i], TINTAS_DA_FOTO.get(nomes[i], (0.03, 0.03, 0.03)), aspero=0.85)
            malha.materials.append(MATERIAIS[nomes[i]])
        o = bpy.data.objects.new(de_quem, malha)
        bpy.context.scene.collection.objects.link(o)
        prontos.append(o)
    bm.free()
    return prontos


prontas = []
for quem in DO_CLA:
    if not os.path.exists(os.path.join(RAIZ, "Art", quem, "Traje", "SK_%s.json" % quem)):
        print("[CORTE] %s ainda não está vestido: fica para depois" % quem)
        continue
    corpo = vestido(quem)
    corpo = (*corpo, bicho(corpo) if quem == "LoboRaiz" else corpo_de_prova(corpo[0]["corpo"]))
    prontas += [o for nome in CORTES for o in fazer(quem, nome, corpo)]
entregar([(o, ((200, 25, 2.6), (20, 25, 2.6))) for o in prontas], "Pecas")
print("[CORTE] pronto.")

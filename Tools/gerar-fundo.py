# PUNHOS DE SHAOLIN — pinta o fundo do Pátio do Templo: a noite com a lua cheia e cinco serras saindo do mar de nuvens, uma
# atrás da outra. Cada uma é um cartão com a sua distância de verdade, e por isso elas correm em velocidades diferentes
# quando a câmera anda. Tudo sai de contas; nenhuma foto. O lugar de cada cartão está em FUNDO, no Tools/planta_do_patio.py.
#   blender -b --factory-startup -t 4 -P Tools/gerar-fundo.py -- [pasta de saída] [tamanho, 1 é o final] [só estas camadas: 0 1 ...]
# Escreve T_Noite.png e T_Serra_0.png (a mais longe) a T_Serra_4.png (a mais perto), 4096 x 1024, em Art/Fundo/ (fora do Git).
# As serras fecham dos lados: o cartão pode repetir a pintura.
import math
import os
import struct
import sys
import tempfile
import zlib

import bpy
import numpy as np
from mathutils import Matrix, Vector

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, AQUI)
import planta_do_patio as planta

EXTRAS = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
SAIDA = EXTRAS[0] if EXTRAS else os.path.join(os.path.dirname(AQUI), "Art", "Fundo")
TAMANHO = float(EXTRAS[1]) if EXTRAS[1:] else 1.0
CAMADAS = [int(c) for c in EXTRAS[2:] if c != "noite"] or range(5)
L, A = round(4096 * TAMANHO), round(1024 * TAMANHO)


def srgb(r, g, b):
    c = np.array([r, g, b]) / 255.0
    return np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)


def suave(a, b, x):
    t = np.clip((x - a) / (b - a), 0, 1)
    return t * t * (3 - 2 * t)


def nuvem(semente, queda, esticada=1.0, menor=2.0):
    """Ruído de L x A que fecha nas bordas: média 0, desvio 1. queda: quanto mais alta, mais lisa. esticada: comprida em X."""
    r = np.random.default_rng(semente)
    kx = np.fft.rfftfreq(L) * L * esticada
    kz = np.fft.fftfreq(A)[:, None] * A * (L / A)
    k = np.hypot(kx, kz)
    k[0, 0] = 1.0
    f = np.fft.rfft2(r.standard_normal((A, L))) * k ** -queda * np.exp(-(k * menor / L) ** 2 * 4)
    f[0, 0] = 0
    n = np.fft.irfft2(f, (A, L))
    return n / n.std()


def gravar(nome, cor, alfa=None):
    """Cor linear de 0 a 1; sai em sRGB, com um grão de meio tom que evita faixas no escuro."""
    r = np.random.default_rng(1)
    c = np.clip(cor, 0, 1)
    c = np.where(c <= 0.0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - 0.055) * 255 + r.uniform(-0.5, 0.5, c.shape)
    canais = [np.clip(np.round(c), 0, 255)]
    if alfa is not None:
        canais.append(np.clip(np.round(alfa * 255), 0, 255)[..., None])
    dados = np.concatenate(canais, -1).astype(np.uint8)
    linhas = np.concatenate([np.zeros((A, 1), np.uint8), dados.reshape(A, -1)], 1).tobytes()

    def bloco(tipo, corpo):
        return struct.pack(">I", len(corpo)) + tipo + corpo + struct.pack(">I", zlib.crc32(tipo + corpo))
    with open(os.path.join(SAIDA, nome + ".png"), "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + bloco(b"IHDR", struct.pack(">IIBBBBB", L, A, 8, 2 if alfa is None else 6, 0, 0, 0))
                + bloco(b"IDAT", zlib.compress(linhas, 6)) + bloco(b"IEND", b""))
    print("[FUNDO] " + nome, flush=True)


# ── A noite ──────────────────────────────────────────────────────────────────────
def noite(cartao, nome="T_Noite", com_lua=True):
    passo = cartao["largura"] / L                                   # cm por ponto
    x = cartao["x"] + (np.arange(L) - L / 2 + 0.5) * passo
    z = cartao["topo"] - (np.arange(A)[:, None] + 0.5) * passo
    horizonte = suave(-3000, 11500, z)[..., None]
    cor = srgb(78, 92, 142) * (1 - horizonte) + srgb(13, 19, 44) * horizonte
    lua, raio = planta.LUA["onde"], planta.LUA["raio"]
    longe = np.hypot(x - lua[0], z - lua[2]) / raio
    if not com_lua:                                                 # os outros lados do céu (PC-100): as mesmas nuvens, sem a segunda lua
        longe = np.full_like(longe, 1e3)
    cor = cor + srgb(120, 134, 176) * (0.55 * np.exp(-longe / 2.6) + 0.25 * np.exp(-longe / 7.0))[..., None]
    r = np.random.default_rng(5)
    for _ in range(900):                                            # as estrelas, poucas e miúdas: a lua cheia apaga o resto
        i, j = r.integers(2, A - 2), r.integers(2, L - 2)
        cor[i:i + 2, j:j + 2] += (r.random() ** 5 * 0.6 + 0.03) * suave(1500, 9000, z[i, 0]) * suave(2.0, 7.0, longe[i, j])
    disco = suave(1.012, 0.988, longe)[..., None]
    mares = 0.80 + 0.16 * np.clip(nuvem(21, 2.4), -1.6, 1.0) + 0.035 * nuvem(22, 1.4)
    mares = mares * (1 - 0.16 * np.clip(longe, 0, 1) ** 4)
    cor = cor * (1 - disco) + (srgb(255, 247, 226) * np.clip(mares, 0.3, 1)[..., None]) * disco
    # Fiapos de nuvem na frente dela, acesos perto da lua e escuros longe.
    fiapo = suave(0.25, 2.1, nuvem(23, 1.75, 7.0) + 0.5 * nuvem(24, 1.3, 4.0) - 0.4 * suave(3000, 13000, z)) * 0.8
    acesa = np.exp(-longe / 3.2)[..., None]
    cor = cor * (1 - fiapo[..., None]) + (srgb(54, 64, 104) * (1 - acesa) + srgb(196, 200, 214) * acesa * 0.9) * fiapo[..., None]
    gravar(nome, cor)


# ── As serras: torres de granito modeladas e fotografadas de frente, sem perspectiva ────────────────────────────
# Cada camada mede 4 de largo por 1 de alto. Da foto só se usa a luz: a cor da noite e o mar de nuvens entram depois.
NT, NZ = 112, 100                                                   # pontos em volta e de alto a baixo de cada torre
OLHAR = math.radians(8)                                             # a câmera olha um pouco de cima


def ruido(r, th, t, voltas, sobe, quantas=26, queda=0.8):
    """Ruído em volta de um tubo, que fecha na emenda: média 0, desvio 1."""
    m, k, fase = r.integers(1, voltas + 1, quantas), r.uniform(-sobe, sobe, quantas), r.uniform(0, 2 * np.pi, quantas)
    peso = r.standard_normal(quantas) * m ** -queda
    soma = sum(p * np.cos(a * th + b * t + f) for p, a, b, f in zip(peso, m, k, fase))
    return soma / math.sqrt((peso ** 2).sum() / 2)


def torre(r, x, y, base, alto, raio):
    """Um tubo de raio variável: fendas em pé, degraus, parede áspera e o topo roído. Devolve os pontos (NZ, NT, 3)."""
    th, t = np.linspace(0, 2 * np.pi, NT, endpoint=False)[None, :], np.linspace(0, 1, NZ)[:, None]
    perfil = (1 - t ** r.uniform(2.6, 9.0)) ** r.uniform(0.40, 0.65) * (1.45 - 0.60 * t)
    forma = 1 - 0.34 * np.clip(1 - np.abs(ruido(r, th, t, 6, 2.0)), 0, 1) ** 5
    forma = forma + 0.12 * ruido(r, th, t, 14, 7) + 0.045 * ruido(r, th, t, 40, 30, 40, 0.3)
    nivel = t + 0.035 * ruido(r, th, t, 5, 4)
    for p in r.uniform(0.25, 0.97, 6):
        forma = forma - r.uniform(0.03, 0.13) * suave(-0.010, 0.010, nivel - p)
    raio = raio * perfil * np.clip(forma, 0.10, None)
    torto = alto * (r.normal(0, 0.035) * t ** 2 + 0.014 * np.sin(r.uniform(4, 9) * t + r.uniform(0, 6)))
    z = base + alto * (t + 0.030 * ruido(r, th, t, 5, 6) * np.minimum(perfil, 1))
    return np.stack([x + torto + raio * np.cos(th), y + raio * np.sin(th), z * np.ones_like(th)], -1)


def malha(nome, pontos, faces, mat):
    m = bpy.data.meshes.new(nome)
    m.vertices.add(len(pontos))
    m.vertices.foreach_set("co", pontos.astype(np.float32).ravel())
    m.loops.add(faces.size)
    m.loops.foreach_set("vertex_index", faces.astype(np.int32).ravel())
    m.polygons.add(len(faces))
    m.polygons.foreach_set("loop_start", np.arange(0, faces.size, faces.shape[1], dtype=np.int32))
    m.update(calc_edges=True)
    m.validate()
    m.materials.append(mat)
    return m


def pinheiro(nome, r, mat):
    """Pinheiro de penhasco, de 1 de altura: tronco torto e a copa em pratos, feita de tufos."""
    lado = r.choice((-1, 1))
    eixo = lambda t: np.array([lado * (0.10 * t + 0.13 * math.sin(2.6 * t)), 0.05 * math.sin(4 * t), t])
    pontos, faces = [], []
    for k in range(8):                                              # o tronco: triângulos em volta do eixo
        a, b, g = eixo(k / 8), eixo((k + 1) / 8), 0.034 * (1.2 - k / 8)
        for v in range(4):
            u, w = v * math.pi / 2, (v + 1) * math.pi / 2
            pontos += [a + g * np.array([math.cos(u), math.sin(u), 0]), a + g * np.array([math.cos(w), math.sin(w), 0]), b]
    for t0 in np.linspace(0.40, 1.0, r.integers(5, 9)) + r.uniform(-0.05, 0.03):
        volta, longe = r.uniform(0, 2 * math.pi), r.uniform(0.03, 0.34) * (1.25 - t0)
        meio = eixo(min(t0, 0.98)) + longe * np.array([math.cos(volta), math.sin(volta), r.uniform(-0.2, 0.3)])
        largo, fino, cai = r.uniform(0.16, 0.34) * (1.25 - 0.62 * t0), r.uniform(0.05, 0.10), r.normal(0, 0.16, 2)
        for _ in range(230):
            a, d = r.uniform(0, 2 * math.pi), math.sqrt(r.random()) * r.uniform(0.75, 1.1)
            x, y = largo * d * math.cos(a), largo * d * math.sin(a)
            tufo = meio + np.array([x, y, fino * (1.1 - min(d, 1) ** 2) * r.uniform(-0.3, 1.0) + cai[0] * x + cai[1] * y])
            pontos += [tufo + r.normal(0, 0.020, 3) * (1.3, 1.3, 0.8) for _ in range(3)]
    pontos = np.array(pontos)
    return malha(nome, pontos, np.arange(len(pontos)).reshape(-1, 3), mat)


def mirante(mat, acesa):
    """O pavilhão de três telhados que vigia o vale, de 1 de altura, com a janela acesa."""
    pontos, faces, luz_ = [], [], []

    def caixa(meia, z0, z1, meia_de_cima, onde):
        n = len(pontos)
        pontos.extend((sx * m, sy * m, z) for m, z in ((meia, z0), (meia_de_cima, z1)) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1)))
        for a in ((0, 1, 5, 4), (1, 2, 6, 5), (2, 3, 7, 6), (3, 0, 4, 7), (4, 5, 6, 7)):
            onde.append([n + i for i in a])
    for k in range(3):
        z, m = 0.27 * k, 0.20 - 0.035 * k
        caixa(m, z, z + 0.17, m, faces)
        caixa(m * 0.72, z + 0.05, z + 0.14, m * 0.72, faces)
        caixa(m * 1.75, z + 0.165, z + 0.205, m * 1.30, faces)      # a aba, e o telhado subindo dela
        caixa(m * 1.30, z + 0.205, z + 0.275, m * 0.80, faces)
        n = len(pontos)
        pontos.extend((sx * m * 0.62, -m - 0.002, z + h) for sx, h in ((-1, 0.04), (1, 0.04), (1, 0.13), (-1, 0.13)))
        luz_.append([n, n + 1, n + 2, n + 3])
    caixa(0.02, 0.80, 1.0, 0.002, faces)
    m = malha("Mirante", np.array(pontos, float), np.array(faces + luz_), mat)
    m.materials.append(acesa)
    m.polygons.foreach_set("material_index", [0] * len(faces) + [1] * len(luz_))
    return m


def cinza(nome, claro, relevo=0.0):
    m = bpy.data.materials.new(nome)
    nos, ligar = m.node_tree.nodes, m.node_tree.links.new
    p = nos["Principled BSDF"]
    p.inputs["Base Color"].default_value = (claro, claro, claro, 1)
    p.inputs["Roughness"].default_value = 1.0
    if relevo:                                                      # a pedra: rachaduras em pé e grão, medidos na camada
        lugar, estica = nos.new("ShaderNodeNewGeometry"), nos.new("ShaderNodeMapping")
        estica.inputs["Scale"].default_value = (1, 1, 0.33)
        ligar(lugar.outputs["Position"], estica.inputs["Vector"])
        racha, grao, junta, alto = (nos.new("ShaderNode" + n) for n in ("TexVoronoi", "TexNoise", "Math", "Bump"))
        racha.feature, junta.operation = "DISTANCE_TO_EDGE", "MULTIPLY_ADD"
        racha.inputs["Scale"].default_value, grao.inputs["Scale"].default_value, grao.inputs["Detail"].default_value = 34, 60, 9
        for n in (racha, grao):
            ligar(estica.outputs["Vector"], n.inputs["Vector"])
        ligar(racha.outputs["Distance"], junta.inputs[0])
        junta.inputs[1].default_value = 0.9
        ligar(grao.outputs[0], junta.inputs[2])
        ligar(junta.outputs[0], alto.inputs["Height"])
        alto.inputs["Distance"].default_value = relevo
        ligar(alto.outputs["Normal"], p.inputs["Normal"])
    return m


def brilha(nome, cor):
    m = bpy.data.materials.new(nome)
    p = m.node_tree.nodes["Principled BSDF"]
    p.inputs["Base Color"].default_value = (0, 0, 0, 1)
    p.inputs["Emission Color"].default_value, p.inputs["Emission Strength"].default_value = (*cor, 1), 1.0
    return m


def fotografar(cena, amostras):
    cena.cycles.samples, cena.cycles.use_denoising = amostras, amostras > 4
    cena.render.filepath = os.path.join(tempfile.gettempdir(), "pds_serra_%d.exr" % os.getpid())
    bpy.ops.render.render(write_still=True)
    foto = bpy.data.images.load(cena.render.filepath)
    p = np.empty(L * A * 4, np.float32)
    foto.pixels.foreach_get(p)
    bpy.data.images.remove(foto)
    os.remove(cena.render.filepath)
    return p.reshape(A, L, 4)[::-1]


def serra(n, cartao, ficha):
    r = np.random.default_rng(40 + n)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    cena = bpy.context.scene
    um = cartao["repete"] / 4.0                                     # cm da Unreal em cada medida da camada
    baixo = cartao["topo"] - um
    altura = lambda z: (z - baixo) / um
    pedra, folha, acesa = cinza("Pedra", 0.42, 0.010), cinza("Folha", 0.10), brilha("Janela", (1, 0, 0))
    arvores = [pinheiro("Pinheiro%d" % k, r, folha) for k in range(7)]
    pontos, plantar, picos = [], [], []
    for k in range(ficha["serras"]):
        x, y = (k + r.uniform(0.1, 0.9)) * 4 / ficha["serras"], r.uniform(0, 1.3)
        alto = ficha["alto"] / um * r.uniform(0.30, 1.0) ** 1.2
        alto = min(alto, (0.93 - y * math.sin(OLHAR)) - altura(ficha["nivel"]) - ficha["pinheiro"] / um)
        raio = (0.5 * alto + 0.3 * ficha["alto"] / um) * r.uniform(*ficha["gorda"])
        grupo = [(x, y, alto, raio)]
        for _ in range(r.integers(5, 11)):                          # os ombros: torres menores em volta da grande
            a, d = r.uniform(0, 2 * math.pi), r.uniform(0.5, 2.1)
            grupo.append((x + raio * d * math.cos(a), y + raio * d * math.sin(a), alto * np.clip(1.04 - 0.33 * d + r.uniform(-0.16, 0.12), 0.2, 0.96), raio * r.uniform(0.40, 0.95)))
        for x_, y_, alto_, raio_ in grupo:
            fundura = 0.55 * ficha["alto"] / um + 0.15 * y_      # o pé some na névoa, também nas de trás, que a câmera vê mais altas
            p = torre(r, x_ % 4, y_, altura(ficha["nivel"]) - fundura, alto_ + fundura, raio_)
            pontos.append(p)
            picos.append((p[-1, 0], alto_))
            normal = np.cross(np.roll(p, -1, 1) - np.roll(p, 1, 1), np.gradient(p, axis=0))
            tamanho = np.linalg.norm(normal, axis=-1)
            cima = normal[..., 2] / np.maximum(tamanho, 1e-12)
            chance = (tamanho * suave(0.12, 0.55, cima) * (p[..., 2] > altura(ficha["nuvem"]) - 0.03)).ravel()
            if chance.sum() > 0:
                quantas = min(r.poisson(ficha["mata"] * chance.sum() * um * um / ficha["pinheiro"] ** 2), 420)
                for q in p.reshape(-1, 3)[r.choice(chance.size, quantas, p=chance / chance.sum())]:
                    plantar.append((q, ficha["pinheiro"] / um * r.uniform(0.45, 1.15)))
    voltas = (np.arange(NZ - 1)[:, None] * NT + np.arange(NT)[None, :]).ravel()
    vizinho = (np.arange(NZ - 1)[:, None] * NT + (np.arange(NT)[None, :] + 1) % NT).ravel()
    uma = np.stack([voltas, vizinho, vizinho + NT, voltas + NT], 1)
    faces = np.concatenate([uma + k * NT * NZ for k in range(len(pontos))])
    rocha = malha("Torres", np.concatenate([p.reshape(-1, 3) for p in pontos]), faces, pedra)
    rocha.polygons.foreach_set("use_smooth", [True] * len(rocha.polygons))
    if ficha.get("mirante"):
        topo, _ = max(picos, key=lambda p: p[1] if abs(p[0][0] - ficha["mirante"]) < 0.5 else -1)
        vigia = mirante(cinza("Laca", 0.22), acesa)
    for desvio in (-4, 0, 4):                                       # a camada se repete dos lados, para a emenda fechar
        o = bpy.data.objects.new("Torres", rocha)
        o.location.x = desvio
        cena.collection.objects.link(o)
        for q, alto in plantar:
            if -0.3 < q[0] + desvio < 4.3:
                o = bpy.data.objects.new("Pinheiro", arvores[r.integers(len(arvores))])
                o.matrix_world = Matrix.Translation((q[0] + desvio, q[1], q[2] - 0.03 * alto)) @ Matrix.Rotation(r.uniform(0, 6.28), 4, "Z") @ Matrix.Scale(alto, 4)
                cena.collection.objects.link(o)
        if ficha.get("mirante"):
            o = bpy.data.objects.new("Mirante", vigia)
            alto = 1.35 * ficha["pinheiro"] / um
            o.matrix_world = Matrix.Translation((topo[0] + desvio, topo[1], topo[2] - 0.10 * alto)) @ Matrix.Rotation(0.5, 4, "Z") @ Matrix.Scale(alto, 4)
            cena.collection.objects.link(o)

    def sol(forca, de):
        d = bpy.data.lights.new("Luz", "SUN")
        d.energy, d.angle = forca, 0.03
        o = bpy.data.objects.new("Luz", d)
        o.rotation_euler = (-Vector(de)).to_track_quat("-Z", "Y").to_euler()
        cena.collection.objects.link(o)
    sol(4.2, (-0.86, 0.22, 0.52))                                   # a lua, de lado e um pouco por trás
    sol(0.30, (0.55, -0.6, 0.8))                                    # e o céu do lado de cá, que deixa ler a pedra
    cena.world = bpy.data.worlds.new("Noite")
    cena.world.node_tree.nodes["Background"].inputs[0].default_value = (0.07, 0.07, 0.07, 1)
    cam = bpy.data.objects.new("Cam", bpy.data.cameras.new("Cam"))
    cam.data.type, cam.data.ortho_scale, cam.data.clip_end = "ORTHO", 4.0, 50
    cam.location = (2, -8 * math.cos(OLHAR), 0.5 + 8 * math.sin(OLHAR))
    cam.rotation_euler = (math.pi / 2 - OLHAR, 0, 0)
    cena.collection.objects.link(cam)
    cena.camera = cam
    cena.render.engine, cena.cycles.device = "CYCLES", "CPU"
    cena.render.film_transparent = True
    cena.render.resolution_x, cena.render.resolution_y = L, A
    cena.render.image_settings.file_format, cena.render.image_settings.color_mode = "OPEN_EXR", "RGBA"
    foto = fotografar(cena, 24)
    fundura = bpy.data.materials.new("Fundura")                     # a mesma foto com a distância no lugar da luz
    nos, ligar = fundura.node_tree.nodes, fundura.node_tree.links.new
    lugar, eixos, acende = (nos.new("ShaderNode" + k) for k in ("NewGeometry", "SeparateXYZ", "Emission"))
    ligar(lugar.outputs["Position"], eixos.inputs[0])
    ligar(eixos.outputs[1], acende.inputs["Strength"])
    ligar(acende.outputs[0], nos["Material Output"].inputs["Surface"])
    cena.view_layers[0].material_override = fundura
    longe = fotografar(cena, 4)

    alfa = np.clip(foto[..., 3], 0, 1)
    solta = np.maximum(alfa, 1e-3)
    luz_ = np.clip(foto[..., 2] / solta, 0, 2)                      # a janela só acende no vermelho
    janela = np.where(foto[..., 0] > 3 * foto[..., 2], np.clip(foto[..., 0] / solta, 0, 1), 0)
    longe = np.clip(longe[..., 0] / np.maximum(longe[..., 3], 1e-3) / 1.3, 0, 1)
    z = cartao["topo"] - (np.arange(A)[:, None] + 0.5) * cartao["repete"] / L
    # O mar de nuvens: sobe até uma altura, com ondas e fiapos, e afoga a base e as gargantas; o que está mais ao fundo, mais.
    ondas = ficha["nuvem"] + ficha["alto"] * (0.14 * nuvem(100 + n, 1.9, 5.0) + 0.05 * nuvem(110 + n, 1.4, 3.5))
    nevoa = suave(ficha["alto"] * 0.34, -ficha["alto"] * 0.22, z - ondas - 0.25 * ficha["alto"] * longe * alfa)
    fiapos = suave(0.8, 2.4, nuvem(120 + n, 1.7, 8.0)) * suave(ficha["alto"] * 0.95, 0, z - ficha["nuvem"]) * 0.55
    de_dentro = 1 - (1 - nevoa) * (1 - fiapos) * (1 - 0.50 * longe)
    nevoa = np.where(alfa > 0, nevoa * (1 - alfa) + de_dentro * alfa, nevoa)
    claro = ficha["clara"] * np.clip(1 + 0.10 * nuvem(130 + n, 2.0, 4.0), 0.6, 1.4)[..., None]
    pedra = ficha["pedra"] * (0.45 + 4.0 * np.minimum(luz_, 0.3))[..., None] + srgb(150, 166, 208) * (1.0 * np.clip(luz_ - 0.05, 0, 1) ** 1.1)[..., None]
    total = 1 - (1 - alfa) * (1 - nevoa)
    peso = np.maximum(total, 1e-4)
    cor = (pedra * (alfa * (1 - nevoa))[..., None] + claro * nevoa[..., None]) / peso[..., None]
    if ficha.get("mirante"):                                        # a luz da janela, com um halo na névoa
        k = np.hypot(np.fft.rfftfreq(L), np.fft.fftfreq(A)[:, None])
        halo = np.fft.irfft2(np.fft.rfft2(janela * alfa) * np.exp(-(k * L / 85.0) ** 2), (A, L))
        cor = cor + (srgb(255, 176, 84) * (janela * alfa * 1.5)[..., None] + srgb(255, 140, 60) * np.clip(halo * 9.0, 0, 0.45)[..., None])
    gravar("T_Serra_%d" % n, cor, np.clip(total, 0, 1))


# Alturas do mundo, em cm. nivel: o chão das serras; alto: a torre mais alta acima dele; gorda: o raio pela altura; nuvem: até
# onde sobe o mar de nuvens; mata: quanto do topo os pinheiros cobrem; mirante: perto de que ponto (0 a 4) fica o pavilhão.
FICHAS = [
    dict(nivel=500, alto=5600, serras=20, gorda=(0.20, 0.42), nuvem=300, pinheiro=170, mata=4.0, pedra=srgb(50, 61, 101), clara=srgb(92, 107, 157)),
    dict(nivel=-1000, alto=2700, serras=20, gorda=(0.18, 0.36), nuvem=-1000, pinheiro=140, mata=3.5, pedra=srgb(39, 48, 84), clara=srgb(86, 101, 150)),
    dict(nivel=-1500, alto=1650, serras=19, gorda=(0.17, 0.34), nuvem=-1500, pinheiro=150, mata=3.0, pedra=srgb(28, 36, 66), clara=srgb(80, 94, 142), mirante=1.7),
    dict(nivel=-1400, alto=1050, serras=15, gorda=(0.17, 0.34), nuvem=-1330, pinheiro=170, mata=2.6, pedra=srgb(17, 23, 45), clara=srgb(72, 86, 132)),
    dict(nivel=-1200, alto=640, serras=11, gorda=(0.18, 0.36), nuvem=-1180, pinheiro=190, mata=2.2, pedra=srgb(8, 11, 24), clara=srgb(58, 70, 112)),
]

if __name__ == "__main__":
    os.makedirs(SAIDA, exist_ok=True)
    if EXTRAS[2:] in ([], ["noite"]):
        noite(planta.FUNDO[0])
        noite(planta.FUNDO[0], "T_NoiteSemLua", False)
    # A pintura mede uma repetição, no lugar do cartão de sempre (o lado 0).
    DO_LADO = {c["nome"]: dict(c, largura=c["repete"]) for c in reversed(planta.FUNDO)}
    for n in () if EXTRAS[2:] == ["noite"] else CAMADAS:
        serra(n, DO_LADO["T_Serra_%d" % n], FICHAS[n])

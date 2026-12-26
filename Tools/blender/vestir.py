# PUNHOS DE SHAOLIN — veste quem luta. O molde sai da pele do corpo e o pano cai de verdade.
#   quem=long     o Long de monge: calça larga com perneiras, túnica sem manga de gola cruzada, faixa com nó e pontas,
#                 bandagens, sapatilhas de pano e o colar de contas;
#   quem=shen     o Shen: a mesma base, túnica de lã crua mais comprida, camisa de manga por baixo e um manto atravessado no
#                 ombro esquerdo;
#   quem=sombra   a tropa do clã: a mesma calça e a mesma faixa, túnica rasgada na barra, mangas, luvas e o rosto coberto de
#                 pano no fundo de um capuz com mantelete em farrapos;
#   quem=garra    o assassino do clã, magro: mais curto, mais rasgado e com lâminas nos punhos;
#   quem=bruto    o pesado: couraça e ombreiras de lamelas de ferro;
#   quem=mestre   o Mestre Sombra, alto: barra inteira com debrum, ombreiras e a luz dos olhos na fresta;
#   quem=arqueiro o que atira de longe: capuz claro, aljava nas costas, braçadeira e o arco na mão esquerda;
#   quem=presa    a Grão-Presa, chefe do bambuzal: couraça, ombreiras, lâminas nos punhos e a máscara de fera, com presas de osso;
#   quem=feiticeiro  o mago da torre, alto e seco: túnica até a canela, em farrapos, um mantelete comprido e, nas costas, um leque de ossos;
#   quem=guarda   o Guarda da Torre: couraça e ombreiras de laca escura e um chapéu de ferro de aba larga com penacho (a lança é à parte);
#   quem=alma     a Alma Presa: um monge velho em farrapos, de olhos acesos, com os grilhões partidos nos punhos;
#   quem=gigante  o Gigante da Cisterna: não veste nada, é esculpido em pedras soltas e costelas de osso (sem as etapas de roupa).
#   blender -b --factory-startup -t 5 -P Tools/blender/vestir.py -- [etapas] [chave=valor ...]
# Etapas, nesta ordem, separadas por vírgula (sem nada, todas):
#   calca, tunica, acessorios   as peças;
#   malha                       junta tudo, abre num mapa só e assa os desenhos do pano;
#   ossos                       prende aos ossos e tira a pele que a roupa esconde;
#   fotos                       as fotos de conferência, em repouso e nas poses;
#   saida                       a pele e a malha (SK_Long.bin, SK_Sombra.bin...) com a sua ficha, que o Tools/montar-trajes.py
#                               lê na Unreal.
# Cada etapa guarda o que fez e a seguinte parte dali: dá para repetir só uma. Tudo leva uns 5 minutos.
# Chaves: corpo=prova (ensaia o monge num corpo pronto da Epic, sem ele exportado) ou corpo=<pasta> (outra exportação, que não a
#         de Art/<quem>), tamanho=2048 (o lado do mapa do pano), poses=repouso,guarda,chute  lados=frente,quina,costas
# Dos monges, lê Art/Long/Long_Body.fbx e Long_Head.fbx (Tools/tirar-monges.py), e os do Shen. Escreve em Art/<quem>/Traje (e o
# ensaio dos monges em Art/<quem>/Prova), fora do Git: o corpo é da Epic. A roupa é nossa, feita por este script.
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from alfaiate import *

sys.path.insert(0, os.path.join(RAIZ, "Tools"))
from mathutils import Quaternion
from tintas_dos_trajes import FIO, LISAS, LUZES, METAL, POEIRA, QUANTA_POEIRA, SUJEIRA, TINTAS

TODAS = ["calca", "tunica", "acessorios", "malha", "ossos", "fotos", "saida"]
PEDIDO = dict(quem="long", corpo="", tamanho="2048", poses="repouso,guarda,chute", lados="frente,quina,costas", amostras="24")
ETAPAS = []
for x in sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []:
    if "=" in x:
        PEDIDO[x.split("=")[0]] = x.split("=", 1)[1]
    else:
        ETAPAS += x.split(",")
ETAPAS = ETAPAS or TODAS
if set(ETAPAS) - set(TODAS):
    raise SystemExit("não conheço a etapa %s; as que existem: %s" % (", ".join(set(ETAPAS) - set(TODAS)), ", ".join(TODAS)))
# Quem se veste: a pasta em Art, o traje das tintas, o corpo pronto da Epic (nos monges, só o do ensaio) e o que muda no molde: a
# altura da barra da túnica, a do mantelete na frente, quanto ele desce atrás, quanto a barra rasga, quanto pano sobra no
# pescoço (num corpo magro, muito pano embola no peito) e as peças a mais
QUEM = {
    "long": dict(pasta="Long", traje="longTemplo", corpo="m_tal_unw", barra=0.64, a_mais=["contas"]),
    "shen": dict(pasta="Shen", traje="shenMontanha", corpo="m_med_nrw", barra=0.53, a_mais=["mangas", "manto"]),
    "sombra": dict(pasta="Sombra", traje="sombra", corpo="m_med_nrw", barra=0.64, manto=1.312, atras=0.030, rasga=1.0, a_mais=[]),
    "garra": dict(pasta="Garra", traje="garra", corpo="m_med_unw", barra=0.72, manto=1.330, atras=0.030, rasga=1.35, solto=0.6, a_mais=["laminas"]),
    "bruto": dict(pasta="Bruto", traje="bruto", corpo="m_med_ovw", barra=0.62, manto=1.400, atras=0.010, rasga=1.0, a_mais=["couraca", "ombreiras"]),
    "mestre": dict(pasta="MestreSombra", traje="mestreSombra", corpo="m_tal_nrw", barra=0.52, manto=1.300, atras=0.110, rasga=0.0, a_mais=["ombreiras", "olhos"]),
    "arqueiro": dict(pasta="Arqueiro", traje="arqueiro", corpo="m_med_unw", barra=0.66, manto=1.350, atras=0.010, rasga=0.7, solto=0.8, a_mais=["arco"]),
    "presa": dict(pasta="GraoPresa", traje="graoPresa", corpo="m_med_ovw", barra=0.60, manto=1.345, atras=0.060, rasga=1.2, a_mais=["couraca", "ombreiras", "laminas", "olhos", "mascara"]),
    "feiticeiro": dict(pasta="Feiticeiro", traje="feiticeiro", corpo="m_tal_unw", barra=0.34, manto=1.180, atras=0.150, rasga=1.6, solto=0.9, a_mais=["olhos", "leque"]),
    "guarda": dict(pasta="GuardaDaTorre", traje="guardaDaTorre", corpo="m_tal_nrw", barra=0.60, manto=1.360, atras=0.020, rasga=0.0, a_mais=["couraca", "ombreiras", "elmo"]),
    "alma": dict(pasta="AlmaPresa", traje="almaPresa", corpo="m_med_unw", barra=0.42, manto=1.290, atras=0.060, rasga=1.9, solto=0.8, a_mais=["olhos", "grilhoes"]),
    "gigante": dict(pasta="Gigante", traje="gigante", corpo="m_med_ovw", a_mais=["pedra"]),
}
MOLDE = QUEM[PEDIDO["quem"]]
DO_CLA, NOME, TRAJE, A_MAIS = PEDIDO["quem"] not in ("long", "shen"), "SK_" + MOLDE["pasta"], MOLDE["traje"], MOLDE["a_mais"]
ESCULPIDO = "pedra" in A_MAIS
DE_ART = RAIZ + "/Art/%s/" % MOLDE["pasta"]
# a pasta do que o tirar-monges.py escreveu; vazia quando se veste um dos corpos prontos
EXPORTADO = "" if DO_CLA or PEDIDO["corpo"] == "prova" else PEDIDO["corpo"] + "/" if PEDIDO["corpo"] else DE_ART
PASTA = EXPORTADO + "Traje/" if EXPORTADO else DE_ART + ("Traje/" if DO_CLA else "Prova/")
os.makedirs(PASTA, exist_ok=True)
O, CENA, INICIO = bpy.data.objects, bpy.context.scene, time.time()
DELE = ((1, "l"), (-1, "r"))            # o lado em X e a letra dos ossos: a esquerda dele é +X


def diz(texto):
    print("[TRAJE] %3.0f s  %s" % (time.time() - INICIO, texto), flush=True)


# ── 1. O corpo e as medidas ─────────────────────────────────────────────────────────────────────────
# Os números das peças foram acertados no corpo de prova (m_tal_unw, 181 cm). Z() e X() levam cada altura e cada largura
# para o corpo que está sendo vestido, pelas juntas.
CORPO = corpo_exportado(EXPORTADO, MOLDE["pasta"]) if EXPORTADO else corpo_de_prova(MOLDE["corpo"])
J, V, P, V0, P0 = CORPO.juntas, CORPO.leve.v, CORPO.leve.P, CORPO.fino.v, CORPO.fino.P
JUNTAS_DA_PROVA = {"foot_l": 0.087, "calf_l": 0.521, "thigh_l": 0.963, "spine_03": 1.168, "spine_05": 1.416, "neck_01": 1.521, "head": 1.626}


def Z(z):
    return float(np.interp(z, [0, *JUNTAS_DA_PROVA.values(), 1.81], [0, *(J[n][2] for n in JUNTAS_DA_PROVA), J["head"][2] + 0.184]))


def X(x):
    return x * J["upperarm_l"][0] / 0.164


def alturas(*zs):
    return [Z(z) for z in zs]


def parte(P_, *comecos, fim=""):
    """Quanto cada ponto obedece aos ossos que começam (e acabam) assim."""
    return sum((P_[:, i] for i, n in enumerate(CORPO.nomes) if n.startswith(comecos) and n.endswith(fim)), np.zeros(len(P_)))


BRACO = parte(P, "upperarm", "lowerarm", "hand", "index", "middle", "ring", "pinky", "thumb", "wrist")
# o decote em V: meia largura, topo e fundo; e o buraco do pescoço, uma elipse vista de cima
DECOTE_X, DECOTE_TOPO, DECOTE_FUNDO = X(0.074), Z(1.530), Z(1.335)
INCLINA = DECOTE_X / (DECOTE_TOPO - DECOTE_FUNDO)
GOLA_Y, GOLA_RX, GOLA_RY = float(J["neck_01"][1]) - 0.022, X(0.084), X(0.078)
CIMA = np.array([0.0, 0.0, 1.0])
LADO = np.array([1.0, 0.0, 0.0])


def no_buraco(x, y):
    """1 na beira do buraco do pescoço, menos que 1 dentro."""
    return float(np.hypot(x / GOLA_RX, (y - GOLA_Y) / GOLA_RY))


def meio_da_caixa(p):
    return (p.max(0) + p.min(0)) / 2


def guardar(etapa, objetos):
    bpy.data.libraries.write(PASTA + etapa + ".blend", set(objetos))


def abrir(etapa):
    if not os.path.exists(PASTA + etapa + ".blend"):
        raise SystemExit("falta a etapa %s: rode com ela antes" % etapa)
    with bpy.data.libraries.load(PASTA + etapa + ".blend") as (de, para):
        para.objects = de.objects
    for o in para.objects:
        CENA.collection.objects.link(o)


# ── 2. Calça, perneiras e ligas ───────────────────────────────────────────────────────────────────────


def calca():
    corpo, pecas = O["Corpo"], []
    liga, barra = Z(0.335), Z(0.235)
    for s, l in DELE:                   # as perneiras: bandagem em espiral, do tornozelo ao meio da canela
        joelho, tornozelo = J["calf_" + l], J["foot_" + l]
        quem = (parte(P0, "calf", "foot", fim="_" + l) > 0.4) & (V0[:, 2] < Z(0.45)) & (V0[:, 2] > tornozelo[2] - 0.02)
        comprido = np.linalg.norm(tornozelo - joelho)
        pecas.append(tubo_de_pano("Perneira_" + l, V0[quem], joelho, tornozelo, comprido * 0.42, comprido, 0.004, voltas=48, passo=0.0045,
                                  perfil=enrolado(0.036, 0.0035, s, semente=s + 5)))
    z, nor = V[:, 2], normais(corpo)
    quem = (parte(P, "thigh", "calf", "pelvis", "spine_01", "spine_02") > 0.3) & (z > Z(0.20)) & (z < Z(1.10)) & (BRACO < 0.1)
    folga = np.interp(z, alturas(0.22, 0.34, 0.50, 0.75, 0.95, 1.08), [0.0405, 0.0608, 0.0608, 0.0486, 0.0297, 0.0122])
    entre_as_pernas = np.clip(-nor[:, 0] * np.sign(V[:, 0]), 0, 1) * np.interp(z, alturas(0.45, 0.60, 0.86, 0.92), [0.35, 0.8, 0.8, 0])
    c = casca("Calca", corpo, quem, folga * (1 - entre_as_pernas), lado=0.014)
    cortar(c, (0, 0, Z(1.045)), (0, 0, 1))
    cortar(c, (0, 0, barra), (0, 0, -1))
    p = pontos(c)
    cintura, boca, alvo = np.clip((p[:, 2] - Z(1.02)) / 0.012, 0, 1), p[:, 2] < barra + 0.030, p.copy()

    def da_perneira(l, faixa):
        q = pontos(O["Perneira_" + l])
        q = q[np.abs(q[:, 2] - liga + 0.01) < faixa]
        return q, np.array([*meio_da_caixa(q)[:2], liga])
    for s, l in DELE:                   # a boca da calça sobe e fecha por fora da perneira, na altura da liga
        q = boca & (p[:, 0] * s > 0)
        per, meio = da_perneira(l, 0.02)
        u = p[q, :2] - meio_da_caixa(p[q, :2])
        raio = contorno(per, meio, CIMA, LADO, -0.01, 0.02, 72)
        ang = np.arctan2(u[:, 1], u[:, 0]) % (2 * np.pi)
        alvo[q, :2] = meio[:2] + unidade(u) * (np.interp(ang, np.linspace(0, 2 * np.pi, 73), np.append(raio, raio[0])) + 0.004)[:, None]
        alvo[q, 2] = liga + (p[q, 2] - barra - 0.015)
    obstaculo(corpo)
    for o in pecas:
        obstaculo(o, 0.002)
    cair(c, np.maximum(cintura, boca), quadros=65, alvo=alvo, dobra=5.0, tensao=15)
    for s, l in DELE:                   # a liga amarra a boca da calça na perneira
        per, meio = da_perneira(l, 0.03)
        pecas.append(tubo_de_pano("Liga_" + l, per, meio + CIMA * 0.013, meio - CIMA * 0.013, 0.0, 0.026, 0.0085, voltas=48, passo=0.0032,
                                  faixa=0.02, perfil=enrolado(0.0105, 0.0022, s, 0.0004, 3)))
    guardar("calca", [c, *pecas])


# ── 3. Túnica ─────────────────────────────────────────────────────────────────────────────────────────


def tunica():
    corpo, calca_ = O["Corpo"], O["Calca"]
    z, barra, voltas = V[:, 2], Z(MOLDE["barra"]), 120
    ang = np.linspace(0, 2 * np.pi, voltas, endpoint=False)
    # o tronco, da pele; no ombro o molde vai um pouco além da junta, para a cava poder cortar reto
    do_ombro = (V - J["upperarm_l"] * np.stack([np.sign(V[:, 0]), np.ones(len(V)), np.ones(len(V))], 1))
    do_ombro = do_ombro[:, 0] * 0.55 * np.sign(V[:, 0]) - 0.83 * do_ombro[:, 2]
    quem = (z > Z(0.93)) & (z < Z(1.55)) & (parte(P, "head") < 0.2) & ((BRACO < 0.5) | (do_ombro < 0.085))
    quem &= ~((np.abs(V[:, 0]) > X(0.24)) & (z < Z(1.30)))
    folga = np.interp(z, alturas(0.93, 1.05, 1.20, 1.35, 1.45, 1.52), [0.030, 0.030, 0.026, 0.018, 0.011, 0.006])
    t = casca("Tunica", corpo, quem, folga, lado=0.01, vezes=6)
    # a saia, um sino em volta do corpo com a calça, com ondas que viram pregas quando o pano cai
    cheio = np.concatenate([V[(np.abs(V[:, 0]) < X(0.24)) & (BRACO < 0.3)], pontos(calca_)])
    niveis, fileiras = np.linspace(Z(1.12), barra - 0.12, 34), []
    for h in niveis:
        h_ = max(h, barra - 0.02)
        q = cheio[np.abs(cheio[:, 2] - h_) < 0.02]
        cy = meio_da_caixa(q)[1]
        r = contorno(q, np.array([0, cy, 0]), CIMA, LADO, h_, 0.02, voltas) + np.interp(h, alturas(0.64, 0.80, 0.98, 1.12), [0.055, 0.032, 0.022, 0.018])
        r = r + np.interp(h, alturas(0.64, 0.95, 1.05), [0.016, 0.006, 0.0]) * np.cos(10 * ang + 0.8 * np.sin(3 * ang))
        fileiras.append(np.stack([r * np.cos(ang), cy + r * np.sin(ang), np.full(voltas, h)], 1))
    tampas = [tuple(range(voltas - 1, -1, -1)), tuple(range((len(niveis) - 1) * voltas, len(niveis) * voltas))]
    saia = nova("Saia", np.concatenate(fileiras), aneis(np.array(fileiras)) + tampas)
    bpy.ops.object.select_all(action="DESELECT")
    saia.select_set(True)
    t.select_set(True)
    bpy.context.view_layer.objects.active = t
    bpy.ops.object.join()
    refazer(t, 0.014, 8)
    if MOLDE.get("rasga"):              # a barra em farrapos
        sobe = farrapos(41, 30, (0.015, 0.075 * MOLDE["rasga"]), 6, 0.17)
        cortar_onde(t, lambda q: q[:, 2] - barra - sobe(np.arctan2(q[:, 1] + 0.01, q[:, 0])))
    else:
        cortar(t, (0, 0, barra), (0, 0, -1))
    beira = recortar(t, barra)
    p = pontos(t)
    repouso = p.copy()
    # a cintura aperta e sobe três centímetros, para o peito ficar folgado por cima da faixa
    c0, c1 = Z(1.012), Z(1.078)
    faixa = np.clip(np.minimum(p[:, 2] - c0, c1 - p[:, 2]) / 0.006, 0, 1)
    q, alvo, preso = faixa > 0, p.copy(), np.zeros(len(p))
    preso[beira] = 1
    perto = cheio[(cheio[:, 2] > c0 - 0.02) & (cheio[:, 2] < c1 + 0.02)]
    cy = meio_da_caixa(perto)[1]
    raio = contorno(perto, np.array([0, cy, 0]), CIMA, LADO, (c0 + c1) / 2, 0.08, voltas)
    u = p[q, :2] - [0, cy]
    raio = np.interp(np.arctan2(u[:, 1], u[:, 0]) % (2 * np.pi), np.append(ang, 2 * np.pi), np.append(raio, raio[0]))
    alvo[q, :2] = [0, cy] + unidade(u) * (raio + 0.008)[:, None]
    alvo[q, 2] = p[q, 2] + 0.03
    obstaculo(corpo)
    obstaculo(calca_)
    cair(t, np.maximum(preso, faixa), quadros=70, alvo=alvo, dobra=14.0, tensao=15, folga=0.005, massa=0.35)
    molde = nova("Molde", repouso, [tuple(f.vertices) for f in t.data.polygons])      # a túnica antes de cair, para achar costura e beira
    molde.hide_render = True
    guardar("tunica", [t, molde])


def recortar(t, barra):
    """Abre as cavas, o decote e os rasgos dos lados da saia. Devolve os pontos da gola, que ficam presos enquanto o pano cai."""
    bm = bmesh.new()
    bm.from_mesh(t.data)

    def fatiar(ponto, normal, onde):
        g = [f for f in bm.faces if onde(f.calc_center_median())]
        bmesh.ops.bisect_plane(bm, geom=list({e for f in g for e in f.edges}) + list({x for f in g for x in f.verts}) + g, plane_co=ponto, plane_no=normal, dist=1e-5)

    def tirar(quais):
        bmesh.ops.delete(bm, geom=[f for f in bm.faces if quais(f.calc_center_median())], context="FACES")
    for s in (-1, 1):                   # a cava: um corte quase em pé, com uma sobra curta por cima do ombro
        p0, dr = Vector((X(0.186) * s, 0, Z(1.47))), Vector((0.993 * s, 0, -0.10)).normalized()

        def do_braco(c):
            return c.x * s > X(0.12) and c.z > Z(1.22)
        fatiar(p0, dr, do_braco)
        tirar(lambda c: do_braco(c) and (c - p0).dot(dr) > 0)
    fechado = DO_CLA                    # no clã a túnica fecha até o pescoço, por baixo do mantelete
    for s in () if fechado else (-1, 1):                # o decote em V
        a, b = Vector((DECOTE_X * s, 0, DECOTE_TOPO)), Vector((0, 0, DECOTE_FUNDO))
        n = (b - a).cross(Vector((0, 1, 0))).normalized()
        fatiar(a, n if n.z > 0 else -n, lambda c: c.y < 0.03 and c.z > DECOTE_FUNDO - 0.035)
    for x in bm.verts:                  # a beira de trás assenta no contorno do buraco
        r = no_buraco(x.co.x, x.co.y)
        if x.co.z > Z(1.46) and abs(r - 1) * GOLA_RX < 0.0075:
            x.co.x, x.co.y = x.co.x / r, GOLA_Y + (x.co.y - GOLA_Y) / r
    tirar(lambda c: (c.z > Z(1.45) and no_buraco(c.x, c.y) < 0.995) or
          (not fechado and c.y < 0.03 and c.z > DECOTE_FUNDO and abs(c.x) < INCLINA * (c.z - DECOTE_FUNDO)))
    tirar(lambda c: c.z < Z(0.90) and abs(c.x) > X(0.15) and abs(c.y + 0.015) < 0.008)      # os rasgos da saia
    bmesh.ops.delete(bm, geom=[x for ilha in ilhas(bm)[1:] for x in ilha], context="VERTS")
    bm.verts.index_update()
    beira = [x.index for x in bm.verts if x.is_boundary and x.co.z > DECOTE_FUNDO - 0.01
             and (no_buraco(x.co.x, x.co.y) < 1.2 or not fechado and abs(x.co.x) < INCLINA * (x.co.z - DECOTE_FUNDO) + 0.02)]
    bm.to_mesh(t.data)
    bm.free()
    t.data.update()
    return beira


# ── 4. Faixa, gola, viés, bandagens, sapatilhas e contas ─────────────────────────────────────────────────
FAIXA_BAIXO, FAIXA_ALTO = Z(1.035), Z(1.125)


def faixa_e_no():
    """Três voltas largas, um pouco caídas na frente; o nó para o lado esquerdo dele e as duas pontas soltas."""
    t, feitos = O["Tunica"], []
    p = pontos(t)
    perto = p[(p[:, 2] > FAIXA_BAIXO - 0.03) & (p[:, 2] < FAIXA_ALTO + 0.03)]
    cy = meio_da_caixa(perto)[1]
    onda, fina = rugas(11, 10, (0, 2), (250, 900)), rugas(12, 8, (1, 5), (900, 1700))

    def perfil(a, h):
        volta = (h + 0.012 * np.cos(a) + 0.006 * np.sin(2 * a + 1)) / 0.036
        k, f = np.floor(volta), volta % 1.0
        return 0.0045 * (1 - f) * np.clip((1 - f) * 9, 0, 1) + 0.0032 * onda(a + 2.1 * k, h) + 0.0011 * fina(a, h) + 0.004
    fx = tubo_de_pano("Faixa", perto, (0, cy, FAIXA_ALTO), (0, cy, FAIXA_BAIXO), 0.0, FAIXA_ALTO - FAIXA_BAIXO, 0.007 if "manto" in A_MAIS else 0.003, voltas=150, passo=0.0035,
                      faixa=0.022, perfil=perfil)
    p = pontos(fx)
    p[:, 2] -= 0.014 * np.clip(-np.sin(np.arctan2(p[:, 1] - cy, p[:, 0])), 0, 1) ** 2
    por_pontos(fx, p)
    feitos.append(fx)

    ang, z_no = -np.pi / 2 + 0.42, (FAIXA_BAIXO + FAIXA_ALTO) / 2 - 0.016
    fora = np.array([np.cos(ang), np.sin(ang), 0])
    lado = np.array([-fora[1], fora[0], 0])
    centro = np.array([0, cy, z_no]) + fora * (max((p[np.abs(p[:, 2] - z_no) < 0.012] - [0, cy, 0]) @ fora) + 0.008)
    v, f = esfera(np.zeros(3), 1.0, 4)
    v = np.array(v)
    r = 1 + 0.10 * np.sin(9 * v[:, 2] + 2.5 * v[:, 0] + 1.2 * np.sin(3 * v[:, 1])) + 0.10 * rugas(21, 7, (1, 3), (2.0, 7.0))(np.arctan2(v[:, 1], v[:, 0]), v[:, 2])
    r *= 1 - 0.20 * np.exp(-(v[:, 0] / 0.22) ** 2) * (v[:, 1] < 0.3)
    q = v * r[:, None] * [0.036, 0.026, 0.030]
    feitos.append(nova("Faixa_no", centro + q[:, :1] * lado - q[:, 1:2] * fora + q[:, 2:] * CIMA, f))

    for o, g in ((O["Corpo"], 0.004), (O["Calca"], 0.004), (t, 0.003)):
        obstaculo(o, g)
    for k, (abre, comprido, largo) in enumerate(((-0.75, 0.50, 0.088), (0.80, 0.41, 0.084))):
        us, hs = np.linspace(-1, 1, 17), np.linspace(0, comprido, int(comprido / 0.012))
        aperto = np.interp(hs, [0, 0.04, 0.12], [0.42, 0.66, 1.0])      # o nó junta o pano; mais abaixo ele abre
        g = np.zeros((len(hs), 17, 3))
        for j, h in enumerate(hs):
            meio = centro + fora * (0.020 + 0.006 * k + 0.05 * h) + lado * (abre * (0.022 + 0.16 * h)) - CIMA * (0.012 + h * 0.985)
            prega = 0.0065 * np.cos(us * np.pi * 2.0 + k) * (0.35 + 0.65 * np.exp(-h * 9))
            g[j] = meio + (us * largo / 2 * aperto[j])[:, None] * lado + prega[:, None] * fora
        ponta = nova("Faixa_ponta%d" % k, g.reshape(-1, 3), aneis(g, fechado=False))
        cair(ponta, np.repeat((hs < 0.02).astype(float), 17), quadros=50, dobra=9.0, tensao=20, massa=0.3, proprio=False)
        feitos.append(espessura(ponta, 0.0035))
        obstaculo(ponta, 0.003)
    return feitos


def gola():
    """A tira sai da cintura à direita dele, cruza o peito, dá a volta no pescoço em pé e some por baixo dela mesma: o lado
    esquerdo dele fica por cima. No clã ela só cruza o peito: o resto fica debaixo do mantelete."""
    t = O["Tunica"]
    p, n_t, arv = pontos(t), normais(t), arvore([t], [0.0])

    def pela_frente(comeco, lado):
        """Desce um raio na frente do peito, de baixo para cima, pela beira do decote."""
        linha = []
        for h in np.arange(comeco, DECOTE_TOPO, 0.005):
            x = lado * INCLINA * (h - DECOTE_FUNDO)
            c = arv.ray_cast(Vector((x + 0.004 * lado, -1, h)), Vector((0, 1, 0)))[0]
            if c is None or c.y > 0.05 or (h > DECOTE_FUNDO + 0.08 and no_buraco(x, c.y) < 1.03):
                break
            linha.append(np.array([x, c.y, h]))
        return linha

    def angulo(q):
        return np.arctan2((q[1] - GOLA_Y) / GOLA_RY, q[0] / GOLA_RX)
    de_cima, de_baixo, atras = pela_frente(FAIXA_ALTO - 0.045, 1), [] if DO_CLA else pela_frente(DECOTE_FUNDO + 0.004, -1), []
    for a in [] if DO_CLA else np.linspace(angulo(de_cima[-1]), angulo(de_baixo[-1]) % (2 * np.pi), 60)[2:-2]:
        x, y = GOLA_RX * 1.05 * np.cos(a), GOLA_Y + GOLA_RY * 1.05 * np.sin(a)
        c = arv.ray_cast(Vector((x, y, Z(1.60))), Vector((0, 0, -1)))[0]
        if c is not None and c.z > Z(1.44):
            atras.append(np.array(c))
    # `marca` diz em que trecho está cada ponto: 0 a 1 o lado de cima, 1 a 2 atrás do pescoço, 2 a 3 o lado de baixo
    marca = np.concatenate([np.linspace(k, k + 1, len(q)) for k, q in enumerate((de_cima, atras, de_baixo)) if len(q)])
    r = passos(np.column_stack([np.array(de_cima + atras + de_baixo[::-1]), marca]), 0.008)
    firme = 2 if DO_CLA else 1              # no peito da Sombra o pano faz mais dobras, e a tira passa por cima delas
    cam, marca = suave(r[:, :3], 14 * firme), r[:, 3]
    fora = unidade(np.array([(n_t * np.exp(-((np.linalg.norm(p - q, axis=1) / 0.022) ** 2))[:, None]).sum(0) for q in cam]))
    fora = unidade(suave(fora, 30))
    atravessa = unidade(np.cross(unidade(suave(np.gradient(cam, axis=0), 10)), fora))
    em_pe = suave(np.interp(marca, [0, 1.02, 1.22, 1.78, 1.98, 3], [0, 0, 1, 1, 0, 0])[:, None], 20)      # 0 deitada no peito, 1 em pé
    do_pescoco = unidade(cam * [1, 1, 0] - [0, GOLA_Y, 0])
    para_fora_, para_dentro = 0.031 * (1 - em_pe) + 0.010 * em_pe, 0.011 * (1 - em_pe) + 0.030 * em_pe
    sobe = unidade(-atravessa * (1 - em_pe) + (CIMA - do_pescoco * 0.30) * em_pe)
    sai = unidade(fora * (1 - em_pe) + do_pescoco * em_pe)
    us = np.linspace(-1, 1, 7)
    g = np.stack([cam + (atravessa * para_fora_ * u if u > 0 else sobe * para_dentro * -u) for u in us], 1)
    altura = np.interp(marca, [0, 0.12, 0.24, 1.0, 2.6, 2.95, 3.0], [0.0015, 0.0025, 0.0095, 0.0095, 0.0085, 0.0045, 0.0045])
    tudo, subida = arvore([t, O["Corpo"]], [0.0, 0.001]), np.zeros(g.shape[:2])
    for _ in range(5):                  # sobe só na direção da própria tira, com a subida alisada: a beira continua reta
        falta = np.zeros_like(subida)
        for i in range(len(g)):
            for k in range(7):
                q = Vector(g[i, k] + sai[i] * subida[i, k])
                c, n, _, _ = tudo.find_nearest(q)
                d = (q - c).dot(n)
                if d < altura[i]:
                    falta[i, k] = min(0.03, (altura[i] - d) / max(0.45, np.dot(n, sai[i])))
        for _ in range(3):
            m = falta.copy()
            m[1:-1] = np.maximum(falta[1:-1], np.maximum(falta[:-2], falta[2:]) * 0.9)
            m[:, 1:-1] = np.maximum(m[:, 1:-1], np.maximum(falta[:, :-2], falta[:, 2:]) * 0.9)
            falta = m
        subida += falta
        for _ in range(10 * firme):
            m = suave(subida, 1)
            m[:, 1:-1] = (m[:, :-2] + 2 * m[:, 1:-1] + m[:, 2:]) / 4
            m[:, 0], m[:, -1] = (m[:, 0] + m[:, 1]) / 2, (m[:, -1] + m[:, -2]) / 2
            subida = m
    g = g + sai[:, None] * subida[..., None]
    o = nova("Gola", g.reshape(-1, 3), aneis(g, fechado=False))
    if np.mean(np.sum(normais(o).reshape(-1, 7, 3)[:, 3] * sai, 1)) < 0:
        o.data.flip_normals()
    return [espessura(o, 0.0040)]


def debrum(nome, cam, p, n_t):
    """Uma beira de pano (os pontos `cam`, em volta) dobrada para dentro, com a grossura de uma costura; p e n_t são os pontos e
    as normais da peça dela."""
    corte = [(0.011, 0.0008), (0.011, 0.0046), (0.004, 0.0056), (-0.002, 0.0044), (-0.0036, 0.0015), (-0.002, -0.0016), (0.004, -0.0022), (0.009, -0.0012)]

    def media(q, de, largo):
        w = np.exp(-((np.linalg.norm(p - q, axis=1) / largo) ** 2))
        return (de * w[:, None]).sum(0) / w.sum()
    fecha = np.concatenate([cam[-12:], cam, cam[:13]])          # sobra dos dois lados, para alisar sem marcar a emenda
    q = suave(passos(fecha, 0.007), 5)
    sobra = max(1, int(round(np.linalg.norm(np.diff(fecha[:13], axis=0), axis=1).sum() / 0.007)))
    q = q[sobra:-sobra]
    fora = unidade(np.array([media(x, n_t, 0.012) for x in q]))
    segue = unidade(np.gradient(np.concatenate([q[-1:], q, q[:1]]), axis=0)[1:-1])
    entra = unidade(np.cross(segue, fora))
    if np.mean(np.sum((np.array([media(x, p, 0.02) for x in q]) - q) * entra, 1)) < 0:
        entra = -entra
    g = np.stack([q + entra * a + fora * b for a, b in corte], 1)
    return para_fora(nova(nome, g.reshape(-1, 3), rosca(*g.shape[:2])))


def vies():
    """O debrum das cavas, dos rasgos e da barra da túnica."""
    t, molde = O["Tunica"], O["Molde"]
    p, r, n_t = pontos(t), pontos(molde), normais(t)
    return [debrum("Vies_%d" % k, p[laco], p, n_t) for k, laco in enumerate(b for b in beiras(molde) if len(b) > 20 and r[b][:, 2].mean() < Z(1.44))]


def rosca(m, n):
    """As faces de uma grade fechada nos dois sentidos."""
    return [(i * n + j, i * n + (j + 1) % n, ((i + 1) % m) * n + (j + 1) % n, ((i + 1) % m) * n + j) for i in range(m) for j in range(n)]


def bandagens():
    feitos = []
    for s, l in DELE:
        punho, cotovelo = J["hand_" + l], J["lowerarm_" + l]
        quem = parte(P0, "lowerarm", "hand", "wrist", fim="_" + l) > 0.4
        feitos.append(tubo_de_pano("Bandagem_" + l, V0[quem], punho, cotovelo, -0.012, np.linalg.norm(cotovelo - punho) * 0.66, 0.0025, voltas=40, passo=0.0045,
                                   perfil=enrolado(0.030, 0.0028, -s, semente=s + 9), faixa=0.008, frente=(0, -0.5, 0.8)))
    return feitos


def calcados():
    """Meia de pano e sapatilha preta: gáspea fechada na frente, boca baixa no tornozelo, sola clara."""
    corpo, feitos = O["Corpo"], []
    dos_pes = parte(P, "foot", "ball", "toe", "bigtoe", "indextoe", "middletoe", "ringtoe", "littletoe", "calf") > 0.3
    for s, l in DELE:
        t = J["foot_" + l]
        eixo = unidade((J["ball_" + l] - t) * [1, 1, 0])
        comprido = np.linalg.norm((J["ball_" + l] - t)[:2])
        pe, adiante = dos_pes & (V[:, 0] * s > 0), (V - t) @ eixo
        meia = casca("Meia_" + l, corpo, pe & (V[:, 2] < t[2] + 0.05), np.full(len(V), 0.0035), lado=0.007)
        cortar(meia, (0, 0, t[2] + 0.022), (0, 0, 1))
        sap = casca("Sapatilha_" + l, corpo, pe & (V[:, 2] < t[2] + 0.035), np.interp(adiante, [0, comprido, comprido + 0.06], [0.0075, 0.0085, 0.0105]),
                    lado=0.008, vezes=26)
        for o, chao in ((meia, 0.006), (sap, 0.004)):
            q = pontos(o)
            q[:, 2] = np.maximum(q[:, 2], chao)
            por_pontos(o, q)
        cortar(sap, (0, 0, 0.0045), (0, 0, -1))
        planta = pontos(sap)
        bm = bmesh.new()
        bm.from_mesh(sap.data)
        boca, n_boca = Vector(t - CIMA * 0.020), Vector((eixo[0] * 0.10, eixo[1] * 0.10, 1)).normalized()
        gaspea, n_gaspea = Vector(t + eixo * comprido * 0.66), Vector((-eixo[0], -eixo[1], -0.35)).normalized()
        for ponto, normal in ((boca, n_boca), (gaspea, n_gaspea)):
            bmesh.ops.bisect_plane(bm, geom=bm.verts[:] + bm.edges[:] + bm.faces[:], plane_co=ponto, plane_no=normal, dist=1e-5)

        def aberto(c):
            acima = (c - boca).dot(n_boca)
            return acima > 0.035 or (acima > 0 and (c - gaspea).dot(n_gaspea) > 0)
        bmesh.ops.delete(bm, geom=[f for f in bm.faces if aberto(f.calc_center_median())], context="FACES")
        bm.to_mesh(sap.data)
        bm.free()
        sap.data.update()
        feitos += [meia, espessura(sap, 0.003, 1), sola(l, planta)]
    return feitos


def sola(l, planta):
    """O contorno do pé no chão, quase nada maior que a sapatilha."""
    chao = planta[planta[:, 2] < 0.024][:, :2]
    c = meio_da_caixa(chao)
    ang, u = np.linspace(0, 2 * np.pi, 72, endpoint=False), chao - c
    au, ru = np.arctan2(u[:, 1], u[:, 0]), np.linalg.norm(u, axis=1)

    def raio(a):
        for janela in (0.10, 0.25, 0.5, 1.0, 3.2):
            perto = np.abs((au - a + np.pi) % (2 * np.pi) - np.pi) < janela
            if perto.any():
                return ru[perto].max()
    r = np.array([raio(a) for a in ang])
    r = (np.roll(r, 1) + 2 * r + np.roll(r, -1)) / 4 + 0.0045
    d = np.stack([np.cos(ang), np.sin(ang)], 1)
    g = np.array([np.column_stack([c + d * (r - menos)[:, None], np.full(72, h)])
                  for h, menos in ((0.0, 0.003), (0.0015, 0.0), (0.0105, 0.0), (0.0125, 0.002), (0.0125, 0.02))])
    return nova("Sola_" + l, g.reshape(-1, 3), aneis(g) + [tuple(range(71, -1, -1)), tuple(range(4 * 72, 5 * 72))], liso=False)


CONTAS, RAIO_DA_CONTA = 78, 0.0080


def contas(gola_):
    """Um fio fechado de contas que cai com o peso e pousa na roupa e na gola; a da ponta é maior."""
    n, passo = CONTAS, 0.0168
    arv, a = arvore([O["Tunica"], gola_, O["Corpo"]], [0.003, 0.0, 0.0]), np.linspace(0, 2 * np.pi, n, endpoint=False)
    f = (1 - np.cos(a)) / 2
    fio = np.stack([(GOLA_RX + 0.045) * np.sin(a), GOLA_Y + GOLA_RY + 0.050 - 0.365 * f, Z(1.565) - 0.22 * f ** 1.4], 1)
    antes, raios, espelho = fio.copy(), np.full(n, RAIO_DA_CONTA), (-np.arange(n)) % n
    raios[n // 2] *= 1.7
    for _ in range(600):
        novo = fio + (fio - antes) * 0.92 + np.array([0, 0, -9.8]) * (1 / 120) ** 2
        antes, fio = fio.copy(), novo
        for _ in range(20):
            for par in (0, 1):          # os pares e depois os ímpares, para o puxão correr pelo fio
                i = np.arange(par, n, 2)
                j = (i + 1) % n
                d = fio[j] - fio[i]
                c = d * (0.5 * (1 - passo / np.linalg.norm(d, axis=1)[:, None]))
                fio[i] += c
                fio[j] -= c
            for salto, minimo in ((2, 1.985), (4, 3.88), (7, 6.45)):        # o fio não quebra: vizinhos não chegam perto demais
                j = (np.arange(n) + salto) % n
                d = fio[j] - fio
                c = d * (0.2 * np.minimum(0, 1 - passo * minimo / np.linalg.norm(d, axis=1)[:, None]))
                fio = fio + c
                np.subtract.at(fio, j, c)
        fio[:, 0] -= 0.25 * (fio[:, 0] + fio[espelho, 0]) / 2               # os dois lados iguais: não escorrega para um ombro
        fio[:, 1:] += 0.25 * ((fio[:, 1:] + fio[espelho, 1:]) / 2 - fio[:, 1:])
        for i in range(n):
            c, normal, _, _ = arv.find_nearest(Vector(fio[i]))
            alto = raios[i] + 0.0008
            if (Vector(fio[i]) - c).dot(normal) < alto:                     # encostou: sai para fora e o atrito segura o escorregão
                normal = np.array(normal)
                q = np.array(c) + normal * alto
                anda = q - antes[i]
                q = q - (anda - normal * (anda @ normal)) * 0.75
                antes[i] = q - (q - antes[i]) * 0.2
                fio[i] = q
    v, faces = [], []
    for k in range(n):
        a_, b = esfera(fio[k], raios[k], 2)
        faces += [[i + len(v) for i in f] for f in b]
        v += a_
    return [nova("Contas", v, faces)]


def mangas():
    """Manga larga que entra pela cava e se prende na bandagem do antebraço, como a boca da calça: sobra pano no cotovelo."""
    corpo, feitos = O["Corpo"], []
    for s, l in DELE:
        cotovelo, punho, tiras = J["lowerarm_" + l], J["hand_" + l], pontos(O["Bandagem_" + l])
        comprido, eixo = np.linalg.norm(punho - cotovelo), unidade(punho - cotovelo)
        longe = (V - cotovelo) @ eixo
        quem = (BRACO > 0.12) & (V[:, 0] * s > X(0.112)) & (longe < comprido * 0.62)
        m = casca("Manga_" + l, corpo, quem, np.interp(longe, [-0.28, -0.14, 0.0, comprido * 0.5], [0.010, 0.024, 0.036, 0.034]), lado=0.012, vezes=8)
        cortar(m, (X(0.130) * s, 0, 0), (-s, 0, 0))         # a boca de cima fica por dentro da cava
        fim = cotovelo + eixo * comprido * 0.52
        cortar(m, fim, eixo)
        obstaculo(O["Bandagem_" + l], 0.002)
        p = pontos(m)
        de_cima, boca, alvo = np.clip((X(0.146) - p[:, 0] * s) / 0.010, 0, 1), (fim - p) @ eixo < 0.028, p.copy()
        lado = unidade(np.cross(eixo, CIMA))
        outro, u = np.cross(eixo, lado), p[boca] - fim
        ao_longo, ang = u @ eixo, np.arctan2(u @ np.cross(eixo, lado), u @ lado) % (2 * np.pi)
        raio = contorno(tiras, fim, eixo, lado, -0.03, 0.02, 72)
        raio = np.interp(ang, np.linspace(0, 2 * np.pi, 73), np.append(raio, raio[0])) + 0.004
        alvo[boca] = fim + eixo * (ao_longo - 0.040)[:, None] + raio[:, None] * (np.cos(ang)[:, None] * lado + np.sin(ang)[:, None] * outro)
        cair(m, np.maximum(de_cima, boca), quadros=55, alvo=alvo, dobra=4.0, tensao=15)
        liga = tubo_de_pano("Liga_b" + l, pontos(m), fim - eixo * 0.064, fim - eixo * 0.038, 0.0, 0.026, 0.0015, voltas=48, passo=0.0032, faixa=0.012,
                            perfil=enrolado(0.0105, 0.0022, s, 0.0004, 7), frente=(0, -0.5, 0.8))
        feitos += [m, liga]
    return feitos


def rosto():
    """Pano enrolado na cabeça toda, com uma fresta na altura dos olhos: quem olha para dentro do capuz não acha ninguém."""
    quem = (parte(P0, "head", "neck") > 0.5) & (V0[:, 2] > Z(1.47))
    a, b = np.array([0, J["neck_01"][1] - 0.012, Z(1.490)]), np.array([0, J["head"][1] - 0.022, Z(1.772)])
    comprido = np.linalg.norm(b - a)
    dos_olhos, voltas = (Z(1.697) - a[2]) / (b - a)[2] * comprido, enrolado(0.034, 0.0036, 1, 0.0010, 31)

    def perfil(ang, h):
        fresta = np.exp(-((h - dos_olhos - 0.004 * np.sin(ang * 2)) / 0.0085) ** 4) * np.clip((np.cos(ang) - 0.25) / 0.35, 0, 1)
        return voltas(ang, h) * (1 - fresta) - 0.011 * fresta
    return [tubo_de_pano("Rosto", V0[quem], a, b, 0.0, comprido, 0.0055, voltas=72, passo=0.0050, perfil=perfil, faixa=0.010)]


def capuz(por_baixo):
    """O capuz fundo e o mantelete, uma peça só: um pano maior que o molde, que cai da cabeça aos ombros e dobra no pescoço. A
    barra é torta e rasgada, e a boca tem uma beira dobrada."""
    corpo, z = O["Corpo"], V[:, 2]
    meio = np.array([0, J["head"][1] - 0.010, Z(1.690)])
    u = unidade(V - meio)
    da_cabeca = np.clip((z - Z(1.555)) / (Z(1.615) - Z(1.555)), 0, 1)
    no_alto = 0.026 + 0.060 * np.clip(-u[:, 1], 0, 1) ** 1.5 + 0.022 * np.clip(u[:, 1], 0, 1)
    solto = MOLDE.get("solto", 1.0)
    embaixo = np.interp(z, alturas(1.20, 1.38, 1.47, 1.53, 1.58), [0.036, 0.034, 0.036, 0.036 + 0.026 * solto, 0.036 + 0.036 * solto])
    quem = (z > Z(1.20)) & (parte(P, "lowerarm", "hand", "index", "middle", "ring", "pinky", "thumb", "wrist") < 0.1)
    c = casca("Capuz", corpo, quem, no_alto * da_cabeca + embaixo * (1 - da_cabeca), lado=0.013, vezes=10)
    alisar(c, 22, volume=False)
    # a boca: um ovo de pé na frente do rosto, mais estreito no queixo
    def boca(q):
        h = (q[:, 2] - Z(1.665)) / (Z(1.770) - Z(1.665))
        largo = X(0.082) * np.where(h < 0, 1 - 0.35 * np.clip(-h, 0, 1) ** 2, 1)
        r = np.hypot(q[:, 0] / largo, h)
        return np.where(q[:, 1] < meio[1], (r - 1) * 0.08, 1.0)
    cortar_onde(c, boca)
    sobe = farrapos(43, 28, (0.012, 0.055 * MOLDE["rasga"]), 4, 0.10) if MOLDE["rasga"] else np.zeros_like

    def barra(q):
        ang = np.arctan2(q[:, 1] - 0.02, q[:, 0])
        # mais comprido atrás e, no pano rasgado, do lado direito dele; nos braços, a barra fica no meio do deltoide
        torto = 0.022 * np.cos(ang + 0.5) * min(1, MOLDE["rasga"])
        return q[:, 2] - (Z(MOLDE["manto"]) - MOLDE["atras"] * np.sin(ang) - torto + 0.050 * np.cos(ang) ** 2) - sobe(ang)
    cortar_onde(c, barra)
    for o in por_baixo:
        obstaculo(o, 0.003)
    p = pontos(c)
    # presos: a beira de cima da boca e o alto da cabeça, para o capuz não escorregar
    da_boca, preso = np.zeros(len(p), bool), np.zeros(len(p))
    lacos = sorted((b for b in beiras(c) if len(b) > 20), key=lambda b: p[b][:, 2].mean())
    laco = lacos[-1]
    da_boca[laco] = True
    preso[da_boca] = np.interp(p[da_boca][:, 2], alturas(1.60, 1.72), [0.0, 1.0])
    preso = np.maximum(preso, np.clip((p[:, 2] - Z(1.80)) / 0.02, 0, 1) * 0.6)
    cair(c, preso, quadros=70, dobra=7.0, tensao=15, massa=0.35, folga=0.005, sobra=0.05 * solto)
    # no pano inteiro, a barra também tem debrum
    da_beira = [debrum("Debrum_%d" % k, pontos(c)[b], pontos(c), normais(c)) for k, b in enumerate([laco] if MOLDE["rasga"] else [laco, lacos[0]])]
    return [espessura(c, 0.004)] + da_beira


def manto(por_baixo):
    """O pano atravessado: sai de dentro da faixa, do lado direito dele, cobre o ombro esquerdo e volta por trás. É um anel de
    pano esticado em volta do tronco, inclinado, com pregas ao comprido; a faixa prende as duas pontas e o debrum fecha as beiras."""
    # a linha do meio do pano, vista de frente: da cintura, à direita dele, ao ombro esquerdo
    a, b, meia_largura = np.array([X(-0.150), Z(1.075)]), np.array([X(0.125), Z(1.500)]), 0.104
    segue = unidade(b - a)
    para_o_pescoco = np.array([-segue[1], 0, segue[0]])
    p = np.concatenate([pontos(o) for o in por_baixo] + [V[parte(P, "head", "neck_02") < 0.1]])
    p = p[(p[:, 2] > Z(0.98)) & (np.abs(p[:, 0]) < X(0.262))]
    meio = np.array([(a[0] + b[0]) / 2, meio_da_caixa(p)[1], (a[1] + b[1]) / 2])
    comeco, comprido = meio - para_o_pescoco * (meia_largura + 0.02), 2 * (meia_largura + 0.02)
    fina, larga = rugas(41, 9, (1, 5), (250, 700)), rugas(42, 6, (1, 3), (20, 60))

    def pregas(ang, h):
        """Quatro ou cinco dobras ao comprido, que se aproximam e se afastam; perto da faixa, que as aperta, somem."""
        t_ = h / 0.040 + 0.45 * np.sin(ang + 0.6) + 0.22 * np.sin(2 * ang + 2.0) + 0.25 * larga(ang, h)
        dobra = np.abs(np.sin(np.pi * t_)) ** 0.75
        z = comeco[2] + h * para_o_pescoco[2] + 0.30 * np.cos(ang) * segue[1]
        return (0.0075 * dobra + 0.0016 * fina(ang, h)) * np.clip((z - Z(1.120)) / 0.07, 0.12, 1)
    m = tubo_de_pano("Manto", p, comeco, comeco + para_o_pescoco * comprido, 0.0, comprido, 0.0045, voltas=250, passo=0.005, perfil=pregas,
                     faixa=0.014, frente=(segue[0], 0, segue[1]))

    def largura(q):
        de_lado = (q - meio) @ para_o_pescoco
        do_pescoco = np.where(q[:, 2] > Z(1.44), (np.hypot(q[:, 0] / GOLA_RX, (q[:, 1] - GOLA_Y) / GOLA_RY) - 1.18) * 0.08, 1.0)
        aperta = 0.020 * np.clip((Z(1.24) - q[:, 2]) / 0.12, 0, 1)          # a faixa junta o pano
        return np.minimum(meia_largura - aperta - np.abs(de_lado), do_pescoco)
    cortar_onde(m, largura)
    cortar(m, (0, 0, Z(1.085)), (0, 0, -1))
    # perto da faixa o pano encosta na túnica, para entrar por baixo dela
    p, na_tunica = pontos(m), arvore([O["Tunica"]], [0.0025])
    perto = np.clip((Z(1.185) - p[:, 2]) / 0.055, 0, 1)
    perto = perto ** 2 * (3 - 2 * perto)
    for i in np.where(perto > 0)[0]:
        p[i] += (np.array(na_tunica.find_nearest(Vector(p[i]))[0]) - p[i]) * perto[i]
    por_pontos(m, p)
    alisar(m, 2)
    p, n_m = pontos(m), normais(m)
    da_beira = [debrum("Debrum_%d" % k, p[laco], p, n_m) for k, laco in enumerate(b_ for b_ in beiras(m) if len(b_) > 20)]
    return [espessura(m, 0.004)] + da_beira


# ── 4b. Ferro: as lâminas, as lamelas e os olhos ─────────────────────────────────────────────────────────
CANTOS_DA_PLACA = 8


def placas(nome, onde, para_fora_, para_cima, largo, alto, grosso=0.0030, deita=8):
    """Uma lamela de cantos cortados em cada ponto, de frente para fora; a beira de baixo abre um pouco sobre a fileira
    seguinte. São tantos pontos por placa: metade na frente e metade atrás."""
    c = min(largo, alto) * 0.24
    x = np.array([-largo / 2 + c, largo / 2 - c, largo / 2, largo / 2, largo / 2 - c, -largo / 2 + c, -largo / 2, -largo / 2])
    y = np.array([-alto / 2, -alto / 2, -alto / 2 + c, alto / 2 - c, alto / 2, alto / 2, alto / 2 - c, -alto / 2 + c])
    v, f, n = [], [], CANTOS_DA_PLACA
    for p, fora, cima in zip(onde, unidade(np.asarray(para_fora_)), np.broadcast_to(para_cima, np.shape(onde))):
        cima = unidade(cima - fora * (cima @ fora))
        lado = np.cross(cima, fora)
        a = math.radians(deita)
        cima, fora = cima * math.cos(a) - fora * math.sin(a), fora * math.cos(a) + cima * math.sin(a)
        k, frente = len(v), p + x[:, None] * lado + y[:, None] * cima
        v += list(frente + fora * grosso) + list(frente - fora * grosso)
        f += [tuple(range(k, k + n))] + [(k + n + i, k + n + (i + 1) % n, k + (i + 1) % n, k + i) for i in range(n)]
    o = nova(nome, v, f, liso=False)
    if np.mean([o.data.polygons[i * (n + 1)].normal @ Vector(para_fora_[i]) for i in range(len(onde))]) < 0:
        o.data.flip_normals()
    return o


def fileira(arv, meio, h, folga, passo, de=0.0, ate=2 * np.pi, desloca=0.0, raio=0.6):
    """Os pontos de uma volta na altura h, a cada `passo` metros, afastados da superfície: vem de fora para dentro até bater."""
    ang, pts, nor = np.linspace(de, ate, 240), [], []
    for a in ang:
        d = np.array([np.cos(a), np.sin(a), 0])
        c, n, _, _ = arv.ray_cast(Vector((*(meio[:2] + d[:2] * raio), h)), Vector(-d))
        if c is not None:
            pts.append(np.array(c) + d * folga)
            nor.append(np.array(n))
    pts, nor = suave(np.array(pts), 12), unidade(suave(np.array(nor), 30))
    s = np.concatenate([[0], np.cumsum(np.linalg.norm(np.diff(pts, axis=0), axis=1))])
    quantos = max(2, int(round(s[-1] / passo)))
    onde = (np.arange(quantos) + 0.5 + desloca) / quantos % 1.0 * s[-1]
    return [np.stack([np.interp(onde, s, a[:, j]) for j in range(3)], 1) for a in (pts, nor)]


def couraca():
    """Lamelas de ferro em fileiras do peito à faixa, cada fileira por cima da de baixo, e um saiote curto delas por cima da
    túnica, aberto na frente e atrás."""
    corpo, t = O["Corpo"], O["Tunica"]
    z = V[:, 2]
    tronco = (z > Z(0.98)) & (z < Z(1.50)) & (BRACO < 0.35) & (parte(P, "head", "neck") < 0.3)
    base = casca("Base", corpo, tronco, np.full(len(V), 0.030), lado=0.016, vezes=30)
    alisar(base, 30, volume=False)
    arv, meio = arvore([base, t], [0.0, 0.0]), meio_da_caixa(V[tronco])
    feitas, largo, alto = [], 0.030, 0.050
    niveis = np.arange(Z(1.150), Z(1.395), 0.036)
    pts, nor = [], []
    for k, h in enumerate(niveis):
        p, n = fileira(arv, meio, h, 0.006, largo * 0.90, desloca=0.5 * (k % 2))
        fica = np.abs(p[:, 0]) < X(0.150) + 0.012 if h > Z(1.33) else np.ones(len(p), bool)        # nas cavas, o braço fica livre
        pts.append(p[fica])
        nor.append(n[fica])
    feitas.append(placas("Placa_peito", np.concatenate(pts), np.concatenate(nor), CIMA, largo, alto))
    arv, pts, nor = arvore([t], [0.0]), [], []
    for k, h in enumerate(np.arange(Z(0.800), Z(1.000), 0.040)):
        for lado in (0.0, np.pi):       # um pano de lamelas em cada coxa
            p, n = fileira(arv, np.array([0, -0.005, 0]), h, 0.010, largo * 1.05, lado - 1.02, lado + 1.02, desloca=0)
            pts.append(p)
            nor.append(n)
    feitas.append(placas("Placa_saiote", np.concatenate(pts), np.concatenate(nor), CIMA, largo * 1.12, alto * 1.08, deita=6))
    return feitas, base


def ombreiras(por_baixo):
    """Um leque de lamelas em cada ombro, do alto do ombro ao meio do braço, abrindo para fora."""
    feitas, pts_ = [], np.concatenate([pontos(o) for o in por_baixo])
    for s, l in DELE:
        ombro, cotovelo = J["upperarm_" + l], J["lowerarm_" + l]
        eixo = unidade(cotovelo - ombro)
        lado = unidade(np.array([s, 0, 0.25]) - eixo * (np.array([s, 0, 0.25]) @ eixo))
        outro, perto = np.cross(eixo, lado), pts_[np.linalg.norm(pts_ - ombro, axis=1) < 0.26]
        ang, pts, nor, cima = np.linspace(0, 2 * np.pi, 72, endpoint=False), [], [], []
        for k, h in enumerate(np.linspace(-0.030, 0.150, 6)):
            r = np.minimum(contorno(perto[perto[:, 0] * s > X(0.10)], ombro, eixo, lado, max(h, 0.0), 0.025, 72), 0.125) + 0.014 + 0.10 * max(h, 0) ** 1.2
            r = (np.roll(r, 1) + 2 * r + np.roll(r, -1)) / 4
            abre = 1.05 + 0.12 * k / 5
            raio = float(np.interp(0, ang, r))
            quantos = int(round(2 * abre * raio / 0.032))
            for a in (np.arange(quantos) - (quantos - 1) / 2) * 0.032 / raio:
                d = np.cos(a) * lado + np.sin(a) * outro
                fecha = 0.80 if h < 0 else 1.0                          # em cima o leque deita sobre o ombro
                pts.append(ombro + eixo * h + d * np.interp(a % (2 * np.pi), np.append(ang, 2 * np.pi), np.append(r, r[0])) * fecha)
                nor.append(unidade(d - eixo * (0.75 if h < 0 else 0.10)))
                cima.append(-eixo)
        feitas.append(placas("Placa_ombro" + l, np.array(pts), np.array(nor), np.array(cima), 0.036, 0.054, deita=9))
    return feitas


def laminas():
    """Três lâminas curvas em cada punho, presas numa chapa nas costas da mão."""
    feitas = []
    for s, l in DELE:
        mao, no_do_dedo = J["hand_" + l], J["middle_01_" + l]
        frente = unidade(no_do_dedo - mao)
        de_lado = unidade((J["index_01_" + l] - J["pinky_01_" + l]) - frente * ((J["index_01_" + l] - J["pinky_01_" + l]) @ frente))
        costas = np.cross(frente, de_lado)
        costas = costas if costas @ np.array([s, 0, 0.8]) > 0 else -costas
        meio = mao + frente * 0.050 + costas * 0.022
        v, f = [], []
        for k in (-1, 0, 1):
            us, corte = np.linspace(0, 1, 17), []
            for u in us:                # sai reta da chapa e curva para a palma; larga na base, some na ponta. As três abrem em leque
                a = 0.95 * u ** 1.5
                centro = meio + de_lado * k * (0.022 + 0.030 * u) + frente * 0.300 * np.sin(a) / 0.95 + costas * (0.008 - 0.230 * (1 - np.cos(a)))
                reto = unidade(frente * np.cos(a) - costas * np.sin(a))
                alto = np.cross(de_lado, reto) * (1 if np.cross(de_lado, reto) @ costas > 0 else -1)
                largura, grosso = 0.0150 * (1 - u) ** 0.55 + 0.0004, 0.0052 * (1 - u) ** 0.4 + 0.0002
                corte.append([centro + alto * largura * 0.55, centro + de_lado * grosso, centro - alto * largura, centro - de_lado * grosso])
            n, g = len(v), np.array(corte)
            v += list(g.reshape(-1, 3))
            f += [tuple(i + n for i in q) for q in aneis(g)]
        lam = para_fora(nova("Lamina_" + l, v, f, liso=False))
        x, y = np.meshgrid(np.linspace(-0.033, 0.033, 7), np.linspace(-0.030, 0.034, 6))
        z_ = 0.0055 - 2.2 * x ** 2      # a chapa acompanha as costas da mão
        p = meio + x.reshape(-1, 1) * de_lado + y.reshape(-1, 1) * frente + z_.reshape(-1, 1) * costas
        chapa = espessura(para_fora(nova("Lamina_chapa" + l, p, aneis(p.reshape(6, 7, 3), fechado=False), liso=False)), 0.0045)
        feitas += [lam, chapa]
    return feitas


def olhos():
    """Duas frestas de luz no fundo da fresta do rosto, inclinadas para o nariz."""
    arv, v, f = arvore([O["Rosto"]], [0.0]), [], []
    for s in (1, -1):
        c = arv.ray_cast(Vector((0.031 * s, -1, Z(1.697))), Vector((0, 1, 0)))[0]
        a, b = esfera(np.zeros(3), 1.0, 2)
        q = np.array(a) * [0.0145, 0.0050, 0.0036]
        t = math.radians(-14 * s)
        q = np.stack([q[:, 0] * math.cos(t) - q[:, 2] * math.sin(t), q[:, 1], q[:, 0] * math.sin(t) + q[:, 2] * math.cos(t)], 1)
        f += [[i + len(v) for i in x] for x in b]
        v += list(q + np.array(c))
    return [nova("Brilho", v, f)]


def mascara():
    """A máscara de fera da Grão-Presa, de ferro batido: o focinho com a boca rasgada, a testa franzida e quatro presas de osso.
    Entre as duas chapas fica a fresta dos olhos. Tudo sai do pano do rosto, visto de frente."""
    arv, feitas = arvore([O["Rosto"]], [0.0]), []

    def rosto_em(x, z):
        c = arv.ray_cast(Vector((x, -1, z)), Vector((0, 1, 0)))[0]
        return c.y if c is not None else J["head"][1] - 0.02

    def chapa(nome, meia, baixo, alto, fora, nx=41, nz=25):
        g = np.zeros((nz, nx, 3))
        for i, h in enumerate(np.linspace(0, 1, nz)):
            for j, u in enumerate(np.linspace(-1, 1, nx)):
                x, z = u * meia(h), baixo(u) + (alto(u) - baixo(u)) * h
                g[i, j] = x, rosto_em(x, z), z
        for _ in range(4):                      # as voltas do pano não passam para o ferro
            g[1:-1, :, 1] = (g[:-2, :, 1] + 2 * g[1:-1, :, 1] + g[2:, :, 1]) / 4
        h, u = np.meshgrid(np.linspace(0, 1, nz), np.linspace(-1, 1, nx), indexing="ij")
        g[..., 1] -= 0.009 + fora(u, h)
        o = para_fora(nova(nome, g.reshape(-1, 3), aneis(g, fechado=False)))
        return espessura(o, 0.0045)

    def focinho(u, h):
        monte = 0.046 * np.exp(-np.abs(u / 0.52) ** 3) * np.sin(np.pi * np.clip(0.16 + 0.80 * h, 0, 1)) ** 0.8
        boca_ = h - (0.40 + 0.16 * u ** 2)      # a boca ri para cima nos cantos
        rasgo = 0.016 * np.exp(-(boca_ / 0.055) ** 2) * (np.abs(u) < 0.86)
        rugas_ = 0.0028 * np.sin(h * 34 - 5 * np.abs(u)) * np.clip((h - 0.62) / 0.15, 0, 1) * np.exp(-(u / 0.55) ** 2)
        return monte - rasgo + rugas_
    feitas.append(chapa("Mascara_focinho", lambda h: 0.050 + 0.022 * h ** 0.7, lambda u: Z(1.578) + 0.016 * u ** 2, lambda u: Z(1.676) + 0.006 * u ** 2, focinho))
    feitas.append(chapa("Mascara_testa", lambda h: 0.071 - 0.012 * h, lambda u: Z(1.704) + 0.017 * np.abs(u), lambda u: Z(1.764) - 0.012 * u ** 2,
                        lambda u, h: 0.013 * (1 - h) ** 1.5 * (0.6 + 0.4 * np.abs(u)) + 0.007 * np.exp(-(u / 0.16) ** 2), nz=15))
    # as presas: as de baixo sobem por fora do focinho, as de cima descem no meio
    v, f = [], []
    for s in (1, -1):
        for x, z, sobe, longo, raio in ((0.036, 1.606, 1, 0.062, 0.0080), (0.017, 1.632, -1, 0.030, 0.0050)):
            u, h = x / 0.062, (z - 1.578) / 0.098
            base, cortes = np.array([s * x, rosto_em(s * x, Z(z)) - 0.009 - float(focinho(u, h)) + 0.004, Z(z)]), []
            for t in np.linspace(0, 1, 13):
                a = 1.15 * t                    # nasce para a frente e se curva para a ponta
                centro = base + longo * (np.array([0, -1, 0]) * (1 - np.cos(a) + 0.42 * t) * 0.55 + np.array([s * 0.22 * t, 0, sobe * np.sin(a)]))
                r = raio * (1 - t) ** 0.7 + 0.0003
                eixo = unidade(np.array([s * 0.2, -0.55 * (np.sin(a) + 0.42), sobe * np.cos(a)]))
                de_lado = unidade(np.cross(eixo, [0, 1, 0]))
                outro = np.cross(eixo, de_lado)
                cortes.append([centro + r * (np.cos(b) * de_lado + np.sin(b) * outro) for b in np.linspace(0, 2 * np.pi, 10, endpoint=False)])
            n, g = len(v), np.array(cortes)
            v += list(g.reshape(-1, 3))
            f += [tuple(i + n for i in q) for q in aneis(g)]
    return feitas + [para_fora(nova("Presa", v, f))]


def leque(por_baixo):
    """Onze ossos compridos presos às costas do Feiticeiro, abertos em leque atrás da cabeça, e a trave que os segura."""
    arv = arvore(por_baixo, [0.0] * len(por_baixo))
    raiz = np.array(arv.ray_cast(Vector((0, 1, Z(1.430))), Vector((0, -1, 0)))[0]) + [0, 0.012, 0]
    v, f, sorte = [], [], np.random.default_rng(23)

    def vara_de_osso(linha, raios, voltas=9):
        cortes = []
        for a, p in enumerate(linha):
            eixo = unidade(linha[min(a + 1, len(linha) - 1)] - linha[max(a - 1, 0)])
            de_lado = unidade(np.cross(eixo, [0, 1, 0.05]))
            outro = np.cross(eixo, de_lado)
            cortes.append([p + raios[a] * (np.cos(b) * de_lado + np.sin(b) * outro) for b in np.linspace(0, 2 * np.pi, voltas, endpoint=False)])
        n, g = len(v), np.array(cortes)
        v.extend(g.reshape(-1, 3))
        f.extend(tuple(i + n for i in q) for q in aneis(g))
    t = np.linspace(0, 1, 18)
    for k in range(-5, 6):
        a, longo = math.radians(k * 15.5), (0.56 - 0.020 * abs(k)) * sorte.uniform(0.90, 1.06)
        d, torto = np.array([math.sin(a), 0, math.cos(a)]), sorte.uniform(-0.02, 0.02)
        linha = raiz + [0.016 * k, 0, 0] + d * (t * longo)[:, None] + np.outer(np.sin(np.pi * t) * 0.045 + t ** 2 * 0.030, [0, 1, 0]) + np.outer(np.sin(np.pi * t) * torto, [math.cos(a), 0, -math.sin(a)])
        no_ = 0.0045 * np.exp(-((t - 0.05) / 0.05) ** 2) + 0.0030 * np.exp(-((t - 0.55) / 0.04) ** 2)       # as juntas do osso
        vara_de_osso(linha, 0.0125 * (1 - t) ** 0.55 + 0.0010 + no_)
    u = np.linspace(-1, 1, 15)
    vara_de_osso(raiz + np.stack([u * 0.125, 0.010 - 0.012 * u ** 2, 0.022 * (1 - u ** 2)], 1), 0.0125 * (1 - 0.45 * u ** 4))
    return [para_fora(nova("Leque", v, f))]


def girar_perfil(nome, eixo, perfil, voltas=48, oval=1.0):
    """O perfil (raio, altura) girado em volta da vertical que passa em `eixo`, fechado no alto."""
    ang = np.linspace(0, 2 * np.pi, voltas, endpoint=False)
    p = np.array([[eixo + np.array([r * np.cos(a), r * oval * np.sin(a), h]) for a in ang] for r, h in perfil])
    return para_fora(nova(nome, p.reshape(-1, 3), aneis(p)))


def elmo(capuz_):
    """Um chapéu de ferro de aba larga e caída, por cima do capuz, com nervuras, um botão no alto e um penacho curto de crina."""
    p = np.concatenate([pontos(o) for o in capuz_])
    testa = Z(1.742)
    faixa = p[np.abs(p[:, 2] - testa) < 0.012]
    eixo, topo = np.append((faixa[:, :2].min(0) + faixa[:, :2].max(0)) / 2, testa), p[:, 2].max() - testa
    raio = np.abs(faixa[:, 0] - eixo[0]).max() + 0.006
    oval = (np.abs(faixa[:, 1] - eixo[1]).max() + 0.006) / raio
    fora = [(raio + 0.105, -0.036), (raio + 0.108, -0.032), (raio + 0.070, -0.012), (raio + 0.030, 0.003), (raio + 0.008, 0.013)]
    copa = [(raio * c, 0.013 + (topo + 0.012) * s) for c, s in ((0.99, 0.12), (0.94, 0.34), (0.83, 0.58), (0.64, 0.80), (0.40, 0.95), (0.16, 1.03), (0.05, 1.06))]
    alto = 0.013 + (topo + 0.012) * 1.06
    ponta = [(0.012, alto + 0.004), (0.016, alto + 0.014), (0.008, alto + 0.026), (0.004, alto + 0.034)]
    dentro = [(raio * 0.90, -0.002), (raio + 0.030, -0.004), (raio + 0.100, -0.038)]        # a aba tem fundo: de baixo não se vê através
    feitos = [girar_perfil("Elmo", eixo, dentro + fora + copa + ponta, oval=oval)]
    for k in range(8):                  # as nervuras, da aba ao botão
        a = 2 * np.pi * (k + 0.5) / 8
        meios = [eixo + np.array([(r + 0.001) * np.cos(a), (r + 0.001) * oval * np.sin(a), h]) for r, h in fora[3:] + copa]
        feitos.append(vara("Elmo_nervura%d" % k, meios, np.array([-np.sin(a), np.cos(a), 0.0]), 0.0070, 0.0060, 6))
    base, sorte = eixo + np.array([0, 0, alto + 0.028]), np.random.default_rng(5)
    for k in range(26):                 # a crina sai do botão e cai para trás
        a, solto = sorte.uniform(-1.1, 1.1), sorte.uniform(0.75, 1.15)
        lado = np.array([math.sin(a), math.cos(a) * 0.9, 0.0])
        u = np.linspace(0, 1, 7)[:, None]
        meios = base + np.array([0, 0, 1.0]) * (0.075 * u - 0.135 * u ** 2) * solto + lado * (0.022 * u + 0.080 * u ** 1.6) * solto
        feitos.append(vara("Penacho_%d" % k, meios, np.array([math.cos(a), -math.sin(a), 0.0]), np.interp(u[:, 0], [0, 0.5, 1], [0.006, 0.013, 0.002]), 0.0028, 5))
    return feitos


def elo(nome, meio, comprido, lado, longo=0.026, largo=0.017, fio=0.0036, voltas=16, corte=6):
    """Um elo oval de corrente: `comprido` é para onde ele estica e `lado`, para onde abre."""
    fora = np.cross(comprido, lado)
    v, f = [], []
    for i in range(voltas):
        a = 2 * np.pi * i / voltas
        centro = comprido * longo * math.cos(a) + lado * largo * math.sin(a)
        raio = unidade(centro)
        v += [meio + centro + (raio * math.cos(b) + fora * math.sin(b)) * fio for b in np.linspace(0, 2 * np.pi, corte, endpoint=False)]
        f += [(i * corte + j, i * corte + (j + 1) % corte, (i + 1) % voltas * corte + (j + 1) % corte, (i + 1) % voltas * corte + j) for j in range(corte)]
    return para_fora(nova(nome, v, f))


def grilhoes(por_baixo):
    """Um aro de ferro em cada punho, com um resto de corrente pendurado: a da direita, mais comprida."""
    feitos = []
    pano = np.concatenate([pontos(o) for o in por_baixo])
    for s, l in DELE:
        punho, cotovelo = J["hand_" + l], J["lowerarm_" + l]
        eixo = unidade(cotovelo - punho)
        p = pano[pano[:, 0] * s > X(0.25)]
        feitos.append(tubo_de_pano("Grilhao_" + l, p, punho, cotovelo, 0.020, 0.062, 0.0075, voltas=36, passo=0.010, faixa=0.010, frente=(0, -0.5, 0.8)))
        aro = pontos(feitos[-1])
        meio = aro.mean(0)
        # pendura do lado de baixo do braço em repouso, para fora do corpo
        abaixo = unidade(np.array([0.25 * s, -0.05, -1.0]) - eixo * (np.array([0.25 * s, -0.05, -1.0]) @ eixo))
        comeco = meio + abaixo * (((aro - meio) @ abaixo).max() + 0.014)
        outro = np.cross(abaixo, eixo)
        for k in range(8 if l == "r" else 5):
            feitos.append(elo("Grilhao_elo%d_%s" % (k, l), comeco + abaixo * 0.043 * k, abaixo, eixo if k % 2 else outro))
    return feitos


# ── 4c. O Arqueiro: o arco, a flecha, a aljava e a braçadeira ──────────────────────────────────────────────
# O arco e a flecha são da malha dele: o arco anda com a mão esquerda; a corda, onde a flecha encaixa, com o osso weapon_l, que
# a animação puxa para trás (as pontas do arco vergam um tanto junto); e a flecha é do weapon_r: o entalhe fica no osso e a ponta,
# para o -X dele. Os dois ossos têm de estar à mesma distância da mão que no esqueleto do Manny: é por ela que a Unreal ajusta o
# lugar que vem da animação.
VERGA, MEIO_ARCO, FLECHA = 0.22, 0.68, 0.80     # quanto a ponta do arco segue a corda; metade do arco e a flecha, em metros
ENCAIXE, FOLGA = 0.05, 0.146                    # onde a flecha encaixa na corda, acima do meio do punho; do punho à corda solta
NO_MANNY = {"weapon_l": ("hand_l", (1.16338, -1.31706, 0.51952), (0.08981, -0.14388, -0.05929, 0.98373)),
            "weapon_r": ("hand_r", (-1.16338, 1.31705, -0.51952), (-0.08981, 0.14388, 0.05929, -0.98373))}


def giro(q):
    return Quaternion((q[3], *q[:3]))


def ossos_das_armas():
    """Os corpos da Epic não têm os ossos das armas: ficam onde o Manny os tem, contados da mão."""
    for n, (mao, p, r) in NO_MANNY.items():
        dela = CORPO.esqueleto[mao]
        lugar, gira = np.array(dela["p"]) + np.array(giro(dela["r"]) @ Vector(p)), giro(dela["r"]) @ giro(r)
        CORPO.esqueleto[n] = {"pai": mao, "p": lugar.tolist(), "r": [gira.x, gira.y, gira.z, gira.w]}
        J[n] = lugar * [0.01, -0.01, 0.01]


def na_mao(l):
    """Onde a mão fechada segura uma vara e, dali, para onde vão o polegar, os dedos e a palma: as medidas do bastão no
    Tools/montar-pc09.py, que servem às duas mãos."""
    conta, texto = {"math": math}, open(RAIZ + "/Tools/montar-pc09.py", encoding="utf-8").read()
    exec("DEDOS, NOS, PALMA = " + texto.split("DEDOS, NOS, PALMA = ")[1].split("\n\n\ndef dot")[0], conta)
    dela, sinal = CORPO.esqueleto["hand_" + l], 1 if l == "r" else -1

    def leva(v):
        return np.array(giro(dela["r"]) @ Vector([sinal * x for x in v])) * [1, -1, 1]
    return J["hand_" + l] + leva(conta["NO_PUNHO"]) / 100, leva(conta["NA_MAO"]), leva(conta["ATRAVES"]), leva(conta["PALMA"])


def vara(nome, meios, para_o_lado, larguras, grossuras, voltas=10, boca=0.0):
    """Uma vara de seção oval ao longo dos pontos, fechada nas pontas; com `boca`, a de cima é oca até essa fundura."""
    meios = np.asarray(meios, float)
    larguras, grossuras = (np.broadcast_to(a, len(meios)).astype(float) for a in (larguras, grossuras))
    segue = unidade(np.gradient(meios, axis=0))
    lado = unidade(para_o_lado - segue * (segue @ para_o_lado)[:, None])
    fora = np.cross(segue, lado)
    if boca:
        dentro = np.array([[0, 0.92], [boca, 0.90]])
        meios = np.concatenate([meios, meios[-1] - segue[-1] * dentro[:, :1]])
        larguras, grossuras = (np.concatenate([a, a[-1] * dentro[:, 1]]) for a in (larguras, grossuras))
        lado, fora = (np.concatenate([a, a[-1:], a[-1:]]) for a in (lado, fora))
    # as pontas: um anel quase fechado no mesmo lugar
    meios, lado, fora = (np.concatenate([a[:1], a, a[-1:]]) for a in (meios, lado, fora))
    larguras, grossuras = (np.concatenate([a[:1] * 0.02, a, a[-1:] * 0.02]) for a in (larguras, grossuras))
    ang = np.linspace(0, 2 * np.pi, voltas, endpoint=False)
    p = meios[:, None] + (np.cos(ang)[None, :, None] * (lado * larguras[:, None])[:, None] + np.sin(ang)[None, :, None] * (fora * grossuras[:, None])[:, None]) / 2
    return para_fora(nova(nome, p.reshape(-1, 3), aneis(p)))


def flecha(nome, onde, para, inteira=True):
    """A flecha de madeira com três penas: `onde` é o entalhe e `para`, a direção da ponta. Sem ser inteira, é só o que sai da
    aljava (a ponta fica lá dentro)."""
    feitas, comprida = [], FLECHA if inteira else 0.26
    um = unidade(np.cross(para, CIMA if abs(para[2]) < 0.9 else LADO))
    outro = np.cross(para, um)
    feitas.append(vara("Haste_" + nome, onde + para * np.linspace(0, comprida, 3)[:, None], um, 0.0085, 0.0085, 6))
    v, f = [], []
    for k in range(3):
        d = math.cos(k * 2 * math.pi / 3) * um + math.sin(k * 2 * math.pi / 3) * outro
        reto = np.cross(para, d)
        for s in (1, -1):               # as duas faces da pena
            n = len(v)
            v += [onde + para * a + d * b + reto * s * 0.0006 for a, b in ((0.020, 0.003), (0.012, 0.020), (0.030, 0.024), (0.085, 0.017), (0.120, 0.003))]
            f.append(tuple(range(n, n + 5)) if s > 0 else tuple(range(n + 4, n - 1, -1)))
    feitas.append(nova("Pena_" + nome, v, f, liso=False))
    if inteira:                         # a ponta: uma folha de quatro faces
        b = onde + para * (comprida - 0.004)
        v = [b, b + para * 0.022 + um * 0.013, b + para * 0.022 + outro * 0.004, b + para * 0.022 - um * 0.013, b + para * 0.022 - outro * 0.004, b + para * 0.066]
        feitas.append(para_fora(nova("Ponta_" + nome, v, [(0, i, i % 4 + 1) for i in range(1, 5)] + [(5, i % 4 + 1, i) for i in range(1, 5)], liso=False)))
    return feitas


def arco():
    """Um arco curto de pontas viradas, já com a corda, na mão esquerda; e a flecha na direita, no lugar do osso dela."""
    meio, sobe, frente, palma = na_mao("l")
    u = np.linspace(-MEIO_ARCO, MEIO_ARCO, 69)
    curva = suave(np.interp(np.abs(u), [0, 0.06, 0.16, 0.30, 0.44, 0.54, 0.60, 0.68], [0, 0.004, 0.012, -0.012, -0.066, -0.118, -0.132, -0.112])[:, None], 3)[:, 0]

    def lugar(u_, w_):
        return meio + np.multiply.outer(u_, sobe) + np.multiply.outer(w_, frente)
    corpo = lugar(u, curva)
    larga = np.interp(np.abs(u), [0, 0.06, 0.11, 0.30, 0.50, 0.60, 0.68], [0.028, 0.028, 0.042, 0.042, 0.031, 0.018, 0.013])
    grossa = np.interp(np.abs(u), [0, 0.06, 0.11, 0.30, 0.50, 0.60, 0.68], [0.032, 0.030, 0.019, 0.016, 0.015, 0.018, 0.011])
    feitos = [vara("Arco", corpo, palma, larga, grossa, 10)]
    for k, (a, b, folga) in enumerate(((-0.058, 0.058, 0.0045), (0.285, 0.315, 0.004), (-0.315, -0.285, 0.004), (0.555, 0.585, 0.004), (-0.585, -0.555, 0.004))):
        h = np.linspace(a, b, 9 if k == 0 else 3)       # o couro do punho e os amarrados dos braços do arco
        feitos.append(vara("Punho" if k == 0 else "Amarra_%d" % k, np.stack([np.interp(h, u, corpo[:, j]) for j in range(3)], 1), palma,
                           np.interp(h, u, larga) + folga, np.interp(h, u, grossa) + folga, 12))
    h = np.concatenate([np.linspace(-0.600, ENCAIXE, 8), np.linspace(ENCAIXE, 0.600, 8)[1:]])
    feitos.append(vara("Corda", lugar(h, 0.010 * np.abs(h) / 0.6 - FOLGA), palma, 0.0048, 0.0048, 6))
    return feitos + flecha("mao", J["weapon_r"], np.array(giro(CORPO.esqueleto["weapon_r"]["r"]) @ Vector((-1, 0, 0))) * [1, -1, 1])


def aljava(por_baixo):
    """A aljava de couro atravessada nas costas, com a boca atrás do ombro direito, e a tira que a prende, por cima do mantelete."""
    pano = np.concatenate([pontos(o) for o in por_baixo])
    a, b = np.array([X(0.060), 0.0, Z(1.090)]), np.array([X(-0.150), 0.0, Z(1.500)])       # o fundo e a boca, vistos de trás
    eixo = unidade(b - a)
    t = (pano - a) @ eixo
    perto = (t > -0.02) & (t < np.linalg.norm(b - a) + 0.02) & (np.linalg.norm(pano - a - np.multiply.outer(t, eixo) - (pano[:, 1] - a[1])[:, None] * [0, 1, 0], axis=1) < 0.05)
    # cada ponta encosta no pano que tem embaixo; o meio não pode entrar nele
    y = [pano[perto & (np.abs(t - h) < 0.10)][:, 1].max() + 0.044 for h in (0.05, np.linalg.norm(b - a) - 0.05)]
    a[1], b[1] = y
    folga = max(0.0, float((pano[perto][:, 1] + 0.040 - np.interp(t[perto], [0, np.linalg.norm(b - a)], y)).max()))
    a[1], b[1] = a[1] + folga, b[1] + folga
    eixo, h = unidade(b - a), np.linspace(0, 1, 15)
    feitos = [vara("Aljava", a + np.multiply.outer(h, b - a), LADO, np.interp(h, [0, 0.06, 1], [0.074, 0.086, 0.112]), np.interp(h, [0, 0.06, 1], [0.060, 0.068, 0.084]), 28, boca=0.10)]
    for k, h_ in enumerate((0.03, 0.30, 0.965)):        # os reforços
        c = a + (b - a) * h_
        feitos.append(vara("Aro_%d" % k, [c - eixo * 0.011, c + eixo * 0.011], LADO, np.interp(h_, [0, 0.06, 1], [0.076, 0.086, 0.112]) + 0.007, np.interp(h_, [0, 0.06, 1], [0.062, 0.068, 0.084]) + 0.007, 28))
    sorte = np.random.default_rng(12)
    for k, (x, y_) in enumerate(((-0.030, 0.004), (-0.010, -0.018), (0.012, 0.016), (0.034, -0.004), (0.004, 0.002), (-0.018, 0.022))):
        torta = unidade(eixo + LADO * (x * 1.6 + sorte.uniform(-0.04, 0.04)) + np.array([0, 1, 0]) * (y_ * 2 + sorte.uniform(-0.03, 0.05)))
        feitos += flecha("aljava%d" % k, b + LADO * x + np.array([0, 1, 0]) * y_ + torta * sorte.uniform(0.150, 0.200), -torta, inteira=False)
    # a tira: do ombro direito dele à cintura do outro lado, um anel em volta do tronco
    alto, baixo = np.array([X(-0.118), Z(1.500)]), np.array([X(0.150), Z(1.085)])
    segue = unidade(alto - baixo)
    para_cima, largura = np.array([-segue[1], 0, segue[0]]) * (1 if segue[0] > 0 else -1), 0.044
    p = np.concatenate([pano, V[parte(P, "head", "neck") < 0.1]])
    p = p[(np.abs(p[:, 0]) < X(0.205)) & (p[:, 2] > Z(0.99))]
    centro = np.array([(alto[0] + baixo[0]) / 2, meio_da_caixa(p)[1], (alto[1] + baixo[1]) / 2])
    comeco = centro - para_cima * largura / 2
    feitos.append(tubo_de_pano("Tira", p, comeco, comeco + para_cima, 0.0, largura, 0.0050, voltas=150, passo=0.011, faixa=0.016, frente=(segue[0], 0, segue[1])))
    return feitos


def bracadeira(por_baixo):
    """O couro que protege o antebraço esquerdo da corda, com três amarras."""
    punho, cotovelo = J["hand_l"], J["lowerarm_l"]
    p, comprido = np.concatenate([pontos(o) for o in por_baixo]), np.linalg.norm(cotovelo - punho)
    p = p[p[:, 0] > X(0.25)]
    feitos = [tubo_de_pano("Bracadeira", p, punho, cotovelo, 0.030, comprido * 0.80, 0.0050, voltas=40, passo=0.012, faixa=0.012, frente=(0, -0.5, 0.8),
                           perfil=lambda a, h: 0.0022 * np.exp(-((h - 0.034) / 0.006) ** 2) + 0.0022 * np.exp(-((h - comprido * 0.785) / 0.006) ** 2))]
    p = pontos(feitos[0])
    for k, h in enumerate((0.26, 0.45, 0.64)):
        feitos.append(tubo_de_pano("Laco_%d" % k, p, punho, cotovelo, comprido * h, comprido * h + 0.008, 0.0026, voltas=40, passo=0.004, faixa=0.014, frente=(0, -0.5, 0.8)))
    return feitos


def acessorios():
    feitos, base = faixa_e_no(), []
    da_gola = [] if "couraca" in A_MAIS else gola()
    feitos += da_gola + bandagens() + calcados()
    if DO_CLA:
        feitos += mangas() + rosto()
        if "couraca" in A_MAIS:
            de_ferro, base_ = couraca()
            base, feitos = [base_], feitos + de_ferro
        feitos += capuz([o for o in feitos if tipo(o) in ("Manga", "Rosto", "Gola", "Faixa")] + base)
        if "ombreiras" in A_MAIS:
            feitos += ombreiras([o for o in feitos if tipo(o) in ("Manga", "Capuz")])
        if "laminas" in A_MAIS:
            feitos += laminas()
        if "olhos" in A_MAIS:
            feitos += olhos()
        if "leque" in A_MAIS:
            feitos += leque([o for o in feitos if tipo(o) == "Capuz"])
        if "mascara" in A_MAIS:
            feitos += mascara()
        if "elmo" in A_MAIS:
            feitos += elmo([o for o in feitos if tipo(o) == "Capuz"])
        if "grilhoes" in A_MAIS:
            feitos += grilhoes([o for o in feitos if tipo(o) in ("Manga", "Bandagem")])
        if "arco" in A_MAIS:
            feitos += arco() + bracadeira([o for o in feitos if o.name in ("Manga_l", "Bandagem_l")])
            feitos += aljava([O["Tunica"]] + [o for o in feitos if tipo(o) in ("Capuz", "Faixa")])
        if not MOLDE["rasga"]:
            feitos += vies()
    else:
        feitos += vies()
        if "mangas" in A_MAIS:
            feitos += mangas()
        if "manto" in A_MAIS:
            feitos += manto([O["Tunica"]] + [o for o in feitos if tipo(o) in ("Manga", "Gola", "Vies")])
        if "contas" in A_MAIS:
            feitos += contas(da_gola[0])
    guardar("acessorios", feitos)


# ── 4d. O Gigante da Cisterna: pedra e osso ─────────────────────────────────────────────────────────────────
# Quanto cada parte incha além do corpo (m) e o tamanho das pedras dela: ombro e antebraço de colosso, cabeça enterrada.
INCHA = (("upperarm", 0.074, 0.105), ("lowerarm", 0.068, 0.095), ("hand", 0.034, 0.090), ("clavicle", 0.088, 0.125), ("spine", 0.046, 0.125), ("pelvis", 0.030, 0.120),
         ("thigh", 0.030, 0.115), ("calf", 0.046, 0.100), ("foot", 0.030, 0.100), ("ball", 0.022, 0.100), ("neck", 0.020, 0.100), ("head", 0.012, 0.085))
DEDO = (0.014, 0.060)


def pedra(nome, pts, osso, sorte, chanfro=0.007):
    """O casco de um punhado de pontos, com as quinas lascadas: uma pedra, que obedece a um osso só."""
    bm = bmesh.new()
    for p in pts + sorte.normal(0, 0.003, pts.shape):
        bm.verts.new(p)
    fora = bmesh.ops.convex_hull(bm, input=bm.verts)
    bmesh.ops.delete(bm, geom=list({g for g in fora["geom_interior"] + fora["geom_unused"] if isinstance(g, bmesh.types.BMVert)}), context="VERTS")
    bmesh.ops.dissolve_limit(bm, angle_limit=math.radians(19), verts=bm.verts, edges=bm.edges)
    bmesh.ops.bevel(bm, geom=list(bm.edges), offset=chanfro, segments=1, affect="EDGES", clamp_overlap=True)
    bmesh.ops.triangulate(bm, faces=bm.faces)
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.0008)
    m = bpy.data.meshes.new(nome)
    bm.to_mesh(m)
    bm.free()
    o = O.new(nome, m)
    CENA.collection.objects.link(o)
    return do_osso(para_fora(o), osso)


def do_osso(o, osso):
    a = o.data.attributes.new("osso", "INT", "POINT")
    a.data.foreach_set("value", [osso] * len(o.data.vertices))
    return o


def esculpir():
    sorte, corpo, V = np.random.default_rng(41), O["Corpo"], CORPO.leve.v.copy()
    # a cabeça é pequena e afunda entre os ombros: é o que faz o resto parecer enorme
    nuca, da_cabeca = J["head"], parte(P, "head")[:, None]
    V = V * (1 - da_cabeca) + (nuca + (V - nuca) * 0.84 + [0, -0.020, -0.028]) * da_cabeca
    por_pontos(corpo, V)

    def H(z):
        return nuca[2] + (Z(z) - nuca[2]) * 0.84 - 0.028
    Q, G, _ = reunir(P, CORPO.nomes, CORPO.pais)
    dono, n, I = Q.argmax(1), normais(corpo), {g: i for i, g in enumerate(G)}
    pecas = []
    for i, osso in enumerate(G):
        dele = np.where(dono == i)[0]
        if len(dele) < 6:
            continue
        incha, lado = next(((a, b) for c, a, b in INCHA if osso.startswith(c)), DEDO)
        v = V[dele]
        # as sementes ficam longe umas das outras; cada pedra junta os pontos mais perto da sua
        sementes, longe = [int(sorte.integers(len(v)))], np.full(len(v), 9.0)
        while len(sementes) < 40:
            longe = np.minimum(longe, np.linalg.norm(v - v[sementes[-1]], axis=1))
            if longe.max() < lado:
                break
            sementes.append(int(longe.argmax()))
        perto = np.linalg.norm(v[:, None] - v[sementes][None], axis=2).argmin(1)
        for k in range(len(sementes)):
            q = dele[perto == k]
            if len(q) < 4:
                continue
            alto = incha * sorte.uniform(0.70, 1.25)
            pts = np.concatenate([V[q] + n[q] * alto, V[q] - n[q] * min(0.030, incha)])
            meio = pts.mean(0)
            pecas.append(pedra("Pedra_%s_%d" % (osso, k), meio + (pts - meio) * sorte.uniform(1.0, 1.10), i, sorte, 0.004 if incha == DEDO[0] else 0.008))
    diz("%d pedras" % len(pecas))
    miolo = nova("Miolo", V + n * 0.004, CORPO.leve.faces)
    pecas.append(do_osso(miolo, -1))            # -1: segue os pesos do corpo
    arv = arvore([o for o in pecas if o.name.startswith("Pedra_") and "spine" in o.name], [0.0] * sum(o.name.startswith("Pedra_") and "spine" in o.name for o in pecas))

    def tubo(nome, linha, raios, voltas=8):
        linha, cortes = np.array(linha), []
        for a, p in enumerate(linha):
            eixo = unidade(linha[min(a + 1, len(linha) - 1)] - linha[max(a - 1, 0)])
            de_lado = unidade(np.cross(eixo, [0.13, 0.31, 0.94]))
            outro = np.cross(eixo, de_lado)
            cortes.append([p + raios[a] * (np.cos(b) * de_lado + np.sin(b) * outro) for b in np.linspace(0, 2 * np.pi, voltas, endpoint=False)])
        g = np.array(cortes)
        return para_fora(nova(nome, g.reshape(-1, 3), aneis(g)))
    # a laje do selo, lisa, encravada no peito
    meio_z, raio = Z(1.325), 0.056
    frente = min(arv.ray_cast(Vector((x, -1, meio_z + z)), Vector((0, 1, 0)))[0].y for x in (-0.05, 0, 0.05) for z in (-0.05, 0, 0.05)) - 0.010
    laje = [[r * math.cos(a) * 0.092, frente + dy + 0.16 * (z_ := r * math.sin(a) * 0.098), meio_z + z_] for a in np.linspace(0, 2 * np.pi, 9, endpoint=False)
            for r, dy in ((1.0, 0.0), (1.12, 0.09))]
    pecas.append(pedra("Pedra_laje", np.array(laje), I["spine_05"], np.random.default_rng(7), 0.006))
    # as costelas de um bicho antigo, cravadas na pedra dos dois lados dela
    for l, h in enumerate(alturas(1.205, 1.265, 1.325, 1.385)):
        for s in (1, -1):
            linha = []
            for a in np.linspace(0.50, 1.50, 15):
                d = np.array([s * math.sin(a), -math.cos(a), 0])
                c = arv.ray_cast(Vector((*(d[:2] * 0.8), h - 0.055 * math.sin(a * 1.1) + 0.028 * l * (a > 9))), Vector(-d))[0]
                if c is not None:
                    linha.append(np.array(c))
            linha = np.array(linha)             # passa por cima das pedras, sem cair nos vãos
            fora = np.hypot(linha[:, 0], linha[:, 1])
            alto = np.array([fora[max(0, i - 3):i + 4].max() for i in range(len(fora))]) + 0.004
            linha[:, :2] *= (alto / fora)[:, None]
            linha = suave(linha, 8)
            pecas.append(do_osso(tubo("Costela_%d_%d" % (l, s), linha, 0.0170 * np.sin(np.linspace(0.45, 2.95, len(linha))) ** 0.6), I["spine_04"]))
    # a cara: dois olhos no fundo da sombra da testa e uma mandíbula de dentes de osso
    rosto_ = arvore([o for o in pecas if o.name.startswith("Pedra_head")] + [miolo], [0.0] * (1 + sum(o.name.startswith("Pedra_head") for o in pecas)))

    def na_cara(x, z):
        return np.array(rosto_.ray_cast(Vector((x, -1, z)), Vector((0, 1, 0)))[0])
    v, f = [], []
    for s in (1, -1):
        a, b = esfera(np.zeros(3), 1.0, 2)
        f += [[i + len(v) for i in x] for x in b]
        v += list(np.array(a) * [0.0125, 0.0080, 0.0070] + na_cara(0.029 * s, H(1.697)) + [0, 0.001, 0])
    pecas.append(do_osso(nova("Olho", v, f), I["head"]))
    testa = [na_cara(x, H(1.722)) + [0, dy, dz] for x in np.linspace(-0.064, 0.064, 9) for dy in (-0.026, 0.02) for dz in (-0.010 + 0.10 * abs(x), 0.030)]
    pecas.append(pedra("Pedra_testa", np.array(testa), I["head"], sorte, 0.005))
    for k, x in enumerate((-0.037, -0.021, -0.006, 0.012, 0.034)):
        p = na_cara(x, H(1.622)) + [0, 0.003, 0]
        alto = (0.030, 0.015, 0.018, 0.013, 0.024)[k]
        pecas.append(do_osso(tubo("Dente_%d" % k, [p + [0, -0.004 * t, alto * (t - 0.5)] for t in np.linspace(0, 1, 6)], 0.0072 * (1 - np.linspace(0, 1, 6)) ** 0.6 + 0.0006), I["head"]))
    # o selo dos mestres, aberto a cinzel no peito: um aro e três riscos, que ainda brilham
    lisa = arvore([pecas[[o.name for o in pecas].index("Pedra_laje")]], [0.0])

    def no_peito(x, z):
        return np.array(lisa.ray_cast(Vector((x, -1, z)), Vector((0, 1, 0)))[0]) + [0, -0.002, 0]
    aro = [no_peito(raio * math.cos(a), meio_z + raio * math.sin(a)) for a in np.linspace(0.35, 2 * np.pi - 0.1, 40)]
    pecas.append(do_osso(tubo("Selo_aro", aro, [0.0042] * 40, 6), I["spine_05"]))
    for k, (x0, z0, x1, z1) in enumerate(((-0.030, 0.014, 0.030, 0.020), (0.004, 0.036, -0.006, -0.036), (-0.024, -0.018, 0.022, -0.012))):
        risco = [no_peito(x0 + (x1 - x0) * t, meio_z + z0 + (z1 - z0) * t) for t in np.linspace(0, 1, 12)]
        pecas.append(do_osso(tubo("Selo_%d" % k, risco, 0.0040 * np.sin(np.linspace(0.35, 2.8, 12)), 6), I["spine_05"]))
    # uma malha só; a pedra e o osso abrem no mapa, o resto fica no canto liso
    de = {"Pedra": "Pedra", "Costela": "Osso", "Dente": "Osso", "Miolo": "Miolo", "Olho": "Selo", "Selo": "Selo"}
    tintas = {t: bpy.data.materials.new(t) for t in dict.fromkeys(de.values())}
    bpy.ops.object.select_all(action="DESELECT")
    for o in pecas:
        o.data.materials.clear()
        o.data.materials.append(tintas[de[tipo(o)]])
        o.data.uv_layers.new(name="UV")
        o.select_set(True)
    bpy.context.view_layer.objects.active = pecas[0]
    bpy.ops.object.join()
    traje = pecas[0]
    traje.name = "Traje"
    m = traje.data
    nomes = [x.name for x in m.materials]
    for g in m.polygons:
        g.hide = nomes[g.material_index] in ("Miolo", "Selo")
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.smart_project(angle_limit=math.radians(60), island_margin=0.0015)
    bpy.ops.object.mode_set(mode="OBJECT")
    uv = np.empty(len(m.loops) * 2, np.float32)
    m.uv_layers[0].data.foreach_get("uv", uv)
    uv = 0.012 + uv.reshape(-1, 2) * 0.988
    for g in m.polygons:
        if g.hide:
            uv[list(g.loop_indices)] = CANTO
            g.hide = False
    m.uv_layers[0].data.foreach_set("uv", uv.ravel())
    for a in (*m.edges, *m.vertices):
        a.hide = False
    traje["metros"] = 1.0                       # não há fio de pano
    O.remove(corpo)
    diz("%d pontos, %d faces" % (len(m.vertices), len(m.polygons)))
    guardar("malha", [traje])
    assar_o_pano(traje, tintas)


def pedra_para_assar(nome, m):
    """A pedra da cisterna: manchas, rachas finas, a quina gasta e clara, e o limo que desce do alto de cada pedra."""
    n = No(m)
    onde = n.novo("TexCoord").outputs["Object"]
    geo = n.novo("NewGeometry").outputs

    def ruido(escala, detalhe=4.0, torce=0.0):
        return n.novo("TexNoise", Vector=onde, Scale=escala, Detail=detalhe, Distortion=torce).outputs["Fac"]
    racha = n.nt.nodes.new("ShaderNodeTexVoronoi")
    racha.feature = "DISTANCE_TO_EDGE"
    n.por(racha.inputs["Vector"], n.novo("VectorMath").outputs[0])
    soma = racha.inputs["Vector"].links[0].from_node
    n.por(soma.inputs[0], onde)
    n.por(soma.inputs[1], n.novo("TexNoise", Vector=onde, Scale=14, Detail=3).outputs["Color"])
    n.por(racha.inputs["Scale"], 9.0)
    fenda = n.vezes(n.entre(racha.outputs["Distance"], 0.035, 0.0), n.entre(ruido(4, 2), 0.46, 0.60))
    osso = nome == "Osso"
    tom = n.mais(0.5, n.vezes(n.menos(ruido(7, 7, 0.4), 0.5), 0.9))
    tom = n.mais(tom, n.vezes(n.menos(ruido(120, 4), 0.5), 0.45))
    tom = n.mais(tom, n.vezes(n.entre(geo["Pointiness"], 0.52, 0.60), 0.22))
    tom = n.menos(tom, n.vezes(fenda, 0.15 if osso else 0.40), prende=True)
    para_cima = n.novo("SeparateXYZ", Vector=geo["Normal"]).outputs["Z"]
    limo = n.vezes(n.entre(n.mais(para_cima, n.vezes(n.menos(ruido(11, 6), 0.5), 2.2)), 0.35, 1.0), 0.35 if osso else 1.0, prende=True)
    n.novo("Emission", "Cores", Color=n.novo("CombineColor", Red=tom, Blue=limo).outputs[0])
    alto = n.mais(n.vezes(ruido(22, 8, 0.3), 0.010), n.vezes(ruido(95, 5), 0.0030))
    relevo = n.novo("Bump", Strength=0.45 if osso else 1.0, Distance=1.0, Height=n.menos(alto, n.vezes(fenda, 0.006)))
    n.novo("BsdfPrincipled", "Pano", Roughness=0.8, Normal=relevo.outputs[0])
    n.novo("OutputMaterial", "Saida")


def ossos_da_pedra():
    """Cada pedra é de um osso só; o miolo, que aparece entre elas, dobra como o corpo."""
    traje, corpo = O["Traje"], O["Corpo"]
    Q, G, dos_pais = reunir(P, CORPO.nomes, CORPO.pais)
    quem = np.empty(len(traje.data.vertices), np.int32)
    traje.data.attributes["osso"].data.foreach_get("value", quem)
    q = np.zeros((len(quem), len(G)), np.float32)
    duro = quem >= 0
    q[np.where(duro)[0], quem[duro]] = 1
    q[~duro] = poucos(mais_perto(pontos(traje)[~duro], V, triangulos(corpo), Q))
    traje.vertex_groups.clear()
    for j, n in enumerate(G):
        dele = np.where(q[:, j] > 0)[0]
        if len(dele):
            g = traje.vertex_groups.new(name=n)
            for i in dele:
                g.add([int(i)], float(q[i, j]), "REPLACE")
    traje["ossos"] = json.dumps({"nomes": G, "pais": dos_pais, "juntas": [J[n].tolist() for n in G]})
    guardar("ossos", [traje])


# ── 5. Uma malha só, o mapa e os desenhos do pano ─────────────────────────────────────────────────────────
TINTA_DE = {"Tunica": "Tunica", "Manga": "Tunica", "Capuz": "Capuz", "Debrum": "Capuz", "Faixa": "Faixa", "Gola": "Vivo", "Vies": "Vivo", "Liga": "Vivo",
            "Calca": "Calca", "Perneira": "Tiras", "Bandagem": "Tiras", "Rosto": "Rosto", "Meia": "Tiras", "Sola": "Tiras", "Sapatilha": "Sapato",
            "Placa": "Placas", "Lamina": "Laminas", "Brilho": "Brilho", "Contas": "Contas", "Manto": "Manto",
            "Arco": "Madeira", "Haste": "Madeira", "Ponta": "Laminas", "Pena": "Penas", "Corda": "Penas", "Amarra": "Faixa", "Punho": "Couro",
            "Aljava": "Couro", "Aro": "Couro", "Tira": "Couro", "Bracadeira": "Couro", "Laco": "Tiras", "Mascara": "Mascara", "Presa": "Presas", "Leque": "Presas",
            "Elmo": "Laminas", "Penacho": "Penas", "Grilhao": "Laminas"}
if TRAJE == "mestreSombra":             # nele o debrum é de bronze, como a gola
    TINTA_DE["Debrum"] = "Vivo"
if TRAJE == "shenMontanha":             # a manga é da camisa, de outro pano que o da túnica
    TINTA_DE.update(Debrum="Vivo", Manga="Camisa")
CANTO = (0.004, 0.004)                  # o canto do mapa que fica com a cor lisa: as contas, as luvas e o que não abre
SEM_MAPA = ("Laminas", "Brilho", "Madeira", "Penas", "Mascara", "Presas")     # liso ou de luz: não abrem (e as tiras compridas das lâminas travam quem abre)


def tipo(o):
    return o.name.split("_")[0].split(".")[0]


def costurar(o):
    """Marca por onde a peça se abre: frente e costas no que veste, uma linha no que enrola, os dois lados no que é tira."""
    m, nome = o.data, tipo(o)

    def por_classe(classe):
        dos_lados = {}
        for f in m.polygons:
            for e in f.edge_keys:
                dos_lados.setdefault(e, []).append(classe[f.index])
        for e in m.edges:
            c = dos_lados.get(e.key, [])
            e.use_seam = bool(len(c) != 2 or c[0] != c[1])

    def em_linha(voltas, onde):
        for e in m.edges:
            e.use_seam = e.use_seam or all(i % voltas == onde for i in e.vertices)
    if nome in ("Tunica", "Manga", "Calca", "Meia", "Sapatilha") or o.name.startswith("Faixa_no"):
        copia = (O["Molde"] if nome == "Tunica" else o).copy()
        copia.data = copia.data.copy()
        CENA.collection.objects.link(copia)
        alisar(copia, 25, volume=False)
        if nome in ("Meia", "Sapatilha"):       # o calçado se abre em dois lados, pela linha do meio do pé
            t = J["foot_" + o.name.split("_")[1][0]]
            de_lado = np.cross(CIMA, unidade(J["ball_" + o.name.split("_")[1][0]] - t))
            valor = (np.array([f.center for f in m.polygons]) - t) @ de_lado
        else:
            valor = np.array([-f.normal.y for f in copia.data.polygons])
        O.remove(copia)
        viz = {}
        for f in m.polygons:
            for e in f.edge_keys:
                viz.setdefault(e, []).append(f.index)
        pares, c = np.array([x for x in viz.values() if len(x) == 2]), np.where(valor >= 0, 1.0, -1.0)
        for _ in range(8):                      # cada face vai com a maioria das vizinhas: a costura fica reta
            soma = c * 1.01
            np.add.at(soma, pares[:, 0], c[pares[:, 1]])
            np.add.at(soma, pares[:, 1], c[pares[:, 0]])
            c = np.where(soma >= 0, 1.0, -1.0)
        por_classe(c)
    elif nome == "Gola" or o.name.startswith("Faixa_ponta"):
        n = len(m.vertices) // 2                # a espessura pôs o avesso na segunda metade dos pontos
        por_classe([0 if all(i < n for i in f.vertices) else 1 if all(i >= n for i in f.vertices) else 2 for f in m.polygons])
    elif nome == "Capuz":                       # quatro moldes: capuz e mantelete, cada um em duas metades; e o avesso, igual
        n, p = len(m.vertices) // 2, pontos(o)
        # (no meio do pescoço a divisa some nas dobras)
        por_classe([2 * (p[f.vertices[0], 2] > Z(1.545)) + (np.mean(p[list(f.vertices), 0]) > 0) + (4 if min(f.vertices) >= n else 0 if max(f.vertices) < n else 8)
                    for f in m.polygons])
    elif nome == "Manto":                       # a frente, as costas e o avesso
        n, p = len(m.vertices) // 2, pontos(o)
        por_classe([(np.mean(p[list(f.vertices), 1]) > J["upperarm_l"][1]) + (2 if min(f.vertices) >= n else 0 if max(f.vertices) < n else 4) for f in m.polygons])
    elif nome in ("Vies", "Debrum"):
        em_linha(8, 5)
        for e in m.edges:
            e.use_seam = e.use_seam or all(i // 8 == 0 for i in e.vertices)
    elif nome == "Placa":                       # cada lamela abre como uma flor: a frente no meio e as beiras em volta
        n = CANTOS_DA_PLACA
        for e in m.edges:
            a, b = sorted(e.vertices)
            e.use_seam = b - a == n and a % (2 * n) < n
    elif nome == "Sola":
        por_classe([0 if f.normal.z > 0.7 else 1 if f.normal.z < -0.7 else 2 for f in m.polygons])
        em_linha(72, 0)
    else:
        voltas = {"Faixa": 150, "Rosto": 72, "Perneira": 48, "Liga": 48, "Bandagem": 40, "Corda": 6, "Amarra": 12, "Punho": 12, "Aljava": 28, "Aro": 28,
                  "Tira": 150, "Bracadeira": 40, "Laco": 40}[nome]
        em_linha(voltas, voltas // 2)


def malha():
    for o in list(O):
        if o.type == "MESH":
            o.modifiers.clear()
    pecas = [o for o in CENA.objects if o.type == "MESH" and tipo(o) in TINTA_DE]
    tintas = {n: bpy.data.materials.new(n) for n in dict.fromkeys(TINTA_DE.values()) if n in {TINTA_DE[tipo(o)] for o in pecas}}
    for o in pecas:
        o.data.materials.clear()
        o.data.materials.append(tintas[TINTA_DE[tipo(o)]])
        o.vertex_groups.clear()
        while o.data.uv_layers:
            o.data.uv_layers.remove(o.data.uv_layers[0])
        o.data.uv_layers.new(name="UV")
        if TINTA_DE[tipo(o)] not in ("Contas", *SEM_MAPA):
            costurar(o)
    bpy.ops.object.select_all(action="DESELECT")
    for o in pecas:
        o.select_set(tipo(o) != "Contas")
    traje = next(o for o in pecas if tipo(o) != "Contas")
    bpy.context.view_layer.objects.active = traje
    bpy.ops.object.join()
    traje.name = "Traje"
    nomes = [m.name for m in traje.data.materials]
    for f in traje.data.polygons:
        f.hide = nomes[f.material_index] in SEM_MAPA
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.unwrap(method="ANGLE_BASED", margin=0.0)
    bpy.ops.uv.select_all(action="SELECT")
    bpy.ops.uv.average_islands_scale()
    bpy.ops.uv.align_rotation(method="GEOMETRY", axis="Z")      # o fio do pano fica em pé
    bpy.ops.uv.pack_islands(rotate=True, rotate_method="CARDINAL", scale=True, margin_method="FRACTION", margin=0.0025, shape_method="CONVEX")
    bpy.ops.object.mode_set(mode="OBJECT")
    m = traje.data
    uv = np.empty(len(m.loops) * 2, np.float32)
    m.uv_layers[0].data.foreach_get("uv", uv)
    uv = 0.012 + uv.reshape(-1, 2) * 0.988                      # o canto de baixo fica livre: é a cor lisa das contas
    for f in m.polygons:
        if f.hide:
            uv[list(f.loop_indices)] = CANTO
            f.hide = False
    m.uv_layers[0].data.foreach_set("uv", uv.ravel())
    for a in (*m.edges, *m.vertices):
        a.hide = False
    pano = sum(f.area for f in m.polygons if nomes[f.material_index] not in SEM_MAPA)
    no_mapa = sum(abs(np.sum(q[:, 0] * np.roll(q[:, 1], -1) - q[:, 1] * np.roll(q[:, 0], -1))) / 2 for q in (uv[list(f.loop_indices)] for f in m.polygons))
    traje["metros"] = math.sqrt(pano / no_mapa)                 # quantos metros de pano cabem na largura do mapa
    for o in O:
        if tipo(o) == "Contas":
            for d in o.data.uv_layers[0].data:
                d.uv = CANTO
    diz("%d pontos, %d faces, %.2f m2 de pano, mapa %.0f%% cheio, %.3f m de largura" % (len(m.vertices), len(m.polygons), pano, no_mapa * 100, traje["metros"]))
    guardar("malha", [traje] + [o for o in O if tipo(o) == "Contas"])
    assar_o_pano(traje, tintas)


class No:
    """Conta com nós de material sem escrever nó por nó."""

    def __init__(self, material_):
        material_.use_nodes = True
        self.nt = material_.node_tree
        self.nt.nodes.clear()

    def novo(self, classe, nome=None, **entradas):
        n = self.nt.nodes.new("ShaderNode" + classe)
        if nome:
            n.name = nome
        for k, v in entradas.items():
            self.por(n.inputs[k.replace("_", " ")], v)
        return n

    def por(self, entrada, valor):
        if isinstance(valor, bpy.types.NodeSocket):
            self.nt.links.new(valor, entrada)
        else:
            entrada.default_value = valor

    def conta(self, op, a, b=0.0, prende=False):
        n = self.nt.nodes.new("ShaderNodeMath")
        n.operation, n.use_clamp = op, prende
        self.por(n.inputs[0], a)
        self.por(n.inputs[1], b)
        return n.outputs[0]

    def mais(self, a, b, **k):
        return self.conta("ADD", a, b, **k)

    def menos(self, a, b, **k):
        return self.conta("SUBTRACT", a, b, **k)

    def vezes(self, a, b, **k):
        return self.conta("MULTIPLY", a, b, **k)

    def entre(self, x, a, b, c=0.0, d=1.0):
        """x de a a b vira c a d, em curva."""
        n = self.nt.nodes.new("ShaderNodeMapRange")
        n.interpolation_type = "SMOOTHSTEP"
        for i, v in enumerate((x, a, b, c, d)):
            self.por(n.inputs[i], v)
        return n.outputs[0]


def pano_para_assar(nome, m):
    """O pano sem cor: o tom (manchas, fio, crista gasta e vinco escuro), a poeira que sobe da barra e o relevo das rugas."""
    n = No(m)
    onde, ponta = n.novo("TexCoord").outputs["Object"], n.novo("NewGeometry").outputs["Pointiness"]

    def ruido(escala, detalhe=4.0, torce=0.0, estica=None):
        v = onde
        if estica:
            v = n.novo("Mapping", Vector=onde, Scale=estica).outputs[0]
        return n.novo("TexNoise", Vector=v, Scale=escala, Detail=detalhe, Distortion=torce).outputs["Fac"]
    alto = n.novo("SeparateXYZ", Vector=onde).outputs["Z"]
    crista, vinco = n.entre(ponta, 0.505, 0.56), n.entre(ponta, 0.495, 0.44)
    sujo = {"Tiras": 1.0, "Capuz": 1.0, "Rosto": 1.0, "Sapato": 0.6, "Calca": 0.8}.get(nome, 0.9 if DO_CLA else 0.55)
    mancha = n.mais(n.vezes(ruido(5, 5, 0.6), 0.6), n.vezes(ruido(38, 4), 0.4))
    borrao = n.entre(ruido(7.5, 3, 1.2), 0.57, 0.70)
    tom = n.mais(n.vezes(n.menos(mancha, 0.5), 0.55 + 0.25 * sujo), 0.5)
    tom = n.mais(tom, n.vezes(n.menos(ruido(260, 2), 0.5), 0.16))
    tom = n.menos(n.mais(tom, n.vezes(crista, 0.11)), n.vezes(vinco, 0.13))
    tom = n.menos(tom, n.vezes(borrao, 0.13 * sujo), prende=True)
    da_barra = n.mais(n.vezes(n.entre(alto, Z(0.55), 0.0), 0.85), n.vezes(borrao, 0.25))
    poeira = n.vezes(da_barra, n.entre(ruido(16, 6, 0.4), 0.30, 0.68, 0.0, 0.45 if nome == "Sapato" else 1.0), prende=True)
    n.novo("Emission", "Cores", Color=n.novo("CombineColor", Red=tom, Blue=poeira).outputs[0])
    ruga = n.mais(n.vezes(ruido(17, 4, 1.1, (1.0, 1.0, 0.55)), 0.0034), n.vezes(ruido(60, 3, 0.5), 0.0011))
    relevo = n.novo("Bump", Strength={"Sapato": 0.35, "Tiras": 0.7, "Vivo": 0.6, "Placas": 0.22, "Laminas": 0.10, "Brilho": 0.0}.get(nome, 1.0), Distance=1.0, Height=n.mais(ruga, n.vezes(ruido(230, 2), 0.00022)))
    n.novo("BsdfPrincipled", "Pano", Roughness=0.8, Normal=relevo.outputs[0])
    n.novo("OutputMaterial", "Saida")


def assar_o_pano(traje, tintas):
    lado = int(PEDIDO["tamanho"])
    for nome, m in tintas.items():
        (pedra_para_assar if ESCULPIDO else pano_para_assar)(nome, m)
    CENA.render.engine, CENA.cycles.device, CENA.cycles.use_denoising = "CYCLES", "CPU", False
    CENA.render.bake.margin, CENA.render.bake.margin_type = 10, "ADJACENT_FACES"
    CENA.world = bpy.data.worlds.new("Sombra")
    CENA.world.light_settings.distance = 0.35
    for o in CENA.objects:
        o.hide_render = o.name not in ("Traje", "Corpo", "Contas")
    bpy.ops.object.select_all(action="DESELECT")
    traje.select_set(True)
    bpy.context.view_layer.objects.active = traje

    def assado(como, amostras, de="Pano"):
        img = bpy.data.images.new(como, lado, lado, alpha=False, float_buffer=True)
        img.colorspace_settings.name = "Non-Color"
        for m in tintas.values():
            nos = m.node_tree.nodes
            alvo = nos.get("Alvo") or nos.new("ShaderNodeTexImage")
            alvo.name, alvo.image, nos.active = "Alvo", img, alvo
            m.node_tree.links.new(nos[de].outputs[0], nos["Saida"].inputs[0])
        CENA.cycles.samples = amostras
        bpy.ops.object.bake(type=como)
        a = np.empty(lado * lado * 4, np.float32)
        img.pixels.foreach_get(a)
        diz("%s assado" % como)
        return a.reshape(lado, lado, 4)[:, :, :3]
    cores, relevo, sombra = assado("EMIT", 1, "Cores"), assado("NORMAL", 4), assado("AO", 48)[:, :, 0]
    for _ in range(2):                          # o grão da sombra de contato se espalha entre os vizinhos
        sombra = (sombra + sum(np.roll(sombra, d, e) for d in (1, -1) for e in (0, 1))) / 5
    k = int(lado * 0.009)                       # o canto das contas: tom médio, sem sombra, poeira nem relevo
    cores[:k, :k], sombra[:k, :k], relevo[:k, :k] = (0.5, 0, 0), 1, (0.5, 0.5, 1)
    gravar("T_Traje_Mapas", np.stack([cores[:, :, 0], sombra, cores[:, :, 2]], 2))      # tom, sombra de contato, poeira
    gravar("T_Traje_Relevo", relevo)            # verde para cima, como no Blender: a Unreal importa com o verde virado


def gravar(nome, a):
    alto, largo = a.shape[:2]
    img = bpy.data.images.new(nome, largo, alto, alpha=False)
    img.colorspace_settings.name = "Non-Color"
    q = np.ones((alto, largo, 4), np.float32)
    q[:, :, :3] = np.clip(a, 0, 1)
    img.pixels.foreach_set(q.ravel())
    img.filepath_raw, img.file_format = PASTA + nome + ".png", "PNG"
    img.save()


# ── 6. Os ossos ───────────────────────────────────────────────────────────────────────────────────────
MAO = ("hand", "thumb", "index", "middle", "ring", "pinky")


def ossos():
    pele_, traje, contas_ = O["Corpo"], O["Traje"], None
    if "contas" in A_MAIS:
        O.remove(next(o for o in O if tipo(o) == "Contas" and not o.data.materials))      # a solta; fica a que já tem o mapa
        contas_ = next(o for o in O if tipo(o) == "Contas")
        contas_.name = "Contas"
    Q, G, dos_pais = reunir(P, CORPO.nomes, CORPO.pais)
    if "arco" in A_MAIS:                # os dois ossos das armas não mexem com pele nenhuma
        dos_pais += [G.index(mao) for mao, _, _ in NO_MANNY.values()]
        Q, G = np.pad(Q, ((0, 0), (0, len(NO_MANNY)))), G + list(NO_MANNY)
    I = {n: i for i, n in enumerate(G)}
    pecas = {o.name: o for o in O if o.type == "MESH" and tipo(o) in TINTA_DE and tipo(o) != "Contas"}
    W = {}

    def sem(q, *proibidos):
        q = q.copy()
        q[:, [i for n, i in I.items() if n.startswith(proibidos)] if proibidos else []] = 0
        return q / q.sum(1, keepdims=True).clip(1e-6)

    def pesar(nome, fonte=(V, triangulos(pele_), Q), proibidos=(), vezes=6):
        """Os pesos da superfície que está por baixo, sem os ossos que não têm nada com a peça."""
        o = pecas[nome]
        W[nome] = espalhar(sem(mais_perto(pontos(o), *fonte), *proibidos), lados(o), vezes)
        return pontos(o), triangulos(o), W[nome]
    da_calca = pesar("Calca", proibidos=(*MAO, "lowerarm", "foot", "ball"), vezes=8)
    p, tri, w = pesar("Tunica", proibidos=(*MAO, "lowerarm", "head", "neck_02"), vezes=10)
    # a saia obedece aos mesmos ossos que a calça por baixo dela, e a perna nunca fura o pano; no meio, passa aos poucos de
    # uma perna para a outra
    e, saia = lados(pecas["Tunica"]), mais_perto(p, *da_calca)
    saia = espalhar(espalhar(saia, e, 40, np.abs(p[:, 0]) < 0.085), e, 5)
    m = np.clip((Z(1.055) - p[:, 2]) / 0.05, 0, 1)[:, None]
    W["Tunica"] = w * (1 - m) + saia * m
    da_tunica = (p, tri, W["Tunica"])
    # e a calça, onde a saia passa perto, obedece por sua vez à saia: no meio as duas esticam juntas
    q, tri, w = da_calca
    arv = BVHTree.FromPolygons(p.tolist(), da_tunica[1].tolist())
    perto = np.clip((0.09 - np.array([arv.find_nearest(Vector(x))[3] for x in q])) / 0.05, 0, 1)
    m = (perto * np.clip((q[:, 2] - Z(0.66)) / 0.08, 0, 1))[:, None]
    W["Calca"] = espalhar(w * (1 - m) + mais_perto(q, *da_tunica) * m, lados(pecas["Calca"]), 3)
    furos((q, tri, W["Calca"]), da_tunica, G, dos_pais)
    da_faixa = pesar("Faixa", proibidos=(*MAO, "lowerarm", "head", "neck_02", "thigh", "calf"), vezes=20)
    como = {"Vies": dict(fonte=da_tunica, vezes=1), "Gola": dict(fonte=da_tunica, vezes=1), "Faixa": dict(fonte=da_tunica, vezes=12),
            "Perneira": dict(proibidos=("ball",), vezes=3), "Liga": dict(proibidos=("ball",), vezes=3), "Bandagem": dict(proibidos=MAO[1:], vezes=3),
            "Manga": dict(proibidos=(*MAO, "head", "neck"), vezes=8), "Tira": dict(proibidos=(*MAO, "upperarm", "lowerarm", "head", "neck", "thigh"), vezes=12),
            "Bracadeira": dict(proibidos=MAO, vezes=3), "Laco": dict(proibidos=MAO, vezes=3), "Manto": dict(proibidos=(*MAO, "lowerarm", "head", "neck_02"), vezes=10), "Rosto": dict(proibidos=("clavicle", "upperarm"), vezes=8)}
    for n in pecas:
        if n not in W and n != "Faixa_no":
            pesar(n, **como.get(tipo(pecas[n]), dict(vezes=5)))
    no = pontos(pecas["Faixa_no"]).mean(0)
    W["Faixa_no"] = np.repeat(mais_perto(no[None], *da_faixa), len(pecas["Faixa_no"].data.vertices), 0)
    for n in ("Faixa_ponta0", "Faixa_ponta1"):
        # em cima, a ponta é do nó; embaixo, da saia; e a fileira inteira anda junta, com uma perna só: não rasga entre as duas
        alto = pontos(pecas[n])[:, 2]
        linha = np.linspace(alto.min(), alto.max(), 24)
        media = np.array([W[n][np.abs(alto - h) < 0.02].mean(0) for h in linha])
        q = np.stack([np.interp(alto, linha, media[:, j]) for j in range(len(G))], 1)
        for osso in ("thigh_l", "pelvis"):
            q[:, I[osso]] += q[:, I["thigh_r"]] * 0.5
        q[:, I["thigh_r"]] = 0
        h = np.clip((alto - (no[2] - 0.13)) / 0.11, 0, 1)[:, None]
        W[n] = q * (1 - h) + W["Faixa_no"][:1] * h
    for n in pecas:                     # o que é duro anda inteiro: cada lamela com o ponto da roupa que está atrás dela
        if tipo(pecas[n]) == "Placa":
            meios = pontos(pecas[n]).reshape(-1, 2 * CANTOS_DA_PLACA, 3).mean(1)
            q = mais_perto(meios, V, triangulos(pele_), Q) if "ombro" in n else mais_perto(meios, *da_tunica)
            q = sem(q, *(("thigh", "calf", "lowerarm") if "ombro" in n else ("upperarm", "lowerarm")))
            W[n] = np.repeat(q, 2 * CANTOS_DA_PLACA, 0)
        elif tipo(pecas[n]) == "Grilhao":
            W[n] = np.zeros_like(W[n])
            W[n][:, I["lowerarm_" + n[-1]]] = 1
        elif tipo(pecas[n]) in ("Lamina", "Brilho", "Mascara", "Presa", "Elmo", "Penacho"):
            W[n] = np.zeros_like(W[n])
            W[n][:, I["head" if tipo(pecas[n]) != "Lamina" else "hand_" + n[-1]]] = 1
        elif tipo(pecas[n]) == "Leque":
            W[n] = np.zeros_like(W[n])
            W[n][:, I["spine_05"]] = 1
        elif tipo(pecas[n]) in ("Arco", "Punho", "Amarra", "Corda"):
            meio, sobe, _, _ = na_mao("l")
            u = (pontos(pecas[n]) - meio) @ sobe
            if tipo(pecas[n]) == "Corda":       # tudo no encaixe; dali até as pontas, cada vez menos
                segue = np.interp(u, [-0.600, ENCAIXE, 0.600], [VERGA, 1, VERGA])
            else:
                segue = VERGA * np.clip((np.abs(u) / 0.600 - 0.15) / 0.85, 0, None) ** 2
            W[n] = np.zeros_like(W[n])
            W[n][:, I["weapon_l"]], W[n][:, I["hand_l"]] = segue, 1 - segue
        elif n.endswith("_mao"):        # a flecha que ele segura; as outras, com a aljava, são das costas
            W[n] = np.zeros_like(W[n])
            W[n][:, I["weapon_r"]] = 1
        elif tipo(pecas[n]) in ("Aljava", "Aro", "Haste", "Pena"):
            W[n] = np.zeros_like(W[n])
            W[n][:, [I["spine_04"], I["spine_05"]]] = 0.35, 0.65
    for capa in [n for n in ("Capuz", "Manto") if n in pecas]:
        # o que cobre o ombro é do ombro, mas o braço só leva parte dele: levantado, não puxa o pano todo. O capuz é da cabeça
        p, w = pontos(pecas[capa]), W[capa]
        for l in "lr":
            do_braco = [i for n, i in I.items() if n.startswith("upperarm") and n.endswith("_" + l)]
            solta = w[:, do_braco].sum(1) * 0.45
            w[:, do_braco] *= 0.55
            w[:, I["clavicle_" + l]] += solta
        h = np.clip((p[:, 2] - Z(1.520)) / 0.075, 0, 1)[:, None] * (capa == "Capuz")
        cabeca = np.zeros_like(w)
        cabeca[:, I["head"]] = 1
        W[capa] = espalhar(w * (1 - h) + cabeca * h, lados(pecas[capa]), 6)
        for n in pecas:
            if tipo(pecas[n]) == "Debrum":
                W[n] = mais_perto(pontos(pecas[n]), p, triangulos(pecas[capa]), W[capa])
    diz("pesos de %d peças" % len(W))

    # a malha inteira tem os mesmos pontos das peças: cada um se acha pelo lugar
    def chaves(a):
        return [tuple(x) for x in np.round(a * 1e5).astype(int)]
    onde, das_pecas = {}, np.concatenate([W[n] for n in W])
    for i, k in enumerate(chaves(np.concatenate([pontos(pecas[n]) for n in W]))):
        onde.setdefault(k, i)
    QT = das_pecas[[onde[k] for k in chaves(pontos(traje))]]
    prontas = [(traje, QT)]
    if contas_:                         # cada conta anda inteira, e com as vizinhas: o fio não abre
        por_conta = len(contas_.data.vertices) // CONTAS
        QC = sem(mais_perto(pontos(contas_).reshape(CONTAS, -1, 3).mean(1), *da_tunica), "upperarm", "thigh")
        prontas.append((contas_, np.repeat(np.mean([np.roll(QC, d, 0) for d in range(-3, 4)], 0), por_conta, 0)))
    if DO_CLA:                          # do corpo ficam as mãos, inchadas um tanto: são as luvas; e a camisa que fecha as cavas
        camisa = (V[:, 2] > Z(1.18)) & (V[:, 2] < Z(1.49)) & (np.abs(V[:, 0]) > X(0.085)) & (np.abs(V[:, 0]) < X(0.240))
        por_pontos(pele_, V + normais(pele_) * np.where(camisa, 0.004, 0.0015)[:, None])
        ficam = tirar(pele_, (parte(P, *MAO, "wrist") < 0.5) & ~camisa, "pele escondida")
    else:
        ficam = tirar(pele_, escondida(pele_, traje), "pele escondida")
    QT = QT[tirar(traje, debaixo_da_faixa(traje, pecas["Faixa"]), "pano debaixo da faixa")]
    if "Manto" in pecas:
        QT = QT[tirar(traje, debaixo_do_manto(traje, pecas["Manto"]), "pano debaixo do manto")]
    prontas[0] = (traje, QT)
    for o, q in prontas + [(pele_, Q[ficam])]:
        o.vertex_groups.clear()
        q = poucos(q)
        for j, n in enumerate(G):
            quem = np.where(q[:, j] > 0)[0]
            if len(quem):
                g = o.vertex_groups.new(name=n)
                for i in quem:
                    g.add([int(i)], float(q[i, j]), "REPLACE")
    traje["ossos"] = json.dumps({"nomes": G, "pais": dos_pais, "juntas": [J[n].tolist() for n in G]})
    if DO_CLA:
        enxugar(traje, pele_)
    guardar("ossos", [o for o, _ in prontas] + [pele_])


# Quanto fica dos triângulos de cada parte da tropa: ela luta em bando, até oito na tela, e de longe. O que enrola em voltas
# apertadas (tiras, gola, sapato) perde mais; o pano que dobra, menos.
# A corda do arco dobra no encaixe da flecha: fica com as penas, que não perdem nada. Enxuta, um triângulo só ia de um lado ao
# outro da dobra e virava uma lâmina quando ela é puxada.
FICA = {"Tiras": 0.36, "Vivo": 0.26, "Calca": 0.50, "Tunica": 0.50, "Sapato": 0.32, "Rosto": 0.36, "Faixa": 0.42, "Capuz": 0.50}


def enxugar(traje, luvas):
    """Tira os triângulos que a tropa não precisa, parte por parte, com o mapa e os pesos no lugar."""
    def afinar(o, quanto):
        d = o.modifiers.new("D", "DECIMATE")
        d.ratio, d.use_collapse_triangulate = quanto, True
        grupos = [g.name for g in o.vertex_groups]
        assar(o)
        if [g.name for g in o.vertex_groups] != grupos:
            raise SystemExit("os pesos se perderam ao enxugar " + o.name)
    antes = sum(len(f.vertices) - 2 for f in traje.data.polygons)
    bpy.ops.object.select_all(action="DESELECT")
    traje.select_set(True)
    bpy.context.view_layer.objects.active = traje
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.mesh.separate(type="MATERIAL")
    bpy.ops.object.mode_set(mode="OBJECT")
    partes = list(bpy.context.selected_objects)
    for o in partes:
        fica = FICA.get(o.data.materials[o.data.polygons[0].material_index].name)
        if fica:
            afinar(o, fica)
    bpy.context.view_layer.objects.active = traje
    bpy.ops.object.join()
    afinar(luvas, 0.45)
    diz("a malha enxuta: %d triângulos de roupa, de %d; as luvas, %d" % (sum(len(f.vertices) - 2 for f in traje.data.polygons), antes, len(luvas.data.polygons)))


def furos(da_calca, da_tunica, G, dos_pais):
    """Em cada pose, quantos pontos da calça que a saia cobre em repouso saem mais de 2 mm por fora dela. Quem passa pela
    barra ou pelo rasgo não conta: o ponto da saia mais perto dele está na beira, e não de frente para ele."""
    def por_fora(calca_, tunica_):
        arv, fora = BVHTree.FromPolygons(tunica_.tolist(), da_tunica[1].tolist()), np.zeros(len(calca_))
        for i, q in enumerate(calca_):
            c, n, _, longe = arv.find_nearest(Vector(q))
            de_frente = (Vector(q) - c).dot(n)
            fora[i] = de_frente if abs(de_frente) > 0.8 * longe else 0
        return fora
    coberta = (por_fora(da_calca[0], da_tunica[0]) < 0) & (da_calca[0][:, 2] > da_tunica[0][:, 2].min() + 0.02)
    achados = {}
    for pose in POSES:
        achados[pose] = np.where(coberta & (por_fora(*(posar(v, q, G, dos_pais, J, pose) for v, _, q in (da_calca, da_tunica))) > 0.002))[0]
    diz("a calça fura a saia em (pontos de %d): %s" % (coberta.sum(), ", ".join("%s %d" % (k, len(x)) for k, x in achados.items())))
    return achados


def escondida(pele_, traje):
    """Que pontos da pele a roupa cobre, com folga na beira."""
    arv, n_p, e = arvore([traje], [0.0]), normais(pele_), lados(pele_)
    coberto = np.ones(len(V), bool)
    for i in range(len(V)):
        n = Vector(n_p[i])
        a = n.orthogonal().normalized()
        b = n.cross(a)
        for t in (None, *np.linspace(0, 2 * np.pi, 7)[:-1]):
            d = n if t is None else (n + (a * math.cos(t) + b * math.sin(t)) * 1.1).normalized()
            if arv.ray_cast(Vector(V[i]) + n * 0.0004, d, 0.16)[0] is None:
                coberto[i] = False
                break
    for _ in range(2):
        folga = coberto.copy()
        np.logical_and.at(folga, e[:, 0], coberto[e[:, 1]])
        np.logical_and.at(folga, e[:, 1], coberto[e[:, 0]])
        coberto = folga
    # o pé inteiro fica dentro da sapatilha: a planta encosta no chão, junto da sola, e a pele a furava
    return coberto | (V[:, 2] < J["foot_l"][2] + 0.01)


def do_pano(traje, *partes):
    """Que pontos do traje são dessas partes."""
    nomes, sao = [m.name for m in traje.data.materials], np.zeros(len(traje.data.vertices), bool)
    for f in traje.data.polygons:
        if nomes[f.material_index] in partes:
            sao[list(f.vertices)] = True
    return sao


def com_folga(coberto, e, vezes):
    """Só o que está coberto e longe da beira: cada volta tira os vizinhos de quem está descoberto."""
    for _ in range(vezes):
        folga = coberto.copy()
        np.logical_and.at(folga, e[:, 0], coberto[e[:, 1]])
        np.logical_and.at(folga, e[:, 1], coberto[e[:, 0]])
        coberto = folga
    return coberto


def debaixo_da_faixa(traje, faixa):
    """Os pontos da túnica (e do manto) que a faixa cobre, com folga na beira: quando a cintura dobra, eles furavam a faixa."""
    p, arv, q = pontos(traje), arvore([faixa], [0.0]), pontos(faixa)
    coberto, meio = np.zeros(len(p), bool), (q.min(0) + q.max(0)) / 2
    for i in np.where(do_pano(traje, "Tunica", "Manto") & (p[:, 2] > q[:, 2].min() + 0.012) & (p[:, 2] < q[:, 2].max() - 0.012) & (np.abs(p[:, 0]) < np.abs(q[:, 0]).max()))[0]:
        coberto[i] = arv.ray_cast(Vector(p[i]), Vector(unidade((p[i] - meio) * [1, 1, 0])), 0.06)[0] is not None
    return com_folga(coberto, lados(traje), 2)


def debaixo_do_manto(traje, manto_):
    """O mesmo com o que o manto cobre: a túnica, a gola e o alto da manga."""
    p, n_t, arv, coberto = pontos(traje), normais(traje), arvore([manto_], [0.0]), np.zeros(len(traje.data.vertices), bool)
    for i in np.where(do_pano(traje, "Tunica", "Vivo", "Camisa") & ~do_pano(traje, "Manto") & (p[:, 2] > Z(1.13)))[0]:
        coberto[i] = arv.find_nearest(Vector(p[i]))[3] < 0.045 and arv.ray_cast(Vector(p[i]), Vector(n_t[i]), 0.06)[0] is not None
    return com_folga(coberto, lados(traje), 4)


def tirar(o, coberto, oque):
    """Fora as faces que não se veem, para elas nunca furarem o que as cobre. Devolve os pontos que ficaram."""
    bm = bmesh.new()
    bm.from_mesh(o.data)
    antes = bm.verts.layers.int.new("antes")
    for x in bm.verts:
        x[antes] = x.index
    fora, total = [f for f in bm.faces if all(coberto[x.index] for x in f.verts)], len(bm.faces)
    bmesh.ops.delete(bm, geom=fora, context="FACES")
    ficam = np.array([x[antes] for x in bm.verts])
    bm.to_mesh(o.data)
    bm.free()
    o.data.update()
    diz("%s: %d de %d faces" % (oque, len(fora), total))
    return ficam


# ── 7. Fotos ──────────────────────────────────────────────────────────────────────────────────────────


def fotografar():
    """A roupa com os mapas e as tintas, como o material do jogo faz, em repouso e nas poses."""
    traje, pele_ = O["Traje"], O.get("Corpo")
    mapas, relevo = (bpy.data.images.load(PASTA + "T_Traje_%s.png" % n) for n in ("Mapas", "Relevo"))
    for i in (mapas, relevo):
        i.colorspace_settings.name = "Non-Color"
    if pele_:
        pele_.data.materials.clear()
        pele_.data.materials.append(bpy.data.materials.new("Luvas") if DO_CLA else material("Pele", (0.50, 0.29, 0.19), aspero=0.45))
        if DO_CLA:
            lisas(pele_)
    for nome, (cor, aspero, _) in TINTAS[TRAJE].items():
        n = No(bpy.data.materials[nome])
        t = n.novo("TexImage")
        t.image = mapas
        tom, sombra, poeira = n.novo("SeparateColor", Color=t.outputs[0]).outputs
        pano = n.nt.nodes.new("ShaderNodeVectorMath")
        pano.operation = "SCALE"
        n.por(pano.inputs[0], cor)
        n.por(pano.inputs["Scale"], n.vezes(n.vezes(tom, 2.0), n.mais(n.vezes(sombra, 0.55), 0.45)))
        mistura = n.nt.nodes.new("ShaderNodeMix")
        mistura.data_type = "RGBA"
        for i, v in ((0, n.vezes(poeira, SUJEIRA.get(nome, (0, QUANTA_POEIRA))[1])), (6, pano.outputs[0]), (7, (*SUJEIRA.get(nome, (POEIRA,))[0], 1))):
            n.por(mistura.inputs[i], v)
        t = n.novo("TexImage")
        t.image = relevo
        normal = n.novo("NormalMap", Color=t.outputs[0]).outputs[0]
        if nome not in LISAS:   # a trama
            uv = n.novo("SeparateXYZ", Vector=n.novo("TexCoord").outputs["UV"]).outputs
            x, y = (n.conta("SINE", n.vezes(uv[i], 2 * math.pi * traje["metros"] / FIO)) for i in (0, 1))
            normal = n.novo("Bump", Strength=0.5, Distance=0.0004, Height=n.vezes(x, y), Normal=normal).outputs[0]
        p = n.novo("BsdfPrincipled", Base_Color=mistura.outputs[2], Roughness=aspero, Normal=normal)
        n.por(p.inputs["Sheen Weight"], 0.0 if nome in LISAS and nome != "Luvas" else 0.22)
        n.por(p.inputs["Metallic"], METAL.get(nome, 0.0))
        n.por(p.inputs["Emission Color"], (*LUZES.get(nome, (0, 0, 0)), 1))
        n.por(p.inputs["Emission Strength"], 1.0 if nome in LUZES else 0.0)
        n.por(p.inputs["Sheen Tint"], (*(min(1, c * 2 + 0.05) for c in cor), 1))
        n.novo("OutputMaterial", Surface=p.outputs[0])
    estudio(int(PEDIDO["amostras"]))
    E = json.loads(traje["ossos"])
    juntas, base = {n: np.array(q) for n, q in zip(E["nomes"], E["juntas"])}, {}
    for o in [traje] + [pele_] * bool(pele_) + [o for o in O if tipo(o) == "Contas"]:
        base[o] = (pontos(o), pesos_de(o, E["nomes"]))
    for pose in PEDIDO["poses"].split(","):
        chao = 9.0
        for o, (v, q) in base.items():
            por_pontos(o, posar(v, q, E["nomes"], E["pais"], juntas, pose))
            chao = min(chao, pontos(o)[:, 2].min())
        for o in base:
            o.location.z = -chao
        fotos(PASTA + pose, PEDIDO["lados"].split(","))
        diz("foto: " + pose)
    for o, (v, _) in base.items():
        por_pontos(o, v)


def lisas(o):
    """As luvas são a mão do corpo pronto: o mapa dela é o da pele, e aqui só servem a cor lisa."""
    for d in o.data.uv_layers[0].data:
        d.uv = CANTO


def pesos_de(o, nomes):
    q, dos_grupos = np.zeros((len(o.data.vertices), len(nomes)), np.float32), {g.index: nomes.index(g.name) for g in o.vertex_groups}
    for x in o.data.vertices:
        for g in x.groups:
            q[x.index, dos_grupos[g.group]] = g.weight
    return q


# ── 8. A pele ─────────────────────────────────────────────────────────────────────────────────────────


def ler_imagem(arquivo, lado=None, canais=3):
    """Os números da imagem como estão no arquivo, de baixo para cima, como o mapa."""
    img = bpy.data.images.load(arquivo)
    img.colorspace_settings.name = "Non-Color"
    if lado and img.size[0] > lado:
        img.scale(lado, lado)
    a = np.empty(img.size[0] * img.size[1] * 4, np.float32)
    img.pixels.foreach_get(a)
    return a.reshape(img.size[1], img.size[0], 4)[:, :, :canais].astype(np.float64)


def linear(c):
    return np.where(c <= 0.04045, c / 12.92, ((np.maximum(c, 0) + 0.055) / 1.055) ** 2.4)


def srgb(c):
    c = np.clip(c, 0, 1)
    return np.where(c <= 0.0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - 0.055)


def no_mapa(cantos, valores, lado, folga=4):
    """Espalha no mapa os valores dos cantos de cada triângulo, com uns pontos de folga em volta para a beira não falhar."""
    pintura = np.zeros((lado, lado, valores.shape[2]))
    for beira in (folga, 0):                # primeiro a folga; o miolo dos triângulos vai por cima
        for t, x in zip(cantos * lado - 0.5, valores):
            e = np.array([t[1] - t[0], t[2] - t[0]])
            area = abs(np.linalg.det(e))
            if area < 1e-6:
                continue
            a, b = np.floor(t.min(0) - beira).astype(int).clip(0, lado - 1), np.ceil(t.max(0) + beira).astype(int).clip(0, lado - 1) + 1
            w = (np.stack(np.meshgrid(np.arange(a[0], b[0]), np.arange(a[1], b[1])), -1) - t[0]) @ np.linalg.inv(e)
            w = np.dstack([1 - w.sum(-1), w])
            dentro = w.min(-1) >= -beira / math.sqrt(area) - 1e-6
            pintura[a[1]:b[1], a[0]:b[0]][dentro] = (w @ x)[dentro]
    return pintura


def sobrancelha(ficha, cor):
    """O desenho que a Epic guarda ao lado dos pelos da sobrancelha (o quanto cada ponto está coberto vem no alfa), pintado na pele."""
    desenhos = [d for pelo in ficha["pelos"] if pelo["nome"].startswith("Eyebrows") for d in pelo["desenhos"]]
    if not desenhos:
        raise SystemExit("o %s.json não traz o desenho da sobrancelha" % MOLDE["pasta"])
    cobre = np.clip(ler_imagem(EXPORTADO + desenhos[0] + ".png", cor.shape[0], 4)[:, :, 3:] * 1.5, 0, 0.93)
    diz("sobrancelha: cobre %.1f por mil do mapa do rosto" % (cobre.mean() * 1000))
    return cor * (1 - cobre) + np.array([0.012, 0.0085, 0.0065]) * cobre


def peles(alcance=0.05):
    """As duas peles que a Epic entrega, numa cor só. A do corpo vem quase cinza, para tingir com o ganho e a base do material
    dele; e as duas se encontram num anel no pé do pescoço, onde qualquer degrau aparece: metade da diferença sai de cada lado,
    cada vez menos até sumir a 5 cm dali."""
    ficha, materiais_ = json.load(open(EXPORTADO + MOLDE["pasta"] + ".json", encoding="utf-8")), {}
    for nome, m in ficha["materiais"].items():
        materiais_.setdefault(nome.split("/")[-1].split("_shader")[0].lower(), m)

    def imagem(m, parametro):
        nome = m["texturas"][parametro]
        a = ler_imagem(EXPORTADO + nome + ".png", 2048)
        return linear(a) if ficha["texturas"][nome]["srgb"] else a
    numeros = materiais_["body"]["numeros"]
    ganho, base = (np.array([numeros[c + qual] for c in "rgb"]) / 255 for qual in ("gain", "bias"))
    cores = [imagem(materiais_["head"], "Basecolor"), np.maximum((imagem(materiais_["body"], "Basecolor") - 0.5) * ganho + base, 1e-4)]

    m = CORPO.leve
    leques = [(f[0], f[k], f[k + 1], u[0], u[k], u[k + 1]) for f, u in zip(m.faces, m.mapas) for k in range(1, len(f) - 1)]
    tri, uv = np.array([x[:3] for x in leques]), np.array([x[3:] for x in leques])
    lado_de = (uv[:, :, 0].mean(1) >= 1).astype(int)            # 0 é o rosto, 1 o corpo
    uv[:, :, 0] -= lado_de[:, None]
    onde = [dict(zip(tri[lado_de == k].ravel(), uv[lado_de == k].reshape(-1, 2))) for k in (0, 1)]
    emenda = np.array(sorted(set(onde[0]) & set(onde[1])))

    def no_anel(k):
        """A cor média em volta de cada ponto da emenda."""
        a = cores[k]
        n = a.shape[0] // 128
        a = a.reshape(128, n, 128, n, 3).mean((1, 3))
        c = (np.array([onde[k][i] for i in emenda]) * 128).astype(int).clip(0, 127)
        return a[c[:, 1], c[:, 0]]
    falta = np.log(no_anel(0) / no_anel(1))
    geral = np.median(falta, 0)
    cores[1] = cores[1] * np.exp(geral)
    longe = np.linalg.norm(m.v[:, None] - m.v[emenda][None], axis=2)
    perto = np.exp(-(longe / 0.015) ** 2) + 1e-12
    some = np.clip(1 - longe.min(1) / alcance, 0, 1)
    resto = perto @ (falta - geral) / perto.sum(1)[:, None] * (some ** 2 * (3 - 2 * some))[:, None]
    for k in (0, 1):
        q = (lado_de == k) & (longe.min(1)[tri].min(1) < alcance)
        cores[k] = cores[k] * np.exp(no_mapa(uv[q], resto[tri[q]] * (-0.5, 0.5)[k], cores[k].shape[0]))
    cores[0] = sobrancelha(ficha, cores[0])
    diz("pele: %d pontos na emenda; o corpo mudou %s vezes para chegar à cor do rosto; o que sobrava no anel ia até %.0f%%" % (
        len(emenda), np.round(np.exp(geral), 2), (np.exp(np.abs(falta - geral).max()) - 1) * 100))
    for m, cor, nome in ((materiais_["head"], cores[0], "T_%s_Rosto" % MOLDE["pasta"]), (materiais_["body"], cores[1], "T_%s_Corpo" % MOLDE["pasta"])):
        gravar(nome, srgb(cor))
        n = imagem(m, "Normal") * 2 - 1     # o terceiro número se refaz, que a compressão da Unreal joga fora; o verde sobe, como nos nossos
        gravar(nome + "_Relevo", np.dstack([n[:, :, 0], -n[:, :, 1], np.sqrt(np.clip(1 - n[:, :, 0] ** 2 - n[:, :, 1] ** 2, 0, 1))]) * 0.5 + 0.5)


# ── 9. Para a Unreal ────────────────────────────────────────────────────────────────────────────────────
OSSOS_POR_PONTO = 8


def saida():
    """Escreve a malha em partes, uma por material, em centímetros e nos eixos do Manny: X para a esquerda dele, Y para a
    frente, Z para cima. O SK_Long.bin traz, de cada parte, posições, normais e mapa (float), 8 ossos (byte) e 8 pesos
    (float) por ponto, e os triângulos (int); o SK_Long.json diz quantos são e o nome dos ossos."""
    traje, pele_ = O["Traje"], O.get("Corpo")
    E, partes = json.loads(traje["ossos"]), []
    if DO_CLA and pele_:
        lisas(pele_)
    arquivo = open(PASTA + NOME + ".bin", "wb")

    def escrever(nome, ponto, v, n, uv, q):
        """Tudo por canto de triângulo; os cantos iguais viram um ponto só, e o ponto na emenda do mapa vira dois."""
        chave = np.column_stack([ponto, np.round(uv * 1e5), np.round(n * 50)]).astype(np.int64)
        _, primeiro, qual = np.unique(chave, axis=0, return_index=True, return_inverse=True)
        q = q[primeiro]
        quais = np.argsort(-q, 1)[:, :OSSOS_POR_PONTO]
        # o Y troca de sinal e o sentido das faces fica: é a mesma conta que o importador da Unreal faz com um FBX
        v, n, tri = v[primeiro] * [100, -100, 100], unidade(n[primeiro]) * [1, -1, 1], qual.reshape(-1, 3)
        # conferido aqui, que lá não se vê: para a Unreal, a frente do triângulo é a de quem gira como o relógio. Nas pontas finas
        # do pano a normal alisada olha para o lado, e por isso uns poucos ficam de fora
        a, b, c = v[tri[:, 0]], v[tri[:, 1]], v[tri[:, 2]]
        de_frente = np.sum(np.cross(c - a, b - a) * n[tri].sum(1), 1) > 0
        if de_frente.mean() < 0.95:
            raise SystemExit("%s: só %.0f%% das faces olham para o lado da normal" % (nome, de_frente.mean() * 100))
        for a, forma in ((v, "<f4"), (n, "<f4"), ([0, 1] + uv[primeiro] * [1, -1], "<f4"), (quais, "u1"), (np.take_along_axis(q, quais, 1), "<f4"), (tri, "<i4")):
            arquivo.write(np.ascontiguousarray(a, forma).tobytes())
        partes.append({"nome": nome, "pontos": len(v), "triangulos": len(tri)})

    for o in [traje] + [o for o in O if tipo(o) == "Contas"] + [pele_] * bool(pele_):
        m = o.data
        m.calc_loop_triangles()
        cantos = np.array([t.loops[:] for t in m.loop_triangles])
        de_quem, n, uv = np.empty(len(m.loops), np.int32), np.empty(len(m.loops) * 3, np.float32), np.empty(len(m.loops) * 2, np.float32)
        m.loops.foreach_get("vertex_index", de_quem)
        m.corner_normals.foreach_get("vector", n)
        m.uv_layers[0].data.foreach_get("uv", uv)
        v, q, n, uv = pontos(o), pesos_de(o, E["nomes"]), n.reshape(-1, 3), uv.reshape(-1, 2).astype(np.float64)
        if o is pele_ and DO_CLA:
            nomes = np.array(["Luvas"] * len(cantos))
        elif o is pele_:                        # a cabeça está no primeiro quadro do mapa e o corpo no segundo, cada um com a sua pele
            quadro = np.floor(uv[cantos].mean(1)[:, 0]).astype(int)
            nomes = np.array(["PeleDoRosto", "PeleDoCorpo"])[quadro]
            uv[cantos, 0] -= quadro[:, None]
            if v[de_quem[cantos], 2].min() < J["foot_l"][2]:
                raise SystemExit("sobrou pele do pé: ela fura a sola no chute")
        else:
            nomes = np.array([e.name for e in m.materials])[[t.material_index for t in m.loop_triangles]]
        for nome in dict.fromkeys(nomes):
            c = cantos[nomes == nome].ravel()
            escrever(nome, de_quem[c], v[de_quem[c]], n[c], uv[c], q[de_quem[c]])
    if CORPO.olhos:
        c = CORPO.olhos.tri.ravel()
        olho, q = nova("Olhos", CORPO.olhos.v, CORPO.olhos.tri), np.zeros((len(c), len(E["nomes"])))
        q[:, E["nomes"].index("head")] = 1
        escrever("Olhos", c, CORPO.olhos.v[c], normais(olho)[c], CORPO.olhos.uv.reshape(-1, 2), q)
    arquivo.close()
    trama()
    if EXPORTADO:
        peles()
    json.dump({"ossos": E["nomes"], "metros": traje["metros"], "ossos_por_ponto": OSSOS_POR_PONTO, "partes": partes, "esqueleto": esqueleto(), "corpo": MOLDE["corpo"]},
              open(PASTA + NOME + ".json", "w", encoding="utf-8"), indent=1)
    diz(NOME + ": %d pontos, %d triângulos em %d partes" % (sum(x["pontos"] for x in partes), sum(x["triangulos"] for x in partes), len(partes)))


def trama(lado=256, fios=16):
    """O relevo do tafetá, que se repete no pano todo: cada fio passa por cima de um e por baixo do seguinte. A Unreal importa
    com o verde virado, como o T_Traje_Relevo."""
    x, y = np.meshgrid(np.arange(lado) / lado * fios, np.arange(lado) / lado * fios)

    def altura(x, y):
        deitado, em_pe = (np.sqrt(np.clip(1 - (2 * (c % 1) - 1) ** 2 * 0.92, 0, 1)) for c in (y, x))      # o fio é roliço
        por_cima = np.sin(np.pi * x) * np.where(np.floor(y) % 2 == 0, 1, -1), -np.sin(np.pi * y) * np.where(np.floor(x) % 2 == 0, 1, -1)
        return np.maximum(deitado + 0.55 * por_cima[0], em_pe + 0.55 * por_cima[1])
    e = 0.05
    inclina = [(altura(x + dx, y + dy) - altura(x - dx, y - dy)) / (2 * e) for dx, dy in ((e, 0), (0, e))]
    n = unidade(np.stack([-0.33 * np.clip(inclina[0], -3, 3), -0.33 * np.clip(inclina[1], -3, 3), np.ones_like(x)], 2))
    gravar("T_Trama", n * 0.5 + 0.5)


def esqueleto():
    """As juntas como a Unreal as mostra: as dos monges, as que ela deu (tirar-monges.py); as do clã, pela conta dela. As da
    malha têm de bater com elas: prova que os eixos estão certos. O ensaio dos monges fica sem: não vai para o jogo."""
    if not EXPORTADO and not DO_CLA:
        return {}
    dele = json.load(open(EXPORTADO + MOLDE["pasta"] + ".json", encoding="utf-8"))["ossos"] if EXPORTADO else CORPO.esqueleto
    longe = {n: float(np.linalg.norm(J[n] * [100, -100, 100] - dele[n]["p"])) for n in OSSOS if n in J}
    pior = max(longe, key=longe.get)
    diz("juntas contra as da Unreal: a pior é %s, a %.3f cm" % (pior, longe[pior]))
    if longe[pior] > 0.2:
        raise SystemExit("as juntas da malha não batem com as da Unreal")
    return dele


# ── A obra ────────────────────────────────────────────────────────────────────────────────────────────
FAZER = dict(calca=calca, tunica=tunica, acessorios=acessorios, malha=malha, ossos=ossos, fotos=fotografar, saida=saida)
PRECISA = dict(tunica=["calca"], acessorios=["calca", "tunica"], malha=["calca", "tunica", "acessorios"], fotos=["ossos"], saida=["ossos"],
               ossos=["calca", "tunica", "acessorios", "malha"])
if "arco" in A_MAIS:
    ossos_das_armas()
if ESCULPIDO:
    ETAPAS = [e for e in ETAPAS if e not in ("calca", "tunica", "acessorios")]
    FAZER.update(malha=esculpir, ossos=ossos_da_pedra)
    PRECISA.update(malha=[], ossos=["malha"])
for etapa in [e for e in TODAS if e in ETAPAS]:
    # cada etapa começa com a cena limpa: só o corpo e o que as anteriores guardaram
    for o in list(O):
        O.remove(o)
    for m in list(bpy.data.materials):
        bpy.data.materials.remove(m)
    if etapa in ("fotos", "saida"):
        abrir("ossos")
    else:
        pele(CORPO)
        for antes in PRECISA.get(etapa, []):
            abrir(antes)
    FAZER[etapa]()
    diz("etapa %s pronta" % etapa)

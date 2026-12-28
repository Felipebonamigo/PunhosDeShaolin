# PUNHOS DE SHAOLIN — traz o Lobo-Raiz para os nomes de osso do jogo (PC-106): o corpo, os ossos e os 13 movimentos.
#   blender -b --factory-startup -t 8 -P Tools/blender/vestir-lobo.py -- [de=<pasta do lobo novo>]
# O corpo e os movimentos vêm do Animal Variety Pack da Fab (PROTOFACTOR), com pelo, cipós e olhos nossos, já prontos numa pasta fora do repositório (o
# LEIAME.md dela diz o formato). A licença não deixa publicá-los: tudo o que sai daqui vai para Art/LoboRaiz, que o Git não leva.
#   Traje/       SK_LoboRaiz.bin e a ficha, no formato do vestir.py; SK_LoboRaiz_1 a _3, os de longe; SK_LoboRaiz*_Pelo.bin, a cor e o balanço de cada
#                ponto das mechas; e as texturas
#   ossos.json, Movimentos/   o que o Tools/lobo.py lê
# Quem monta na Unreal é o Tools/montar-pc15.py.
import json
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from alfaiate import *

PEDIDO = dict(x.split("=", 1) for x in (sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []))
DE = PEDIDO.get("de", "C:/Users/Felip/source/ferramentas/lobo-fab")
PARA = RAIZ + "/Art/LoboRaiz/"
sys.dont_write_bytecode = True
sys.path[:0] = [DE + "/ferramentas", os.path.join(RAIZ, "Tools")]
import lobo
from fab import NOMES, REF_P, REF_R, inv, mul, mundo

ADIANTE = 20.0          # cm: o corpo do pacote fica para trás; com isto a cabeça cai onde a mordida acerta e a bacia, debaixo da origem
os.makedirs(PARA + "Traje", exist_ok=True)
os.makedirs(PARA + "Movimentos", exist_ok=True)
curto = {n.replace("Wolf_-", ""): k for k, n in enumerate(NOMES)}
QUAL = {n: curto[p] for n, p in lobo.DO_PACOTE.items()}
REF, REFR = mundo(REF_P, REF_R)

# ── 1. As juntas ──────────────────────────────────────────────────────────────────────────────────────────
J = {n: np.array(REF[k], float) + ([0, ADIANTE, 0] if n != "root" else 0) for n, k in QUAL.items()}
J["spine_02"] = (J["spine_01"] + J["spine_03"]) / 2
J["spine_04"], J["spine_05"] = J["spine_03"] + (J["neck_01"] - J["spine_03"]) / 3, J["spine_03"] + (J["neck_01"] - J["spine_03"]) * 2 / 3
json.dump({n: [round(float(x), 4) for x in p] for n, p in J.items()}, open(PARA + "ossos.json", "w", encoding="utf-8"), indent=1)
lobo.JUNTAS.update({n: tuple(float(x) for x in p) for n, p in J.items()})


def gira(q, v):
    t = 2 * np.cross(q[:3], v)
    return v + q[3] * t + np.cross(q[:3], t)


# ── 2. Os movimentos: o lugar e o giro a mais de cada osso, quadro a quadro ───────────────────────────────
for nome in (*lobo.CENAS, *lobo.LACOS):
    m, quadros = json.load(open(DE + "/novo/entrega/movimentos/%s.json" % nome, encoding="utf-8")), []
    if m["ossos"] != list(NOMES):
        raise SystemExit("%s: os ossos não são os do pacote" % nome)
    for p, r in zip(m["p"], m["r"]):
        P, R = mundo(np.array(p, float), np.array(r, float))
        q = {}
        for n, k in QUAL.items():
            mais = mul(np.array(R[k], float), inv(np.array(REFR[k], float)))
            # a junta que o pacote não tem anda dura com o osso que a leva
            onde = np.array(P[k], float) + gira(mais, J[n] - REF[k] - [0, ADIANTE, 0]) + [0, ADIANTE, 0] if n != "root" else np.zeros(3)
            q[n] = [round(float(x), 5) for x in (*onde, *(mais if n != "root" else (0, 0, 0, 1)))]
        quadros.append(q)
    json.dump({"dura": m["dura"], "quadros": quadros}, open(PARA + "Movimentos/%s.json" % nome, "w", encoding="utf-8"))
    print("[LOBO] %s: %.2f s, %d quadros" % (nome, m["dura"], len(quadros)), flush=True)

# ── 3. O corpo, perto e de longe ──────────────────────────────────────────────────────────────────────────
OSSOS = [n for n in lobo.PAIS if n not in ("root", "spine_02", "spine_04", "spine_05")]
DO_JOGO = np.zeros(len(NOMES), np.uint8)
for i, n in enumerate(OSSOS):
    DO_JOGO[QUAL[n]] = i
sem_dono = [n for k, n in enumerate(NOMES) if k not in {QUAL[o] for o in OSSOS} and n not in ("root", "Wolf_")]
if sem_dono:
    raise SystemExit("ossos do pacote sem papel no jogo: %s" % sem_dono)
R = lobo.descanso(corpo_de_prova("m_med_unw").esqueleto)
for nivel_ in range(4):
    de = DE + "/novo/entrega/SK_LoboNovo_%d" % nivel_
    ficha, dados, onde, partes = json.load(open(de + ".json", encoding="utf-8")), open(de + ".bin", "rb").read(), 0, []
    sai = PARA + "Traje/SK_LoboRaiz" + ("_%d" % nivel_ if nivel_ else "")
    with open(sai + ".bin", "wb") as corpo, open(sai + "_Pelo.bin", "wb") as pelo:
        for p in ficha["partes"]:
            k, lidos = p["pontos"], {}
            for campo, tipo, largo in (("v", "<f4", 3), ("n", "<f4", 3), ("uv", "<f4", 2), ("ossos", "u1", 8), ("pesos", "<f4", 8), ("cor", "<f4", 3), ("balanco", "<f4", 1)):
                lidos[campo] = np.frombuffer(dados, tipo, k * largo, onde).reshape(k, largo)
                onde += lidos[campo].nbytes
            tri = np.frombuffer(dados, "<i4", p["triangulos"] * 3, onde).reshape(-1, 3)
            onde += tri.nbytes
            usa = lidos["ossos"][lidos["pesos"] > 0]
            if np.isin(usa, [0, 1]).any():
                raise SystemExit("%s: há ponto preso na raiz" % p["nome"])
            a, b, c = (lidos["v"][tri[:, i]] for i in range(3))
            if ((np.cross(b - a, c - a) * lidos["n"][tri].sum(1)).sum(1) < 0).mean() > 0.02:
                raise SystemExit("%s: faces do avesso" % p["nome"])
            # o jogo lê a face pelo outro lado (o vestir.py também a vira)
            for x, forma in ((lidos["v"] + np.array([0, ADIANTE, 0]), "<f4"), (lidos["n"], "<f4"), (lidos["uv"], "<f4"), (DO_JOGO[lidos["ossos"]], "u1"), (lidos["pesos"], "<f4"), (tri[:, [0, 2, 1]], "<i4")):
                corpo.write(np.ascontiguousarray(x, forma).tobytes())
            if p["nome"] == "Mecha":
                pelo.write(np.ascontiguousarray(np.column_stack([lidos["cor"], lidos["balanco"]]), "<f4").tobytes())
            partes.append({"nome": p["nome"], "pontos": k, "triangulos": p["triangulos"]})
    if onde != len(dados):
        raise SystemExit("%s: sobraram bytes" % de)
    json.dump({"ossos": OSSOS, "metros": 1.0, "ossos_por_ponto": 8, "partes": partes, "corpo": "lobo",
               "esqueleto": {n: {"pai": lobo.PAIS[n], "p": [float(x) for x in J[n]], "r": [float(x) for x in R[n]]} for n in lobo.PAIS}}, open(sai + ".json", "w", encoding="utf-8"), indent=1)
    print("[LOBO] nível %d: %d triângulos" % (nivel_, sum(p["triangulos"] for p in partes)), flush=True)

# ── 4. As texturas ────────────────────────────────────────────────────────────────────────────────────────
for de, para in (("pele", "Cor"), ("T_Wolf_Nml", "Relevo"), ("T_Wolf_OcclusionRoughnessMetallic", "Mapas"), ("brilho", "Olho"), ("fios", "Fios")):
    shutil.copyfile("%s/novo/%s.png" % (DE, de), "%sTraje/T_LoboRaiz_%s.png" % (PARA, para))
print("[LOBO] pronto.")

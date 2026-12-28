# PUNHOS DE SHAOLIN — confere os movimentos do Lobo-Raiz (PC-106): nenhuma junta salta de um quadro para o outro, nenhuma perna estica, e a pata que pisa
# anda para trás na velocidade em que o corpo vai para a frente no jogo (senão ela patina no chão).
#   python Tools/conferir-lobo.py
# Precisa de Art/LoboRaiz, que não vai ao Git (o Tools/blender/vestir-lobo.py a escreve). Rodar depois de mexer nele ou no Tools/lobo.py.
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.dont_write_bytecode = True
import lobo

if not lobo.TEM:
    raise SystemExit("Sem Art/LoboRaiz: rode antes o Tools/blender/vestir-lobo.py.")
falhas = 0


def dizer(ruim, texto):
    global falhas
    falhas += bool(ruim)
    print(("FALHA " if ruim else "ok    ") + texto)


SALTO = 18.0        # cm por quadro do jogo (1/60 s) que uma junta anda em relação à bacia; no galope, a pata que volta para a frente chega a 16
ESTICA = 1.5        # cm que um osso de perna pode mudar de comprimento
PERNAS = [(a + l, b + l) for l in ("_l", "_r") for a, b in (("lowerarm", "upperarm"), ("hand", "lowerarm"), ("calf", "thigh"), ("foot", "calf"), ("ball", "foot"))]
ABRE = {"Mordida": 20.0, "Salto": 20.0}
for nome in (*lobo.CENAS, *lobo.LACOS):
    dura = lobo.duracao(nome)
    n = max(2, round(dura * 60))
    Q = [lobo.quadro(nome, dura * k / n) for k in range(n + 1)]
    solto = [{o: lobo.soma(q[o][0], q["pelvis"][0], -1.0) for o in q} for q in Q]
    salto = max((math.dist(b[o], a[o]), o) for a, b in zip(solto, solto[1:]) for o in a if o != "root")
    estica = max((abs(math.dist(q[a][0], q[b][0]) - math.dist(lobo.JUNTAS[a], lobo.JUNTAS[b])), a) for q in Q for a, b in PERNAS)
    boca = [math.degrees(2 * math.acos(min(1.0, abs(lobo.vezes(lobo.volta(q["head"][1]), q["mandibula"][1])[3])))) for q in Q]
    emenda = max(math.dist(solto[0][o], solto[-1][o]) for o in solto[0]) if nome in lobo.LACOS else 0.0
    dizer(salto[0] > SALTO or estica[0] > ESTICA or max(boca) < ABRE.get(nome, 0.0) or max(boca) > 70 or emenda > 1.0,
          "%-9s %.2f s; maior salto %4.1f cm (%s); maior esticão %.1f cm (%s); boca até %2.0f graus%s" % (nome, dura, *salto, *estica, max(boca), "; emenda do laço %.1f cm" % emenda if nome in lobo.LACOS else ""))
# As velocidades em que o cérebro de animação toca cada passo (o BS_Idle_Walk_Run do Manny); o lobo chega a 700 (Data/Lutadores.csv), acima do 600 dele.
ESCALA, DO_JOGO = 0.9, {"Andar": (300.0, 300.0), "Correr": (600.0, 700.0)}
for nome, (de, ate) in DO_JOGO.items():
    dura, n = lobo.duracao(nome), 240
    for pata in lobo.PISA:
        P = [lobo.sola(lobo.quadro(nome, dura * k / n), pata) for k in range(n)]
        # só o miolo do apoio: quem encosta ou larga já não está carregando o peso
        v = [(P[k][1] - P[(k + 1) % n][1]) * n / dura * ESCALA for k in range(n) if P[k][2] < 1.0 and P[(k + 1) % n][1] < P[k][1]]
        media, fundo = sum(v) / max(1, len(v)), min(p[2] for p in P)
        dizer(not 0.88 * de <= media <= 1.12 * ate or len(v) < n * 0.08 or fundo < -1.5,
              "%-7s %s pisa a %4.0f cm/s em %2.0f%% do ciclo, e desce até %.1f cm; o corpo vai de %.0f a %.0f" % (nome, pata, media, 100 * len(v) / n, fundo, de, ate))
print("RESULTADO: %d falha(s)" % falhas)
sys.exit(1 if falhas else 0)

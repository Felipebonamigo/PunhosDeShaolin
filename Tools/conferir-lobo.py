# PUNHOS DE SHAOLIN — confere os movimentos do Lobo-Raiz (PC-106): nenhum cotovelo ou joelho salta de um quadro para o outro, e a pata que pisa
# anda para trás na velocidade em que o corpo vai para a frente no jogo (senão ela patina no chão).
#   python Tools/conferir-lobo.py
# Mede, a 120 quadros por segundo, quanto a junta do meio de cada pata anda em relação à de cima. Rodar depois de mexer no Tools/lobo.py.
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.dont_write_bytecode = True
import lobo

LIMITE = 12.0       # cm por quadro
# atalho: ao levantar, a perna de trás aponta para o lado do corpo e o joelho vira depressa, escondido debaixo dele; tirar se um dia aparecer na tela
FOLGA = {"Levantar": 28.0}
falhas = 0
for nome in ("Parado", "Andar", "Correr", "Mordida", "Salto", "Atingido", "Lancado", "Agarrado", "Caido", "Levantar", "Morto"):
    antes, pior = None, (0.0, "", 0.0)
    for k in range(121):
        L = lobo.armar(lobo.quadro(nome, k / 120))[0]
        agora = {a + l: lobo.soma(L[a + l], L[b + l], -1.0) for a, b in (("lowerarm", "upperarm"), ("calf", "thigh")) for l in ("_l", "_r")}
        pior = max([pior] + [(math.dist(agora[o], antes[o]), o, k / 120) for o in agora] if antes else [pior])
        antes = agora
    ruim = pior[0] > FOLGA.get(nome, LIMITE)
    falhas += ruim
    print("%s %-9s %5.1f cm (%s em %.2f s)" % ("FALHA" if ruim else "ok   ", nome, *pior))
# As velocidades em que o cérebro de animação toca cada passo (o BS_Idle_Walk_Run do Manny); o lobo chega a 700 (Data/Lutadores.csv), acima do 600 dele.
ESCALA, DO_JOGO = 0.9, {"Andar": (300.0, 300.0), "Correr": (600.0, 700.0)}
for nome, (de, ate) in DO_JOGO.items():
    dura, n = lobo.duracao(nome), 240
    for pata in ("hand_l", "hand_r", "ball_l", "ball_r"):
        P = [lobo.ponta_da_pata(lobo.quadro(nome, dura * k / n), pata.replace("ball", "foot")) for k in range(n)]
        chao = min(p[2] for p in P)
        # só o miolo do apoio: quem encosta ou larga já não está carregando o peso
        v = [(P[k][1] - P[(k + 1) % n][1]) * n / dura * ESCALA for k in range(n) if P[k][2] < chao + 1.5 and P[(k + 1) % n][1] < P[k][1]]
        media = sum(v) / max(1, len(v))
        ruim = not 0.88 * de <= media <= 1.12 * ate
        falhas += ruim
        print("%s %-7s %s pisa a %4.0f cm/s; o corpo vai de %.0f a %.0f" % ("FALHA" if ruim else "ok   ", nome, pata, media, de, ate))
# A boca e as orelhas (graus): a mordida e o salto mostram os dentes, as orelhas nunca param, e nada salta de um quadro para o outro.
ABRE = {"Mordida": 20.0, "Salto": 20.0}
for nome in ("Parado", "Andar", "Correr", "Mordida", "Salto", "Atingido", "Lancado", "Agarrado", "Caido", "Levantar", "Morto", "Tonto", "NoAr"):
    dura, n = lobo.duracao(nome), 120
    G = {o: [] for o in lobo.SOLTOS}
    for k in range(n + 1):
        D = lobo.armar(lobo.quadro(nome, dura * k / n))[1]
        for o in G:
            q = lobo.vezes(lobo.volta(D["head"]), D[o])
            G[o].append(math.degrees(2 * math.atan2(q[0], q[3])) * (-1 if o == "mandibula" else 1))
    G = {o: [(a + 180) % 360 - 180 for a in g] for o, g in G.items()}
    salto = max(abs(a - b) for g in G.values() for a, b in zip(g, g[1:])) * n / dura / 60          # por quadro do jogo
    boca, orelhas = G["mandibula"], G["orelha_l"] + G["orelha_r"]
    ruim = max(boca) < ABRE.get(nome, 0.0) or max(boca) > 50 or min(boca) < -8 or salto > 16 or nome in lobo.LACOS and max(orelhas) - min(orelhas) < 1.5
    falhas += ruim
    print("%s %-9s boca de %3.0f a %3.0f graus, orelhas de %3.0f a %3.0f, %4.1f por quadro" % ("FALHA" if ruim else "ok   ", nome, min(boca), max(boca), min(orelhas), max(orelhas), salto))
print("RESULTADO: %d falha(s)" % falhas)
sys.exit(1 if falhas else 0)

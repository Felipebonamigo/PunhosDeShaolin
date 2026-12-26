# PUNHOS DE SHAOLIN — monta as finalizações dos dois monges (depois do montar-pc11.py).
# Roda dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc12.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Animacoes/  os oito pares da Data/Finalizacoes.csv: A_/AM_Long_*, A_/AM_Shen_* e, para quem morre, A_/AM_Sombra_*
#   Efeitos/    M_Fogo_*, NS_RastroDeFogo, NS_GarraDeFogo e NS_Brasa* (Long); NS_MontanhaQueCai e M_Montanha_Rachadura (Shen)
#   Sons/       os da finalização (Tools/gerar-sons.py), SC_Ambiente e SM_Silencio
#   Interface/  a WBP_Luta ganha o nome da finalização       Lutadores/  as montagens e o silêncio nos Blueprints
# As poses são contas nossas sobre o Manny, vistas antes no Blender com os corpos vestidos (Tools/blender/ver-golpes.py).
import csv

import unreal

DO_09 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc09.py", encoding="utf-8").read()
exec(DO_09.split("import unreal\n", 1)[1].split("TEMPLO, PATIO =")[0])       # as funções do montar-pc08.py e de quem ele herda
# O que é refeito do zero: apagar o arquivo antes de a Unreal o carregar (o delete_asset dela derruba o commandlet).
for velho in ("NS_RastroDeFogo", "NS_GarraDeFogo", "NS_BrasaNaPalma", "NS_BrasaPorDentro", "NS_BrasaPelaBoca", "NS_MontanhaQueCai"):
    if os.path.exists(CONTEUDO + "Efeitos/" + velho + ".uasset"):
        os.remove(CONTEUDO + "Efeitos/" + velho + ".uasset")
FINAIS = {linha["Id"]: linha for linha in csv.DictReader(open(PASTA + "../Data/Finalizacoes.csv", encoding="utf-8")) if not linha["Lugar"]}     # as do cenário usam o agarrão e o arremesso

# ── 2. As poses (o rosto olha para +Y; a esquerda é +X; cm e segundos) ────────────────────────────────────
base = pose_de("/Rifle/MF_Rifle_Idle_ADS", 0.0)
em_pe = {**base, **pose_de("/Unarmed/MM_Idle", 0.0)}
exec(trecho("montar-pc09.py", "# ── 2. O bastão nas mãos", "# 1. De cima para baixo"))      # mãos, bastão, pés no chão e o golpe() do Shen

# Cada parte do corpo tem o seu trilho: a chave que não fala dela deixa ela seguir para a próxima que fala. Os valores:
#   bacia (lado, frente, alto)     quadril (vira, tomba, pende): graus; + é para a direita, para trás e para a esquerda
#   tronco (torce, curva, pende)   cabeca (vira, baixa, pende): graus; + é para a esquerda, para a frente e para a esquerda
#   olha: quanto o rosto volta para a frente      volta (graus, x, y): o corpo inteiro gira em volta desse ponto do chão
#   pe_e, pe_d: chao(...) ou no_ar(...)           mao_e, mao_d: peito(...), que anda com o tronco, ou alvo(...), parada no mundo
#   dedos (fecha E, garra E, fecha D, garra D): de 0 a 1                          treme: cm
DEDOS_DA_MAO = [d + n for d in ("thumb", "index", "middle", "ring", "pinky") for n in ("_01", "_02", "_03")]


def chao(x, y, aponta=0.0, alto=0.0, ponta=0.0):
    """O pé plantado, virado `aponta` graus para fora; `ponta` levanta o calcanhar, com os dedos no chão."""
    return ("chao", x, y, aponta, alto, ponta)


def no_ar(x, y, z, dedos, joelho):
    """O tornozelo no ar, os dedos do pé para `dedos` e o joelho para `joelho`."""
    return ("ar", x, y, z, *dedos, *joelho)


def peito(x, y, z, dedos, palma, cotovelo):
    return ("peito", x, y, z, *dedos, *palma, *cotovelo)


def alvo(x, y, z, dedos, palma, cotovelo):
    return ("alvo", x, y, z, *dedos, *palma, *cotovelo)


def do_pe(lado):
    """Os dois jeitos de dizer um pé viram um só: o tornozelo, para onde vão os dedos e para onde vai o joelho."""
    def ler(v):
        if v[0] == "ar":
            return v[1:]
        _, x, y, aponta, alto, ponta = v
        g = math.radians(aponta)
        fora, frente = (1 if lado == "l" else -1) * math.sin(g), math.cos(g)
        return (x, y, TORNOZELO + alto + ponta, 15.2 * fora, 15.2 * frente, -6.4 - 0.95 * ponta, fora, frente, 0.25)
    return ler


def por_o_pe(pose, lado, v):
    quadril = no_corpo(pose, "thigh_" + lado, lado)[0]
    l1, l2 = (math.sqrt(dot(p, p)) for p in (pose["calf_" + lado][0], pose["foot_" + lado][0]))
    alcance = mais(v[:3], quadril, -1.0)
    longe = max(abs(l1 - l2) + 1.0, min((l1 + l2) * 0.998, math.sqrt(dot(alcance, alcance))))
    reto = unidade(alcance)
    a = (l1 * l1 - l2 * l2 + longe * longe) / (2 * longe)
    dobra = unidade(mais(v[6:9], reto, -dot(v[6:9], reto)))
    joelho = mais(mais(quadril, reto, a), dobra, math.sqrt(max(0.0, l1 * l1 - a * a)))
    return perna(pose, lado, mais(joelho, quadril, -1.0), mais(mais(quadril, reto, longe), joelho, -1.0), v[3:6])


def da_mao(pose):
    """O lugar contado do peito vira um lugar do corpo, com a pose do tronco já pronta."""
    p, r = no_corpo(pose, "spine_05", "r")
    gira = vezes(r, ao_contrario(no_corpo(em_pe, "spine_05", "r")[1]))

    def ler(v):
        partes = [v[i:i + 3] for i in (1, 4, 7, 10)]
        if v[0] == "peito":
            partes = [girar(gira, q) for q in partes]
            partes[0] = mais(p, partes[0])
        return tuple(x for q in partes for x in q)
    return ler


def fechar_dedos(pose, lado, fecha, garra):
    """Os dedos entre abertos, punho e garra (só as pontas dobradas)."""
    for nome in DEDOS_DA_MAO:
        o, aberta = "%s_%s" % (nome, lado), em_pe["%s_%s" % (nome, lado)][1]
        punho = base[(nome.replace("index", "middle") if nome != "index_metacarpal" else nome) + "_r"][1]
        r = misturar(aberta, punho, fecha)
        pose[o] = (pose[o][0], misturar(r, misturar(aberta, punho, 0.10 if nome.endswith("1") else 0.80), garra))
    return pose


PARADO = dict(bacia=(0, 0, 90), quadril=(0, 0, 0), tronco=(0, 6, 0), cabeca=(0, 0, 0), olha=(0.85,), volta=(0, 0, 0), treme=(0,),
              pe_e=chao(15, 6, 14), pe_d=chao(-15, -4, 24), dedos=(0, 0, 0, 0),
              mao_e=peito(25, 8, -56, (0.05, 0.25, -0.97), (-0.95, 0.1, 0), (0.5, -0.8, 0)),
              mao_d=peito(-25, 8, -56, (-0.05, 0.25, -0.97), (0.95, 0.1, 0), (-0.5, -0.8, 0)))


def quadros(chaves, maos="lr", acabar=None):
    """(segundos, quadro) de uma cena de corpo inteiro. Cada chave: (segundo, ritmo até ela, {trilho: valor}). `maos` são as que
    vão para onde o trilho manda; `acabar(pose, vale)` mexe na pose antes de o corpo inteiro girar."""
    chaves = [(0.0, "reto", {**PARADO, **chaves[0][2]})] + list(chaves[1:])
    dura = chaves[-1][0]
    trilhos = {c: [(t, ritmo, v[c]) for t, ritmo, v in chaves if c in v] for c in {c for _, _, v in chaves for c in v}}

    def quadro(fracao):
        agora = fracao * dura

        def vale(campo, ler=lambda v: v):
            lista = trilhos[campo]
            i = next((k for k, chave in enumerate(lista) if agora <= chave[0] + 1e-6), len(lista))
            if i in (0, len(lista)):
                return ler(lista[max(0, i - 1)][2])
            (t0, _, a), (t1, ritmo, b) = lista[i - 1], lista[i]
            u = RITMOS[ritmo]((agora - t0) / (t1 - t0))
            return tuple(x + (y - x) * u for x, y in zip(ler(a), ler(b)))
        tremor = vale("treme")[0] * math.sin(2 * math.pi * 14 * agora)
        pose = dict(em_pe)
        (vira, tomba, pende), r = vale("quadril"), pose["pelvis"][1]
        pose["pelvis"] = (mais(vale("bacia"), (tremor, 0.5 * tremor, 0)),
                          vezes(giro((0, 0, 1), vira), vezes(giro((1, 0, 0), tomba), vezes(giro((0, 1, 0), pende), r))))
        torce, curva, pende = vale("tronco")
        pose = tronco(pose, torce, curva + tremor)
        for osso in ("spine_01", "spine_02", "spine_03"):
            pose = torcer(pose, osso, (0, 1, 0), pende / 3)
        pose = olhar(pose, vale("olha")[0])
        for eixo, graus in zip(((1, 0, 0), (0, 0, 1), (0, 1, 0)), vale("cabeca")):
            pose = torcer(torcer(pose, "neck_01", eixo, graus / 2), "head", eixo, graus / 2)
        ler = da_mao(pose)
        for lado, fecha, garra in zip("lr", vale("dedos")[::2], vale("dedos")[1::2]):
            pose = por_o_pe(pose, lado, vale("pe_" + ("e" if lado == "l" else "d"), do_pe(lado)))
            if lado in maos:
                v = vale("mao_" + ("e" if lado == "l" else "d"), ler)
                pose = mao_em(fechar_dedos(pose, lado, fecha, garra), lado, v[:3], v[3:6], v[6:9], v[9:12])
        pose = acabar(pose, vale) if acabar else pose
        graus, x, y = vale("volta")
        if graus:
            g, (p, r) = giro((0, 0, 1), graus), pose["pelvis"]
            pose["pelvis"] = (mais((x, y, 0), girar(g, mais(p, (x, y, 0), -1.0))), vezes(g, r))
        return pose
    return dura, quadro


def cena(nome, chaves, entrada=0.10, saida=0.15, segurar=False):
    return montagem("AM_" + nome, gravar("A_" + nome, *quadros(chaves)), entrada, saida, segurar)


# As mãos que se repetem: a guarda aberta do Long, as mãos caídas de quem está tonto e a mão no lugar do golpe.
GUARDA = dict(mao_e=peito(8, 42, -2, (-0.1, 0.35, 0.93), (-0.80, 0.55, 0.1), (0.55, -0.1, -0.83)),
              mao_d=peito(-6, 25, -12, (0.1, 0.35, 0.93), (0.85, 0.45, 0.1), (-0.60, -0.2, -0.78)))
FIRME_L = dict(bacia=(0, 0, 87), quadril=(8, 0, 0), tronco=(-6, 8, 0), cabeca=(0, 0, 0), pe_e=chao(14, 22, 10), pe_d=chao(-16, -20, 42), volta=(0, 0, 0))


def tonto(t, para, curva=20, baixa=24):
    """Um balanço de quem está tonto: `para` é para que lado pende (+ é a esquerda dele)."""
    return (t, "suave", dict(bacia=(3 * para, -1, 88 - abs(para)), quadril=(0, 0, 2 * para), tronco=(4 * para, curva, 7 * para), cabeca=(6 * para, baixa, 9 * para), olha=(0.0,),
                             pe_e=chao(14, 7, 14), pe_d=chao(-15, -5, 24),
                             mao_e=peito(24 + 2 * para, 14, -53, (0.05, 0.3, -0.95), (-0.9, 0.2, 0), (0.6, -0.7, 0)),
                             mao_d=peito(-24 + 2 * para, 14, -53, (-0.05, 0.3, -0.95), (0.9, 0.2, 0), (-0.6, -0.7, 0))))


# 1. Coice do Dragão: arma para o lado contrário, pisa na linha do outro e dá a volta por trás com a perna direita; o
# calcanhar chega na horizontal, da esquerda para a direita, com o corpo deitado para longe. Aos 1,0 s.
APOIO = (0.0, 26.0)     # onde o pé esquerdo pisa: o corpo gira em cima dele
coice = cena("Long_CoiceDoDragao", [
    (0.00, "reto", {**FIRME_L, **GUARDA}),
    (0.24, "suave", dict(bacia=(3, -4, 78), quadril=(-22, 0, 0), tronco=(26, 14, 0), olha=(0.9,),
                         mao_e=peito(22, 20, -14, (-0.7, 0.6, 0.3), (-0.3, -0.6, -0.7), (0.8, -0.3, -0.5)),
                         mao_d=peito(8, 34, -20, (0.8, 0.5, 0.2), (0.2, -0.3, -0.9), (-0.6, 0.1, -0.8)))),
    (0.44, "suave", dict(bacia=(0, 24, 80), quadril=(30, 0, 0), tronco=(4, 16, 0), pe_e=chao(*APOIO, -40), pe_d=chao(-16, -20, 20, 0, 10), volta=(0, *APOIO))),
    (0.72, "sai", dict(volta=(150, *APOIO), bacia=(4, 33, 88), quadril=(0, 0, 12), tronco=(-30, 12, 4), olha=(0.0,), cabeca=(-55, 4, 0),
                       pe_e=chao(*APOIO, 0, 0, 3), pe_d=no_ar(-20, 26, 52, (-0.2, 0.8, -0.5), (-0.7, 0.7, 0.2)),
                       mao_e=peito(10, 28, -4, (-0.3, 0.4, 0.86), (-0.8, 0.3, 0.2), (0.7, 0, -0.7)),
                       mao_d=peito(-20, 22, -24, (0.3, 0.8, 0.4), (0.6, -0.2, -0.7), (-0.8, -0.3, -0.5)))),
    (0.90, "reto", dict(volta=(236, *APOIO), bacia=(9, 34, 91), quadril=(0, -4, 34), tronco=(-26, 6, 10),
                        pe_d=no_ar(-56, 22, 112, (-0.2, 1, 0.1), (-0.5, 0.8, 0.3)))),
    (1.00, "reto", dict(volta=(274, *APOIO), bacia=(12, 35, 92), quadril=(0, -6, 46), tronco=(-22, 0, 14), cabeca=(-60, 0, 0), pe_e=chao(*APOIO, 0, 0, 4),
                        pe_d=no_ar(-66, 40, 148, (-0.1, 1, 0.25), (-0.3, 0.9, 0.4)),
                        mao_e=peito(20, 26, -10, (-0.3, 0.5, 0.8), (-0.8, 0.2, 0.2), (0.7, -0.2, -0.7)),
                        mao_d=peito(-46, -14, -22, (-0.8, -0.3, -0.5), (0.2, 0.3, -0.9), (-0.3, -0.8, 0.4)))),
    (1.10, "reto", dict(volta=(318, *APOIO), pe_d=no_ar(-68, 30, 136, (-0.1, 1, 0.2), (-0.3, 0.9, 0.4)), quadril=(0, -4, 40))),
    (1.30, "chega", dict(volta=(360, *APOIO), bacia=(-6, 12, 72), quadril=(24, 0, 0), tronco=(-14, 16, 0), olha=(0.9,), cabeca=(0, 0, 0), pe_e=chao(*APOIO, 5),
                         pe_d=chao(-26, -30, 55), mao_e=peito(30, 34, 6, (0.2, 0.8, 0.55), (-0.5, 0.3, -0.8), (0.8, 0, -0.6)),
                         mao_d=peito(-34, -8, 10, (-0.6, -0.3, 0.7), (0.5, 0.4, 0.6), (-0.7, -0.6, -0.2)))),
    (1.42, "suave", dict(bacia=(-6, 11, 71))),
    (1.60, "suave", dict(**GUARDA, bacia=(0, 4, 86), quadril=(8, 0, 0), tronco=(-6, 8, 0), pe_e=chao(12, 26, 10), pe_d=chao(-17, -20, 42), volta=(360, *APOIO)))])
sem_cabeca = cena("Sombra_CoiceDoDragao", [
    tonto(0.0, 1), tonto(0.45, -1), tonto(0.85, 0.3, 12, 10),
    (1.00, "suave", dict(bacia=(0, 0, 90), quadril=(0, 0, 0), tronco=(0, 5, 0), cabeca=(0, 0, 0))),
    (1.07, "chega", dict(bacia=(7, -5, 88), quadril=(0, 0, 8), tronco=(20, -4, 24), pe_d=chao(-15, -5, 24, 0, 5),
                         mao_e=peito(44, 10, -30, (0.8, 0.3, -0.5), (-0.4, 0.2, -0.9), (0.4, -0.8, 0)),
                         mao_d=peito(-46, 16, -20, (-0.8, 0.5, -0.1), (0.2, 0.5, -0.8), (-0.4, -0.8, 0)))),
    (1.20, "suave", dict(bacia=(13, -4, 80), quadril=(6, 2, 16), tronco=(14, 6, 18), pe_e=chao(19, 7, 14))),
    (1.48, "sai", dict(bacia=(47, -4, 15), quadril=(14, 8, 76), tronco=(8, 10, 4), pe_e=no_ar(6, 16, 9, (0.1, 1, -0.1), (0.1, 1, 0.5)), pe_d=no_ar(-14, -18, 15, (-0.1, 0.6, -0.7), (0, 1, 0.4)),
                       mao_e=peito(20, 30, 30, (0.1, 0.5, 0.8), (0.3, 0.6, -0.5), (0.7, 0.3, 0)),
                       mao_d=peito(-20, 34, -26, (0.5, 0.8, -0.2), (0.6, -0.4, -0.3), (-0.6, 0, -0.6)))),
    (1.53, "chega", dict(bacia=(49, -4, 17), quadril=(15, 9, 78))),
    (1.60, "sai", dict(bacia=(50, -4, 14), quadril=(16, 10, 82), tronco=(4, 14, 0)))], 0.10, 0.10, True)

# 2. Garras do Tigre: as mãos em garra descem uma de cada vez, do alto para o lado contrário, e as duas se cruzam no pescoço.
def garra_no_alto(s, z=38):
    return peito(36 * s, 2, z, (0.1 * s, 0.35, 0.93), (-0.1 * s, 0.93, -0.35), (0.85 * s, -0.4, -0.3))


def garra_na_frente(s):
    return peito(15 * s, 34, -16, (-0.25 * s, 0.85, 0.45), (-0.2 * s, 0.4, -0.9), (0.75 * s, -0.1, -0.65))


garras = cena("Long_GarrasDoTigre", [
    (0.00, "reto", {**FIRME_L, **GUARDA, "dedos": (0, 0.4, 0, 0.4)}),
    (0.34, "suave", dict(bacia=(3, -10, 74), quadril=(-18, 0, 0), tronco=(24, 6, 0), pe_e=chao(15, 24, 5), pe_d=chao(-18, -26, 45), dedos=(0, 1, 0, 1),
                         mao_e=garra_no_alto(1), mao_d=garra_na_frente(-1))),
    (0.52, "suave", dict(bacia=(3, -8, 76), tronco=(28, 2, 0), mao_e=garra_no_alto(1, 44))),
    (0.70, "sai", dict(bacia=(2, 33, 76), quadril=(8, 0, 0), tronco=(-16, 16, 0), pe_e=chao(15, 56, 5), pe_d=chao(-18, -26, 40, 0, 6),
                       mao_e=alvo(19, 95, 141, (-0.2, 0.75, -0.62), (-0.4, -0.45, -0.8), (0.7, -0.3, 0.5)))),
    (0.82, "chega", dict(bacia=(-2, 34, 70), quadril=(20, 0, 0), tronco=(-34, 24, -6), mao_e=alvo(-16, 66, 80, (-0.7, 0.45, -0.55), (-0.6, -0.6, 0.1), (0.7, -0.3, 0.3)),
                         mao_d=garra_no_alto(-1, 30))),
    (1.10, "suave", dict(bacia=(-4, 27, 75), quadril=(22, 0, 0), tronco=(-32, 4, 0), mao_e=garra_na_frente(1), mao_d=garra_no_alto(-1, 44), pe_d=chao(-18, -20, 45))),
    (1.30, "sai", dict(bacia=(-2, 35, 76), quadril=(-6, 0, 0), tronco=(18, 16, 0), pe_d=chao(-18, -20, 35, 0, 7),
                       mao_d=alvo(-19, 95, 141, (0.2, 0.75, -0.62), (0.4, -0.45, -0.8), (-0.7, -0.3, 0.5)))),
    (1.42, "chega", dict(bacia=(3, 34, 70), quadril=(-20, 0, 0), tronco=(34, 24, 6), mao_d=alvo(16, 66, 80, (0.7, 0.45, -0.55), (0.6, -0.6, 0.1), (-0.7, -0.3, 0.3)))),
    (1.68, "suave", dict(bacia=(0, 20, 72), quadril=(0, 0, 0), tronco=(0, 18, 0), pe_d=chao(-18, -20, 40),
                         mao_e=peito(-17, 27, 6, (-0.6, 0.35, 0.72), (0.3, 0.9, -0.2), (0.75, 0.2, -0.6)),
                         mao_d=peito(17, 33, 2, (0.6, 0.35, 0.72), (-0.3, 0.9, -0.2), (-0.75, 0.2, -0.6)))),
    (1.76, "suave", dict(bacia=(0, 18, 71), tronco=(0, 22, 0))),
    (1.90, "sai", dict(bacia=(0, 38, 80), tronco=(0, 8, 0), pe_d=chao(-18, -20, 35, 0, 8),
                       mao_e=alvo(1, 92, 146, (0.35, 0.9, 0.25), (0.8, -0.4, 0.3), (0.8, -0.1, -0.5)),
                       mao_d=alvo(-1, 90, 143, (-0.35, 0.9, 0.25), (-0.8, -0.4, 0.3), (-0.8, -0.1, -0.5)))),
    (2.02, "chega", dict(bacia=(0, 38, 78), tronco=(0, -10, 0), mao_e=peito(58, 18, 10, (0.85, 0.3, 0.4), (-0.2, 0.9, -0.3), (0.5, -0.7, -0.4)),
                         mao_d=peito(-58, 18, 10, (-0.85, 0.3, 0.4), (0.2, 0.9, -0.3), (-0.5, -0.7, -0.4)))),
    (2.30, "suave", dict(bacia=(0, 36, 77), tronco=(0, -6, 0), pe_e=chao(15, 56, 5), pe_d=chao(-18, -20, 38), dedos=(0, 1, 0, 1), mao_e=peito(54, 20, 4, (0.8, 0.35, 0.4), (-0.2, 0.9, -0.3), (0.5, -0.7, -0.4)),
                         mao_d=peito(-54, 20, 4, (-0.8, 0.35, 0.4), (0.2, 0.9, -0.3), (-0.5, -0.7, -0.4)))),
    (2.80, "suave", {**FIRME_L, **GUARDA, "dedos": (0, 0.2, 0, 0.2)})])
em_pedacos = cena("Sombra_GarrasDoTigre", [
    tonto(0.0, -1), tonto(0.42, 1), (0.70, "suave", dict(bacia=(0, 0, 90), quadril=(0, 0, 0), tronco=(0, 5, 0), cabeca=(0, 8, 0))),
    (0.80, "chega", dict(bacia=(-5, -9, 85), quadril=(10, 0, -4), tronco=(-24, 12, -18), cabeca=(-14, 14, -10), pe_d=chao(-17, -14, 30, 0, 4),
                         mao_e=peito(40, 10, -34, (0.7, 0.3, -0.6), (-0.6, 0.2, -0.7), (0.5, -0.8, 0)))),
    (1.08, "suave", dict(bacia=(0, -4, 86), quadril=(4, 0, 0), tronco=(-10, 22, -6), cabeca=(-10, 20, -8), mao_e=peito(-13, 20, -6, (-0.8, 0.2, 0.3), (-0.3, -0.9, -0.2), (0.6, 0.2, -0.7)))),
    (1.30, "suave", dict(bacia=(0, 0, 89), quadril=(0, 0, 0), tronco=(0, 6, 0), cabeca=(0, 4, 0))),
    (1.40, "chega", dict(bacia=(5, -11, 85), quadril=(-10, 0, 4), tronco=(24, 10, 18), cabeca=(14, 10, 10), pe_e=chao(17, -10, 20, 0, 4), pe_d=chao(-16, -8, 26))),
    (1.62, "suave", dict(bacia=(0, -8, 84), quadril=(0, 0, 0), tronco=(4, -8, 4), cabeca=(4, -26, 4), pe_e=chao(16, -2, 18))),
    (1.90, "suave", dict(bacia=(0, -2, 88), tronco=(0, 2, 0), cabeca=(0, -4, 0))),
    (1.98, "chega", dict(bacia=(0, -13, 85), quadril=(0, 6, 0), tronco=(0, -16, 0), pe_e=chao(16, -2, 18, 0, 3), pe_d=chao(-16, -8, 26, 0, 3))),
    (2.12, "suave", dict(bacia=(-2, -12, 80), quadril=(0, 2, -2), tronco=(-4, 4, -4))),
    (2.40, "sai", dict(bacia=(-4, -6, 50), quadril=(0, -4, -4), tronco=(-6, 20, -8), pe_e=no_ar(17, -42, 14, (0.1, -0.5, -0.9), (0.1, 1, -0.2)), pe_d=no_ar(-17, -46, 14, (-0.1, -0.5, -0.9), (-0.1, 1, -0.2)))),
    (2.48, "suave", dict(bacia=(-7, -6, 48), quadril=(0, -4, -10), tronco=(-6, 24, -12))),
    (2.72, "sai", dict(bacia=(-40, -8, 17), quadril=(-10, -6, -78), tronco=(-8, 16, -4), pe_e=no_ar(20, -24, 22, (0.4, -0.8, -0.3), (0.3, 1, 0.5)), pe_d=no_ar(12, -36, 9, (0.3, -0.8, -0.3), (0.2, 1, 0.5)),
                       mao_e=peito(14, 34, -30, (-0.4, 0.85, -0.1), (-0.6, -0.4, -0.3), (0.6, 0, -0.6)), mao_d=peito(-2, 36, -20, (0.2, 0.9, 0), (0.5, 0, -0.5), (-0.4, 0.4, 0)))),
    (2.80, "chega", dict(bacia=(-42, -8, 15), quadril=(-12, -6, -84)))], 0.10, 0.10, True)

# 3. Raiz Arrancada: um chute baixo de cada lado, na altura do joelho, e o calcanhar que sobe e desce na nuca.
raiz = cena("Long_RaizArrancada", [
    (0.00, "reto", {**FIRME_L, **GUARDA}),
    (0.22, "suave", dict(bacia=(-6, 6, 82), quadril=(-24, 0, 0), tronco=(16, 10, 0), pe_e=chao(18, 0, 30), pe_d=chao(-10, 20, 30),
                         mao_e=peito(26, 24, -6, (0.1, 0.5, 0.85), (-0.9, 0.3, 0), (0.7, -0.4, -0.6)))),
    (0.44, "suave", dict(bacia=(-8, 20, 82), quadril=(-10, 0, 0), tronco=(22, 8, 6), pe_d=chao(-10, 26, 50), pe_e=no_ar(42, -14, 38, (0.4, 0.3, -0.85), (0.8, 0.6, 0)),
                         mao_d=peito(-20, 30, 4, (0.1, 0.4, 0.9), (0.7, 0.6, 0), (-0.8, 0, -0.5)))),
    (0.60, "sai", dict(bacia=(-7, 27, 82), quadril=(34, 6, -10), tronco=(4, 6, 10), pe_e=no_ar(19, 92, 47, (-0.55, 0.75, 0.1), (0.35, 0.6, 0.7)), pe_d=chao(-10, 26, 62, 0, 2),
                       mao_e=peito(44, -10, -30, (0.5, -0.4, -0.75), (-0.5, 0.3, -0.7), (0.4, -0.8, 0.2)))),
    (0.70, "chega", dict(bacia=(-7, 27, 82), quadril=(46, 6, -10), pe_e=no_ar(-18, 84, 50, (-0.8, 0.5, 0.1), (0, 0.7, 0.7)))),
    (0.84, "suave", dict(bacia=(6, 24, 82), quadril=(20, 0, 0), tronco=(-20, 8, -4), pe_e=chao(10, 28, 50), pe_d=no_ar(-34, -16, 30, (-0.2, 0.5, -0.8), (-0.6, 0.8, 0)),
                         mao_e=peito(18, 32, 4, (-0.1, 0.4, 0.9), (-0.7, 0.6, 0), (0.8, 0, -0.5)), mao_d=peito(-30, 16, -8, (-0.1, 0.5, 0.85), (0.9, 0.3, 0), (-0.7, -0.4, -0.6)))),
    (1.00, "sai", dict(bacia=(7, 27, 82), quadril=(-34, 6, 10), tronco=(-4, 6, -10), pe_d=no_ar(-20, 82, 42, (0.55, 0.75, 0.1), (-0.35, 0.6, 0.7)), pe_e=chao(10, 28, 62, 0, 2),
                       mao_d=peito(-44, -10, -30, (-0.5, -0.4, -0.75), (0.5, 0.3, -0.7), (-0.4, -0.8, 0.2)))),
    (1.10, "chega", dict(quadril=(-46, 6, 10), pe_d=no_ar(18, 76, 46, (0.8, 0.5, 0.1), (0, 0.7, 0.7)))),
    (1.24, "suave", dict(bacia=(5, 4, 84), quadril=(-6, 0, 0), tronco=(0, 10, 0), pe_e=chao(8, 4, 20), pe_d=chao(-14, -26, 30, 0, 8), **GUARDA)),
    (1.45, "chega", dict(bacia=(6, -4, 92), quadril=(-8, 22, 6), tronco=(0, 10, 0), pe_e=chao(8, 4, 35, 0, 4), pe_d=no_ar(-6, 56, 158, (0.05, -0.35, 0.94), (-0.25, 0.3, 0.9)),
                         mao_e=peito(34, 10, -22, (0.6, 0.4, -0.6), (-0.6, 0.2, -0.7), (0.4, -0.8, 0)), mao_d=peito(-40, 4, -24, (-0.6, 0.3, -0.7), (0.6, 0.2, -0.7), (-0.4, -0.8, 0)))),
    (1.60, "sai", dict(bacia=(5, 4, 82), quadril=(-6, 2, 4), tronco=(0, 22, 0), pe_e=chao(8, 4, 30), pe_d=no_ar(4, 80, 64, (0.05, 0.85, 0.5), (-0.2, 0.6, 0.75)))),
    (1.70, "chega", dict(bacia=(3, 16, 74), quadril=(-4, 0, 0), tronco=(0, 28, 0), pe_d=no_ar(-3, 66, 33, (0.02, 0.97, -0.25), (-0.15, 0.7, 0.7)), mao_e=peito(26, 26, -30, (0.2, 0.7, -0.6), (-0.6, 0, -0.8), (0.7, -0.5, -0.2)),
                         mao_d=peito(-30, 10, -26, (-0.3, 0.5, -0.8), (0.7, 0.2, -0.7), (-0.6, -0.7, 0)))),
    (1.92, "suave", dict(bacia=(2, 14, 77), tronco=(0, 16, 0), pe_d=no_ar(-3, 66, 32, (0.02, 0.97, -0.25), (-0.15, 0.7, 0.7)), pe_e=chao(12, -4, 35))),
    (2.20, "suave", {**FIRME_L, **GUARDA, "pe_e": chao(14, 2, 14), "pe_d": chao(-16, -20, 42)})])
sem_raiz = cena("Sombra_RaizArrancada", [
    tonto(0.0, 1), tonto(0.38, -1), (0.60, "suave", dict(bacia=(0, 0, 88), quadril=(0, 0, 0), tronco=(0, 14, 0), cabeca=(0, 14, 0), pe_e=chao(13, 4, 14), pe_d=chao(-13, 0, 16))),
    (0.68, "chega", dict(bacia=(-3, -2, 80), quadril=(6, 0, -10), tronco=(-6, 20, 8), cabeca=(0, 4, 6), mao_e=peito(46, 14, -10, (0.8, 0.4, 0.2), (-0.1, 0.4, -0.9), (0.4, -0.8, -0.2)),
                         mao_d=peito(-44, 18, -16, (-0.8, 0.4, 0.1), (0.1, 0.4, -0.9), (-0.4, -0.8, -0.2)))),
    (0.86, "suave", dict(bacia=(2, -14, 72), quadril=(4, 0, -14), tronco=(-4, 26, 14), cabeca=(0, 12, 8), mao_d=peito(-34, 26, -46, (-0.4, 0.4, -0.8), (0.3, 0.2, -0.9), (-0.6, -0.7, 0)))),
    (1.00, "reto", dict(bacia=(3, -15, 71), quadril=(4, 0, -10), tronco=(-2, 24, 10))),
    (1.24, "sai", dict(bacia=(0, -4, 14), quadril=(0, 0, 0), tronco=(0, 16, 0), cabeca=(0, 0, 0), pe_e=chao(13, 4, 14), pe_d=chao(-13, 0, 16),
                       mao_e=peito(38, 24, -22, (0.6, 0.5, -0.5), (-0.2, 0.3, -0.9), (0.5, -0.7, 0)), mao_d=peito(-38, 24, -22, (-0.6, 0.5, -0.5), (0.2, 0.3, -0.9), (-0.5, -0.7, 0)))),
    (1.32, "chega", dict(bacia=(0, -4, 17), tronco=(0, 32, 0), cabeca=(0, 24, 0), mao_e=alvo(26, 34, 5, (0.3, 0.9, -0.1), (0, 0.1, -1), (0.8, -0.5, 0.2)), mao_d=alvo(-26, 34, 5, (-0.3, 0.9, -0.1), (0, 0.1, -1), (-0.8, -0.5, 0.2)))),
    (1.42, "suave", dict(bacia=(0, -4, 14))),
    (1.60, "suave", dict(tronco=(3, 22, 3), cabeca=(4, 26, 4), quadril=(0, 0, 0))),
    (1.68, "chega", dict(bacia=(0, -4, 13), quadril=(0, -40, 0), tronco=(4, 44, 4), mao_e=alvo(36, 44, 5, (0.6, 0.8, -0.05), (0, 0.1, -1), (0.8, -0.2, 0.5)), mao_d=alvo(-36, 44, 5, (-0.6, 0.8, -0.05), (0, 0.1, -1), (-0.8, -0.2, 0.5)))),
    (1.80, "sai", dict(bacia=(0, -8, 13), quadril=(4, -74, 0), tronco=(4, 16, 4), mao_e=alvo(46, 40, 5, (0.8, 0.6, 0), (0, 0.1, -1), (0.6, -0.6, 0.5)), mao_d=alvo(-44, 46, 5, (-0.8, 0.6, 0), (0, 0.1, -1), (-0.6, -0.6, 0.5)))),
    (2.20, "suave", dict(bacia=(0, -8, 12.5), quadril=(5, -76, 0)))], 0.10, 0.10, True)

# 4. Brasa Interior: a palma recua na cintura, entra no peito e fica: o outro se abre inteiro em volta dela, cai de joelhos e tomba.
brasa = cena("Long_BrasaInterior", [
    (0.00, "reto", {**FIRME_L, **GUARDA}),
    (0.36, "suave", dict(bacia=(-3, -12, 77), quadril=(22, 0, 0), tronco=(-30, 4, 0), pe_e=chao(14, 26, 6), pe_d=chao(-17, -24, 50),
                         mao_e=alvo(9, 62, 134, (-0.1, 0.35, 0.93), (-0.1, 0.93, -0.35), (0.7, 0, -0.7)), mao_d=peito(-27, 4, -40, (-0.1, 0.98, 0.1), (0.2, -0.1, 0.97), (-0.4, -0.9, -0.1)))),
    (0.50, "suave", dict(bacia=(-3, -15, 76), tronco=(-34, 4, 0))),
    (0.62, "sai", dict(bacia=(0, 27, 78), quadril=(-22, 0, 0), tronco=(20, 12, 0), pe_e=chao(14, 50, 5), pe_d=chao(-18, -24, 40, 0, 5),
                       mao_e=peito(20, 18, -22, (-0.3, 0.6, 0.7), (-0.7, -0.3, 0.5), (0.7, -0.6, -0.4)), mao_d=alvo(0, 82, 129, (0.05, 0.3, 0.95), (0, 0.95, -0.3), (-0.6, -0.3, -0.7)))),
    (0.80, "suave", dict(bacia=(0, 31, 77), tronco=(22, 13, 0), treme=(0.2,), mao_e=alvo(3, 60, 122, (-0.7, 0.5, 0.4), (0.1, 0.5, -0.85), (0.8, -0.2, -0.5)),
                         mao_d=alvo(0, 86, 130, (0.05, 0.3, 0.95), (0, 0.95, -0.3), (-0.6, -0.3, -0.7)))),
    (1.12, "suave", dict(bacia=(0, 29, 76), tronco=(20, 12, 0), treme=(0.5,), mao_d=alvo(0, 85, 131, (0.05, 0.3, 0.95), (0, 0.95, -0.3), (-0.6, -0.3, -0.7)))),
    (1.20, "sai", dict(bacia=(0, 36, 76), quadril=(-26, 0, 0), tronco=(26, 15, 0), treme=(0,), mao_d=alvo(0, 92, 132, (0.05, 0.3, 0.95), (0, 0.95, -0.3), (-0.6, -0.3, -0.7)),
                       mao_e=alvo(3, 66, 124, (-0.7, 0.5, 0.4), (0.1, 0.5, -0.85), (0.8, -0.2, -0.5)))),
    (1.40, "chega", dict(bacia=(0, 35, 76))),
    (1.72, "suave", dict(bacia=(0, 2, 84), quadril=(0, 0, 0), tronco=(0, 4, 0), pe_e=chao(15, 14, 14), pe_d=chao(-16, -14, 32),
                         mao_e=peito(26, 30, 8, (-0.5, 0.75, 0.4), (-0.3, 0.2, -0.93), (0.8, -0.2, -0.5)), mao_d=peito(-26, 30, 8, (0.5, 0.75, 0.4), (0.3, 0.2, -0.93), (-0.8, -0.2, -0.5)))),
    (2.20, "suave", dict(bacia=(0, 0, 92), tronco=(0, 3, 0), cabeca=(0, 8, 0), pe_e=chao(14, 6, 14), pe_d=chao(-14, -4, 18),
                         mao_e=peito(9, 25, -36, (-0.85, 0.5, 0), (0, 0.05, -1), (0.9, -0.3, -0.2)), mao_d=peito(-9, 27, -36, (0.85, 0.5, 0), (0, 0.05, -1), (-0.9, -0.3, -0.2)))),
    (2.60, "suave", {**FIRME_L, **GUARDA})])
em_brasa = cena("Sombra_BrasaInterior", [
    tonto(0.0, -1), tonto(0.40, 1), (0.62, "suave", dict(bacia=(0, 0, 89), quadril=(0, 0, 0), tronco=(0, 8, 0), cabeca=(0, 12, 0))),
    (0.72, "chega", dict(bacia=(0, -8, 88), tronco=(0, 16, 0), cabeca=(0, 20, 0), mao_e=peito(28, 34, -14, (0.1, 0.9, 0.2), (-0.4, 0.2, -0.9), (0.7, -0.4, -0.4)),
                         mao_d=peito(-28, 34, -14, (-0.1, 0.9, 0.2), (0.4, 0.2, -0.9), (-0.7, -0.4, -0.4)), pe_e=chao(14, 7, 14, 0, 3), pe_d=chao(-15, -8, 24, 0, 3))),
    (1.12, "suave", dict(bacia=(0, 1, 93), quadril=(0, 4, 0), tronco=(0, -20, 0), cabeca=(0, -34, 0), treme=(0.9,), pe_e=chao(14, 7, 14, 0, 8), pe_d=chao(-15, -8, 24, 0, 8), dedos=(0, 0.9, 0, 0.9),
                         mao_e=peito(52, -2, -6, (0.75, 0.1, 0.6), (-0.2, 0.9, 0), (0.4, -0.8, -0.4)), mao_d=peito(-52, -2, -6, (-0.75, 0.1, 0.6), (0.2, 0.9, 0), (-0.4, -0.8, -0.4)))),
    (1.24, "chega", dict(bacia=(0, 0, 95), quadril=(0, 8, 0), tronco=(0, -28, 0), cabeca=(0, -40, 0), treme=(1.4,), pe_e=chao(14, 7, 14, 0, 10), pe_d=chao(-15, -8, 24, 0, 10))),
    (1.52, "suave", dict(bacia=(0, -12, 88), quadril=(0, 2, 0), tronco=(0, -10, 0), cabeca=(0, -14, 0), treme=(0.3,), pe_e=chao(14, 4, 14), pe_d=chao(-15, -8, 24), dedos=(0, 0.4, 0, 0.4),
                         mao_e=peito(30, 12, -46, (0.2, 0.3, -0.9), (-0.8, 0.3, 0), (0.6, -0.7, 0)), mao_d=peito(-30, 12, -46, (-0.2, 0.3, -0.9), (0.8, 0.3, 0), (-0.6, -0.7, 0)))),
    (1.84, "sai", dict(bacia=(0, -4, 50), quadril=(0, -2, 0), tronco=(0, 16, 0), cabeca=(0, 26, 0), treme=(0,), pe_e=no_ar(15, -42, 14, (0.1, -0.5, -0.9), (0.1, 1, -0.2)), pe_d=no_ar(-15, -44, 14, (-0.1, -0.5, -0.9), (-0.1, 1, -0.2)),
                       mao_e=peito(25, 12, -54, (0.05, 0.3, -0.95), (-0.9, 0.2, 0), (0.6, -0.7, 0)), mao_d=peito(-25, 12, -54, (-0.05, 0.3, -0.95), (0.9, 0.2, 0), (-0.6, -0.7, 0)))),
    (2.06, "suave", dict(bacia=(3, -4, 47), quadril=(0, -4, 6), tronco=(4, 26, 8), cabeca=(4, 34, 6))),
    (2.36, "sai", dict(bacia=(38, -4, 17), quadril=(10, -6, 76), tronco=(6, 24, 4), cabeca=(4, 20, 14), pe_e=no_ar(-14, -34, 9, (-0.3, -0.8, -0.3), (-0.2, 1, 0.5)), pe_d=no_ar(-22, -22, 22, (-0.4, -0.8, -0.3), (-0.3, 1, 0.5)),
                       mao_e=peito(16, 34, -20, (-0.2, 0.9, 0), (-0.5, 0, -0.5), (0.6, 0.2, 0)), mao_d=peito(-10, 34, -30, (0.4, 0.85, -0.1), (0.6, -0.4, -0.3), (-0.6, 0, -0.6)))),
    (2.44, "chega", dict(bacia=(40, -4, 15), quadril=(12, -6, 82))),
    (2.60, "suave", dict(bacia=(40, -4, 15)))], 0.10, 0.10, True)

# 5. Golpe do Pilão: o pé do bastão entra na barriga, o outro se dobra, e o bastão sobe inteiro e desce de uma vez até o chão.
# As chaves são as do golpe() do montar-pc09.py: (segundo, corpo, onde a direita pega, para onde vai a ponta, a esquerda, ritmo).
pilao = golpe("GolpeDoPilao", [
    (0.00, corpo(-18, 6, **FIRME), (-24, 20, 100), (0.16, 0.30, 0.94), 46, "reto"),
    (0.10, corpo(-26, 8, (0, -6, 84), (17, 26, 12), (-18, -26, 45)), (-26, 6, 112), (0.10, -0.75, 0.65), 42, "suave"),
    (0.18, corpo(22, 16, (0, 12, 80), (16, 44, 6), (-18, -30, 40)), (-12, 44, 112), (0.04, -0.93, 0.36), 38, "sai"),
    (0.28, corpo(20, 14, (0, 12, 81), (16, 44, 6), (-18, -30, 40)), (-13, 40, 112), (0.04, -0.93, 0.36), 38, "chega"),
    (0.50, corpo(-4, -4, (0, -6, 90), (16, 36, 8), (-18, -26, 42)), (-14, 18, 158), (0.00, -0.60, 0.80), 34, "suave"),
    (0.78, corpo(-4, -18, (0, -8, 95), (16, 34, 8), (-18, -24, 42)), (-10, 0, 190), (-0.02, -0.92, 0.38), 32, "chega"),
    (0.86, corpo(-4, -20, (0, -8, 95), (16, 34, 8), (-18, -24, 42)), (-10, -2, 190), (-0.02, -0.95, 0.30), 32, "suave"),
    (1.00, corpo(6, 26, (0, 4, 80), (17, 44, 6), (-19, -30, 40)), (-4, 34, 117), (0.22, 0.97, -0.08), 34, "sai"),
    (1.06, corpo(8, 44, (0, 6, 62), (18, 46, 8), (-22, -32, 45)), (-6, 42, 58), (0.12, 0.91, -0.40), 34, "reto"),
    (1.12, corpo(8, 42, (0, 6, 64), (18, 46, 8), (-22, -32, 45)), (-6, 42, 63), (0.12, 0.90, -0.42), 34, "chega"),
    (1.36, corpo(6, 38, (0, 4, 66), (18, 46, 8), (-22, -32, 45)), (-7, 40, 64), (0.12, 0.90, -0.42), 34, "suave"),
    (1.60, *NA_GUARDA, "suave")], 0.15, entrada=0.08)
NA_BARRIGA = dict(mao_e=alvo(9, 14, 101, (-0.8, 0.3, 0.1), (0.1, -1, 0), (0.8, 0.2, -0.6)), mao_d=alvo(-9, 15, 98, (0.8, 0.3, 0.1), (-0.1, -1, 0), (-0.8, 0.2, -0.6)))
socado = cena("Sombra_GolpeDoPilao", [
    tonto(0.0, 1), (0.17, "suave", dict(bacia=(1, 0, 88), tronco=(0, 16, 2), cabeca=(0, 14, 2))),
    (0.25, "chega", dict(bacia=(0, -16, 84), quadril=(0, -8, 0), tronco=(0, 46, 0), cabeca=(0, 10, 0), pe_e=chao(15, -2, 14, 0, 2), pe_d=chao(-16, -16, 24, 0, 2),
                         **NA_BARRIGA)),
    (0.60, "suave", dict(bacia=(0, -18, 78), tronco=(4, 44, 3), cabeca=(4, 20, 3), pe_e=chao(15, -4, 14), pe_d=chao(-16, -20, 24))),
    (1.00, "suave", dict(bacia=(0, -20, 82), quadril=(0, -4, 0), tronco=(0, 34, 0), cabeca=(0, 16, 0), pe_e=chao(15, -4, 14), pe_d=chao(-16, -20, 24), **NA_BARRIGA)),
    (1.10, "reto", dict(bacia=(0, -30, 26), quadril=(0, -62, 0), tronco=(0, 20, 0), pe_e=no_ar(24, -100, 13, (0.2, -0.5, -0.8), (0.9, 0.3, 0.1)), pe_d=no_ar(-26, -102, 13, (-0.2, -0.5, -0.8), (-0.9, 0.3, 0.1)),
                        mao_e=peito(38, 18, -6, (0.7, 0.4, 0.4), (-0.1, 0.9, -0.3), (0.8, -0.3, -0.3)), mao_d=peito(-38, 18, -6, (-0.7, 0.4, 0.4), (0.1, 0.9, -0.3), (-0.8, -0.3, -0.3)))),
    (1.15, "sai", dict(bacia=(0, -32, 13), quadril=(0, -86, 0), tronco=(0, 4, 0), pe_e=no_ar(18, -112, 11, (0.2, -0.75, -0.6), (0.9, 0, -0.3)), pe_d=no_ar(-20, -114, 11, (-0.2, -0.75, -0.6), (-0.9, 0, -0.3)))),
    (1.22, "chega", dict(bacia=(0, -32, 18), quadril=(0, -84, 0), tronco=(0, 0, 0), pe_e=no_ar(20, -112, 17, (0.2, -0.75, -0.6), (0.9, 0, -0.3)))),
    (1.30, "sai", dict(bacia=(0, -32, 13), quadril=(0, -87, 0), tronco=(2, 3, 0), pe_e=no_ar(20, -112, 11, (0.2, -0.75, -0.6), (0.9, 0, -0.3)))),
    (1.60, "suave", dict(tronco=(3, 3, 0), mao_e=peito(38, 13, -6, (0.7, 0.4, 0.4), (-0.1, 0.9, -0.3), (0.8, -0.3, -0.3))))], 0.08, 0.10, True)

# 6. Moinho de Bambu: o bastão gira ao lado do corpo, desce num ombro, cruza e desce no outro; a volta inteira acaba no pescoço.
PERTO = dict(bacia=(0, 6, 84), esq=(17, 34, 10), dir_=(-18, -24, 45))
moinho = golpe("MoinhoDeBambu", [
    (0.00, *NA_GUARDA, "reto"),
    (0.16, corpo(-24, 0, **FIRME), (-24, 26, 118), (-0.25, -0.10, 0.96), 26, "suave"),
    (0.28, corpo(-30, 2, **FIRME), (-28, 22, 112), (-0.30, -0.92, 0.25), 22, "reto"),
    (0.38, corpo(-28, 6, **FIRME), (-30, 26, 124), (-0.26, -0.45, -0.85), 20, "reto"),
    (0.48, corpo(-20, 8, **FIRME), (-28, 32, 116), (-0.20, 0.75, -0.63), 22, "reto"),
    (0.58, corpo(-20, 2, **FIRME), (-24, 32, 120), (-0.16, 0.70, 0.70), 24, "reto"),
    (0.68, corpo(-26, -8, **PERTO), (-22, 22, 134), (-0.10, -0.45, 0.89), 26, "reto"),
    (0.80, corpo(-2, 12, **PERTO), (-15, 42, 122), (-0.05, 0.99, 0.13), 30, "sai"),
    (0.90, corpo(18, 20, **PERTO), (-6, 44, 118), (0.16, 0.66, -0.73), 30, "reto"),
    (0.99, corpo(32, 10, **PERTO), (8, 32, 124), (0.42, -0.62, -0.66), 26, "reto"),
    (1.08, corpo(34, -4, **PERTO), (8, 24, 128), (0.36, -0.55, 0.75), 26, "reto"),
    (1.20, corpo(8, 12, **PERTO), (8, 42, 124), (0.17, 0.98, 0.10), 30, "sai"),
    (1.31, corpo(-20, 18, **PERTO), (-10, 42, 118), (-0.30, 0.62, -0.72), 30, "reto"),
    (1.46, corpo(-40, 10, (0, 2, 78), (17, 30, 14), (-20, -22, 50)), (-30, 18, 104), (-0.95, -0.24, -0.18), 28, "chega"),
    (1.62, corpo(-42, 8, (0, 4, 76), (17, 30, 14), (-20, -22, 50)), (-30, 20, 110), (-0.97, 0.05, 0.02), 28, "suave"),
    (1.90, corpo(4, 8, (0, 10, 82), (17, 36, 10), (-19, -26, 45)), (-10, 42, 128), (0.28, 0.955, 0.08), 30, "sai"),
    (2.02, corpo(36, 8, (0, 10, 80), (17, 36, 10), (-19, -26, 45)), (4, 36, 128), (0.93, 0.36, 0.08), 28, "chega"),
    (2.20, corpo(40, 10, (0, 8, 78), (17, 36, 10), (-19, -26, 45)), (4, 32, 122), (0.98, 0.08, 0.02), 28, "suave"),
    (2.60, *NA_GUARDA, "suave")], 0.15, entrada=0.08, voltas=lambda s: -360.0 * RITMOS["sai"](max(0.0, min(1.0, (s - 1.46) / 0.44))) if s < 1.90 else -360.0)
desmontado = cena("Sombra_MoinhoDeBambu", [
    tonto(0.0, 1), tonto(0.42, -1), (0.80, "suave", dict(bacia=(0, 0, 89), quadril=(0, 0, 0), tronco=(0, 8, 0), cabeca=(0, 12, 0))),
    (0.88, "chega", dict(bacia=(6, -4, 80), quadril=(-6, 0, 6), tronco=(14, 20, 22), cabeca=(6, 14, 10), pe_e=chao(17, 4, 16), mao_d=peito(-44, 14, -26, (-0.8, 0.4, -0.4), (0.3, 0.3, -0.9), (-0.4, -0.8, 0)))),
    (1.08, "suave", dict(bacia=(1, -3, 85), quadril=(0, 0, 0), tronco=(4, 16, 6), cabeca=(2, 16, 4), mao_d=peito(12, 22, -8, (0.8, 0.2, 0.3), (0.3, -0.9, -0.2), (-0.6, 0.2, -0.7)))),
    (1.20, "suave", dict(bacia=(0, 0, 88), tronco=(0, 8, 0), cabeca=(0, 12, 0))),
    (1.28, "chega", dict(bacia=(-6, -5, 79), quadril=(6, 0, -6), tronco=(-14, 22, -22), cabeca=(-6, 14, -10), pe_d=chao(-18, -8, 26))),
    (1.56, "suave", dict(bacia=(0, -4, 84), quadril=(0, 0, 0), tronco=(0, -4, 0), cabeca=(0, -22, 0))),
    (1.90, "suave", dict(bacia=(0, 0, 88), tronco=(0, 2, 0), cabeca=(0, -4, 0))),
    (1.97, "chega", dict(bacia=(-8, -4, 86), quadril=(-4, 0, -8), tronco=(-18, -2, -22), pe_e=chao(14, 7, 14, 0, 6))),
    (2.10, "suave", dict(bacia=(-14, -4, 78), quadril=(-8, 0, -18), tronco=(-14, 6, -14), pe_d=chao(-20, -8, 26))),
    (2.36, "sai", dict(bacia=(-46, -4, 15), quadril=(-14, 6, -78), tronco=(-6, 12, -4), pe_e=no_ar(8, -8, 20, (0.2, 0.7, -0.6), (0, 1, 0.5)), pe_d=no_ar(4, 12, 9, (0, 1, -0.1), (-0.1, 1, 0.5)))),
    (2.42, "chega", dict(bacia=(-48, -4, 17), quadril=(-15, 6, -80))),
    (2.60, "sai", dict(bacia=(-49, -4, 14), quadril=(-16, 6, -84)))], 0.10, 0.10, True)

# 7. Quebra-Joelho: a ponta entra por fora num joelho, volta e entra no outro; caído o outro, ela sobe do chão e leva a cabeça.
BAIXO = dict(bacia=(0, 4, 68), esq=(19, 38, 12), dir_=(-22, -28, 48))
quebra = golpe("QuebraJoelho", [
    (0.00, *NA_GUARDA, "reto"),
    (0.30, corpo(-40, 14, (0, -2, 72), (18, 30, 12), (-22, -26, 50)), (-32, 12, 88), (-0.92, -0.28, -0.26), 30, "suave"),
    (0.44, corpo(-40, 18, **BAIXO), (-31, 18, 84), (-0.93, -0.02, -0.36), 30, "suave"),
    (0.60, corpo(0, 24, **BAIXO), (-14, 40, 66), (-0.05, 0.90, -0.44), 32, "sai"),
    (0.72, corpo(30, 22, **BAIXO), (0, 36, 70), (0.78, 0.50, -0.38), 30, "chega"),
    (0.86, corpo(38, 18, **BAIXO), (6, 30, 78), (0.93, 0.05, -0.36), 30, "suave"),
    (1.00, corpo(6, 26, **BAIXO), (4, 40, 64), (0.28, 0.88, -0.40), 32, "sai"),
    (1.12, corpo(-24, 22, **BAIXO), (-18, 38, 70), (-0.72, 0.58, -0.38), 30, "chega"),
    (1.36, corpo(-38, 20, (0, -4, 66), (18, 32, 12), (-24, -26, 52)), (-34, 0, 80), (-0.44, -0.80, -0.40), 30, "suave"),
    (1.49, corpo(-26, 20, (0, 0, 72), (18, 36, 12), (-22, -27, 48)), (-24, 22, 134), (-0.22, 0.14, -0.96), 32, "sai"),
    (1.60, corpo(-4, 18, (0, 6, 74), (18, 40, 10), (-20, -28, 45)), (-8, 38, 80), (0.20, 0.94, -0.27), 34, "reto"),
    (1.70, corpo(16, -8, (0, 10, 88), (17, 40, 10), (-18, -24, 45)), (-8, 42, 142), (0.10, 0.38, 0.92), 38, "chega"),
    (1.88, corpo(18, -10, (0, 9, 89), (17, 40, 10), (-18, -24, 45)), (-8, 36, 148), (0.14, 0.10, 0.98), 38, "suave"),
    (2.20, *NA_GUARDA, "suave")], 0.15, entrada=0.08)
de_joelhos = cena("Sombra_QuebraJoelho", [
    tonto(0.0, -1), tonto(0.38, 1), (0.60, "suave", dict(bacia=(0, 0, 88), quadril=(0, 0, 0), tronco=(0, 14, 0), cabeca=(0, 14, 0), pe_e=chao(13, 0, 16), pe_d=chao(-13, 4, 14))),
    (0.68, "chega", dict(bacia=(3, -2, 80), quadril=(-6, 0, 10), tronco=(6, 20, -8), cabeca=(0, 4, -6), mao_e=peito(44, 18, -16, (0.8, 0.4, 0.1), (-0.1, 0.4, -0.9), (0.4, -0.8, -0.2)),
                         mao_d=peito(-46, 14, -10, (-0.8, 0.4, 0.2), (0.1, 0.4, -0.9), (-0.4, -0.8, -0.2)))),
    (0.86, "suave", dict(bacia=(-2, -14, 72), quadril=(-4, 0, 14), tronco=(4, 26, -14), cabeca=(0, 12, -8), mao_e=peito(34, 26, -46, (0.4, 0.4, -0.8), (-0.3, 0.2, -0.9), (0.6, -0.7, 0)))),
    (1.00, "reto", dict(bacia=(-3, -15, 71), quadril=(-4, 0, 10), tronco=(2, 24, -10))),
    (1.24, "sai", dict(bacia=(0, -4, 14), quadril=(0, 0, 0), tronco=(0, 16, 0), cabeca=(0, 0, 0),
                       mao_e=peito(38, 24, -22, (0.6, 0.5, -0.5), (-0.2, 0.3, -0.9), (0.5, -0.7, 0)), mao_d=peito(-38, 24, -22, (-0.6, 0.5, -0.5), (0.2, 0.3, -0.9), (-0.5, -0.7, 0)))),
    (1.32, "chega", dict(bacia=(0, -4, 17), tronco=(0, 26, 0), cabeca=(0, 18, 0), mao_e=alvo(28, 24, 5, (0.3, 0.9, -0.1), (0, 0.1, -1), (0.8, -0.5, 0.2)), mao_d=alvo(-28, 24, 5, (-0.3, 0.9, -0.1), (0, 0.1, -1), (-0.8, -0.5, 0.2)))),
    (1.42, "suave", dict(bacia=(0, -4, 14))),
    (1.60, "suave", dict(tronco=(0, 10, 0), cabeca=(0, -6, 0), quadril=(0, 0, 0))),
    (1.68, "chega", dict(bacia=(0, -8, 17), quadril=(0, 20, 0), tronco=(0, -18, 0), mao_e=peito(40, 14, 22, (0.5, 0.4, 0.75), (-0.1, 0.8, -0.5), (0.7, -0.5, -0.3)), mao_d=peito(-40, 14, 22, (-0.5, 0.4, 0.75), (0.1, 0.8, -0.5), (-0.7, -0.5, -0.3)))),
    (1.94, "sai", dict(bacia=(0, -12, 13), quadril=(0, 84, 0), tronco=(0, 0, 0), mao_e=peito(46, 0, 30, (0.6, -0.2, 0.75), (0.1, 0.95, 0.1), (0.7, -0.5, -0.3)), mao_d=peito(-48, 0, 20, (-0.7, -0.2, 0.6), (-0.1, 0.95, 0.1), (-0.7, -0.5, -0.3)))),
    (2.00, "chega", dict(bacia=(0, -12, 15), quadril=(0, 82, 0))),
    (2.20, "sai", dict(bacia=(0, -12, 12.5), quadril=(0, 87, 0)))], 0.10, 0.10, True)

# 8. A Montanha que Cai: planta o bastão, salta com ele girando e cai inteiro em cima, com o pé do bastão até o chão.
SALTO = dict(esq=(16, 40, 10), dir_=(-16, 10, 20))
montanha = golpe("MontanhaQueCai", [
    (0.00, *NA_GUARDA, "reto"),
    (0.22, corpo(0, 22, (0, 0, 58), (22, 24, 25), (-24, -18, 45)), (-22, 30, 62), (0.04, 0.02, 1.0), 40, "suave"),
    (0.32, corpo(0, 24, (0, 0, 55), (22, 24, 25), (-24, -18, 45)), (-22, 30, 60), (0.04, 0.02, 1.0), 40, "suave"),
    (0.42, corpo(0, -4, (0, 8, 112), (17, 14, 25), (-19, -14, 45), (12, 10)), (-14, 26, 170), (0.05, 0.15, 0.98), 34, "sai"),
    (0.56, corpo(-6, -10, (0, 16, 205), (16, 34, 10), (-16, 4, 20), (118, 96)), (-14, 40, 268), (0.10, -0.92, 0.38), 28, "chega"),
    (0.68, corpo(-4, -8, (0, 22, 244), (16, 40, 10), (-16, 10, 20), (168, 140)), (-14, 46, 306), (0.06, -0.35, -0.93), 28, "reto"),
    (0.80, corpo(-2, -10, (0, 28, 264), (16, 44, 10), (-16, 14, 20), (192, 160)), (-12, 50, 330), (0.0, 0.93, -0.36), 28, "reto"),
    (0.94, corpo(0, -14, (0, 34, 272), (16, 48, 10), (-16, 18, 20), (202, 172)), (-8, 50, 344), (-0.02, 0.10, 0.99), 26, "chega"),
    (1.08, corpo(0, -14, (0, 38, 266), (16, 52, 10), (-16, 20, 20), (196, 168)), (-6, 56, 342), (0.0, 0.04, 1.0), 26, "suave"),
    (1.40, corpo(0, 30, (0, 46, 56), (24, 70, 20), (-26, 16, 50)), (-4, 92, 53), (0.0, 0.03, 1.0), 26, "sai"),
    (1.46, corpo(0, 34, (0, 46, 50), (24, 70, 20), (-26, 16, 50)), (-4, 92, 52), (0.0, 0.03, 1.0), 26, "chega"),
    (1.92, corpo(0, 30, (0, 45, 52), (24, 70, 20), (-26, 16, 50)), (-4, 92, 52), (0.0, 0.03, 1.0), 26, "suave"),
    (2.16, corpo(-6, 10, (0, 24, 84), (17, 52, 12), (-20, 2, 45)), (-16, 52, 86), (0.10, 0.40, 0.91), 44, "suave"),
    (2.40, *NA_GUARDA, "suave")], 0.15, entrada=0.08)
desfeito = cena("Sombra_MontanhaQueCai", [
    tonto(0.0, 1), tonto(0.45, -1),
    (0.95, "suave", dict(bacia=(0, -4, 86), quadril=(0, 2, 0), tronco=(0, -6, 0), cabeca=(0, -38, 0), pe_e=chao(15, 5, 16), pe_d=chao(-16, -10, 28))),
    (1.28, "suave", dict(bacia=(0, -6, 82), tronco=(0, -12, 0), cabeca=(0, -42, 0), mao_e=peito(18, 30, 26, (-0.3, 0.2, 0.93), (-0.2, 0.7, 0.7), (0.8, 0.1, -0.5)), mao_d=peito(-20, 26, 30, (0.3, 0.2, 0.93), (0.2, 0.7, 0.7), (-0.8, 0.1, -0.5)))),
    (1.40, "suave", dict(bacia=(0, 4, 74), quadril=(0, 0, 0), tronco=(0, 6, 0), cabeca=(0, -16, 0))),
    (1.48, "reto", dict(bacia=(0, -14, 14), quadril=(0, 40, 0), tronco=(0, -10, 0))),
    (1.58, "chega", dict(bacia=(0, -22, 20), quadril=(4, 74, 4), tronco=(4, 0, 4))),
    (1.70, "sai", dict(bacia=(0, -24, 13), quadril=(5, 86, 5))),
    (2.40, "suave", dict(bacia=(0, -24, 13)))], 0.10, 0.10, True)

# ── 3. O fogo do Long e a pedra do Shen ───────────────────────────────────────────────────────────────────
# As contas e as fitas são as do vento do bastão (montar-pc09.py); a chama, a brasa e o ar quente são os do Sopro.
exec(trecho("montar-pc09.py", "# ── 7. O vento e a poeira do bastão", "m_rastro = material("))
exec("class Fita" + DO_09.split("class Fita")[1].split("# Presa na mão")[0])
exec("GIRO = levar(" + DO_09.split("GIRO = levar(")[1].split("for golpe_, de, ate in")[0])
m_chama, m_brasa, m_calor, m_poeira, m_lasca = (carregar(EFEITOS + "/" + n) for n in (
    "M_Sopro_Chama", "M_Sopro_Brasa", "M_Sopro_Calor", "M_Bastao_Poeira", "M_Bastao_Lasca"))
ns_rastro, ns_poeira, ns_carga = (carregar(EFEITOS + "/" + n) for n in ("NS_RastroDoBastao", "NS_PoeiraDoBastao", "NS_SoproCarga"))

# A fita de fogo se rasga das beiras para o meio enquanto esfria: amarelo claro, laranja, vermelho escuro, como a chama do Sopro.
FITA_DE_FOGO = GRAO + """
float meio = 1 - abs(UV.y * 2 - 1);
float q = s.f(float2(UV.x * 4.5 - Tempo * 5, UV.y * 2.4 + Tempo * 0.6));
float a = smoothstep(Idade * 0.9 + 0.08, Idade * 0.9 + 0.55, meio * 1.1 + (q - 0.5));
float k = saturate(a * (1.2 - Idade));
float3 c = lerp(float3(0.55, 0.035, 0.004), float3(1, 0.2, 0.02), smoothstep(0.1, 0.5, k));
c = lerp(c, float3(1, 0.55, 0.16), smoothstep(0.62, 1, k));
return c * a * lerp(0.35, 1.3, k * k) * Forca;
"""
BRILHO_DA_BRASA = "float m = saturate(1 - length(UV * 2 - 1)); return float3(1, 0.36, 0.08) * m * m * 5 * Forca;"
# A laje quebra em placas a partir de onde o bastão bate: miúdas no meio, moído, e cada vez maiores para fora. O desenho mora no
# espaço do ângulo e do logaritmo do raio, onde placas iguais viram esse crescer. A Cor do decal traz o sorteio (R): nenhuma racha
# igual à outra. O Nasce vai de 0 a 1 enquanto ela se abre.
RACHADURA = GRAO + """
float2 p = UV * 2 - 1;
float q = floor(Cor.r * 91), abre = max(Nasce, 0.001);
float2 t = p + (float2(s.f(p * 5 + q), s.f(p * 5 + q + 40)) - 0.5) * 0.22 * length(p);
float raio = max(length(t), 0.004);
float2 c = float2((atan2(t.y, t.x) * 0.159155 + 0.5) * 11, log(raio) * 1.7507 + q);
float d1 = 9, d2 = 9;
float3 placa = 0.5;
for (int j = -1; j < 2; j++) for (int i = -1; i < 2; i++) {
  float2 g = floor(c) + float2(i, j);
  float casa = fmod(g.x + 11, 11);
  float2 a = float2(s.h(float2(casa, g.y + 31)), s.h(float2(casa + 17, g.y + 57)));
  float d = length(g + 0.12 + 0.76 * a - c);
  if (d < d1) { d2 = d1; d1 = d; placa = float3(a, s.h(float2(casa + 5, g.y + 91))); } else d2 = min(d2, d);
}
float dentro = saturate(1 - raio / ((0.40 + 0.58 * saturate((s.n(normalize(t) * 2.3 + q + 9) - 0.18) * 1.5)) * abre));
float solta = smoothstep(0.12, 0.45, dentro);
float fenda = saturate(1.5 - 1.5 * (d2 - d1) / (0.02 + 0.16 * dentro)) * smoothstep(0, 0.10, dentro);
fenda *= max(smoothstep(0.30, 0.55, dentro), step(0.42, s.n(c * 1.7 + float2(q, 3))));
float moido = smoothstep(0.80, 0.97, 1 - raio / (0.42 * abre));
float po = smoothstep(0.95, 0.20, raio + (s.f(p * 4 + q + 9) - 0.5) * 0.7) * Nasce;
"""
RACHA_QUANTO = "return max(fenda, max(solta * 0.62, po * 0.28));"
RACHA_COR = ("float3 pedra = lerp(float3(0.13, 0.112, 0.092) * (0.55 + 0.9 * placa.z), float3(0.07, 0.058, 0.047), moido);"
             " return lerp(pedra, float3(0.004, 0.0035, 0.0035), fenda);")
RACHA_RELEVO = "return normalize(float3((placa.xy - 0.5) * 0.9 * solta * (1 - moido), 1));"      # cada placa tomba para um lado


def de_rachadura(m):
    dela = {"UV": (no(m, unreal.MaterialExpressionTextureCoordinate, -900, 0), ""), "Cor": (no(m, unreal.MaterialExpressionDecalColor, -900, 120), ""),
            "Nasce": (no(m, unreal.MaterialExpressionDecalLifetimeOpacity, -900, 240), "")}
    for codigo, saida, tipo, y in ((RACHA_QUANTO, "OPACITY", UM, 0), (RACHA_COR, "BASE_COLOR", TRES, 200), (RACHA_RELEVO, "NORMAL", TRES, 400)):
        me.connect_material_property(conta(m, RACHADURA + codigo, tipo, dela, y), "", getattr(unreal.MaterialProperty, "MP_" + saida))
    # Sem brilho: é o que faz o pó aparecer no chão molhado.
    me.connect_material_property(no(m, unreal.MaterialExpressionConstant, -300, 600, r=0.95), "", unreal.MaterialProperty.MP_ROUGHNESS)


m_fita = material("M_Fogo_Fita", de_fita(FITA_DE_FOGO), two_sided=True, **ADITIVO)
m_brilho = material("M_Fogo_Brilho", de_luz(BRILHO_DA_BRASA, 8.0), **ADITIVO)
m_rachadura = material("M_Montanha_Rachadura", de_rachadura, material_domain=unreal.MaterialDomain.MD_DEFERRED_DECAL,
                       blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT)


class Luz(Emissor):
    """Um ponto de luz sem sombra, da cor do fogo se não disser outra, preso em quem o solta: `forca` em lúmens (a do Sopro tem 400), `curva` é quanto
    dela há em cada instante da vida."""
    def __init__(self, s, nome, vida, raio, forca, curva="sin(3.14159 * Particles.NormalizedAge)", cor=(1.0, 0.45, 0.15)):
        super().__init__(s, nome, "OmnidirectionalBurst", m_brasa, True)
        pedir("RemoveRenderer", rendererToRemove=ref(s, nome, desenho=0))
        pedir("AddRenderer", newRendererLocation=ref(s, nome), rendererClass={"refPath": "/Script/Niagara.NiagaraLightRendererProperties"})
        # O raio de fábrica é 100 cm. A cor chega pela partícula, na unidade da engine, e a curva, pelo alfa dela.
        pedir("SetRendererData", renderer=ref(s, nome, desenho=0), rendererData={"propertyValues": json.dumps(
            {"RadiusScale": raio / 100.0, "bAlphaScalesBrightness": True})})
        self.por(RAJADA, Spawn_Count=1).corpo((vida, vida), (1.0, 1.0), 0.0, (0.0, 0.0), forca=curva)
        self.por("ScaleColor", Scale_RGB=tuple(forca * 10000.0 / (4 * math.pi) * c for c in cor))


APAGA = "pow(1.0 - Particles.NormalizedAge, 2.0)"
# A brasa por dentro: cresce devagar, incha e some de uma vez, quando estoura.
INCHA = "pow(Particles.NormalizedAge, 2.0) * (1.0 - %s)" % degrau(0.94, 1.0, "Particles.NormalizedAge")
ACENDE = "%s * (1.0 - %s)" % (degrau(0.0, 0.15, "Particles.NormalizedAge"), degrau(0.7, 1.0, "Particles.NormalizedAge"))

# No pé: uma fita larga com um miolo claro, línguas que sobem e brasas que caem.
s = sistema("NS_RastroDeFogo")
Fita(s, "Fogo", m_fita, 24.0, 0.20, quantos=90.0)
Fita(s, "Miolo", m_fita, 8.0, 0.13, quantos=90.0, forca=2.2)
Emissor(s, "Chamas", "Fountain", m_chama).por("SpawnRate", SpawnRate=110.0).corpo(
    (0.12, 0.30), (12.0, 26.0), 5.0, (0.0, 60.0), peso=190.0, freio=1.0, cresce=(1.0, 0.35))
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=120.0).corpo(
    (0.25, 0.75), (1.4, 3.2), 6.0, (30.0, 240.0), peso=-320.0, freio=1.4)
Luz(s, "Luz", 0.36, 320.0, 260.0)
ns_fogo = fechar(s)

# Na mão: um risco por dedo, mais abertos do que os dedos. É a garra do tigre, não a do monge. O Z da mão corre pelos nós dos dedos.
s = sistema("NS_GarraDeFogo")
for n, k in enumerate((-6.6, -2.2, 2.2, 6.6)):
    Fita(s, "Dedo%d" % (n + 1), m_fita, 3.6, 0.24, onde="Engine.Owner.SystemZAxis * %.1f" % k, quantos=110.0, forca=1.5)
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=90.0).corpo(
    (0.2, 0.6), (1.2, 2.6), 7.0, (30.0, 200.0), peso=-300.0, freio=1.4)
Luz(s, "Luz", 0.28, 260.0, 160.0)
ns_garra = fechar(s)

# A palma no peito: um clarão curto e a chama que espirra pelos lados.
s = sistema("NS_BrasaNaPalma")
Emissor(s, "Clarao", "OmnidirectionalBurst", m_brilho).por(RAJADA, Spawn_Count=1).corpo((0.16, 0.16), (95.0, 105.0), 0.5, (0.0, 1.0), forca=APAGA)
Emissor(s, "Chamas", "OmnidirectionalBurst", m_chama).por(RAJADA, Spawn_Count=16).corpo(
    (0.12, 0.28), (14.0, 30.0), 6.0, (60.0, 280.0), peso=120.0, freio=3.0, cresce=(0.8, 1.2))
Emissor(s, "Brasas", "OmnidirectionalBurst", m_brasa).por(RAJADA, Spawn_Count=28).corpo(
    (0.3, 0.8), (1.4, 3.2), 5.0, (120.0, 520.0), peso=-500.0, freio=1.5)
Luz(s, "Luz", 0.22, 340.0, 420.0, APAGA)
ns_palma = fechar(s)

# No peito de quem levou a palma, até estourar: o clarão cresce por baixo do pano, o ar treme e as brasas vazam.
s = sistema("NS_BrasaPorDentro")
Emissor(s, "Miolo", "OmnidirectionalBurst", m_brilho, no_dono=True).por(RAJADA, Spawn_Count=1).corpo(
    (0.60, 0.60), (44.0, 44.0), 0.0, (0.0, 0.0), cresce=(0.4, 1.4), forca=INCHA)
Emissor(s, "Chamas", "Fountain", m_chama).por("SpawnRate", SpawnRate=50.0).corpo(
    (0.18, 0.40), (7.0, 15.0), 9.0, (10.0, 60.0), peso=220.0, cresce=(0.8, 0.5), forca="saturate(Emitter.Age * 2.0)")
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=45.0).corpo(
    (0.5, 1.0), (1.2, 2.6), 8.0, (30.0, 160.0), peso=160.0, freio=1.2)
Emissor(s, "Calor", "Fountain", m_calor).por("SpawnRate", SpawnRate=16.0).corpo(
    (0.3, 0.6), (45.0, 75.0), 6.0, (0.0, 30.0), peso=160.0, cresce=(0.8, 1.3))
Luz(s, "Luz", 0.60, 420.0, 700.0, INCHA)
ns_por_dentro = fechar(s)

# E sai pela boca e pelos olhos. No osso da cabeça o X sobe, o Y é o rosto e o Z é a direita dele; o zero é a boca.
s = sistema("NS_BrasaPelaBoca")
Emissor(s, "Boca", "Fountain", m_chama).por("SpawnRate", SpawnRate=170.0).corpo(
    (0.14, 0.34), (7.0, 17.0), 1.5, (160.0, 420.0), cone=16.0, peso=240.0, freio=2.4, cresce=(0.7, 1.6), forca=1.3).por(
    "AddVelocity", Cone_Axis=(0.35, 1.0, 0.0))
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=90.0).corpo(
    (0.4, 1.1), (1.3, 3.0), 2.0, (120.0, 460.0), cone=26.0, peso=-180.0, freio=1.3).por("AddVelocity", Cone_Axis=(0.5, 1.0, 0.0))
for n, lado in enumerate((-3.2, 3.2)):
    Emissor(s, "Olho%d" % (n + 1), "OmnidirectionalBurst", m_brilho, no_dono=True).por(RAJADA, Spawn_Count=1).corpo(
        (0.75, 0.75), (9.0, 9.0), 0.0, (0.0, 0.0), forca="1.6 * " + ACENDE).por(
        "InitializeParticle", UsePositionOffset=True, Position_Offset=(7.0, 0.5, lado))
Luz(s, "Luz", 0.72, 380.0, 500.0, ACENDE)
ns_pela_boca = fechar(s)

# Onde a Montanha cai: o anel de pó que corre rente ao chão, a coluna que sobe, as lascas e as pedras.
s = sistema("NS_MontanhaQueCai")
Emissor(s, "Anel", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=46).corpo(
    (0.7, 1.5), (70.0, 140.0), 30.0, (420.0, 900.0), peso=30.0, freio=4.0, cresce=(0.6, 2.4), forca=0.9)
Emissor(s, "Coluna", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=16).corpo(
    (0.6, 1.2), (50.0, 90.0), 18.0, (0.0, 120.0), peso=520.0, freio=1.5, cresce=(0.6, 1.8), forca=0.8)
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=70).corpo(
    (0.5, 1.1), (2.5, 7.0), 14.0, (260.0, 900.0), peso=-980.0, freio=0.3)
Emissor(s, "Pedras", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=16).corpo(
    (0.6, 1.2), (8.0, 15.0), 20.0, (200.0, 620.0), peso=-980.0, freio=0.2)
ns_montanha = fechar(s)

# ── 4. Os sons e o silêncio ───────────────────────────────────────────────────────────────────────────────
SOM = {n: importar("Art/Sons/%s.wav" % n, SONS, n) for n in ("S_Perna_Vento", "S_Folego_Puxa", "S_Folego_Solta", "S_Corpo_Cai", "S_Brasa_Por_Dentro")}
SOM.update({n: carregar(SONS + "/" + n) for n in ("S_Bastao_Vento", "S_Bastao_Chao", "S_Sopro_Disparo", "S_Sopro_Impacto", "S_Onda_Do_Grito",
                                                  "S_Pancada_1", "S_Pancada_2", "S_Pancada_3")})
# A noite e o fogo ficam numa classe só deles, filha da dos efeitos: o volume das opções continua valendo para os dois, e na
# câmera lenta só eles (e a música) abaixam: o golpe soa sozinho.
sc_musica, sc_efeitos = (carregar(SONS + "/" + n) for n in ("SC_Musica", "SC_Efeitos"))
sc_ambiente = criar("SC_Ambiente", SONS, unreal.SoundClass, unreal.SoundClassFactory())
sc_efeitos.set_editor_property("child_classes", [sc_ambiente])
if sc_ambiente.get_editor_property("parent_class") != sc_efeitos:
    raise RuntimeError("a SC_Ambiente não ficou filha da SC_Efeitos")
for caminho in biblioteca.list_assets(SONS, False):      # inclusive os que o montar-pc11.py trouxe depois do 09
    onda = unreal.load_asset(caminho)
    if isinstance(onda, unreal.SoundWave):
        onda.set_editor_property("sound_class_object", sc_ambiente if onda.get_name() in ("S_Noite", "S_Fogo") else sc_efeitos)
        biblioteca.save_loaded_asset(onda)
sm_silencio = criar("SM_Silencio", SONS, unreal.SoundMix, unreal.SoundMixFactory())
por_campos(sm_silencio, initial_delay=0.0, fade_in_time=0.08, duration=-1.0, fade_out_time=0.6, sound_class_effects=[
    por_campos(unreal.SoundClassAdjuster(), sound_class_object=classe, volume_adjuster=volume, apply_to_children=True)
    for classe, volume in ((sc_musica, 0.2), (sc_ambiente, 0.1))])
for asset in (sc_ambiente, sc_efeitos, sm_silencio):
    biblioteca.save_loaded_asset(asset)

# ── 5. Cada efeito e cada som na sua hora ─────────────────────────────────────────────────────────────────
# Os cortes e a morte já soam pelo jogo (PDSComponenteSom): aqui só o que é de quem bate, de quem cai e do chão.
# O meio do pé e a ponta dos dedos em garra, no espaço do osso; na mão esquerda é tudo com o sinal trocado.
PRESO = {"foot_r": (5.0, -7.0, 0.0), "hand_l": (14.0, -6.0, 0.7), "hand_r": (-14.0, 6.0, -0.7)}


def fogo(osso, de, ate):
    return (de, ate - de, ns_fogo if osso == "foot_r" else ns_garra, dict(socket_name=osso, location_offset=unreal.Vector(*PRESO[osso])))


def toca(nome, quando, volume=1.0, tom=1.0):
    return (quando, None, SOM[nome], dict(volume_multiplier=volume, pitch_multiplier=tom))


avisos(coice, fogo("foot_r", 0.74, 1.12), toca("S_Folego_Puxa", 0.10, 0.7), toca("S_Sopro_Disparo", 0.72, 0.4), *soa("S_Perna_Vento", 0.84), *soa("S_Folego_Solta", 0.93))
avisos(garras, fogo("hand_l", 0.56, 0.82), fogo("hand_r", 1.16, 1.42), fogo("hand_l", 1.80, 2.02), fogo("hand_r", 1.80, 2.02),
       toca("S_Sopro_Disparo", 0.34, 0.5), toca("S_Folego_Puxa", 0.30, 0.7), toca("S_Folego_Puxa", 1.45, 0.8),
       *soa("S_Perna_Vento", 0.58, 1.18, 1.79), *soa("S_Folego_Solta", 0.68, 1.28, 1.88))
avisos(raiz, fogo("foot_r", 1.47, 1.70), *soa("S_Perna_Vento", 0.46, 0.86, 1.46), *soa("S_Folego_Solta", 0.58, 0.98, 1.58), toca("S_Folego_Puxa", 1.12, 0.8))
avisos(brasa, (0.30, None, ns_carga, dict(socket_name="hand_r", location_offset=unreal.Vector(*mais((0.0, 0.0, 0.0), DEDOS, 9.0)))),
       (0.64, None, ns_palma, dict(socket_name="hand_r", location_offset=unreal.Vector(*mais(mais((0.0, 0.0, 0.0), DEDOS, 8.0), PALMA, 6.0)))),
       toca("S_Folego_Puxa", 0.14, 0.8), toca("S_Sopro_Disparo", 0.36, 0.5), *soa("S_Folego_Solta", 0.58), *soa("S_Pancada_2", 0.64))


def na_pedra(quando, x, y, volume=1.0):
    """O bastão bate no chão nesse ponto (cm, contados dos pés do Shen)."""
    return (quando, None, ns_poeira, dict(location_offset=unreal.Vector(x, y, 4.0))), toca("S_Bastao_Chao", quando, volume)


def racha(quando, x, y, tamanho):
    return (quando, None, m_rachadura, dict(lugar=unreal.Vector(x, y, 0.0), tamanho=tamanho, abre=0.10))


avisos(pilao, rastro(0.10, 0.22), rastro(0.86, 1.10), *soa("S_Bastao_Vento", 0.08, 0.86), toca("S_Pancada_1", 0.18, 0.8), *na_pedra(1.06, 9.0, 160.0),
       racha(1.06, 9.0, 160.0, 62.0), toca("S_Folego_Puxa", 0.44, 0.8), *soa("S_Folego_Solta", 0.92))
avisos(moinho, rastro(0.20, 2.04), *soa("S_Bastao_Vento", 0.24, 0.50, 0.70, 1.10, 1.60, 1.80), toca("S_Folego_Puxa", 1.50, 0.8), *soa("S_Folego_Solta", 1.88))
avisos(quebra, rastro(0.46, 0.74), rastro(0.86, 1.14), rastro(1.44, 1.74), *soa("S_Bastao_Vento", 0.46, 0.86, 1.46),
       *soa("S_Folego_Solta", 0.58, 0.98, 1.58), toca("S_Folego_Puxa", 1.12, 0.8))
avisos(montanha, rastro(0.42, 1.00), *na_pedra(0.30, -22.0, 30.0, 0.8), toca("S_Folego_Puxa", 0.10, 0.8), *soa("S_Bastao_Vento", 0.46, 0.66),
       *soa("S_Folego_Solta", 1.36), (1.40, None, ns_montanha, dict(location_offset=unreal.Vector(-4.0, 92.0, 6.0))), racha(1.40, -4.0, 92.0, 170.0),
       *soa("S_Bastao_Chao", 1.40), toca("S_Onda_Do_Grito", 1.40, 0.7, 0.8), toca("S_Pancada_3", 1.40, 1.0, 0.7))
# Quem cai: os mesmos sons e o mesmo fogo em qualquer corpo (o montar-pc82.py lê estas linhas para o Arqueiro).
NA_QUEDA = {
    "CoiceDoDragao": soa("S_Corpo_Cai", 1.50),
    "GarrasDoTigre": [toca("S_Corpo_Cai", 2.40, 0.6), *soa("S_Corpo_Cai", 2.74)],
    "RaizArrancada": [toca("S_Corpo_Cai", 1.22, 0.8), *soa("S_Corpo_Cai", 1.80)],
    "BrasaInterior": [(0.66, 0.54, ns_por_dentro, dict(socket_name="spine_05", location_offset=unreal.Vector(-1.0, 17.0, 0.0))),
                      (1.06, 0.69, ns_pela_boca, dict(socket_name="head", location_offset=unreal.Vector(3.0, 12.0, 0.0))),
                      *soa("S_Brasa_Por_Dentro", 0.50), *soa("S_Sopro_Impacto", 1.20), toca("S_Corpo_Cai", 1.84, 0.6), *soa("S_Corpo_Cai", 2.38)],
    "GolpeDoPilao": soa("S_Corpo_Cai", 1.14),
    "MoinhoDeBambu": soa("S_Corpo_Cai", 2.36),
    "QuebraJoelho": [toca("S_Corpo_Cai", 1.22, 0.8), *soa("S_Corpo_Cai", 1.94)],
    "MontanhaQueCai": soa("S_Corpo_Cai", 1.48)}
for nome, am in zip(NA_QUEDA, (sem_cabeca, em_pedacos, sem_raiz, em_brasa, socado, desmontado, de_joelhos, desfeito)):
    avisos(am, *NA_QUEDA[nome])

# ── 6. Quem faz e quem sofre ──────────────────────────────────────────────────────────────────────────────
PARES = {"long": {"coiceDoDragao": (coice, sem_cabeca), "garrasDoTigre": (garras, em_pedacos), "raizArrancada": (raiz, sem_raiz), "brasaInterior": (brasa, em_brasa)},
         "shen": {"golpeDoPilao": (pilao, socado), "moinhoDeBambu": (moinho, desmontado), "quebraJoelho": (quebra, de_joelhos), "montanhaQueCai": (montanha, desfeito)}}
if {id_ for pares in PARES.values() for id_ in pares} != set(FINAIS):
    raise RuntimeError("as finalizações montadas não são as da Data/Finalizacoes.csv: %s" % sorted(FINAIS))
de_quem_morre = {}
for quem, pares in PARES.items():
    for id_, par in pares.items():
        for am in par:       # o jogo estica a montagem para a Duracao da tabela: fora dela, os golpes saem da hora
            if abs(am.get_play_length() - float(FINAIS[id_]["Duracao"])) > 0.02:
                raise RuntimeError("%s tem %.2f s e a tabela pede %s" % (am.get_name(), am.get_play_length(), FINAIS[id_]["Duracao"]))
        de_quem_morre["%s.%s" % (quem, id_)] = par[1]
    bp = carregar(LUTADORES + "/BP_" + quem.capitalize())
    padrao = unreal.get_default_object(bp.generated_class())
    por_campos(padrao.get_editor_property("combate"), montagens_das_finalizacoes={id_: par[0] for id_, par in pares.items()})
    por_campos(padrao.get_editor_property("som"), silencio_da_lenta=sm_silencio)
    guardar(bp)
# O Bruto é um terço mais alto do que o alvo para quem os pares foram feitos: por enquanto cai como os outros.
for quem in ("Sombra", "Garra", "Bruto", "MestreSombra"):
    bp = carregar(LUTADORES + "/BP_" + quem)
    por_campos(unreal.get_default_object(bp.generated_class()).get_editor_property("combate"), montagens_ao_ser_finalizado=de_quem_morre)
    guardar(bp)

# ── 7. O nome na tela ─────────────────────────────────────────────────────────────────────────────────────
PINCEL = {n: carregar(INTERFACE + "/" + n) for n in ("T_Pincelada", "T_PinceladaFina", "T_Circulo", "T_Seta", "T_Mancha")}
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])
luta = Tela.abrir("WBP_Luta")
if "Finalizacao" not in luta.pecas():        # embaixo, acima da barra do chefe: o alto é dos jogadores e o meio, da luta
    placa, lugar = luta.nova(unreal.CanvasPanel, "Finalizacao", raiz_de(luta))
    no_canto(lugar, (0.5, 1), 0, -150, (1300, 140))
    imagem(luta, "PinceladaDaFinalizacao", placa, "T_Pincelada", (0.30, 0.010, 0.012), 0.95, (0, 0, (1300, 140)))
    texto(luta, "NomeDaFinalizacao", placa, 64, 120, MARFIM, 0, -4, (0.5, 0.5), unreal.TextJustify.CENTER)
    guardar(luta.bp)

unreal.log_warning("[PC-12] Finalizações montadas: %d pares, com fogo, pedra, som e nome na tela." % len(de_quem_morre))

# PUNHOS DE SHAOLIN — monta os chefes das fases (depois do montar-pc82.py e do montar-trajes.py com os três corpos).
# Roda dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc13.py
# Antes, fora da Unreal, os corpos, as partes que o corte arranca, as pedras e os sons:
#   blender -b --factory-startup -P Tools/blender/vestir.py -- tudo quem=presa|gigante|feiticeiro   →  Art/<corpo>/Traje
#   blender -b --factory-startup -P Tools/blender/cortar-corpo.py  →  Art/Pecas/SM_GraoPresa_* e SM_Feiticeiro_*
#   blender -b --factory-startup -P Tools/blender/pedras.py        →  Art/Pecas/SM_Pedra.fbx e SM_Coluna.fbx
#   python Tools/gerar-sons.py                                     →  Art/Sons/*.wav
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Lutadores/  BP_GraoPresa, BP_Gigante, BP_Feiticeiro (no lugar do ensaio do PC-07), BP_Cena_Long e BP_Cena_Shen
#   Animacoes/  A_/AM_GraoPresa_*, _Gigante_*, _Feiticeiro_* e o Golpe Conjunto de cada monge
#   Efeitos/    SM_Pedra, SM_Coluna, BP_Pedra, BP_Raio, BP_ColunaDoConjunto, M_Rocha, M_CorpoDeSombra, M_Protecao e os NS_ de cada um
#   Partes/     o que o corte arranca da Grão-Presa e do Feiticeiro
#   Sons/       os gritos, o raio, a proteção, a transformação e o Conjunto
# As poses são contas nossas sobre o Manny, vistas antes no Blender (Tools/blender/ver-golpes.py), com o Inicio e o Total de cada
# golpe da Golpes.csv e da GolpesDosChefes.csv: a chave do acerto cai no Inicio.
import csv
import json

import unreal

DO_12 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc12.py", encoding="utf-8").read()
exec(DO_12.split("import unreal\n", 1)[1].split("# O que é refeito do zero")[0])       # as funções do montar-pc09.py e de quem ele herda

for velho in ("Grito", "Lascas", "SombraFerida", "CorpoDeSombra", "ChamaDasAlmas", "RastroDoRaio", "RaioAcerta", "RastroDaPedra", "PedraEstoura", "LaminasNoAr",
              "Transformacao", "CorpoDeVolta", "ConjuntoErgue", "ConjuntoEstoura"):
    if os.path.exists(CONTEUDO + "Efeitos/NS_%s.uasset" % velho):       # antes de a Unreal carregar: o delete_asset derruba o commandlet
        os.remove(CONTEUDO + "Efeitos/NS_%s.uasset" % velho)

# ── 1. As peças e os sons ────────────────────────────────────────────────────────────────────────────────
SK = {quem: "/Game/PunhosDeShaolin/Personagens/%s/SK_%s" % (quem, quem) for quem in ("GraoPresa", "Gigante", "Feiticeiro")}
for quem, malha in SK.items():
    if not biblioteca.does_asset_exist(malha):
        raise RuntimeError("falta o SK_%s: rodar antes o montar-trajes.py com -Quem=GraoPresa,Gigante,Feiticeiro" % quem)
DAS_PECAS = json.load(open(RAIZ + "Art/Pecas/pecas.json", encoding="utf-8"))
sm_pedra, sm_coluna = (peca_de_fora(n, EFEITOS, DAS_PECAS[n]["lado"]) for n in ("SM_Pedra", "SM_Coluna"))
SOM = {n: importar("Art/Sons/%s.wav" % n, SONS, n) for n in ("S_Rugido", "S_Ronco_De_Pedra", "S_Grito_Do_Vento", "S_Raio", "S_Protecao_Ergue", "S_Protecao_Bate",
                                                             "S_Transforma", "S_Conjunto_Ergue", "S_Conjunto_Estoura")}
for onda in SOM.values():       # o volume das opções vale para eles também
    onda.set_editor_property("sound_class_object", carregar(SONS + "/SC_Efeitos"))
    biblioteca.save_loaded_asset(onda)
SOM.update({n: carregar(SONS + "/" + n) for n in (
    "S_Perna_Vento", "S_Folego_Puxa", "S_Folego_Solta", "S_Bastao_Vento", "S_Bastao_Chao", "S_Sopro_Disparo", "S_Onda_Do_Grito", "S_Coluna", "S_Racha_Chao",
    "S_Pedra_Corre", "S_Pedra_Bate", "S_Caveira_Estoura")})

# ── 2. As poses (o rosto olha para +Y; a esquerda é +X; cm e segundos) ────────────────────────────────────
exec(trecho("montar-pc12.py", "# ── 2. As poses", "# 1. Coice do Dragão"))      # as mãos, os pés e os trilhos de uma cena

# a) A Grão-Presa: baixa, de garras abertas, sempre pronta para o bote. As lâminas seguem os dedos fechados.
FERA = dict(bacia=(0, 0, 80), quadril=(12, 0, 0), tronco=(-8, 20, 0), cabeca=(0, -8, 0), olha=(0.9,), pe_e=chao(20, 24, 12), pe_d=chao(-20, -22, 42), dedos=(1, 0, 1, 0),
            mao_e=peito(26, 38, -22, (-0.25, 0.85, 0.45), (-0.55, 0.1, -0.83), (0.85, -0.25, -0.45)),
            mao_d=peito(-28, 28, -28, (0.25, 0.85, 0.45), (0.55, 0.1, -0.83), (-0.85, -0.25, -0.45)))
# A direita varre de fora para dentro, na altura do peito.
presa1 = cena("GraoPresa_Soco1", [
    (0.00, "reto", FERA),
    (0.10, "sai", dict(bacia=(-4, -4, 78), quadril=(34, 0, 0), tronco=(-34, 14, -4), mao_d=peito(-50, 2, 8, (-0.6, 0.5, 0.6), (0.4, 0.6, -0.7), (-0.8, -0.5, 0.2)))),
    (0.18, "reto", dict(bacia=(2, 14, 76), quadril=(-4, 0, 0), tronco=(16, 20, 4), pe_e=chao(18, 36, 4), mao_d=peito(-12, 58, 0, (0.35, 0.94, 0.05), (0.75, -0.25, -0.6), (-0.85, 0.0, 0.4)))),
    (0.28, "chega", dict(bacia=(5, 17, 75), quadril=(-20, 0, 0), tronco=(38, 24, 6), mao_d=peito(28, 40, -14, (0.95, 0.25, -0.2), (0.2, -0.7, -0.6), (-0.6, 0.5, 0.4)))),
    (0.55, "suave", FERA)], 0.05, 0.12)
# A esquerda volta de baixo para cima, com o corpo atrás dela: levanta quem está na frente.
presa2 = cena("GraoPresa_Soco2", [
    (0.00, "reto", {**FERA, "bacia": (4, 10, 74), "tronco": (30, 26, 6)}),
    (0.08, "sai", dict(bacia=(6, 4, 66), quadril=(-22, 0, 0), tronco=(38, 34, 8), pe_e=chao(18, 34, 4), mao_e=peito(44, 12, -44, (0.4, 0.1, -0.9), (-0.3, 0.9, 0.1), (0.7, -0.7, 0.1)))),
    (0.16, "reto", dict(bacia=(0, 18, 82), quadril=(14, 0, 0), tronco=(-10, 8, 0), pe_e=chao(17, 38, 0), mao_e=peito(10, 58, 2, (-0.1, 0.75, 0.65), (-0.2, -0.6, 0.77), (0.8, 0.0, -0.6)))),
    (0.27, "chega", dict(bacia=(-3, 18, 90), quadril=(34, 0, 0), tronco=(-34, -10, -6), cabeca=(0, -4, 0), mao_e=peito(-8, 34, 48, (-0.45, 0.2, 0.87), (0.2, -0.95, 0.2), (0.7, 0.5, 0.4)))),
    (0.65, "suave", FERA)], 0.05, 0.14)
# O bote: a cápsula avança 1200 cm/s; o corpo vai deitado, com as duas lâminas na frente.
bote = cena("GraoPresa_Investida", [
    (0.00, "reto", FERA),
    (0.09, "sai", dict(bacia=(0, -10, 64), quadril=(10, 0, 0), tronco=(-6, 40, 0), cabeca=(0, -28, 0),
                       mao_e=peito(34, 4, -30, (0.2, 0.3, -0.9), (-0.8, 0.4, 0.1), (0.6, -0.8, 0.2)), mao_d=peito(-34, 2, -30, (-0.2, 0.3, -0.9), (0.8, 0.4, 0.1), (-0.6, -0.8, 0.2)))),
    (0.16, "reto", dict(bacia=(0, 14, 74), quadril=(4, -34, 0), tronco=(0, 24, 0), cabeca=(0, -44, 0),
                        pe_e=no_ar(14, 34, 26, (0, 0.9, -0.3), (0.2, 0.9, 0.4)), pe_d=chao(-14, -52, 10, 0, 12),
                        mao_e=alvo(15, 100, 100, (-0.12, 0.99, 0.0), (-0.2, 0.0, -0.98), (0.9, -0.1, -0.2)), mao_d=alvo(-15, 96, 92, (0.12, 0.99, 0.0), (0.2, 0.0, -0.98), (-0.9, -0.1, -0.2)))),
    (0.32, "reto", dict(bacia=(0, 16, 72), pe_e=chao(14, 40, 4, 0, 4), pe_d=no_ar(-14, -66, 38, (0, -0.3, -0.95), (0, 0.5, -0.85)))),
    (0.46, "sai", dict(bacia=(0, 14, 70), quadril=(8, -24, 0), tronco=(0, 26, 0), cabeca=(0, -34, 0), pe_e=chao(18, 44, 8),
                       mao_e=peito(46, 34, -6, (0.7, 0.6, 0.1), (0.1, 0.1, -0.98), (0.6, -0.6, 0.3)), mao_d=peito(-46, 34, -6, (-0.7, 0.6, 0.1), (-0.1, 0.1, -0.98), (-0.6, -0.6, 0.3)))),
    (0.85, "suave", FERA)], 0.04, 0.14)
NO_ALTO_DAS_DUAS = dict(mao_e=peito(18, 6, 64, (-0.1, -0.35, 0.93), (-0.4, 0.8, 0.3), (0.75, 0.5, 0.2)), mao_d=peito(-18, 6, 64, (0.1, -0.35, 0.93), (0.4, 0.8, 0.3), (-0.75, 0.5, 0.2)))
NO_CHAO_DAS_DUAS = dict(mao_e=alvo(17, 62, 20, (-0.05, 0.62, -0.78), (0, -0.78, -0.62), (0.8, -0.3, 0.5)), mao_d=alvo(-17, 62, 20, (0.05, 0.62, -0.78), (0, -0.78, -0.62), (-0.8, -0.3, 0.5)))
# As duas lâminas do alto até o chão.
pancada_da_presa = cena("GraoPresa_Pancada", [
    (0.00, "reto", FERA),
    (0.32, "suave", dict(NO_ALTO_DAS_DUAS, bacia=(0, -8, 92), quadril=(0, 6, 0), tronco=(0, -16, 0), cabeca=(0, 6, 0), pe_e=chao(20, 22, 12), pe_d=chao(-20, -22, 30, 0, 3))),
    (0.45, "suave", dict(bacia=(0, -10, 94), tronco=(0, -20, 0))),
    (0.55, "sai", dict(NO_CHAO_DAS_DUAS, bacia=(0, 8, 60), quadril=(0, -14, 0), tronco=(0, 54, 0), cabeca=(0, -26, 0), pe_e=chao(22, 38, 14), pe_d=chao(-22, -26, 40, 0, 4), treme=(0,))),
    (0.60, "reto", dict(treme=(1.2,), bacia=(0, 8, 57))),
    (0.85, "suave", dict(NO_CHAO_DAS_DUAS, treme=(0,), bacia=(0, 8, 59))),
    (1.30, "suave", FERA)], 0.08, 0.15)
# Salto da fera: agacha, sobe encolhida e cai com tudo aos 0,5 s.
salto_da_presa = cena("GraoPresa_Salto", [
    (0.00, "reto", FERA),
    (0.12, "sai", dict(bacia=(0, -8, 54), tronco=(0, 44, 0), cabeca=(0, -30, 0),
                       mao_e=peito(36, -6, -28, (0.2, -0.5, -0.8), (-0.7, 0.3, 0), (0.6, -0.7, 0.3)), mao_d=peito(-36, -6, -28, (-0.2, -0.5, -0.8), (0.7, 0.3, 0), (-0.6, -0.7, 0.3)))),
    (0.30, "chega", dict(NO_ALTO_DAS_DUAS, bacia=(0, 6, 168), quadril=(0, 8, 0), tronco=(0, -14, 0), cabeca=(0, 14, 0),
                         pe_e=no_ar(18, 14, 118, (0, 0.6, -0.8), (0.3, 0.95, 0.1)), pe_d=no_ar(-18, -24, 100, (0, 0.1, -1), (-0.3, 0.9, -0.2)))),
    (0.40, "suave", dict(bacia=(0, 8, 160), tronco=(0, -6, 0))),
    (0.50, "sai", dict(NO_CHAO_DAS_DUAS, bacia=(0, 6, 54), quadril=(0, -14, 0), tronco=(0, 54, 0), cabeca=(0, -28, 0), pe_e=chao(24, 34, 16), pe_d=chao(-24, -24, 40, 0, 6))),
    (0.55, "reto", dict(treme=(1.4,), bacia=(0, 6, 51))),
    (0.85, "suave", dict(NO_CHAO_DAS_DUAS, treme=(0,), bacia=(0, 6, 54))),
    (1.30, "suave", FERA)], 0.05, 0.15)
# Retalho da fúria: as duas mãos cruzam em X, de cima para baixo, quase sem armar.
retalho = cena("GraoPresa_Retalho", [
    (0.00, "reto", {**FERA, "mao_e": peito(36, 22, 30, (0.3, 0.2, 0.93), (-0.4, 0.9, 0), (0.8, 0.1, -0.3)), "mao_d": peito(-36, 22, 30, (-0.3, 0.2, 0.93), (0.4, 0.9, 0), (-0.8, 0.1, -0.3))}),
    (0.04, "sai", dict(bacia=(0, 0, 82), tronco=(0, 2, 0))),
    (0.10, "reto", dict(bacia=(0, 14, 76), tronco=(0, 26, 0), pe_e=chao(18, 34, 8), mao_e=peito(8, 54, 6, (-0.35, 0.9, -0.2), (-0.2, -0.3, -0.93), (0.9, 0, 0.3)), mao_d=peito(-8, 50, 2, (0.35, 0.9, -0.2), (0.2, -0.3, -0.93), (-0.9, 0, 0.3)))),
    (0.19, "chega", dict(bacia=(0, 18, 72), tronco=(0, 36, 0), cabeca=(0, -18, 0), mao_e=peito(-24, 38, -34, (-0.7, 0.3, -0.65), (0.2, -0.8, -0.5), (0.7, 0.4, 0.5)), mao_d=peito(24, 34, -38, (0.7, 0.3, -0.65), (-0.2, -0.8, -0.5), (-0.7, 0.4, 0.5)))),
    (0.45, "suave", FERA)], 0.03, 0.10)
ABERTO = dict(mao_e=peito(62, 0, -4, (0.8, 0.1, 0.55), (0.1, 0.98, 0.1), (0.3, -0.8, -0.5)), mao_d=peito(-62, 0, -4, (-0.8, 0.1, 0.55), (-0.1, 0.98, 0.1), (-0.3, -0.8, -0.5)))


def grito_de(quem, porte, dura, estoura, baixo, aberto=ABERTO):
    """Junta tudo para dentro e estoura para fora: aí o empurrão sai. Depois, a volta para o porte."""
    return cena(quem + "_Grito", [
        (0.00, "reto", porte),
        (estoura - 0.10, "suave", dict(bacia=(0, -4, baixo), quadril=(0, 0, 0), tronco=(0, 46, 0), cabeca=(0, 26, 0), olha=(0,), pe_e=chao(24, 14, 18), pe_d=chao(-24, -12, 24), dedos=(0.6, 0.6, 0.6, 0.6),
                                       mao_e=peito(-6, 26, -18, (-0.8, 0.2, 0.5), (0, -1, 0), (0.8, 0.1, -0.6)), mao_d=peito(6, 30, -22, (0.8, 0.2, 0.5), (0, -1, 0), (-0.8, 0.1, -0.6)))),
        (estoura, "sai", dict(aberto, bacia=(0, 4, baixo + 14), tronco=(0, -22, 0), cabeca=(0, -30, 0), dedos=(0.1, 0.8, 0.1, 0.8))),
        (dura * 0.55, "reto", dict(treme=(0.9,), bacia=(0, 4, baixo + 15), tronco=(0, -25, 0))),
        (dura * 0.78, "suave", dict(aberto, treme=(0.4,), cabeca=(0, -30, 0))),
        (dura, "suave", {**porte, "treme": (0,)})], 0.08, 0.15)


grito_da_presa = grito_de("GraoPresa", FERA, 1.2, 0.30, 70)

# b) O Gigante da Cisterna: arma devagar, cai de uma vez, e o corpo demora a voltar.
PEDRA = dict(bacia=(0, 0, 86), quadril=(4, 0, 0), tronco=(0, 14, 0), cabeca=(0, 0, 0), olha=(0.85,), pe_e=chao(23, 10, 16), pe_d=chao(-23, -10, 26), dedos=(0.7, 0, 0.7, 0),
             mao_e=peito(40, 14, -50, (0.0, 0.35, -0.93), (-0.95, 0.1, 0), (0.7, -0.6, 0)), mao_d=peito(-40, 14, -50, (0.0, 0.35, -0.93), (0.95, 0.1, 0), (-0.7, -0.6, 0)))
soco_do_gigante = cena("Gigante_Soco1", [
    (0.00, "reto", PEDRA),
    (0.26, "suave", dict(bacia=(-6, -8, 82), quadril=(38, 4, 0), tronco=(-34, 6, -6), dedos=(1, 0, 1, 0), pe_d=chao(-24, -18, 48),
                         mao_d=peito(-46, -14, 10, (-0.2, 0.7, 0.65), (0.6, 0.3, -0.7), (-0.6, -0.8, 0.1)), mao_e=peito(26, 38, -18, (-0.2, 0.7, 0.6), (-0.8, 0, -0.5), (0.8, -0.1, -0.6)))),
    (0.40, "sai", dict(bacia=(4, 22, 76), quadril=(-14, 0, 0), tronco=(24, 22, 4), pe_e=chao(21, 38, 6), pe_d=chao(-22, -26, 40, 0, 5),
                       mao_d=peito(-4, 60, -2, (0.1, 0.98, -0.15), (0.1, -0.15, -0.98), (-0.85, 0, -0.4)), mao_e=peito(40, 0, -30, (0.2, 0.6, -0.6), (-0.9, 0.2, 0), (0.6, -0.8, 0)))),
    (0.54, "chega", dict(bacia=(6, 25, 74), quadril=(-24, 0, 0), tronco=(38, 26, 6), mao_d=peito(12, 56, -10, (0.45, 0.85, -0.25), (0.1, -0.25, -0.95), (-0.8, 0.2, -0.3)))),
    (1.05, "suave", PEDRA)], 0.08, 0.18)
pancada_do_gigante = cena("Gigante_Pancada", [
    (0.00, "reto", PEDRA),
    (0.40, "suave", dict(NO_ALTO_DAS_DUAS, dedos=(1, 0, 1, 0), bacia=(0, -8, 92), quadril=(0, 6, 0), tronco=(0, -14, 0), cabeca=(0, 6, 0), pe_e=chao(24, 16, 16), pe_d=chao(-24, -14, 26))),
    (0.50, "suave", dict(bacia=(0, -10, 93), tronco=(0, -18, 0))),
    (0.60, "sai", dict(NO_CHAO_DAS_DUAS, bacia=(0, 4, 58), quadril=(0, -14, 0), tronco=(0, 54, 0), cabeca=(0, -24, 0), pe_e=chao(27, 26, 20), pe_d=chao(-27, -18, 34, 0, 3))),
    (0.66, "reto", dict(treme=(1.4,), bacia=(0, 4, 55))),
    (0.98, "suave", dict(NO_CHAO_DAS_DUAS, treme=(0,), bacia=(0, 4, 57))),
    (1.45, "suave", PEDRA)], 0.10, 0.18)
# A pisada: o joelho sobe até a cintura, o corpo pende para o outro lado, e a sola desce inteira.
pisada = cena("Gigante_Pisada", [
    (0.00, "reto", PEDRA),
    (0.42, "suave", dict(bacia=(16, -4, 92), quadril=(0, 4, 8), tronco=(-6, 2, 8), pe_e=chao(21, 2, 16), pe_d=no_ar(-20, 22, 74, (-0.1, 0.95, 0.25), (-0.2, 0.95, 0.4)),
                         mao_e=peito(60, 4, -8, (0.8, 0.3, 0.2), (0, 0.2, -1), (0.3, -0.8, -0.4)), mao_d=peito(-56, 8, 0, (-0.8, 0.3, 0.3), (0, 0.2, -1), (-0.3, -0.8, -0.4)))),
    (0.58, "suave", dict(bacia=(17, -5, 94), pe_d=no_ar(-20, 24, 82, (-0.1, 0.95, 0.3), (-0.2, 0.95, 0.4)))),
    (0.70, "sai", dict(bacia=(-6, 8, 70), quadril=(0, -4, -3), tronco=(0, 26, -4), pe_d=chao(-24, 26, 14), pe_e=chao(23, -8, 20, 0, 2),
                       mao_e=peito(46, 14, -40, (0.4, 0.5, -0.7), (-0.6, 0, -0.7), (0.6, -0.7, 0.2)), mao_d=peito(-46, 14, -40, (-0.4, 0.5, -0.7), (0.6, 0, -0.7), (-0.6, -0.7, 0.2)))),
    (0.77, "reto", dict(treme=(1.6,), bacia=(-6, 8, 67))),
    (1.10, "suave", dict(treme=(0,), bacia=(-5, 7, 71), pe_d=chao(-24, 26, 14), pe_e=chao(23, -8, 20))),
    (1.60, "suave", PEDRA)], 0.10, 0.18)
# Arranca a pedra do chão com as duas mãos, sobe com ela e a solta por cima da cabeça aos 0,6 s.
pedrada = cena("Gigante_Pedra", [
    (0.00, "reto", PEDRA),
    (0.18, "suave", dict(bacia=(0, -10, 52), quadril=(0, -12, 0), tronco=(0, 48, 0), cabeca=(0, -10, 0), dedos=(0.2, 0.6, 0.2, 0.6), pe_e=chao(26, 14, 18), pe_d=chao(-26, -8, 26),
                         mao_e=alvo(20, 46, 18, (-0.3, 0.5, -0.8), (-0.9, 0, 0.3), (0.8, -0.4, 0.3)), mao_d=alvo(-20, 46, 18, (0.3, 0.5, -0.8), (0.9, 0, 0.3), (-0.8, -0.4, 0.3)))),
    (0.44, "suave", dict(bacia=(0, -8, 90), quadril=(0, 8, 0), tronco=(0, -20, 0), cabeca=(0, 8, 0), pe_e=chao(24, 22, 14),
                         mao_e=peito(20, -4, 60, (-0.1, -0.5, 0.85), (-0.9, 0.2, 0.1), (0.7, 0.6, 0.2)), mao_d=peito(-20, -4, 60, (0.1, -0.5, 0.85), (0.9, 0.2, 0.1), (-0.7, 0.6, 0.2)))),
    (0.60, "sai", dict(bacia=(0, 14, 82), quadril=(0, -8, 0), tronco=(0, 26, 0), cabeca=(0, -14, 0), pe_e=chao(22, 36, 10), pe_d=chao(-23, -24, 36, 0, 5), dedos=(0, 0, 0, 0),
                       mao_e=peito(17, 50, 30, (0, 0.9, 0.4), (-0.5, 0.3, -0.8), (0.8, 0.1, -0.5)), mao_d=peito(-17, 50, 30, (0, 0.9, 0.4), (0.5, 0.3, -0.8), (-0.8, 0.1, -0.5)))),
    (0.74, "chega", dict(bacia=(0, 18, 76), tronco=(0, 40, 0), cabeca=(0, -24, 0), mao_e=peito(20, 44, -24, (0, 0.6, -0.8), (-0.4, -0.7, -0.5), (0.8, -0.2, 0.3)), mao_d=peito(-20, 44, -24, (0, 0.6, -0.8), (0.4, -0.7, -0.5), (-0.8, -0.2, 0.3)))),
    (1.20, "suave", PEDRA)], 0.10, 0.18)
grito_do_gigante = grito_de("Gigante", PEDRA, 1.5, 0.45, 72)
# A rendição: um joelho, depois o punho no chão e a cabeça baixa. Fica assim, e a passagem abre.
RENDIDO = dict(bacia=(0, -12, 47), quadril=(0, 0, 0), tronco=(0, 34, 0), cabeca=(0, 30, 0), olha=(0,), pe_e=chao(22, 22, 8), pe_d=no_ar(-20, -48, 14, (0, 0.55, -0.83), (-0.1, 0.75, -0.65)), dedos=(0.3, 0, 1, 0),
               mao_e=alvo(22, 30, 58, (-0.35, 0.9, -0.2), (0, -0.2, -0.98), (0.9, -0.2, 0.1)), mao_d=alvo(-30, 34, 16, (0.1, 0.15, -0.98), (0.3, -0.95, -0.1), (-0.8, -0.5, 0.2)))
rendicao = cena("Gigante_Rendicao", [
    (0.00, "reto", dict(PEDRA, tronco=(0, 24, 0), cabeca=(0, 14, 0))),
    (0.35, "suave", dict(bacia=(4, -8, 84), tronco=(10, 30, 6), cabeca=(8, 24, 6), olha=(0.2,), pe_e=chao(23, 14, 14))),
    (0.85, "sai", {**RENDIDO, "mao_d": peito(-42, 20, -44, (0, 0.4, -0.9), (0.95, 0.1, 0), (-0.7, -0.6, 0)), "tronco": (0, 20, 0), "cabeca": (0, 10, 0)}),
    (0.92, "reto", dict(treme=(1.2,), bacia=(0, -12, 45))),
    (1.60, "suave", dict(RENDIDO, treme=(0,))),
    (2.40, "suave", dict(tronco=(0, 37, 0), cabeca=(0, 34, 0)))], 0.20, 0.20, True)

# c) O Feiticeiro: reto, econômico; quem faz força são as mãos.
MANTO = dict(bacia=(0, 0, 91), quadril=(8, 0, 0), tronco=(-6, 2, 0), cabeca=(0, 4, 0), olha=(0.9,), pe_e=chao(11, 12, 8), pe_d=chao(-12, -10, 36), dedos=(0, 0.5, 0, 0.5),
             mao_e=peito(20, 34, -26, (-0.2, 0.9, 0.3), (-0.3, 0.2, 0.93), (0.75, -0.4, -0.5)), mao_d=peito(-20, 28, -30, (0.2, 0.9, 0.3), (0.3, 0.2, 0.93), (-0.75, -0.4, -0.5)))
palma = cena("Feiticeiro_Soco1", [
    (0.00, "reto", MANTO),
    (0.07, "sai", dict(bacia=(0, -3, 89), quadril=(26, 0, 0), tronco=(-22, 2, 0), mao_d=peito(-22, 12, -8, (-0.1, 0.4, 0.9), (0.2, 0.95, -0.1), (-0.7, -0.6, -0.3)))),
    (0.14, "reto", dict(bacia=(0, 12, 86), quadril=(-8, 0, 0), tronco=(18, 10, 0), pe_e=chao(11, 26, 4), dedos=(0, 0.5, 0, 0.1), mao_d=peito(-5, 60, 4, (0.05, 0.2, 0.98), (0, 0.98, -0.2), (-0.8, 0, -0.6)))),
    (0.22, "chega", dict(bacia=(0, 13, 86), tronco=(21, 11, 0))),
    (0.45, "suave", MANTO)], 0.05, 0.12)
# A Chama das Almas: puxa o fogo do chão com as duas mãos e o abre em roda.
chama_das_almas = cena("Feiticeiro_Chama", [
    (0.00, "reto", MANTO),
    (0.26, "suave", dict(bacia=(0, -2, 72), quadril=(0, -4, 0), tronco=(0, 38, 0), cabeca=(0, 10, 0), pe_e=chao(15, 14, 12), pe_d=chao(-15, -12, 34, 0, 3), dedos=(0, 1, 0, 1),
                         mao_e=peito(18, 36, -48, (-0.3, 0.6, -0.7), (-0.2, 0.7, 0.7), (0.8, -0.5, 0)), mao_d=peito(-18, 36, -48, (0.3, 0.6, -0.7), (0.2, 0.7, 0.7), (-0.8, -0.5, 0)))),
    (0.40, "sai", dict(bacia=(0, 2, 95), quadril=(0, 2, 0), tronco=(0, -10, 0), cabeca=(0, -6, 0), pe_e=chao(13, 13, 10, 0, 5), pe_d=chao(-13, -11, 34, 0, 6), dedos=(0, 0.3, 0, 0.3),
                       mao_e=peito(52, 12, 34, (0.6, 0.1, 0.8), (0.1, 0.6, 0.8), (0.6, -0.5, -0.6)), mao_d=peito(-52, 12, 34, (-0.6, 0.1, 0.8), (-0.1, 0.6, 0.8), (-0.6, -0.5, -0.6)))),
    (0.62, "suave", dict(treme=(0.5,), bacia=(0, 2, 95), mao_e=peito(58, 6, 28, (0.7, 0.1, 0.7), (0.1, 0.6, 0.8), (0.6, -0.5, -0.6)), mao_d=peito(-58, 6, 28, (-0.7, 0.1, 0.7), (-0.1, 0.6, 0.8), (-0.6, -0.5, -0.6)))),
    (1.00, "suave", dict(MANTO, treme=(0,)))], 0.08, 0.15)
# A caveira nasce na mão direita, atrás do ombro, e sai por cima dele.
caveira_ = cena("Feiticeiro_Caveira", [
    (0.00, "reto", MANTO),
    (0.22, "suave", dict(bacia=(-2, -6, 88), quadril=(34, 0, 0), tronco=(-30, -4, -4), dedos=(0, 0.2, 0, 0.9), mao_d=peito(-42, -12, 28, (-0.2, -0.1, 0.97), (0.1, 0.6, 0.8), (-0.7, -0.6, -0.4)),
                         mao_e=peito(6, 50, 6, (-0.1, 0.8, 0.6), (-0.3, 0.5, -0.8), (0.8, 0, -0.6)))),
    (0.35, "sai", dict(bacia=(2, 14, 84), quadril=(-12, 0, 0), tronco=(20, 16, 2), pe_e=chao(12, 30, 4), pe_d=chao(-13, -18, 36, 0, 5), dedos=(0, 0.4, 0, 0.1),
                       mao_d=peito(-8, 58, 14, (0, 0.97, 0.2), (0.2, 0.2, -0.95), (-0.8, 0.1, -0.5)), mao_e=peito(28, 2, -28, (0.1, 0.7, -0.5), (-0.7, 0.2, 0.4), (0.6, -0.8, 0)))),
    (0.46, "chega", dict(bacia=(2, 16, 83), tronco=(30, 20, 2), mao_d=peito(4, 52, -8, (0.2, 0.9, -0.35), (0.2, -0.3, -0.93), (-0.8, 0.1, -0.4)))),
    (0.80, "suave", MANTO)], 0.08, 0.15)
# O raio: junta as mãos no peito, recolhe, e aponta com os dois braços.
raio_ = cena("Feiticeiro_Raio", [
    (0.00, "reto", MANTO),
    (0.30, "suave", dict(bacia=(0, -8, 85), quadril=(18, 2, 0), tronco=(-12, 4, 0), treme=(0.4,), dedos=(0, 0.6, 0, 0.6),
                         mao_e=peito(5, 26, -6, (-0.1, 0.5, 0.86), (-0.97, 0.1, 0), (0.8, -0.2, -0.6)), mao_d=peito(-7, 24, -8, (0.1, 0.5, 0.86), (0.97, 0.1, 0), (-0.8, -0.2, -0.6)))),
    (0.39, "suave", dict(bacia=(0, -11, 83), treme=(0.7,))),
    (0.45, "reto", dict(bacia=(0, 12, 85), quadril=(6, -2, 0), tronco=(-4, 12, 0), treme=(0,), pe_e=chao(12, 30, 4), pe_d=chao(-13, -20, 38), dedos=(0, 0, 0, 0),
                        mao_e=peito(7, 58, 8, (-0.05, 0.99, 0.1), (-0.5, 0.05, -0.85), (0.8, 0, -0.6)), mao_d=peito(-9, 58, 8, (0.05, 0.99, 0.1), (0.5, 0.05, -0.85), (-0.8, 0, -0.6)))),
    (0.58, "chega", dict(treme=(0.6,), bacia=(0, 9, 86), tronco=(-4, 6, 0), mao_e=peito(9, 54, 16, (0, 0.9, 0.4), (-0.5, 0.35, -0.8), (0.8, 0, -0.6)), mao_d=peito(-11, 54, 16, (0, 0.9, 0.4), (0.5, 0.35, -0.8), (-0.8, 0, -0.6)))),
    (0.90, "suave", dict(MANTO, treme=(0,)))], 0.08, 0.15)
grito_do_feiticeiro = grito_de("Feiticeiro", MANTO, 1.0, 0.28, 74)
# A transformação (6 s): a sombra o derruba de joelhos, ele se contorce, sobe do chão de braços abertos e volta inteiro.
# Aos 6 s o corpo de carne toma o lugar do de sombra: é quando ele bate no chão, dentro do estouro.
FLUTUA = dict(quadril=(0, 4, 0), pe_e=no_ar(9, -4, 52, (0.1, 0.35, -0.93), (0.1, 0.98, 0.1)), pe_d=no_ar(-9, -12, 44, (-0.1, 0.25, -0.96), (-0.1, 0.98, 0.1)))
transformacao = cena("Feiticeiro_Transformacao", [
    (0.00, "reto", MANTO),
    (0.40, "sai", dict(bacia=(0, -6, 80), tronco=(8, 40, 6), cabeca=(6, 24, 8), olha=(0,), dedos=(0.2, 0.9, 0.2, 0.9), treme=(0.8,),
                       mao_e=peito(4, 22, -20, (-0.8, 0.2, 0.5), (0, -1, 0), (0.8, 0.1, -0.6)), mao_d=peito(-6, 26, -8, (0.6, 0.1, 0.8), (0, -1, 0), (-0.8, 0.1, -0.6)))),
    (1.10, "suave", dict(bacia=(0, -12, 47), quadril=(0, 0, 0), tronco=(-12, 48, -6), cabeca=(-10, 26, -8), pe_e=chao(18, 22, 8), pe_d=no_ar(-15, -48, 13, (0, 0.55, -0.83), (-0.1, 0.75, -0.65)))),
    (1.80, "suave", dict(tronco=(14, 40, 8), cabeca=(14, 10, 10), treme=(1.2,),
                         mao_e=peito(18, 14, 34, (-0.6, -0.3, 0.7), (-0.8, -0.3, -0.4), (0.7, 0.5, 0)), mao_d=peito(-18, 14, 34, (0.6, -0.3, 0.7), (0.8, -0.3, -0.4), (-0.7, 0.5, 0)))),
    (2.60, "suave", dict(tronco=(-6, 46, -4), cabeca=(0, 26, 0), treme=(1.4,), bacia=(0, -10, 46), pe_e=chao(18, 22, 8), pe_d=no_ar(-15, -48, 13, (0, 0.55, -0.83), (-0.1, 0.75, -0.65)))),
    (3.60, "suave", dict(FLUTUA, bacia=(0, 0, 138), tronco=(0, -26, 0), cabeca=(0, -34, 0), treme=(1.0,), dedos=(0, 0.6, 0, 0.6),
                         mao_e=peito(60, -10, 8, (0.8, -0.1, 0.55), (0.1, 0.9, 0.4), (0.3, -0.8, -0.5)), mao_d=peito(-60, -10, 8, (-0.8, -0.1, 0.55), (-0.1, 0.9, 0.4), (-0.3, -0.8, -0.5)))),
    (5.55, "suave", dict(FLUTUA, bacia=(0, 0, 146), tronco=(0, -30, 0), treme=(1.6,))),
    (5.70, "reto", dict(cabeca=(0, -36, 0), treme=(0,))),
    (5.95, "sai", dict(bacia=(0, 2, 70), quadril=(0, -4, 0), tronco=(0, 32, 0), cabeca=(0, 10, 0), pe_e=chao(16, 16, 12), pe_d=chao(-16, -12, 34, 0, 4), olha=(0.4,), dedos=(0, 0.8, 0, 0.8),
                       mao_e=peito(46, 4, -34, (0.5, 0.3, -0.7), (-0.6, 0.4, -0.5), (0.6, -0.7, 0.2)), mao_d=peito(-46, 4, -34, (-0.5, 0.3, -0.7), (0.6, 0.4, -0.5), (-0.6, -0.7, 0.2)))),
    (6.60, "suave", MANTO)], 0.15, 0.15)
# A proteção: os dois braços abertos para o alto, segurando a esfera por dentro. Fica respirando.
GUARDADO = dict(bacia=(0, 0, 86), quadril=(0, 0, 0), tronco=(0, -6, 0), cabeca=(0, 2, 0), olha=(0.9,), pe_e=chao(17, 10, 14), pe_d=chao(-17, -8, 26), dedos=(0, 0.2, 0, 0.2),
                mao_e=peito(44, 20, 38, (0.35, 0.1, 0.93), (0.75, 0.5, -0.3), (0.6, -0.3, -0.7)), mao_d=peito(-44, 20, 38, (-0.35, 0.1, 0.93), (-0.75, 0.5, -0.3), (-0.6, -0.3, -0.7)))
protecao = cena("Feiticeiro_Protecao", [
    (0.00, "reto", MANTO),
    (0.22, "suave", dict(bacia=(0, -2, 78), tronco=(0, 26, 0), cabeca=(0, 10, 0), mao_e=peito(-8, 30, -10, (-0.6, 0.4, 0.7), (0, -1, 0), (0.8, 0, -0.6)), mao_d=peito(8, 34, -14, (0.6, 0.4, 0.7), (0, -1, 0), (-0.8, 0, -0.6)))),
    (0.40, "sai", GUARDADO),
    (1.20, "suave", dict(GUARDADO, treme=(0.25,), bacia=(0, 0, 84))),
    (2.00, "suave", dict(GUARDADO, treme=(0.25,)))], 0.10, 0.20, True)

# d) O Golpe Conjunto, Dragão e Montanha (2 s; o estouro acerta a 1,2 s). O Shen crava o pé do bastão e ergue a coluna com ele;
# o Long junta o fogo embaixo, acende a coluna de baixo para cima e a empurra.
conjunto_do_shen = golpe("GolpeConjunto", [
    (0.00, *NA_GUARDA, "reto"),
    (0.26, corpo(-6, -8, (0, -4, 94), (17, 24, 10), (-18, -22, 42), (0, 4)), (-14, 26, 158), (0.02, 0.05, 1.0), 36, "suave"),
    (0.40, corpo(0, 30, (0, 6, 62), (22, 34, 18), (-24, -22, 45)), (-8, 44, 62), (0.0, 0.03, 1.0), 34, "sai"),
    (0.50, corpo(0, 32, (0, 6, 60), (22, 34, 18), (-24, -22, 45)), (-8, 44, 60), (0.0, 0.03, 1.0), 34, "chega"),
    (0.95, corpo(0, -14, (0, -2, 92), (20, 32, 16), (-22, -22, 45)), (-10, 34, 172), (0.55, 0.05, 0.83), 40, "suave"),
    (1.12, corpo(0, -18, (0, -5, 93), (20, 32, 16), (-22, -22, 45)), (-10, 30, 178), (0.62, 0.0, 0.78), 40, "suave"),
    (1.20, corpo(4, 22, (0, 14, 74), (20, 44, 12), (-22, -28, 45)), (-14, 56, 112), (0.90, 0.40, 0.10), 40, "sai"),
    (1.60, corpo(4, 20, (0, 13, 75), (20, 44, 12), (-22, -28, 45)), (-14, 54, 113), (0.90, 0.40, 0.10), 40, "suave"),
    (2.00, *NA_GUARDA, "suave")], 0.15, entrada=0.08)
conjunto_do_long = cena("Long_GolpeConjunto", [
    (0.00, "reto", {**FIRME_L, **GUARDA}),
    (0.42, "suave", dict(bacia=(-4, -14, 66), quadril=(40, 0, 0), tronco=(-34, 14, -4), pe_e=chao(18, 28, 6), pe_d=chao(-20, -28, 60), dedos=(0, 0.5, 0, 0.5), treme=(0.3,),
                         mao_e=peito(-20, 26, -26, (-0.4, 0.8, 0.2), (0.0, -0.2, -0.97), (0.7, -0.1, -0.6)), mao_d=peito(-28, 16, -46, (-0.1, 0.9, 0.2), (0.0, 0.0, 0.99), (-0.7, -0.7, 0)))),
    (0.58, "suave", dict(bacia=(-4, -16, 64), treme=(0.6,))),
    (0.92, "sai", dict(bacia=(0, 6, 90), quadril=(-6, 0, 0), tronco=(14, -10, 0), pe_e=chao(16, 32, 6), treme=(0,), dedos=(0, 0.2, 0, 0.2),
                       mao_e=peito(20, 40, 36, (0, 0.4, 0.9), (0, 0.9, -0.4), (0.8, 0, -0.6)), mao_d=peito(-16, 46, 40, (0, 0.4, 0.9), (0, 0.9, -0.4), (-0.8, 0, -0.6)))),
    (1.08, "suave", dict(bacia=(0, -10, 80), quadril=(6, 0, 0), tronco=(-4, 2, 0), mao_e=peito(17, 20, -8, (0.1, 0.3, 0.95), (0, 0.95, -0.3), (0.8, -0.5, -0.4)), mao_d=peito(-17, 20, -8, (-0.1, 0.3, 0.95), (0, 0.95, -0.3), (-0.8, -0.5, -0.4)))),
    (1.20, "sai", dict(bacia=(0, 22, 74), quadril=(4, 0, 0), tronco=(-4, 16, 0), pe_e=chao(17, 50, 5), pe_d=chao(-19, -26, 45, 0, 4), dedos=(0, 0.1, 0, 0.1),
                       mao_e=peito(11, 57, 6, (0.25, 0.15, 0.96), (0, 0.98, -0.15), (0.9, 0, -0.4)), mao_d=peito(-11, 57, 6, (-0.25, 0.15, 0.96), (0, 0.98, -0.15), (-0.9, 0, -0.4)))),
    (1.60, "suave", dict(bacia=(0, 20, 75), tronco=(-4, 14, 0), treme=(0.3,))),
    (2.00, "suave", {**FIRME_L, **GUARDA, "treme": (0,)})], 0.08, 0.15)

# ── 3. Os materiais e os efeitos ─────────────────────────────────────────────────────────────────────────
exec(trecho("montar-pc09.py", "# ── 7. O vento e a poeira do bastão", "m_rastro = material("))      # RAJADA, ADITIVO e o ruído
exec("class Fita" + DO_09.split("class Fita")[1].split("# Presa na mão")[0])
exec("class Luz" + DO_12.split("class Luz")[1].split("# A brasa por dentro")[0])                # e APAGA, a curva do clarão que morre
exec("FITA_DE_FOGO = " + DO_12.split("FITA_DE_FOGO = ")[1].split("BRILHO_DA_BRASA = ")[0])
m_chama, m_brasa, m_calor, m_poeira, m_lasca, m_vento, m_fio, m_brilho, m_rachadura, m_fumaca = (carregar(EFEITOS + "/" + n) for n in (
    "M_Sopro_Chama", "M_Sopro_Brasa", "M_Sopro_Calor", "M_Bastao_Poeira", "M_Bastao_Lasca", "M_Bastao_Vento", "M_Bastao_Fio", "M_Fogo_Brilho",
    "M_Montanha_Rachadura", "M_Caveira_Fumaca"))
ns_montanha, ns_garra, ns_poeira = (carregar(EFEITOS + "/" + n) for n in ("NS_MontanhaQueCai", "NS_GarraDeFogo", "NS_PoeiraDoBastao"))

# O fogo das almas: o mesmo do Long com a cor da caveira, um verde de osso, quase branco no miolo.
VERDE = (0.30, 1.0, 0.42)
ALMAS = FITA_DE_FOGO
for de, para in (("float3(0.55, 0.035, 0.004), float3(1, 0.2, 0.02)", "float3(0.004, 0.16, 0.035), float3(0.05, 0.75, 0.16)"), ("float3(1, 0.55, 0.16)", "float3(0.62, 1, 0.66)")):
    if ALMAS.count(de) != 1:
        raise RuntimeError("a FITA_DE_FOGO mudou: não achei a cor " + de)
    ALMAS = ALMAS.replace(de, para)
m_almas = material("M_Almas_Fita", de_fita(ALMAS), two_sided=True, **ADITIVO)
m_alma = material("M_Almas_Brasa", de_luz("float m = saturate(1 - length(UV * 2 - 1)); return float3(0.22, 1, 0.36) * m * m * 14 * (1 - Idade * Idade) * Forca;", 3.0), **ADITIVO)
m_raio = material("M_Raio_Fita", de_fita("""
float meio = 1 - abs(UV.y * 2 - 1);
return (float3(0.72, 1, 0.80) * pow(meio, 7) * 26 + float3(0.10, 0.85, 0.30) * pow(meio, 2) * 2.2) * pow(saturate(1 - Idade), 1.6) * Forca;
"""), two_sided=True, **ADITIVO)


def do_lugar(m):
    """O lugar de cada ponto na peça, em cm: a pedra e a fumaça ficam nela quando ela anda."""
    return no(m, unreal.MaterialExpressionLocalPosition, -900, 0), ""


def do_numero(m, nome, valor, y):
    return no(m, unreal.MaterialExpressionScalarParameter, -900, y, parameter_name=nome, default_value=valor), ""


# A pedra e a coluna: a mesma rocha, com veios fundos. O Fogo acende os veios do pé até o alto (APDSColunaDoConjunto).
ROCHA = GRAO + """
float2 a = float2(Lugar.x + Lugar.y * 0.6, Lugar.z), b = float2(Lugar.y - Lugar.x * 0.6, Lugar.z);
float grao = (s.f(a * 0.11) + s.f(b * 0.11 + 31)) * 0.5;
float veio = 1 - smoothstep(0.0, 0.09, abs((s.f(a * 0.030 + 7) + s.f(b * 0.030 + 53)) * 0.5 - 0.5));
"""
ACESA = ROCHA + """
float aceso = smoothstep(0.0, 0.22, Fogo * 1.35 - saturate(Lugar.z / 330) + (grao - 0.5) * 0.25);
float pulsa = 0.8 + 0.2 * sin(Tempo * 19 + Lugar.z * 0.06);
return (float3(1, 0.30, 0.045) * veio * 22 + float3(0.7, 0.05, 0.005) * smoothstep(0.35, 0.75, grao) * 1.6) * aceso * pulsa;
"""


def de_rocha(m):
    dela = {"Lugar": do_lugar(m)}
    acesa = dict(dela, Fogo=do_numero(m, "Fogo", 0.0, 200), Tempo=(no(m, unreal.MaterialExpressionTime, -900, 300), ""))
    for codigo, entradas, tipo, saida, y in ((ROCHA + "return lerp(float3(0.050, 0.046, 0.040), float3(0.19, 0.175, 0.150), grao) * (1 - 0.75 * veio);", dela, TRES, "BASE_COLOR", 0),
                                             (ROCHA + "return 0.95 - 0.15 * grao;", dela, UM, "ROUGHNESS", 200), (ACESA, acesa, TRES, "EMISSIVE_COLOR", 400)):
        me.connect_material_property(conta(m, codigo, tipo, entradas, y), "", getattr(unreal.MaterialProperty, "MP_" + saida))


m_rocha = material("M_Rocha", de_rocha)

# O corpo de sombra do Feiticeiro: um vulto que se desfaz em fiapos que sobem, com a beira verde. É recorte (não vidro): assim
# ele tem sombra e profundidade, e a fumaça de verdade (NS_CorpoDeSombra) cobre os furos.
VULTO = GRAO + """
float2 onde = float2(Lugar.x + Lugar.y * 0.7, Lugar.z);
float fio = s.f(float2(onde.x * 0.050, onde.y * 0.022 - Tempo * 0.55) + s.f(onde * 0.03 + Tempo * 0.2) * 1.3);
"""


def de_sombra_viva(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    beira = no(m, unreal.MaterialExpressionFresnel, -900, 500, exponent=2.2, base_reflect_fraction=0.0), ""
    dela = {"Lugar": do_lugar(m), "Tempo": (no(m, unreal.MaterialExpressionTime, -900, 300), ""), "Beira": beira}
    fura = "float grade = frac(52.9829 * frac(dot(floor(Parameters.SvPosition.xy), float2(0.06711056, 0.00583715)))); return fio * 1.5 + 0.18 - Beira * 0.55 - grade * 0.45;"
    luz = "return float3(0.05, 0.55, 0.14) * (pow(saturate(Beira), 1.5) * 0.9 + smoothstep(0.62, 0.80, fio) * 0.35);"
    for codigo, tipo, saida, y in ((fura, UM, "OPACITY_MASK", 0), (luz, TRES, "EMISSIVE_COLOR", 200), ("return float3(0.006, 0.010, 0.007) * (0.4 + fio);", TRES, "BASE_COLOR", 400)):
        me.connect_material_property(conta(m, VULTO + codigo, tipo, dela, y), "", getattr(unreal.MaterialProperty, "MP_" + saida))
    me.connect_material_property(no(m, unreal.MaterialExpressionConstant, -300, 600, r=0.9), "", unreal.MaterialProperty.MP_ROUGHNESS)


m_vulto = material("M_CorpoDeSombra", de_sombra_viva, blend_mode=unreal.BlendMode.BLEND_MASKED, two_sided=True, opacity_mask_clip_value=0.33)

# A proteção: quase nada de frente, acesa na beira, com anéis que descem. Abre em 0,35 s (Ergueu) e o golpe que ela segura a
# acende inteira por um instante (Batida). As duas são horas do mundo (APDSInimigo).
CASCA = GRAO + """
float abre = saturate((Tempo - Ergueu) / 0.35), bate = exp(-max(0, Tempo - Batida) * 7);
float2 volta = float2(atan2(Lugar.y, Lugar.x) * 1.9099, Lugar.z * 0.05);
float fio = s.f(float2(volta.x * 2, volta.y * 3 + Tempo * 0.5));
float anel = pow(saturate(sin(Lugar.z * 0.42 + Tempo * 2.2 + fio * 2.5)), 12);
float sobe = smoothstep(0.0, 0.12, abre * 1.15 - (Lugar.z / 100 + 0.5));
float forca = pow(saturate(Beira), 1.4) * (0.55 + 0.9 * fio) + anel * 0.16 + bate * (0.25 + 0.9 * fio);
return lerp(float3(0.05, 0.75, 0.20), float3(0.75, 1, 0.80), saturate(bate + pow(saturate(Beira), 5) * 0.6)) * forca * sobe * 2.4;
"""


def de_casca(m):
    beira = no(m, unreal.MaterialExpressionFresnel, -900, 500, exponent=2.6, base_reflect_fraction=0.02), ""
    luz = conta(m, CASCA, TRES, {"Lugar": do_lugar(m), "Tempo": (no(m, unreal.MaterialExpressionTime, -900, 100), ""), "Beira": beira,
                                 "Ergueu": do_numero(m, "Ergueu", -100.0, 200), "Batida": do_numero(m, "Batida", -100.0, 300)}, 0)
    me.connect_material_property(luz, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)


m_casca = material("M_Protecao", de_casca, **ADITIVO)

NO_ALTO = (0.0, 0.0, 1.0)
# O grito é ar e poeira: o ar que treme em roda e o pó que corre rente ao chão.
s = sistema("NS_Grito")
Emissor(s, "Ar", "OmnidirectionalBurst", m_calor).por(RAJADA, Spawn_Count=22).corpo(
    (0.25, 0.50), (90.0, 150.0), 25.0, (700.0, 1300.0), freio=2.4, cresce=(0.7, 2.4), forca=1.0)
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=54).corpo(
    (0.5, 1.2), (60.0, 130.0), 30.0, (600.0, 1500.0), peso=20.0, freio=3.6, cresce=(0.6, 2.4), forca=0.75)
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=26).corpo(
    (0.4, 0.9), (1.5, 4.0), 30.0, (300.0, 1000.0), peso=-980.0, freio=0.6)
ns_grito = fechar(s)

# O golpe no Gigante tira lascas e pó dele; no corpo de sombra, só fumaça. O X do efeito é para onde o golpe vai.
s = sistema("NS_Lascas")
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=30).corpo(
    (0.4, 0.9), (2.0, 7.0), 9.0, (160.0, 640.0), peso=-980.0, freio=0.4)
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=9).corpo(
    (0.35, 0.8), (28.0, 62.0), 9.0, (30.0, 220.0), peso=-60.0, freio=2.8, cresce=(0.7, 2.0), forca=0.85)
ns_lascas = fechar(s)
s = sistema("NS_SombraFerida")
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=15).corpo(
    (0.3, 0.9), (26.0, 62.0), 10.0, (60.0, 380.0), peso=50.0, freio=3.0, cresce=(0.8, 1.9), forca=0.9)
Emissor(s, "Almas", "OmnidirectionalBurst", m_alma).por(RAJADA, Spawn_Count=20).corpo(
    (0.25, 0.7), (1.2, 3.0), 8.0, (120.0, 520.0), peso=80.0, freio=2.0)
ns_sombra_ferida = fechar(s)

# O corpo de sombra solta fumaça o tempo todo; preso no meio das costas.
s = sistema("NS_CorpoDeSombra")
Emissor(s, "Fumaca", "Fountain", m_fumaca).por("SpawnRate", SpawnRate=44.0).corpo(
    (0.6, 1.4), (34.0, 78.0), 38.0, (0.0, 40.0), peso=70.0, freio=1.0, cresce=(0.7, 1.7), forca=0.75)
Emissor(s, "Almas", "Fountain", m_alma).por("SpawnRate", SpawnRate=16.0).corpo(
    (0.6, 1.5), (1.0, 2.4), 48.0, (5.0, 50.0), peso=90.0, freio=1.0)
ns_corpo_de_sombra = fechar(s)

# A Chama das Almas: três fitas que abrem em roda, do chão para fora, até os 3 m do golpe.
s = sistema("NS_ChamaDasAlmas")
for n, fase in enumerate((0.0, 2.094, 4.189)):
    a, aro = "(%.3f + 11.0 * Emitter.Age)" % fase, "lerp(40.0, 270.0, saturate(Emitter.Age / 0.26))"
    Fita(s, "Almas%d" % (n + 1), m_almas, 58.0, 0.34, onde="float3(cos(%s) * %s, sin(%s) * %s, 40.0 + 60.0 * saturate(Emitter.Age / 0.26))" % (a, aro, a, aro),
         quantos=240.0, no_dono=True, forca=1.3)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=30).corpo(
    (0.4, 1.0), (55.0, 110.0), 30.0, (300.0, 900.0), peso=60.0, freio=3.4, cresce=(0.7, 2.0), forca=0.8)
Emissor(s, "Brasas", "OmnidirectionalBurst", m_alma).por(RAJADA, Spawn_Count=90).corpo(
    (0.4, 1.0), (1.6, 3.6), 30.0, (260.0, 1100.0), peso=260.0, freio=2.0)
ns_chama = fechar(s)

# O raio: dois fios que quebram a cada ponto e um clarão na ponta. Anda 22 m por segundo.
QUEBRA = "Engine.Owner.SystemYAxis * (rand(1.0) - 0.5) * %.1f + Engine.Owner.SystemZAxis * (rand(1.0) - 0.5) * %.1f"
s = sistema("NS_RastroDoRaio")
Fita(s, "Fio", m_raio, 13.0, 0.20, onde=QUEBRA % (26.0, 26.0), quantos=150.0)
Fita(s, "Galho", m_raio, 6.0, 0.14, onde=QUEBRA % (74.0, 74.0), quantos=95.0, forca=0.8)
Emissor(s, "Ponta", "Fountain", m_alma).por("SpawnRate", SpawnRate=120.0).corpo((0.05, 0.10), (34.0, 60.0), 4.0, (0.0, 20.0), forca=0.5)
Emissor(s, "Faiscas", "Fountain", m_alma).por("SpawnRate", SpawnRate=120.0).corpo((0.15, 0.45), (1.2, 2.8), 12.0, (40.0, 320.0), peso=-300.0, freio=1.5)
ns_raio = fechar(s)
s = sistema("NS_RaioAcerta")
Emissor(s, "Clarao", "OmnidirectionalBurst", m_alma).por(RAJADA, Spawn_Count=1).corpo((0.12, 0.12), (190.0, 210.0), 0.5, (0.0, 1.0), forca="0.5 * " + APAGA)
Emissor(s, "Faiscas", "OmnidirectionalBurst", m_alma).por(RAJADA, Spawn_Count=60).corpo(
    (0.2, 0.7), (1.4, 3.4), 6.0, (240.0, 1000.0), peso=-500.0, freio=1.7)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=8).corpo(
    (0.4, 0.9), (30.0, 64.0), 10.0, (30.0, 160.0), peso=60.0, freio=2.4, cresce=(0.8, 1.9), forca=0.7)
ns_raio_acerta = fechar(s)

s = sistema("NS_RastroDaPedra")
Emissor(s, "Po", "Fountain", m_poeira).por("SpawnRate", SpawnRate=60.0).corpo(
    (0.3, 0.8), (26.0, 56.0), 18.0, (0.0, 50.0), peso=-40.0, freio=1.4, cresce=(0.7, 1.8), forca=0.7)
Emissor(s, "Lascas", "Fountain", m_lasca).por("SpawnRate", SpawnRate=46.0).corpo((0.3, 0.7), (1.2, 4.0), 22.0, (10.0, 120.0), peso=-980.0, freio=0.4)
ns_rastro_da_pedra = fechar(s)
s = sistema("NS_PedraEstoura")
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=22).corpo(
    (0.5, 1.2), (60.0, 130.0), 20.0, (100.0, 520.0), peso=40.0, freio=3.2, cresce=(0.7, 2.2), forca=0.95)
Emissor(s, "Cacos", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=22).corpo(
    (0.6, 1.2), (8.0, 20.0), 14.0, (200.0, 720.0), peso=-980.0, freio=0.2)
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=50).corpo(
    (0.4, 1.0), (2.0, 7.0), 14.0, (260.0, 980.0), peso=-980.0, freio=0.3)
ns_pedra_estoura = fechar(s)

# As lâminas da Grão-Presa cortam o ar: quatro fios, um por lâmina, 26 cm além dos nós dos dedos.
s = sistema("NS_LaminasNoAr")
for n, k in enumerate((-6.0, -2.0, 2.0, 6.0)):
    Fita(s, "Fio%d" % (n + 1), m_fio, 4.5, 0.17, onde="Engine.Owner.SystemZAxis * %.1f" % k, quantos=140.0, forca=1.2)
Fita(s, "Vento", m_vento, 34.0, 0.15, onde="float3(0.0, 0.0, 0.0)", quantos=110.0, forca=0.7)
ns_laminas = fechar(s)

# A transformação: a fumaça roda em volta dele cada vez mais alto durante os 5,9 s, e estoura quando ele volta ao chão.
s = sistema("NS_Transformacao")
for n, fase in enumerate((0.0, 2.094, 4.189)):
    a = "(%.3f + Emitter.Age * (2.0 + Emitter.Age * 0.9))" % fase
    Fita(s, "Almas%d" % (n + 1), m_almas, 30.0, 0.55, onde="float3(cos(%s) * 95.0, sin(%s) * 95.0, 20.0 + 95.0 * (1.0 + sin(Emitter.Age * 1.7 + %.3f)))" % (a, a, fase),
         quantos=140.0, no_dono=True, forca="0.35 + saturate(Emitter.Age / 5.0)")
Emissor(s, "Fumaca", "Fountain", m_fumaca).por("SpawnRate", SpawnRate=70.0).corpo(
    (0.7, 1.6), (60.0, 130.0), 75.0, (0.0, 60.0), peso=130.0, freio=1.0, cresce=(0.7, 1.7), forca=0.8)
Emissor(s, "Brasas", "Fountain", m_alma).por("SpawnRate", SpawnRate=80.0).corpo((0.6, 1.5), (1.4, 3.2), 95.0, (10.0, 90.0), peso=320.0, freio=0.8)
Emissor(s, "Pedrinhas", "Fountain", m_lasca).por("SpawnRate", SpawnRate=26.0).corpo((0.7, 1.4), (1.5, 5.0), 100.0, (0.0, 30.0), peso=170.0, freio=0.8)
ns_transformacao = fechar(s)
s = sistema("NS_CorpoDeVolta")
Emissor(s, "Clarao", "OmnidirectionalBurst", m_alma).por(RAJADA, Spawn_Count=1).corpo((0.22, 0.22), (420.0, 440.0), 0.5, (0.0, 1.0), forca="0.45 * " + APAGA)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=60).corpo(
    (0.5, 1.4), (90.0, 180.0), 40.0, (200.0, 1100.0), peso=50.0, freio=3.4, cresce=(0.8, 2.2), forca=0.95)
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=40).corpo(
    (0.6, 1.3), (70.0, 140.0), 30.0, (500.0, 1200.0), peso=20.0, freio=3.8, cresce=(0.6, 2.4), forca=0.8)
Emissor(s, "Brasas", "OmnidirectionalBurst", m_alma).por(RAJADA, Spawn_Count=130).corpo(
    (0.4, 1.3), (1.6, 4.0), 30.0, (300.0, 1500.0), peso=-200.0, freio=1.8)
ns_corpo_de_volta = fechar(s)

# O Golpe Conjunto. A coluna é uma malha (BP_ColunaDoConjunto); aqui, o chão que ela rompe e o fogo que sobe por ela.
SUBIU = "saturate((Emitter.Age - 0.22) / 0.53)"
s = sistema("NS_ConjuntoErgue")
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=40).corpo(
    (0.6, 1.3), (70.0, 140.0), 50.0, (180.0, 700.0), peso=60.0, freio=3.4, cresce=(0.6, 2.2), forca=0.9)
Emissor(s, "Cacos", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=60).corpo(
    (0.6, 1.2), (5.0, 17.0), 60.0, (240.0, 860.0), peso=-1100.0, freio=0.2)
for n, fase in enumerate((0.0, 3.1416)):
    a = "(%.3f - 15.0 * Emitter.Age)" % fase
    Fita(s, "Fogo%d" % (n + 1), carregar(EFEITOS + "/M_Fogo_Fita"), 60.0, 0.30, quantos=240.0, forca="1.4 * step(0.22, Emitter.Age) * step(Emitter.Age, 0.80)",
         onde="float3(cos(%s) * lerp(110.0, 45.0, %s), sin(%s) * lerp(110.0, 45.0, %s), lerp(10.0, 350.0, %s))" % (a, SUBIU, a, SUBIU, SUBIU))
Luz(s, "Luz", 0.80, 900.0, 1600.0, "pow(Particles.NormalizedAge, 1.5)")
ns_ergue = fechar(s)
s = sistema("NS_ConjuntoEstoura")
Emissor(s, "Clarao", "OmnidirectionalBurst", m_brilho).por(RAJADA, Spawn_Count=1).corpo((0.26, 0.26), (900.0, 940.0), 0.5, (0.0, 1.0), forca="0.55 * " + APAGA)
Emissor(s, "Chamas", "OmnidirectionalBurst", m_chama).por(RAJADA, Spawn_Count=110).corpo(
    (0.30, 0.75), (90.0, 210.0), 70.0, (500.0, 2100.0), peso=200.0, freio=3.0, cresce=(0.7, 1.4), forca=1.1)
Emissor(s, "Anel", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=80).corpo(
    (0.9, 2.0), (110.0, 230.0), 60.0, (900.0, 2400.0), peso=30.0, freio=3.2, cresce=(0.6, 2.4), forca=0.9)
Emissor(s, "Ar", "OmnidirectionalBurst", m_calor).por(RAJADA, Spawn_Count=24).corpo(
    (0.3, 0.6), (160.0, 260.0), 60.0, (900.0, 1900.0), freio=2.2, cresce=(0.7, 2.2))
Emissor(s, "Pedras", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=70).corpo(
    (0.9, 1.8), (12.0, 34.0), 70.0, (420.0, 1500.0), peso=-980.0, freio=0.15)
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=150).corpo(
    (0.6, 1.5), (3.0, 10.0), 70.0, (500.0, 1900.0), peso=-980.0, freio=0.3)
Emissor(s, "Brasas", "OmnidirectionalBurst", m_brasa).por(RAJADA, Spawn_Count=220).corpo(
    (0.8, 2.4), (1.6, 4.2), 60.0, (400.0, 1900.0), peso=-160.0, freio=1.4)
Luz(s, "Luz", 0.7, 1800.0, 6000.0, APAGA)
ns_estoura = fechar(s)

# ── 4. O que voa e a coluna ──────────────────────────────────────────────────────────────────────────────
bp_pedra, padrao = blueprint("BP_Pedra", EFEITOS, unreal.PDSProjetil)
por_campos(padrao.get_editor_property("malha"), static_mesh=sm_pedra, override_materials=[m_rocha], relative_scale3d=unreal.Vector(1.5, 1.5, 1.5))
padrao.get_editor_property("esfera").set_editor_property("sphere_radius", 38.0)
padrao.get_editor_property("efeito").set_editor_property("asset", ns_rastro_da_pedra)
por_campos(padrao, giro_da_malha=unreal.Rotator(90, -430, 0), intensidade_da_luz=0.0, efeito_de_impacto=ns_pedra_estoura,
           som_de_disparo=SOM["S_Perna_Vento"], som_de_impacto=SOM["S_Racha_Chao"], marca_no_chao=m_rachadura, raio_da_marca=90.0)
guardar(bp_pedra)
bp_raio, padrao = blueprint("BP_Raio", EFEITOS, unreal.PDSProjetil)
padrao.get_editor_property("esfera").set_editor_property("sphere_radius", 24.0)
padrao.get_editor_property("efeito").set_editor_property("asset", ns_raio)
por_campos(padrao.get_editor_property("luz"), light_color=unreal.Color(r=120, g=255, b=150, a=255), attenuation_radius=900.0)
por_campos(padrao, intensidade_da_luz=26000.0, tremeluzir=0.6, efeito_de_impacto=ns_raio_acerta, som_de_disparo=SOM["S_Raio"], som_de_impacto=SOM["S_Caveira_Estoura"],
           marca_no_chao=carregar(EFEITOS + "/M_Sopro_Queimado"), raio_da_marca=70.0)
guardar(bp_raio)
bp_coluna, padrao = blueprint("BP_ColunaDoConjunto", EFEITOS, unreal.PDSColunaDoConjunto)
por_campos(padrao.get_editor_property("malha"), static_mesh=sm_coluna, override_materials=[m_rocha])
guardar(bp_coluna)

# ── 5. Cada efeito e cada som na sua hora ────────────────────────────────────────────────────────────────
for nome in ("avisos", "soa"):
    exec("def %s(" % nome + DO_09.split("def %s(" % nome)[1].split("\n\n\n")[0])
exec("def toca(" + DO_12.split("def toca(")[1].split("\n\n\n")[0])


def lamina(mao, de, ate):
    """O corte no ar das lâminas dessa mão; na esquerda, o espaço do osso é o espelho."""
    sinal = 1.0 if mao == "hand_r" else -1.0
    return (de, ate - de, ns_laminas, dict(socket_name=mao, location_offset=unreal.Vector(*(sinal * 26.0 * c for c in DEDOS))))


def no_piso(quando, efeito, y=0.0, z=8.0, tamanho=None):
    """O efeito rente ao chão, y cm à frente dos pés; com `tamanho`, a laje também racha ali. Vai na escala do corpo."""
    saida = [(quando, None, efeito, dict(location_offset=unreal.Vector(0.0, y, z)))]
    return saida + ([(quando, None, m_rachadura, dict(lugar=unreal.Vector(0.0, y, 0.0), tamanho=tamanho, abre=0.10))] if tamanho else [])


avisos(presa1, lamina("hand_r", 0.10, 0.30), *soa("S_Perna_Vento", 0.11))
avisos(presa2, lamina("hand_l", 0.08, 0.30), toca("S_Perna_Vento", 0.09, 1.0, 1.1))
avisos(bote, lamina("hand_l", 0.12, 0.48), lamina("hand_r", 0.12, 0.48), toca("S_Rugido", 0.0, 0.5, 1.35), toca("S_Perna_Vento", 0.12, 1.0, 0.85),
       *no_piso(0.12, ns_poeira, -30.0))
avisos(pancada_da_presa, lamina("hand_l", 0.44, 0.58), lamina("hand_r", 0.44, 0.58), toca("S_Rugido", 0.12, 0.45, 1.2), *soa("S_Perna_Vento", 0.44),
       *no_piso(0.55, ns_montanha, 62.0, tamanho=95.0), *soa("S_Bastao_Chao", 0.55))
avisos(salto_da_presa, lamina("hand_l", 0.36, 0.53), lamina("hand_r", 0.36, 0.53), *no_piso(0.10, ns_poeira), toca("S_Rugido", 0.08, 0.6, 1.25),
       *no_piso(0.50, ns_montanha, 62.0, tamanho=110.0), *soa("S_Racha_Chao", 0.50))
avisos(retalho, lamina("hand_l", 0.03, 0.22), lamina("hand_r", 0.03, 0.22), toca("S_Perna_Vento", 0.02, 1.0, 1.2), toca("S_Perna_Vento", 0.07, 0.8, 1.05))
avisos(grito_da_presa, *no_piso(0.30, ns_grito, z=70.0), *soa("S_Rugido", 0.26), toca("S_Onda_Do_Grito", 0.30, 0.6))
avisos(soco_do_gigante, toca("S_Pedra_Corre", 0.02, 0.25, 0.8), toca("S_Perna_Vento", 0.30, 1.0, 0.65))
avisos(pancada_do_gigante, toca("S_Ronco_De_Pedra", 0.05, 0.45, 1.2), toca("S_Perna_Vento", 0.48, 1.0, 0.6), *no_piso(0.60, ns_montanha, 62.0, tamanho=130.0),
       *soa("S_Racha_Chao", 0.60))
avisos(pisada, toca("S_Pedra_Corre", 0.05, 0.3, 0.8), *no_piso(0.70, ns_montanha, 26.0, tamanho=200.0), toca("S_Racha_Chao", 0.70, 1.0, 0.8), toca("S_Onda_Do_Grito", 0.70, 0.6, 0.7))
avisos(pedrada, *no_piso(0.18, ns_poeira, 46.0), toca("S_Pedra_Bate", 0.18, 1.0, 0.8), toca("S_Ronco_De_Pedra", 0.24, 0.4, 1.3))
avisos(grito_do_gigante, *no_piso(0.45, ns_grito, z=70.0), *soa("S_Ronco_De_Pedra", 0.30), toca("S_Onda_Do_Grito", 0.45, 0.8, 0.75))
avisos(rendicao, *no_piso(0.88, ns_montanha, 0.0, tamanho=90.0), toca("S_Racha_Chao", 0.88, 0.8, 0.85), toca("S_Pedra_Bate", 1.55, 0.7, 0.7),
       toca("S_Ronco_De_Pedra", 0.05, 0.5, 0.7))
avisos(palma, toca("S_Perna_Vento", 0.08, 0.7, 1.15))
avisos(chama_das_almas, (0.36, 0.28, ns_chama, {}), toca("S_Folego_Puxa", 0.08, 0.7, 0.8), toca("S_Coluna", 0.36, 0.9, 0.85))
avisos(caveira_, toca("S_Folego_Puxa", 0.08, 0.6, 0.8))
avisos(raio_, toca("S_Protecao_Ergue", 0.05, 0.4, 1.5))
avisos(grito_do_feiticeiro, *no_piso(0.28, ns_grito, z=70.0), *soa("S_Grito_Do_Vento", 0.24), toca("S_Onda_Do_Grito", 0.28, 0.7))
avisos(transformacao, (0.20, 5.70, ns_transformacao, {}), *soa("S_Transforma", 0.03), *no_piso(5.95, ns_corpo_de_volta, z=60.0, tamanho=170.0))
avisos(protecao, *soa("S_Protecao_Ergue", 0.02))
avisos(conjunto_do_shen, toca("S_Bastao_Vento", 0.26), *no_piso(0.40, ns_poeira, 44.0), *soa("S_Bastao_Chao", 0.40), toca("S_Folego_Puxa", 0.62, 0.8),
       toca("S_Bastao_Vento", 1.10), *soa("S_Folego_Solta", 1.14))
FOGO_NA_MAO = {"hand_l": (14.0, -6.0, 0.7), "hand_r": (-14.0, 6.0, -0.7)}
avisos(conjunto_do_long, *((0.30, 0.95, ns_garra, dict(socket_name=mao, location_offset=unreal.Vector(*onde))) for mao, onde in FOGO_NA_MAO.items()),
       toca("S_Folego_Puxa", 0.10), toca("S_Sopro_Disparo", 0.62, 0.7), *soa("S_Folego_Solta", 1.12))

# ── 6. Os três chefes ────────────────────────────────────────────────────────────────────────────────────
E = unreal.PDSEtapaDoChefe
ANDAR = carregar(MANNY + "/Unarmed/ABP_Unarmed").generated_class()
da_sombra = unreal.get_default_object(carregar(LUTADORES + "/BP_Sombra").generated_class()).get_editor_property("combate")
do_bruto = unreal.get_default_object(carregar(LUTADORES + "/BP_Bruto").generated_class()).get_editor_property("combate")
ns_fumaca, s_fumaca = carregar(EFEITOS + "/NS_FumacaDeSombra"), carregar(SONS + "/S_Fumaca")
voa_caveira = carregar(EFEITOS + "/BP_Caveira").generated_class()


def escala_de(id_):
    """A coluna Escala da tabela: a cápsula e a malha têm de combinar com ela."""
    linhas = [l for l in csv.DictReader(open(RAIZ + "Data/Lutadores.csv", encoding="utf-8")) if l["Name"] == id_]
    return float(linhas[0]["Escala"])


def chefe(nome, id_, montagens, etapas, projeteis, **campos):
    bp, padrao_ = blueprint(nome, LUTADORES, unreal.PDSInimigo)
    corpo_de_manny(padrao_, None, escala_de(id_))
    por_campos(padrao_.get_editor_property("mesh"), skeletal_mesh_asset=carregar(SK[nome[3:]]), override_materials=[], anim_class=ANDAR)
    por_campos(padrao_.get_editor_property("combate"), montagens=montagens, instante_do_acerto={}, projeteis=projeteis, osso_do_projetil="hand_r",
               montagens_ao_ser_finalizado=do_bruto.get_editor_property("montagens_ao_ser_finalizado"),
               **{c: da_sombra.get_editor_property(c) for c in ("montagem_atingido", "montagem_bloqueio", "montagem_finalizado", "poses")})
    por_campos(padrao_, id_do_lutador=id_, montagens_das_etapas=etapas, **campos)
    dar_som(padrao_)
    guardar(bp)
    return bp


bp_presa = chefe("BP_GraoPresa", "graoPresa", {"soco1": presa1, "soco2": presa2, "investida": bote, "pancada": pancada_da_presa, "salto": salto_da_presa,
                                              "retalho": retalho}, {E.GRITANDO: grito_da_presa}, {}, estouro_do_grito=0.30)
bp_gigante = chefe("BP_Gigante", "gigante", {"soco1": soco_do_gigante, "pancada": pancada_do_gigante, "pisada": pisada, "pedra": pedrada},
                   {E.GRITANDO: grito_do_gigante, E.RENDIDO: rendicao}, {"pedra": bp_pedra.generated_class()}, estouro_do_grito=0.45)
por_campos(unreal.get_default_object(bp_gigante.generated_class()).get_editor_property("sangue"), efeito_das_lascas=ns_lascas)
por_campos(unreal.get_default_object(bp_gigante.generated_class()).get_editor_property("som"), impacto_de_corte=[SOM["S_Pedra_Bate"]])      # lâmina em pedra
guardar(bp_gigante)
bp_feiticeiro = chefe("BP_Feiticeiro", "feiticeiro", {"soco1": palma, "chama": chama_das_almas, "caveira": caveira_, "raio": raio_},
                      {E.GRITANDO: grito_do_feiticeiro, E.TRANSFORMANDO: transformacao, E.PROTEGIDO: protecao}, {"caveira": voa_caveira, "raio": bp_raio.generated_class()},
                      estouro_do_grito=0.28, classe_dos_invocados=carregar(LUTADORES + "/BP_Sombra").generated_class(), efeito_de_sumir=ns_fumaca, som_de_sumir=s_fumaca,
                      malha_da_protecao=carregar("/Engine/BasicShapes/Sphere"), material_da_protecao=m_casca, som_da_protecao=SOM["S_Protecao_Bate"], material_da_sombra=m_vulto,
                      efeito_da_sombra=ns_corpo_de_sombra)
por_campos(unreal.get_default_object(bp_feiticeiro.generated_class()).get_editor_property("sangue"), efeito_da_fumaca=ns_sombra_ferida)
guardar(bp_feiticeiro)

# O corte e o sangue de quem é de carne (montar-pc11.py). O Gigante não perde parte.
PARTES = "/Game/PunhosDeShaolin/Partes"
DO_CLA = ("GraoPresa", "Feiticeiro")
m_carne, m_osso, m_respingo, m_poca, ns_jato, ns_toco, ns_queima, ns_pingo = (carregar(EFEITOS + "/" + n) for n in (
    "M_Carne", "M_Osso", "M_Sangue_Respingo", "M_Sangue_Poca", "NS_Sangue_Jato", "NS_Sangue_Toco", "NS_Queima", "NS_Sangue_Pingo"))
exec(trecho("montar-pc11.py", "# ── 3. As partes", "unreal.log(").replace('(*DO_CLA, "Long", "Shen")', "DO_CLA"))

# ── 7. O Golpe Conjunto nos dois monges ──────────────────────────────────────────────────────────────────


def de_cena(quem, com_o_bastao_):
    """O outro monge do Conjunto a um: só o corpo dele, sem luta. A raiz olha para +X e a malha, para +Y."""
    do_bp = unreal.get_default_object(carregar(LUTADORES + "/BP_" + quem).generated_class()).get_editor_property("mesh")
    bp, _ = blueprint("BP_Cena_" + quem, LUTADORES, unreal.Actor)
    pecas = {str(F.get_variable_name(F.get_data(a))): a for a in subobjetos.k2_gather_subobject_data_for_blueprint(bp)}
    if "Corpo" not in pecas:
        raiz_dele = [a for a in subobjetos.k2_gather_subobject_data_for_blueprint(bp) if isinstance(F.get_associated_object(F.get_data(a)), unreal.SceneComponent)][0]
        alca, erro = subobjetos.add_new_subobject(unreal.AddNewSubobjectParams(
            parent_handle=raiz_dele, new_class=unreal.SkeletalMeshComponent.static_class(), blueprint_context=bp))
        if not erro.is_empty():
            raise RuntimeError("não pus o corpo no BP_Cena_%s: %s" % (quem, erro))
        subobjetos.rename_subobject(alca, unreal.Text("Corpo"))
        pecas["Corpo"] = alca
    por_campos(F.get_associated_object(F.get_data(pecas["Corpo"])), skeletal_mesh_asset=do_bp.get_editor_property("skeletal_mesh_asset"),
               relative_rotation=unreal.Rotator(0, 0, -90), relative_scale3d=do_bp.get_editor_property("relative_scale3d"))
    if com_o_bastao_:
        por_campos(vestir(bp, "Bastao", carregar(LUTADORES + "/SM_Bastao"), "hand_r", "hand_r", []), relative_location=unreal.Vector(*NO_PUNHO),
                   relative_rotation=unreal.Quat(*GIRO).rotator())
    guardar(bp)
    return bp.generated_class()


exec("GIRO = levar(" + DO_09.split("GIRO = levar(")[1].split("\n")[0])
cena_de = {"Long": de_cena("Long", False), "Shen": de_cena("Shen", True)}
DELE = {"Long": conjunto_do_long, "Shen": conjunto_do_shen}
for quem, outro in (("Long", "Shen"), ("Shen", "Long")):
    bp = carregar(LUTADORES + "/BP_" + quem)
    por_campos(unreal.get_default_object(bp.generated_class()).get_editor_property("combate"), montagem_do_conjunto=DELE[quem], parceiro_de_cena=cena_de[outro],
               montagem_do_parceiro=DELE[outro], coluna_do_conjunto=bp_coluna.generated_class(), efeito_do_conjunto=ns_ergue, som_do_conjunto=SOM["S_Conjunto_Ergue"],
               estouro_do_conjunto=ns_estoura, som_do_estouro=SOM["S_Conjunto_Estoura"])
    guardar(bp)

# ── 8. "PROTEGIDO" na barra do chefe ─────────────────────────────────────────────────────────────────────
PINCEL = {}
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])
barra_ = Tela.abrir("WBP_BarraDoChefe")
if "Aviso" not in barra_.pecas():
    texto(barra_, "Aviso", raiz_de(barra_), 26, 420, (0.42, 1.0, 0.58), 0, -124, (0.5, 1), unreal.TextJustify.CENTER)
    guardar(barra_.bp)

unreal.log_warning("[PC-13] Chefes montados: Grão-Presa, Gigante e Feiticeiro, a pedra, o raio, a proteção e o Golpe Conjunto; %d partes." % sum(map(len, partes.values())))

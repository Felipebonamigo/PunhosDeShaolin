# PUNHOS DE SHAOLIN — monta os outros dois poderes de cada monge e a Fúria (depois do montar-pc12.py e do montar-pc18.py).
# Antes, fora da Unreal, os sons e os desenhos dos poderes:
#   python Tools/gerar-sons.py          →  Art/Sons/*.wav
#   python Tools/gerar-pinceladas.py    →  Art/Interface/T_Poder_*.png
# Depois, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc14.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Animacoes/  A_/AM_Long_GarraFlamejante e _ColunaDeBrasa; A_/AM_Shen_RachaMontanha e _BastaoEco
#   Efeitos/    os efeitos de cada poder, BP_OndaDePedra e BP_BastaoEco; o brilho e a aura da Fúria de cada um
#   Entrada/    IA_Furia (LT e U; N no teclado dividido) e IA_Wasd_Furia (Q)
#   Interface/  T_Poder_*, e no WBP_PainelDoJogador os poderes ao lado do chi e a barra da Fúria por cima dele
#   Sons/       os dos poderes, os da Fúria e o coração
# Os olhos acesos são do M_Olho (montar-trajes.py). As poses são contas nossas sobre o Manny, vistas antes no Blender com os
# corpos vestidos (Tools/blender/ver-golpes.py).
import json
import math

import unreal

DO_12 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc12.py", encoding="utf-8").read()
exec(DO_12.split("import unreal\n", 1)[1].split("# O que é refeito do zero")[0])       # as funções do montar-pc09.py e de quem ele herda

DO_18 = open(RAIZ + "Tools/montar-pc18.py", encoding="utf-8").read()
for velho in ("ColunaDeBrasa", "OndaDePedra", "PedraBate", "BastaoNoAr", "BastaoAcerta", "FuriaDoLong", "FuriaDoShen"):
    if os.path.exists(CONTEUDO + "Efeitos/NS_%s.uasset" % velho):       # antes de a Unreal carregar: o delete_asset derruba o commandlet
        os.remove(CONTEUDO + "Efeitos/NS_%s.uasset" % velho)

# ── 1. Os sons ────────────────────────────────────────────────────────────────────────────────────────────────
SOM = {n: importar("Art/Sons/%s.wav" % n, SONS, n) for n in (
    "S_Garra_1", "S_Garra_2", "S_Coluna", "S_Racha_Chao", "S_Pedra_Corre", "S_Pedra_Bate", "S_Bastao_Voa", "S_Bastao_Pega", "S_Furia_Long",
    "S_Furia_Shen", "S_Coracao")}
for nome, onda in SOM.items():      # o volume das opções vale para eles também
    por_campos(onda, sound_class_object=carregar(SONS + "/SC_Efeitos"), looping=nome == "S_Coracao")
    biblioteca.save_loaded_asset(onda)

# ── 2. As poses (o rosto olha para +Y; a esquerda é +X; cm e segundos) ────────────────────────────────────
exec(trecho("montar-pc12.py", "# ── 2. As poses", "# 1. Coice do Dragão"))      # as mãos, os pés e os trilhos de uma cena
exec(trecho("montar-pc12.py", "# 2. Garras do Tigre", "garras = cena("))           # as mãos em garra, no alto e na frente


def rasga(s, perto, baixo=0.0):
    """A garra no fim do corte: do alto do lado `s` para baixo do outro, na frente do corpo."""
    return peito(-20 * s, 40 + perto, -34 + baixo, (-0.72 * s, 0.50, -0.48), (-0.55 * s, -0.55, 0.25), (0.75 * s, -0.30, 0.10))


def no_corte(s):
    """A garra no meio do corte, esticada na altura do rosto do outro."""
    return peito(9 * s, 64, 0, (-0.28 * s, 0.86, -0.42), (-0.35 * s, -0.42, -0.84), (0.72 * s, -0.25, 0.35))


# Garra Flamejante: um tigre que corre baixo. Quem anda é o código (14 m/s dos 0,10 aos 0,45 s): aqui as pernas dão duas passadas
# largas no ar e as garras descem uma de cada vez, a cada 0,10 s, que é quando a tabela acerta; a última é das duas, abrindo.
CORRE = {"e": dict(pe_e=no_ar(13, 66, 24, (0, 0.95, -0.25), (0, 0.9, 0.6)), pe_d=no_ar(-15, -58, 42, (0, -0.35, -0.94), (0, 0.6, -0.8))),
         "d": dict(pe_d=no_ar(-13, 66, 24, (0, 0.95, -0.25), (0, 0.9, 0.6)), pe_e=no_ar(15, -58, 42, (0, -0.35, -0.94), (0, 0.6, -0.8)))}
garra = cena("Long_GarraFlamejante", [
    (0.000, "reto", {**FIRME_L, **GUARDA, "dedos": (0, 0.5, 0, 0.5)}),
    (0.080, "sai", dict(bacia=(0, -10, 66), quadril=(-14, -8, 0), tronco=(-22, 26, 0), olha=(0.95,), pe_e=chao(14, 34, 5), pe_d=chao(-16, -44, 35, 0, 8), dedos=(0, 1, 0, 1),
                        mao_e=garra_na_frente(1), mao_d=garra_no_alto(-1, 26))),
    (0.130, "reto", dict(CORRE["e"], bacia=(0, 12, 70), quadril=(6, -24, 0), tronco=(8, 20, 0), mao_d=no_corte(-1))),
    (0.170, "chega", dict(bacia=(0, 14, 69), quadril=(14, -24, 0), tronco=(24, 22, 0), mao_d=rasga(-1, 0), mao_e=garra_no_alto(1, 22))),
    (0.230, "reto", dict(CORRE["d"], bacia=(0, 14, 72), quadril=(-6, -24, 0), tronco=(-8, 20, 0), mao_e=no_corte(1))),
    (0.270, "chega", dict(bacia=(0, 14, 70), quadril=(-14, -24, 0), tronco=(-24, 22, 0), mao_e=rasga(1, 0), mao_d=garra_no_alto(-1, 22))),
    (0.330, "reto", dict(CORRE["e"], bacia=(0, 14, 72), quadril=(6, -24, 0), tronco=(8, 20, 0), mao_d=no_corte(-1))),
    (0.365, "chega", dict(bacia=(0, 14, 69), quadril=(10, -20, 0), tronco=(16, 24, 0), mao_d=peito(16, 34, -8, (0.55, 0.70, 0.45), (0.45, -0.88, 0.1), (-0.72, 0.1, -0.68)),
                          mao_e=peito(-16, 40, -10, (-0.55, 0.70, 0.45), (-0.45, -0.88, 0.1), (0.72, 0.1, -0.68)))),
    (0.430, "sai", dict(bacia=(0, 22, 62), quadril=(0, -10, 0), tronco=(0, 16, 0), pe_e=chao(18, 64, 8), pe_d=chao(-20, -50, 45, 0, 5),
                        mao_e=peito(50, 34, -10, (0.72, 0.62, -0.30), (0.10, -0.55, -0.83), (0.30, -0.80, 0.50)),
                        mao_d=peito(-50, 34, -10, (-0.72, 0.62, -0.30), (-0.10, -0.55, -0.83), (-0.30, -0.80, 0.50)))),
    (0.520, "chega", dict(bacia=(0, 24, 59), tronco=(0, 20, 0), mao_e=peito(58, 8, -24, (0.80, 0.25, -0.55), (0.10, -0.80, -0.55), (0.10, -0.90, 0.40)),
                          mao_d=peito(-58, 8, -24, (-0.80, 0.25, -0.55), (-0.10, -0.80, -0.55), (-0.10, -0.90, 0.40)))),
    (0.700, "suave", {**FIRME_L, **GUARDA, "dedos": (0, 0.4, 0, 0.4)})], 0.03, 0.14)

# Coluna de Brasa: recolhe o fogo do chão com as duas mãos, no lado esquerdo do quadril, e sobe com ele numa volta inteira, até a
# ponta dos pés, com as palmas para o céu. Não pula: quem sobe é a brasa. Acerta dos 0,12 aos 0,32 s.
NO_EIXO = (2.0, 14.0)       # onde ele gira: a base da frente
coluna = cena("Long_ColunaDeBrasa", [
    (0.000, "reto", {**FIRME_L, **GUARDA}),
    (0.090, "sai", dict(bacia=(4, 4, 56), quadril=(28, 6, 0), tronco=(22, 34, 0), olha=(0.7,), volta=(0, *NO_EIXO), pe_e=chao(20, 24, 30), pe_d=chao(-22, -12, 30), dedos=(0, 0.25, 0, 0.25),
                        mao_e=peito(26, 30, -44, (-0.1, 0.80, -0.60), (-0.3, 0.55, 0.78), (0.8, -0.5, 0.1)),
                        mao_d=peito(6, 34, -46, (0.35, 0.80, -0.50), (0.3, 0.45, 0.84), (-0.7, -0.4, -0.2)))),
    (0.160, "reto", dict(volta=(-90, *NO_EIXO), bacia=(3, 9, 74), quadril=(8, 0, 0), tronco=(-4, 10, 0), olha=(0.5,), pe_e=chao(12, 20, 25, 0, 6), pe_d=chao(-12, 4, 25, 0, 6),
                         mao_e=peito(24, 34, -14, (0.1, 0.60, 0.80), (-0.4, 0.75, -0.5), (0.8, -0.4, -0.4)),
                         mao_d=peito(-14, 36, -10, (0.1, 0.60, 0.80), (0.4, 0.75, -0.5), (-0.8, -0.4, -0.4)))),
    (0.240, "reto", dict(volta=(-230, *NO_EIXO), bacia=(2, 12, 91), quadril=(0, -3, 0), tronco=(-10, -4, 0), olha=(0.3,), cabeca=(0, -12, 0), pe_e=chao(8, 18, 20, 0, 13), pe_d=chao(-7, 9, 20, 0, 13),
                         mao_e=peito(18, 26, 34, (0.45, -0.10, 0.88), (-0.1, 0.55, 0.83), (0.8, 0.2, -0.3)),
                         mao_d=peito(-18, 26, 36, (-0.45, -0.10, 0.88), (0.1, 0.55, 0.83), (-0.8, 0.2, -0.3)))),
    (0.330, "chega", dict(volta=(-360, *NO_EIXO), bacia=(1, 13, 100), quadril=(0, -4, 0), tronco=(-2, -12, 0), olha=(0.2,), cabeca=(0, -22, 0), pe_e=chao(8, 19, 14, 0, 17), pe_d=chao(-7, 8, 16, 0, 17),
                          mao_e=peito(17, 12, 58, (0.75, -0.50, 0.10), (0.05, -0.05, 1.0), (0.9, 0.3, 0.0)),
                          mao_d=peito(-17, 12, 58, (-0.75, -0.50, 0.10), (-0.05, -0.05, 1.0), (-0.9, 0.3, 0.0)))),
    (0.440, "suave", dict(bacia=(1, 13, 99), tronco=(0, -13, 0))),
    (0.580, "suave", dict(bacia=(0, 6, 84), quadril=(4, 0, 0), tronco=(-3, 6, 0), cabeca=(0, 0, 0), olha=(0.85,), pe_e=chao(13, 21, 10), pe_d=chao(-15, -14, 38),
                          mao_e=peito(38, 26, -4, (0.5, 0.45, 0.72), (0.2, 0.75, -0.6), (0.7, -0.5, -0.5)),
                          mao_d=peito(-38, 24, -8, (-0.5, 0.45, 0.72), (-0.2, 0.75, -0.6), (-0.7, -0.5, -0.5)))),
    (0.750, "suave", {**FIRME_L, **GUARDA, "volta": (-360, *NO_EIXO)})], 0.03, 0.14)

# Racha-Montanha: o joelho e o bastão sobem juntos; o pé e o bastão batem no chão juntos, aos 0,35 s, e a pedra corre dali.
racha_ = golpe("RachaMontanha", [
    (0.00, *NA_GUARDA, "reto"),
    (0.10, corpo(-10, -2, (-4, -8, 86), (14, 22, 10), (-18, -22, 45)), (-18, 22, 140), (0.02, -0.30, 0.95), 38, "sai"),
    (0.22, corpo(-6, -14, (-9, -10, 92), (10, 26, 5), (-17, -20, 42), (54, 0)), (-12, 6, 172), (0.0, -0.86, 0.50), 34, "chega"),
    (0.27, corpo(-6, -15, (-9, -8, 93), (10, 28, 5), (-17, -20, 42), (56, 0)), (-12, 6, 174), (0.0, -0.90, 0.42), 34, "suave"),
    (0.31, corpo(0, 8, (-3, 10, 82), (15, 52, 6), (-19, -34, 42), (24, 0)), (-10, 46, 142), (0.0, 0.62, 0.78), 36, "reto"),
    (0.35, corpo(4, 42, (0, 22, 60), (18, 66, 8), (-22, -44, 45)), (-8, 74, 54), (0.0, 0.96, -0.30), 40, "reto"),
    (0.42, corpo(4, 46, (0, 22, 57), (18, 66, 8), (-22, -44, 45)), (-8, 74, 52), (0.0, 0.96, -0.29), 40, "chega"),
    (0.58, corpo(3, 42, (0, 21, 60), (18, 66, 8), (-22, -44, 45)), (-8, 73, 54), (0.0, 0.96, -0.28), 40, "suave"),
    (0.80, *NA_GUARDA, "suave")], 0.12)


# Bastão Eco: ele torce o corpo para a direita, solta o bastão rodando na altura da cintura e fica com a mão aberta onde ele vai
# voltar; ao pegar, o corpo cede para trás com o peso. Larga aos 0,25 s; o bastão chega à mão por volta de 1,06 s.
DO_BRACO = ("upperarm", "lowerarm", "hand", "thumb", "index", "middle", "ring", "pinky")


def sem_o_bastao(pose, vale):
    """A direita no bastão (mao_d) ou aberta onde manda o trilho `palma`; `larga`, de 0 a 1, passa de uma para a outra."""
    ler, larga = da_mao(pose), vale("larga")[0]
    v, p = vale("mao_d", ler), vale("palma", ler)
    fechada = pegar(fechar_as_maos(pose), "r", v[:3], v[3:6], COTOVELOS[0])
    aberta = mao_em(fechar_dedos(pose, "r", 0.0, 0.25), "r", p[:3], p[3:6], p[6:9], p[9:12])
    return {o: (x, misturar(fechada[o][1], aberta[o][1], larga)) if o.endswith("_r") and o.split("_")[0] in DO_BRACO else (x, r) for o, (x, r) in pose.items()}


def vara(de, x, y, z, ponta):
    """Onde a mão direita pega o bastão e para onde vai a ponta."""
    return dict(mao_d=(de, x, y, z, *ponta, 0, 0, 0, 0, 0, 0))


ESPERA_O_BASTAO = peito(-26, 50, 0, (-0.10, 0.62, 0.78), (0.10, 0.80, -0.60), (-0.60, -0.10, -0.78))
eco = montagem("AM_Shen_BastaoEco", gravar("A_Shen_BastaoEco", *quadros([
    (0.000, "reto", {**FIRME_L, "dedos": (0, 0, 0, 0), "larga": (0,), "palma": ESPERA_O_BASTAO, "mao_e": GUARDA["mao_e"],
                     **vara("peito", -19, 24, -30, (0.62, 0.22, 0.75))}),
    (0.150, "sai", dict(bacia=(-4, -14, 74), quadril=(-26, 0, 0), tronco=(-38, 10, 0), olha=(0.95,), pe_e=chao(16, 26, 2), pe_d=chao(-20, -30, 60),
                        mao_e=peito(2, 44, -6, (-0.55, 0.60, 0.58), (-0.20, 0.50, -0.84), (0.75, 0.0, -0.65)), **vara("peito", -44, -14, -24, (-0.72, -0.62, 0.30)))),
    (0.200, "suave", dict(bacia=(-3, -8, 72), quadril=(-18, 0, 0), tronco=(-34, 12, 0), **vara("peito", -46, -4, -28, (-0.80, -0.56, 0.18)))),
    (0.250, "reto", dict(bacia=(2, 18, 72), quadril=(10, 0, 0), tronco=(6, 14, 0), pe_e=chao(17, 58, 4), pe_d=chao(-19, -36, 45, 0, 5), larga=(0,),
                         mao_e=peito(30, 14, -24, (0.2, 0.7, 0.68), (-0.6, 0.5, -0.6), (0.7, -0.7, -0.2)), **vara("peito", -34, 46, -18, (-0.86, 0.46, 0.20)))),
    (0.270, "reto", dict(larga=(1,), palma=peito(-24, 60, -14, (0.10, 0.95, 0.10), (0.40, 0.10, -0.90), (-0.60, -0.30, -0.70)))),
    (0.330, "chega", dict(bacia=(3, 26, 69), quadril=(20, 0, 0), tronco=(24, 18, 0), palma=peito(4, 58, -14, (0.52, 0.84, 0.05), (0.60, -0.45, -0.66), (-0.60, -0.20, -0.75)))),
    (0.560, "suave", dict(bacia=(0, 12, 76), quadril=(-4, 0, 0), tronco=(-6, 8, 0), pe_e=chao(15, 44, 8), pe_d=chao(-18, -30, 45), palma=ESPERA_O_BASTAO, mao_e=GUARDA["mao_e"])),
    (0.940, "suave", dict(bacia=(0, 14, 75), tronco=(-4, 9, 0), palma=peito(-25, 53, 2, (-0.10, 0.60, 0.80), (0.10, 0.82, -0.57), (-0.60, -0.10, -0.78)),
                          larga=(1,), **vara("peito", -25, 46, -2, (0.30, 0.10, 0.95)))),
    (1.040, "reto", dict(larga=(0,), **vara("peito", -25, 46, -3, (0.34, 0.12, 0.93)))),
    (1.100, "chega", dict(bacia=(0, -2, 78), quadril=(-2, 0, 0), tronco=(-14, 7, 0), pe_e=chao(14, 32, 9), pe_d=chao(-17, -26, 44), larga=(0,), **vara("peito", -24, 32, -20, (0.50, 0.18, 0.84))))],
    "l", sem_o_bastao)), 0.04, 0.18, False)

# ── 3. Os materiais e os efeitos ─────────────────────────────────────────────────────────────
# As contas são as do vento do bastão (09), da luz e da fita de fogo (12); a chama, a brasa, o pó e a pedra já existem.
exec(trecho("montar-pc09.py", "# ── 7. O vento e a poeira do bastão", "m_rastro = material("))      # RAJADA, ADITIVO e o ruído
exec("class Fita" + DO_09.split("class Fita")[1].split("# Presa na mão")[0])
exec("class Luz" + DO_12.split("class Luz")[1].split("# A brasa por dentro")[0])                # e APAGA, a curva do clarão que morre
m_chama, m_brasa, m_calor, m_poeira, m_lasca, m_vento, m_fio, m_fita, m_brilho, m_rachadura = (carregar(EFEITOS + "/" + n) for n in (
    "M_Sopro_Chama", "M_Sopro_Brasa", "M_Sopro_Calor", "M_Bastao_Poeira", "M_Bastao_Lasca", "M_Bastao_Vento", "M_Bastao_Fio", "M_Fogo_Fita",
    "M_Fogo_Brilho", "M_Montanha_Rachadura"))
ns_garra, ns_poeira = (carregar(EFEITOS + "/" + n) for n in ("NS_GarraDeFogo", "NS_PoeiraDoBastao"))

# Coluna de Brasa: três fitas de fogo sobem em volta dele, na volta que o corpo dá, abrindo até passar da cabeça. Nasce no aviso,
# aos 0,10 s, e sobe durante 0,34 s.
s = sistema("NS_ColunaDeBrasa")
SOBE = "saturate(Emitter.Age / 0.34)"
for n, fase in enumerate((0.0, 2.094, 4.189)):
    a, aro = "(%.3f - 13.0 * Emitter.Age)" % fase, "lerp(48.0, 92.0, %s)" % SOBE
    Fita(s, "Fogo%d" % (n + 1), m_fita, 42.0, 0.30, onde="float3(cos(%s) * %s, sin(%s) * %s, lerp(8.0, 315.0, %s))" % (a, aro, a, aro, SOBE),
         quantos=240.0, no_dono=True, forca=1.2)
Emissor(s, "Clarao", "OmnidirectionalBurst", m_brilho).por(RAJADA, Spawn_Count=1).corpo((0.20, 0.20), (210.0, 230.0), 0.5, (0.0, 1.0), forca="0.5 * " + APAGA)
Emissor(s, "Chamas", "Fountain", m_chama).por("SpawnRate", SpawnRate=190.0).corpo(
    (0.22, 0.48), (30.0, 62.0), 52.0, (0.0, 60.0), peso=1500.0, freio=0.6, cresce=(1.0, 0.45))
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=240.0).corpo(
    (0.5, 1.2), (1.5, 3.6), 60.0, (40.0, 260.0), peso=620.0, freio=1.1)
Emissor(s, "Calor", "Fountain", m_calor).por("SpawnRate", SpawnRate=24.0).corpo(
    (0.3, 0.6), (80.0, 130.0), 30.0, (0.0, 40.0), peso=700.0, cresce=(0.8, 1.3))
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=16).corpo(
    (0.4, 0.9), (45.0, 90.0), 20.0, (160.0, 480.0), peso=40.0, freio=3.6, cresce=(0.6, 2.0), forca=0.6)
Luz(s, "Luz", 0.55, 620.0, 1100.0)
ns_coluna = fechar(s)

# A onda de pedra: o centro dela corre a 60 cm do chão (AlturaDoChao). O chão estoura em lascas grandes que saltam e caem; o pó fica.
s = sistema("NS_OndaDePedra")
NO_PISO = "float3(0.0, 0.0, -52.0)"
for nome, taxa, vida, tamanho, raio, rapidez, peso in (("Lajes", 60.0, (0.35, 0.60), (18.0, 36.0), 30.0, (260.0, 520.0), -1500.0),
                                                       ("Lascas", 220.0, (0.35, 0.75), (3.0, 10.0), 40.0, (240.0, 760.0), -1300.0)):
    Emissor(s, nome, "Fountain", m_lasca).por("SpawnRate", SpawnRate=taxa).corpo(vida, tamanho, raio, rapidez, cone=42.0, peso=peso, freio=0.2).por(
        "AddVelocity", Cone_Axis=(0.0, 0.0, 1.0)).por("InitializeParticle", UsePositionOffset=True, Position_Offset=NO_PISO)
Emissor(s, "Po", "Fountain", m_poeira).por("SpawnRate", SpawnRate=85.0).corpo(
    (0.5, 1.2), (55.0, 115.0), 34.0, (40.0, 220.0), peso=110.0, freio=2.6, cresce=(0.6, 2.0), forca=0.9).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=NO_PISO)
ns_onda = fechar(s)

s = sistema("NS_PedraBate")
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=14).corpo(
    (0.35, 0.8), (45.0, 90.0), 16.0, (80.0, 380.0), peso=60.0, freio=3.4, cresce=(0.7, 2.0), forca=0.9)
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=34).corpo(
    (0.35, 0.8), (2.5, 9.0), 12.0, (220.0, 780.0), peso=-1100.0, freio=0.3)
ns_pedra_bate = fechar(s)

# O bastão no ar roda deitado, quatro voltas por segundo: cada ponta puxa um risco de vento. O ângulo é o da malha (GiroDaMalha).
VOLTAS = 1440.0
s = sistema("NS_BastaoNoAr")
for n, lado in enumerate((1.0, -1.0)):
    a = "(%.4f * Emitter.Age)" % math.radians(VOLTAS)
    onde = "(Engine.Owner.SystemYAxis * sin(%s) - Engine.Owner.SystemXAxis * cos(%s)) * %.1f" % (a, a, 84.0 * lado)
    Fita(s, "Vento%d" % (n + 1), m_vento, 30.0, 0.16, onde=onde, quantos=240.0)
    Fita(s, "Fio%d" % (n + 1), m_fio, 7.0, 0.20, onde=onde, quantos=240.0)
Emissor(s, "Po", "Fountain", m_poeira).por("SpawnRate", SpawnRate=26.0).corpo(
    (0.3, 0.7), (22.0, 46.0), 30.0, (10.0, 60.0), freio=1.5, cresce=(0.8, 1.8), forca=0.35)
ns_bastao_no_ar = fechar(s)

s = sistema("NS_BastaoAcerta")
Emissor(s, "Lascas", "OmnidirectionalBurst", m_lasca).por(RAJADA, Spawn_Count=16).corpo(
    (0.25, 0.6), (1.5, 4.0), 5.0, (160.0, 520.0), peso=-980.0, freio=0.5)
Emissor(s, "Po", "OmnidirectionalBurst", m_poeira).por(RAJADA, Spawn_Count=7).corpo(
    (0.3, 0.6), (26.0, 50.0), 6.0, (40.0, 200.0), freio=2.8, cresce=(0.8, 1.9), forca=0.7)
ns_bastao_acerta = fechar(s)

# A Fúria: enquanto dura, o Long solta brasas e calor; no Shen, o pó roda nos pés e as pedrinhas levantam do chão.
s = sistema("NS_FuriaDoLong")
Emissor(s, "Chamas", "Fountain", m_chama).por("SpawnRate", SpawnRate=46.0).corpo(
    (0.22, 0.46), (12.0, 30.0), 34.0, (0.0, 40.0), peso=420.0, freio=0.8, cresce=(1.0, 0.4), forca=0.8).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=(0.0, 0.0, 22.0))
Emissor(s, "Brasas", "Fountain", m_brasa).por("SpawnRate", SpawnRate=60.0).corpo(
    (0.6, 1.4), (1.2, 2.8), 46.0, (10.0, 70.0), peso=260.0, freio=1.2).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=(0.0, 0.0, 60.0))
Emissor(s, "Calor", "Fountain", m_calor).por("SpawnRate", SpawnRate=12.0).corpo(
    (0.4, 0.8), (70.0, 110.0), 22.0, (0.0, 30.0), peso=220.0, cresce=(0.8, 1.3)).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=(0.0, 0.0, 110.0))
ns_furia_long = fechar(s)

s = sistema("NS_FuriaDoShen")
RODA = "float3(cos(Emitter.Age * 7.0) * 62.0, sin(Emitter.Age * 7.0) * 62.0, 10.0)"
Emissor(s, "Po", "Fountain", m_poeira).por("SpawnRate", SpawnRate=34.0).corpo(
    (0.5, 1.1), (34.0, 70.0), 14.0, (10.0, 90.0), peso=60.0, freio=1.8, cresce=(0.7, 1.8), forca=0.7).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=RODA)
Emissor(s, "Pedrinhas", "Fountain", m_lasca).por("SpawnRate", SpawnRate=38.0).corpo(
    (0.7, 1.5), (2.0, 6.5), 58.0, (0.0, 24.0), peso=150.0, freio=0.9).por(
    "InitializeParticle", UsePositionOffset=True, Position_Offset=(0.0, 0.0, 14.0))
ns_furia_shen = fechar(s)

# O brilho por cima do corpo: a beira acesa, com ondas que sobem. A força vem no dado 4 da peça (UPDSComponenteRastro).
OURO = (1.0, 0.62, 0.16)
exec("def do_dado" + DO_18.split("def do_dado")[1].split("def da_sombra")[0])


def da_furia(m):
    so_luz(m, "return Cor * (0.02 + 1.7 * Beira * (0.62 + 0.38 * sin(Tempo * 11 - Lugar.z * 0.09) * sin(Tempo * 4.3 + Lugar.z * 0.05))) * Forca;", 2.2, {
        "Cor": (de_cor(m, "Cor", (*OURO, 1), -300), "RGB"), "Tempo": (no(m, unreal.MaterialExpressionTime, -900, -100), ""),
        "Lugar": (no(m, unreal.MaterialExpressionWorldPosition, -900, 0), ""), "Forca": do_dado(m, "Forca", 4, 200)})


m_furia, brilho_de = material("M_Furia", da_furia, **ADITIVO), {}
for quem, cor_ in (("Long", (1.0, 0.22, 0.03)), ("Shen", (0.95, 0.66, 0.30))):
    mi = criar("MI_FuriaDo" + quem, EFEITOS, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    me.set_material_instance_parent(mi, m_furia)
    me.set_material_instance_vector_parameter_value(mi, "Cor", unreal.LinearColor(*cor_, 1))
    me.update_material_instance(mi)
    biblioteca.save_loaded_asset(mi)
    brilho_de[quem] = mi

# ── 4. O que voa ──────────────────────────────────────────────────────────────────────────────────────────────
bp_onda, padrao = blueprint("BP_OndaDePedra", EFEITOS, unreal.PDSProjetil)
padrao.get_editor_property("esfera").set_editor_property("sphere_radius", 55.0)
padrao.get_editor_property("efeito").set_editor_property("asset", ns_onda)
por_campos(padrao, rente_ao_chao=True, altura_do_chao=60.0, marca_no_caminho=m_rachadura, entre_as_marcas=120.0, raio_da_marca_no_caminho=80.0,
           intensidade_da_luz=0.0, efeito_de_impacto=ns_pedra_bate, som_de_disparo=SOM["S_Pedra_Corre"], som_de_impacto=SOM["S_Pedra_Bate"])
guardar(bp_onda)
# A malha do bastão é comprida no Z: deitada (Pitch 90), o giro que a roda no chão é o do X dela.
bp_eco, padrao = blueprint("BP_BastaoEco", EFEITOS, unreal.PDSProjetil)
por_campos(padrao.get_editor_property("malha"), static_mesh=carregar(LUTADORES + "/SM_Bastao"), relative_rotation=unreal.Rotator(0, 90, 0))
padrao.get_editor_property("esfera").set_editor_property("sphere_radius", 60.0)
padrao.get_editor_property("efeito").set_editor_property("asset", ns_bastao_no_ar)
por_campos(padrao, giro_da_malha=unreal.Rotator(VOLTAS, 0, 0), intensidade_da_luz=0.0, efeito_de_impacto=ns_bastao_acerta,
           som_de_disparo=SOM["S_Bastao_Voa"], som_de_impacto=carregar(SONS + "/S_Pancada_2"))
guardar(bp_eco)

# ── 5. Cada efeito e cada som na sua hora ─────────────────────────────────────────────────────────────────────
for nome in ("avisos", "soa"):
    exec("def %s(" % nome + DO_09.split("def %s(" % nome)[1].split("\n\n\n")[0])
for nome in ("fogo", "toca"):
    exec("def %s(" % nome + DO_12.split("def %s(" % nome)[1].split("\n\n\n")[0])
exec("PRESO = " + DO_12.split("PRESO = ")[1].split("\n")[0])
exec("GIRO = levar(" + DO_09.split("GIRO = levar(")[1].split("\n")[0])
exec("def rastro(" + DO_09.split("def rastro(")[1].split("\n\n\n")[0])
ns_rastro = carregar(EFEITOS + "/NS_RastroDoBastao")
SOM.update({n: carregar(SONS + "/" + n) for n in ("S_Folego_Puxa", "S_Folego_Solta", "S_Bastao_Vento", "S_Sopro_Disparo")})
avisos(garra, fogo("hand_r", 0.09, 0.20), fogo("hand_l", 0.20, 0.30), fogo("hand_r", 0.30, 0.50), fogo("hand_l", 0.37, 0.50),
       toca("S_Garra_1", 0.09), toca("S_Garra_2", 0.19), toca("S_Garra_1", 0.29, 1.0, 1.08), toca("S_Folego_Solta", 0.08, 0.7))
avisos(coluna, (0.10, 0.36, ns_coluna, {}), toca("S_Coluna", 0.08), toca("S_Folego_Solta", 0.14, 0.7))
avisos(racha_, rastro(0.27, 0.37), toca("S_Folego_Puxa", 0.06, 0.6), toca("S_Bastao_Vento", 0.26), toca("S_Racha_Chao", 0.35),
       (0.35, None, ns_poeira, dict(location_offset=unreal.Vector(-8.0, 190.0, 4.0))),
       (0.35, None, m_rachadura, dict(lugar=unreal.Vector(-8.0, 190.0, 0.0), tamanho=95.0, abre=0.08)))
avisos(eco, toca("S_Bastao_Vento", 0.20), toca("S_Folego_Solta", 0.23, 0.6), toca("S_Bastao_Pega", 1.05))

# ── 6. As teclas da Fúria ─────────────────────────────────────────────────────────────────────────────────────


exec("def ligar(" + DO_08.split("def ligar(")[1].split("\n\n\n")[0])


def acao_de_segurar(nome):
    a = criar(nome, ENTRADA, unreal.InputAction, unreal.InputAction_Factory())
    biblioteca.save_loaded_asset(a, only_if_is_dirty=False)
    return a


ia_furia, ia_wasd_furia = acao_de_segurar("IA_Furia"), acao_de_segurar("IA_Wasd_Furia")
for mapa_, acao_, teclas in (("IMC_Luta", ia_furia, ("Gamepad_LeftTrigger", "U")), ("IMC_Setas", ia_furia, ("N",)), ("IMC_Wasd", ia_wasd_furia, ("Q",))):
    imc = carregar(ENTRADA + "/" + mapa_)
    for m in imc.get_editor_property("default_key_mappings").get_editor_property("mappings"):
        if m.get_editor_property("action") != acao_ and str(m.get_editor_property("key").get_editor_property("key_name")) in teclas:
            raise RuntimeError("%s: a tecla da Fúria já é de %s" % (mapa_, m.get_editor_property("action").get_name()))
    ligar(imc, acao_, *teclas)

# ── 7. Os monges ──────────────────────────────────────────────────────────────────────────────────────────────


def com(mapa_, **novos):
    """O mapa do Blueprint com estes a mais."""
    return {**{str(k): v for k, v in mapa_.items()}, **novos}


def pecas_presas(bp):
    for alca in subobjetos.k2_gather_subobject_data_for_blueprint(bp):
        dados = F.get_data(alca)
        yield str(F.get_variable_name(dados)), F.get_associated_object(dados)


DELES = {"Long": (dict(garraFlamejante=garra, colunaDeBrasa=coluna), {}, ns_furia_long),
         "Shen": (dict(rachaMontanha=racha_, bastaoEco=eco), dict(ondaDePedra=bp_onda.generated_class(), bastao=bp_eco.generated_class()), ns_furia_shen)}
for quem, (golpes_, tiros, aura) in DELES.items():
    bp = carregar(LUTADORES + "/BP_" + quem)
    if quem == "Shen":
        bastao_ = [peca for nome, peca in pecas_presas(bp) if nome == "Bastao"]
        if len(bastao_) != 1:
            raise RuntimeError("o BP_Shen tem %d bastões" % len(bastao_))
        bastao_[0].set_editor_property("some_arremessada", True)
        unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    padrao = unreal.get_default_object(bp.generated_class())
    padrao.set_editor_property("acao_furia", ia_furia)
    padrao.set_editor_property("acoes_do_wasd", por_campos(padrao.get_editor_property("acoes_do_wasd"), furia=ia_wasd_furia))
    combate_ = padrao.get_editor_property("combate")
    por_campos(combate_, montagens=com(combate_.get_editor_property("montagens"), **golpes_))
    if tiros:
        por_campos(combate_, projeteis=com(combate_.get_editor_property("projeteis"), **tiros), osso_do_projetil="hand_r")
    por_campos(padrao.get_editor_property("rastro"), material_da_furia=brilho_de[quem], efeito_da_furia=aura)
    por_campos(padrao.get_editor_property("som"), furia_acende=[SOM["S_Furia_" + quem]], coracao=SOM["S_Coracao"])
    guardar(bp)

# ── 8. Os poderes e a barra da Fúria no canto do jogador ──────────────────────────────────────────────────────
PINCEL = {n: carregar(INTERFACE + "/" + n) for n in ("T_Pincelada", "T_PinceladaFina", "T_Circulo", "T_Seta", "T_Mancha")}
DESENHOS = {"long.especial": "Sopro", "long.garraFlamejante": "Garra", "long.colunaDeBrasa": "Coluna",
            "shen.especial": "Tempestade", "shen.rachaMontanha": "Racha", "shen.bastaoEco": "Eco"}
do_poder = {}
for id_, nome in DESENHOS.items():
    t = importar("Art/Interface/T_Poder_%s.png" % nome, INTERFACE, "T_Poder_" + nome)
    por_campos(t, compression_settings=unreal.TextureCompressionSettings.TC_EDITOR_ICON, lod_group=unreal.TextureGroup.TEXTUREGROUP_UI,
               mip_gen_settings=unreal.TextureMipGenSettings.TMGS_NO_MIPMAPS)
    biblioteca.save_loaded_asset(t)
    do_poder[id_] = PINCEL["T_Poder_" + nome] = t
exec("VERMELHO, AMBAR" + DO_08.split("VERMELHO, AMBAR")[1].split("# O canto de um jogador")[0])
painel = Tela.abrir("WBP_PainelDoJogador")
if "Furia" not in painel.pecas():
    faixa_ = painel.pecas()["Faixa"]
    barra_de_tinta(painel, "Furia", faixa_, "T_PinceladaFina", (1.0, 0.16, 0.02), (93, 61, (242, 11)))
    for n, x in enumerate((344, 373, 402)):
        imagem(painel, "Poder%d" % (n + 1), faixa_, "T_Poder_Sopro", MARFIM, 1.0, (x, 57, (28, 28)))
    guardar(painel.bp)
unreal.get_default_object(painel.bp.generated_class()).set_editor_property("desenhos_dos_poderes", do_poder)
guardar(painel.bp)

unreal.log_warning("[PC-14] Poderes montados: 4 golpes, a onda de pedra, o Bastão Eco, a Fúria dos dois e %d desenhos." % len(do_poder))

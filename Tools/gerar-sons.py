# PUNHOS DE SHAOLIN — sons nossos, feitos de contas (sem gravação de ninguém), só com a biblioteca padrão do Python:
#   S_Fumaca            a bomba de fumaça: baque surdo, estouro de ar e o chiado que se espalha (sumir, aparecer, fugir)
#   S_Estrela_Lancar    a estrela saindo da mão: ar cortado, com o metal rodando
#   S_Estrela_Acerto    a estrela batendo: tinido curto e o baque
#   S_Onda_Do_Grito     a onda do grito de fúria do chefe, que empurra todo mundo
#   S_Pegar_Cha         pegar o chá: a louça tilinta e o calor sobe
#   S_Pegar_Pergaminho  pegar o pergaminho: o papel desenrola e o chi acende
#   S_Bastao_Vento      o bastão do Shen cortando o ar
#   S_Bastao_Chao       a ponta do bastão batendo na pedra
#   S_Tempestade        a Tempestade do Bastão: três voltas, com o vento crescendo
#   S_Menu_Passar       trocar de linha no menu: o peixe de madeira do templo
#   S_Menu_Escolher     confirmar no menu: o sininho de bronze
#   S_Pancada_1 a _4    o punho ou o pé no corpo: baque, tapa e um nó surdo no meio
#   S_Pano_1 a _3       a roupa que estala com o tranco
#   S_Defesa_1 e _2     braço contra braço: seco e curto
#   S_Corte_1 e _2      a lâmina na carne: o fio passa e o corpo molhado responde
#   S_Osso_1            osso que cede, dentro do golpe
#   S_Arrancar          a parte que sai: o osso estala, a carne rasga e o sangue solta
#   S_Parte_Cai         a parte no chão: baque mole
#   S_Noite             a noite do pátio, em laço: vento que vai e vem e grilos ao longe
#   S_Fogo              o braseiro, em laço: o sopro da chama e a lenha que estala
# Uso, da raiz:  python Tools/gerar-sons.py [nome de um som, para fazer só ele]
# Escreve WAV (48 kHz, 16 bits, mono) em Art/Sons/ (fora do Git); quem importa é o script de montagem do cartão.
# O sorteio tem semente fixa: rodar de novo dá o mesmo arquivo.
import array
import math
import os
import random
import sys
import wave

TAXA = 48000
SAIDA = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "Art", "Sons")


def som(segundos, conta):
    return [conta(i / TAXA) for i in range(int(segundos * TAXA))]


def ruido(segundos, semente):
    r = random.Random(semente)
    return [r.uniform(-1, 1) for _ in range(int(segundos * TAXA))]


def faixa(x, centro, largura):
    """Passa-faixa que anda: centro(t) em Hz, largura em oitavas (biquad refeito a cada 16 amostras)."""
    y, x1, x2, y1, y2 = [], 0.0, 0.0, 0.0, 0.0
    b0 = a1 = a2 = 0.0
    for i, v in enumerate(x):
        if i % 16 == 0:
            w = 2 * math.pi * min(max(centro(i / TAXA), 20.0), TAXA * 0.45) / TAXA
            alfa = math.sin(w) * math.sinh(math.log(2) / 2 * largura * w / math.sin(w))
            b0, a1, a2 = alfa / (1 + alfa), -2 * math.cos(w) / (1 + alfa), (1 - alfa) / (1 + alfa)
        s = b0 * (v - x2) - a1 * y1 - a2 * y2
        x2, x1, y2, y1 = x1, v, y1, s
        y.append(s)
    return y


def grave(x, corte):
    """Passa-baixa de um polo, com o corte andando: corte(t) em Hz."""
    y, s = [], 0.0
    for i, v in enumerate(x):
        s += (1 - math.exp(-2 * math.pi * corte(i / TAXA) / TAXA)) * (v - s)
        y.append(s)
    return y


def tom(segundos, altura, corpo):
    """Seno com a altura andando (a fase soma, então não estala)."""
    y, fase = [], 0.0
    for i in range(int(segundos * TAXA)):
        t = i / TAXA
        fase += 2 * math.pi * altura(t) / TAXA
        y.append(math.sin(fase) * corpo(t))
    return y


def batida(sobe, cai, comeca=0.0):
    """Envelope: sobe reto em `sobe` s e morre em exponencial com `cai` s."""
    def e(t):
        t -= comeca
        return 0.0 if t < 0 else t / sobe if t < sobe else math.exp(-(t - sobe) / cai)
    return e


def sino(segundos, notas):
    """Soma de parciais (Hz, força, quanto dura)."""
    return som(segundos, lambda t: sum(f * math.sin(2 * math.pi * h * t) * math.exp(-t / d) for h, f, d in notas) * min(1.0, t / 0.001))


def vezes(x, envelope, ganho=1.0):
    return [v * envelope(i / TAXA) * ganho for i, v in enumerate(x)]


def junta(*partes):
    """Mistura [(som, começo em s), ...]."""
    fim = max(int(c * TAXA) + len(x) for x, c in partes)
    y = [0.0] * fim
    for x, c in partes:
        d = int(c * TAXA)
        for i, v in enumerate(x):
            y[d + i] += v
    return y


def graos(quantos, semente, cai, espera, alto):
    """A força de um rasgo ou farfalhar: estalinhos soltos que morrem em `cai` s, um a cada `espera` s; alto(parte de 0 a 1)."""
    r, forca, n = random.Random(semente), [0.0] * quantos, 0
    while n < quantos:
        dura, a = r.uniform(*cai), r.uniform(0.25, 1.0) * alto(n / quantos)
        for i in range(n, min(quantos, n + int(dura * 5 * TAXA))):
            forca[i] = max(forca[i], a * math.exp(-(i - n) / (dura * TAXA)))
        n += int(r.uniform(*espera) * TAXA)
    return forca


def gravar(nome, conta, pico=0.7, fundo=22.0, emenda=0.0):
    """fundo: abaixo desta altura (Hz) nada fica; os sons sem baque usam mais alto. emenda: os segundos do fim que se
    misturam com o começo, para o som girar em laço sem se ouvir onde."""
    if len(sys.argv) > 1 and nome not in sys.argv[1:]:
        return
    x = conta()
    x = [math.tanh(1.3 * v) for v in x]               # aperta de leve: o ataque não estoura
    for _ in range(3):                                # apertar notas quase afinadas cria um ronco de 5 a 60 Hz: sai fora
        x = [v - g for v, g in zip(x, grave(x, lambda t: fundo))]
    k = int(emenda * TAXA)
    if k:
        n = len(x) - k
        x = [x[i] * math.sqrt(i / k) + x[n + i] * math.sqrt(1 - i / k) for i in range(k)] + x[k:n]
    maior = max(abs(v) for v in x)
    n, fim = len(x), int(0.02 * TAXA)
    dados = array.array("h", (int(32767 * pico * v / maior * (1.0 if k else min(1.0, (n - 1 - i) / fim))) for i, v in enumerate(x)))
    with wave.open(os.path.join(SAIDA, nome + ".wav"), "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(TAXA)
        w.writeframes(dados.tobytes())
    forca = math.sqrt(sum(v * v for v in dados) / n) / 32767
    print("[SONS] %-20s %.2f s  pico %.1f dB  média %.1f dB" % (nome, n / TAXA, 20 * math.log10(pico), 20 * math.log10(forca)))


def fumaca():
    baque = tom(0.35, lambda t: 46 + 74 * math.exp(-t / 0.035), batida(0.002, 0.09))
    estouro = vezes(faixa(ruido(0.5, 1), lambda t: 350 + 1900 * math.exp(-t / 0.07), 2.2), batida(0.002, 0.11), 1.7)
    # O chiado: ar que se espalha, com umas ondas lentas para não soar como chuva.
    chiado = vezes(faixa(ruido(1.25, 2), lambda t: 900 + 2600 * math.exp(-t / 0.35), 1.8),
                   lambda t: batida(0.05, 0.33)(t) * (1 + 0.35 * math.sin(2 * math.pi * (7 - 3 * t) * t)), 0.75)
    return junta((vezes(baque, lambda t: 1, 0.95), 0), (estouro, 0), (chiado, 0.02))


def estrela_lancar():
    # O giro corta o ar 26 vezes por segundo: é a batida que diz "isto roda".
    ar = vezes(faixa(ruido(0.34, 3), lambda t: 2300 + 4200 * math.sin(math.pi * min(1, t / 0.3)), 0.9),
               lambda t: math.sin(math.pi * min(1, t / 0.34)) ** 1.4 * (0.6 + 0.4 * math.sin(2 * math.pi * 26 * t)), 1.6)
    metal = vezes(sino(0.34, ((3150, 0.10, 0.12), (4870, 0.07, 0.09), (7420, 0.05, 0.06))),
                  lambda t: 0.5 + 0.5 * math.sin(2 * math.pi * 26 * t))
    return junta((ar, 0), (metal, 0.01))


def estrela_acerto():
    estalo = vezes(faixa(ruido(0.05, 4), lambda t: 4200, 1.6), batida(0.0005, 0.008), 1.5)
    tinido = sino(0.5, ((2210, 0.30, 0.10), (3490, 0.26, 0.13), (5230, 0.20, 0.09), (6890, 0.14, 0.06), (8750, 0.08, 0.04)))
    corpo = tom(0.16, lambda t: 95 + 120 * math.exp(-t / 0.02), batida(0.001, 0.045))
    return junta((estalo, 0), (tinido, 0.001), (vezes(corpo, lambda t: 1, 0.8), 0))


def onda_do_grito():
    # Sem voz (a voz é do dublador): só o ar empurrado. Bate logo de saída, porque o empurrão sai no primeiro quadro.
    bate = tom(0.9, lambda t: 34 + 58 * math.exp(-t / 0.09), batida(0.004, 0.24))
    sopro = vezes(faixa(ruido(1.1, 6), lambda t: 160 + 1300 * math.exp(-t / 0.2), 2.4), batida(0.006, 0.26), 1.8)
    ronco = vezes(grave(ruido(0.9, 7), lambda t: 130), lambda t: batida(0.02, 0.22)(t) * (1 + 0.6 * math.sin(2 * math.pi * 23 * t)), 2.2)
    return junta((bate, 0), (sopro, 0), (ronco, 0))


def brilho(segundos, base, ganho):
    """O chi acendendo: três notas da escala pentatônica, uma depois da outra."""
    notas = [vezes(sino(segundos, ((base * k, 0.3, 0.22), (base * k * 2.01, 0.10, 0.14), (base * k * 3.02, 0.04, 0.08))), lambda t: 1, ganho)
             for k in (1.0, 1.125, 1.5)]
    return junta(*((n, 0.07 * i) for i, n in enumerate(notas)))


def pegar_cha():
    louca = sino(0.32, ((1870, 0.32, 0.07), (2960, 0.20, 0.05), (4410, 0.14, 0.035), (6120, 0.06, 0.02)))
    volta = sino(0.26, ((2090, 0.18, 0.06), (3310, 0.11, 0.04), (4930, 0.07, 0.03)))
    vapor = vezes(faixa(ruido(0.5, 8), lambda t: 3800 + 2500 * t, 1.2), lambda t: math.sin(math.pi * min(1, t / 0.5)) ** 2, 0.35)
    return junta((louca, 0), (volta, 0.075), (vapor, 0.08), (brilho(0.6, 523.25, 0.55), 0.12))


def pegar_pergaminho():
    # O papel: estalinhos soltos que se apertam e param, com o farfalhar por baixo.
    papel = ruido(0.42, 10)
    forca = graos(len(papel), 9, (0.002, 0.012), (0.004, 0.028), lambda p: math.sin(math.pi * min(1, p + 0.12)))
    papel = faixa([v * (f + 0.06) for v, f in zip(papel, forca)], lambda t: 3300 + 1500 * math.sin(9 * t), 2.0)
    madeira = tom(0.09, lambda t: 380 + 160 * math.exp(-t / 0.008), batida(0.0008, 0.018))
    return junta((vezes(papel, lambda t: 1, 1.6), 0), (vezes(madeira, lambda t: 1, 0.35), 0.36), (brilho(0.6, 659.25, 0.5), 0.3))


def volta_do_bastao(segundos, semente, alto):
    """Uma vara grossa corta o ar grave; no meio do giro ela passa mais perto e mais rápida."""
    ar = vezes(faixa(ruido(segundos, semente), lambda t: alto * (0.45 + 0.75 * math.sin(math.pi * min(1, t / segundos))), 1.1),
               lambda t: math.sin(math.pi * min(1, t / segundos)) ** 2.2, 1.9)
    zunido = tom(segundos, lambda t: 92 + 46 * math.sin(math.pi * min(1, t / segundos)), lambda t: math.sin(math.pi * min(1, t / segundos)) ** 3 * 0.30)
    return junta((ar, 0), (zunido, 0))


def bastao_chao():
    madeira = junta((tom(0.14, lambda t: 310 + 240 * math.exp(-t / 0.006), batida(0.0006, 0.028)), 0),
                    (vezes(sino(0.12, ((640, 0.5, 0.022), (1130, 0.35, 0.014), (1980, 0.2, 0.008))), lambda t: 1, 0.9), 0))
    pedra = vezes(faixa(ruido(0.4, 21), lambda t: 700 + 2600 * math.exp(-t / 0.02), 2.0), batida(0.0008, 0.06), 1.3)
    baque = tom(0.4, lambda t: 48 + 70 * math.exp(-t / 0.03), batida(0.002, 0.10))
    return junta((madeira, 0), (pedra, 0), (baque, 0))


def tempestade():
    vento = vezes(faixa(ruido(0.95, 22), lambda t: 260 + 900 * min(1, t / 0.6), 2.2),
                  lambda t: min(1, t / 0.45) ** 1.5 * (1 if t < 0.6 else math.exp(-(t - 0.6) / 0.12)), 0.9)
    return junta((vento, 0), *((volta_do_bastao(0.27, 23 + i, 1000 + 260 * i), 0.02 + 0.19 * i) for i in range(3)))


def menu_passar():
    # Oco e curto: a barriga do peixe de madeira responde logo abaixo da batida.
    return junta((tom(0.13, lambda t: 742 + 150 * math.exp(-t / 0.004), batida(0.0008, 0.022)), 0),
                 (vezes(tom(0.13, lambda t: 1486, batida(0.0005, 0.009)), lambda t: 1, 0.35), 0))


def menu_escolher():
    bronze = sino(1.7, ((587.3, 0.42, 0.55), (589.9, 0.20, 0.50), (1180, 0.24, 0.34), (1762, 0.16, 0.24), (2790, 0.12, 0.13), (4180, 0.07, 0.07)))
    return junta((bronze, 0), (vezes(menu_passar(), lambda t: 1, 0.5), 0))


def molhado(segundos, semente, bolhas, ganho=1.0):
    """Sangue e carne: bolhas curtas que sobem de tom ao estourar, juntas no começo e ralas no fim, sobre um chiado grosso."""
    r, partes = random.Random(semente), []
    for _ in range(bolhas):
        base, dura, forca = r.uniform(190, 620), r.uniform(0.010, 0.034), r.uniform(0.2, 1.0)
        bolha = tom(dura * 3, lambda t, b=base, d=dura: b * (1 + 1.5 * min(1, t / d)), lambda t, d=dura: math.sin(math.pi * min(1, t / (d * 3))) ** 2 * math.exp(-t / d))
        partes.append((vezes(bolha, lambda t: 1, forca * 0.55 * ganho), (segundos - 0.1) * r.random() ** 1.9))
    chiado = faixa(ruido(segundos, semente + 1), lambda t: 520 + 900 * math.exp(-t / 0.05), 1.6)
    partes.append((vezes(chiado, batida(0.004, segundos * 0.28), 0.9 * ganho), 0))
    return junta(*partes)


def osso(semente, ganho=1.0):
    """Um estalo seco em três tempos: trinca, cede e lasca."""
    r = random.Random(semente)
    partes = []
    for quando, forca in ((0.0, 0.7), (0.011, 1.0), (0.030, 0.45)):
        alto = r.uniform(820, 1080)
        partes.append((vezes(sino(0.07, ((alto, 0.7, 0.007), (alto * 1.93, 0.5, 0.005), (alto * 3.1, 0.3, 0.003))), lambda t: 1, forca * ganho), quando))
        partes.append((vezes(faixa(ruido(0.03, semente + int(quando * 1000)), lambda t: 2600, 1.8), batida(0.0004, 0.004), forca * 1.4 * ganho), quando))
    return junta(*partes)


def pancada(semente):
    """Curta e cheia: em celular quem aparece é o tapa e o nó; em caixa boa, o baque."""
    a = random.Random(semente).uniform(0.90, 1.12)
    baque = tom(0.26, lambda t: a * (64 + 130 * math.exp(-t / 0.011)), batida(0.0012, 0.045))
    no = tom(0.11, lambda t: a * (190 + 170 * math.exp(-t / 0.006)), batida(0.0008, 0.017))
    tapa = vezes(faixa(ruido(0.09, semente), lambda t: a * (950 + 2300 * math.exp(-t / 0.007)), 1.9), batida(0.0005, 0.011), 2.3)
    pele = vezes(faixa(ruido(0.05, semente + 1), lambda t: 3700 * a, 1.2), batida(0.0003, 0.0045), 1.0)
    patio = vezes(grave(ruido(0.26, semente + 2), lambda t: 1300), batida(0.006, 0.050), 0.30)
    return junta((baque, 0), (vezes(no, lambda t: 1, 0.8), 0), (tapa, 0.001), (pele, 0), (patio, 0.012))


def pano(semente):
    x = ruido(0.20, semente)
    forca = graos(len(x), semente + 1, (0.002, 0.009), (0.003, 0.014), lambda p: math.sin(math.pi * p) ** 0.8)
    return faixa([v * f for v, f in zip(x, forca)], lambda t: 2500 - 4500 * t, 1.6)


def defesa(semente):
    a = random.Random(semente).uniform(0.94, 1.08)
    osso_ = sino(0.12, ((228 * a, 1.0, 0.017), (412 * a, 0.6, 0.011), (790 * a, 0.35, 0.006)))
    manga = vezes(faixa(ruido(0.08, semente), lambda t: 1250 * a, 1.7), batida(0.0006, 0.010), 1.7)
    return junta((osso_, 0), (vezes(osso_, lambda t: 1, 0.45), 0.007), (manga, 0.001), (vezes(pano(semente + 3), lambda t: 1, 0.5), 0.012))


def corte(semente):
    fio = vezes(faixa(ruido(0.11, semente), lambda t: 1900 + 4600 * math.exp(-t / 0.022), 0.9), lambda t: math.sin(math.pi * min(1, t / 0.11)) ** 1.3, 1.5)
    baque = tom(0.16, lambda t: 74 + 70 * math.exp(-t / 0.014), batida(0.0015, 0.035))
    return junta((fio, 0), (molhado(0.34, semente + 2, 14, 0.9), 0.022), (vezes(baque, lambda t: 1, 0.8), 0.018))


def arrancar():
    carne = ruido(0.30, 42)
    forca = graos(len(carne), 43, (0.003, 0.014), (0.003, 0.016), lambda p: (1 - p) ** 0.7)
    rasgo = faixa([v * (f + 0.05) for v, f in zip(carne, forca)], lambda t: 760 + 1500 * math.exp(-t / 0.12), 1.7)
    baque = tom(0.3, lambda t: 48 + 84 * math.exp(-t / 0.02), batida(0.002, 0.07))
    return junta((osso(44, 1.1), 0), (vezes(rasgo, lambda t: 1, 1.8), 0.012), (molhado(0.75, 46, 40), 0.05), (baque, 0))


def parte_cai():
    baque = tom(0.26, lambda t: 54 + 52 * math.exp(-t / 0.016), batida(0.002, 0.05))
    carne = vezes(grave(ruido(0.2, 50), lambda t: 620), batida(0.002, 0.030), 2.4)
    return junta((baque, 0), (carne, 0), (molhado(0.26, 51, 9, 0.6), 0.012))


def noite():
    dura, r = 21.0, random.Random(110)
    ondas = [(r.uniform(0.04, 0.17), r.uniform(0, 6.28)) for _ in range(4)]
    rajada = lambda t: 0.45 + 0.55 * max(0.0, sum(math.sin(2 * math.pi * f * t + p) for f, p in ondas) / 3.0 + 0.35)
    vento = faixa(ruido(dura, 111), lambda t: 210 + 260 * rajada(t), 1.8)
    folhas = faixa(ruido(dura, 112), lambda t: 2300 + 900 * rajada(t), 1.4)
    y = [2.2 * v * rajada(i / TAXA) + 0.20 * f * rajada(i / TAXA) ** 3 for i, (v, f) in enumerate(zip(vento, folhas))]
    for voz in range(3):                              # cada grilo tem a sua altura e o seu passo
        altura, passo, forca, t = r.uniform(3900, 4700), r.uniform(0.62, 0.95), r.uniform(0.035, 0.060), r.uniform(0, 0.6)
        while t < dura - 0.3:
            for pulso in range(3):
                c = int((t + pulso * 0.042) * TAXA)
                for i in range(int(0.026 * TAXA)):
                    y[c + i] += forca * math.sin(2 * math.pi * altura * i / TAXA) * math.sin(math.pi * i / (0.026 * TAXA))
            t += passo * r.uniform(0.9, 1.25)
    return y


def fogo():
    dura, r = 9.5, random.Random(120)
    chama = grave(faixa(ruido(dura, 121), lambda t: 190 + 60 * math.sin(2 * math.pi * 0.7 * t) + 40 * math.sin(2 * math.pi * 1.9 * t + 1), 2.2), lambda t: 900)
    y, t = [1.1 * v for v in chama], 0.05
    while t < dura - 0.1:                             # estalos: quase todos miúdos, um ou outro forte
        forca, alto = 0.05 + 0.75 * r.random() ** 5, r.uniform(900, 3800)
        for i in range(int(0.03 * TAXA)):
            s = i / TAXA
            y[int(t * TAXA) + i] += forca * r.uniform(-1, 1) * math.exp(-s / 0.0016) + 0.5 * forca * math.sin(2 * math.pi * alto * s) * math.exp(-s / 0.0035)
        t += r.expovariate(11.0)
    return y


os.makedirs(SAIDA, exist_ok=True)
gravar("S_Fumaca", fumaca)
gravar("S_Estrela_Lancar", estrela_lancar, 0.55, 300.0)
gravar("S_Estrela_Acerto", estrela_acerto)
gravar("S_Onda_Do_Grito", onda_do_grito, 0.8)
gravar("S_Pegar_Cha", pegar_cha, 0.6, 160.0)
gravar("S_Pegar_Pergaminho", pegar_pergaminho, 0.6, 120.0)
gravar("S_Bastao_Vento", lambda: volta_do_bastao(0.26, 20, 1100), 0.6, 60.0)
gravar("S_Bastao_Chao", bastao_chao)
gravar("S_Tempestade", tempestade, 0.7, 60.0)
gravar("S_Menu_Passar", menu_passar, 0.45, 160.0)
gravar("S_Menu_Escolher", menu_escolher, 0.5, 160.0)
for n in (1, 2, 3, 4):
    gravar("S_Pancada_%d" % n, lambda: pancada(60 + 5 * n), 0.85)
for n in (1, 2, 3):
    gravar("S_Pano_%d" % n, lambda: pano(80 + 5 * n), 0.35, 200.0)
for n in (1, 2):
    gravar("S_Defesa_%d" % n, lambda: defesa(96 + 5 * n), 0.7, 60.0)
gravar("S_Corte_1", lambda: corte(30))
gravar("S_Corte_2", lambda: corte(36))
gravar("S_Osso_1", lambda: osso(40), 0.6, 120.0)
gravar("S_Arrancar", arrancar, 0.8)
gravar("S_Parte_Cai", parte_cai, 0.65)
gravar("S_Noite", noite, 0.35, 60.0, 1.0)
gravar("S_Fogo", fogo, 0.5, 60.0, 0.5)

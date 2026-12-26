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
#   S_Perna_Vento       a perna cortando o ar, com o pano da calça atrás
#   S_Folego_Puxa       o ar entrando pelo nariz antes do golpe
#   S_Folego_Solta      o ar que sai de uma vez no golpe, sem voz
#   S_Corpo_Cai         o corpo inteiro no chão: o tronco e, logo atrás, os braços
#   S_Brasa_Por_Dentro  o fogo crescendo dentro do peito: abafado, estala e sobe até o estouro
#   S_Arco_Puxa         o arco vergando: a madeira e a corda rangem cada vez mais depressa
#   S_Arco_Solta        a corda solta: o tapa dela, a nota curta e o ar que a flecha leva
#   S_Flecha_Acerto     a flecha entrando: o estalo, o baque e a vara que treme
#   S_Caveira_Lancar    a caveira do Feiticeiro saindo: o fogo e o vento que passa pelo osso oco
#   S_Caveira_Estoura   ela se partindo: o estouro, o osso que trinca e os cacos caindo
#   S_Passo_1 e _2      a esquiva: o pé raspa a pedra, o corpo corta o ar e o outro pé assenta
#   S_Tempo_Para        a esquiva perfeita: o ar some e um gongo perde a força, como se o tempo parasse
#   S_Garra_1 e _2      a Garra Flamejante: quatro fios que rasgam o ar, com a chama logo atrás
#   S_Coluna            a Coluna de Brasa: a chama pega e sobe girando
#   S_Racha_Chao        o bastão que parte a pedra: o golpe, a trinca que corre e os pedaços de volta no chão
#   S_Pedra_Corre       a onda de pedra correndo, laje por laje
#   S_Pedra_Bate        a onda de pedra em quem está no caminho
#   S_Bastao_Voa        o Bastão Eco girando, na ida e na volta
#   S_Bastao_Pega       o bastão de volta na mão
#   S_Furia_Long        a Fúria do Long: o gongo e o fogo que acende
#   S_Furia_Shen        a Fúria do Shen: o gongo e as pedras que levantam
#   S_Coracao           o coração na Fúria, em laço
#   S_Lobo_Rosna        o Lobo-Raiz armando a mordida: rosnado curto, de madeira que range
#   S_Lobo_Morde        a mandíbula fechando: dois estalos de osso e o rosnado que corta
#   S_Lobo_Salta        o latido rouco do salto, com o corpo cortando o ar
#   S_Lobo_Gane         o ganido de quem apanhou
#   S_Lamento           a voz da Alma Presa: três ais que descem juntos, sem palavra
#   S_Lamento_Acerta    o lamento em quem está no caminho: o sopro gelado e um sino abafado
#   S_Alma_Some         a alma se desfazendo: o ar puxado para dentro e as correntes caindo
#   S_Gongo             o gongo do altar, na compra de uma melhoria: macio, e floresce depois da pancada
#   S_Sino              o sino do templo na badalada: grave e longo
#   S_Estacas           o bambu cortado que racha com o corpo em cima
#   S_Raizes            as raízes saindo da terra e apertando o pé
#   S_Espetos           o corpo no ferro: o baque, o ferro que tine e a carne
#   S_Trovao            o raio da Torre: o estalo em cima da cabeça e o trovão que rola
#   S_Tronco_Vem        o aviso dos troncos: o ronco que cresce na encosta
#   S_Tronco_Rola       o tronco descendo, com os tocos batendo a cada volta
#   S_Corrente          as correntes que enroscam: os elos correm e esticam
#   S_Vidro             o vitral quebrando, e os cacos no chão
#   S_Ritual_Sobe       o aviso do círculo do ritual: vozes fundas, sem palavra, que sobem
#   S_Ritual_Queima     o círculo acendendo
#   S_Brasa_Espalha     o corpo no braseiro: o ferro, a chama e as brasas
#   S_Escada            rolar escada abaixo
#   S_Vao               cair no vão: o ar que sobe e o tombo lá embaixo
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


def perna_vento():
    ar = vezes(faixa(ruido(0.24, 52), lambda t: 330 + 560 * math.sin(math.pi * min(1, t / 0.24)), 1.5), lambda t: math.sin(math.pi * min(1, t / 0.24)) ** 2.4, 2.0)
    return junta((ar, 0), (vezes(pano(53), lambda t: 1, 0.55), 0.07))


def sopro_de_gente(segundos, semente, forca, bocas):
    """Ar passando pela garganta: o mesmo chiado em várias alturas, uma para cada parte da boca (Hz, largura, força)."""
    ar = ruido(segundos, semente)
    return junta(*((vezes(faixa(ar, lambda t, h=h: h, larga), forca, g), 0) for h, larga, g in bocas))


def folego_puxa():
    return sopro_de_gente(0.55, 54, lambda t: math.sin(math.pi * min(1, t / 0.55)) ** 1.4, ((1150, 0.8, 0.7), (2700, 0.7, 1.0), (5200, 0.9, 0.35)))


def folego_solta():
    # Curto e aberto, como quem firma a barriga; o fim escapa entre os dentes.
    boca = sopro_de_gente(0.34, 55, batida(0.008, 0.055), ((620, 0.5, 1.5), (1180, 0.5, 1.2), (2500, 0.7, 0.5)))
    return junta((boca, 0), (vezes(faixa(ruido(0.3, 56), lambda t: 4200, 0.9), batida(0.05, 0.07), 0.35), 0.03))


def corpo_cai():
    def tombo(semente, fundo_, forca):
        baque = tom(0.4, lambda t: fundo_ + 70 * math.exp(-t / 0.018), batida(0.003, 0.085))
        chao = vezes(grave(ruido(0.3, semente), lambda t: 900), batida(0.003, 0.040), 2.0)
        return vezes(junta((baque, 0), (chao, 0)), lambda t: 1, forca)
    return junta((tombo(57, 44, 1.0), 0), (vezes(pano(58), lambda t: 1, 0.7), 0.004), (tombo(59, 62, 0.45), 0.085), (vezes(pano(60), lambda t: 1, 0.4), 0.10))


def brasa_por_dentro():
    dura = 0.72
    sobe = lambda t: min(1, t / dura) ** 1.7
    fogo_ = grave(ruido(dura, 61), lambda t: 160 + 1900 * sobe(t))
    x = ruido(dura, 62)
    estalos = faixa([v * f for v, f in zip(x, graos(len(x), 63, (0.001, 0.004), (0.010, 0.050), lambda p: p))], lambda t: 1500 + 2600 * sobe(t), 1.4)
    ronco = tom(dura, lambda t: 46 + 58 * sobe(t), lambda t: 0.8 * sobe(t))
    fecha = lambda t: 1 if t < dura - 0.05 else (dura - t) / 0.05
    return vezes(junta((vezes(fogo_, sobe, 3.4), 0), (vezes(estalos, lambda t: 1, 1.4), 0), (ronco, 0)), fecha)


def arco_puxa():
    dura, r = 0.42, random.Random(130)
    presos, t = [0.0] * int(dura * TAXA), 0.015
    while t < dura - 0.08:                            # range como porta: prende e solta, cada vez mais depressa
        presos[int(t * TAXA)] = r.uniform(0.35, 1.0) * (0.45 + t / dura)
        t += r.uniform(0.65, 1.35) / (50 + 250 * t)
    partes = [(vezes(faixa(presos, lambda t, h=h: h * (1 + 0.55 * t), larga), lambda t: 1, g), 0) for h, larga, g in ((430, 0.22, 60.0), (1140, 0.25, 26.0), (2380, 0.4, 8.0))]
    couro = ruido(dura, 131)
    forca = graos(len(couro), 132, (0.002, 0.007), (0.004, 0.018), lambda p: math.sin(math.pi * p) ** 0.7)
    return junta(*partes, (vezes(faixa([v * f for v, f in zip(couro, forca)], lambda t: 1700, 1.5), lambda t: 1, 0.35), 0))


def arco_solta():
    tapa = vezes(faixa(ruido(0.05, 133), lambda t: 2100, 1.7), batida(0.0004, 0.006), 2.0)
    corda = junta(*((tom(0.36, lambda t, k=k: k * (124 + 40 * math.exp(-t / 0.018)), batida(0.0008, 0.085 / k ** 0.6)), 0) for k in (1, 2, 3)),
                  (vezes(tom(0.2, lambda t: 5 * (124 + 40 * math.exp(-t / 0.018)), batida(0.0008, 0.030)), lambda t: 1, 0.5), 0))
    ar = vezes(faixa(ruido(0.36, 134), lambda t: 5400 - 9500 * t, 1.1), lambda t: math.sin(math.pi * min(1, t / 0.36)) ** 1.2 * math.exp(-t / 0.18), 2.4)
    madeira = tom(0.12, lambda t: 88 + 60 * math.exp(-t / 0.01), batida(0.001, 0.028))
    return junta((tapa, 0), (vezes(corda, lambda t: 1, 0.42), 0.001), (ar, 0.006), (vezes(madeira, lambda t: 1, 0.8), 0))


def flecha_acerto():
    estalo = vezes(faixa(ruido(0.05, 135), lambda t: 2900, 1.8), batida(0.0004, 0.006), 1.9)
    baque = tom(0.22, lambda t: 86 + 130 * math.exp(-t / 0.012), batida(0.001, 0.042))
    vara = som(0.36, lambda t: (math.sin(2 * math.pi * 236 * t) + 0.5 * math.sin(2 * math.pi * 640 * t)) * (0.5 + 0.5 * math.cos(2 * math.pi * 31 * t))
               * math.exp(-t / 0.080) * min(1.0, t / 0.002))
    x = ruido(0.16, 136)
    lascas = faixa([v * f for v, f in zip(x, graos(len(x), 137, (0.001, 0.003), (0.004, 0.020), lambda p: 1 - p))], lambda t: 3900, 1.3)
    return junta((estalo, 0), (baque, 0), (vezes(vara, lambda t: 1, 0.45), 0.004), (lascas, 0.006))


def caveira_lancar():
    dura = 0.95
    chama = vezes(grave(ruido(dura, 138), lambda t: 500 + 2800 * math.exp(-t / 0.16)), batida(0.012, 0.24), 2.6)
    baque = tom(0.4, lambda t: 40 + 74 * math.exp(-t / 0.05), batida(0.004, 0.11))
    # O vento no osso oco: três alturas que descem juntas e tremem. Não é voz (a do Feiticeiro é do dublador), mas geme.
    oco = [(vezes(faixa(ruido(dura, 139 + n), lambda t, h=h: h * (1 - 0.40 * t) * (1 + 0.035 * math.sin(2 * math.pi * 6.5 * t)), 0.07),
                  lambda t: math.sin(math.pi * min(1, t / dura)) ** 1.2, g), 0) for n, (h, g) in enumerate(((392, 6.5), (588, 5.0), (930, 3.4)))]
    return junta((chama, 0), (baque, 0), *oco)


def caveira_estoura():
    baque = tom(0.6, lambda t: 42 + 92 * math.exp(-t / 0.03), batida(0.002, 0.14))
    chama = vezes(faixa(ruido(0.95, 142), lambda t: 420 + 2700 * math.exp(-t / 0.06), 2.1), batida(0.003, 0.18), 2.0)
    r, cacos = random.Random(143), []
    for _ in range(18):                               # os cacos quicam no chão: cada um com a sua altura, ralos no fim
        alto, onde = r.uniform(1100, 3300), r.random() ** 1.4
        cacos.append((vezes(sino(0.06, ((alto, 0.8, 0.009), (alto * 2.3, 0.4, 0.005))), lambda t: 1, r.uniform(0.25, 0.7) * (1.1 - onde)), 0.07 + 0.72 * onde))
    return junta((baque, 0), (chama, 0), (osso(144, 1.2), 0), (osso(145, 0.7), 0.045), *cacos)


def passo(semente):
    a = random.Random(semente).uniform(0.92, 1.09)
    x = ruido(0.11, semente)                          # a sola que empurra o chão: grãos de areia na pedra
    raspa = faixa([v * f for v, f in zip(x, graos(len(x), semente + 1, (0.002, 0.006), (0.002, 0.007), lambda p: (1 - p) ** 1.2))], lambda t: a * (2100 - 7000 * t), 1.5)
    ar = vezes(faixa(ruido(0.34, semente + 2), lambda t: a * (260 + 640 * math.sin(math.pi * min(1, t / 0.30))), 1.4), lambda t: math.sin(math.pi * min(1, t / 0.34)) ** 1.8, 1.9)
    pe = tom(0.14, lambda t: a * (62 + 58 * math.exp(-t / 0.012)), batida(0.002, 0.026))
    freia = vezes(faixa(ruido(0.10, semente + 3), lambda t: a * 1500, 1.7), batida(0.004, 0.022), 0.5)
    return junta((vezes(raspa, lambda t: 1, 1.1), 0), (ar, 0.01), (vezes(pano(semente + 4), lambda t: 1, 0.7), 0.03), (vezes(pe, lambda t: 1, 0.6), 0.28), (freia, 0.285))


def tempo_para():
    # A fita perde a força: a altura de tudo escorrega para menos da metade, e o ar do pátio some junto.
    cansa = lambda t: 0.46 + 0.54 * math.exp(-t / 0.20)
    gongo = junta(*((tom(1.25, lambda t, h=h: h * cansa(t), lambda t, f=f, d=d: f * min(1.0, t / 0.004) * math.exp(-t / d)), 0)
                    for h, f, d in ((104, 1.0, 0.42), (157, 0.55, 0.34), (213, 0.40, 0.26), (322, 0.20, 0.16), (467, 0.11, 0.10))))
    ar = vezes(grave(ruido(0.6, 140), lambda t: 90 + 5200 * math.exp(-t / 0.055)), batida(0.012, 0.11), 1.6)
    peito = tom(0.9, lambda t: 40 + 26 * math.exp(-t / 0.10), batida(0.010, 0.22))
    return junta((gongo, 0), (ar, 0), (vezes(peito, lambda t: 1, 0.7), 0.02))


def garra(semente):
    a = random.Random(semente).uniform(0.9, 1.12)
    arco = lambda t: math.sin(math.pi * min(1, t / 0.2))
    fios = [(vezes(faixa(ruido(0.21, semente + n), lambda t, n=n: a * (900 + 430 * n) * (0.55 + 1.1 * arco(t)), 0.5), lambda t: arco(t) ** 2.4, 1.4),
             0.012 * n) for n in range(4)]
    chama = vezes(grave(ruido(0.5, semente + 5), lambda t: a * (380 + 3000 * math.exp(-t / 0.07))), batida(0.03, 0.12), 2.4)
    baque = tom(0.25, lambda t: 52 + 70 * math.exp(-t / 0.03), batida(0.004, 0.06))
    return junta((chama, 0.02), (vezes(baque, lambda t: 1, 0.6), 0.02), *fios)


def coluna():
    dura = 1.15
    sobe = lambda t: min(1.0, t / 0.14) if t < 0.30 else math.exp(-(t - 0.30) / 0.24)
    ronco = vezes(grave(ruido(dura, 150), lambda t: 240 + 2600 * sobe(t)), sobe, 2.6)
    gira = vezes(faixa(ruido(dura, 151), lambda t: (420 + 900 * min(1, t / 0.4)) * (1 + 0.45 * math.sin(2 * math.pi * 7.5 * t)), 1.0), sobe, 1.5)
    baque = tom(0.7, lambda t: 44 + 80 * math.exp(-t / 0.04), batida(0.004, 0.17))
    x = ruido(dura, 152)
    estalos = faixa([v * f for v, f in zip(x, graos(len(x), 153, (0.001, 0.004), (0.012, 0.05), lambda p: sobe(p * dura)))], lambda t: 2600, 1.4)
    return junta((ronco, 0), (gira, 0), (baque, 0), (vezes(estalos, lambda t: 1, 1.1), 0))


def pedrinhas(quantas, semente, de, ate_, forca):
    r, y = random.Random(semente), []
    for _ in range(quantas):
        alto, onde = r.uniform(420, 1500), r.random() ** 1.3
        y.append((vezes(sino(0.07, ((alto, 0.8, 0.008), (alto * 1.7, 0.5, 0.005), (alto * 2.9, 0.3, 0.003))), lambda t: 1, r.uniform(0.4, 1.0) * forca),
                  de + (ate_ - de) * onde))
    return y


def racha_chao():
    funda = tom(1.0, lambda t: 34 + 96 * math.exp(-t / 0.045), batida(0.003, 0.26))
    x = ruido(0.8, 160)
    trinca = faixa([v * f for v, f in zip(x, graos(len(x), 161, (0.003, 0.014), (0.006, 0.035), lambda p: (1 - p) ** 1.4))],
                   lambda t: 900 + 1500 * math.exp(-t / 0.10), 1.8)
    return junta((vezes(bastao_chao(), lambda t: 1, 0.9), 0), (funda, 0), (vezes(trinca, lambda t: 1, 2.0), 0.01), *pedrinhas(14, 162, 0.18, 0.88, 0.5))


def pedra_corre():
    # A onda anda 12 m por segundo e levanta uma laje a cada 1,2 m: dez por segundo, até ela sumir.
    dura, r = 1.9, random.Random(171)
    some = lambda t: min(1, t / 0.05) * (1 if t < 1.1 else math.exp(-(t - 1.1) / 0.25))
    treme = lambda t: 0.7 + 0.3 * math.sin(2 * math.pi * 10 * t)
    y = [(vezes(grave(ruido(dura, 170), lambda t: 180 * treme(t)), lambda t: some(t) * treme(t), 5.0), 0)]
    for n in range(16):
        t0 = 0.02 + n * 0.10 + r.uniform(0, 0.03)
        alto = r.uniform(380, 1000)
        y.append((vezes(faixa(ruido(0.16, 172 + n), lambda t: alto * (1 + 1.2 * math.exp(-t / 0.015)), 1.7), batida(0.002, 0.035), 1.5 * some(t0)), t0))
        y.append((vezes(tom(0.16, lambda t: 50 + 60 * math.exp(-t / 0.02), batida(0.003, 0.045)), lambda t: some(t0), 0.8), t0))
    return junta(*y)


def pedra_bate():
    return junta((pancada(190), 0), (vezes(bastao_chao(), lambda t: 1, 0.45), 0), (osso(191, 0.7), 0.004), *pedrinhas(5, 192, 0.05, 0.28, 0.35))


def bastao_voa():
    # Oito meias voltas em 0,9 s: a altura cai enquanto ele se afasta e sobe quando ele volta.
    return junta(*((vezes(volta_do_bastao(0.17, 200 + n, 760 + 60 * abs(n - 3.5)), lambda t: 1, 0.55 + 0.13 * abs(n - 3.5)), 0.11 * n) for n in range(8)))


def bastao_pega():
    madeira = vezes(sino(0.16, ((430, 0.8, 0.030), (760, 0.6, 0.020), (1290, 0.35, 0.012))), lambda t: 1, 0.9)
    palma = vezes(faixa(ruido(0.09, 210), lambda t: 1300 + 1500 * math.exp(-t / 0.01), 1.6), batida(0.0008, 0.016), 1.4)
    return junta((madeira, 0), (palma, 0), (tom(0.16, lambda t: 88 + 60 * math.exp(-t / 0.015), batida(0.002, 0.035)), 0))


def gongo(altura, dura):
    # As parciais altas chegam depois da batida, como no bronze grande.
    partes = ((1.0, 1.0, 0.9, 0.004), (1.51, 0.55, 0.7, 0.010), (2.05, 0.42, 0.55, 0.03), (2.74, 0.26, 0.42, 0.06), (3.76, 0.16, 0.30, 0.09), (5.10, 0.09, 0.2, 0.12))
    return som(dura, lambda t: sum(f * math.sin(2 * math.pi * altura * h * t) * min(1.0, t / s) * math.exp(-t / d) for h, f, d, s in partes))


def furia_long():
    chama = vezes(grave(ruido(1.5, 220), lambda t: 420 + 3600 * math.exp(-t / 0.13)), lambda t: batida(0.05, 0.30)(t), 2.8)
    puxa = vezes(faixa(ruido(0.12, 221), lambda t: 500 + 9000 * t, 1.3), lambda t: (t / 0.12) ** 2, 1.0)
    x = ruido(1.4, 222)
    estalos = faixa([v * f for v, f in zip(x, graos(len(x), 223, (0.001, 0.004), (0.015, 0.07), lambda p: (1 - p) ** 1.5))], lambda t: 2400, 1.4)
    baque = tom(0.9, lambda t: 36 + 96 * math.exp(-t / 0.05), batida(0.004, 0.24))
    return junta((puxa, 0), (chama, 0.10), (baque, 0.11), (vezes(gongo(92, 1.7), lambda t: 1, 0.8), 0.11), (vezes(estalos, lambda t: 1, 1.0), 0.14))


def furia_shen():
    ronco = vezes(grave(ruido(1.6, 230), lambda t: 110 + 260 * math.exp(-t / 0.2)), batida(0.05, 0.45), 6.0)
    baque = tom(1.1, lambda t: 30 + 84 * math.exp(-t / 0.06), batida(0.004, 0.30))
    return junta((vezes(bastao_chao(), lambda t: 1, 0.7), 0), (baque, 0), (ronco, 0.01), (vezes(gongo(69, 1.8), lambda t: 1, 0.9), 0.01), *pedrinhas(22, 231, 0.10, 1.35, 0.32))


def coracao():
    bate = lambda f: vezes(tom(0.24, lambda t: 44 + 42 * math.exp(-t / 0.022), batida(0.007, 0.050)), lambda t: 1, f)
    fundo = [0.0] * int(1.2 * TAXA)                   # duas batidas em 1,2 s: cem por minuto
    return junta((fundo, 0), (bate(1.0), 0.01), (bate(0.62), 0.19), (bate(0.94), 0.61), (bate(0.58), 0.79))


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


def garganta(dura, semente, altura, bocas, envelope, aspero):
    """Um grito de bicho: a corda vocal que falha (serra com a altura tremida), mais o ar, pelas ressonâncias da boca."""
    r, fase, voz = random.Random(semente), 0.0, []
    treme = [r.uniform(0, 6.28) for _ in range(3)]
    for i in range(int(dura * TAXA)):
        t = i / TAXA
        f = altura(t) * (1 + 0.05 * math.sin(2 * math.pi * 23 * t + treme[0]) + 0.035 * math.sin(2 * math.pi * 37 * t + treme[1]))
        fase += f / TAXA
        falha = 0.62 + 0.38 * math.sin(math.pi * fase + treme[2])       # uma batida sim, outra não: é o que faz roncar
        voz.append((1 - 2 * (fase % 1.0)) * falha + aspero * r.uniform(-1, 1))
    return junta(*((vezes(faixa(voz, lambda t, b=b: b(t), 0.35), envelope, g), 0) for b, g in bocas))


def rugido():
    ar = lambda t: min(1, t / 0.05) * (1 if t < 0.55 else math.exp(-(t - 0.55) / 0.16))
    return junta((garganta(1.2, 300, lambda t: 78 + 60 * math.exp(-((t - 0.22) / 0.2) ** 2) - 22 * t,
                           ((lambda t: 430 + 260 * math.exp(-((t - 0.25) / 0.25) ** 2), 1.0), (lambda t: 1150, 0.55), (lambda t: 2500, 0.28)), ar, 0.55), 0),
                 (vezes(tom(1.0, lambda t: 46, batida(0.05, 0.3)), lambda t: 1, 0.5), 0))


def ronco_de_pedra():
    # O Gigante não tem garganta: duas mós que se arrastam, e o vão da cisterna respondendo.
    dura = 1.7
    ar = lambda t: min(1, t / 0.12) * (1 if t < 0.8 else math.exp(-(t - 0.8) / 0.25))
    mo = lambda t: 0.45 + 0.55 * abs(math.sin(2 * math.pi * (9 - 3 * t) * t))
    x = ruido(dura, 310)
    raspa = faixa([v * f for v, f in zip(x, graos(len(x), 311, (0.004, 0.02), (0.004, 0.02), lambda p: ar(p * dura)))], lambda t: 420 + 260 * ar(t), 1.4)
    return junta((vezes(grave(ruido(dura, 312), lambda t: 150 + 90 * ar(t)), lambda t: ar(t) * mo(t), 6.0), 0), (vezes(raspa, mo, 2.4), 0),
                 (garganta(dura, 313, lambda t: 41 + 9 * ar(t), ((lambda t: 210, 1.0), (lambda t: 520, 0.4)), ar, 0.3), 0), *pedrinhas(16, 314, 0.3, 1.5, 0.3))


def grito_do_vento():
    # O Feiticeiro: ar que assobia, três vozes juntas que não são de ninguém.
    ar = lambda t: min(1, t / 0.07) * (1 if t < 0.4 else math.exp(-(t - 0.4) / 0.2))
    vozes = [(vezes(faixa(ruido(1.1, 320 + n), lambda t, a=a: a * (1 + 0.25 * ar(t) + 0.03 * math.sin(2 * math.pi * 6 * t + n)), 0.10), ar, 1.6), 0.02 * n)
             for n, a in enumerate((310, 465, 780))]
    return junta(*vozes, (vezes(grave(ruido(1.1, 325), lambda t: 200 + 700 * ar(t)), ar, 1.6), 0))


def raio_solta():
    x = ruido(0.7, 330)
    estalo = faixa([v * f for v, f in zip(x, graos(len(x), 331, (0.0006, 0.003), (0.002, 0.018), lambda p: (1 - p) ** 2.2))], lambda t: 1700 + 4200 * math.exp(-t / 0.05), 1.7)
    return junta((vezes(ruido(0.05, 332), batida(0.0003, 0.008), 1.6), 0), (vezes(estalo, lambda t: 1, 2.4), 0),
                 (tom(0.5, lambda t: 48 + 260 * math.exp(-t / 0.018), batida(0.001, 0.11)), 0), (vezes(grave(ruido(0.6, 333), lambda t: 300), batida(0.02, 0.14), 3.0), 0.03))


def protecao_ergue():
    sobe = lambda t: (t / 0.4) ** 2 if t < 0.4 else math.exp(-(t - 0.4) / 0.35)
    return junta((vezes(faixa(ruido(1.4, 340), lambda t: 260 + 1500 * min(1, t / 0.4), 0.8), sobe, 1.6), 0), (vezes(gongo(138, 1.6), lambda t: 1, 0.55), 0.38),
                 (tom(0.8, lambda t: 58 + 40 * math.exp(-t / 0.05), batida(0.004, 0.2)), 0.38))


def protecao_bate():
    return junta((vezes(gongo(276, 0.7), lambda t: math.exp(-t / 0.16), 0.9), 0), (vezes(ruido(0.03, 350), batida(0.0004, 0.006), 0.6), 0),
                 (tom(0.25, lambda t: 96 + 60 * math.exp(-t / 0.02), batida(0.002, 0.06)), 0))


def transforma():
    # Seis segundos: o ar que roda cada vez mais depressa, ossos que estalam, e o estouro quando ele volta ao chão, aos 5,95 s.
    dura, r = 7.2, random.Random(361)
    cresce = lambda t: min(1, t / 5.9) ** 1.5 if t < 5.92 else 0.0
    volta = lambda t: 0.55 + 0.45 * math.sin(2 * math.pi * (1.2 + 0.55 * t) * t)
    y = [(vezes(faixa(ruido(dura, 360), lambda t: (240 + 1500 * cresce(t)) * (0.8 + 0.3 * volta(t)), 0.9), lambda t: (0.12 + cresce(t)) * volta(t) * (t < 5.92), 1.8), 0),
         (vezes(grave(ruido(dura, 362), lambda t: 90 + 160 * cresce(t)), lambda t: 0.25 * (t < 5.92) + cresce(t), 4.0), 0)]
    for _ in range(13):
        y.append((osso(370 + _, r.uniform(0.35, 0.8)), 0.5 + 3.4 * r.random()))
    y += [(tom(1.2, lambda t: 34 + 110 * math.exp(-t / 0.05), batida(0.003, 0.32)), 5.92), (vezes(grave(ruido(1.2, 363), lambda t: 300 + 4200 * math.exp(-t / 0.12)), batida(0.004, 0.22), 2.6), 5.92),
          (vezes(gongo(78, 1.25), lambda t: 1, 0.7), 5.92)]
    return junta(*y)


def conjunto_ergue():
    dura = 0.95
    ronca = lambda t: min(1, t / 0.04) * (1 if t < 0.42 else math.exp(-(t - 0.42) / 0.12))
    chama = lambda t: 0 if t < 0.2 else min(1, (t - 0.2) / 0.5) ** 1.4
    return junta((racha_chao(), 0), (vezes(grave(ruido(dura, 380), lambda t: 170 + 120 * ronca(t)), ronca, 6.0), 0),
                 (vezes(faixa(ruido(dura, 381), lambda t: 380 + 1300 * chama(t), 1.0), chama, 1.6), 0), *pedrinhas(20, 382, 0.05, 0.8, 0.4))


def conjunto_estoura():
    return junta((vezes(ruido(0.04, 390), batida(0.0004, 0.008), 1.4), 0), (tom(1.6, lambda t: 29 + 130 * math.exp(-t / 0.05), batida(0.003, 0.42)), 0),
                 (vezes(grave(ruido(1.8, 391), lambda t: 260 + 5200 * math.exp(-t / 0.16)), batida(0.004, 0.36), 3.2), 0),
                 (vezes(gongo(69, 1.8), lambda t: 1, 0.7), 0.01), (vezes(gongo(92, 1.7), lambda t: 1, 0.5), 0.01), *pedrinhas(34, 392, 0.12, 1.7, 0.4))


def lobo_rosna():
    ar = lambda t: min(1, t / 0.06) * (1 if t < 0.30 else math.exp(-(t - 0.30) / 0.07))
    x = ruido(0.6, 401)
    range_ = faixa([v * f for v, f in zip(x, graos(len(x), 402, (0.003, 0.010), (0.004, 0.014), lambda p: ar(p * 0.6)))], lambda t: 640 + 300 * t, 0.8)
    return junta((garganta(0.6, 400, lambda t: 62 + 30 * t, ((lambda t: 330 + 260 * t, 1.0), (lambda t: 900, 0.5), (lambda t: 2300, 0.18)), ar, 0.7), 0), (vezes(range_, lambda t: 1, 1.3), 0))


def lobo_morde():
    ar = lambda t: min(1, t / 0.02) * math.exp(-t / 0.10)
    return junta((garganta(0.45, 410, lambda t: 118 - 90 * t, ((lambda t: 620 - 500 * t, 1.0), (lambda t: 1400, 0.5), (lambda t: 2700, 0.25)), ar, 0.6), 0),
                 (osso(411, 1.0), 0.03), (osso(412, 0.6), 0.055), (tom(0.2, lambda t: 70 + 90 * math.exp(-t / 0.02), batida(0.002, 0.05)), 0.03))


def lobo_salta():
    ar = lambda t: min(1, t / 0.025) * (1 if t < 0.14 else math.exp(-(t - 0.14) / 0.08))
    corta = vezes(faixa(ruido(0.6, 421), lambda t: 500 + 900 * math.sin(math.pi * min(1, t / 0.5)), 1.2), lambda t: math.sin(math.pi * min(1, t / 0.55)) ** 2, 0.6)
    return junta((garganta(0.6, 420, lambda t: 105 + 95 * math.exp(-((t - 0.07) / 0.06) ** 2) - 40 * t,
                           ((lambda t: 480 + 420 * math.exp(-((t - 0.08) / 0.07) ** 2), 1.0), (lambda t: 1300, 0.55), (lambda t: 2700, 0.25)), ar, 0.5), 0), (corta, 0.08))


def lobo_gane():
    ar = lambda t: min(1, t / 0.015) * (1 if t < 0.10 else math.exp(-(t - 0.10) / 0.09))
    altura = lambda t: 330 + 330 * math.exp(-((t - 0.05) / 0.05) ** 2) - 260 * t
    return junta((garganta(0.5, 430, altura, ((lambda t: 1.6 * altura(t), 1.0), (lambda t: 1500, 0.5), (lambda t: 2900, 0.2)), ar, 0.18), 0))


def vozes_da_alma(dura, semente, alturas, ar, desce):
    """Vozes de ar, sem corda vocal: cada uma é um sopro muito estreito e o seno que mora nele, com o mesmo tremor."""
    partes = []
    for n, a in enumerate(alturas):
        altura = lambda t, a=a, n=n: a * (1 - desce * t) * (1 + 0.022 * math.sin(2 * math.pi * 5.2 * t + 1.9 * n))
        partes += [(vezes(faixa(ruido(dura, semente + n), altura, 0.09), ar, 2.6), 0.025 * n), (tom(dura, altura, lambda t: 0.16 * ar(t)), 0.025 * n)]
    return partes


def lamento():
    ar = lambda t: min(1, t / 0.09) * (1 if t < 0.55 else math.exp(-(t - 0.55) / 0.28))
    return junta(*vozes_da_alma(1.5, 440, (523, 622, 784), ar, 0.26), (vezes(grave(ruido(1.5, 445), lambda t: 200 + 260 * ar(t)), ar, 0.6), 0))


def lamento_acerta():
    ar = batida(0.006, 0.22)
    return junta(*vozes_da_alma(0.9, 450, (415, 494), ar, 0.45), (tom(0.5, lambda t: 44 + 70 * math.exp(-t / 0.03), batida(0.003, 0.11)), 0),
                 (vezes(grave(ruido(0.9, 455), lambda t: 300 + 2600 * math.exp(-t / 0.07)), ar, 2.0), 0), (vezes(gongo(156, 0.9), batida(0.004, 0.25), 0.35), 0.01))


def alma_some():
    ar = lambda t: (min(1, t / 0.32) ** 2.2) if t < 0.32 else math.exp(-(t - 0.32) / 0.10)
    r, elos = random.Random(461), []
    for k in range(9):                                # os elos batem no chão, cada vez mais juntos
        alto = r.uniform(1700, 3100)
        elos.append((vezes(sino(0.12, ((alto, 0.6, 0.020), (alto * 1.51, 0.4, 0.013), (alto * 2.7, 0.2, 0.007))), lambda t: 1, 0.42 * (1 - 0.07 * k)), 0.34 + 0.42 * (k / 9) ** 0.7 + r.uniform(0, 0.012)))
    return junta(*vozes_da_alma(1.0, 460, (392, 587), ar, -0.35), (vezes(faixa(ruido(1.0, 465), lambda t: 500 + 1900 * min(1, t / 0.32), 1.5), ar, 1.4), 0), *elos)


def sino_do_templo():
    # Bronze grande: a pancada do malho, a nota funda que demora e duas quase iguais que ondulam juntas.
    malho = tom(0.25, lambda t: 70 + 90 * math.exp(-t / 0.02), batida(0.002, 0.07))
    notas = sino(5.0, ((98, 0.75, 1.9), (98.9, 0.55, 2.1), (196.5, 0.50, 1.5), (236, 0.42, 1.2), (294, 0.34, 0.95), (392, 0.24, 0.7), (527, 0.18, 0.45), (790, 0.10, 0.25), (1180, 0.06, 0.12)))
    return junta((malho, 0), (vezes(faixa(ruido(0.06, 500), lambda t: 1500, 1.8), batida(0.0008, 0.012), 0.7), 0), (notas, 0.002))


def gongo_do_altar():
    # Bronze chato: a pancada macia, e as notas de cima que só florescem depois dela, desafinadas entre si.
    maceta = tom(0.3, lambda t: 58 + 50 * math.exp(-t / 0.03), batida(0.004, 0.10))
    fundo = sino(3.6, ((82, 0.80, 1.4), (83.1, 0.60, 1.5), (131, 0.45, 1.1), (174, 0.38, 0.9)))
    alto = sino(3.0, ((263, 0.30, 0.8), (347, 0.26, 0.7), (351, 0.22, 0.7), (478, 0.20, 0.55), (611, 0.16, 0.45), (823, 0.11, 0.35), (1090, 0.07, 0.28)))
    flor = [a * min(1.0, i / TAXA / 0.16) for i, a in enumerate(alto)]
    chiado = vezes(faixa(ruido(1.6, 905), lambda t: 3200 - 900 * t, 0.8), lambda t: min(1.0, t / 0.12) * math.exp(-t / 0.45), 0.30)
    return junta((maceta, 0), (fundo, 0.002), (flor, 0.01), (chiado, 0.02))


def bambu_racha():
    r, y = random.Random(510), [(tom(0.25, lambda t: 58 + 80 * math.exp(-t / 0.02), batida(0.002, 0.06)), 0), (molhado(0.35, 511, 16, 0.6), 0.02)]
    for k in range(7):                                # as varas estalam, uma atrás da outra, ocas
        alto, quando = r.uniform(520, 1050), 0.0 if k == 0 else r.uniform(0.01, 0.20)
        y.append((vezes(sino(0.10, ((alto, 0.8, 0.014), (alto * 2.6, 0.5, 0.008), (alto * 4.1, 0.3, 0.004))), lambda t: 1, 1.0 if k == 0 else r.uniform(0.25, 0.7)), quando))
        y.append((vezes(faixa(ruido(0.04, 512 + k), lambda t: 2600, 2.0), batida(0.0006, 0.007), 1.1 if k == 0 else 0.5), quando))
    return junta(*y)


def raiz_prende():
    def range_(semente, base, dura):
        n = int(dura * TAXA)
        g = graos(n, semente, (0.003, 0.008), (0.006, 0.022), lambda p: math.sin(math.pi * min(1, p)) ** 0.6)
        madeira = faixa(ruido(dura, semente + 1), lambda t: base * (1 + 0.5 * t / dura), 0.9)
        return [a * b * 4.5 for a, b in zip(madeira, g)]
    terra = vezes(grave(ruido(0.8, 523), lambda t: 420), lambda t: batida(0.03, 0.22)(t), 2.6)
    aperta = tom(0.3, lambda t: 62 + 40 * math.exp(-t / 0.03), batida(0.004, 0.09))
    return junta((terra, 0), (range_(520, 430, 0.75), 0), (range_(526, 760, 0.55), 0.12), (aperta, 0.42))


def espeto_fura():
    ferro = sino(0.7, ((610, 0.30, 0.16), (1290, 0.24, 0.13), (2130, 0.15, 0.08), (3370, 0.08, 0.05)))
    return junta((tom(0.25, lambda t: 54 + 90 * math.exp(-t / 0.016), batida(0.002, 0.07)), 0), (vezes(ferro, lambda t: 1, 0.7), 0.004),
                 (molhado(0.45, 530, 26, 1.0), 0.01), (vezes(osso(533), lambda t: 1, 0.5), 0.03))


def trovao():
    # Estala em cima da cabeça e rola: vários tombos do mesmo ar, cada vez mais longe e mais surdos.
    estalo = vezes(ruido(0.12, 540), lambda t: batida(0.0004, 0.018)(t) * (0.6 + 0.4 * math.sin(2 * math.pi * 61 * t)), 1.6)
    y, r = [(estalo, 0), (tom(1.0, lambda t: 31 + 120 * math.exp(-t / 0.04), batida(0.002, 0.26)), 0)], random.Random(541)
    for k in range(7):
        corte_, forca = 1900 * 0.62 ** k, 2.6 * 0.80 ** k
        y.append((vezes(grave(ruido(1.5, 542 + k), lambda t, c=corte_: 90 + c * math.exp(-t / 0.22)), batida(0.01 + 0.02 * k, 0.24 + 0.05 * k), forca), 0.24 * k * r.uniform(0.7, 1.2)))
    return junta(*y)


def tronco_vem():
    # O ronco que cresce da encosta: tombos surdos, cada vez mais perto, e galho que quebra.
    r, y, t = random.Random(560), [(vezes(grave(ruido(1.5, 561), lambda t: 110 + 160 * t), lambda t: (t / 1.5) ** 1.6, 3.2), 0)], 0.05
    while t < 1.4:
        y.append((tom(0.22, lambda s: 48 + 34 * math.exp(-s / 0.02), lambda s, f=0.25 + 0.7 * t / 1.5: f * batida(0.006, 0.06)(s)), t))
        if r.random() < 0.45:
            alto = r.uniform(500, 1100)
            y.append((vezes(sino(0.06, ((alto, 0.7, 0.008), (alto * 2.3, 0.4, 0.004))), lambda s: 1, 0.3 * t), t + 0.03))
        t += 0.17 - 0.05 * t
    return junta(*y)


def tronco_rola():
    r, y, t = random.Random(570), [(vezes(grave(ruido(2.6, 571), lambda t: 260), lambda t: math.sin(math.pi * min(1, t / 2.6)) ** 0.5, 3.0), 0)], 0.0
    while t < 2.4:                                    # uma volta e meia por segundo, com o toco batendo a cada volta
        y.append((tom(0.3, lambda s: 42 + 60 * math.exp(-s / 0.022), lambda s, f=r.uniform(0.6, 1.0): f * batida(0.004, 0.08)(s)), t))
        y.append((vezes(faixa(ruido(0.09, int(580 + t * 100)), lambda s: 700, 2.2), batida(0.002, 0.02), 0.8), t))
        t += 1 / 3.0 * r.uniform(0.88, 1.12)
    return junta(*y)


def corrente_enrosca():
    r, y = random.Random(600), [(tom(0.25, lambda t: 66 + 60 * math.exp(-t / 0.02), batida(0.003, 0.07)), 0)]
    for k in range(22):                               # os elos correm e, no fim, esticam de uma vez
        quando, alto = 0.75 * (k / 22) ** 1.35, r.uniform(1350, 2700)
        y.append((vezes(sino(0.16, ((alto, 0.6, 0.028), (alto * 1.47, 0.45, 0.018), (alto * 2.63, 0.25, 0.009))), lambda t: 1, r.uniform(0.25, 0.6)), quando))
    y.append((vezes(sino(0.6, ((420, 0.5, 0.15), (890, 0.4, 0.11), (1730, 0.3, 0.07))), lambda t: 1, 0.9), 0.0))
    return junta(*y)


def vidro_quebra():
    r = random.Random(620)
    y = [(tom(0.18, lambda t: 88 + 90 * math.exp(-t / 0.015), batida(0.001, 0.05)), 0), (vezes(faixa(ruido(0.35, 621), lambda t: 5200 - 3000 * t, 2.2), batida(0.0006, 0.05), 1.9), 0)]
    for k in range(60):                               # os cacos: muitos de saída, poucos pingando no chão depois
        quando, alto = 1.5 * r.random() ** 2.4, r.uniform(2300, 8200)
        y.append((vezes(sino(0.14, ((alto, 0.6, 0.022), (alto * 1.62, 0.35, 0.013))), lambda t: 1, r.uniform(0.08, 0.42) * (1 - 0.45 * quando)), quando))
    return junta(*y)


def ritual_sobe():
    # O cântico: vozes fundas sem palavra, uma quinta acima da outra, que sobem até o golpe. Dura o aviso da tabela (2 s).
    sobe = lambda t: min(1.0, t / 1.95) ** 1.5 * (1 if t < 1.95 else max(0.0, 1 - (t - 1.95) / 0.12))
    def voz(h, semente):
        fase, y, r = 0.0, [], random.Random(semente)
        treme = r.uniform(0, 6.28)
        for i in range(int(2.1 * TAXA)):              # a corda vocal limpa, com um vibrato lento; a boca fecha em "ô"
            fase += h * (1 + 0.011 * math.sin(2 * math.pi * 4.6 * i / TAXA + treme)) / TAXA
            y.append(1 - 2 * (fase % 1.0))
        return vezes(junta((faixa(y, lambda t: 340 + 60 * t, 0.7), 0), (vezes(faixa(y, lambda t: 720 + 150 * t, 0.5), lambda t: 1, 0.5), 0)), sobe, 1.5)
    return junta(*((voz(h, 640 + k), 0) for k, h in enumerate((73.4, 74.1, 110.0, 146.8))), (vezes(gongo(73.4, 2.0), sobe, 0.5), 0), (vezes(faixa(ruido(2.1, 660), lambda t: 400 + 900 * t, 1.8), sobe, 0.6), 0))


def ritual_queima():
    chama = vezes(faixa(ruido(1.3, 670), lambda t: 240 + 1700 * math.exp(-t / 0.2), 2.6), batida(0.01, 0.30), 2.4)
    return junta((tom(1.1, lambda t: 36 + 90 * math.exp(-t / 0.05), batida(0.003, 0.30)), 0), (chama, 0), (vezes(gongo(98, 1.4), lambda t: 1, 0.6), 0))


def brasa_espalha():
    r, n = random.Random(680), int(0.9 * TAXA)
    chama = vezes(faixa(ruido(0.9, 681), lambda t: 300 + 1500 * math.exp(-t / 0.12), 2.4), batida(0.006, 0.18), 1.9)
    ferro = sino(0.8, ((330, 0.35, 0.18), (742, 0.30, 0.14), (1390, 0.18, 0.09)))
    estalos = [v * g for v, g in zip(faixa(ruido(0.9, 682), lambda t: 3600, 1.8), graos(n, 683, (0.001, 0.003), (0.008, 0.045), lambda p: (1 - p) ** 1.5))]
    return junta((tom(0.25, lambda t: 60 + 80 * math.exp(-t / 0.02), batida(0.002, 0.07)), 0), (chama, 0), (vezes(ferro, lambda t: 1, 0.7), 0.002), (vezes(estalos, lambda t: 1, 2.2), 0.03))


def escada_abaixo():
    r, y = random.Random(700), []
    for k in range(4):
        y.append((vezes(corpo_cai(), lambda t: 1, 0.95 - 0.17 * k), 0.19 * k + r.uniform(0, 0.03)))
    return junta(*y)


def vao():
    # Quem cai no vão: o ar que sobe e, muito embaixo, o eco do tombo.
    ar = vezes(faixa(ruido(1.2, 710), lambda t: 1500 - 1000 * min(1, t / 1.1), 1.6), lambda t: math.sin(math.pi * min(1, t / 1.2)) ** 1.3, 1.5)
    longe = grave(corpo_cai(), lambda t: 260)
    return junta((ar, 0), *((vezes(longe, lambda t: 1, 1.6 * 0.5 ** k), 0.95 + 0.21 * k) for k in range(4)))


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
gravar("S_Perna_Vento", perna_vento, 0.55, 60.0)
gravar("S_Folego_Puxa", folego_puxa, 0.35, 200.0)
gravar("S_Folego_Solta", folego_solta, 0.5, 120.0)
gravar("S_Corpo_Cai", corpo_cai, 0.75)
gravar("S_Brasa_Por_Dentro", brasa_por_dentro, 0.7, 30.0)
gravar("S_Arco_Puxa", arco_puxa, 0.4, 160.0)
gravar("S_Arco_Solta", arco_solta, 0.65, 50.0)
gravar("S_Flecha_Acerto", flecha_acerto, 0.65, 40.0)
gravar("S_Caveira_Lancar", caveira_lancar, 0.7)
gravar("S_Caveira_Estoura", caveira_estoura, 0.85)
for n in (1, 2):
    gravar("S_Passo_%d" % n, lambda: passo(140 + 10 * n), 0.5, 50.0)
gravar("S_Tempo_Para", tempo_para, 0.7, 30.0)
for n in (1, 2):
    gravar("S_Garra_%d" % n, lambda: garra(240 + 10 * n), 0.65, 40.0)
gravar("S_Coluna", coluna, 0.8)
gravar("S_Racha_Chao", racha_chao, 0.85)
gravar("S_Pedra_Corre", pedra_corre, 0.7)
gravar("S_Pedra_Bate", pedra_bate, 0.75)
gravar("S_Bastao_Voa", bastao_voa, 0.55, 60.0)
gravar("S_Bastao_Pega", bastao_pega, 0.5, 60.0)
gravar("S_Furia_Long", furia_long, 0.85)
gravar("S_Furia_Shen", furia_shen, 0.85)
gravar("S_Coracao", coracao, 0.6)
gravar("S_Rugido", rugido, 0.85, 40.0)
gravar("S_Ronco_De_Pedra", ronco_de_pedra, 0.85)
gravar("S_Grito_Do_Vento", grito_do_vento, 0.8, 60.0)
gravar("S_Raio", raio_solta, 0.8)
gravar("S_Protecao_Ergue", protecao_ergue, 0.7)
gravar("S_Protecao_Bate", protecao_bate, 0.6, 50.0)
gravar("S_Transforma", transforma, 0.85)
gravar("S_Conjunto_Ergue", conjunto_ergue, 0.85)
gravar("S_Conjunto_Estoura", conjunto_estoura, 0.9)
gravar("S_Lobo_Rosna", lobo_rosna, 0.6, 40.0)
gravar("S_Lobo_Morde", lobo_morde, 0.75, 40.0)
gravar("S_Lobo_Salta", lobo_salta, 0.75, 40.0)
gravar("S_Lobo_Gane", lobo_gane, 0.55, 120.0)
gravar("S_Lamento", lamento, 0.65, 60.0)
gravar("S_Lamento_Acerta", lamento_acerta, 0.75)
gravar("S_Alma_Some", alma_some, 0.6, 60.0)
gravar("S_Sino", sino_do_templo, 0.85)
gravar("S_Gongo", gongo_do_altar, 0.75)
gravar("S_Estacas", bambu_racha, 0.85)
gravar("S_Raizes", raiz_prende, 0.7)
gravar("S_Espetos", espeto_fura, 0.85)
gravar("S_Trovao", trovao, 0.95)
gravar("S_Tronco_Vem", tronco_vem, 0.75)
gravar("S_Tronco_Rola", tronco_rola, 0.8)
gravar("S_Corrente", corrente_enrosca, 0.7)
gravar("S_Vidro", vidro_quebra, 0.8)
gravar("S_Ritual_Sobe", ritual_sobe, 0.7)
gravar("S_Ritual_Queima", ritual_queima, 0.85)
gravar("S_Brasa_Espalha", brasa_espalha, 0.8)
gravar("S_Escada", escada_abaixo, 0.8)
gravar("S_Vao", vao, 0.7, 40.0)
gravar("S_Noite", noite, 0.35, 60.0, 1.0)
gravar("S_Fogo", fogo, 0.5, 60.0, 0.5)

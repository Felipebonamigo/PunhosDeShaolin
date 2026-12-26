# PUNHOS DE SHAOLIN — desenha as pinceladas da interface (barras, seta do "SIGA", círculo do jogador, o fundo dos avisos e
# os seis poderes): tinta de nanquim com as cerdas secando no fim do traço. São brancas com transparência; quem dá a cor é
# a tela.
#   python Tools/gerar-pinceladas.py [pasta da prova]
# Escreve em Art/Interface/ (fora do Git; este script refaz igual). Só usa a biblioteca Pillow.
import math
import os
import random
import sys

from PIL import Image

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SAIDA = os.path.join(RAIZ, "Art", "Interface")


def ruido(semente):
    """Ruído de valor em duas dimensões, de 0 a 1, liso."""
    sorte = random.Random(semente)
    tabela = [[sorte.random() for _ in range(256)] for _ in range(256)]

    def valor(x, y):
        i, j = math.floor(x), math.floor(y)
        fx, fy = x - i, y - j
        fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
        a, b = tabela[j & 255], tabela[(j + 1) & 255]
        i &= 255
        k = (i + 1) & 255
        return (a[i] + (a[k] - a[i]) * fx) * (1 - fy) + (b[i] + (b[k] - b[i]) * fx) * fy
    return valor


def degrau(a, b, x):
    t = min(1.0, max(0.0, (x - a) / (b - a)))
    return t * t * (3 - 2 * t)


def tinta(ao_longo, de_lado, comprido, cerdas, borda, seco_no_fim, semente_do_traco):
    """Quanta tinta há num ponto do traço. ao_longo: 0 no começo a 1 no fim; de_lado: -1 a 1 na largura;
    comprido: o traço em larguras (é o que estica as cerdas)."""
    u = ao_longo * comprido
    beira = 0.80 + 0.13 * (borda(u * 1.7, semente_do_traco) - 0.5) + 0.10 * (borda(u * 7.0, semente_do_traco + 9.5) - 0.5)
    pressao = degrau(0.0, 0.35, u) ** 0.5 * (1 - 0.35 * degrau(comprido - 1.4, comprido, u))
    corpo = 1 - degrau(beira * pressao - 0.10, beira * pressao + 0.02, abs(de_lado))
    # Cerdas: riscos finos ao longo do traço, que abrem conforme a tinta acaba e nas beiras.
    riscos = 0.6 * cerdas(u * 0.55, de_lado * 17 + 40) + 0.4 * cerdas(u * 1.9 + 70, de_lado * 34 + 90)
    seca = 0.02 + seco_no_fim * ao_longo ** 2.2 + 0.20 * abs(de_lado) ** 3
    return corpo * degrau(seca - 0.13, seca + 0.13, riscos)


def desenhar(nome, largura, altura, ponto):
    """ponto(x, y) → 0 a 1, com x e y no centro de cada pixel. Duas amostras por eixo tiram o serrilhado."""
    alfa = Image.new("L", (largura, altura))
    dados = []
    for y in range(altura):
        for x in range(largura):
            soma = sum(ponto(x + a, y + b) for a in (0.25, 0.75) for b in (0.25, 0.75))
            dados.append(int(255 * min(1.0, soma / 4)))
    alfa.putdata(dados)
    imagem = Image.new("RGBA", (largura, altura), (255, 255, 255, 0))
    imagem.putalpha(alfa)
    os.makedirs(SAIDA, exist_ok=True)
    imagem.save(os.path.join(SAIDA, nome + ".png"))
    print("[PINCEL] %-14s %dx%d, tinta em %.0f%% da área" % (nome, largura, altura, 100.0 * sum(dados) / 255 / len(dados)))
    return imagem


def barra(nome, largura, altura, semente, seco):
    cerdas, borda = ruido(semente), ruido(semente + 1)
    return desenhar(nome, largura, altura, lambda x, y: tinta(x / largura, 2 * y / altura - 1, largura / altura, cerdas, borda, seco, semente))


def circulo():
    """O círculo do zen, aberto embaixo: um traço só, que começa cheio e termina seco."""
    lado, cerdas, borda = 256, ruido(31), ruido(32)

    def ponto(x, y):
        dx, dy = x - lado / 2, y - lado / 2
        volta = ((math.atan2(dy, dx) - math.radians(118)) / (2 * math.pi)) % 1.0
        if volta > 0.94:
            return 0.0
        raio = 96 + 5 * math.sin(volta * 5.1)
        return tinta(volta / 0.94, (math.hypot(dx, dy) - raio) / 15.0, 19.0, cerdas, borda, 0.62, 3)
    return desenhar("T_Circulo", lado, lado, ponto)


def conta():
    """Uma conta de rosário de madeira polida: redonda, com o brilho da vela em cima e o furo do cordão dos lados."""
    lado, luz = 128, (-0.45, -0.62, 0.64)
    imagem = Image.new("RGBA", (lado, lado))
    pontos = imagem.load()
    for j in range(lado):
        for i in range(lado):
            x, y = (i + 0.5) / lado * 2.1 - 1.05, (j + 0.5) / lado * 2.1 - 1.05
            r = math.hypot(x, y)
            z = math.sqrt(max(0.0, 1 - r * r))
            clara = max(0.0, x * luz[0] + y * luz[1] + z * luz[2])
            tom = 0.30 + 0.55 * clara + 0.75 * clara ** 26
            tom *= 1 - 0.75 * degrau(0.26, 0.10, math.hypot((abs(x) - 0.93) * 1.3, y))
            v = int(255 * min(1.0, tom))
            pontos[i, j] = (v, v, v, int(255 * degrau(1.0, 0.965, r)))
    imagem.save(os.path.join(SAIDA, "T_Conta.png"))
    return imagem


def seta():
    """Dois traços que se encontram: a ponta do "SIGA"."""
    lado, cerdas, borda = 256, ruido(41), ruido(42)

    def traco(x, y, de, para, meia, semente):
        vx, vy = para[0] - de[0], para[1] - de[1]
        tamanho = math.hypot(vx, vy)
        ao_longo = ((x - de[0]) * vx + (y - de[1]) * vy) / (tamanho * tamanho)
        if not 0 <= ao_longo <= 1:
            return 0.0
        de_lado = ((x - de[0]) * -vy + (y - de[1]) * vx) / tamanho / meia
        return tinta(ao_longo, de_lado, tamanho / (2 * meia), cerdas, borda, 0.45, semente) if abs(de_lado) < 1 else 0.0

    return desenhar("T_Seta", lado, lado, lambda x, y: max(traco(x, y, (62, 26), (206, 138), 25, 5), traco(x, y, (208, 118), (66, 232), 25, 8)))


def mancha():
    """Tinta espalhada, macia nas beiras: vai atrás dos avisos, para o texto se ler por cima do fogo."""
    largura, altura, borda = 512, 160, ruido(51)

    def ponto(x, y):
        u, v = 2 * x / largura - 1, 2 * y / altura - 1
        n = 0.6 * borda(x / 60, y / 26) + 0.4 * borda(x / 21 + 50, y / 9)
        return 0.9 * (1 - degrau(0.30, 1.0, math.sqrt(u * u * 0.95 + v * v) + 0.45 * (n - 0.5)))
    return desenhar("T_Mancha", largura, altura, ponto)


def caminho(pontos, meia, seco, semente):
    """Um traço por uma linha de pontos, com meia largura `meia`: devolve quanta tinta há em (x, y)."""
    cerdas, borda, trechos, andado = ruido(semente), ruido(semente + 1), [], 0.0
    for a, b in zip(pontos, pontos[1:]):
        t = math.dist(a, b)
        trechos.append((a, b, t, andado))
        andado += t

    def ponto(x, y):
        perto = (meia, 0.0, 0.0)
        for (ax, ay), (bx, by), t, antes in trechos:
            vx, vy = (bx - ax) / t, (by - ay) / t
            s = min(t, max(0.0, (x - ax) * vx + (y - ay) * vy))
            dx, dy = x - ax - vx * s, y - ay - vy * s
            d = math.hypot(dx, dy)
            if d < perto[0]:
                perto = (d, (antes + s) / andado, math.copysign(d, dy * vx - dx * vy))
        return tinta(perto[1], perto[2] / meia, andado / (2 * meia), cerdas, borda, seco, semente) if perto[0] < meia else 0.0
    return ponto


def curva(conta, passos=22):
    return [conta(i / passos) for i in range(passos + 1)]


def poder(nome, *tracos):
    return desenhar("T_Poder_" + nome, 128, 128, lambda x, y: max(t(x, y) for t in tracos))


def poderes():
    """Os três de cada monge: do Long, o sopro que se abre, as garras e a coluna que gira; do Shen, o bastão na volta dele, a
    montanha rachada e o bastão que retorna."""
    onda = lambda de, ate_, alto, vezes_: curva(lambda t: (de[0] + (ate_[0] - de[0]) * t, de[1] + (ate_[1] - de[1]) * t + alto * math.sin(math.pi * vezes_ * t)))
    volta = lambda raio, de, ate_, cx=64, cy=64, achata=1.0: curva(
        lambda t: (cx + raio * math.cos(math.radians(de + (ate_ - de) * t)), cy + achata * raio * math.sin(math.radians(de + (ate_ - de) * t))))
    return {
        "T_Poder_Sopro": poder("Sopro", caminho(onda((10, 76), (118, 58), -20, 1.6), 15, 0.75, 60), caminho(onda((30, 60), (104, 24), 12, 1.3), 9, 0.85, 63),
                               caminho(onda((34, 90), (110, 98), 12, 1.4), 9, 0.85, 66)),
        "T_Poder_Garra": poder("Garra", *(caminho(curva(lambda t, d=d: (100 + d - 72 * t - 16 * math.sin(math.pi * t), 12 + 0.35 * abs(d) + 100 * t)), 9.5, 0.80, 70 + d)
                                          for d in (-26, 0, 26))),
        "T_Poder_Coluna": poder("Coluna", caminho(curva(lambda t: (64 + (46 - 32 * t) * math.cos(2 * math.pi * 2.5 * t), 112 - 98 * t + 7 * math.sin(2 * math.pi * 2.5 * t)), 60),
                                                  8, 0.45, 80)),
        "T_Poder_Tempestade": poder("Tempestade", caminho(volta(48, 150, 455), 9, 0.70, 90), caminho([(20, 108), (108, 20)], 6.5, 0.10, 93)),
        "T_Poder_Racha": poder("Racha", caminho([(8, 100), (48, 24), (64, 50), (78, 34), (120, 100)], 9, 0.35, 100),
                               caminho([(62, 62), (54, 78), (70, 90), (58, 104), (68, 122)], 6, 0.30, 103)),
        "T_Poder_Eco": poder("Eco", caminho([(30, 66), (112, 26)], 7, 0.10, 110), caminho(volta(46, 20, 172, 66, 62, 0.95), 8, 0.40, 113),
                             caminho([(6, 82), (20, 66), (40, 78)], 6.5, 0.15, 116))}


feitas = {"T_Pincelada": barra("T_Pincelada", 1024, 64, 11, 0.55), "T_PinceladaFina": barra("T_PinceladaFina", 768, 32, 21, 0.50),
          "T_Circulo": circulo(), "T_Conta": conta(), "T_Seta": seta(), "T_Mancha": mancha(), **poderes()}

if len(sys.argv) > 1:   # prova: como fica na tela, sobre um cinza de noite
    prova = Image.new("RGBA", (1100, 620), (38, 34, 44, 255))

    def por(nome, x, y, cor, corte=1.0, escala=1.0):
        im = feitas[nome]
        if escala != 1.0:
            im = im.resize((int(im.width * escala), int(im.height * escala)), Image.LANCZOS)
        im = im.crop((0, 0, int(im.width * corte), im.height))
        prova.paste(Image.new("RGBA", im.size, cor), (x, y), im.getchannel("A"))

    por("T_Pincelada", 30, 30, (10, 8, 10, 235))
    por("T_Pincelada", 30, 30, (216, 117, 26, 255), 0.72)
    por("T_Pincelada", 30, 30, (150, 18, 20, 255), 0.55)
    por("T_PinceladaFina", 30, 110, (10, 8, 10, 235))
    por("T_PinceladaFina", 30, 110, (226, 178, 74, 255), 0.6)
    por("T_Circulo", 30, 180, (226, 178, 74, 255))
    por("T_Seta", 320, 180, (224, 204, 163, 255))
    por("T_Mancha", 560, 200, (6, 5, 7, 255))
    for n, nome in enumerate(n for n in feitas if n.startswith("T_Poder_")):    # grandes e do tamanho em que aparecem
        por(nome, 30 + 170 * n, 440, (226, 178, 74, 255))
        por(nome, 90 + 170 * n, 580, (226, 178, 74, 255), 1.0, 0.27)
    prova.save(os.path.join(sys.argv[1], "pinceladas.png"))

# PUNHOS DE SHAOLIN — a conta das plantas em curva (Cisterna e Torre): o rumo e a altura de cada ponto do caminho, a partir de poucos pontos.
# Medidas da Unreal, em cm, por (eixo, lado): a câmera fica à direita e o cenário, à esquerda (lado negativo).
import bisect
import math

PASSO = 25


def _entre(pontos, x):
    k = max(1, min(len(pontos) - 1, bisect.bisect_right([p[0] for p in pontos], x)))
    (x0, v0), (x1, v1) = pontos[k - 1], pontos[k]
    return v0 + (v1 - v0) * max(0.0, min(1.0, (x - x0) / (x1 - x0)))


def macio(a, b, x):
    t = max(0.0, min(1.0, (x - a) / float(b - a)))
    return t * t * (3 - 2 * t)


def onda(a, b, n):
    """Um relevo suave e sem sorteio, de -1 a 1."""
    return (math.sin(a / 137.0 + n) * math.cos(b / 171.0 - 1.7 * n) + 0.5 * math.sin(a / 61.0 - b / 83.0 + 2.3 * n)) / 1.5


class Trilho:
    def __init__(self, antes, depois, rumos, alturas, janela_da_altura=350):
        self.antes, self.depois = antes, depois
        self.eixos = list(range(antes, depois + PASSO, PASSO))
        self._rumo = self.media(rumos, 250)
        self._alto = self.media(alturas, janela_da_altura)
        pontos = [(0.0, 0.0)]
        for a, b in zip(self._rumo, self._rumo[1:]):
            r = math.radians((a + b) / 2)
            pontos.append((pontos[-1][0] + PASSO * math.cos(r), pontos[-1][1] + PASSO * math.sin(r)))
        zero = pontos[self.eixos.index(0)]
        self._x, self._y = [x - zero[0] for x, _ in pontos], [y - zero[1] for _, y in pontos]

    def media(self, pontos, janela):
        """Os pontos ligados e amaciados, um valor por passo."""
        return [sum(_entre(pontos, x + janela * k / 8.0) for k in range(-8, 9)) / 17.0 for x in self.eixos]

    def em(self, lista, eixo):
        t = max(0.0, min(len(lista) - 1.001, (eixo - self.antes) / float(PASSO)))
        k = int(t)
        return lista[k] + (lista[k + 1] - lista[k]) * (t - k)

    def rumo(self, eixo):
        return self.em(self._rumo, eixo)

    def altura(self, eixo):
        return self.em(self._alto, eixo)

    def no_mapa(self, eixo, lado=0.0):
        r = math.radians(self.rumo(eixo))
        return self.em(self._x, eixo) - lado * math.sin(r), self.em(self._y, eixo) + lado * math.cos(r)

    def fora_do_que_pode(self, fim, arenas):
        """O que o docs/plantas-das-fases.md e o diretor não aceitam: ladeira, curva e arena torta."""
        erros = []
        for e in range(0, fim, 50):
            ladeira = abs(math.degrees(math.atan2(self.altura(e + 50) - self.altura(e), 50)))
            giro = abs(self.rumo(e + 50) - self.rumo(e))
            if ladeira > 35 or giro and 50 / math.radians(giro) < 600:
                erros.append((e, round(ladeira), round(giro, 1)))
        for centro in arenas:
            centro = min(max(centro, 1200), fim - 1200)         # o diretor não deixa a arena passar das pontas da fase
            giros = [self.rumo(centro + d) for d in range(-1200, 1201, 50)]
            ladeira = max(abs(math.degrees(math.atan2(self.altura(centro + d + 50) - self.altura(centro + d), 50))) for d in range(-1200, 1200, 50))
            if max(giros) - min(giros) > 30 or ladeira > 8:
                erros.append(("arena", centro, round(max(giros) - min(giros)), round(ladeira, 1)))
        return erros

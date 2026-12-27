# PUNHOS DE SHAOLIN — a planta da passagem do Pátio ao Bambuzal (PC-100): os três sinos, o portão e a escadaria em curva, sem carregamento.
# É a descida aprovada na prova do PC-99 (Tools/planta_do_caminho.py), sem o pátio e o bambuzal de mentira das pontas. Só dados.
# Medidas em cm, no eixo da prova; o caminho do diretor começa RECUO antes, dentro do Pátio, para ninguém ficar atrás do zero dele.
import random

import planta_do_caminho as prova
from planta_do_caminho import ARCO, BAIXO, BEIRA, INCLINACAO, LADO_DO_SINO, PORTAO, RETA, SINOS, no_mapa, rampa, rumo  # noqa: F401

RECUO = 1400
COMECA, ACABA = 1800, 6490            # antes, o chão é o terraço do Pátio; depois, os nove degraus que já são do Bambuzal
ONDE_NO_PATIO = (8430.0, 0.0, 120.0)  # o zero da prova, no mapa do Pátio: o terraço vai até 9830, e as lajes dele, até 10030
DEGRAUS_DO_BAMBUZAL, PE_DA_ESCADA = 9, 1370     # quantos, e a que distância atrás do zero do Bambuzal está o de cima
ZERO_DO_BAMBUZAL = ACABA + PE_DA_ESCADA         # no eixo da prova
CHEGADA = 60                          # o último do grupo a este tanto do zero do Bambuzal: a fase troca
FOLGA_DO_FIM = 200                    # a do núcleo (FolgaDoFim)
COMPRIMENTO = RECUO + ZERO_DO_BAMBUZAL + CHEGADA + FOLGA_DO_FIM
ALTURA_DO_BAMBUZAL = BAIXO - 15.0 * DEGRAUS_DO_BAMBUZAL
TRECHOS = [t for t in prova.TRECHOS if 1400 < t[0] < 6400]

LUGAR = prova.Lugar()


def _eixo(x, y):
    """O eixo da prova mais perto deste ponto do mapa."""
    return min(range(-1200, 10200, 20), key=lambda e: (no_mapa(e)[0] - x) ** 2 + (no_mapa(e)[1] - y) ** 2)


def _fica(x, y, de=COMECA):
    return de <= _eixo(x, y) <= ACABA - 40


for _de in (prova.PATIO, prova.BAMBUZAL):
    LUGAR.PECAS += [p for p in _de.PECAS if _fica(*p["onde"][:2], COMECA if p["nome"] == "SM_Lajes" else 1420)]
    LUGAR.BLOCOS += [b for b in _de.BLOCOS if _fica(*b["onde"][:2], 1420)]
    LUGAR.LUZES += [p for p in _de.LUZES if _fica(*p["onde"][:2], 1420)]
    LUGAR.FOGOS += [f for f in _de.FOGOS if _fica(*f[:2], 1420)]
    LUGAR.BEIRAS += [b for b in _de.BEIRAS if _fica(*b["onde"][:2], 1500)]
# O muro da esquerda, do fim da fachada do Pátio ao portão, e a terra debaixo.
_antes = prova.PATIO
prova.PATIO = LUGAR
prova.muro(1420, PORTAO, -640)
prova.bloco(1398, -745, 0, (44, 254, 310), "Reboco")                  # da quina da fachada ao muro
prova.bloco(2350, 500, -45, (1800, 4200, 32), "Terra")
# O patamar entre a escadaria e os degraus do Bambuzal, no resto da curva.
prova.BAMBUZAL, _depois = LUGAR, prova.BAMBUZAL
for _e in (6370, 6440):
    prova.bloco(_e, 0, -66, (260, 1160, 61), "Pedra", chao=BAIXO)
    for _lado in (-388, 0, 388):
        prova.peca("SM_Lajes", _e, _lado, -1.0 if _e == 6440 else 0.0, 0, 0.97, True, chao=BAIXO)
# A mata do lado de cá da descida: só a câmera do passeio a vê, e ela não passa de 9 m para este lado.
_sorte = random.Random(101)
for _k in range(110):
    _e, _l = 3500 + 2950 * (_k + _sorte.random()) / 110, 1080 + 640 * _sorte.random() ** 1.3
    prova.peca("SM_Bambu", _e, _l, -60, _sorte.uniform(0, 360), _sorte.uniform(1.0, 1.5))
for _k in range(9):
    prova.peca("SM_Rochedo", 3500 + 330 * _k, _sorte.uniform(960, 1100), -70, _sorte.uniform(0, 360), _sorte.uniform(0.8, 1.5))
prova.PATIO, prova.BAMBUZAL = _antes, _depois


def altura_do_caminho(eixo):
    """O chão do caminho do diretor, no mapa da passagem: o pátio de baixo, o terraço, a escadaria e os degraus do Bambuzal."""
    if eixo < 0:
        return -ONDE_NO_PATIO[2]
    if eixo <= ACABA:
        return rampa(eixo)
    return BAIXO - 15.0 * DEGRAUS_DO_BAMBUZAL * min(1.0, (eixo - ACABA) / 850.0)


_fim = COMPRIMENTO - RECUO + 900      # quem vai na frente anda além do ponto da troca
CAMINHO = [(*no_mapa(e_), altura_do_caminho(e_)) for e_ in [-RECUO + 150.0 * k for k in range(int((_fim + RECUO) / 150) + 1)] + [float(_fim)]]

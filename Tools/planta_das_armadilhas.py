# PUNHOS DE SHAOLIN — onde fica cada armadilha: na galeria (L_Armadilhas, para o teste e o vídeo) e na fase 1. Só dados, sem Unreal:
# o Tools/montar-pc16.py põe no mapa, e o Tools/testar-pc16-no-play.py e o Tools/gravar-pc16.py leem daqui os lugares.
# Em cm, como no planta_do_patio.py: a câmera fica em +Y olhando para -Y, e a luta vai de -460 a 460 em Y.
INICIO, LAJE = -4000, 400           # a galeria começa aqui e é feita de lajes de 4 x 4 m, em três filas (y -400, 0 e 400)
FIM = INICIO + 43 * LAJE
FILAS = (-400, 0, 400)
ALTO = 120                          # o alto da escadaria: oito degraus de 15

# A meia caixa de cada uma (x, y, z). O zero do ator é o meio da caixa; nas que ficam no chão, ele está à altura z dela.
CAIXA = {"braseiro": (85, 85, 110), "sino": (170, 70, 150), "estacas": (90, 115, 110), "raizes": (150, 150, 60), "abismo": (390, 390, 110),
         "espetos": (105, 105, 100), "beirada": (390, 190, 110), "raio": (130, 130, 110), "escadaria": (150, 600, 150), "troncos": (560, 330, 130),
         "correntes": (90, 90, 150), "vitral": (150, 60, 150), "ritual": (200, 200, 110)}
NO_VAO = -160                       # abismo e beirada: a caixa inteira abaixo da borda (de -50 a -270)
KILLZ = -900
RAIO_DO_RITUAL = 230

# Os vãos do piso: (x da primeira laje, quantas lajes, filas sem piso). Do lado da câmera sempre se passa.
VAO_DO_ABISMO, VAO_DA_BEIRADA = INICIO + 27 * LAJE, INICIO + 32 * LAJE
VAOS = ((VAO_DO_ABISMO, 2, (-400, 0)), (VAO_DA_BEIRADA, 2, (-400,)))
ESCADA = INICIO + 41 * LAJE         # o pé da escadaria, que desce para +X; o patamar fica atrás dela


def _no_chao(id_, x, y, giro=0):
    return id_, (x, y, CAIXA[id_][2]), giro


# (id, onde, giro)
GALERIA = [
    _no_chao("braseiro", INICIO + 1300, 0), _no_chao("sino", INICIO + 2300, -410), _no_chao("estacas", INICIO + 3400, 0, 180),
    _no_chao("espetos", INICIO + 4500, 0), _no_chao("correntes", INICIO + 5500, 0), _no_chao("vitral", INICIO + 6500, -420),
    _no_chao("raizes", INICIO + 7500, 0), _no_chao("raio", INICIO + 8500, 0), _no_chao("ritual", INICIO + 9600, 0),
    ("abismo", (VAO_DO_ABISMO + 400, -200, NO_VAO), 0), ("beirada", (VAO_DA_BEIRADA + 400, -400, NO_VAO), 0),
    _no_chao("troncos", INICIO + 14300, 0), _no_chao("escadaria", ESCADA - 143, 0)]
ONDE = {id_: lugar for id_, lugar, _ in GALERIA}
# Onde volta quem caiu no vão, a partir do meio da caixa: 1,3 m para dentro da borda, 1 m acima do piso.
VOLTA = {"abismo": (0, 330, -NO_VAO + 105), "beirada": (0, 330, -NO_VAO + 105)}
# A fase 1 já tem as peças (planta_do_patio.py), do lado de fora da beira da luta: aqui só entram as caixas, coladas nela.
FASE_1 = [("braseiro", (1580, -430, 110), 0), ("braseiro", (3860, -430, 110), 0), ("sino", (3260, -410, 150), 0),
          ("escadaria", (8150 + 143, 0, 150), 180),
          # As defesas que o clã fincou ao tomar o pátio: onde as ondas 3 e 4 trancam não havia nada para usar (PC-104).
          ("estacas", (4720, -395, 110), 90), ("estacas", (5950, -395, 110), 90)]

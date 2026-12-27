# PUNHOS DE SHAOLIN — o fundo pintado fechado em volta do lugar (PC-100). A câmera do passeio olha para a frente, e não só para o lado:
# cada camada do fundo é um quadrado de cartões que se emendam nos cantos. Só dados; usado pelas plantas das fases.
# Lados: 0, o de sempre (-Y); 1, a frente (+X); 2, atrás da câmera (+Y); 3, de onde se vem (-X).


def cercar(camadas, x, lados):
    """camadas: (nome, y do lado de sempre, topo, repete, vezes), da mais longe à mais perto. O lado mede um número inteiro de vezes a
    pintura (repete), para ela continuar no canto. A lua fica só no lado 0."""
    cartoes = []
    for nome, y, topo, repete, vezes in camadas:
        meio = repete * vezes / 2.0
        for lado in lados:
            cx, cy = ((x, y), (x + meio, y + meio), (x, y + 2 * meio), (x - meio, y + meio))[lado]
            cartoes.append(dict(nome=nome + ("SemLua" if lado and nome == "T_Noite" else ""), x=cx, y=cy, topo=topo, largura=2 * meio, repete=repete,
                                giro=(0, 90, 180, -90)[lado]))
    return cartoes

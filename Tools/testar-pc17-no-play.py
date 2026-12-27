# PUNHOS DE SHAOLIN — o santuário entre as fases jogado sozinho pelo teclado (PC-17, PC-50 e PC-96), com o veredito no log ([SOMBRA]).
# Usa os ajudantes do Tools/testar-pc10-no-play.py e roda igual a ele, com -ExecCmds="py Tools/testar-pc17-no-play.py".
# -cenas diz a parte: sozinho (a fase 1 vencida com o Long: escolher, comprar, seguir), dois (dois no mesmo teclado, cada um na sua
# coluna, e a próxima fase só quando os dois seguem) ou espera (ninguém aperta nada: aos 120 s, segue sozinho).
# A fase é vencida pela cena "ondas" do Tools/testar-pc08-no-play.py; os pontos são postos no fim, para haver o que gastar.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc10-no-play.py", encoding="utf-8").read())
CARTAO = "pc17"
CONTROLES.update(sozinho=0, dois=0, espera=1)     # sem controle, o teclado é dividido: setas e Z, WASD e J
CINTO = {"vida": "Corpo de Ferro", "chi": "Respiração do Dragão", "furia": "Fúria Longa", "forca": "Punho de Pedra"}


def altar():
    return tela(unreal.PDSTelaDoSantuario)


def coluna(n):
    return altar().get_editor_property("coluna%d" % (n + 1))


def linhas_da(n):
    return list(coluna(n).get_editor_property("linhas").get_all_children())


def visivel(peca):
    return peca.get_visibility() in (VISTO, unreal.SlateVisibility.VISIBLE, unreal.SlateVisibility.SELF_HIT_TEST_INVISIBLE)


def sob_o_cursor(n):
    """O nome do que está sob o cursor da coluna: tem de haver um só."""
    achados = []
    for l in linhas_da(n):
        pecas = (("traco1", "nome1"), ("traco2", "nome2")) if visivel(l.get_editor_property("par")) else (("traco", "nome"),)
        achados += [escrito_em(l, nome) for traco, nome in pecas if visivel(l.get_editor_property(traco))]
    return achados[0] if len(achados) == 1 else achados


def vencer(pontos, no_fim=lambda: ()):
    """A fase 1 até o santuário abrir, com estes pontos no bolso do jogador 1."""
    d = e["diretor"]
    yield from ondas()
    yield from no_fim()
    combate(e["long"]).carregar_estado(100.0, 0, pontos)
    yield from fim_da_fase()
    yield from ate(d.esta_no_santuario, 40.0)
    conferir("vencida a fase 1, o santuário abre", d.esta_no_santuario() and visivel(altar().get_editor_property("tudo")), d.esta_no_santuario())
    if not d.esta_no_santuario():
        raise RuntimeError("o santuário não abriu")
    e["ate"] = agora() + 300.0


def sozinho():
    yield from ate_a_luta("long")
    j, d = jogo(), e["diretor"]
    yield from vencer(9000)
    yield from quadros(0.3)
    foto("contando")
    yield from quadros(2.0)
    ganhou, tem = j.get_experiencia_da_ultima_fase(), j.get_experiencia()
    conferir("a experiência da fase (pontos ÷ 10) está no santuário", ganhou >= 900 and tem == ganhou, (ganhou, tem))
    mostra = "".join(c for c in escrito_em(altar(), "experiencia") if c.isdigit())
    conferir("e a contagem chega nela", mostra == str(tem), mostra)
    conferir("só há a coluna do jogador 1", [visivel(coluna(n)) for n in range(4)] == [True, False, False, False], [visivel(coluna(n)) for n in range(4)])
    conferir("uma linha de habilidades e as quatro melhorias", len(linhas_da(0)) == 5, len(linhas_da(0)))
    conferir("o cursor abre na primeira habilidade", sob_o_cursor(0) == "Rastro de Brasa", sob_o_cursor(0))
    foto("aberto")

    yield from tecla("V")
    conferir("seguir sem escolher avisa, e fica", d.esta_no_santuario() and "Falta escolher" in escrito_em(coluna(0), "descricao"), escrito_em(coluna(0), "descricao"))
    foto("aviso")
    yield from tecla("direita")
    conferir("a seta leva à outra habilidade", sob_o_cursor(0) == "Passo de Cinza", sob_o_cursor(0))
    conferir("e a descrição é a dela", "cinzas" in escrito_em(coluna(0), "descricao"), escrito_em(coluna(0), "descricao"))
    yield from tecla("Z")
    conferir("o soco escolhe", str(j.get_habilidade_escolhida(0, 1)).lower() == "passodecinza", j.get_habilidade_escolhida(0, 1))
    yield from tecla("esquerda")
    yield from tecla("Z")
    conferir("e dá para trocar", str(j.get_habilidade_escolhida(0, 1)).lower() == "rastrodebrasa", j.get_habilidade_escolhida(0, 1))
    foto("escolheu")

    yield from tecla("baixo")
    conferir("embaixo vem a primeira melhoria", sob_o_cursor(0) == CINTO["vida"], sob_o_cursor(0))
    conferir("a descrição diz quanto ela dá", escrito_em(coluna(0), "descricao") == "+15 de vida", escrito_em(coluna(0), "descricao"))
    preco = j.get_custo_da_melhoria("long", "vida")
    yield from tecla("Z")
    conferir("o soco compra para o Long, e o caixa desce", (j.get_nivel_da_melhoria("long", "vida"), j.get_experiencia()) == (1, tem - preco), (j.get_nivel_da_melhoria("long", "vida"), j.get_experiencia()))
    conferir("e não para o Shen", j.get_nivel_da_melhoria("shen", "vida") == 0, j.get_nivel_da_melhoria("shen", "vida"))
    yield from tecla("Z")       # o nível 2 custa o dobro
    sobra = tem - preco - (2 * preco if tem >= 3 * preco else 0)
    conferir("o que não cabe no caixa não é comprado", j.get_experiencia() == sobra and sobra >= 0, (j.get_experiencia(), sobra))
    yield from quadros(1.2)
    foto("comprou")

    yield from tecla("V")
    # Sozinho, seguir fecha na hora.
    yield from ate(lambda: not d.esta_no_santuario(), 1.0)
    conferir("com a habilidade escolhida, o agarrar segue", not d.esta_no_santuario(), d.esta_no_santuario())
    yield from ate(lambda: quem_dirige() != d, 15.0)
    conferir("do santuário, o jogo segue para a descida dos sinos, no mesmo mapa", quem_dirige() != d and mapa() == "L_Fase1_Patio", mapa())
    conferir("a compra e a escolha ficam guardadas", (j.get_nivel_da_melhoria("long", "vida") >= 1, str(j.get_habilidade_escolhida(0, 1)).lower()) == (True, "rastrodebrasa"),
             (j.get_nivel_da_melhoria("long", "vida"), j.get_habilidade_escolhida(0, 1)))


def dois():
    yield from ate_a_luta("long")
    j, d = jogo(), e["diretor"]

    def entra_o_segundo():      # depois das ondas: a tabela delas, que a cena confere, é a de um jogador
        yield from tecla("J")
        yield from quadros(0.5)
        conferir("o J põe o jogador 2 na luta", len(corpos()) == 2, len(corpos()))
    yield from vencer(20000, entra_o_segundo)
    yield from quadros(2.0)
    conferir("duas colunas", [visivel(coluna(n)) for n in range(4)] == [True, True, False, False], [visivel(coluna(n)) for n in range(4)])
    foto("duas_colunas")
    antes = sob_o_cursor(0)
    yield from tecla("D")
    conferir("o D anda só na coluna do jogador 2", sob_o_cursor(0) == antes and sob_o_cursor(1) != antes, (sob_o_cursor(0), sob_o_cursor(1)))
    yield from tecla("J")
    yield from tecla("Z")
    escolhas = [str(j.get_habilidade_escolhida(n, 1)).lower() for n in (0, 1)]
    conferir("cada um com a sua habilidade", "none" not in escolhas and escolhas[0] != escolhas[1], escolhas)
    for nome in ("S", "J"):
        yield from tecla(nome)
    conferir("o jogador 2 compra para o monge dele", j.get_nivel_da_melhoria(monge(1), "vida") == 1, (monge(1), j.get_nivel_da_melhoria(monge(1), "vida")))
    yield from tecla("V")
    yield from quadros(0.5)
    conferir("um seguiu: o santuário espera o outro", d.esta_no_santuario() and d.ja_seguiu_do_santuario(0) and "PRONTO" in escrito_em(coluna(0), "seguir"), escrito_em(coluna(0), "seguir"))
    foto("um_pronto")
    yield from tecla("V")
    conferir("e ele pode voltar atrás", d.esta_no_santuario() and not d.ja_seguiu_do_santuario(0), d.ja_seguiu_do_santuario(0))
    yield from tecla("U")
    yield from tecla("V")
    yield from ate(lambda: not d.esta_no_santuario(), 1.0)
    conferir("os dois seguiram: fecha", not d.esta_no_santuario(), d.esta_no_santuario())


def espera():
    yield from ate_a_luta("shen")
    d = e["diretor"]
    yield from vencer(0)
    comecou = agora()
    yield from quadros(95.0)
    conferir("aos 95 s ainda está aberto, e avisa quanto falta", d.esta_no_santuario() and "Seguindo em" in escrito_em(altar(), "tempo"), escrito_em(altar(), "tempo"))
    foto("quase")
    yield from ate(lambda: not d.esta_no_santuario(), 40.0)
    conferir("aos 120 s segue sozinho", abs(agora() - comecou - 120.0) < 3.0, round(agora() - comecou, 1))


PARTES = {"sozinho": (sozinho,), "dois": (dois,), "espera": (espera,)}

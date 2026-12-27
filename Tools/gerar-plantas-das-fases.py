#!/usr/bin/env python3
"""Gera docs/plantas-das-fases.md: a planta de cada fase, tirada das tabelas de Data/.

Para cada fase: o comprimento, onde cada onda tranca a arena e quem vem nela (com 1 e com 4 jogadores), as cenas,
as armadilhas, as relíquias e as armas. É o que o PC precisa para montar o mapa em blocos cinzas (etapa 3 do plano)
sem adivinhar. Confere também que nenhuma onda passa de 8 inimigos em tela com 4 jogadores (CLAUDE.md, regra 4).

Uso: python3 Tools/gerar-plantas-das-fases.py            (gera)
     python3 Tools/gerar-plantas-das-fases.py --conferir (falha se estiver fora de dia ou se uma onda passar de 8)
"""
import csv
import os
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SAIDA = os.path.join(RAIZ, "docs", "plantas-das-fases.md")

# Do núcleo (Nucleo/PDSFase.h): a arena trancada tem 24 m e fica centrada no grupo, sem passar das pontas; a fase
# conclui 2 m antes do fim; um inimigo a mais por jogador além do primeiro, até 4 jogadores.
LARGURA_DA_ARENA = 2400
FOLGA_DO_FIM = 200
MAXIMO_DE_JOGADORES = 4
MAXIMO_EM_TELA = 8

MOMENTOS = {
    "comeco": "no começo",
    "chefe": "na chegada do chefe",
    "transformacao": "na transformação do chefe",
    "fim": "no fim",
    "andando": "andando",
}
# O jeito de cada luta (docs/caminho-vivo.md); sem o tipo, o cerco de sempre.
JEITOS = {"": "cerco", "cerco": "cerco", "ocupados": "já estavam ali", "passagem": "passagem", "emboscada": "emboscada", "correndo": "correndo",
          "chefeMenor": "chefe menor", "fuga": "quem foge avisa"}


def ler(nome):
    with open(os.path.join(RAIZ, "Data", nome), encoding="utf-8") as f:
        return list(csv.DictReader(f))


def numero(x):
    texto = f"{float(x):.2f}".rstrip("0").rstrip(".")
    return texto.replace(".", ",")


def metros(cm):
    return numero(float(cm) / 100)


def efeito(a):
    """O que a armadilha faz, em poucas palavras, pelas colunas da tabela."""
    def n(coluna):
        return float(a[coluna] or 0)
    partes = []
    if a["MataNoVoo"] == "True":
        partes.append("mata o inimigo comum jogado nela (chefe e monge levam " + numero(n("DanoNoVoo")) + ")")
    elif n("DanoNoVoo") > 0:
        partes.append(f"{numero(n('DanoNoVoo'))} em quem é jogado nela")
    if n("Desce") > 0:
        partes.append("quem é jogado rola até o pé")
    if n("PrendeNoVoo") > 0:
        partes.append(f"prende quem é jogado por {numero(n('PrendeNoVoo'))} s")
    if n("RaioDoTonto") > 0:
        partes.append(f"ao ser batida, deixa tontos por {numero(n('TontoPor'))} s os inimigos a "
                      f"{metros(n('RaioDoTonto'))} m")
    if a["Quebra"] == "True":
        partes.append("quebra na primeira vez")
    if n("DanoAndando") > 0:
        partes.append(f"fere {numero(n('DanoAndando'))} quem anda nela")
    if n("PrendeAndando") > 0:
        partes.append(f"prende quem anda nela por {numero(n('PrendeAndando'))} s")
    if n("Ciclo") > 0:
        if n("Rola") > 0:
            partes.append(f"de {numero(n('Ciclo'))} em {numero(n('Ciclo'))} s a encosta ronca e, {numero(n('Aviso'))} s "
                          f"depois, rola de ponta a ponta e tira {numero(n('DanoDoRaio'))}")
        else:
            partes.append(f"de {numero(n('Ciclo'))} em {numero(n('Ciclo'))} s a marca acende e, {numero(n('Aviso'))} s "
                          f"depois, tira {numero(n('DanoDoRaio'))} de quem está nela")
    if a["AfetaMonges"] == "False":
        partes.append("não fere os monges")
    return "; ".join(partes) or "só enfeite"


def grupos(texto):
    lista = []
    for parte in texto.split():
        nome, _, n = parte.rpartition("x")
        lista.append((nome, int(n)))
    return lista


def quem_nasce(inimigos, jogadores, tipo=""):
    lista = [nome for nome, n in inimigos for _ in range(n)]
    for extra in range(min(jogadores, MAXIMO_DE_JOGADORES) - 1):
        outros = inimigos[1:] if tipo == "chefeMenor" and len(inimigos) > 1 else inimigos      # o chefe menor é um só
        lista.append(outros[extra % len(outros)][0] if outros else "sombra")
    return lista


def contar(lista, nomes):
    vistos = {}
    for x in lista:
        vistos[x] = vistos.get(x, 0) + 1
    return ", ".join(f"{n} {nomes.get(x, x)}" for x, n in vistos.items())


def main():
    conferir = "--conferir" in sys.argv
    fases = [f for f in ler("Fases.csv") if 1 <= int(f["Numero"]) <= 4]
    ondas = ler("Ondas.csv")
    nomes = {l["Name"]: l["Nome"] for l in ler("Lutadores.csv")}
    invoca = {l["Name"]: l["Invoca"] not in ("", "0", "False") for l in ler("Lutadores.csv")}
    armadilhas = ler("Armadilhas.csv")
    reliquias = ler("Reliquias.csv")
    armas = ler("Armas.csv")
    cenas = ler("Cenas.csv")
    erros = []

    linhas = [
        "# Plantas das fases (gerado)",
        "",
        "Gerado por `Tools/gerar-plantas-das-fases.py` a partir de `Data/` (fases, ondas, armadilhas, relíquias,",
        "armas e cenas). Não editar à mão: mude as tabelas e gere de novo (o CI confere que está em dia).",
        "",
        "Como ler: a fase é um caminho reto de comprimento fixo, medido a partir da entrada (o eixo do diretor da fase,",
        f"que aponta para o fim). Nas lutas em que a tabela diz a arena, ela tranca quando o monge mais adiantado passa a",
        f"distância; nas outras, a tela não tranca. A arena",
        f"tem {metros(LARGURA_DA_ARENA)} m e fica centrada no grupo, sem passar das pontas. Não há volume de gatilho no",
        f"mapa: basta o chão ir de 0 ao fim, com pelo menos 9 m de largura nas arenas e paredes dos lados (os inimigos",
        f"entram andando pelos dois lados). A fase conclui {metros(FOLGA_DO_FIM)} m antes do fim, depois da última onda.",
        "",
        f"Com mais jogadores vem um inimigo a mais por jogador além do primeiro. Nenhuma onda passa de {MAXIMO_EM_TELA}",
        "inimigos em tela com 4 jogadores (o gerador confere; chefe que invoca soma os invocados por cima).",
        "",
    ]
    for f in fases:
        numero = int(f["Numero"])
        comprimento = int(f["Comprimento"])
        linhas += [
            f"## Fase {numero}: {f['Nome']}",
            "",
            f"- Mapa `{f['Mapa']}`, cenário `{f['Cenario']}`, **{metros(comprimento)} m** de comprimento.",
        ]
        da_fase = [c for c in cenas if c["Fase"] == str(numero)]
        if da_fase:
            partes = []
            for c in da_fase:
                final = f" (final {c['Final']})" if c["Final"] else ""
                partes.append(f"{c['Id']} \"{c['Titulo']}\" {MOMENTOS.get(c['Momento'], c['Momento'])}{final}")
            linhas.append("- Cenas: " + "; ".join(partes) + ".")
        linhas += [
            "",
            "| Luta | Onde | Jeito | Arena (aprox.) | Com 1 jogador | Com 4 jogadores | Chefe |",
            "|---|---|---|---|---|---|---|",
        ]
        meia = LARGURA_DA_ARENA / 2
        for o in [o for o in ondas if o["Fase"] == str(numero)]:
            dist = int(o["Distancia"])
            centro = min(max(dist, meia), max(meia, comprimento - meia))
            inimigos = grupos(o["Inimigos"])
            com1 = quem_nasce(inimigos, 1)
            com4 = quem_nasce(inimigos, 4, o["Tipo"])
            chefe = o["Chefe"]
            total4 = len(com4) + (1 if chefe else 0)
            if total4 > MAXIMO_EM_TELA:
                erros.append(f"{o['Name']}: {total4} inimigos em tela com 4 jogadores (máximo {MAXIMO_EM_TELA})")
            nota_chefe = nomes.get(chefe, chefe) if chefe else o["NomeDoChefe"] or "—"
            jeito = "chefe" if chefe else JEITOS[o["Tipo"]]
            arena = f"{metros(centro - meia)} a {metros(centro + meia)} m" if jeito in ("cerco", "chefe menor", "chefe") else "não tranca"
            if chefe and invoca.get(chefe):
                nota_chefe += " (invoca)"
            linhas.append(
                f"| {o['Ordem']} | {metros(dist)} m | {jeito} | {arena} "
                f"| {contar(com1, nomes) or '—'} | {contar(com4, nomes)} ({total4} em tela) | {nota_chefe} |")
        if comprimento - FOLGA_DO_FIM <= max(int(o["Distancia"]) for o in ondas if o["Fase"] == str(numero)):
            erros.append(f"fase {numero}: a última onda está depois do ponto de conclusão")
        linhas.append(f"| fim | {metros(comprimento - FOLGA_DO_FIM)} m | — | — | fase concluída | | |")
        linhas.append("")
        das_armadilhas = [a for a in armadilhas if str(numero) in a.get("Fases", "").split()]
        if not das_armadilhas:
            erros.append(f"fase {numero}: nenhuma armadilha")
        linhas.append("**Armadilhas** (dentro das arenas, à beira do caminho, para dar onde jogar o inimigo; sem tapar a "
                      "entrada das ondas):")
        for a in das_armadilhas:
            linhas.append(f"- {a['Nome']} (`BP_Armadilha_{a['Name']}`): {efeito(a)}.")
        linhas.append("")
        das_reliquias = [r for r in reliquias if r["Fase"] == str(numero)]
        if das_reliquias:
            linhas.append("**Relíquias** (fora do caminho, num canto que pede um desvio):  ")
            linhas.append(", ".join(r["Nome"] for r in das_reliquias) + ".")
            linhas.append("")
        das_armas = [a for a in armas if str(numero) in a["Fases"].split()]
        if das_armas:
            linhas.append("**Armas no chão:** " + ", ".join(a["Nome"] for a in das_armas) + ".")
            linhas.append("")
    texto = "\n".join(linhas).rstrip("\n") + "\n"

    if erros:
        print("\n".join("ERRO: " + e for e in erros))
        sys.exit(1)
    if conferir:
        atual = open(SAIDA, encoding="utf-8").read() if os.path.exists(SAIDA) else ""
        if atual != texto:
            print("docs/plantas-das-fases.md fora de dia: rode python3 Tools/gerar-plantas-das-fases.py")
            sys.exit(1)
        print("docs/plantas-das-fases.md em dia.")
        return
    open(SAIDA, "w", encoding="utf-8").write(texto)
    print("Gerado docs/plantas-das-fases.md.")


if __name__ == "__main__":
    main()

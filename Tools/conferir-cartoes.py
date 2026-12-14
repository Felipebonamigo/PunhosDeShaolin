#!/usr/bin/env python3
"""Confere os cartões do PC e gera docs/cartoes/CAMINHO.md.

Confere:
- cada cartão tem teto de tempo e a linha "Depende de";
- toda dependência aponta para um cartão que existe, sem ciclo, e com número (nada de "o PC do sangue");
- todo inimigo de Data/Lutadores.csv tem o seu BP_ montado em algum cartão (não basta citar);
- todo projétil das tabelas de golpes tem o seu Blueprint ligado em algum cartão (Projeteis["x"] ou `x` → BP_);
- todo mapa de Data/Fases.csv é montado em algum cartão ("Mapa `L_X`").

Gera a ordem para o PC (cada cartão depois das suas dependências, pelo número quando dá), com o teto de tempo e o
acumulado, e quanto custa chegar à fatia vertical (etapa 1 do plano).

Uso: python3 Tools/conferir-cartoes.py            (gera)
     python3 Tools/conferir-cartoes.py --conferir (só confere; falha se algo estiver errado ou fora de dia)
"""
import csv
import glob
import os
import re
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CARTOES = os.path.join(RAIZ, "docs", "cartoes")
SAIDA = os.path.join(CARTOES, "CAMINHO.md")

# Etapa 1 do plano de produção (docs/plano-de-producao.md, seção 6): o canto bonito, 10 m do Pátio na qualidade
# final (PC-86), com as fontes de animação lado a lado (PC-22).
CANTO_BONITO = ["PC-86", "PC-22"]

# Etapa 2: a fatia vertical, o Long no Pátio com 3 tipos de inimigo, combate completo, 1 poder, 1 finalização e o
# Mestre Sombra, com sangue e som. PC-04 é o poder, PC-06 a finalização, PC-08 a fase com o Mestre Sombra, PC-82 o
# Bruto (o terceiro tipo de inimigo do Pátio), PC-11 o sangue e PC-19 o som.
FATIA_VERTICAL = ["PC-04", "PC-06", "PC-08", "PC-82", "PC-11", "PC-19"]

# Palavras que fazem de uma frase da "Depende de" uma ajuda, não uma obrigação.
AJUDA = re.compile(r"ajuda|não é obrigatório|não precisa", re.IGNORECASE)
VAGA = re.compile(r"\bPC d[aoe]s?\b")


def ler_cartoes():
    cartoes = {}
    for caminho in sorted(glob.glob(os.path.join(CARTOES, "PC-*.md"))):
        texto = open(caminho, encoding="utf-8").read()
        nome = os.path.basename(caminho)
        ident = re.match(r"(PC-\d+)", nome).group(1)
        titulo = texto.splitlines()[0].split(":", 1)[-1].strip()
        teto = re.search(r"\*\*Teto de tempo:\*\*\s*([^.(\n]*)", texto)
        dep = re.search(r"\*\*Depende de:\*\*(.*?)(?:\n\n|\n## |\n\*\*)", texto, re.S)
        cartoes[ident] = {
            "arquivo": nome,
            "titulo": titulo,
            "texto": texto,
            "teto_texto": teto.group(1).strip() if teto else None,
            "dep_texto": " ".join(dep.group(1).split()) if dep else None,
        }
    return cartoes


def minutos(teto):
    m = re.match(r"(\d+)\s*h(?:\s*(\d+))?", teto)
    if m:
        return int(m.group(1)) * 60 + int(m.group(2) or 0)
    m = re.match(r"(\d+)\s*min", teto)
    if m:
        return int(m.group(1))
    return None


def ids_da_frase(frase):
    ids = []
    for a, b in re.findall(r"PC-(\d+)\s+a\s+PC-(\d+)", frase):
        ids += [f"PC-{n:02d}" for n in range(int(a), int(b) + 1)]
    frase = re.sub(r"PC-\d+\s+a\s+PC-\d+", "", frase)
    ids += re.findall(r"PC-\d+", frase)
    return ids


def dependencias(texto):
    """Devolve (obrigatórias, ajudas, problemas)."""
    obrig, ajudas, problemas = [], [], []
    for frase in re.split(r"(?<=[.;])\s+", texto):
        ids = ids_da_frase(frase)
        if AJUDA.search(frase):
            ajudas += ids
            continue
        if VAGA.search(frase):
            problemas.append(f"dependência sem número: \"{frase.strip()}\"")
        obrig += ids
    return list(dict.fromkeys(obrig)), list(dict.fromkeys(ajudas)), problemas


def ler_estados():
    estados = {}
    fila = os.path.join(CARTOES, "FILA.md")
    for linha in open(fila, encoding="utf-8"):
        m = re.match(r"\| \[(PC-\d+)\]\([^)]*\) \|.*\| ([^|]+) \|\s*$", linha)
        if m:
            estados[m.group(1)] = m.group(2).strip()
    return estados


def ler_csv(nome):
    with open(os.path.join(RAIZ, "Data", nome), encoding="utf-8") as f:
        return list(csv.DictReader(f))


def conferir_cobertura(cartoes):
    erros = []
    todos = "\n".join(c["texto"] for c in cartoes.values())
    for l in ler_csv("Lutadores.csv"):
        if l["Lado"] != "inimigo":
            continue
        nome = re.escape(l["Name"])
        bp = "BP_" + l["Name"][0].upper() + l["Name"][1:]
        # Montado: "`BP_X` (filho de ...", "`BP_X` (`x`)" ou "x → BP_X" (o mapa Inimigos do diretor).
        montado = re.search(r"`" + bp + r"`\s+\((filho de|`" + nome + r"`)|`?\b" + nome + r"\b`?\s*→\s*`?" + bp + r"\b", todos)
        if not montado:
            erros.append(f"o inimigo '{l['Name']}' não tem `{bp}` montado em nenhum cartão")
    projeteis = set()
    for nome in ("Golpes.csv", "GolpesDosChefes.csv", "GolpesDosPoderes.csv"):
        for g in ler_csv(nome):
            if g["Tipo"] == "projetil" and g["Projetil"]:
                projeteis.add(g["Projetil"])
    for p in sorted(projeteis):
        ligado = re.search(r'Projeteis\["' + re.escape(p) + r'"\]|`' + re.escape(p) + r'`\s*→', todos)
        if not ligado:
            erros.append(f"o projétil '{p}' não tem Blueprint ligado em nenhum cartão")
    for f in ler_csv("Fases.csv"):
        if not re.search(r"[Mm]apa `" + re.escape(f["Mapa"]) + "`", todos):
            erros.append(f"o mapa `{f['Mapa']}` ({f['Nome']}) não é montado em nenhum cartão (\"Mapa `{f['Mapa']}`\")")
    return erros


def ordenar(cartoes, etapas=()):
    """Ordem topológica; entre os prontos, os da primeira etapa (o canto bonito), os da segunda (a fatia vertical)
    e depois o de menor número."""
    feitos, ordem = set(), []

    def etapa(i):
        return next((n for n, cartoes_da_etapa in enumerate(etapas) if i in cartoes_da_etapa), len(etapas))

    restantes = sorted(cartoes, key=lambda i: (etapa(i), int(i[3:])))
    while restantes:
        for ident in restantes:
            if all(d in feitos for d in cartoes[ident]["deps"]):
                break
        else:
            return None, restantes
        restantes.remove(ident)
        feitos.add(ident)
        ordem.append(ident)
    return ordem, []


def fecho(cartoes, alvos):
    vistos, pilha = set(), list(alvos)
    while pilha:
        i = pilha.pop()
        if i in vistos:
            continue
        vistos.add(i)
        pilha += cartoes[i]["deps"]
    return vistos


def horas(m):
    h, mi = divmod(m, 60)
    if h == 0:
        return f"{mi} min"
    return f"{h} h {mi:02d}" if mi else f"{h} h"


def gerar(cartoes, ordem, estados):
    total = sum(c["min"] for c in cartoes.values())
    canto = fecho(cartoes, CANTO_BONITO)
    fatia = fecho(cartoes, FATIA_VERTICAL) - canto
    min_canto = sum(cartoes[i]["min"] for i in canto)
    min_fatia = sum(cartoes[i]["min"] for i in fatia)
    linhas = [
        "# Caminho do PC (gerado)",
        "",
        "Gerado por `Tools/conferir-cartoes.py` a partir da linha \"Depende de\" e do teto de tempo de cada cartão.",
        "Não editar à mão: mude os cartões e gere de novo (o CI confere que está em dia).",
        "",
        f"- {len(cartoes)} cartões; somando os tetos, **{horas(total)}** de PC. O teto é o máximo, não a previsão.",
        "- Todo cartão depende do PC-01 (o projeto abrindo e compilando), mesmo quando não diz.",
        "",
        "## Até o canto bonito (etapa 1 do plano de produção)",
        "",
        "10 m do Pátio na qualidade final: o Long contra os Sombras, a sequência de socos e a finalização, com a",
        "camada do corpo, luz e som finais, e as fontes de animação lado a lado. Decide: é este o visual? Qual fonte",
        "de animação? Há orçamento? Alvos: " + ", ".join(CANTO_BONITO) + ".",
        f"São {len(canto)} cartões e até **{horas(min_canto)}** de PC, nesta ordem:",
        "",
        "| Cartão | O que é | Teto | Acumulado |",
        "|---|---|---|---|",
    ]
    acum = 0
    for i in ordem:
        if i in canto:
            acum += cartoes[i]["min"]
            c = cartoes[i]
            linhas.append(f"| [{i}]({c['arquivo']}) | {c['titulo']} | {horas(c['min'])} | {horas(acum)} |")
    linhas += [
        "",
        "## Depois, até a fatia vertical (etapa 2)",
        "",
        "O Long no Pátio com 3 tipos de inimigo, combate completo, 1 poder, 1 finalização, sangue, som e o Mestre",
        "Sombra, tudo na qualidade do canto bonito; é o ponto de decisão do plano (seguir, ajustar ou mudar o rumo).",
        "Alvos: " + ", ".join(FATIA_VERTICAL) + ".",
        f"Mais {len(fatia)} cartões e até **{horas(min_fatia)}** de PC (desde o começo, até "
        f"**{horas(min_canto + min_fatia)}**), nesta ordem:",
        "",
        "| Cartão | O que é | Teto | Acumulado |",
        "|---|---|---|---|",
    ]
    for i in ordem:
        if i in fatia:
            acum += cartoes[i]["min"]
            c = cartoes[i]
            linhas.append(f"| [{i}]({c['arquivo']}) | {c['titulo']} | {horas(c['min'])} | {horas(acum)} |")
    linhas += [
        "",
        "## Todos, na ordem",
        "",
        "Cada cartão vem depois das suas dependências; entre os que já podem, primeiro os do canto bonito, depois os",
        "da fatia vertical, depois o de menor número. \"Externa\" é o que não é cartão (as fases com arte, etapa 4 do plano).",
        "",
        "| # | Cartão | O que é | Depende de | Teto | Acumulado | Estado |",
        "|---|---|---|---|---|---|---|",
    ]
    acum = 0
    for n, i in enumerate(ordem, 1):
        c = cartoes[i]
        acum += c["min"]
        deps = ", ".join(c["deps"]) or "—"
        if c["externa"]:
            deps += " + externa"
        linhas.append(f"| {n} | [{i}]({c['arquivo']}) | {c['titulo']} | {deps} | {horas(c['min'])} | {horas(acum)} "
                      f"| {estados.get(i, '?')} |")
    return "\n".join(linhas) + "\n"


def main():
    conferir = "--conferir" in sys.argv
    cartoes = ler_cartoes()
    estados = ler_estados()
    erros = []
    for i, c in cartoes.items():
        if c["teto_texto"] is None or minutos(c["teto_texto"]) is None:
            erros.append(f"{i}: sem teto de tempo legível")
            c["min"] = 0
        else:
            c["min"] = minutos(c["teto_texto"])
        if c["dep_texto"] is None:
            if i != "PC-01":
                erros.append(f"{i}: sem a linha \"Depende de\"")
            c["deps"], c["externa"] = [], False
            continue
        obrig, _, problemas = dependencias(c["dep_texto"])
        erros += [f"{i}: {p}" for p in problemas]
        for d in obrig:
            if d == i:
                erros.append(f"{i}: depende de si mesmo")
            elif d not in cartoes:
                erros.append(f"{i}: depende de {d}, que não existe")
        c["deps"] = [d for d in obrig if d in cartoes and d != i]
        if i != "PC-01" and "PC-01" not in c["deps"] and not c["deps"]:
            c["deps"] = ["PC-01"]
        c["externa"] = bool(re.search(r"fases com arte", c["dep_texto"]))
        if i not in estados:
            erros.append(f"{i}: não está na FILA.md")
    for i in estados:
        if i not in cartoes:
            erros.append(f"FILA.md cita {i}, que não tem cartão")
    for nome, alvos in (("o canto bonito", CANTO_BONITO), ("a fatia vertical", FATIA_VERTICAL)):
        for alvo in alvos:
            if alvo not in cartoes:
                erros.append(f"{nome} cita {alvo}, que não existe")
    erros += conferir_cobertura(cartoes)
    etapas = () if erros else [fecho(cartoes, a) for a in (CANTO_BONITO, FATIA_VERTICAL)]
    ordem, presos = ordenar(cartoes, etapas)
    if ordem is None:
        erros.append("ciclo nas dependências entre: " + ", ".join(presos))
    if erros:
        print("\n".join("ERRO: " + e for e in erros))
        sys.exit(1)
    texto = gerar(cartoes, ordem, estados)
    if conferir:
        atual = open(SAIDA, encoding="utf-8").read() if os.path.exists(SAIDA) else ""
        if atual != texto:
            print("docs/cartoes/CAMINHO.md fora de dia: rode python3 Tools/conferir-cartoes.py")
            sys.exit(1)
        print(f"{len(cartoes)} cartões conferidos; docs/cartoes/CAMINHO.md em dia.")
        return
    open(SAIDA, "w", encoding="utf-8").write(texto)
    print(f"{len(cartoes)} cartões conferidos; gerado docs/cartoes/CAMINHO.md.")


if __name__ == "__main__":
    main()

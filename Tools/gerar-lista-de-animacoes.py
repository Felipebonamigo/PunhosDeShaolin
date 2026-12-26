#!/usr/bin/env python3
# PUNHOS DE SHAOLIN — gera docs/animacoes-do-jogo.md a partir das tabelas de Data/.
#
# A lista de montagens que o jogo inteiro pede, com os tempos que cada uma tem que respeitar (a tabela manda no
# tempo; a animação se ajusta a ela, ver docs/animacoes.md, "Regras técnicas"). Rodar de novo sempre que as tabelas
# de golpes, finalizações ou cenas finais mudarem. Com --conferir, só confere se o arquivo está em dia (o CI roda
# assim) e sai com erro se não estiver.
import csv
import os
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DADOS = os.path.join(RAIZ, "Data")
SAIDA = os.path.join(RAIZ, "docs", "animacoes-do-jogo.md")


def ler(nome):
    with open(os.path.join(DADOS, nome), newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def maiuscula(texto):
    return texto[:1].upper() + texto[1:]


def numero(texto):
    try:
        return float(texto)
    except (TypeError, ValueError):
        return 0.0


def seg(valor):
    return f"{valor:.2f}".replace(".", ",")


# O que cada esqueleto toca além dos golpes (as montagens fixas do UPDSComponenteCombate).
FIXAS_DOS_MONGES = [
    ("MontagemAtingido", "Atingido", "reação ao apanhar (frente e costas)"),
    ("MontagemBloqueio", "Bloqueio", "o tranco na guarda"),
    ("MontagemAgarrar", "Agarrar", "agarra e segura"),
    ("MontagemArremessar", "Arremessar", "arremesso para a frente e para trás"),
    ("MontagemAgarrado", "Agarrado", "preso pelo outro (par do Agarrar)"),
    ("MontagemArremessado", "Arremessado", "voa do arremesso (par do Arremessar)"),
    ("MontagemDaProvocacao", "Provocacao", "chamar para a luta: um gesto de 1,2 s, sem sair do lugar"),
    ("MontagemFinalizar", "Finalizar", "finalização genérica, quando a da tabela não tem montagem"),
]
FIXAS_DOS_INIMIGOS = [
    ("MontagemAtingido", "Atingido", "reação ao apanhar"),
    ("MontagemBloqueio", "Bloqueio", "só quem defende (Sombra, Guarda da Torre, chefes)"),
    ("MontagemAgarrado", "Agarrado", "preso pelo monge"),
    ("MontagemArremessado", "Arremessado", "voa do arremesso"),
    ("MontagemFinalizado", "Finalizado", "finalização genérica sofrida"),
]


def gerar():
    lutadores = ler("Lutadores.csv")
    golpes = ler("Golpes.csv") + ler("GolpesDosPoderes.csv") + ler("GolpesDosChefes.csv")
    finalizacoes = [f for f in ler("Finalizacoes.csv") if not f["Lugar"]]     # as do cenário usam as do agarrão e do arremesso
    finais = ler("GolpesFinais.csv")

    linhas = [
        "# Animações do jogo inteiro (gerado)",
        "",
        "Gerado por `Tools/gerar-lista-de-animacoes.py` a partir de `Data/`: não editar à mão, rodar o script de novo.",
        "A lista fina da fatia vertical e as regras técnicas estão em `docs/animacoes.md`; o inventário e as escolhas",
        "de fonte, em `docs/inventario-de-producao.md`.",
        "",
        "Cada golpe é uma montagem (`AM_`) posta no mapa `Montagens` do componente de combate pela coluna Golpe. Os",
        "tempos são da tabela, em segundos desde o começo da montagem: **acerto** é quando o golpe passa a pegar,",
        "**fim do acerto** é quando para de pegar, e **total** é quando o lutador fica livre. Num projétil, o acerto é",
        "a hora em que ele sai da mão. A animação se ajusta a esses tempos (notificadores nessas marcas); se um tempo",
        "não fica bonito, a tabela muda e isso se anota.",
        "",
    ]

    total_de_montagens = 0
    for lutador in lutadores:
        lid = lutador["Name"]
        dele = [g for g in golpes if g["Lutador"] == lid]
        jogador = lutador["Lado"] == "jogador"
        chefe = lutador["Chefe"] == "True"
        papel = "monge" if jogador else ("chefe" if chefe else "inimigo")
        linhas.append(f"## {lutador['Nome']} ({papel})")
        linhas.append("")
        linhas.append("| Montagem | Golpe | Acerto | Fim do acerto | Total | Observação |")
        linhas.append("|---|---|---|---|---|---|")
        for g in dele:
            inicio, ativo, total = numero(g["Inicio"]), numero(g["Ativo"]), numero(g["Total"])
            obs = []
            if g.get("Projetil"):
                obs.append(f"solta {g['Projetil']}")
            if g.get("Tipo") and g["Tipo"] not in ("normal", "projetil"):
                obs.append(g["Tipo"])
            if g.get("Derruba") == "True" or g.get("DerrubaNoFim") == "True":
                obs.append("derruba")
            if g.get("DosDoisLados") == "True":
                obs.append("pega dos dois lados")
            if g.get("Proximo"):
                obs.append(f"emenda em {g['Proximo'].split('.')[-1]}")
            if g.get("Texto"):
                obs.append(f"\"{g['Texto']}\"")
            nome = f"AM_{maiuscula(lid)}_{maiuscula(g['Golpe'])}"
            fim = seg(inicio + ativo) if ativo > 0 else "—"
            linhas.append(f"| `{nome}` | {g['Golpe']} | {seg(inicio)} | {fim} | {seg(total)} | {'; '.join(obs)} |")
            total_de_montagens += 1
        fixas = FIXAS_DOS_MONGES if jogador else FIXAS_DOS_INIMIGOS
        for campo, sufixo, uso in fixas:
            linhas.append(f"| `AM_{maiuscula(lid)}_{sufixo}` | ({campo}) | — | — | — | {uso} |")
            total_de_montagens += 1
        linhas.append("")

    linhas.append("## Finalizações (em par: quem finaliza e quem é finalizado)")
    linhas.append("")
    linhas.append("A montagem de quem finaliza vai em `MontagensDasFinalizacoes` pela coluna Id; a de quem é finalizado, em")
    linhas.append("`MontagensAoSerFinalizado` de cada esqueleto de inimigo, pela Chave. As duas têm a mesma duração. Os")
    linhas.append("cortes são os instantes em que a parte sai do corpo (a animação mostra o golpe que corta naquela hora).")
    linhas.append("")
    linhas.append("| Monge | Finalização | Comando | Duração | Morte em | Cortes | Montagens |")
    linhas.append("|---|---|---|---|---|---|---|")
    for f in finalizacoes:
        cortes = ", ".join(
            f"{seg(numero(c.split(':')[0]))} {c.split(':')[1]}" for c in f["Cortes"].split() if ":" in c)
        par = f"`AM_{maiuscula(f['Lutador'])}_{maiuscula(f['Id'])}` + `AM_<Inimigo>_Finalizado_{maiuscula(f['Id'])}`"
        linhas.append(f"| {maiuscula(f['Lutador'])} | {f['Nome']} | {f['Comando']} | {seg(numero(f['Duracao']))} | "
                      f"{seg(numero(f['Morte']))} | {cortes} | {par} |")
        total_de_montagens += 2
    linhas.append("")

    linhas.append("## Cenas finais dos chefes")
    linhas.append("")
    linhas.append("Cinemáticas com os monges apertando os botões na hora: cada passo é o instante e o botão.")
    linhas.append("")
    linhas.append("| Chefe | Cena | Duração | Passos |")
    linhas.append("|---|---|---|---|")
    nomes = {l["Name"]: l["Nome"] for l in lutadores}
    for f in finais:
        passos = ", ".join(f"{seg(numero(p.split(':')[0]))} {p.split(':')[1]}" for p in f["Passos"].split() if ":" in p)
        linhas.append(f"| {nomes.get(f['Chefe'], f['Chefe'])} | {f['Nome']} | {seg(numero(f['Duracao']))} | {passos} |")
    linhas.append("")
    linhas.append(f"Montagens listadas: {total_de_montagens}, fora locomoção (Game Animation Sample), as reações de")
    linhas.append("queda, chão, levantar, tonto e morte de cada esqueleto, e as cenas da história (`Data/Cenas.csv`).")
    linhas.append("")
    return "\n".join(linhas)


def main():
    texto = gerar()
    if "--conferir" in sys.argv:
        atual = open(SAIDA, encoding="utf-8").read() if os.path.exists(SAIDA) else ""
        if atual != texto:
            print("docs/animacoes-do-jogo.md está atrasado: rode Tools/gerar-lista-de-animacoes.py")
            return 1
        print("docs/animacoes-do-jogo.md em dia.")
        return 0
    with open(SAIDA, "w", encoding="utf-8", newline="\n") as f:
        f.write(texto)
    print(f"Gerado {os.path.relpath(SAIDA, RAIZ)}.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
# PUNHOS DE SHAOLIN — gera Data/CreditosDeTerceiros.csv a partir de docs/licencas.csv.
#
# Cada asset com a coluna "credito" preenchida vira uma linha da seção "Recursos de terceiros" dos créditos (é a
# atribuição que as licenças CC BY pedem). Rodar de novo sempre que docs/licencas.csv mudar; o teste do núcleo
# confere que o arquivo gerado está em dia.
import csv
import os
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ENTRADA = os.path.join(RAIZ, "docs", "licencas.csv")
SAIDA = os.path.join(RAIZ, "Data", "CreditosDeTerceiros.csv")
SECAO = "Recursos de terceiros"


def linhas_dos_creditos(sem_credito):
    with open(ENTRADA, newline="", encoding="utf-8") as f:
        for linha in csv.DictReader(f):
            credito = (linha.get("credito") or "").strip()
            asset = (linha.get("asset") or "").strip()
            licenca = (linha.get("licenca") or "").strip()
            if not credito:
                # A CC BY pede a atribuição: sem o crédito, o asset não pode entrar no jogo.
                if licenca.upper().startswith("CC BY"):
                    sem_credito.append(asset)
                continue
            papel = f"{asset} ({licenca})" if licenca else asset
            yield [SECAO, credito, papel]


def main():
    sem_credito = []
    linhas = list(linhas_dos_creditos(sem_credito))
    if sem_credito:
        for asset in sem_credito:
            print(f"erro: {asset} é CC BY e está sem a coluna credito em docs/licencas.csv", file=sys.stderr)
        return 1
    with open(SAIDA, "w", newline="", encoding="utf-8") as f:
        escritor = csv.writer(f, lineterminator="\n")
        escritor.writerow(["Secao", "Nome", "Papel"])
        escritor.writerows(linhas)
    print(f"escrevi {os.path.relpath(SAIDA, RAIZ)} ({len(linhas)} crédito(s) de terceiros)")
    return 0


if __name__ == "__main__":
    sys.exit(main())

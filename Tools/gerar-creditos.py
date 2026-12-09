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


def linhas_dos_creditos():
    with open(ENTRADA, newline="", encoding="utf-8") as f:
        for linha in csv.DictReader(f):
            credito = (linha.get("credito") or "").strip()
            if not credito:
                continue
            asset = (linha.get("asset") or "").strip()
            licenca = (linha.get("licenca") or "").strip()
            papel = f"{asset} ({licenca})" if licenca else asset
            yield [SECAO, credito, papel]


def main():
    linhas = list(linhas_dos_creditos())
    with open(SAIDA, "w", newline="", encoding="utf-8") as f:
        escritor = csv.writer(f, lineterminator="\n")
        escritor.writerow(["Secao", "Nome", "Papel"])
        escritor.writerows(linhas)
    print(f"escrevi {os.path.relpath(SAIDA, RAIZ)} ({len(linhas)} crédito(s) de terceiros)")
    return 0


if __name__ == "__main__":
    sys.exit(main())

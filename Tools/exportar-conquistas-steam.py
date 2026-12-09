#!/usr/bin/env python3
"""Gera docs/steam/conquistas.md e docs/steam/conquistas.csv a partir de Data/Conquistas.csv: o que se cadastra no
Steamworks (nome de API, nome, descrição, oculta). A Steam guarda só nome e descrição; o jogo destrava pelo nome de
API, que é o Id em maiúsculas com sublinhado (primeiroPasso -> PRIMEIRO_PASSO). Rodar depois de mudar as conquistas.
Uso: python3 Tools/exportar-conquistas-steam.py"""
import csv
import os
import re
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def nome_de_api(ident):
    return re.sub(r'(?<!^)(?=[A-Z])', '_', ident).upper()


def main():
    with open(os.path.join(RAIZ, 'Data', 'Conquistas.csv'), encoding='utf-8') as arquivo:
        linhas = list(csv.DictReader(arquivo))
    problemas = []
    vistos = set()
    for linha in linhas:
        api = nome_de_api(linha['Id'])
        if api in vistos:
            problemas.append(f'nome de API repetido: {api}')
        vistos.add(api)
        # Limites do Steamworks para o nome e a descrição mostrados.
        if len(linha['Nome']) > 64:
            problemas.append(f'{linha["Id"]}: nome com mais de 64 caracteres')
        if len(linha['Descricao']) > 255:
            problemas.append(f'{linha["Id"]}: descrição com mais de 255 caracteres')
    if problemas:
        print('\n'.join(problemas), file=sys.stderr)
        return 1
    pasta = os.path.join(RAIZ, 'docs', 'steam')
    os.makedirs(pasta, exist_ok=True)
    with open(os.path.join(pasta, 'conquistas.csv'), 'w', encoding='utf-8', newline='') as saida:
        escritor = csv.writer(saida, lineterminator='\n')
        escritor.writerow(['NomeDeApi', 'Nome', 'Descricao', 'Oculta', 'Id'])
        for linha in linhas:
            escritor.writerow([nome_de_api(linha['Id']), linha['Nome'], linha['Descricao'], linha['Oculta'], linha['Id']])
    texto = ['# Conquistas para o Steamworks (gerado)', '',
             'Gerado por `Tools/exportar-conquistas-steam.py` a partir de `Data/Conquistas.csv`. Não editar à mão.',
             'Cadastro no Steamworks (Estatísticas e conquistas): um item por linha, com o nome de API exatamente assim.',
             'Os ícones (desbloqueado e bloqueado, 256×256 JPG) são do PC. Os textos estão em português; o inglês vem com a',
             'tradução, depois que o Felipe aprovar os textos.', '',
             f'{len(linhas)} conquistas.', '',
             '| Nome de API | Nome | Descrição | Oculta |', '|---|---|---|---|']
    for linha in linhas:
        oculta = 'sim' if linha['Oculta'].strip().lower() == 'true' else 'não'
        texto.append(f'| `{nome_de_api(linha["Id"])}` | {linha["Nome"]} | {linha["Descricao"]} | {oculta} |')
    with open(os.path.join(pasta, 'conquistas.md'), 'w', encoding='utf-8') as saida:
        saida.write('\n'.join(texto) + '\n')
    print(f'escrevi docs/steam/conquistas.md e docs/steam/conquistas.csv ({len(linhas)} conquistas)')
    return 0


if __name__ == '__main__':
    sys.exit(main())

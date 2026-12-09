#!/usr/bin/env python3
"""Gera docs/consoles/conquistas.md a partir de Data/Conquistas.csv: o que se cadastra no Xbox (conquistas com
gamerscore, colunas Pontos) e no PlayStation (troféus bronze, prata e ouro, coluna Trofeu, mais a platina, que a
plataforma dá a quem ganha todos). O núcleo confere os totais (ConferirConquistasParaConsoles); este script só
escreve a lista. Rodar depois de mudar as conquistas.
Uso: python3 Tools/exportar-conquistas-consoles.py"""
import collections
import csv
import os
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TROFEUS = ('bronze', 'prata', 'ouro')


def main():
    with open(os.path.join(RAIZ, 'Data', 'Conquistas.csv'), encoding='utf-8') as arquivo:
        linhas = list(csv.DictReader(arquivo))
    problemas = []
    soma = 0
    for linha in linhas:
        pontos = int(linha['Pontos'])
        soma += pontos
        if pontos < 5 or pontos % 5:
            problemas.append(f'{linha["Id"]}: pontos têm de ser múltiplo de 5, pelo menos 5')
        if linha['Trofeu'] not in TROFEUS:
            problemas.append(f'{linha["Id"]}: troféu desconhecido ({linha["Trofeu"]})')
    # As mesmas regras de ConferirConquistasParaConsoles (Nucleo/PDSConquistas.*): mudar lá e aqui juntos.
    if soma != 1000:
        problemas.append(f'o jogo base soma {soma} de gamerscore, e tem de somar 1000')
    if problemas:
        print('\n'.join(problemas), file=sys.stderr)
        return 1
    contagem = collections.Counter(linha['Trofeu'] for linha in linhas)
    texto = ['# Conquistas e troféus dos consoles (gerado)', '',
             'Gerado por `Tools/exportar-conquistas-consoles.py` a partir de `Data/Conquistas.csv`. Não editar à mão.',
             'Os nomes e as descrições são os mesmos da Steam (`docs/steam/conquistas.md`) e esperam a aprovação do Felipe.',
             'Os limites de cada plataforma estão em `docs/consoles.md`: conferir na documentação dela (sob contrato de',
             'confidencialidade) antes de cadastrar.', '',
             f'{len(linhas)} conquistas, {soma} de gamerscore. Troféus: {contagem["bronze"]} de bronze, '
             f'{contagem["prata"]} de prata, {contagem["ouro"]} de ouro e a platina (se o produto tiver direito a ela).',
             f'Pontos de troféu pelos valores públicos (bronze 15, prata 30, ouro 90), sem a platina: '
             f'{15 * contagem["bronze"] + 30 * contagem["prata"] + 90 * contagem["ouro"]}. A faixa aceita é da '
             'documentação da Sony: conferir.', '',
             '| Id | Nome | Descrição | Gamerscore | Troféu | Oculta |', '|---|---|---|---|---|---|']
    for linha in linhas:
        oculta = 'sim' if linha['Oculta'].strip().lower() == 'true' else 'não'
        texto.append(f'| `{linha["Id"]}` | {linha["Nome"]} | {linha["Descricao"]} | {linha["Pontos"]} | '
                     f'{linha["Trofeu"]} | {oculta} |')
    texto += ['', 'Platina (só PlayStation, rascunho): **Punho de Shaolin**, "Ganhe todos os outros troféus."']
    pasta = os.path.join(RAIZ, 'docs', 'consoles')
    os.makedirs(pasta, exist_ok=True)
    with open(os.path.join(pasta, 'conquistas.md'), 'w', encoding='utf-8') as saida:
        saida.write('\n'.join(texto) + '\n')
    print(f'escrevi docs/consoles/conquistas.md ({len(linhas)} conquistas, {soma} de gamerscore)')
    return 0


if __name__ == '__main__':
    sys.exit(main())

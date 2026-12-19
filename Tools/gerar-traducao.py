#!/usr/bin/env python3
"""Gera e confere as traduções das tabelas (Data/<pasta>/<Tabela>.csv).

As tabelas de Data/ são escritas em português. Para cada idioma, Data/<pasta>/<Tabela>.csv traz, para cada coluna de
texto, o texto em português e a tradução (Coluna,Portugues,Traducao); o jogo troca as células ao ler a tabela
(Nucleo/PDSTraducao.h). Este script diz quais colunas são texto.

    python3 Tools/gerar-traducao.py             atualiza os arquivos: acrescenta os textos novos (tradução vazia),
                                                tira os que saíram das tabelas e guarda as traduções que já havia
    python3 Tools/gerar-traducao.py --conferir  falha se faltar tradução, se sobrar texto velho ou se uma marca de
                                                botão ({soco}, {mover}...) sumir ou aparecer na tradução
"""
import csv
import io
import os
import re
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DADOS = os.path.join(RAIZ, 'Data')
IDIOMAS = ['en']

# As colunas que o jogador lê, tabela por tabela. Ids, comandos, passos e números ficam de fora.
COLUNAS = {
    'Armadilhas.csv': ['Nome'],
    'Armas.csv': ['Nome'],
    'Bestiario.csv': ['Descricao', 'Dica'],
    'Carregamento.csv': ['Texto'],
    'Cenas.csv': ['Titulo'],
    'Conquistas.csv': ['Nome', 'Descricao'],
    'Creditos.csv': ['Secao', 'Papel'],
    'CreditosDeTerceiros.csv': ['Secao', 'Papel'],
    'Desafios.csv': ['Nome', 'Dica'],
    'Destaques.csv': ['Nome', 'Descricao'],
    'Dicas.csv': ['Texto'],
    'Elites.csv': ['Nome'],
    'Falas.csv': ['Texto'],
    'Fases.csv': ['Nome'],
    'Finalizacoes.csv': ['Nome', 'Descricao'],
    'Golpes.csv': ['Nome', 'Texto'],
    'GolpesDosChefes.csv': ['Nome', 'Texto'],
    'GolpesDosPoderes.csv': ['Nome', 'Texto'],
    'GolpesFinais.csv': ['Nome', 'Descricao'],
    'LegendasDeSom.csv': ['Texto'],
    'ListaDeGolpes.csv': ['Nome', 'Descricao'],
    'Lutadores.csv': ['Nome', 'Titulo'],
    'Melhorias.csv': ['Nome'],
    'Modificadores.csv': ['Nome', 'Descricao'],
    'Ondas.csv': ['NomeDaFase'],
    'QuemFala.csv': ['Nome'],
    'Reliquias.csv': ['Nome', 'Texto'],
    'Trajes.csv': ['Nome', 'Descricao'],
}
MARCA = re.compile(r'\{[A-Za-z]+\}')


def ler_tabela(nome):
    with open(os.path.join(DADOS, nome), encoding='utf-8', newline='') as f:
        return list(csv.reader(f))


def textos_da_tabela(nome):
    """Lista ordenada de (coluna, texto em português), sem repetir."""
    linhas = ler_tabela(nome)
    if not linhas:
        return []
    cab = linhas[0]
    vistos = []
    for coluna in COLUNAS[nome]:
        if coluna not in cab:
            sys.exit(f'{nome}: a coluna {coluna} não existe (o script precisa saber)')
        i = cab.index(coluna)
        for linha in linhas[1:]:
            if i < len(linha) and linha[i].strip() and (coluna, linha[i]) not in vistos:
                vistos.append((coluna, linha[i]))
    return vistos


def ler_traducao(caminho):
    if not os.path.exists(caminho):
        return {}
    with open(caminho, encoding='utf-8', newline='') as f:
        linhas = list(csv.reader(f))
    return {(l[0], l[1]): l[2] for l in linhas[1:] if len(l) == 3}


def escrever_traducao(caminho, itens):
    saida = io.StringIO()
    escritor = csv.writer(saida, lineterminator='\n')
    escritor.writerow(['Coluna', 'Portugues', 'Traducao'])
    for coluna, pt, traducao in itens:
        escritor.writerow([coluna, pt, traducao])
    return saida.getvalue()


def main():
    conferir = '--conferir' in sys.argv
    problemas = []
    sem_lista = sorted(set(f for f in os.listdir(DADOS) if f.endswith('.csv')) - set(COLUNAS) - {
        'Chefes.csv', 'Golpes.csv', 'Medalhas.csv', 'Ondas.csv', 'Poderes.csv', 'Sobrevivencia.csv'})
    for nome in sem_lista:
        problemas.append(f'{nome}: tabela nova; diga em Tools/gerar-traducao.py quais colunas são texto')
    for idioma in IDIOMAS:
        pasta = os.path.join(DADOS, idioma)
        os.makedirs(pasta, exist_ok=True)
        for nome in sorted(COLUNAS):
            caminho = os.path.join(pasta, nome)
            textos = textos_da_tabela(nome)
            antigas = ler_traducao(caminho)
            itens = [(c, pt, antigas.get((c, pt), '')) for c, pt in textos]
            novo = escrever_traducao(caminho, itens)
            atual = open(caminho, encoding='utf-8', newline='').read() if os.path.exists(caminho) else None
            if conferir:
                if atual != novo and (textos or atual is not None):
                    problemas.append(f'{idioma}/{nome}: fora de dia com a tabela (rode Tools/gerar-traducao.py)')
                for c, pt, tr in itens:
                    if not tr:
                        problemas.append(f'{idioma}/{nome}: sem tradução em {c}: {pt}')
                    elif sorted(MARCA.findall(pt)) != sorted(MARCA.findall(tr)):
                        problemas.append(f'{idioma}/{nome}: as marcas de botão não batem em {c}: {pt}')
            elif atual != novo:
                if textos or atual is not None:
                    with open(caminho, 'w', encoding='utf-8', newline='') as f:
                        f.write(novo)
                    print(f'{idioma}/{nome}: atualizado ({sum(1 for i in itens if not i[2])} sem tradução)')
    if problemas:
        print('\n'.join(problemas))
        sys.exit(1 if conferir else 0)
    if conferir:
        print(f'Traduções em dia ({", ".join(IDIOMAS)}).')


if __name__ == '__main__':
    main()

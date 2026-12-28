#!/usr/bin/env python3
"""Gera e confere as traduções das tabelas (Data/<pasta>/<Tabela>.csv) e dos textos de tela do código.

As tabelas de Data/ são escritas em português. Para cada idioma, Data/<pasta>/<Tabela>.csv traz, para cada coluna de
texto, o texto em português e a tradução (Coluna,Portugues,Traducao); o jogo troca as células ao ler a tabela
(Nucleo/PDSTraducao.h). Este script diz quais colunas são texto.

Os textos de tela escritos no código são marcados com PDS_TX("...") no núcleo e PDS_TX(TEXT("...")) na ponte
(Nucleo/PDSTextosDaTela.h). O script varre Source/**/*.h e *.cpp (fora dos comentários) e mantém Data/<pasta>/Textos.csv
no mesmo formato, com Coluna = "Tela". Não há Data/Textos.csv: o português é o próprio literal.

    python3 Tools/gerar-traducao.py             atualiza os arquivos: acrescenta os textos novos (tradução vazia),
                                                tira os que saíram das tabelas e guarda as traduções que já havia
    python3 Tools/gerar-traducao.py --conferir  falha se faltar tradução, se sobrar texto velho ou se uma marca
                                                ({soco}, {mover}, {n}...) sumir ou aparecer na tradução, e se um
                                                PDS_TX não tiver um literal simples dentro
"""
import csv
import io
import os
import re
import sys

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DADOS = os.path.join(RAIZ, 'Data')
FONTES = os.path.join(RAIZ, 'Source')
TEXTOS = 'Textos.csv'          # os textos de tela do código (caso especial: não há tabela em português)
COLUNA_DOS_TEXTOS = 'Tela'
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
    'Habilidades.csv': ['Nome', 'Descricao'],
    'LegendasDeSom.csv': ['Texto'],
    'ListaDeGolpes.csv': ['Nome', 'Descricao'],
    'Lutadores.csv': ['Nome', 'Titulo'],
    'Melhorias.csv': ['Nome'],
    'Modificadores.csv': ['Nome', 'Descricao'],
    'Ondas.csv': ['NomeDaFase', 'NomeDoChefe'],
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


def sem_comentarios(codigo):
    """O código com os comentários trocados por espaços (as quebras de linha ficam). Literais ficam como estão."""
    saida = []
    i, n = 0, len(codigo)
    while i < n:
        c = codigo[i]
        if c == '/' and codigo.startswith('//', i):
            fim = codigo.find('\n', i)
            fim = n if fim < 0 else fim
            saida.append(' ' * (fim - i))
            i = fim
        elif c == '/' and codigo.startswith('/*', i):
            fim = codigo.find('*/', i + 2)
            fim = n if fim < 0 else fim + 2
            saida.append(''.join(ch if ch == '\n' else ' ' for ch in codigo[i:fim]))
            i = fim
        elif c in '"\'':
            # Literal de texto ou de caractere (com escapes); R"(...)" não é usado nos textos de tela.
            j = i + 1
            while j < n and codigo[j] != c and codigo[j] != '\n':
                j += 2 if codigo[j] == '\\' else 1
            saida.append(codigo[i:j + 1])
            i = j + 1
        else:
            saida.append(c)
            i += 1
    return ''.join(saida)


ESCAPES = {'n': b'\n', 't': b'\t', 'r': b'\r', '"': b'"', "'": b"'", '\\': b'\\', '?': b'?', '0': b'\0'}


def literal_do_cpp(corpo):
    """O texto de um literal C++ (sem as aspas): desfaz \\", \\n, \\xC3... e lê o resultado como UTF-8."""
    saida = bytearray()
    i = 0
    while i < len(corpo):
        c = corpo[i]
        if c != '\\':
            saida += c.encode('utf-8')
            i += 1
            continue
        prox = corpo[i + 1]
        if prox == 'x':
            m = re.match(r'[0-9A-Fa-f]{1,2}', corpo[i + 2:])
            saida.append(int(m.group(0), 16))
            i += 2 + len(m.group(0))
        elif prox in ESCAPES:
            saida += ESCAPES[prox]
            i += 2
        else:
            raise ValueError(f'escape desconhecido: \\{prox}')
    return saida.decode('utf-8')


MARCADOR = re.compile(r'\bPDS_TX\s*\(')
LITERAL_MARCADO = re.compile(r'PDS_TX\s*\(\s*(?:TEXT\s*\(\s*"((?:[^"\\\n]|\\.)*)"\s*\)|"((?:[^"\\\n]|\\.)*)")\s*\)')


def textos_do_codigo(problemas):
    """Lista ordenada de (coluna, texto) dos textos marcados com PDS_TX em Source/, sem repetir."""
    vistos = []
    for pasta, _, arquivos in sorted(os.walk(FONTES)):
        for nome in sorted(arquivos):
            if not nome.endswith(('.h', '.cpp')):
                continue
            caminho = os.path.join(pasta, nome)
            relativo = os.path.relpath(caminho, RAIZ)
            codigo = sem_comentarios(open(caminho, encoding='utf-8').read())
            for m in MARCADOR.finditer(codigo):
                linha = codigo.count('\n', 0, m.start()) + 1
                if codigo[codigo.rfind('\n', 0, m.start()) + 1:m.start()].lstrip().startswith('#define'):
                    continue
                achou = LITERAL_MARCADO.match(codigo, m.start())
                if not achou:
                    problemas.append(f'{relativo}:{linha}: PDS_TX sem um literal simples dentro (a ferramenta não acha o texto)')
                    continue
                try:
                    texto = literal_do_cpp(achou.group(1) if achou.group(1) is not None else achou.group(2))
                except (ValueError, AttributeError, IndexError, UnicodeDecodeError) as erro:
                    problemas.append(f'{relativo}:{linha}: literal ilegível em PDS_TX ({erro})')
                    continue
                if not texto.strip():
                    problemas.append(f'{relativo}:{linha}: PDS_TX com texto vazio')
                elif texto not in vistos:
                    vistos.append(texto)
    return [(COLUNA_DOS_TEXTOS, t) for t in vistos]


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
        'Chefes.csv', 'Golpes.csv', 'Medalhas.csv', 'NumerosDasHabilidades.csv', 'Ondas.csv', 'Poderes.csv',
        'Sobrevivencia.csv'})
    for nome in sem_lista:
        problemas.append(f'{nome}: tabela nova; diga em Tools/gerar-traducao.py quais colunas são texto')
    if TEXTOS in COLUNAS or os.path.exists(os.path.join(DADOS, TEXTOS)):
        problemas.append(f'{TEXTOS}: nome reservado para os textos de tela do código (não crie a tabela em Data/)')
    do_codigo = textos_do_codigo(problemas)
    for idioma in IDIOMAS:
        pasta = os.path.join(DADOS, idioma)
        os.makedirs(pasta, exist_ok=True)
        for nome in sorted(COLUNAS) + [TEXTOS]:
            caminho = os.path.join(pasta, nome)
            textos = do_codigo if nome == TEXTOS else textos_da_tabela(nome)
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
                        problemas.append(f'{idioma}/{nome}: as marcas ({{..}}) não batem em {c}: {pt}')
            elif atual != novo:
                if textos or atual is not None:
                    with open(caminho, 'w', encoding='utf-8', newline='') as f:
                        f.write(novo)
                    print(f'{idioma}/{nome}: atualizado ({sum(1 for i in itens if not i[2])} sem tradução)')
    if problemas:
        print('\n'.join(problemas))
        # Gerando, só a tabela nova sem lista e a tradução vazia deixam passar; marca quebrada no código, não.
        quebrado = any('PDS_TX' in p or 'nome reservado' in p for p in problemas)
        sys.exit(1 if conferir or quebrado else 0)
    if conferir:
        print(f'Traduções em dia ({", ".join(IDIOMAS)}).')


if __name__ == '__main__':
    main()

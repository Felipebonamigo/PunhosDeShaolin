#!/usr/bin/env python3
# O conferidor único do estúdio (28/12/2026): junta as cópias do Detonauto, do Punhos de Shaolin, do TDFende e do Age of Earth. Vale para qualquer
# jogo: o prefixo das classes não importa (só conta o que o próprio repositório define) e o projeto da Unreal pode estar numa subpasta.
# NÃO EDITE A CÓPIA DE UM JOGO: a original mora no repositório privado estudio-personagem, em Fabrica/codigo/. Erro que escapar vira regra lá, com
# teste em test_comum.py, e o distribuir.py leva a versão nova aos jogos.
"""Confere o C++ do Unreal sem compilar (a nuvem não tem o motor).

Pega os erros mecânicos que mais quebram o build no PC: .generated.h fora do lugar, GENERATED_BODY
faltando, ponteiro de UObject sem UPROPERTY (o coletor de lixo apaga), macro *_API errada, método
definido no .cpp sem declaração no .h, include do projeto que não existe e módulo do motor que falta
no *.Build.cs. Não substitui a compilação: no fim diz se o PC precisa fechar o editor ou se o Live
Coding basta.

Uso (na raiz do repositório):
  python <pasta deste arquivo>/conferir_cpp.py            # o que mudou desde o HEAD
  python <pasta deste arquivo>/conferir_cpp.py --base origin/main
  python <pasta deste arquivo>/conferir_cpp.py --todos    # todo o C++ do projeto
Sai com 1 se achou ERRO, 0 se só avisos ou nada.
"""
import argparse
import functools
import os
import re
import subprocess
import sys

IGNORAR_PASTAS = {'Intermediate', 'Binaries', 'Saved', 'DerivedDataCache', '.git', 'node_modules', 'ThirdParty', 'Content'}

# Cabeçalho do motor -> módulo que precisa estar no *.Build.cs. Só os mais comuns; o resto o PC acusa.
MODULO_DO_INCLUDE = [
    (r'^EnhancedInput|^InputAction\.h|^InputMappingContext\.h|^InputActionValue\.h', 'EnhancedInput'),
    (r'^Niagara', 'Niagara'),
    (r'^Blueprint/UserWidget\.h|^Components/(TextBlock|Image|Button|ProgressBar|CanvasPanel)', 'UMG'),
    (r'^Widgets/|^Framework/', 'Slate'),
    (r'^Styling/', 'SlateCore'),
    (r'^ChaosVehicle|^ChaosWheeledVehicle|^WheeledVehiclePawn\.h', 'ChaosVehicles'),
    (r'^GeometryCollection/', 'GeometryCollectionEngine'),
    (r'^Field/', 'FieldSystemEngine'),
    (r'^Dom/Json|^Serialization/Json', 'Json'),
    (r'^JsonObjectConverter\.h', 'JsonUtilities'),
    (r'^Http|^Interfaces/IHttp', 'HTTP'),
    (r'^AIController\.h|^BehaviorTree/|^Perception/', 'AIModule'),
    (r'^NavigationSystem\.h|^NavMesh/', 'NavigationSystem'),
    (r'^OnlineSubsystem', 'OnlineSubsystem'),
    (r'^Metasound', 'MetasoundEngine'),
    (r'^CommonActivatableWidget|^CommonButtonBase|^CommonUserWidget|^Input/CommonUIInputTypes', 'CommonUI'),
    (r'^Engine/DeveloperSettings\.h', 'DeveloperSettings'),
    (r'^MassEntity|^MassCommon|^MassProcessor', 'MassEntity'),
    (r'^PhysicsEngine/|^Physics/Experimental', 'PhysicsCore'),
    (r'^LevelSequence', 'LevelSequence'),
    (r'^MovieScene', 'MovieScene'),
    (r'^AudioMixer|^Sound/SoundSubmix', 'AudioMixer'),
    (r'^Kismet/GameplayStatics\.h|^Engine/|^GameFramework/|^Components/(StaticMesh|SkeletalMesh|Scene|Primitive|Box|Sphere|Capsule)', 'Engine'),
    (r'^UObject/', 'CoreUObject'),
    (r'^HAL/PlatformApplicationMisc\.h|^GenericPlatform/GenericPlatformInputDeviceMapper\.h|^GenericPlatform/GenericApplication\.h', 'ApplicationCore'),
]

# Símbolo do motor -> módulo (10/11/2026: o DNInputBindingsSubsystem usava o IPlatformInputDeviceMapper sem o ApplicationCore no
# Build.cs e o PC parou no LNK2019; o cabeçalho vem por outro include, então a regra do include não via)
MODULO_DO_SIMBOLO = {
    'IPlatformInputDeviceMapper': 'ApplicationCore',
    'FPlatformApplicationMisc': 'ApplicationCore',
    'FGenericPlatformApplicationMisc': 'ApplicationCore',
    'FSlateApplication': 'Slate',
    'UEnhancedInputLocalPlayerSubsystem': 'EnhancedInput',
    'UNiagaraComponent': 'Niagara',
    'UNiagaraFunctionLibrary': 'Niagara',
    'UUserWidget': 'UMG',
}

# Módulos que o Engine já expõe como dependência pública: quem depende de Engine enxerga e linka.
# (10/11/2026: o ApplicationCore saiu daqui: o PC deu LNK2019 no IPlatformInputDeviceMapper sem ele no Build.cs)
VEM_COM_ENGINE = {'Core', 'CoreUObject', 'Slate', 'SlateCore', 'InputCore', 'Json', 'PhysicsCore', 'DeveloperSettings',
                  'RenderCore', 'RHI', 'NetCore', 'GameplayTags'}

REFLEXAO = re.compile(r'^\s*(UCLASS|USTRUCT|UINTERFACE|UENUM)\s*\(', re.M)


@functools.lru_cache(maxsize=None)
def sem_comentarios(texto):
    """Troca comentários e literais por espaços, mantendo as quebras de linha (os números de linha batem)."""
    saida, i, n = [], 0, len(texto)
    while i < n:
        c = texto[i]
        if texto.startswith('//', i):
            j = texto.find('\n', i)
            j = n if j < 0 else j
            saida.append(' ' * (j - i)); i = j
        elif texto.startswith('/*', i):
            j = texto.find('*/', i + 2)
            j = n if j < 0 else j + 2
            saida.append(re.sub(r'[^\n]', ' ', texto[i:j])); i = j
        elif c in '"\'':
            j = i + 1
            while j < n and texto[j] != c:
                if texto[j] == '\\':
                    j += 1
                if j < n and texto[j] == '\n':
                    break
                j += 1
            j = min(j + 1, n)
            saida.append(c + re.sub(r'[^\n]', ' ', texto[i + 1:j - 1]) + (c if j - 1 > i else '')); i = j
        else:
            saida.append(c); i += 1
    return ''.join(saida)


def linha_de(texto, pos):
    return texto.count('\n', 0, pos) + 1


@functools.lru_cache(maxsize=None)
def ler(caminho):
    with open(caminho, encoding='utf-8-sig', errors='replace') as f:
        return f.read()


@functools.lru_cache(maxsize=None)
def ignoradas_pelo_git(raiz):
    """As pastas que o git ignora (plugins de terceiros, o que se baixa ou se gera): não são código do jogo. Fora do git, nenhuma."""
    r = subprocess.run(['git', '-C', raiz, 'ls-files', '--others', '--ignored', '--exclude-standard', '--directory', '-z'], capture_output=True)
    nomes = r.stdout.decode('utf-8', 'replace').split('\0') if r.returncode == 0 else []
    return {os.path.normcase(os.path.abspath(os.path.join(raiz, n))) for n in nomes if n.endswith('/')}


@functools.lru_cache(maxsize=None)
def andar(raiz):
    """[(pasta, subpastas, arquivos)] do repositório, sem as pastas geradas, as escondidas e as que o git ignora."""
    fora = ignoradas_pelo_git(os.path.abspath(raiz))
    saida = []
    for pasta, dirs, nomes in os.walk(raiz):
        dirs[:] = [d for d in dirs if d not in IGNORAR_PASTAS and not d.startswith('.')
                   and os.path.normcase(os.path.abspath(os.path.join(pasta, d))) not in fora]
        saida.append((pasta, tuple(dirs), tuple(nomes)))
    return saida


def achar_modulos(raiz):
    """Cada *.Build.cs é um módulo: devolve {pasta_do_modulo: (nome, dependências)}."""
    modulos = {}
    for pasta, _, arquivos in andar(raiz):
        for a in arquivos:
            if a.endswith('.Build.cs'):
                nome = a[:-len('.Build.cs')]
                cs = ler(os.path.join(pasta, a))
                deps = set(re.findall(r'"([A-Za-z0-9_]+)"', cs))
                modulos[os.path.abspath(pasta)] = (nome, deps)
    return modulos


def modulo_do_arquivo(caminho, modulos):
    p = os.path.abspath(caminho)
    melhor = None
    for pasta in modulos:
        if p.startswith(pasta + os.sep) and (melhor is None or len(pasta) > len(melhor)):
            melhor = pasta
    return melhor


def arquivos_mudados(base):
    def git(*args):
        r = subprocess.run(['git', *args], capture_output=True, text=True)
        return r.stdout.split('\n') if r.returncode == 0 else []
    nomes = set(git('diff', '--name-only', base)) | set(git('diff', '--name-only', '--cached', base))
    nomes |= set(git('ls-files', '--others', '--exclude-standard'))
    return sorted(n for n in nomes if n.endswith(('.h', '.cpp')) and os.path.exists(n))


def todos_os_arquivos(raiz):
    saida = []
    for pasta, _, arquivos in andar(raiz):
        for a in arquivos:
            if a.endswith(('.h', '.cpp')):
                saida.append(os.path.relpath(os.path.join(pasta, a), raiz))
    return sorted(saida)


def projeto_do_arquivo(caminho, raiz):
    """A pasta do *.uproject de que o arquivo faz parte; sem nenhuma até a raiz do repositório, a própria raiz."""
    raiz = os.path.abspath(raiz)
    pasta = os.path.dirname(os.path.abspath(caminho))
    while pasta.startswith(raiz + os.sep):
        if pasta not in _TEM_PROJETO:
            _TEM_PROJETO[pasta] = any(n.endswith('.uproject') for n in os.listdir(pasta))
        if _TEM_PROJETO[pasta]:
            return pasta
        pasta = os.path.dirname(pasta)
    return raiz


_TEM_PROJETO = {}


def caminho_de_include(onde, raiz):
    """Como se escreve o #include do cabeçalho: contado da pasta do módulo, sem as que já estão no caminho de include."""
    partes = os.path.relpath(onde, raiz).split(os.sep)
    if 'Source' in partes:
        partes = partes[partes.index('Source') + 2:]
    if len(partes) > 1 and partes[0] in ('Public', 'Nucleo', 'Rules', 'include'):
        partes = partes[1:]
    return '/'.join(partes)


def corpo_de(texto_limpo, inicio):
    """Do '{' em diante, devolve (abre, fecha) do bloco balanceado."""
    abre = texto_limpo.find('{', inicio)
    if abre < 0:
        return None
    nivel = 0
    for j in range(abre, len(texto_limpo)):
        if texto_limpo[j] == '{':
            nivel += 1
        elif texto_limpo[j] == '}':
            nivel -= 1
            if nivel == 0:
                return abre, j
    return abre, len(texto_limpo)


def conferir_cabecalho(caminho, texto, limpo, modulo, achados):
    base = os.path.splitext(os.path.basename(caminho))[0]
    if '#pragma once' not in texto and not re.search(r'#ifndef\s+\w+', texto):
        achados.append(('AVISO', caminho, 1, 'cabeçalho sem #pragma once'))
    # Comentário entre a macro de reflexão e a declaração: o UHT lê a linha seguinte à macro.
    linhas = texto.split('\n')
    for i in range(len(linhas) - 1):
        if re.match(r'\s*(UFUNCTION|UPROPERTY)\s*\(.*\)\s*$', linhas[i]) and re.match(r'\s*//', linhas[i + 1]):
            achados.append(('ERRO', caminho, i + 2, 'comentário entre a macro e a declaração: ponha o comentário antes da macro'))
    # Cabeçalho da ponte com o mesmo nome de um do núcleo: o #include "X.h" pega o errado.
    pasta = os.path.dirname(os.path.abspath(caminho))
    if os.path.basename(pasta) in ('Public', 'Private'):
        nucleo = os.path.join(os.path.dirname(pasta), 'Nucleo', os.path.basename(caminho))
        if os.path.exists(nucleo):
            achados.append(('ERRO', caminho, 1, f'há um Nucleo/{os.path.basename(caminho)} com o mesmo nome: o #include fica ambíguo, renomeie'))
    tipos = list(REFLEXAO.finditer(limpo))
    if not tipos:
        return
    includes = [(m.start(), m.group(1)) for m in re.finditer(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', texto, re.M)]
    gerado = [inc for inc in includes if inc[1].endswith('.generated.h')]
    if not gerado:
        achados.append(('ERRO', caminho, 1, f'tem {tipos[0].group(1)} mas falta #include "{base}.generated.h"'))
    else:
        pos, nome = gerado[-1]
        if nome != f'{base}.generated.h':
            achados.append(('ERRO', caminho, linha_de(texto, pos), f'inclui "{nome}", mas o arquivo é {base}.h: tem que ser "{base}.generated.h"'))
        if includes[-1][1] != nome:
            achados.append(('ERRO', caminho, linha_de(texto, includes[-1][0]), f'"{nome}" tem que ser o ÚLTIMO #include (depois dele vem "{includes[-1][1]}")'))
    nome_mod = modulo[0] if modulo else None
    for m in tipos:
        tipo = m.group(1)
        if tipo == 'UENUM':
            continue
        decl = re.compile(r'(class|struct)\s+(?:(\w+_API)\s+)?(\w+)').search(limpo, m.end())
        if not decl:
            continue
        api, nome = decl.group(2), decl.group(3)
        if api and nome_mod and api != f'{nome_mod.upper()}_API':
            achados.append(('ERRO', caminho, linha_de(limpo, decl.start()), f'{nome} usa {api}, mas o módulo é {nome_mod}: o certo é {nome_mod.upper()}_API'))
        bloco = corpo_de(limpo, decl.end())
        if not bloco:
            continue
        abre, fecha = bloco
        corpo = limpo[abre:fecha]
        if not re.search(r'GENERATED_(BODY|UCLASS_BODY|USTRUCT_BODY|IINTERFACE_BODY|UINTERFACE_BODY)\s*\(', corpo):
            achados.append(('ERRO', caminho, linha_de(limpo, abre), f'{nome} ({tipo}) sem GENERATED_BODY()'))
        conferir_membros(caminho, limpo, abre, fecha, nome, achados)
        conferir_metodo_repetido(caminho, limpo, abre, fecha, nome, achados)
        if re.search(r'bCanEverTick\s*=\s*true', corpo):
            achados.append(('AVISO', caminho, linha_de(limpo, abre), f'{nome} liga o Tick no cabeçalho: confira se precisa (desempenho é requisito)'))
        for f in re.finditer(r'UFUNCTION\s*\(([^)]*)\)', corpo):
            esp = f.group(1)
            # Método const com BlueprintCallable vira Pure na Unreal (sem pino de execução, reavaliado a cada uso do
            # resultado). Escapou no PC-44 e no PC-46, em funções que leem arquivo; a revisão achou (09/12/2026).
            if 'BlueprintCallable' in esp and 'BlueprintPure' not in esp:
                assinatura = re.match(r'[^;{]*?\)\s*const\b', corpo[f.end():])
                if assinatura:
                    nomef = re.search(r'(\w+)\s*\(', assinatura.group(0))
                    achados.append(('ERRO', caminho, linha_de(limpo, abre + f.start()),
                        f'{nome}::{nomef.group(1) if nomef else "?"} é const e BlueprintCallable: a Unreal a trata como Pure; '
                        'escreva BlueprintPure (se é barata) ou BlueprintPure = false (se tem efeito ou custa)'))
            if re.search(r'\b(Server|Client|NetMulticast|BlueprintNativeEvent)\b', esp):
                nomef = re.search(r'(\w+)\s*\(', corpo[f.end():])
                if nomef:
                    achados.append(('NOTA', caminho, linha_de(limpo, abre + f.start()), f'{nome}::{nomef.group(1)} é {esp.strip()}: o .cpp define {nomef.group(1)}_Implementation' + (' e _Validate' if 'WithValidation' in esp else '')))


# Objetos que normalmente têm dono que os segura (ator, árvore de widgets): ponteiro cru para eles é aviso, não erro.
WIDGETS_COM_DONO = {'UWidget', 'UUserWidget', 'UTextBlock', 'URichTextBlock', 'UBorder', 'UImage', 'UButton', 'UCheckBox',
                    'UVerticalBox', 'UHorizontalBox', 'USizeBox', 'UCanvasPanel', 'UOverlay', 'UProgressBar', 'UScrollBox',
                    'UGridPanel', 'UUniformGridPanel', 'UWrapBox', 'UEditableText', 'UEditableTextBox', 'USpacer',
                    'UScaleBox', 'USlider', 'UComboBoxString', 'UWidgetSwitcher', 'UPanelWidget'}

MEMBRO_PONTEIRO = re.compile(r'^\s*(?:mutable\s+)?(?:class\s+)?((?:TObjectPtr\s*<\s*)?[UA][A-Z]\w*\s*>?\s*\*?)\s+\*?\s*(\w+)\s*(?:=[^;]*)?;\s*$')
MEMBRO_CONTAINER = re.compile(r'^\s*(T(?:Array|Map|Set)\s*<[^;]*\b(?:TObjectPtr\s*<\s*)?[UA][A-Z]\w*\s*>?\s*\*?[^;]*>)\s+(\w+)\s*(?:=[^;]*)?;\s*$')


def conferir_membros(caminho, limpo, abre, fecha, nome_classe, achados):
    """Membro do tipo U*/A* (ponteiro, TObjectPtr ou contêiner deles) direto no corpo da classe, sem UPROPERTY na frente."""
    nivel, inicio_linha = 0, abre + 1
    anterior = ''
    for j in range(abre + 1, fecha + 1):
        c = limpo[j] if j < len(limpo) else '\n'
        if c == '{':
            nivel += 1
        elif c == '}':
            nivel -= 1
        if c == '\n':
            linha = limpo[inicio_linha:j]
            if nivel == 0 and linha.strip():
                m = MEMBRO_PONTEIRO.match(linha) or MEMBRO_CONTAINER.match(linha)
                if m and ('*' in m.group(1) or 'TObjectPtr' in m.group(1)) and 'UPROPERTY' not in anterior and 'static' not in linha:
                    tipo = re.findall(r'[UA][A-Z]\w*', m.group(1))[-1]
                    if tipo.startswith('A') or tipo.endswith('Component') or tipo in WIDGETS_COM_DONO:
                        achados.append(('AVISO', caminho, linha_de(limpo, inicio_linha), f'{nome_classe}::{m.group(2)} aponta {tipo} sem UPROPERTY(): só fica vivo enquanto o dono (o ator ou a árvore de widgets) o segura, e o ponteiro não zera quando ele é destruído (use UPROPERTY() ou TWeakObjectPtr se ele pode sumir antes)'))
                    elif len(re.findall(r'\bT(?:Array|Map|Set)\s*<', m.group(1))) > 1 and re.search(
                            r'UPROPERTY\([^)]*\)\s*T(?:Array|Set)\s*<\s*(?:TObjectPtr\s*<\s*)?' + tipo + r'\b', limpo[abre:fecha]):
                        # lista de listas não pode ser UPROPERTY; o padrão é uma lista plana UPROPERTY que segura os mesmos objetos
                        # (ADNVehicle::PartMaterials e KeptPartMaterials)
                        pass
                    else:
                        achados.append(('ERRO', caminho, linha_de(limpo, inicio_linha), f'{nome_classe}::{m.group(2)} guarda {tipo} sem UPROPERTY(): o coletor de lixo pode apagá-lo (use UPROPERTY() ou TWeakObjectPtr)'))
                anterior = linha
            inicio_linha = j + 1


ASSINATURA_NO_FIM = re.compile(r'(~?\w+)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*(const)?\s*(?:override|final|\s)*$')


def _tipos_dos_parametros(lista):
    tipos = []
    for p in lista.split(','):
        p = re.sub(r'=.*', '', p).strip()
        if not p or p == 'void':
            continue
        pedacos = re.findall(r'[\w:]+(?:\s*<[^<>]*>)?|[&*]', p)
        if len(pedacos) > 1 and re.match(r'^\w+$', pedacos[-1]) and pedacos[-1] not in ('const',):
            pedacos = pedacos[:-1]      # tira o nome do parâmetro
        tipos.append(' '.join(pedacos))
    return ','.join(tipos)


def conferir_metodo_repetido(caminho, limpo, abre, fecha, nome_classe, achados):
    """O mesmo método (nome, tipos dos parâmetros e const) declarado duas vezes na classe: C2535 no MSVC. O UHT não
    acusa (só lê o que tem UFUNCTION). Escapou no UPDSComponenteCombate::EstaIntocavel; a revisão achou (10/12/2026)."""
    vistos = {}
    nivel, inicio = 0, abre + 1
    j = abre + 1
    while j < fecha:
        c = limpo[j]
        if c == '{':
            if nivel == 0:
                trecho = limpo[inicio:j]
                _anotar_metodo(caminho, limpo, inicio, trecho, nome_classe, vistos, achados)
            nivel += 1
        elif c == '}':
            nivel -= 1
            if nivel == 0:
                inicio = j + 1
        elif c == ';' and nivel == 0:
            _anotar_metodo(caminho, limpo, inicio, limpo[inicio:j], nome_classe, vistos, achados)
            inicio = j + 1
        j += 1


def _anotar_metodo(caminho, limpo, inicio, trecho, nome_classe, vistos, achados):
    trecho = re.sub(r'\b(UFUNCTION|UPROPERTY|GENERATED_BODY|GENERATED_UCLASS_BODY|UE_DEPRECATED)\s*\([^()]*(?:\([^()]*\)[^()]*)*\)', ' ', trecho)
    trecho = re.sub(r'^\s*(public|protected|private)\s*:', ' ', trecho.strip())
    trecho = re.sub(r'\b(public|protected|private)\s*:', ' ', trecho)
    m = ASSINATURA_NO_FIM.search(trecho)
    if not m or '=' in trecho[:m.start()] or 'operator' in trecho or 'friend' in trecho or '#' in trecho:
        return
    if m.group(1) in ('if', 'for', 'while', 'switch', 'return', 'sizeof', 'decltype', 'static_assert'):
        return
    chave = (m.group(1), _tipos_dos_parametros(m.group(2)), bool(m.group(3)))
    if chave in vistos:
        achados.append(('ERRO', caminho, linha_de(limpo, inicio + 1),
            f'{nome_classe}::{chave[0]} declarado duas vezes com a mesma assinatura (a outra na linha {vistos[chave]}): renomeie uma'))
    else:
        vistos[chave] = linha_de(limpo, inicio + 1)


def conferir_fraco_incompleto(caminho, limpo, achados):
    """No cabeçalho, um corpo inline que põe ponteiro num TWeakObjectPtr<X> com X só declarado (class X;): o
    TWeakObjectPtr precisa do tipo completo para converter X* em UObject*. Escapou no UPDSSubsistemaLuta (a revisão
    de compilação achou, 10/12/2026). Leve o corpo para o .cpp."""
    adiantados = set(re.findall(r'^\s*class\s+(\w+)\s*;', limpo, re.M))
    definidos = set(re.findall(r'\b(?:class|struct)\s+(?:\w+_API\s+)?(\w+)\s*(?:final\s*)?[:{]', limpo))
    fracos = {}
    for m in re.finditer(r'\bTWeakObjectPtr\s*<\s*(\w+)\s*>\s+(\w+)\s*[;=]', limpo):
        if m.group(1) in adiantados and m.group(1) not in definidos:
            fracos[m.group(2)] = m.group(1)
    if not fracos:
        return
    for corpo in re.finditer(r'\)\s*(?:const\s*)?\{([^{}]*(?:\{[^{}]*\}[^{}]*)*)\}', limpo):
        for nome, tipo in fracos.items():
            atrib = re.search(r'\b' + nome + r'\s*=(?!=)', corpo.group(1))
            if atrib:
                achados.append(('ERRO', caminho, linha_de(limpo, corpo.start(1) + atrib.start()),
                    f'{nome} = ... no corpo inline, com {tipo} só declarado: o TWeakObjectPtr<{tipo}> não converte; leve o corpo para o .cpp'))


def declaracoes_do_cabecalho(texto_limpo):
    return set(re.findall(r'~?(\w+)\s*\(', texto_limpo))


def conferir_cpp(caminho, limpo, raiz_repo, achados):
    cab = os.path.splitext(caminho)[0] + '.h'
    candidatos = [cab]
    for pasta in ('Public', 'Private'):
        candidatos.append(cab.replace(os.sep + 'Private' + os.sep, os.sep + pasta + os.sep))
    cab = next((c for c in candidatos if os.path.exists(c)), None)
    if not cab:
        return
    decl = declaracoes_do_cabecalho(sem_comentarios(ler(cab)))
    for m in re.finditer(r'^[\w:<>,\s\*&]*?\b(\w+)::(~?\w+)\s*\(', limpo, re.M):
        classe, metodo = m.group(1), m.group(2)
        if metodo.endswith(('_Implementation', '_Validate')):
            base_metodo = metodo.rsplit('_', 1)[0]
            if base_metodo not in decl and metodo not in decl:
                achados.append(('ERRO', caminho, linha_de(limpo, m.start()), f'{classe}::{metodo} sem {base_metodo} declarado em {os.path.basename(cab)}'))
            continue
        if metodo.lstrip('~') == classe or metodo in ('StaticClass', 'GetPrivateStaticClass'):
            if metodo.lstrip('~') == classe and metodo.lstrip('~') not in decl and not metodo.startswith('~'):
                achados.append(('AVISO', caminho, linha_de(limpo, m.start()), f'construtor {classe}::{metodo} sem declaração em {os.path.basename(cab)}'))
            continue
        if metodo not in decl and re.search(rf'\b(class|struct)\s+(\w+_API\s+)?{classe}\b[^;{{()<>]*\{{', sem_comentarios(ler(cab))):
            achados.append(('ERRO', caminho, linha_de(limpo, m.start()), f'{classe}::{metodo} definido aqui e não declarado em {os.path.basename(cab)}'))


# Variável local com o nome de um membro da classe ou de uma classe-mãe: o Unreal compila com o aviso C4458 ("a declaração esconde o
# membro") tratado como erro. Casos reais: a compilação do PC de 06/11/2026 parou num `const int32 Lap` dentro do ADNRaceGameMode, que
# escondia o membro Lap do ADNVehicleTestGameMode (a mãe), e num `Role` que escondia o do AActor; na mesma tarde, um `bCrashCamOn` local
# no ADNVehicle (o membro é a opção da câmera de batida). Só entram as classes do próprio repositório com prefixo A ou U (as que o PC compila
# com o aviso), os membros delas e os das mães que também são do repositório, e só métodos que não são static. Os membros do motor (World,
# Owner, Name...) não entram: a varredura do repositório de 06/11/2026 achou dezenas de locais com esses nomes que compilam.
# 09/12/2026 (revisão do PC-52): o tipo da local também pode ser do C++ padrão ou do núcleo ("std::vector<FNoChao> Inimigos" escondia
# o membro Inimigos do diretor e escapou).
TIPO_LOCAL = r'(?:const\s+)?(?:auto|bool|int8|int16|int32|int64|uint8|uint16|uint32|uint64|float|double|FVector2D|FVector|FVector4|FRotator|FQuat|FString|FName|FText|FTransform|FLinearColor|FColor|[UAFTE][A-Z]\w*(?:\s*<[^;(){}]*>)?|(?:std|PDS::Regras)::\w+(?:\s*<[^;(){}]*>)?)\s*[*&]?\s*'
DECL_LOCAL = re.compile(r'(?:^|[;{}(]|\n)\s*' + TIPO_LOCAL + r'(\w+)\s*(?:=|;|\{|\(|:(?!:))')
# o valor padrão não tem ")": a última linha de uma declaração de várias linhas ("float Alpha = 1.0f) const;") não é membro (10/11/2026:
# com a regra do parâmetro, o Alpha e o bCenter dos parâmetros do HUD viravam membros falsos)
MEMBRO_DADO = re.compile(r'^\s*(?:UPROPERTY\([^)]*\)\s*)?(?:mutable\s+|inline\s+static\s+|static\s+)?[\w:<>,\*&\s]+?[\s\*&](\w+)\s*(?:\[[^\]]*\])?\s*(?:=[^;()]*(?:\([^;()]*\)[^;()]*)*|\{[^;]*\})?;\s*$')
_INDICE_CLASSES = {}


def indice_de_classes(raiz):
    """Para cada classe ou struct dos cabeçalhos do repositório: (a mãe, os membros de dados)."""
    if raiz in _INDICE_CLASSES:
        return _INDICE_CLASSES[raiz]
    indice = {}
    for pasta, _, nomes in andar(raiz):
        for nome in nomes:
            if not nome.endswith('.h'):
                continue
            limpo = sem_comentarios(ler(os.path.join(pasta, nome)))
            for m in re.finditer(r'\b(?:class|struct)\s+(?:\w+_API\s+)?(\w+)\s*(?:final\s*)?(?::\s*(?:public|protected|private)?\s*(\w+))?[^;{]*\{', limpo):
                bloco = corpo_de(limpo, m.end() - 1)
                if not bloco:
                    continue
                abre, fecha = bloco
                membros, nivel, inicio = set(), 0, abre + 1
                for j in range(abre + 1, fecha + 1):
                    c = limpo[j] if j < len(limpo) else '\n'
                    if c == '{':
                        nivel += 1
                    elif c == '}':
                        nivel -= 1
                    if c == '\n':
                        linha = limpo[inicio:j]
                        if nivel == 0 and '(' not in linha.replace('UPROPERTY(', '').split('=')[0] and 'using ' not in linha and 'typedef' not in linha:
                            d = MEMBRO_DADO.match(linha)
                            if d and d.group(1) not in ('public', 'protected', 'private', 'override', 'const'):
                                membros.add(d.group(1))
                        inicio = j + 1
                antiga = indice.get(m.group(1))
                if not antiga or len(membros) > len(antiga[1]):
                    indice[m.group(1)] = (m.group(2), membros)
    _INDICE_CLASSES[raiz] = indice
    return indice


# Os membros de dados das mães da engine (07/11/2026: o build do PC quebrou com C4458 por `Role`, de AActor, no ADNGarageHUD, e por `Mesh`,
# de AWheeledVehiclePawn, no ADNVehicle; os privados contam, o MSVC avisa igual). A cadeia segue pela mãe de cada uma.
ENGINE = {
    'AActor': (None, {'PrimaryActorTick', 'Tags', 'Owner', 'Instigator', 'RootComponent', 'Children', 'InputComponent', 'Layers', 'Role',
                      'RemoteRole', 'NetDormancy', 'NetUpdateFrequency', 'MinNetUpdateFrequency', 'NetPriority', 'CustomTimeDilation',
                      'InitialLifeSpan', 'SpawnCollisionHandlingMethod', 'ReplicatedMovement', 'AttachmentReplication', 'OwnedComponents',
                      'InstanceComponents', 'BlueprintCreatedComponents', 'CreationTime', 'LastRenderTime', 'InputPriority',
                      'AutoReceiveInput', 'NetDriverName', 'ParentComponent', 'TimerHandle_LifeSpanExpired'}),
    'AInfo': ('AActor', set()),
    'APawn': ('AActor', {'Controller', 'PlayerState', 'LastHitBy', 'PreviousController', 'AIControllerClass', 'AutoPossessPlayer',
                         'AutoPossessAI', 'BaseEyeHeight', 'ControlInputVector', 'LastControlInputVector', 'ControllerClass'}),
    'AWheeledVehiclePawn': ('APawn', {'Mesh', 'VehicleMovementComponent'}),
    'AHUD': ('AActor', {'PlayerOwner', 'Canvas', 'DebugCanvas', 'PostRenderedActors', 'HitBoxMap', 'HitBoxHits', 'DebugDisplay',
                        'ToggledDebugCategories', 'CurrentTargetIndex', 'ShowDebugTargetActor', 'WhiteColor', 'GreenColor', 'RedColor',
                        'CurrentDebugTargetActor', 'bShowHUD', 'bShowDebugInfo', 'bShowOverlays'}),
    'AGameModeBase': ('AInfo', {'GameSession', 'GameState', 'GameStateClass', 'PlayerControllerClass', 'DefaultPawnClass', 'HUDClass',
                                'OptionsString', 'DefaultPlayerName', 'SpectatorClass', 'PlayerStateClass', 'ServerStatReplicator',
                                'ServerStatReplicatorClass', 'GameSessionClass', 'ReplaySpectatorPlayerControllerClass'}),
    'UActorComponent': (None, {'PrimaryComponentTick', 'ComponentTags', 'AssetUserData', 'OwnerPrivate', 'WorldPrivate', 'CreationMethod',
                               'UCSModifiedProperties'}),
    'UChaosVehicleWheel': (None, {'AxleType', 'Offset', 'WheelRadius', 'WheelWidth', 'WheelMass', 'CorneringStiffness',
                                  'FrictionForceMultiplier', 'SideSlipModifier', 'SlipThreshold', 'SkidThreshold', 'MaxSteerAngle',
                                  'MaxWheelspinRotation', 'ExternalTorqueCombineMethod', 'LateralSlipGraph', 'SuspensionAxis',
                                  'SuspensionForceOffset', 'SuspensionMaxRaise', 'SuspensionMaxDrop', 'SuspensionDampingRatio',
                                  'WheelLoadRatio', 'SpringRate', 'SpringPreload', 'SuspensionSmoothing', 'RollbarScaling', 'SweepShape',
                                  'SweepType', 'MaxBrakeTorque', 'MaxHandBrakeTorque', 'VehicleComponent', 'WheelIndex', 'Location',
                                  'OldLocation', 'Velocity', 'CollisionMeshObjName'}),
    'UCommandlet': (None, {'HelpDescription', 'HelpUsage', 'HelpWebLink', 'HelpParamNames', 'HelpParamDescriptions', 'IsServer',
                           'IsClient', 'IsEditor', 'LogToConsole', 'ShowErrorCount', 'ShowProgress', 'FastExit',
                           'UseCommandletResultAsExitCode'}),
}


def membros_com_maes(indice, classe):
    nomes, visto = set(), set()
    while classe and classe not in visto:
        visto.add(classe)
        if classe in indice:
            mae, membros = indice[classe]
        elif classe in ENGINE:
            mae, membros = ENGINE[classe]
        else:
            break
        nomes |= membros
        classe = mae
    return nomes


@functools.lru_cache(maxsize=None)
def _statics(raiz):
    """({classe: métodos static}, {classe: membros de dados static}) dos cabeçalhos que falam de cada classe."""
    metodos, dados = {}, {}
    for pasta, _, nomes in andar(raiz):
        for nome in nomes:
            if nome.endswith('.h'):
                texto = ler(os.path.join(pasta, nome))
                limpo = sem_comentarios(texto)
                de_metodo = set(re.findall(r'\bstatic\b[^;(]*\b(\w+)\s*\(', texto))
                de_dado = set(re.findall(r'\bstatic\b[^;(){}=]*?\b(\w+)\s*(?:\[[^\]]*\]\s*)?(?:=|;|\{)', limpo))
                for classe in set(re.findall(r'\b(?:class|struct)\s+(?:\w+_API\s+)?(\w+)', texto)):
                    metodos.setdefault(classe, set()).update(de_metodo)
                for classe in set(re.findall(r'\b(?:class|struct)\s+(?:\w+_API\s+)?(\w+)\b[^;{]*\{', limpo)):
                    dados.setdefault(classe, set()).update(de_dado)
    return metodos, dados


def _metodo_static(raiz, classe, metodo):
    """O método é declarado static em algum cabeçalho do repositório (aí não há membro para esconder)."""
    return metodo in _statics(raiz)[0].get(classe, ())


def nomes_dos_parametros(lista):
    """Os nomes dos parâmetros de uma lista "const TMap<A, B>& X, int32 Y = 0" (a vírgula dentro de <> e () não separa)."""
    partes, nivel, atual = [], 0, ''
    for ch in lista:
        if ch in '<([':
            nivel += 1
        elif ch in '>)]':
            nivel -= 1
        if ch == ',' and nivel == 0:
            partes.append(atual)
            atual = ''
        else:
            atual += ch
    partes.append(atual)
    nomes = []
    for p in partes:
        p = p.split('=')[0].strip()
        n = re.search(r'(\w+)\s*(?:\[[^\]]*\])?$', p)
        if n and p != n.group(1) and n.group(1) not in ('void', 'const'):
            nomes.append(n.group(1))
    return nomes


def sem_tipos_locais(corpo):
    """O corpo da função com o miolo dos structs e classes locais em branco (no mesmo tamanho): o campo deles não é variável local."""
    for m in re.finditer(r'\b(?:struct|class)\s+\w+\s*(?:final\s*)?(?::[^;{]*)?\{', corpo):
        abre, fecha = corpo_de(corpo, m.end() - 1)
        corpo = corpo[:abre] + re.sub(r'[^\n]', ' ', corpo[abre:fecha]) + corpo[fecha:]
    return corpo


def conferir_sombra(caminho, limpo, raiz, achados):
    indice = indice_de_classes(raiz)
    for m in re.finditer(r'^[\w:<>,\s\*&]*?\b(\w+)::(~?\w+)\s*\(([^;{]*)\)\s*(?:const\s*)?(?:override\s*)?(?::[^{;]*)?\{', limpo, re.M):
        classe, metodo = m.group(1), m.group(2)
        if classe not in indice or not classe.startswith(('A', 'U')) or _metodo_static(raiz, classe, metodo):
            continue
        membros = membros_com_maes(indice, classe)
        # 10/11/2026 (o build do PC parou no ADNPedestrianField::Populate, parâmetro Anims com o nome do membro Anims): o PARÂMETRO
        # com o nome de um membro também é C4458. O construtor fica de fora (o padrão do Unreal é o parâmetro igual ao membro na
        # lista de inicialização, e lá o aviso não sai)
        if metodo.lstrip('~') != classe:
            for nome in nomes_dos_parametros(m.group(3)):
                if nome in membros:
                    achados.append(('ERRO', caminho, linha_de(limpo, m.start(3)),
                                    f'o parâmetro "{nome}" de {classe}::{metodo} esconde o membro {nome} da classe (ou de uma mãe): o Unreal trata o C4458 como erro; troque o nome'))
        bloco = corpo_de(limpo, m.end() - 1)
        if not bloco:
            continue
        corpo = sem_tipos_locais(limpo[bloco[0]:bloco[1]])
        for d in DECL_LOCAL.finditer(corpo):
            nome = d.group(1)
            if nome in membros and not re.match(r'\s*(?:return|else|delete|new|throw|case)\b', corpo[d.start():d.start(1)]):
                achados.append(('ERRO', caminho, linha_de(limpo, bloco[0] + d.start(1)),
                                f'a variável local "{nome}" em {classe}::{m.group(2)} esconde o membro {nome} da classe (ou de uma mãe): o Unreal trata o C4458 como erro; troque o nome'))


# C4456 (10/11/2026: o build do PC parou no SDNDriveHud.cpp, "const FLinearColor C" dentro do laço das fatias do turbo, com o
# "const FVector2f C" do velocímetro no bloco de fora): uma variável local com o nome de outra local de um bloco que a envolve, na mesma
# função. O Unreal trata o aviso como erro. As chaves de inicialização ({ ... } depois de =, (, , ou :) não abrem bloco; o corpo de
# uma lambda conta como outra função (o que está fora dela não vale); a variável do for fica no bloco onde o for está.
_PALAVRAS_BLOCO = ('if', 'for', 'while', 'switch', 'catch')


def _abre_bloco(limpo, i, dentro_de_funcao):
    """O tipo da chave em i: 'funcao', 'bloco' ou 'init'."""
    j = i - 1
    while j >= 0 and limpo[j].isspace():
        j -= 1
    antes = limpo[max(0, j - 12):j + 1]
    if j < 0:
        return 'bloco'
    c = limpo[j]
    if c in '=,(' or re.search(r'\breturn$', antes) or (c == ':' and dentro_de_funcao):
        return 'init'
    if c == ')' or re.search(r'\b(?:const|override|final|mutable|noexcept)$', antes):
        # acha o ( que casa e a palavra antes dele
        k, nivel = j, 0
        while k >= max(0, j - 3000):
            if limpo[k] == ')':
                nivel += 1
            elif limpo[k] == '(':
                nivel -= 1
                if nivel == 0:
                    break
            k -= 1
        w = k - 1
        while w >= 0 and limpo[w].isspace():
            w -= 1
        palavra = re.search(r'(\w+)$', limpo[max(0, w - 20):w + 1])
        if palavra and palavra.group(1) in _PALAVRAS_BLOCO:
            return 'bloco'
        if w >= 0 and limpo[w] == ']':
            return 'funcao'  # lambda
        return 'funcao' if not dentro_de_funcao else 'funcao'
    return 'bloco' if dentro_de_funcao else 'outro'


# o nome da variável vem depois de espaço, * ou & (sem isso, "TEXT(" virava o tipo "TEX" e a variável "T")
DECL_LOCAL_SEPARADA = re.compile(r'(?:^|[;{}(]|\n)\s*' + TIPO_LOCAL[:-len(r'\s*[*&]?\s*')] + r'(?:\s+|\s*[*&]+\s*)(\w+)\s*(?:=|;|\{|\(|:(?!:))')


def conferir_sombra_local(caminho, limpo, achados):
    pilha = []  # [(tipo, nomes)]
    eventos = []  # (posição, tamanho da pilha depois) para achar o bloco de cada declaração
    for i, c in enumerate(limpo):
        if c == '{':
            dentro = any(t == 'funcao' for t, _ in pilha)
            pilha.append((_abre_bloco(limpo, i, dentro), set()))
            eventos.append((i, [x for x in pilha]))
        elif c == '}' and pilha:
            pilha.pop()
            eventos.append((i, [x for x in pilha]))
    import bisect
    posicoes = [e[0] for e in eventos]
    vistas = []
    for d in DECL_LOCAL_SEPARADA.finditer(limpo):
        nome = d.group(1)
        if re.match(r'\s*(?:return|else|delete|new|throw|case|goto)\b', limpo[d.start():d.start(1)]):
            continue
        k = bisect.bisect_right(posicoes, d.start(1)) - 1
        if k < 0:
            continue
        caminho_blocos = eventos[k][1]
        # só dentro de uma função, e só os blocos desde a função mais de dentro
        ini = max((n for n, (t, _) in enumerate(caminho_blocos) if t == 'funcao'), default=None)
        if ini is None:
            continue
        blocos = caminho_blocos[ini:]
        atual = blocos[-1]
        if atual[0] == 'init':
            continue
        # a variável do for (ou do if/while com inicialização) vive só no bloco dele: confere com os de fora, mas não entra no bloco de agora
        inicio = max(limpo.rfind(';', 0, d.start(1)), limpo.rfind('{', 0, d.start(1)), limpo.rfind('}', 0, d.start(1)))
        do_for = limpo[d.start()] == '(' and re.search(r'\b(?:for|if|while|switch)\s*$', limpo[max(0, d.start() - 12):d.start()]) is not None
        if any(nome in nomes for t, nomes in (blocos if do_for else blocos[:-1]) if t != 'init'):
            achados.append(('ERRO', caminho, linha_de(limpo, d.start(1)),
                            f'a variável local "{nome}" esconde outra "{nome}" de um bloco de fora na mesma função: o Unreal trata o C4456 como erro; troque o nome'))
        if not do_for:
            atual[1].add(nome)


# Os métodos de cada classe ou struct dos cabeçalhos do repositório, com a visibilidade (07/11/2026: o build do PC quebrou com C2248, a
# garagem chamando Car->BodyAssetBounds, protegido no ADNVehicle; e com C3493, a lambda PaintName do ADNGarageHUD chamando o membro DNText
# sem capturar this). {classe: {'metodos': {nome: [(acesso, static, override)]}, 'amigos': set()}}
_INDICE_METODOS = {}
PALAVRAS_NAO_METODO = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'decltype', 'alignas', 'static_assert', 'operator',
                       'UPROPERTY', 'UFUNCTION', 'GENERATED_BODY', 'GENERATED_UCLASS_BODY', 'GENERATED_USTRUCT_BODY', 'UENUM', 'UCLASS',
                       'USTRUCT', 'DECLARE_DELEGATE', 'TEXT', 'check', 'ensure'}


def indice_de_metodos(raiz):
    if raiz in _INDICE_METODOS:
        return _INDICE_METODOS[raiz]
    indice = {}
    for pasta, _, nomes in andar(raiz):
        for nome in nomes:
            if not nome.endswith('.h'):
                continue
            with open(os.path.join(pasta, nome), encoding='utf-8', errors='replace') as f:
                limpo = sem_comentarios(f.read())
            for m in re.finditer(r'\b(class|struct)\s+(?:\w+_API\s+)?(\w+)\s*(?:final\s*)?(?::[^;{]*)?\{', limpo):
                bloco = corpo_de(limpo, m.end() - 1)
                if not bloco:
                    continue
                abre, fecha = bloco
                acesso = 'public' if m.group(1) == 'struct' else 'private'
                metodos, amigos = {}, set()
                nivel, inicio = 0, abre + 1
                j = abre + 1
                while j < fecha:
                    c = limpo[j]
                    if c == '{':
                        if nivel == 0:
                            frase = limpo[inicio:j]
                            sub = corpo_de(limpo, j)
                            acesso = _registrar_frase(frase, acesso, metodos, amigos)
                            j = (sub[1] if sub else j) + 1
                            inicio = j
                            continue
                        nivel += 1
                    elif c == '}':
                        nivel -= 1
                    elif c == ';' and nivel == 0:
                        acesso = _registrar_frase(limpo[inicio:j], acesso, metodos, amigos)
                        inicio = j + 1
                    j += 1
                antigo = indice.get(m.group(2))
                if not antigo or len(metodos) > len(antigo['metodos']):
                    indice[m.group(2)] = {'metodos': metodos, 'amigos': amigos}
    _INDICE_METODOS[raiz] = indice
    return indice


def _registrar_frase(frase, acesso, metodos, amigos):
    """Uma declaração no corpo da classe: atualiza o acesso pelos rótulos e guarda o método (ou o amigo). Devolve o acesso em vigor."""
    rotulos = list(re.finditer(r'\b(public|protected|private)\s*:(?!:)', frase))
    if rotulos:
        acesso = rotulos[-1].group(1)
        frase = frase[rotulos[-1].end():]
    amigo = re.search(r'\bfriend\s+(?:class|struct)\s+(\w+)', frase)
    if amigo:
        amigos.add(amigo.group(1))
        return acesso
    if re.search(r'\bfriend\b', frase):
        return acesso
    frase = re.sub(r'\bU(?:FUNCTION|PROPERTY)\s*\((?:[^()]|\([^()]*\))*\)', ' ', frase)
    for chamada in re.finditer(r'(~?\w+)\s*\(', frase):
        nome = chamada.group(1)
        if nome in PALAVRAS_NAO_METODO or nome.startswith('~') or nome.isupper():
            continue
        antes = frase[:chamada.start()]
        if '=' in antes:
            break   # inicializador de membro de dados (int32 X = Calc(...)): não é método
        metodos.setdefault(nome, []).append((acesso, bool(re.search(r'\bstatic\b', antes)), 'override' in frase))
        break
    return acesso


def corpos_de_metodos(limpo):
    """Os corpos de função Classe::Metodo do .cpp: [(abre, fecha, classe, metodo, cabeçalho)]."""
    corpos = []
    for m in re.finditer(r'^[\w:<>,\s\*&]*?\b(\w+)::(~?\w+)\s*\([^;{]*\)\s*(?:const\s*)?(?:override\s*)?(?::[^{;]*)?\{', limpo, re.M):
        bloco = corpo_de(limpo, m.end() - 1)
        if bloco:
            corpos.append((bloco[0], bloco[1], m.group(1), m.group(2), m.group(0)))
    return corpos


def _mae_de(raiz, classe):
    indice = indice_de_classes(raiz)
    return indice[classe][0] if classe in indice else ENGINE.get(classe, (None, None))[0]


def _e_ou_deriva(raiz, classe, alvo):
    visto = set()
    while classe and classe not in visto:
        if classe == alvo:
            return True
        visto.add(classe)
        classe = _mae_de(raiz, classe)
    return False


def conferir_mundo_incluido(caminho, texto, limpo, achados):
    # Com a ordem de includes da 5.8 o UWorld não vem de graça: quem chama GetWorld()-> precisa do Engine/World.h
    # (o PDSLutador.cpp escapou assim, revisão de 08/12/2026).
    uso = re.search(r'GetWorld\(\)\s*->', limpo)
    # estes três trazem o World.h sem condição (conferido nos cabeçalhos da 5.8 em 28/12/2026)
    if uso and not re.search(r'#include\s*"(?:Engine/World|Engine/Engine|EngineUtils|Blueprint/UserWidget)\.h"', texto):
        achados.append(('ERRO', caminho, linha_de(limpo, uso.start()), 'GetWorld()-> sem #include "Engine/World.h": o UWorld fica incompleto'))


def conferir_tipos_declarados(caminho, limpo, raiz, achados):
    """C2065/C2923: o cabeçalho cita uma classe U/A do repositório (TArray<UPDSComponenteCombate*>) que nem ele nem quem ele inclui
    declara (PDSSubsistemaLuta.h escapou assim, revisão de 08/12/2026). Sem unity build, cada .cpp que o inclui primeiro quebra."""
    if not os.path.isdir(os.path.join(raiz, 'Source')):
        return
    tipos = tipos_do_repositorio(raiz)
    eu = os.path.abspath(caminho)
    declarados = set()
    for arquivo in includes_fechados(eu, raiz) | {eu}:
        try:
            texto = sem_comentarios(ler(arquivo))
        except OSError:
            continue
        declarados |= set(re.findall(r'\bclass\s+(?:\w+_API\s+)?([UA][A-Z]\w+)\s*[;*&>,]', texto))  # também "class APDSModo* X"
        declarados |= tipos_definidos(arquivo)
    vistos = set()
    for m in re.finditer(r'\b([UA][A-Z]\w+)\b', limpo):
        tipo = m.group(1)
        if tipo in vistos or tipo in declarados or tipo not in tipos:
            continue
        vistos.add(tipo)
        achados.append(('ERRO', caminho, linha_de(limpo, m.start(1)),
                        f'{tipo} não é declarado aqui nem nos includes: ponha "class {tipo};" com as outras declarações adiantadas'))


def conferir_malha_incluida(caminho, texto, limpo, raiz, achados):
    """C2027: GetMesh()-> pede o USkeletalMeshComponent inteiro, e o Character.h só o declara adiantado (PDSInimigo.cpp escapou
    assim, revisão de 08/12/2026)."""
    uso = re.search(r'GetMesh\(\)\s*->', limpo)
    if not uso:
        return
    alvo = '#include "Components/SkeletalMeshComponent.h"'
    if alvo in texto:
        return
    for arquivo in includes_fechados(os.path.abspath(caminho), raiz):
        try:
            if alvo in ler(arquivo):
                return
        except OSError:
            continue
    achados.append(('ERRO', caminho, linha_de(limpo, uso.start()), 'GetMesh()-> sem ' + alvo + ': o USkeletalMeshComponent fica incompleto'))


# Tipos da Unreal que os cabeçalhos de ator só declaram adiantado: usar com -> (ou GetComponents<T>, que chama T::StaticClass)
# pede um destes cabeçalhos no .cpp ou num cabeçalho do repositório que ele inclui. Sem eles, compila só se o PCH do motor trouxer
# por acaso (o PDSDiretorDaFase.cpp e o PDSSubsistemaLuta.cpp escaparam assim, revisão de compilação de 16/12/2026).
_TIPOS_QUE_PEDEM_CABECALHO = {
    'UCharacterMovementComponent': (r'GetCharacterMovement\(\)\s*->',
                                    ['GameFramework/CharacterMovementComponent.h']),
    'UPrimitiveComponent': (r'(?:GetComponents|FindComponentByClass|Cast|CastChecked)\s*<\s*UPrimitiveComponent\s*>',
                            ['Components/PrimitiveComponent.h', 'Components/ShapeComponent.h', 'Components/SphereComponent.h',
                             'Components/BoxComponent.h', 'Components/CapsuleComponent.h', 'Components/MeshComponent.h',
                             'Components/StaticMeshComponent.h', 'Components/SkinnedMeshComponent.h',
                             'Components/SkeletalMeshComponent.h', 'NiagaraComponent.h']),
}


def conferir_tipos_do_motor_incluidos(caminho, texto, limpo, raiz, achados):
    """C2027: ponteiro de um tipo do motor só declarado adiantado, usado com -> sem o cabeçalho que o completa."""
    alcanca = None
    for tipo, (padrao_extra, cabecalhos) in _TIPOS_QUE_PEDEM_CABECALHO.items():
        usos = []
        extra = re.search(padrao_extra, limpo)
        if extra:
            usos.append(extra.start())
        for m in re.finditer(r'\b' + tipo + r'\s*\*\s*(?:const\s+)?(\w+)', limpo):
            uso = re.search(r'\b' + re.escape(m.group(1)) + r'\s*->', limpo[m.end():])
            if uso:
                usos.append(m.end() + uso.start())
        if not usos:
            continue
        if alcanca is None:
            alcanca = [texto]
            for arquivo in includes_fechados(os.path.abspath(caminho), raiz):
                try:
                    alcanca.append(ler(arquivo))
                except OSError:
                    continue
        if any('#include "' + c + '"' in t for c in cabecalhos for t in alcanca):
            continue
        achados.append(('ERRO', caminho, linha_de(limpo, min(usos)),
                        f'{tipo} usado com -> sem #include "{cabecalhos[0]}": o tipo fica incompleto (C2027)'))


def conferir_lambdas(caminho, limpo, raiz, achados):
    """C3493: lambda que usa um método ou um campo do objeto sem capturar this (nem [=] ou [&]) dentro de um método da classe."""
    metodos = indice_de_metodos(raiz)
    for abre, fecha, classe, metodo, _ in corpos_de_metodos(limpo):
        if classe not in metodos or _metodo_static(raiz, classe, metodo):
            continue
        # os membros que exigem this: os métodos não static da classe e das mães do repositório, e os campos (indice_de_classes)
        exigem = set()
        c = classe
        visto = set()
        while c and c in metodos and c not in visto:
            visto.add(c)
            for nome, decls in metodos[c]['metodos'].items():
                if any(not st for _, st, _ in decls):
                    exigem.add(nome)
            c = _mae_de(raiz, c)
        campos = {n for n in membros_com_maes(indice_de_classes(raiz), classe) if n not in _statics(raiz)[1].get(classe, ())}
        corpo = limpo[abre:fecha]
        for lam in re.finditer(r'(?<![\w\]\)])\[([^\[\]]*)\]\s*(\((?:[^()]|\([^()]*\))*\))?\s*(?:mutable\s*)?(?:->\s*[\w:<>,\s\*&]+?)?\s*\{', corpo):
            captura = [x.strip() for x in lam.group(1).split(',') if x.strip()]
            if any(x in ('this', '=', '&', '*this') for x in captura):
                continue
            nomes_capturados = {re.sub(r'^[&=\s]+|\s*=.*$', '', x) for x in captura}
            bloco = corpo_de(corpo, lam.end() - 1)
            if not bloco:
                continue
            dentro = corpo[bloco[0]:bloco[1]]
            locais = set(re.findall(r'(\w+)\s*(?:,|\)|=)', lam.group(2) or ''))
            locais |= {d.group(1) for d in DECL_LOCAL.finditer(dentro)}
            usados = []
            for u in re.finditer(r'(?<![\w.>:])(\w+)\s*(\()?', dentro):
                nome, chama = u.group(1), u.group(2)
                if nome in nomes_capturados or nome in locais:
                    continue
                if (chama and nome in exigem) or (not chama and nome in campos):
                    usados.append(nome)
            if usados:
                achados.append(('ERRO', caminho, linha_de(limpo, abre + lam.start()),
                                f'a lambda em {classe}::{metodo} usa {", ".join(sorted(set(usados)))} (membro de {classe}) sem capturar this: o PC para com C3493; ponha this na captura ([this, ...])'))


# Nomes que o motor tem públicos e que um método protegido do repositório pode repetir (a chamada de fora é ao objeto do motor)
NOMES_PUBLICOS_DO_MOTOR = {'BeginPlay', 'EndPlay', 'Tick', 'GetWorld', 'GetOwner', 'Destroy', 'Init', 'Initialize', 'Deinitialize',
                           'PostInitializeComponents', 'SetupPlayerInputComponent', 'OnConstruction', 'Reset', 'Get', 'Set', 'Add',
                           'Remove', 'Find', 'Num', 'Update', 'Draw', 'DrawHUD', 'Start', 'Stop', 'Clear', 'Load', 'Save'}


def conferir_metodo_no_iterador(caminho, limpo, raiz, achados):
    """C2039: for (TActorIterator<APawn> It(...)) com It->MetodoNosso(), que só existe numa classe do repositório que o tipo do iterador
    não é nem herda. Escapou no PDSComponenteTrilha (compilação de 26/12/2026). Converta antes com Cast<>."""
    metodos = indice_de_metodos(raiz)
    donos = {}
    for classe, info in metodos.items():
        for nome in info['metodos']:
            donos.setdefault(nome, set()).add(classe)
    for laco in re.finditer(r'\bfor\s*\(\s*TActorIterator\s*<\s*(\w+)\s*>\s+(\w+)\s*\([^;]*;[^;]*;[^)]*\)\s*\{', limpo):
        tipo, quem = laco.group(1), laco.group(2)
        bloco = corpo_de(limpo, laco.end() - 1)
        for chamada in re.finditer(r'\b' + quem + r'->(\w+)\s*\(', limpo[:bloco[1]][laco.end():]) if bloco else ():
            nome = chamada.group(1)
            if nome in donos and nome not in NOMES_PUBLICOS_DO_MOTOR and not any(_e_ou_deriva(raiz, tipo, c) for c in donos[nome]):
                # Classe do motor com método de mesmo nome não dá para saber daqui: só acusa nome em português, que é nosso.
                if not re.match(r'(Get|Set|Is|Has|Can|Add|Find|On|Begin|End|Tick|Destroy|Teleport|Launch|Play|Stop)([A-Z]|$)', nome):
                    achados.append(('ERRO', caminho, linha_de(limpo, laco.end() + chamada.start()),
                        f'{quem}->{nome}(): o iterador é de {tipo}, e {nome} é de {", ".join(sorted(donos[nome]))}; use Cast<> antes'))


def conferir_acesso(caminho, limpo, raiz, achados):
    """C2248: obj.Metodo() ou obj->Metodo() de fora da classe, com um método que no repositório só existe protegido ou privado."""
    metodos = indice_de_metodos(raiz)
    donos = {}
    for classe, info in metodos.items():
        for nome, decls in info['metodos'].items():
            donos.setdefault(nome, []).append((classe, decls))
    corpos = corpos_de_metodos(limpo)
    for chamada in re.finditer(r'(\w+)\s*(?:\.|->)\s*(\w+)\s*\(', limpo):
        quem, nome = chamada.group(1), chamada.group(2)
        if nome in NOMES_PUBLICOS_DO_MOTOR or nome not in donos:
            continue
        todos = [(c, d) for c, ds in donos[nome] for d in ds]
        if any(acesso == 'public' or ov for _, (acesso, _, ov) in todos):
            continue
        pos = chamada.start(2)
        # o tipo do objeto: a última declaração de "quem" antes da chamada no arquivo (Tipo* quem, const Tipo& quem, TObjectPtr<Tipo> quem);
        # sem tipo achado, ou com um tipo que não é a classe dona do método nem filha dela, não acusa (o nome repete um método do motor)
        tipos = re.findall(r'\b([A-Z]\w+)\s*(?:>\s*)?[\*&]*\s+' + re.escape(quem) + r'\s*[=;,):\[{]', limpo[:pos])
        tipo = tipos[-1] if tipos else None
        if not tipo or not any(_e_ou_deriva(raiz, tipo, c) for c, _ in todos):
            continue
        dentro = [c for (a, f, c, _, _) in corpos if a <= pos <= f]
        de_quem = dentro[-1] if dentro else None
        livre = False
        for classe, (acesso, _, _) in todos:
            amigos = metodos.get(classe, {}).get('amigos', set())
            if de_quem and (de_quem in amigos or (acesso == 'private' and de_quem == classe)
                            or (acesso == 'protected' and _e_ou_deriva(raiz, de_quem, classe))):
                livre = True
        if not livre:
            classes = sorted({c for c, _ in todos})
            achados.append(('ERRO', caminho, linha_de(limpo, pos),
                            f'{nome}() só existe {todos[0][1][0]} em {", ".join(classes)} e é chamado de fora ({de_quem or "fora de classe"}): o PC para com C2248; torne público ou chame por um método público'))


# C2248 em campo do motor (10/11/2026: o build do PC parou em `Body->bOverrideMaxDepenetrationVelocity = true`, privado no FBodyInstance
# da 5.8; o PC trocou por SetOverrideMaxDepenetrationVelocity(true), 546f1da7). Campos que a Unreal 5.8 deixa privados ou protegidos e que
# o código não pode ler nem atribuir por obj.Campo ou obj->Campo: (campo, classe, o acesso público, nível). O tipo do objeto decide (veja
# conferir_campos_do_motor); "AVISO" marca os nomes comuns também em structs nossas (Owner, Role, bVisible, StaticMesh, RootComponent).
# Confirmados pelo build do PC: os dois primeiros. Os outros vêm dos cabeçalhos públicos da 5.x (privados desde a 4.24 a 5.0). Fora da
# lista de propósito: USceneComponent::bHiddenInGame (público; o DNGround.cpp lê e compila) e FBodyInstance::bSimulatePhysics (incerto).
CAMPOS_PRIVADOS_DO_MOTOR = [
    ('bOverrideMaxDepenetrationVelocity', 'FBodyInstance', 'SetOverrideMaxDepenetrationVelocity(bool)', 'ERRO'),
    ('MaxDepenetrationVelocity', 'FBodyInstance', 'SetMaxDepenetrationVelocity(float) / GetMaxDepenetrationVelocity()', 'ERRO'),
    ('MassInKgOverride', 'FBodyInstance', 'SetMassOverride(float, bool) / GetMassOverride()', 'ERRO'),
    ('CollisionEnabled', 'FBodyInstance', 'SetCollisionEnabled(...) / GetCollisionEnabled()', 'ERRO'),
    ('CollisionResponses', 'FBodyInstance', 'SetResponseToChannel(...) / GetResponseToChannels()', 'ERRO'),
    ('ObjectType', 'FBodyInstance', 'SetObjectType(...) / GetObjectType()', 'AVISO'),
    ('RelativeLocation', 'USceneComponent', 'SetRelativeLocation(...) / GetRelativeLocation()', 'ERRO'),
    ('RelativeRotation', 'USceneComponent', 'SetRelativeRotation(...) / GetRelativeRotation()', 'ERRO'),
    ('RelativeScale3D', 'USceneComponent', 'SetRelativeScale3D(...) / GetRelativeScale3D()', 'ERRO'),
    ('bVisible', 'USceneComponent', 'SetVisibility(bool) / IsVisible()', 'AVISO'),
    ('AttachParent', 'USceneComponent', 'GetAttachParent() / AttachToComponent(...)', 'ERRO'),
    ('bGenerateOverlapEvents', 'UPrimitiveComponent', 'SetGenerateOverlapEvents(bool) / GetGenerateOverlapEvents()', 'ERRO'),
    ('StaticMesh', 'UStaticMeshComponent', 'SetStaticMesh(...) / GetStaticMesh()', 'AVISO'),
    ('bHidden', 'AActor', 'SetActorHiddenInGame(bool) / IsHidden()', 'ERRO'),
    ('bCanBeDamaged', 'AActor', 'SetCanBeDamaged(bool) / CanBeDamaged()', 'ERRO'),
    ('bReplicates', 'AActor', 'SetReplicates(bool) / GetIsReplicated()', 'ERRO'),
    ('RemoteRole', 'AActor', 'SetRemoteRoleForBackwardsCompat(...) / GetRemoteRole()', 'ERRO'),
    ('Role', 'AActor', 'GetLocalRole()', 'AVISO'),
    ('Owner', 'AActor', 'SetOwner(...) / GetOwner()', 'AVISO'),
    ('RootComponent', 'AActor', 'SetRootComponent(...) / GetRootComponent() (de dentro do ator, sem obj->, pode)', 'AVISO'),
]


def _tipo_de(limpo, quem, pos):
    """O tipo da última declaração de `quem` antes de pos (Tipo* quem, const Tipo& quem, TObjectPtr<Tipo> quem, auto* quem = Cast<Tipo>)."""
    if quem == 'BodyInstance':
        return 'FBodyInstance'  # o membro público do UPrimitiveComponent
    antes = limpo[:pos]
    tipos = re.findall(r'\b([A-Z]\w+)\s*(?:>\s*)?[\*&]*\s+' + re.escape(quem) + r'\s*[=;,):\[{]', antes)
    cast = re.findall(r'\b' + re.escape(quem) + r'\s*=\s*(?:Cast|CastChecked|NewObject|CreateDefaultSubobject)\s*<\s*([A-Z]\w+)', antes)
    achado = (tipos + cast)
    return achado[-1] if achado else None


def _tipo_serve(tipo, classe):
    """O tipo do objeto pode ser a classe do motor dona do campo (ou filha dela)?"""
    if classe == 'FBodyInstance':
        return tipo == 'FBodyInstance'
    if classe == 'AActor':
        return tipo.startswith('A') and tipo[1:2].isupper()
    return tipo.startswith('U') and tipo.endswith('Component')  # USceneComponent, UPrimitiveComponent, UStaticMeshComponent e filhas


def conferir_campos_do_motor(caminho, limpo, achados):
    """
    obj.Campo ou obj->Campo (sem chamar) com um campo privado ou protegido do motor: o PC para com C2248. this->Campo não conta. Pelo tipo
    declarado do objeto no arquivo: struct nossa com campo de mesmo nome (FDNReplaySnap::bHidden, linhas de CSV com Role) não conta; sem
    tipo achado, o campo inconfundível vira AVISO e o de nome comum não aparece.
    """
    for campo, classe, setter, nivel in CAMPOS_PRIVADOS_DO_MOTOR:
        for m in re.finditer(r'(\w+)\s*(?:\.|->)\s*' + re.escape(campo) + r'\b(?!\s*\()', limpo):
            quem = m.group(1)
            if quem == 'this':
                continue
            tipo = _tipo_de(limpo, quem, m.start())
            if tipo is None:
                if nivel != 'ERRO':
                    continue
                n = 'AVISO'
            elif _tipo_serve(tipo, classe):
                n = 'ERRO'
            else:
                continue
            achados.append((n, caminho, linha_de(limpo, m.start()),
                            f'{quem}.{campo}: {classe}::{campo} não é público na Unreal 5.8 (C2248); use {setter}'))


# ---- as seis quebras do código de 10/11/2026 no PC (commit 84324aa9) ----

def sem_strings(limpo):
    """O texto sem o conteúdo das strings e dos caracteres (para contar chaves)."""
    # mesmo tamanho (as posições continuam valendo para linha_de)
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])\'', lambda m: '"' + ' ' * (len(m.group(0)) - 2) + '"', limpo)


_TIPOS_DO_REPO = {}


def tipos_do_repositorio(raiz):
    """{tipo F/E/U/A do repositório: cabeçalho onde é definido (class/struct/enum com corpo)}."""
    if raiz in _TIPOS_DO_REPO:
        return _TIPOS_DO_REPO[raiz]
    tipos = {}
    # só o código do jogo e dos plugins (Tools/ tem cópias de estudo dos mesmos tipos, como o veiculo-teste)
    pastas = [os.path.join(raiz, d) for d in ('Source', 'Plugins') if os.path.isdir(os.path.join(raiz, d))]
    for pasta, _, nomes in (t for t in andar(raiz) if any((t[0] + os.sep).startswith(base + os.sep) for base in pastas)):
        for nome in nomes:
            if nome.endswith('.h'):
                caminho = os.path.join(pasta, nome)
                limpo = sem_comentarios(ler(caminho))
                for m in re.finditer(r'\b(?:class|struct|enum\s+class|enum)\s+(?:\w+_API\s+)?([FEUA][A-Z]\w+)\b[^;{()]*\{', limpo):
                    tipos.setdefault(m.group(1), os.path.abspath(caminho))
    _TIPOS_DO_REPO[raiz] = tipos
    return tipos


# numa passada só: o // que cita Data/*.csv não abre comentário de bloco, nem o // de dentro de uma string
COMENTARIO = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/')
_INCLUDES_DIRETOS = {}
_PASTAS_DE_SOURCE = {}


def includes_diretos(caminho, raiz):
    """Os cabeçalhos do repositório que o arquivo inclui direto (com cache: o --todos pergunta milhares de vezes)."""
    chave = os.path.abspath(caminho)
    if chave in _INCLUDES_DIRETOS:
        return _INCLUDES_DIRETOS[chave]
    if raiz not in _PASTAS_DE_SOURCE:
        # a pasta de cada módulo (do jogo e dos plugins) e as de dentro dela, menos Private: a Unreal põe Public/ no caminho de include, e o
        # Build.cs de cada um pode acrescentar outra (Nucleo/, Rules/, include/)
        modulos = [pasta for pasta, _, nomes in andar(raiz) if any(n.endswith('.Build.cs') for n in nomes)]
        extras = [os.path.join(m, sub) for m in modulos for sub in sorted(os.listdir(m)) if sub != 'Private' and os.path.isdir(os.path.join(m, sub))]
        _PASTAS_DE_SOURCE[raiz] = modulos + extras
    achados = []
    try:
        # o texto cru, sem os comentários de bloco e de linha (o sem_comentarios também apaga as strings, e o caminho do include é uma)
        texto = ler(caminho)
        texto = COMENTARIO.sub('', texto)
    except OSError:
        texto = ''
    for inc in re.findall(r'^\s*#\s*include\s*"([^"]+)"', texto, re.M):
        for base in [os.path.dirname(caminho)] + _PASTAS_DE_SOURCE[raiz]:
            alvo = os.path.abspath(os.path.join(base, inc))
            if os.path.exists(alvo):
                achados.append(alvo)
                break
    _INCLUDES_DIRETOS[chave] = achados
    return achados


def includes_fechados(caminho, raiz, visto=None):
    """Os cabeçalhos do repositório que o arquivo alcança pelos #include, ele e os que eles incluem."""
    visto = visto if visto is not None else set()
    for alvo in includes_diretos(caminho, raiz):
        if alvo not in visto:
            visto.add(alvo)
            includes_fechados(alvo, raiz, visto)
    return visto


def conferir_tipos_incluidos(caminho, limpo, raiz, achados):
    """C2079/C4430: o cabeçalho usa por valor um F/E do repositório (membro, parâmetro por valor, TArray<FDN...>) sem incluir quem o
    define (DNRaceGameMode.h com FDNBodyworkSettings e FDNDamageConfig, 10/11/2026). Com declaração adiantada só ponteiro e referência
    servem; o membro por valor pede o cabeçalho."""
    if not os.path.isdir(os.path.join(raiz, 'Source')):
        return
    tipos = tipos_do_repositorio(raiz)
    eu = os.path.abspath(caminho)
    alcanca = includes_fechados(eu, raiz) | {eu}
    for m in re.finditer(r'^\s*(?:UPROPERTY\([^)]*\)\s*)?(?:const\s+)?(?:T(?:Array|Optional|Map|Set)\s*<\s*)?([FE][A-Z]\w+)\s*>?\s+\w+\s*(?:=[^;]*|\{[^;]*\})?;',
                         limpo, re.M):
        tipo = m.group(1)
        onde = tipos.get(tipo)
        # a cópia de teste em Tools/ traz o próprio header com o mesmo nome (veiculo-teste/DNDentParams.h)
        if onde and any(tipo in tipos_definidos(a) for a in alcanca):        # o de mesmo nome que está ao alcance (aninhado noutra classe)
            continue
        if onde and re.search(rf'\benum\s+class\s+{tipo}\s*:\s*\w+\s*;', limpo):        # enum declarado com o tipo de base: já tem tamanho
            continue
        if onde and onde not in alcanca and os.path.basename(onde) not in {os.path.basename(a) for a in alcanca}:
            achados.append(('ERRO', caminho, linha_de(limpo, m.start(1)),
                            f'{tipo} é usado por valor e vem de {os.path.relpath(onde, raiz)}, que este arquivo não inclui (nem por outro include): #include "{caminho_de_include(onde, raiz)}"'))


# usos no .cpp que pedem o tipo inteiro (a declaração adiantada não basta): Tipo::Algo, os modelos que instanciam ou convertem
# (Cast<T>, NewObject<T>, SpawnActor<T>, GetSubsystem<T>...), a construção Tipo(...) / Tipo{...} e a variável local por valor
USO_COMPLETO_NO_CPP = re.compile(
    r'\b([FEUA][A-Z]\w+)\s*::'
    r'|\b(?:Cast|CastChecked|ExactCast|NewObject|SpawnActor|SpawnActorDeferred|GetSubsystem|GetGameInstanceSubsystem|'
    r'GetWorldSubsystem|GetLocalPlayerSubsystem|FindComponentByClass|GetComponentByClass|CreateDefaultSubobject|IsA|'
    r'GetComponents|MakeShared|MakeUnique|TSubclassOf)\s*<\s*([FEUA][A-Z]\w+)\s*>'
    r'|^\s*(?:const\s+)?([FE][A-Z]\w+)\s+\w+\s*(?:=|\(|\{|;)'
    r'|[=(,]\s*([FE][A-Z]\w+)\s*[({]', re.M)


_DEFINIDOS = {}


def tipos_definidos(caminho):
    """Os tipos F/E/U/A DN com corpo definidos no arquivo (a cópia de estudo em Tools/ define os seus)."""
    if caminho not in _DEFINIDOS:
        try:
            limpo = sem_comentarios(ler(caminho))
        except OSError:
            limpo = ''
        _DEFINIDOS[caminho] = set(re.findall(r'\b(?:class|struct|enum\s+class|enum)\s+(?:\w+_API\s+)?([FEUA][A-Z]\w+)\b[^;{()]*\{', limpo))
    return _DEFINIDOS[caminho]


def conferir_tipos_no_cpp(caminho, limpo, raiz, achados):
    """C2653/C3861/C2027: o .cpp usa por inteiro um tipo do repositório (Tipo::Funcao, Cast<Tipo>, Tipo x = ...) sem alcançar o cabeçalho
    que o define, nem direto nem por outro include (10/11/2026: o DNVehicleTestGameMode.cpp chamava FDNTrafficApproval::FirstApproved
    sem o DNTrafficApproval.h; o PC parou em b44215c3). Um aviso por tipo."""
    if not os.path.isdir(os.path.join(raiz, 'Source')):
        return
    tipos = tipos_do_repositorio(raiz)
    eu = os.path.abspath(caminho)
    alcanca = includes_fechados(eu, raiz) | {eu}
    nomes = {os.path.basename(a) for a in alcanca}
    # o tipo definido no próprio .cpp (struct local, spec) não precisa de cabeçalho
    locais = set(re.findall(r'\b(?:class|struct|enum\s+class|enum)\s+(?:\w+_API\s+)?([FEUA][A-Z]\w+)\b[^;{()]*\{', limpo))
    locais |= set(re.findall(r'\bBEGIN_DEFINE_SPEC\s*\(\s*(\w+)', limpo))
    vistos = set()
    for m in USO_COMPLETO_NO_CPP.finditer(limpo):
        tipo = next(g for g in m.groups() if g)
        if tipo in vistos or tipo in locais:
            continue
        onde = tipos.get(tipo)
        if onde and onde not in alcanca and os.path.basename(onde) not in nomes and not any(tipo in tipos_definidos(a) for a in alcanca):
            vistos.add(tipo)
            inc = caminho_de_include(onde, raiz)
            achados.append(('ERRO', caminho, linha_de(limpo, m.start()),
                            f'{tipo} é usado aqui por inteiro e vem de {os.path.relpath(onde, raiz)}, que este .cpp não inclui (nem por outro include): #include "{inc}"'))


_NOMES_DO_NUCLEO = {}


def nomes_do_nucleo(raiz):
    """{nome de tipo ou constante do núcleo: cabeçalho de Nucleo/ que o define}."""
    if raiz in _NOMES_DO_NUCLEO:
        return _NOMES_DO_NUCLEO[raiz]
    nomes = {}
    source = os.path.join(raiz, 'Source')
    for modulo in sorted(os.listdir(source)) if os.path.isdir(source) else []:
        pasta = os.path.join(source, modulo, 'Nucleo')
        for nome in sorted(os.listdir(pasta)) if os.path.isdir(pasta) else []:
            if not nome.endswith('.h'):
                continue
            caminho = os.path.abspath(os.path.join(pasta, nome))
            limpo = sem_comentarios(ler(caminho))
            for m in re.finditer(r'\b(?:struct|class|enum\s+class)\s+(\w+)\s*(?:\{|:)|\bconstexpr\s+\w+\s+(\w+)\s*=|\busing\s+(\w+)\s*=', limpo):
                tipo = next(g for g in m.groups() if g)
                nomes.setdefault(tipo, caminho)
    _NOMES_DO_NUCLEO[raiz] = nomes
    return nomes


def conferir_nucleo_incluido(caminho, limpo, raiz, achados):
    """C2039/C2061: a ponte usa PDS::Regras::Tipo sem alcançar o cabeçalho do núcleo que o define (08/12/2026: o
    PDSDiretorDaFase.h guardava um PDS::Regras::FEfeitoDoDia sem incluir o PDSDesafioDoDia.h). Um aviso por nome."""
    if not os.path.isdir(os.path.join(raiz, 'Source')) or os.sep + 'Nucleo' + os.sep in os.path.abspath(caminho):
        return
    nomes = nomes_do_nucleo(raiz)
    eu = os.path.abspath(caminho)
    alcanca = includes_fechados(eu, raiz) | {eu}
    vistos = set()
    for m in re.finditer(r'\bPDS::Regras::(\w+)', limpo):
        nome = m.group(1)
        onde = nomes.get(nome)
        if nome in vistos or not onde or onde in alcanca:
            continue
        vistos.add(nome)
        achados.append(('ERRO', caminho, linha_de(limpo, m.start(1)),
                        f'PDS::Regras::{nome} vem de {os.path.relpath(onde, raiz)}, que este arquivo não inclui (nem por outro include): #include "{os.path.basename(onde)}"'))


def conferir_spec_nome(caminho, limpo, raiz, achados):
    """C2011/C2371: BEGIN_DEFINE_SPEC(Nome, ...) com o nome de um struct ou classe do repositório (FDNCrossTrafficSpec era o spec e o
    struct de dados, 10/11/2026)."""
    tipos = tipos_do_repositorio(raiz)
    for m in re.finditer(r'\b(?:BEGIN_DEFINE_SPEC|DEFINE_SPEC|IMPLEMENT_SIMPLE_AUTOMATION_TEST|IMPLEMENT_COMPLEX_AUTOMATION_TEST)\s*\(\s*(\w+)', limpo):
        if m.group(1) in tipos:
            achados.append(('ERRO', caminho, linha_de(limpo, m.start(1)),
                            f'o teste {m.group(1)} tem o nome do tipo definido em {os.path.relpath(tipos[m.group(1)], raiz)}: o PC para com redefinição; ponha outro nome no spec (por exemplo {m.group(1)[:-4] if m.group(1).endswith("Spec") else m.group(1)}AutoSpec)'))


def conferir_chaves(caminho, limpo, achados):
    # (recebe o texto CRU do arquivo, não o sem_comentarios)
    """Sobra de merge (10/11/2026, DNWhoIsAheadSubsystem.cpp: o fim antigo de uma função ficou depois do fechamento dela): a chave que
    fecha sem abrir, o arquivo que termina com chave aberta, e um "return" fora de qualquer bloco de função."""
    # do texto cru, nesta ordem e com o mesmo tamanho: a string crua R"(...)" (o JSON de exemplo dos specs leva chaves), os comentários
    # e as strings comuns (o sem_comentarios não conhece a string crua e a deixava pela metade)
    branco = lambda m: re.sub(r'[^\n]', ' ', m.group(0))
    texto = re.sub(r'R"([^(\s]*)\((?:.|\n)*?\)\1"', branco, limpo)
    texto = COMENTARIO.sub(lambda m: m.group(0) if m.group(0)[0] == '"' else branco(m), texto)
    texto = sem_strings(texto)
    nivel = 0
    for i, c in enumerate(texto):
        if c == '{':
            nivel += 1
        elif c == '}':
            nivel -= 1
            if nivel < 0:
                achados.append(('ERRO', caminho, linha_de(limpo, i), 'chave "}" fechando sem abrir: sobra de merge ou de edição (o PC para com C2059)'))
                return
    if nivel > 0:
        achados.append(('ERRO', caminho, linha_de(limpo, len(limpo) - 1), f'{nivel} chave(s) "{{" sem fechar no fim do arquivo'))


# API que não existe na Unreal 5.8: o PC para no build (DNCountdown.spec.cpp, 10/11/2026: TNumericLimits<float>::QuietNaN),
# ou que compila e escreve errado na tela (PDSTelaDaLuta.cpp, 25/12/2026: "PáTIO DO TEMPLO")
APIS_INEXISTENTES = [
    (re.compile(r'\bTNumericLimits\s*<[^;>]*>\s*::\s*(QuietNaN|SignalingNaN|Infinity|NaN)\b'),
     'TNumericLimits::{0} não existe na Unreal 5.8 (só Min, Max e Lowest); use std::numeric_limits<float>::quiet_NaN() ou '
     'infinity() com #include <limits>'),
    (re.compile(r'\bSetText\s*\(\s*(PDSTextoDaTela)\s*\('),
     'devolve FString e o SetText pede FText: use FText::FromString(PDSTextoDaTela(...))'),
    (re.compile(r'\bToString\s*\(\s*\)\s*\.\s*(ToUpper)\b'),
     'FString::{0} não muda letra com acento ("Pátio" vira "PáTIO" na tela); use FText::{0} antes do ToString()'),
]


def conferir_apis_inexistentes(caminho, limpo, achados):
    """Chamada a uma API que a Unreal 5.8 não tem (APIS_INEXISTENTES): erro de compilação no PC."""
    for padrao, msg in APIS_INEXISTENTES:
        for m in padrao.finditer(limpo):
            achados.append(('ERRO', caminho, linha_de(limpo, m.start()), msg.format(m.group(1))))


def conferir_strong_ptr(caminho, limpo, achados):
    """C2440: TStrongObjectPtr<T> X = expressão; o construtor do ponteiro cru é explicit (DNDataTrellis.spec.cpp, 10/11/2026). Inicialize
    com X(expr) ou guarde em T*."""
    for m in re.finditer(r'\bTStrongObjectPtr\s*<[^;=]+>\s+(\w+)\s*=\s*([^;]+);', limpo):
        rhs = m.group(2).strip()
        if rhs.startswith(('TStrongObjectPtr', 'MoveTemp', 'nullptr')) or re.fullmatch(r'\w+', rhs):
            continue
        achados.append(('ERRO', caminho, linha_de(limpo, m.start()),
                        f'TStrongObjectPtr {m.group(1)} = ...: o construtor a partir do ponteiro é explicit (C2440); use {m.group(1)}({rhs[:40]}) ou um ponteiro cru'))


# a declaração de local para o C4456: no começo da linha (ou depois de "for ("), com o tipo escrito e "=", "(" ou "{" (o FVector2f C(...)
# de fora do caso de 10/11) ou ":" (do for de intervalo);
# mais estrita que a DECL_LOCAL, porque aqui o nome não precisa casar com um membro e o falso alarme custa mais
DECL_C4456 = re.compile(r'(?:^[ \t]*|\bfor\s*\(\s*)(?:const\s+)?(?:auto|bool|int8|int16|int32|int64|uint8|uint16|uint32|uint64|float|double|'
                        r'[FTUAE][A-Z]\w*(?:\s*<[^;(){}=]*>)?)\s*[*&]?\s+(\w+)\s*(?:=(?!=)|:(?!:)|\(|\{)', re.M)


def conferir_local_repetida(caminho, limpo, achados):
    """C4456 (o Unreal trata como erro): variável local declarada num bloco de dentro com o nome de outra local de um bloco de fora
    ainda aberto, na mesma função (SDNDriveHud.cpp, o C do laço do turbo, 10/11/2026). Corpo de lambda é função à parte."""
    texto = sem_strings(limpo)
    for m in re.finditer(r'^[\w:<>,\s\*&]*?\b\w+::~?\w+\s*\([^;{]*\)\s*(?:const\s*)?(?:override\s*)?(?::[^{;]*)?\{', texto, re.M):
        bloco = corpo_de(texto, m.end() - 1)
        if not bloco:
            continue
        corpo = texto[bloco[0]:bloco[1]]
        # o nível de chave em cada posição; os trechos de lambda ([...](...) { ... }) ficam de fora
        lambdas = []
        for lm in re.finditer(r'\[[^\[\]]*\]\s*(?:\([^)]*\))?\s*(?:mutable\s*)?(?:->\s*[\w:<>]+\s*)?\{', corpo):
            b = corpo_de(corpo, lm.end() - 1)
            if b:
                lambdas.append((lm.start(), b[1]))
        nivel = [0] * (len(corpo) + 1)
        n = 0
        for i, c in enumerate(corpo):
            if c == '{':
                n += 1
            elif c == '}':
                n -= 1
            nivel[i] = n
        abertos, antes = [], 0  # (nome, nível, posição) e até onde já se olhou
        for d in DECL_C4456.finditer(corpo):
            pos, nome = d.start(1), d.group(1)
            if any(a <= pos <= b for a, b in lambdas):
                continue
            # tira os que já saíram de escopo (o bloco deles fechou antes desta posição)
            menor = min(nivel[antes:pos], default=0)
            abertos, antes = [x for x in abertos if x[1] <= menor], pos
            for (nm, nv, p0) in abertos:
                if nm == nome and nivel[pos] > nv:
                    achados.append(('ERRO', caminho, linha_de(limpo, bloco[0] + pos),
                                    f'a variável "{nome}" repete a de um bloco de fora (linha {linha_de(limpo, bloco[0] + p0)}): o Unreal trata o C4456 como erro; troque o nome'))
                    break
            # a variável do "for (" vale só dentro do laço: o bloco dela é o de dentro
            no_for = bool(re.match(r'\bfor\s*\(', corpo[d.start():d.start(1)].lstrip()))
            abertos.append((nome, nivel[pos] + (1 if no_for else 0), pos))


# 09/12/2026 (PC-43: o "Instancia->ContarQueda()" foi escrito no CuidarDosJogadores, que não tem a variável; o conferidor
# deixou passar e a revisão achou): os nomes que a ponte usa sempre como variável local (a instância do jogo, o subsistema
# da luta, o mundo) e nunca como membro. Usado numa função que não o declara nem o recebe como parâmetro, não compila.
LOCAIS_DE_COSTUME = ('Instancia', 'Luta', 'Mundo', 'Subsistema')


def conferir_local_sem_declaracao(caminho, limpo, raiz, achados):
    indice = indice_de_classes(raiz)
    texto = sem_strings(limpo)
    for m in re.finditer(r'^[\w:<>,\s\*&]*?\b(\w+)::(~?\w+)\s*\(([^;{]*)\)\s*(?:const\s*)?(?:override\s*)?(?::[^{;]*)?\{', texto, re.M):
        classe, metodo = m.group(1), m.group(2)
        bloco = corpo_de(texto, m.end() - 1)
        if not bloco:
            continue
        corpo = texto[bloco[0]:bloco[1]]
        membros = membros_com_maes(indice, classe) if classe in indice else set()
        parametros = set(nomes_dos_parametros(m.group(3)))
        nomes = [n for n in LOCAIS_DE_COSTUME if n not in membros and n not in parametros]
        if not nomes:
            continue
        nivel = [0] * (len(corpo) + 1)
        n = 0
        for i, c in enumerate(corpo):
            if c == '{':
                n += 1
            elif c == '}':
                n -= 1
            nivel[i] = n
        for nome in nomes:
            # declarações: um tipo (ou *, &, >) e o nome seguido de =, ;, (, { ou : (o do for de intervalo). A de dentro
            # do parêntese de um if/for/while vale só no bloco que ele abre.
            escopos = []  # (posição, nível, se é da condição de um if/for/while)
            for d in re.finditer(r'[\w>\*&]\s*[\*&]?\s*\b(' + nome + r')\s*(?:=|;|\(|\{|:(?!:))', corpo):
                antes = corpo[:d.start(1)]
                abre = antes.rfind('(')
                no_controle = abre >= 0 and antes.count('(') > antes.count(')') \
                    and re.search(r'\b(?:if|for|while|switch)\s*$', antes[:abre])
                escopos.append((d.start(1), nivel[d.start(1)], bool(no_controle)))
            for uso in re.finditer(r'(?<![\w.>:])' + nome + r'\b(?!\s*::)', corpo):
                pos = uso.start()
                if any(p0 == pos for p0, _, _ in escopos):
                    continue
                valida = False
                for p0, nv, no_controle in escopos:
                    if p0 >= pos:
                        continue
                    base = nivel[p0]
                    # a comum vale até o bloco dela fechar; a do if/for/while, na condição e no bloco que ele abre
                    subiu, ok = False, True
                    for v in nivel[p0:pos + 1]:
                        if v < base or (no_controle and subiu and v == base):
                            ok = False
                            break
                        subiu = subiu or v > base
                    if ok:
                        valida = True
                        break
                if not valida:
                    achados.append(('ERRO', caminho, linha_de(limpo, bloco[0] + pos),
                                    f'"{nome}" é usada em {classe}::{metodo} fora do bloco onde foi declarada (ou sem declaração nem parâmetro)'))
                    break

def conferir_simbolos_de_modulo(caminho, limpo, modulo, achados):
    """LNK2019: símbolo do motor de um módulo que não está no Build.cs (IPlatformInputDeviceMapper sem o ApplicationCore, 10/11/2026)."""
    if not modulo:
        return
    nome_mod, deps = modulo
    for simbolo, mod in MODULO_DO_SIMBOLO.items():
        m = re.search(r'\b' + re.escape(simbolo) + r'\b', limpo)
        if m and mod not in deps and mod != nome_mod and not ('Engine' in deps and mod in VEM_COM_ENGINE):
            achados.append(('ERRO', caminho, linha_de(limpo, m.start()),
                            f'{simbolo} é do módulo {mod}, que não está no {nome_mod}.Build.cs (o PC para no LNK2019)'))


# Chave do FJsonObject::Values usada como FString direto: no UE 5.8 a chave do mapa não é mais FString, e `auto` a deixa no tipo
# novo. Caso real (11/12/2026, AoEBridgeActor.cpp:1916, escrito na nuvem e revisado duas vezes sem pegar): `for (const auto& Par :
# (*GruposWeb)->Values) ... Sons.Add(Par.Key, ...)` deu C2665 ("nenhuma função sobrecarregada pode converter todos os tipos de
# argumento") no PC. Os laços com `const TPair<FString, TSharedPtr<FJsonValue>>&` compilam (o par converte); com `auto`, escreva
# `FString(X.Key)` ou `const FString Chave(X.Key)`.
LACO_VALUES = re.compile(r'for\s*\(\s*(?:const\s+)?auto\s*&\s*(\w+)\s*:\s*[^;{}]*?\bValues\s*\)')


def conferir_chave_json(caminho, limpo, achados):
    for m in LACO_VALUES.finditer(limpo):
        nome = m.group(1)
        fim = m.end()
        resto = limpo[fim:].lstrip()
        if resto.startswith('{'):
            bloco = corpo_de(limpo, fim)
            corpo = limpo[bloco[0]:bloco[1]] if bloco else ''
            base = bloco[0] if bloco else fim
        else:
            ponto = limpo.find(';', fim)
            corpo = limpo[fim:ponto + 1 if ponto >= 0 else len(limpo)]
            base = fim
        for k in re.finditer(rf'(?<![\w.]){nome}\.Key\b', corpo):
            antes = corpo[max(0, k.start() - 40):k.start()]
            if re.search(r'FString\s*(?:\w+\s*)?[({]\s*$', antes):   # FString(X.Key) ou const FString Nome(X.Key): certo
                continue
            if re.search(r'\b(?:Add|Emplace|FindOrAdd|FindRef|Find|Contains|Remove)\s*\(\s*$', antes):
                achados.append(('ERRO', caminho, linha_de(limpo, base + k.start()),
                                f'"{nome}.Key" de um laço `auto` sobre FJsonObject::Values como chave de mapa: no UE 5.8 a chave não é FString (C2665 no PC, 11/12); escreva FString({nome}.Key)'))
            else:
                achados.append(('NOTA', caminho, linha_de(limpo, base + k.start()),
                                f'"{nome}.Key" de um laço `auto` sobre FJsonObject::Values: no UE 5.8 não é FString; se o destino espera FString (ou %s com *), converta com FString({nome}.Key)'))


def conferir_includes(caminho, texto, modulo_pasta, modulo, achados):
    if not modulo_pasta:
        return
    nome_mod, deps = modulo
    subpastas = {d for d in os.listdir(modulo_pasta) if os.path.isdir(os.path.join(modulo_pasta, d))}
    for m in re.finditer(r'^\s*#\s*include\s*"([^"]+)"', texto, re.M):
        inc = m.group(1)
        if inc.endswith('.generated.h'):
            continue
        local = [os.path.join(os.path.dirname(caminho), inc), os.path.join(modulo_pasta, inc),
                 os.path.join(modulo_pasta, 'Public', inc), os.path.join(modulo_pasta, 'Private', inc)]
        primeiro = inc.split('/')[0]
        do_projeto = primeiro in subpastas or os.path.basename(inc).startswith(nome_mod[:2])
        if any(os.path.exists(c) for c in local):
            continue
        if do_projeto and '/' in inc and primeiro in subpastas:
            achados.append(('ERRO', caminho, linha_de(texto, m.start()), f'#include "{inc}" não existe em {os.path.relpath(modulo_pasta)}'))
            continue
        for padrao, mod in MODULO_DO_INCLUDE:
            if re.search(padrao, inc):
                if mod not in deps and mod != nome_mod and not ('Engine' in deps and mod in VEM_COM_ENGINE):
                    achados.append(('ERRO', caminho, linha_de(texto, m.start()), f'#include "{inc}" é do módulo {mod}, que não está no {nome_mod}.Build.cs'))
                break


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--base', default='HEAD', help='compara com esta referência (padrão HEAD)')
    ap.add_argument('--todos', action='store_true', help='confere todo o C++ do repositório')
    ap.add_argument('arquivos', nargs='*', help='arquivos específicos (.h/.cpp)')
    a = ap.parse_args()
    raiz = os.getcwd()
    modulos = achar_modulos(raiz)
    if not modulos:
        print('Nenhum *.Build.cs neste repositório: nada a conferir.')
        return 0
    arquivos = a.arquivos or (todos_os_arquivos(raiz) if a.todos else arquivos_mudados(a.base))
    if not arquivos:
        print(f'Nenhum .h ou .cpp mudou desde {a.base}.')
        return 0
    achados, mudou_cabecalho, mudou_reflexao = [], [], False
    repo = raiz
    for caminho in arquivos:
        raiz = projeto_do_arquivo(caminho, repo)
        texto = ler(caminho)
        limpo = sem_comentarios(texto)
        pasta = modulo_do_arquivo(caminho, modulos)
        modulo = modulos.get(pasta)
        conferir_chaves(caminho, texto, achados)
        conferir_strong_ptr(caminho, limpo, achados)
        conferir_apis_inexistentes(caminho, limpo, achados)
        conferir_spec_nome(caminho, limpo, raiz, achados)
        conferir_simbolos_de_modulo(caminho, limpo, modulo, achados)
        if caminho.endswith('.h'):
            conferir_tipos_incluidos(caminho, limpo, raiz, achados)
            conferir_tipos_declarados(caminho, limpo, raiz, achados)
            conferir_nucleo_incluido(caminho, limpo, raiz, achados)
            conferir_cabecalho(caminho, texto, limpo, modulo, achados)
            conferir_fraco_incompleto(caminho, limpo, achados)
            mudou_cabecalho.append(caminho)
            if REFLEXAO.search(limpo) or re.search(r'\bU(PROPERTY|FUNCTION)\s*\(', limpo):
                mudou_reflexao = True
        else:
            conferir_cpp(caminho, limpo, raiz, achados)
            conferir_sombra(caminho, limpo, raiz, achados)
            conferir_sombra_local(caminho, limpo, achados)
            conferir_lambdas(caminho, limpo, raiz, achados)
            conferir_mundo_incluido(caminho, texto, limpo, achados)
            conferir_malha_incluida(caminho, texto, limpo, raiz, achados)
            conferir_tipos_do_motor_incluidos(caminho, texto, limpo, raiz, achados)
            conferir_acesso(caminho, limpo, raiz, achados)
            conferir_metodo_no_iterador(caminho, limpo, raiz, achados)
            conferir_local_repetida(caminho, limpo, achados)
            conferir_local_sem_declaracao(caminho, limpo, raiz, achados)
            conferir_tipos_no_cpp(caminho, limpo, raiz, achados)
            conferir_nucleo_incluido(caminho, limpo, raiz, achados)
            conferir_chave_json(caminho, limpo, achados)
        conferir_campos_do_motor(caminho, limpo, achados)
        conferir_includes(caminho, texto, pasta, modulo, achados)
    ordem = {'ERRO': 0, 'AVISO': 1, 'NOTA': 2}
    for nivel, caminho, linha, msg in sorted(achados, key=lambda x: (ordem[x[0]], x[1], x[2])):
        print(f'{nivel:5} {caminho}:{linha}  {msg}')
    erros = sum(1 for x in achados if x[0] == 'ERRO')
    print(f'\n{len(arquivos)} arquivo(s) conferido(s): {erros} erro(s), {sum(1 for x in achados if x[0] == "AVISO")} aviso(s).')
    if not a.todos:
        if mudou_reflexao:
            print('Para o PC: mudou cabeçalho com UCLASS/UPROPERTY/UFUNCTION. Feche o editor e compile pelo script do projeto (Live Coding não troca o layout da classe).')
        elif mudou_cabecalho:
            print('Para o PC: mudou cabeçalho sem reflexão. Compile pelo script do projeto; Live Coding pode não pegar.')
        else:
            print('Para o PC: só corpo de função em .cpp. Com o editor aberto, o Live Coding (Ctrl+Alt+F11) basta.')
    return 1 if erros else 0


if __name__ == '__main__':
    sys.exit(main())

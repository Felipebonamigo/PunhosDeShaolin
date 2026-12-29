# PUNHOS DE SHAOLIN — põe no jogo quem o Tools/blender/vestir.py vestiu: os dois monges (com a pele e os olhos deles) e o clã
# encapuzado (a Sombra, a Garra de lâminas nos punhos, o Bruto de couraça e o Mestre), cada um com o seu corpo e as suas cores.
# Antes:
#   UnrealEditor.exe PunhosDeShaolin.uproject "-ExecCmds=py <caminho completo>/Tools/tirar-monges.py"  →  Art/Long e Art/Shen
#   blender -b --factory-startup -t 5 -P Tools/blender/vestir.py -- quem=long                          →  Art/Long/Traje
#   blender -b --factory-startup -t 5 -P Tools/blender/vestir.py -- quem=sombra tamanho=1024           →  Art/Sombra/Traje
#   (e o mesmo com quem=shen; e, a 1024, quem=garra, quem=bruto e quem=mestre)
# Depois do montar-pc08.py, dentro do editor, sem janela:
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-trajes.py
# Pode rodar de novo: refaz tudo por cima. Veste quem estiver pronto em Art; o outro segue como estava. Com -Quem=Long,Shen na
# linha de comando, só esses. Cria em Content/PunhosDeShaolin:
#   Personagens/Long/    SK_Long, os mapas do pano e da pele e as cores (MI_Long_*); e o mesmo em Shen/
#   Personagens/Sombra/  SK_Sombra, os mapas do pano e as cores (MI_Sombra_*); e o mesmo em Garra/, Bruto/ e MestreSombra/
#   Personagens/         T_Trama, o relevo dos fios, e SP_Pele, a luz que entra na pele
#   Efeitos/             M_Traje (qualquer pano com mapa, na cor do jogador), M_Pintado (o corpo que veio do desenho), M_Pele e M_Olho
# As malhas usam o esqueleto do Manny, com cada junta no lugar das do corpo vestido: toda animação do jogo serve nelas. O rosto
# dos monges ainda não se mexe: o MetaHuman montado, com expressão, espera a conta da Epic (cartão PC-02).
import array
import math
import re
import sys

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
from tintas_dos_trajes import BORDAS, FIO, LISAS, LUZES, METAL, POEIRA, QUANTA_POEIRA, SUJEIRA, TINTAS

PERSONAGENS = "/Game/PunhosDeShaolin/Personagens"
MATERIAL, AMOSTRA = unreal.MaterialProperty, unreal.MaterialSamplerType
manny = carregar("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple")
esqueleto = manny.get_editor_property("skeleton")
# quem se veste e o traje dele no tintas_dos_trajes.py; o corpo de cada um é o BP_<quem>
TRAJES = {"Long": "longTemplo", "Shen": "shenMontanha", "Sombra": "sombra", "Garra": "garra", "Bruto": "bruto", "MestreSombra": "mestreSombra", "Arqueiro": "arqueiro",
          "GraoPresa": "graoPresa", "Gigante": "gigante", "Feiticeiro": "feiticeiro", "GuardaDaTorre": "guardaDaTorre", "AlmaPresa": "almaPresa"}
SO_ESTES = re.search(r"-quem=([\w,]+)", unreal.SystemLibrary.get_command_line(), re.I)
SO_TINTA = "-sotinta" in unreal.SystemLibrary.get_command_line().lower()        # refaz as cores e veste as malhas que já estão prontas
FICHAS = {}
for quem in TRAJES:
    if SO_ESTES and quem.lower() not in SO_ESTES.group(1).lower().split(","):
        continue
    arquivo = RAIZ + "Art/%s/Traje/SK_%s.json" % (quem, quem)
    if not os.path.exists(arquivo):
        unreal.log_warning("[TRAJES] %s: não há %s; segue como está" % (quem, arquivo))
        continue
    FICHAS[quem] = json.load(open(arquivo, encoding="utf-8"))
    if not FICHAS[quem]["esqueleto"]:
        raise RuntimeError("a malha do %s é a do ensaio (corpo=prova): rodar o vestir.py com ele exportado" % quem)
if not FICHAS:
    raise RuntimeError("ninguém para vestir: rodar antes o Tools/blender/vestir.py")

# ── 1. As texturas ────────────────────────────────────────────────────────────────────────────────


def textura(quem, nome, tipo, pasta=None):
    """tipo: a cor (sRGB), um mapa de números (cada canal uma coisa) ou o relevo, que o Blender escreve com o verde ao contrário."""
    t = importar("Art/%s/Traje/%s.png" % (quem, nome), pasta or PERSONAGENS + "/" + quem, nome)
    T = unreal.TextureCompressionSettings
    como = {"cor": dict(compression_settings=T.TC_BC7, srgb=True), "numeros": dict(compression_settings=T.TC_MASKS, srgb=False),
            "relevo": dict(compression_settings=T.TC_NORMALMAP, srgb=False, flip_green_channel=True)}[tipo]
    por_campos(t, virtual_texture_streaming=False, **como)
    biblioteca.save_loaded_asset(t)
    return t


# o corpo que veio do desenho (Tools/blender/vestir-gente.py) traz a pintura pronta, em vez dos mapas do pano
DA_PINTURA = {"Corpo", "Luvas"}                 # o resto, como as lâminas da Garra, segue com a tinta dele
PINTADOS = {quem: {"Cor": textura(quem, "T_%s_Cor" % quem, "cor"), "Relevo": textura(quem, "T_%s_Relevo" % quem, "relevo")} for quem in FICHAS if FICHAS[quem].get("pintado")}
DO_PANO = {quem: {"Mapas": textura(quem, "T_Traje_Mapas", "numeros"), "Relevo": textura(quem, "T_Traje_Relevo", "relevo")} for quem in FICHAS
           if quem not in PINTADOS or DA_PINTURA < {p["nome"] for p in FICHAS[quem]["partes"]}}
trama = textura(next(iter(DO_PANO)), "T_Trama", "relevo", PERSONAGENS) if DO_PANO else None
PELES = {(quem, parte): (textura(quem, t, "cor"), textura(quem, t + "_Relevo", "relevo"))
         for quem in FICHAS if quem in ("Long", "Shen") for parte, t in (("PeleDoRosto", "T_%s_Rosto" % quem), ("PeleDoCorpo", "T_%s_Corpo" % quem))}

# ── 2. Os materiais ───────────────────────────────────────────────────────────────────────────────


def amostra(m, nome, textura_, tipo, y, lugar=None):
    e = no(m, unreal.MaterialExpressionTextureSampleParameter2D, -900, y, parameter_name=nome, texture=textura_, sampler_type=getattr(AMOSTRA, "SAMPLERTYPE_" + tipo))
    if lugar and not me.connect_material_expressions(lugar, "", e, "UVs"):
        raise RuntimeError("não liguei o lugar da textura " + nome)
    return e


def numero(m, nome, valor, y):
    return no(m, unreal.MaterialExpressionScalarParameter, -900, y, parameter_name=nome, default_value=valor)


def cor(m, nome, valor, y, **mais):
    return no(m, unreal.MaterialExpressionVectorParameter, -900, y, parameter_name=nome, default_value=unreal.LinearColor(*valor), **mais)


def ligar_saidas(m, **saidas):
    for saida, expr in saidas.items():
        expr, pino = expr if isinstance(expr, tuple) else (expr, "")
        if not me.connect_material_property(expr, pino, getattr(MATERIAL, "MP_" + saida)):
            raise RuntimeError("não liguei %s do %s" % (saida, m.get_name()))


def de_traje(m):
    """O pano do vestir.py: a cor da peça, o tom e a sombra pintados no mapa, a poeira da barra e a trama dos fios. A cor do
    jogador entra como no M_Pano: vem no dado da peça e vale o tanto que a tinta pedir (DoJogador). A Borda é a luz fraca no
    contorno, para o vulto do clã se ler à noite; Metal serve às lâminas e às lamelas, e Luz, aos olhos do Mestre."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    um = next(iter(DO_PANO.values()))
    dele = amostra(m, "Mapas", um["Mapas"], "MASKS", -400)
    rugas = amostra(m, "Relevo", um["Relevo"], "NORMAL", 300)
    canto = no(m, unreal.MaterialExpressionTextureCoordinate, -1500, 600)
    voltas = no(m, unreal.MaterialExpressionScalarParameter, -1500, 700, parameter_name="VoltasDaTrama", default_value=200.0)
    repetido = conta(m, "return UV * Voltas;", DOIS, {"UV": (canto, ""), "Voltas": (voltas, "")}, 600)
    fios = amostra(m, "Trama", trama, "NORMAL", 600, repetido)
    pelo = no(m, unreal.MaterialExpressionFresnel, -900, 1000, exponent=3.0, base_reflect_fraction=0.0)
    # o contorno segue o vulto, não as rugas: com o relevo, a luz da beira virava um pontilhado de longe
    contorno = no(m, unreal.MaterialExpressionFresnel, -900, 2100, exponent=6.0, base_reflect_fraction=0.0)
    if not me.connect_material_expressions(no(m, unreal.MaterialExpressionVertexNormalWS, -1200, 2100), "", contorno, "Normal"):
        raise RuntimeError("não liguei a normal do contorno")
    jogador = cor(m, "CorDoJogador", (0, 0, 0, 0), 1100, use_custom_primitive_data=True, primitive_data_index=0)
    base = conta(m, """
float3 pano = lerp(Cor, Jogador.rgb * 0.55, Quanto * Jogador.a);
pano *= Mapas.r * 2 * (0.45 + 0.55 * Mapas.g);
pano = lerp(pano, Poeira, Mapas.b * QuantaPoeira);
return pano * (1 + Pelo * Beira);
""", TRES, {"Cor": (cor(m, "Cor", (0.3, 0.3, 0.3, 1), -700), "RGB"), "Jogador": (jogador, "RGBA"), "Quanto": (numero(m, "DoJogador", 0.0, 1300), ""),
            "Mapas": (dele, "RGB"), "Poeira": (cor(m, "Poeira", (*POEIRA, 1), 1400), "RGB"), "QuantaPoeira": (numero(m, "QuantaPoeira", QUANTA_POEIRA, 1600), ""),
            "Pelo": (numero(m, "Pelo", 1.4, 1700), ""), "Beira": (pelo, "")}, -400)
    aspero = conta(m, "return saturate(Aspereza + 0.16 * (0.5 - Mapas.r));", UM, {"Aspereza": (numero(m, "Aspereza", 0.85, 1800), ""), "Mapas": (dele, "RGB")}, 0)
    normal = conta(m, "return normalize(float3(Rugas.xy + Fios.xy * Trama, Rugas.z));", TRES, {
        "Rugas": (rugas, "RGB"), "Fios": (fios, "RGB"), "Trama": (numero(m, "ForcaDaTrama", 0.55, 1900), "")}, 400)
    luz = conta(m, "return Borda * Contorno * Mapas.g + Luz;", TRES, {
        "Borda": (cor(m, "Borda", (0, 0, 0, 1), 2000), "RGB"), "Contorno": (contorno, ""), "Mapas": (dele, "RGB"), "Luz": (cor(m, "Luz", (0, 0, 0, 1), 2200), "RGB")}, 800)
    ligar_saidas(m, BASE_COLOR=base, METALLIC=numero(m, "Metal", 0.0, 2400), ROUGHNESS=aspero, NORMAL=normal, AMBIENT_OCCLUSION=(dele, "G"), EMISSIVE_COLOR=luz)


def de_pintado(m):
    """O corpo pintado a partir do desenho: a cor (no alfa, a aspereza) e o relevo. De noite o pano escuro some: a Borda desenha o vulto, como no M_Traje, e
    a Enche devolve um pouco da pintura na sombra. O avesso da saia fica sem Borda: lá o contorno valeria no pano inteiro."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    um = next(iter(PINTADOS.values()))
    foto, rugas = amostra(m, "Cor", um["Cor"], "COLOR", -400), amostra(m, "Relevo", um["Relevo"], "NORMAL", 300)
    # com o abs, a dobra que olha para trás não acende inteira: no Fresnel comum ela contava como beira
    contorno = conta(m, "return pow(saturate(1 - abs(dot(normalize(Normal), Olho))), 6);", UM, {
        "Normal": (no(m, unreal.MaterialExpressionVertexNormalWS, -1200, 900), ""), "Olho": (no(m, unreal.MaterialExpressionCameraVectorWS, -1200, 1000), "")}, 900)
    pintada = {"Cor": (foto, "RGB"), "Clareia": (numero(m, "Clareia", 1.0, 0), "")}
    luz = conta(m, "return Borda * Contorno * saturate(Lado) + Cor * Clareia * Enche;", TRES, dict(pintada, Lado=(no(m, unreal.MaterialExpressionTwoSidedSign, -900, 1100), ""), Borda=(cor(m, "Borda", (0, 0, 0, 1), 1000), "RGB"), Contorno=(contorno, ""),
                                                                                  Enche=(numero(m, "Enche", 0.0, 1200), "")), 900)
    # pano e couro gasto: com menos de 0,68 o fogo de trás faísca nas dobras como em couro molhado
    aspera = conta(m, "return lerp(0.68, 0.96, saturate(A));", UM, {"A": (foto, "A")}, 100)
    ligar_saidas(m, BASE_COLOR=conta(m, "return saturate(Cor * Clareia);", TRES, pintada, -400), ROUGHNESS=aspera, NORMAL=(rugas, "RGB"), EMISSIVE_COLOR=luz,
                 SPECULAR=numero(m, "Especular", 0.22, 1300))


def de_pele(m):
    """A luz entra na pele e sai avermelhada (o perfil SP_Pele). Os poros vêm no relevo da Epic. `Entra` é quanto do raio de fábrica
    vale: inteiro, a beira de cada sombra do rosto vira uma mancha vermelha."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    de_fabrica = next(iter(PELES.values()))
    foto, poros = amostra(m, "Pele", de_fabrica[0], "COLOR", -400), amostra(m, "Relevo", de_fabrica[1], "NORMAL", 300)
    # a mancha clara brilha um pouco mais que a escura: a pele não vira plástico
    aspero = conta(m, "return saturate(Aspereza + 0.25 * (0.35 - dot(Pele, float3(0.3, 0.6, 0.1))));", UM, {
        "Aspereza": (numero(m, "Aspereza", 0.46, 800), ""), "Pele": (foto, "RGB")}, 0)
    ligar_saidas(m, BASE_COLOR=(foto, "RGB"), ROUGHNESS=aspero, NORMAL=(poros, "RGB"), SPECULAR=numero(m, "Especular", 0.38, 900), OPACITY=numero(m, "Entra", 0.12, 1000))


def de_olho(m):
    """No mapa da Epic a íris é redonda e fica no centro: 0,165 é a beira dela (6 mm) e 0,05 a da pupila."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    canto = no(m, unreal.MaterialExpressionTextureCoordinate, -900, 0)
    base = conta(m, """
float2 p = UV - 0.5;
float r = length(p), a = atan2(p.y, p.x);
float fio = 0.5 + 0.5 * sin(a * 37 + 3 * sin(a * 5)) * sin(a * 23 + 1.7);
float3 branco = lerp(float3(0.42, 0.37, 0.33), float3(0.30, 0.13, 0.10), smoothstep(0.22, 0.45, r));
float3 iris = lerp(float3(0.075, 0.032, 0.012), float3(0.014, 0.006, 0.003), smoothstep(0.09, 0.165, r)) * (0.55 + 0.9 * fio);
return lerp(iris, branco, smoothstep(0.155, 0.178, r)) * smoothstep(0.042, 0.056, r);
""", TRES, {"UV": (canto, "")}, 0)
    aspero = conta(m, "return lerp(0.05, 0.22, smoothstep(0.17, 0.26, length(UV - 0.5)));", UM, {"UV": (canto, "")}, 200)
    # Na Fúria (dado 6 da peça, UPDSComponenteRastro) a íris acende como brasa.
    furia = no(m, unreal.MaterialExpressionScalarParameter, -900, 400, parameter_name="Furia", default_value=0.0, use_custom_primitive_data=True, primitive_data_index=6)
    acesa = conta(m, "float r = length(UV - 0.5); return lerp(float3(1, 0.45, 0.08), float3(1, 0.10, 0.01), smoothstep(0.03, 0.16, r)) * smoothstep(0.19, 0.14, r) * 9 * Furia;",
                  TRES, {"UV": (canto, ""), "Furia": (furia, "")}, 400)
    ligar_saidas(m, BASE_COLOR=base, ROUGHNESS=aspero, EMISSIVE_COLOR=acesa)


def instancia(quem, nome, pai, numeros=(), cores=(), texturas=()):
    mi = criar(nome, PERSONAGENS + "/" + quem, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    me.set_material_instance_parent(mi, pai)
    for campo, valor in dict(numeros).items():
        me.set_material_instance_scalar_parameter_value(mi, campo, valor)
    for campo, valor in dict(cores).items():
        me.set_material_instance_vector_parameter_value(mi, campo, unreal.LinearColor(*valor, 1))
    for campo, valor in dict(texturas).items():
        me.set_material_instance_texture_parameter_value(mi, campo, valor)
    me.update_material_instance(mi)
    biblioteca.save_loaded_asset(mi)
    return mi


if DO_PANO:
    m_traje = material("M_Traje", de_traje, two_sided=True)     # a saia se vê por dentro quando a perna sobe
if PINTADOS:
    m_pintado = material("M_Pintado", de_pintado, two_sided=True)


def pintar(quem):
    """Um material para cada parte da malha, com a tinta do traje de quem a veste."""
    traje, prontos = TRAJES[quem], {}
    if quem in PINTADOS:                                        # uma pintura só, para o corpo e as mãos
        mi = instancia(quem, "MI_%s_Pintura" % quem, m_pintado, texturas=PINTADOS[quem], cores={"Borda": BORDAS.get(traje, (0, 0, 0))}, numeros={"Clareia": 2.2, "Enche": 0.10})
        prontos = {parte: mi for parte in DA_PINTURA}
    for p in FICHAS[quem]["partes"]:
        parte = p["nome"]
        if parte in prontos or parte not in TINTAS[traje]:      # a pele e os olhos dos monges têm os seus
            continue
        tinta_, aspereza, do_jogador = TINTAS[traje][parte]
        lisa = {"ForcaDaTrama": 0.0, "Pelo": 0.0, "QuantaPoeira": 0.0} if parte in LISAS else {}
        suja = {"Poeira": SUJEIRA[parte][0]} if parte in SUJEIRA else {}
        if suja:
            lisa["QuantaPoeira"] = SUJEIRA[parte][1]
        prontos[parte] = instancia(quem, "MI_%s_%s" % (quem, parte), m_traje, texturas=DO_PANO[quem],
                                   cores=dict({"Cor": tinta_, "Borda": BORDAS.get(traje, (0, 0, 0)), "Luz": LUZES.get(parte, (0, 0, 0))}, **suja),
                                   numeros=dict({"Aspereza": aspereza, "Metal": METAL.get((traje, parte), METAL.get(parte, 0.0)), "DoJogador": do_jogador,
                                                 "VoltasDaTrama": FICHAS[quem]["metros"] / (FIO * 8)}, **lisa))
    return prontos


# ── 3. A malha ────────────────────────────────────────────────────────────────────────────────────
edicao, pesos = unreal.GeometryScript_MeshEdits, unreal.GeometryScript_BoneWeights


def ler_a_malha(quem, ficha=None, nivel=""):
    """As partes do SK_*.bin (a ordem está em saida(), no vestir.py). `ficha` e `nivel`: os de um corpo feito para longe (SK_*_1.bin...)."""
    ficha, onde = ficha or FICHAS[quem], 0
    dados = open(RAIZ + "Art/%s/Traje/SK_%s%s.bin" % (quem, quem, nivel), "rb").read()

    def lista(tipo, quantos):
        nonlocal onde
        a = array.array(tipo)
        a.frombytes(dados[onde:onde + quantos * a.itemsize])
        onde += quantos * a.itemsize
        return a
    k = ficha["ossos_por_ponto"]
    for p in ficha["partes"]:
        n = p["pontos"]
        yield p["nome"], n, lista("f", n * 3), lista("f", n * 3), lista("f", n * 2), lista("B", n * k), lista("f", n * k), lista("i", p["triangulos"] * 3)
    if onde != len(dados):
        raise RuntimeError("o SK_%s.bin tem %d bytes e a ficha descreve %d" % (quem, len(dados), onde))


def tres(a):
    return [unreal.Vector(a[i], a[i + 1], a[i + 2]) for i in range(0, len(a), 3)]


def malha_com_pesos(quem, mapas=None, ficha=None, nivel=""):
    """A malha já presa aos ossos. `mapas` {parte: {"uv1": [Vector2D por ponto], ...}}: o que o material lê nos outros mapas dela; nas outras partes, zero.
    O material de cada triângulo é o lugar da parte na ficha de perto: um corpo de longe pode ter menos partes."""
    ordem, ficha, malha, primeiro = [p["nome"] for p in FICHAS[quem]["partes"]], ficha or FICHAS[quem], unreal.new_object(unreal.DynamicMesh), 0
    partes = list(ler_a_malha(quem, ficha, nivel))
    for nome, n, v, normais, uv, _, _, tri in partes:
        listas = por_campos(unreal.GeometryScriptSimpleMeshBuffers(), vertices=tres(v), normals=tres(normais),
                            uv0=[unreal.Vector2D(uv[j], uv[j + 1]) for j in range(0, len(uv), 2)],
                            triangles=[unreal.IntVector(tri[j], tri[j + 1], tri[j + 2]) for j in range(0, len(tri), 3)])
        for campo in sorted({c for m in (mapas or {}).values() for c in m}):
            listas.set_editor_property(campo, mapas.get(nome, {}).get(campo) or [unreal.Vector2D(0, 0)] * n)
        edicao.append_buffers_to_mesh(malha, listas, material_id=ordem.index(nome))
    esperados = sum(p["triangulos"] for p in ficha["partes"])
    if malha.get_triangle_count() != esperados:
        raise RuntimeError("%s: entraram %d triângulos de %d" % (quem, malha.get_triangle_count(), esperados))

    pesos.copy_bones_from_skeleton(esqueleto, malha)
    _, ossos = pesos.get_all_bones_info(malha)
    onde_esta = {str(o.get_editor_property("name")): int(o.get_editor_property("index")) for o in ossos}
    faltam = [n for n in ficha["ossos"] if n not in onde_esta]
    if faltam:
        raise RuntimeError("o esqueleto do Manny não tem os ossos %s" % ", ".join(faltam))
    do_manny, k = [onde_esta[n] for n in ficha["ossos"]], ficha["ossos_por_ponto"]
    pesos.mesh_create_bone_weights(malha, True)
    for nome, n, _, _, _, quais, quanto, _ in partes:
        for i in range(n):
            lista = [unreal.GeometryScriptBoneWeight(do_manny[quais[j]], quanto[j]) for j in range(i * k, i * k + k) if quanto[j] > 0]
            pesos.set_vertex_bone_weights(malha, primeiro + i, lista)
        primeiro += n
    return malha


def fazer_a_malha(quem, materiais, mapas=None):
    malha, slots = malha_com_pesos(quem, mapas), {p["nome"]: materiais[p["nome"]] for p in FICHAS[quem]["partes"]}
    opcoes = por_campos(unreal.GeometryScriptCreateNewSkeletalMeshAssetOptions(), enable_recompute_normals=False, enable_recompute_tangents=True, materials=slots)
    sk, como_foi = unreal.GeometryScript_NewAssetUtils.create_new_skeletal_mesh_asset_from_mesh(malha, esqueleto, "%s/%s/SK_%s" % (PERSONAGENS, quem, quem), opcoes)
    if not sk:
        raise RuntimeError("não criei o SK_%s: %s" % (quem, como_foi))
    criados = [str(s.get_editor_property("material_slot_name")) for s in sk.get_editor_property("materials")]
    if criados != list(slots):
        raise RuntimeError("os materiais chegaram na ordem %s; devia ser %s" % (criados, list(slots)))
    return sk


# ── 4. As juntas ──────────────────────────────────────────────────────────────────────────────────
# Os ossos que só guiam as mãos e os pés nas animações ficam em cima de quem eles seguem.
SEGUE = {"ik_foot_l": "foot_l", "ik_foot_r": "foot_r", "ik_hand_l": "hand_l", "ik_hand_r": "hand_r", "ik_hand_gun": "hand_r"}
CONTAS = unreal.MathLibrary


def angulo(a, b):
    return math.degrees(2 * math.acos(min(1.0, abs(a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w))))


def levar_as_juntas(quem, sk):
    """Cada junta do Manny vai para o lugar que tem no corpo vestido. Devolve quanto o eixo de cada osso virou, em graus."""
    ficha, ajuste = FICHAS[quem], unreal.SkeletonModifier()
    if not ajuste.set_skeletal_mesh(sk):
        raise RuntimeError("não abri o esqueleto do SK_" + quem)
    nomes, lugar, virou = [str(n) for n in ajuste.get_all_bone_names()], {}, {}
    pais = {n: str(ajuste.get_parent_name(n)) for n in nomes}

    def achar(n):
        """A junta que o corpo não tem mantém a distância ao pai que tem no Manny."""
        if n not in lugar:
            dele = ficha["esqueleto"].get(n)
            if n in SEGUE and not dele:
                lugar[n] = achar(SEGUE[n])
            elif dele and n != "root":
                lugar[n] = por_campos(unreal.Transform(), translation=unreal.Vector(*dele["p"]), rotation=unreal.Quat(*dele["r"]), scale3d=unreal.Vector(1, 1, 1))
                virou[n] = angulo(ajuste.get_bone_transform(n, True).rotation, unreal.Quat(*dele["r"]))
            elif pais[n] in nomes:
                lugar[n] = CONTAS.compose_transforms(ajuste.get_bone_transform(n, False), achar(pais[n]))
            else:
                lugar[n] = ajuste.get_bone_transform(n, True)
        return lugar[n]
    locais = [CONTAS.make_relative_transform(achar(n), achar(pais[n])) if pais[n] in nomes else achar(n) for n in nomes]
    # As animações guardam giros: servem se os eixos de cada osso apontam para onde apontam os do Manny. A diferença que sobra é
    # a da pose de descanso (o braço mais ou menos aberto).
    torto = {n: round(a) for n, a in virou.items() if n in ficha["ossos"] and a > 50}
    if torto:
        raise RuntimeError("%s: os eixos destes ossos não são os do Manny (graus): %s" % (quem, torto))
    if not ajuste.set_bones_transforms(nomes, locais, False) or not ajuste.commit_skeleton_to_skeletal_mesh():
        raise RuntimeError("não levei as juntas para o lugar das do " + quem)
    confere = unreal.SkeletonModifier()
    confere.set_skeletal_mesh(sk)
    longe = max((confere.get_bone_transform(n, True).translation - unreal.Vector(*ficha["esqueleto"][n]["p"])).length() for n in ficha["ossos"])
    if longe > 0.1:
        raise RuntimeError("%s: uma junta ficou a %.2f cm do lugar" % (quem, longe))
    return virou


# ── 5. O acabamento e quem veste ──────────────────────────────────────────────────────────────────
def terminar(quem, sk, virou):
    niveis = unreal.SkeletalMeshEditorSubsystem
    if not niveis.regenerate_lod(sk, 4, True, False):
        raise RuntimeError("não fiz os níveis de detalhe do SK_" + quem)
    por_campos(sk, **{campo: manny.get_editor_property(campo) for campo in ("physics_asset", "post_process_anim_blueprint")})
    alto = sk.get_bounds().box_extent.z * 2
    if not 165 < alto < 215:                    # os ossos do Feiticeiro passam da cabeça
        raise RuntimeError("%s chegou com %.0f cm de altura" % (quem, alto))
    biblioteca.save_loaded_asset(sk)
    unreal.log_warning("[TRAJES] SK_%s: %d triângulos, %d níveis de detalhe, %.0f cm; o osso mais girado contra o Manny: %s, %.0f graus" % (
        quem, sum(p["triangulos"] for p in FICHAS[quem]["partes"]), niveis.get_lod_count(sk), alto, max(virou, key=virou.get), max(virou.values())))


def por_no_corpo(nome, sk, fora=()):
    """A malha no Blueprint, com as cores dela; as peças soltas de `fora`, que a malha nova já traz, ficam sem malha."""
    if not biblioteca.does_asset_exist(LUTADORES + "/" + nome):
        unreal.log_warning("[TRAJES] ainda não há %s: a malha fica pronta para quando ele nascer (o do Shen, no montar-pc09.py)" % nome)
        return
    bp = carregar(LUTADORES + "/" + nome)
    por_campos(unreal.get_default_object(bp.generated_class()).get_editor_property("mesh"), skeletal_mesh_asset=sk, override_materials=[])
    achadas = set()
    for alca in subobjetos.k2_gather_subobject_data_for_blueprint(bp):
        dados = F.get_data(alca)
        if str(F.get_variable_name(dados)) in fora:
            por_campos(F.get_associated_object(dados), static_mesh=None)
            achadas.add(str(F.get_variable_name(dados)))
    if achadas != set(fora):
        raise RuntimeError("%s: não achei as peças %s" % (nome, set(fora) - achadas))
    guardar(bp)


if PELES:
    perfil = criar("SP_Pele", PERSONAGENS, unreal.SubsurfaceProfile, unreal.SubsurfaceProfileFactory())
    biblioteca.save_loaded_asset(perfil)
    m_pele = material("M_Pele", de_pele, shading_model=unreal.MaterialShadingModel.MSM_SUBSURFACE_PROFILE, subsurface_profile=perfil)
    m_olho = material("M_Olho", de_olho)
SOLTAS = {"Long": (), "Shen": ("Faixa",), "Arqueiro": (), "GraoPresa": (), "Gigante": (), "Feiticeiro": (), "GuardaDaTorre": (), "AlmaPresa": ()}      # as peças que cada corpo provisório tinha; as do clã são as três do montar-pc07.py
for quem in FICHAS:
    materiais = pintar(quem)
    for (dele, parte), (foto, poros) in PELES.items():
        if dele == quem:
            materiais[parte] = instancia(quem, "MI_%s_%s" % (quem, parte), m_pele, texturas={"Pele": foto, "Relevo": poros})
            materiais["Olhos"] = instancia(quem, "MI_%s_Olhos" % quem, m_olho)
    if SO_TINTA:
        sk = carregar("%s/%s/SK_%s" % (PERSONAGENS, quem, quem))
    else:
        sk = fazer_a_malha(quem, materiais)
        terminar(quem, sk, levar_as_juntas(quem, sk))
    por_no_corpo("BP_" + quem, sk, SOLTAS.get(quem, ("Capuz", "Mantelete", "Faixa")))
unreal.log_warning("[TRAJES] vestidos: %s" % ", ".join(FICHAS))

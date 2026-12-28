# PUNHOS DE SHAOLIN — monta os inimigos das fases 2 a 4: o Lobo-Raiz, a Alma Presa e o Guarda da Torre (depois do montar-pc13.py).
# Antes, fora da Unreal, os corpos, as partes que o corte arranca, a lança e os sons:
#   blender -b --factory-startup -P Tools/blender/vestir.py -- tudo quem=guarda      (e quem=alma)  →  Art/GuardaDaTorre/Traje e Art/AlmaPresa/Traje
#   blender -b --factory-startup -P Tools/blender/vestir-lobo.py                                    →  Art/LoboRaiz/Traje
#   SO_QUEM=GuardaDaTorre,LoboRaiz blender -b --factory-startup -P Tools/blender/cortar-corpo.py    →  Art/Pecas/SM_LoboRaiz_* e SM_GuardaDaTorre_*
#   blender -b --factory-startup -P Tools/blender/armadilhas.py                                     →  Art/Pecas/SM_Lanca.fbx
#   python Tools/gerar-sons.py                                                                      →  Art/Sons/*.wav
# Depois, dentro do editor, sem janela (o montar-trajes.py com -Quem=GuardaDaTorre,AlmaPresa roda antes):
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-pc15.py
# Pode rodar de novo: refaz tudo por cima. Cria em Content/PunhosDeShaolin:
#   Lutadores/  BP_LoboRaiz, BP_AlmaPresa e BP_GuardaDaTorre (o diretor do Pátio passa a conhecê-los, para os testes)
#   Personagens/LoboRaiz/  SK_LoboRaiz, as texturas (T_LoboRaiz_*) e as cores dele (MI_LoboRaiz_*); Efeitos/ M_LoboPele, M_LoboPeloCurto, M_LoboMecha e M_Lobo
#   Animacoes/  A_/AM_LoboRaiz_*, _AlmaPresa_* e _GuardaDaTorre_*, com o BS_ e o ABP_ do lobo e do guarda
#   Efeitos/    SM_Lanca, M_CorpoDeAlma, M_Alma_*, NS_AlmaFerida, NS_AlmaSome, NS_CorpoDeAlma, NS_Lamento, NS_LamentoAcerta e BP_Lamento
#   Partes/     o que o corte arranca do lobo e do guarda (a alma é de fumaça: não perde parte)
# O corpo e os movimentos do lobo são os que o Tools/lobo.py lê; os nomes de osso são os do Manny, e por isso o cérebro de animação, o sangue e o corte
# são os de todo mundo. As poses do guarda e da alma são contas nossas sobre o Manny (vistas com o Tools/blender/ver-golpes.py).
import array
import csv
import json
import sys

import unreal

DO_12 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc12.py", encoding="utf-8").read()
exec(DO_12.split("import unreal\n", 1)[1].split("# O que é refeito do zero")[0])       # as funções do montar-pc09.py e de quem ele herda
for velho in ("AlmaFerida", "AlmaSome", "CorpoDeAlma", "Lamento", "LamentoAcerta"):
    if os.path.exists(CONTEUDO + "Efeitos/NS_%s.uasset" % velho):       # antes de a Unreal carregar: o delete_asset derruba o commandlet
        os.remove(CONTEUDO + "Efeitos/NS_%s.uasset" % velho)
do_13 = open(RAIZ + "Tools/montar-pc13.py", encoding="utf-8").read()
do_82 = open(RAIZ + "Tools/montar-pc82.py", encoding="utf-8").read()

# ── 1. As peças e os sons ────────────────────────────────────────────────────────────────────────────────
SK = {quem: "/Game/PunhosDeShaolin/Personagens/%s/SK_%s" % (quem, quem) for quem in ("GuardaDaTorre", "AlmaPresa")}
for quem, malha in SK.items():
    if not biblioteca.does_asset_exist(malha):
        raise RuntimeError("falta o SK_%s: rodar antes o montar-trajes.py com -Quem=GuardaDaTorre,AlmaPresa" % quem)
DAS_PECAS = json.load(open(RAIZ + "Art/Pecas/pecas.json", encoding="utf-8"))
sm_lanca = peca_de_fora("SM_Lanca", EFEITOS, DAS_PECAS["SM_Lanca"]["lado"])
SOM = {n: importar("Art/Sons/%s.wav" % n, SONS, n) for n in ("S_Lamento", "S_Lamento_Acerta", "S_Alma_Some")}
for onda in SOM.values():       # o volume das opções vale para eles também
    onda.set_editor_property("sound_class_object", carregar(SONS + "/SC_Efeitos"))
    biblioteca.save_loaded_asset(onda)
SOM.update({n: carregar(SONS + "/" + n) for n in ("S_Bastao_Vento", "S_Pano_1", "S_Pano_2", "S_Folego_Solta", "S_Corpo_Cai", "S_Passo_1")})

# ── 2. As poses (o rosto olha para +Y; a esquerda é +X; cm e segundos) ────────────────────────────────────
exec(trecho("montar-pc12.py", "# ── 2. As poses", "# 1. Coice do Dragão"))      # as mãos, os pés, os trilhos de uma cena e o bastão
DO_BASTAO = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc09.py", encoding="utf-8").read()
for nome in ("golpe", "poses_de", "so_na_direita", "de_outro"):
    exec("def %s(" % nome + DO_BASTAO.split("def %s(" % nome)[1].split("\n\n\n")[0].replace("_Shen_", "_GuardaDaTorre_"))

# a) O Guarda da Torre: a lança é longa (a ponta fica a 172 cm da mão direita) e ele quase não sai do lugar para alcançar. As mãos são as
# do bastão do Shen; o porte é o de sentinela, com a ponta sempre na direção do outro.
LONGE = dict(bacia=(0, 24, 70), esq=(15, 84, 4), dir_=(-17, -62, 38))
SENTINELA = (corpo(-30, 6, (0, -2, 84), (16, 30, 8), (-20, -28, 55)), (-27.0, 2.0, 100.0), (0.20, 0.965, 0.16), 58.0)
# Estocada: recolhe a lança no quadril e a empurra inteira. Acerta de 0,20 a 0,30 s.
estocada = golpe("Soco1", [
    (0.00, *SENTINELA, "reto"),
    (0.12, corpo(-42, 8, (0, -10, 80), (16, 28, 8), (-20, -34, 58)), (-29, -18, 104), (0.14, 0.985, 0.08), 60, "chega"),
    (0.20, corpo(20, 18, **AVANCO), (-8, 58, 116), (0.02, 0.999, 0.03), 34, "sai"),
    (0.30, corpo(24, 20, **AVANCO), (-7, 62, 116), (0.02, 0.999, 0.02), 32, "chega"),
    (0.55, *SENTINELA, "suave")])
# Varrida: baixa a lança e dá uma volta inteira com ela aberta, na altura das pernas. Acerta de 0,22 a 0,38 s, dos dois lados.
BAIXO = dict(bacia=(0, 0, 62), esq=(24, 32, 20), dir_=(-30, -30, 60))
varrida = golpe("Soco2", [
    (0.00, *SENTINELA, "reto"),
    (0.14, corpo(-38, 20, **BAIXO), (-34, 6, 70), (-0.80, -0.55, -0.16), 36, "chega"),
    (0.22, corpo(-36, 24, **BAIXO), (-34, 12, 64), (-0.84, -0.50, -0.17), 36, "reto"),
    (0.40, corpo(-14, 26, **BAIXO), (-24, 40, 62), (-0.40, 0.90, -0.17), 36, "reto"),
    (0.50, corpo(4, 18, (0, 0, 72), (20, 32, 16), (-26, -28, 52)), (-22, 32, 80), (0.10, 0.98, -0.06), 46, "chega"),
    (0.70, *SENTINELA, "suave")], voltas=lambda s: -360.0 * max(0.0, min(1.0, (s - 0.14) / 0.28)))
# Estocada longa: o corpo todo vai atrás da ponta. Acerta de 0,25 a 0,45 s, a 900 cm/s.
carga = golpe("Investida", [
    (0.00, *SENTINELA, "reto"),
    (0.16, corpo(-44, 14, (0, -14, 72), (17, 26, 10), (-20, -40, 60)), (-30, -22, 92), (0.10, 0.99, 0.10), 60, "chega"),
    (0.25, corpo(28, 26, **LONGE), (-6, 72, 108), (0.0, 1.0, 0.03), 26, "sai"),
    (0.45, corpo(30, 28, **LONGE), (-6, 76, 106), (0.0, 1.0, 0.01), 24, "chega"),
    (0.75, *SENTINELA, "suave")])
# Defesa: a haste em pé na frente do corpo, com a ponta por cima do ombro esquerdo. O tranco recua e volta.
APARA = (corpo(-6, 6, (0, -4, 82), (19, 26, 15), (-20, -28, 45)), (-22.0, 40.0, 96.0), (0.42, 0.08, 0.90), 56.0)
APARADO = (corpo(-10, -8, (0, -12, 80), (19, 26, 15), (-20, -28, 45)), (-22.0, 26.0, 98.0), (0.46, 0.02, 0.89), 56.0)
defesa = golpe("Defesa", [(0.0, *APARA, "reto"), (0.4, *APARA, "reto")], 0.10, True, entrada=0.05)
bloqueio = golpe("Bloqueio", [(0.0, *APARA, "reto"), (0.04, *APARADO, "chega"), (0.25, *APARA, "suave")], 0.08, entrada=0.02)
atingido = golpe("Atingido", [
    (0.00, corpo(-8, -8, (0, -8, 82), (17, 26, 12), (-20, -30, 45)), (-24, 14, 100), (0.40, 0.70, 0.60), 54, "reto"),
    (0.07, corpo(-18, -20, (0, -18, 78), (17, 26, 12), (-20, -38, 45)), (-27, 4, 102), (0.52, 0.42, 0.74), 54, "chega"),
    (0.42, *SENTINELA, "suave")], 0.12, entrada=0.02)
do_agarrao = poses_de("montar-pc06.py", "# ── 2. As poses", "# ── 3. Nos lutadores")
das_quedas = poses_de("montar-pc03-poses.py", "# ── 1. As poses", "poses = {")
agarrado = de_outro("Agarrado", *do_agarrao["A_Pose_Agarrado"], no_porte, 0.08, 0.15, True)
finalizado = de_outro("Finalizado", *do_agarrao["A_Sombra_Finalizado"], no_porte, 0.10, 0.10, True)
no_ar_ = de_outro("NoAr", *das_quedas["A_Pose_NoAr"], no_porte, 0.06, 0.10, True)
caido = de_outro("Caido", *das_quedas["A_Pose_Caido"], no_porte, 0.08, 0.10, True)
levantando = de_outro("Levantar", *das_quedas["A_Pose_Levantar"], no_porte, 0.05, 0.12, True)
tonto_ = de_outro("Tonto", *das_quedas["A_Pose_Tonto"], no_porte, 0.20, 0.15, True)

# b) A Alma Presa: pende para a frente como quem é puxado pelas correntes, com os braços soltos.
PENADA = dict(bacia=(0, 0, 89), quadril=(4, 0, 0), tronco=(0, 20, 4), cabeca=(6, 14, 8), olha=(0.5,), pe_e=chao(11, 8, 10), pe_d=chao(-12, -10, 24), dedos=(0.2, 0.5, 0.2, 0.5),
              mao_e=peito(20, 26, -46, (0.05, 0.55, -0.83), (-0.85, 0.2, 0.1), (0.6, -0.7, 0)), mao_d=peito(-20, 22, -48, (-0.05, 0.55, -0.83), (0.85, 0.2, 0.1), (-0.6, -0.7, 0)))
# O toque: as duas mãos abertas procuram o peito do outro. Acerta aos 0,20 s.
toque = cena("AlmaPresa_Soco1", [
    (0.00, "reto", PENADA),
    (0.11, "chega", dict(bacia=(0, -6, 88), tronco=(0, 2, 0), cabeca=(0, -6, 0), mao_e=peito(20, 20, 4, (0.1, 0.3, 0.95), (-0.2, 0.95, -0.2), (0.7, -0.5, -0.5)),
                         mao_d=peito(-20, 20, 4, (-0.1, 0.3, 0.95), (0.2, 0.95, -0.2), (-0.7, -0.5, -0.5)))),
    (0.20, "sai", dict(bacia=(0, 16, 84), tronco=(0, 24, 0), cabeca=(0, -10, 0), pe_e=chao(12, 36, 6), pe_d=chao(-13, -18, 30),
                       mao_e=peito(9, 58, -2, (-0.05, 0.55, 0.83), (-0.1, 0.83, -0.55), (0.7, -0.3, -0.6)), mao_d=peito(-9, 58, -2, (0.05, 0.55, 0.83), (0.1, 0.83, -0.55), (-0.7, -0.3, -0.6)))),
    (0.30, "chega", dict(bacia=(0, 18, 84), tronco=(0, 27, 0))),
    (0.55, "suave", PENADA)], 0.05, 0.12)
# O lamento: puxa as correntes para o peito, abre o corpo com a cabeça para trás e solta a voz aos 0,50 s; a voz a deixa vazia.
lamento = cena("AlmaPresa_Lamento", [
    (0.00, "reto", PENADA),
    (0.26, "suave", dict(bacia=(0, -4, 82), tronco=(0, 40, 0), cabeca=(0, 28, 0), olha=(0,), mao_e=peito(-8, 24, -12, (-0.8, 0.2, 0.5), (0, -1, 0), (0.8, 0.1, -0.6)),
                         mao_d=peito(8, 28, -16, (0.8, 0.2, 0.5), (0, -1, 0), (-0.8, 0.1, -0.6)))),
    (0.44, "suave", dict(bacia=(0, -8, 91), tronco=(0, -20, 0), cabeca=(0, -34, 0), dedos=(0, 0.7, 0, 0.7), mao_e=peito(50, 4, -14, (0.8, 0.3, 0.5), (0.1, 0.98, 0.1), (0.3, -0.8, -0.5)),
                         mao_d=peito(-50, 4, -14, (-0.8, 0.3, 0.5), (-0.1, 0.98, 0.1), (-0.3, -0.8, -0.5)))),
    (0.50, "sai", dict(bacia=(0, 8, 87), tronco=(0, 16, 0), cabeca=(0, -16, 0), pe_e=chao(12, 26, 6), treme=(0.5,),
                       mao_e=peito(44, -10, -30, (0.7, -0.4, -0.55), (0.1, 0.6, -0.8), (0.4, -0.8, -0.3)), mao_d=peito(-44, -10, -30, (-0.7, -0.4, -0.55), (-0.1, 0.6, -0.8), (-0.4, -0.8, -0.3)))),
    (0.74, "chega", dict(bacia=(0, 9, 86), tronco=(0, 22, 0), cabeca=(0, -12, 0), treme=(0.8,))),
    (1.00, "suave", {**PENADA, "treme": (0,)})], 0.06, 0.15)

# ── 3. O Lobo-Raiz: a malha, os ossos e os movimentos ──────────────────────────────────────────────────────
sys.path.insert(0, RAIZ + "Tools")
import lobo

DOS_TRAJES = open(RAIZ + "Tools/montar-trajes.py", encoding="utf-8").read()
PERSONAGENS, FICHAS = "/Game/PunhosDeShaolin/Personagens", {"LoboRaiz": json.load(open(RAIZ + "Art/LoboRaiz/Traje/SK_LoboRaiz.json", encoding="utf-8"))}
manny = carregar("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple")
esqueleto = manny.get_editor_property("skeleton")
exec("def instancia(" + DOS_TRAJES.split("def instancia(")[1].split("\n\n\n")[0])
# A malha entra como a de todo mundo. Só a checagem dos eixos muda: a coluna dele deita 90 graus, e o giro de descanso já faz essa conta (lobo.descanso).
exec(trecho("montar-trajes.py", "# ── 3. A malha", "# ── 5. O acabamento").replace("and a > 50}", "and a > 181}"))


def por_ossos_no_esqueleto(novos):
    """Os ossos que o Manny não tem entram no fim do esqueleto que todos usam, por uma cópia da malha dele; quem não os tem na malha não os sente."""
    poses = unreal.AnimPoseExtensions
    faltam = {n: pai for n, pai in novos.items() if n not in [str(x) for x in poses.get_bone_names(poses.get_reference_pose(esqueleto))]}
    if not faltam:
        return
    copia = PERSONAGENS + "/SKM_ParaOsOssos"
    da_copia, ajuste = biblioteca.duplicate_asset(manny.get_path_name().split(".")[0], copia), unreal.SkeletonModifier()
    ajuste.set_skeletal_mesh(da_copia)
    for n, pai in faltam.items():
        if not ajuste.add_bone(n, pai, unreal.Transform()):
            raise RuntimeError("não pus o osso %s no esqueleto" % n)
    if not ajuste.commit_skeleton_to_skeletal_mesh():
        raise RuntimeError("não gravei os ossos novos no esqueleto")
    agora_ = [str(x) for x in poses.get_bone_names(poses.get_reference_pose(esqueleto))]
    if any(n not in agora_ for n in faltam) or not biblioteca.save_loaded_asset(esqueleto, False):
        raise RuntimeError("o esqueleto ficou sem %s" % [n for n in faltam if n not in agora_])
    biblioteca.delete_asset(copia)
    unreal.log_warning("[PC-15] ossos novos no esqueleto: %s" % ", ".join(faltam))


por_ossos_no_esqueleto({n: lobo.PAIS[n] for n in lobo.SOLTOS})


def textura_do_lobo(nome, **como):
    t = importar("Art/LoboRaiz/Traje/%s.png" % nome, PERSONAGENS + "/LoboRaiz", nome)
    por_campos(t, virtual_texture_streaming=False, **como)
    biblioteca.save_loaded_asset(t)
    return t


T_ = unreal.TextureCompressionSettings
DELE_ = {nome: textura_do_lobo("T_LoboRaiz_" + nome, max_texture_size=grande, **como) for nome, grande, como in (
    ("Cor", 2048, dict(compression_settings=T_.TC_BC7, srgb=True)),                  # o alfa é o recorte do pelo curto
    ("Relevo", 2048, dict(compression_settings=T_.TC_NORMALMAP, srgb=False, flip_green_channel=False)),        # o verde já é o da Unreal
    ("Mapas", 2048, dict(compression_settings=T_.TC_MASKS, srgb=False)),             # sombra, aspereza e metal
    ("Olho", 1024, dict(compression_settings=T_.TC_MASKS, srgb=False)),
    ("Fios", 1024, dict(compression_settings=T_.TC_BC7, srgb=False)))}               # o alfa é o recorte de cada fio


def pecas_do_lobo(m):
    """O que os materiais dele têm em comum: a foto, o número e a cor que a instância muda, e a luz fraca do contorno."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)

    def foto(nome, tipo, y):
        return no(m, unreal.MaterialExpressionTextureSampleParameter2D, -900, y, parameter_name=nome, texture=DELE_[nome], sampler_type=getattr(unreal.MaterialSamplerType, "SAMPLERTYPE_" + tipo))

    def numero(nome, valor, y):
        return no(m, unreal.MaterialExpressionScalarParameter, -900, y, parameter_name=nome, default_value=valor), ""
    contorno = no(m, unreal.MaterialExpressionFresnel, -900, 900, exponent=3.5, base_reflect_fraction=0.0), ""
    # o contorno segue o vulto, não os fios: com o relevo, a luz da beira vira um pontilhado
    if not me.connect_material_expressions(no(m, unreal.MaterialExpressionVertexNormalWS, -1200, 900), "", contorno[0], "Normal"):
        raise RuntimeError("não liguei a normal do contorno")
    borda = no(m, unreal.MaterialExpressionVectorParameter, -900, 1000, parameter_name="Borda", default_value=unreal.LinearColor(0, 0, 0, 1)), "RGB"
    return foto, numero, contorno, borda


def ligar_no_lobo(m, **saidas):
    for saida, (expr, pino) in saidas.items():
        if not me.connect_material_property(expr, pino, getattr(unreal.MaterialProperty, "MP_" + saida)):
            raise RuntimeError("não liguei %s do %s" % (saida, m.get_name()))


def de_pele_de_lobo(m):
    """A pele, com o olho pintado nela: a máscara do olho o deixa molhado e com um fio de luz verde, a da corrupção."""
    foto, numero, contorno, borda = pecas_do_lobo(m)
    cor, relevo, mapas, olho = foto("Cor", "COLOR", 0), foto("Relevo", "NORMAL", 400), foto("Mapas", "MASKS", 600), foto("Olho", "MASKS", 750)
    pintada = {"Cor": (cor, "RGB"), "Clareia": numero("Clareia", 1.0, 250)}
    normal = conta(m, "return Relevo * float3(1, 1, Parameters.TwoSidedSign);" if m.get_editor_property("two_sided") else "return Relevo;", TRES, {"Relevo": (relevo, "RGB")}, 400)
    # de noite o pelo escuro some: a borda desenha o vulto e a Enche devolve um pouco da pintura na sombra
    luz = conta(m, "return Borda * Contorno * (1 - Olho) + Cor * Clareia * Enche + float3(0.45, 1, 0.12) * Olho * Brilha;", TRES,
                dict(pintada, Borda=borda, Contorno=contorno, Olho=(olho, "R"), Enche=numero("Enche", 0.10, 1150), Brilha=numero("Brilha", 0.05, 1250)), 1000)
    ligar_no_lobo(m, BASE_COLOR=(conta(m, "return saturate(Cor * Clareia);", TRES, pintada, 0), ""), NORMAL=(normal, ""), EMISSIVE_COLOR=(luz, ""), AMBIENT_OCCLUSION=(mapas, "R"),
                  ROUGHNESS=(conta(m, "return lerp(Mapas.g, 0.12, Olho);", UM, {"Mapas": (mapas, "RGB"), "Olho": (olho, "R")}, 700), ""))
    if m.get_editor_property("blend_mode") == unreal.BlendMode.BLEND_MASKED:
        ligar_no_lobo(m, OPACITY_MASK=(cor, "A"))


def de_mecha(m):
    """O pelo comprido: tiras com os fios recortados, na cor da pele de onde nascem. Essa cor vem no terceiro e no quarto mapa da malha. A luz corre por
    ele como se fosse a pele: a normal é a do corpo embaixo, e por isso o avesso da tira não a vira."""
    foto, numero, contorno, borda = pecas_do_lobo(m)
    fios = foto("Fios", "LINEAR_COLOR", 0)
    mapa = lambda qual: (no(m, unreal.MaterialExpressionTextureCoordinate, -900, 1450 + 60 * qual, coordinate_index=qual), "")
    pintada = {"Fios": (fios, "RGB"), "Um": mapa(2), "Dois": mapa(3), "Clareia": numero("Clareia", 1.0, 250)}
    cor = "float3 cor = Fios * pow(saturate(float3(Um, Dois.x)), 2.2) * Clareia; "
    luz = conta(m, cor + "return Borda * Contorno + cor * Enche;", TRES, dict(pintada, Borda=borda, Contorno=contorno, Enche=numero("Enche", 0.10, 1150)), 1000)
    # O pelo balança: a brisa sempre, e o vento da corrida, que o deita e treme (o PDSInimigo diz quanto). O segundo mapa traz em x quanto o vento leva
    # aquele ponto da mecha e em y um 2, que as partes arrancadas não têm.
    dado = lambda nome, qual, y: (no(m, unreal.MaterialExpressionScalarParameter, -900, y, parameter_name=nome, default_value=0.0, use_custom_primitive_data=True, primitive_data_index=qual), "")
    balanco = conta(m, """float t = T + Brisa, r = Vento, f = dot(P, float3(0.11, 0.07, 0.05));
float3 q;
q.x = (0.85 * sin(2.1 * t + f) + 0.45 * sin(5.3 * t + 2.3 * f)) * (1 + 0.6 * r) + 0.7 * r * sin(17 * t + 3.1 * f);
q.y = -1.1 * r + 0.35 * sin(2.9 * t + 1.7 * f) + 0.8 * r * sin(14 * t + 2.6 * f);
q.z = 0.45 * sin(2.6 * t + 1.3 * f) + 0.9 * r * sin(15.5 * t + 2.9 * f);
return Mapa.y > 1.5 ? q * Mapa.x * Balanca : float3(0, 0, 0);""", TRES,
                    {"T": (no(m, unreal.MaterialExpressionTime, -900, 1300), ""), "P": (no(m, unreal.MaterialExpressionPreSkinnedPosition, -900, 1400), ""),
                     "Mapa": mapa(1), "Vento": dado("Vento", 0, 1700), "Brisa": dado("Brisa", 1, 1750), "Balanca": numero("Balanca", 1.0, 1800)}, 1400)
    no_mundo = no(m, unreal.MaterialExpressionTransform, -60, 1400, transform_source_type=unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL,
                  transform_type=unreal.MaterialVectorCoordTransform.TRANSFORM_WORLD)
    if not me.connect_material_expressions(balanco, "", no_mundo, ""):
        raise RuntimeError("não levei o balanço do pelo para o mundo")
    ligar_no_lobo(m, BASE_COLOR=(conta(m, cor + "return saturate(cor);", TRES, pintada, 0), ""), NORMAL=(conta(m, "return float3(0, 0, Parameters.TwoSidedSign);", TRES, {}, 400), ""),
                  EMISSIVE_COLOR=(luz, ""), ROUGHNESS=numero("Aspereza", 0.62, 800), OPACITY_MASK=(fios, "A"), WORLD_POSITION_OFFSET=(no_mundo, ""))


def de_lobo(m):
    """Os cipós: madeira escura, com os veios tirados do lugar de cada ponto no corpo."""
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    canto = no(m, unreal.MaterialExpressionTextureCoordinate, -900, 0), ""

    def valor(nome, padrao_, y):
        return no(m, unreal.MaterialExpressionScalarParameter, -900, y, parameter_name=nome, default_value=padrao_), ""

    def cor(nome, padrao_, y):
        return no(m, unreal.MaterialExpressionVectorParameter, -900, y, parameter_name=nome, default_value=unreal.LinearColor(*padrao_, 1)), "RGB"
    contorno = no(m, unreal.MaterialExpressionFresnel, -900, 700, exponent=5.0, base_reflect_fraction=0.0), ""
    base_ = conta(m, """float3 p = float3(UV, UV.x * 1.7 + UV.y);
float k = 0.5 + 0.28 * sin(p.x * 41 + 3 * sin(p.y * 17)) + 0.22 * sin(p.y * 53 + 2 * sin(p.x * 29));
return lerp(Raiz, Ponta, k * k);""", TRES, {"UV": canto, "Raiz": cor("Raiz", (0.018, 0.011, 0.007), 100), "Ponta": cor("Ponta", (0.10, 0.062, 0.034), 300)}, 0)
    luz = conta(m, "return Borda * Contorno;", TRES, {"Borda": cor("Borda", (0, 0, 0), 800), "Contorno": contorno}, 700)
    for expr, saida in ((base_, "BASE_COLOR"), (luz, "EMISSIVE_COLOR"), (valor("Aspereza", 0.8, 1500)[0], "ROUGHNESS")):
        if not me.connect_material_property(expr, "", getattr(unreal.MaterialProperty, "MP_" + saida)):
            raise RuntimeError("não liguei %s do M_Lobo" % saida)


BEIRA = (0.020, 0.050, 0.022)           # a luz fraca no contorno, para o vulto se ler à noite, como no clã
DO_PELO = (0.035, 0.050, 0.055)
CLARO = {"Clareia": 1.35, "Enche": 0.24}      # contra a luz do Pátio, de noite, o bando virava um vulto preto
RECORTE = dict(two_sided=True, blend_mode=unreal.BlendMode.BLEND_MASKED, opacity_mask_clip_value=0.35)
DO_LOBO = {nome: instancia("LoboRaiz", "MI_LoboRaiz_" + nome, material(pai, faz, **como), numeros=numeros, cores=cores) for nome, pai, faz, como, numeros, cores in (
    ("Pele", "M_LoboPele", de_pele_de_lobo, dict(two_sided=False), CLARO, {"Borda": DO_PELO}), ("PeloCurto", "M_LoboPeloCurto", de_pele_de_lobo, RECORTE, CLARO, {"Borda": DO_PELO}),
    ("Raiz", "M_Lobo", de_lobo, dict(two_sided=False), {"Aspereza": 0.86}, {"Borda": BEIRA}), ("Mecha", "M_LoboMecha", de_mecha, RECORTE, CLARO, {"Borda": DO_PELO}))}


def mapas_do_pelo(nivel):
    """A cor e o balanço de cada ponto das mechas, nos mapas 1 a 3 da malha."""
    d = array.array("f")
    d.frombytes(open(RAIZ + "Art/LoboRaiz/Traje/SK_LoboRaiz%s_Pelo.bin" % nivel, "rb").read())
    V = unreal.Vector2D
    return {"Mecha": {"uv1": [V(d[i + 3], 2.0) for i in range(0, len(d), 4)], "uv2": [V(d[i], d[i + 1]) for i in range(0, len(d), 4)], "uv3": [V(d[i + 2], 0.0) for i in range(0, len(d), 4)]}}


sk_lobo = fazer_a_malha("LoboRaiz", DO_LOBO, mapas_do_pelo(""))
levar_as_juntas("LoboRaiz", sk_lobo)
niveis_ = unreal.SkeletalMeshEditorSubsystem
if not niveis_.regenerate_lod(sk_lobo, 4, True, False):
    raise RuntimeError("não fiz os níveis de detalhe do SK_LoboRaiz")
# Os de longe vêm prontos: menos mechas, cada uma mais larga. A Unreal, ao juntar triângulos, deixaria o lobo careca.
for n in (1, 2, 3):
    de_longe = json.load(open(RAIZ + "Art/LoboRaiz/Traje/SK_LoboRaiz_%d.json" % n, encoding="utf-8"))
    _, como_foi = unreal.GeometryScript_AssetUtils.copy_mesh_to_skeletal_mesh(
        malha_com_pesos("LoboRaiz", mapas_do_pelo("_%d" % n), de_longe, "_%d" % n), sk_lobo,
        por_campos(unreal.GeometryScriptCopyMeshToAssetOptions(), enable_recompute_normals=False, enable_recompute_tangents=True), por_campos(unreal.GeometryScriptMeshWriteLOD(), lod_index=n))
    if como_foi != unreal.GeometryScriptOutcomePins.SUCCESS:
        raise RuntimeError("não pus o corpo de longe %d: %s" % (n, como_foi))
unreal.log_warning("[PC-15] SK_LoboRaiz: %s pontos em cada nível de detalhe" % [unreal.get_default_object(niveis_).get_num_verts(sk_lobo, n) for n in range(4)])
por_campos(sk_lobo, physics_asset=None, post_process_anim_blueprint=None)       # os do Manny são de quem anda em pé
biblioteca.save_loaded_asset(sk_lobo)

DESCANSO = {n: tuple(d["r"]) for n, d in FICHAS["LoboRaiz"]["esqueleto"].items()}
# A bacia da animação é escrita na altura da do Manny: a Unreal a leva para a altura da de quem se mexe.
DA_BACIA = 95.92 / math.sqrt(dot(lobo.JUNTAS["pelvis"], lobo.JUNTAS["pelvis"]))
# A Unreal estica o lugar de cada osso da animação pela razão entre o osso do corpo e o do Manny, sem virá-lo. Aqui se faz a conta ao contrário, e sai o
# lugar certo no jogo; com o do lobo, sem ela, ele saía esticado. Os que o Manny não tem não passam por ela, e vai o deles.
_poses = unreal.AnimPoseExtensions
_repouso = _poses.get_reference_pose(esqueleto)
_do_lobo = lobo.locais({n: (lobo.JUNTAS[n], (0.0, 0.0, 0.0, 1.0)) for n in lobo.PAIS}, DESCANSO)
DO_MANNY = {}
for n in lobo.PAIS:
    if n not in ("root", "pelvis") and n not in lobo.SOLTOS:
        v = _poses.get_bone_pose(_repouso, n, unreal.AnimPoseSpaces.LOCAL).translation
        v, dele = (v.x, v.y, v.z), _do_lobo[n][0]
        DO_MANNY[n] = math.sqrt(dot(v, v) / dot(dele, dele))


def do_lobo(pose):
    """A pose do Tools/lobo.py no formato do gravar. As patas de trás vão também nos ossos que o ajuste dos pés segue."""
    saida = {}
    for n, (onde, virou) in lobo.locais(pose, DESCANSO).items():
        if n in DO_MANNY:
            onde = tuple(x * DO_MANNY[n] for x in onde)
        saida[n] = (tuple(x * DA_BACIA for x in onde) if n == "pelvis" else onde, virou)
    for lado in "lr":
        onde, virou = pose["foot_" + lado]
        saida["ik_foot_" + lado] = (onde, vezes(virou, DESCANSO["foot_" + lado]))
    return saida


def gravar_o_lobo(nome):
    dura = max(1, round(lobo.duracao(nome) * 30)) / 30.0
    return gravar("A_LoboRaiz_" + nome, dura, lambda t: do_lobo(lobo.quadro(nome, t * lobo.duracao(nome))))


prender_os_pes_do_manny, prender_os_pes = prender_os_pes, lambda pose: pose         # os dele já vêm no lugar
DELE = {}
for nome in lobo.CENAS:
    DELE[nome] = montagem("AM_LoboRaiz_" + nome, gravar_o_lobo(nome), 0.04, 0.10, nome in lobo.SEGURA)
# duas voltas do cambaleio: o tonto dura 3 s (Data) e o jogo não repete a montagem
DELE["Tonto"] = montagem("AM_LoboRaiz_Tonto", gravar("A_LoboRaiz_Tonto", 3.2, lambda t: do_lobo(lobo.quadro("Tonto", t * 3.2))), 0.15, 0.15, True)
PASSOS = {}


def com_o_lobo(origem):
    """A animação do lobo que faz o papel desta do Manny no cérebro de animação."""
    chamado = origem.get_name()
    nome = "Parado" if "Idle" in chamado else "Andar" if "Walk" in chamado else "Correr" if "Run" in chamado or "Jog" in chamado else "NoAr" if "Jump" in chamado or "Fall" in chamado else "Parado"
    if nome not in PASSOS:
        PASSOS[nome] = por_campos(gravar_o_lobo(nome), loop=True)
        biblioteca.save_loaded_asset(PASSOS[nome])
    return PASSOS[nome]


ANDAR_DE = trecho("montar-pc09.py", "# ── 6. Andar, correr e pular com o bastão", "# ── 7. O vento")
exec(ANDAR_DE.split("andar_do_manny = ", 1)[0].split("def com_o_bastao")[0] + "andar_do_manny = " + ANDAR_DE.split("andar_do_manny = ", 1)[1]
     .replace("_Shen", "_LoboRaiz").replace("abp_shen", "abp_lobo").replace("com_o_bastao", "com_o_lobo"))
prender_os_pes = prender_os_pes_do_manny
if set(PASSOS) != {"Parado", "Andar", "Correr", "NoAr"}:
    raise RuntimeError("o cérebro de animação do Manny mudou: o lobo ficou só com %s" % sorted(PASSOS))
# — até aqui o lobo —
# O Guarda anda como o Shen, com a lança no porte.
exec(ANDAR_DE.replace("_Shen", "_GuardaDaTorre").replace("abp_shen", "abp_guarda"))

# ── 4. A alma: o corpo de fumaça azul e a voz que voa ────────────────────────────────────────────────────────
exec(trecho("montar-pc09.py", "# ── 7. O vento e a poeira do bastão", "m_rastro = material("))      # RAJADA, ADITIVO e o ruído
exec("class Fita" + DO_09.split("class Fita")[1].split("# Presa na mão")[0])
exec("class Luz" + DO_12.split("class Luz")[1].split("# A brasa por dentro")[0])                # e APAGA, a curva do clarão que morre
exec("def em_outra_cor(" + do_82.split("def em_outra_cor(")[1].split("\n\n\n")[0])
exec("def do_lugar(" + do_13.split("def do_lugar(")[1].split("\n\n\n")[0])
exec(em_outra_cor(trecho("montar-pc07.py", "# ── 3. A fumaça", "ADITIVO = dict("), ("float3(0.022, 0.008, 0.042)", "float3(0.008, 0.030, 0.075)"),
                  ("float3(0.018, 0.014, 0.024)", "float3(0.010, 0.016, 0.028)"), ("float3(0.15, 0.12, 0.18)", "float3(0.085, 0.135, 0.200)")))
m_fumaca = material("M_Alma_Fumaca", de_nuvem, blend_mode=unreal.BlendMode.BLEND_TRANSLUCENT, translucency_lighting_mode=unreal.TranslucencyLightingMode.TLM_SURFACE)
m_brasa = carregar(EFEITOS + "/M_Sopro_Brasa")          # a Luz nasce de uma partícula, e ela pede um material
m_centelha = material("M_Alma_Centelha", de_luz("float m = saturate(1 - length(UV * 2 - 1)); return float3(0.25, 0.62, 1) * m * m * 12 * (1 - Idade * Idade) * Forca;", 3.0), **ADITIVO)
# A voz: um arco fino de luz que treme, sem miolo.
m_voz = material("M_Alma_Voz", de_luz("""
float2 p = UV * 2 - 1;
float r = length(p), treme = 0.05 * sin(atan2(p.y, p.x) * 9 + Idade * 26 + Sorte * 6.28);
float aro = exp(-pow((r - 0.74 + treme) * 15, 2)) + 0.45 * exp(-pow((r - 0.50 - treme) * 13, 2));
return (float3(0.10, 0.42, 1) * aro * 3.4 + float3(0.65, 0.9, 1) * pow(aro, 5) * 3) * (1 - Idade) * smoothstep(0.0, 0.15, Idade) * Forca;
""", 3.0), **ADITIVO)
exec("VULTO = " + do_13.split("VULTO = ")[1].split("\n\n\n")[0])
exec(em_outra_cor("def de_sombra_viva(" + do_13.split("def de_sombra_viva(")[1].split("\n\n\n")[0], ("float3(0.05, 0.55, 0.14)", "float3(0.07, 0.36, 1.0)"),
                  ("float3(0.006, 0.010, 0.007)", "float3(0.030, 0.050, 0.085)"), ("fio * 1.5 + 0.18", "fio * 1.5 + 0.30")))
m_alma = material("M_CorpoDeAlma", de_sombra_viva, blend_mode=unreal.BlendMode.BLEND_MASKED, two_sided=True, opacity_mask_clip_value=0.33)


def de_olho_aceso(m):
    me.set_material_usage(m, unreal.MaterialUsage.MATUSAGE_SKELETAL_MESH)
    me.connect_material_property(conta(m, "return float3(0.45, 0.80, 1) * (11 + 3 * sin(Tempo * 5.3) * sin(Tempo * 3.1));", TRES, {"Tempo": (no(m, unreal.MaterialExpressionTime, -700, 0), "")}, 0), "",
                                 unreal.MaterialProperty.MP_EMISSIVE_COLOR)


m_olho_da_alma = material("M_Alma_Olhos", de_olho_aceso, shading_model=unreal.MaterialShadingModel.MSM_UNLIT)

s = sistema("NS_CorpoDeAlma")
Emissor(s, "Fumaca", "Fountain", m_fumaca).por("SpawnRate", SpawnRate=26.0).corpo(
    (0.7, 1.5), (30.0, 66.0), 34.0, (0.0, 30.0), peso=60.0, freio=1.0, cresce=(0.7, 1.7), forca=0.55)
Emissor(s, "Centelhas", "Fountain", m_centelha).por("SpawnRate", SpawnRate=10.0).corpo((0.7, 1.6), (1.0, 2.2), 44.0, (5.0, 40.0), peso=80.0, freio=1.0)
ns_corpo_de_alma = fechar(s)
s = sistema("NS_AlmaFerida")
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=9).corpo((0.35, 0.8), (26.0, 58.0), 10.0, (60.0, 300.0), peso=50.0, freio=3.0, cresce=(0.7, 1.9), forca=0.8)
Emissor(s, "Centelhas", "OmnidirectionalBurst", m_centelha).por(RAJADA, Spawn_Count=22).corpo((0.25, 0.7), (1.2, 2.8), 6.0, (120.0, 520.0), peso=120.0, freio=2.0)
ns_alma_ferida = fechar(s)
s = sistema("NS_AlmaSome")
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=30).corpo((0.5, 1.2), (60.0, 120.0), 40.0, (40.0, 260.0), peso=70.0, freio=2.6, cresce=(0.8, 1.8), forca=1.0)
Emissor(s, "Centelhas", "OmnidirectionalBurst", m_centelha).por(RAJADA, Spawn_Count=40).corpo((0.4, 1.1), (1.2, 3.0), 45.0, (40.0, 260.0), peso=160.0, freio=1.6)
ns_alma_some = fechar(s)
# Três aros por vez, cada um maior que o outro, e a fumaça que eles arrastam.
s = sistema("NS_Lamento")
Emissor(s, "Voz", "Fountain", m_voz).por("SpawnRate", SpawnRate=16.0).corpo((0.35, 0.45), (70.0, 90.0), 1.0, (0.0, 5.0), cresce=(0.6, 1.7), forca=1.0)
Emissor(s, "Fumaca", "Fountain", m_fumaca).por("SpawnRate", SpawnRate=34.0).corpo((0.4, 0.9), (24.0, 46.0), 14.0, (0.0, 40.0), peso=30.0, cresce=(0.8, 1.7), forca=0.55)
Emissor(s, "Centelhas", "Fountain", m_centelha).por("SpawnRate", SpawnRate=45.0).corpo((0.3, 0.8), (1.0, 2.4), 20.0, (10.0, 90.0), peso=40.0, freio=1.0)
ns_lamento = fechar(s)
s = sistema("NS_LamentoAcerta")
Emissor(s, "Voz", "OmnidirectionalBurst", m_voz).por(RAJADA, Spawn_Count=2).corpo((0.28, 0.40), (150.0, 210.0), 2.0, (0.0, 4.0), cresce=(0.4, 1.5), forca=1.3)
Emissor(s, "Fumaca", "OmnidirectionalBurst", m_fumaca).por(RAJADA, Spawn_Count=12).corpo((0.35, 0.8), (30.0, 60.0), 10.0, (80.0, 320.0), peso=40.0, freio=3.0, cresce=(0.8, 1.8), forca=0.7)
Emissor(s, "Centelhas", "OmnidirectionalBurst", m_centelha).por(RAJADA, Spawn_Count=30).corpo((0.25, 0.7), (1.2, 3.0), 6.0, (160.0, 620.0), freio=2.0)
Luz(s, "Luz", 0.24, 420.0, 320.0, APAGA, cor=(0.18, 0.50, 1.0))
ns_lamento_acerta = fechar(s)
bp_lamento, padrao = blueprint("BP_Lamento", EFEITOS, unreal.PDSProjetil)
padrao.get_editor_property("esfera").set_editor_property("sphere_radius", 40.0)
padrao.get_editor_property("efeito").set_editor_property("asset", ns_lamento)
por_campos(padrao.get_editor_property("luz"), light_color=unreal.Color(r=90, g=165, b=255, a=255), attenuation_radius=600.0)
por_campos(padrao, intensidade_da_luz=5000.0, tremeluzir=0.3, efeito_de_impacto=ns_lamento_acerta, som_de_disparo=SOM["S_Lamento"], som_de_impacto=SOM["S_Lamento_Acerta"])
guardar(bp_lamento)

# ── 5. Cada efeito e cada som na sua hora ────────────────────────────────────────────────────────────────────
for nome in ("avisos", "soa"):
    exec("def %s(" % nome + DO_09.split("def %s(" % nome)[1].split("\n\n\n")[0])
exec("def toca(" + DO_12.split("def toca(")[1].split("\n\n\n")[0])
GIRO = levar(((0, 0, 1), (1, 0, 0), (0, 1, 0)), (NA_MAO, ATRAVES, cruz(NA_MAO, ATRAVES)))
ns_rastro = carregar(EFEITOS + "/NS_RastroDoBastao")


def da_ponta(de, ate):
    """O fio que a ponta da lança deixa no ar."""
    return (de, ate - de, ns_rastro, dict(socket_name="hand_r", location_offset=unreal.Vector(*mais(NO_PUNHO, NA_MAO, 150.0)), rotation_offset=unreal.Quat(*GIRO).rotator()))


avisos(estocada, da_ponta(0.13, 0.30), toca("S_Bastao_Vento", 0.13, 0.9), toca("S_Folego_Solta", 0.18, 0.6))
avisos(varrida, da_ponta(0.15, 0.44), toca("S_Bastao_Vento", 0.16, 1.0), toca("S_Bastao_Vento", 0.30, 0.8), toca("S_Pano_2", 0.12, 0.6))
avisos(carga, da_ponta(0.17, 0.45), toca("S_Bastao_Vento", 0.18, 1.0), toca("S_Folego_Solta", 0.22, 0.8), toca("S_Passo_1", 0.20, 0.8))
avisos(toque, toca("S_Pano_1", 0.04, 0.5), toca("S_Folego_Solta", 0.16, 0.5))
avisos(lamento, toca("S_Pano_1", 0.05, 0.5))           # a voz é a do projétil (SomDeDisparo)
# As vozes do lobo são gravações de cachorro, em várias versões; a de dor, a de morte e a da ronda são do componente de som.
DO_LOBO = {nome: [importar("Art/Sons/S_Lobo_%s_%d.wav" % (nome, n + 1), SONS, "S_Lobo_%s_%d" % (nome, n + 1)) for n in range(quantos)]
           for nome, quantos in dict(Rosna=4, Morde=4, Salta=3, Gane=4, Morre=2, Ronda=5, Pata=4).items()}
for onda in sum(DO_LOBO.values(), []):
    onda.set_editor_property("sound_class_object", carregar(SONS + "/SC_Efeitos"))
    biblioteca.save_loaded_asset(onda)


def sorteia(nome, quando, volume=1.0, **mais_):
    return (quando, None, DO_LOBO[nome], dict(volume=volume, **mais_))


avisos(DELE["Mordida"], sorteia("Rosna", 0.0, 0.8), sorteia("Morde", 0.12))
avisos(DELE["Salto"], sorteia("Salta", 0.06), sorteia("Morde", 0.42, 0.8))
avisos(DELE["Atingido"])
avisos(DELE["Morto"], toca("S_Corpo_Cai", 0.72, 0.8))
for nome in ("Andar", "Correr"):        # cada pata soa quando começa a carregar o peso
    avisos(PASSOS[nome], *[sorteia("Pata", de * PASSOS[nome].get_play_length(), 0.8, pata=True) for de, _ in lobo.PISA.values()])

# ── 6. Os três ───────────────────────────────────────────────────────────────────────────────────────────────
E = unreal.PDSEstado
exec("def escala_de(" + do_13.split("def escala_de(")[1].split("\n\n\n")[0])
da_sombra = unreal.get_default_object(carregar(LUTADORES + "/BP_Sombra").generated_class()).get_editor_property("combate")


def poses(**de):
    return {getattr(E, estado): por_campos(unreal.PDSPose(), montagem=m) for estado, m in de.items()}


bp_guarda, padrao = blueprint("BP_GuardaDaTorre", LUTADORES, unreal.PDSInimigo)
corpo_de_manny(padrao, None, escala_de("guardaDaTorre"))
por_campos(padrao.get_editor_property("mesh"), skeletal_mesh_asset=carregar(SK["GuardaDaTorre"]), override_materials=[], anim_class=abp_guarda.generated_class())
por_campos(padrao, id_do_lutador="guardaDaTorre")
por_campos(padrao.get_editor_property("combate"), montagens={"soco1": estocada, "soco2": varrida, "investida": carga}, montagem_atingido=atingido, montagem_bloqueio=bloqueio,
           montagem_finalizado=finalizado, montagens_ao_ser_finalizado=da_sombra.get_editor_property("montagens_ao_ser_finalizado"),
           poses=poses(AGARRADO=agarrado, ARREMESSADO=no_ar_, LANCADO=no_ar_, CAIDO=caido, MORTO=caido, LEVANTANDO=levantando, TONTO=tonto_, DEFENDENDO=defesa))
dar_som(padrao)
unreal.BlueprintEditorLibrary.compile_blueprint(bp_guarda)
da_lanca = [tinta(n, *cores, pasta=EFEITOS) for n, cores in (
    ("MI_LancaHaste", ((0.055, 0.020, 0.012), (0.30, 0.14, 0.07), 0.38)), ("MI_LancaBronze", ((0.42, 0.27, 0.11), (0.0, 0.0, 0.0), 0.40, 1.0)),
    ("MI_LancaAco", ((0.52, 0.53, 0.55), (0.0, 0.0, 0.0), 0.22, 1.0)), ("MI_LancaCrina", ((0.34, 0.012, 0.010), (0.5, 0.05, 0.03), 0.75)))]
por_campos(vestir(bp_guarda, "Lanca", sm_lanca, "hand_r", "hand_r", da_lanca), relative_location=unreal.Vector(*NO_PUNHO), relative_rotation=unreal.Quat(*GIRO).rotator())
guardar(bp_guarda)

bp_alma, padrao = blueprint("BP_AlmaPresa", LUTADORES, unreal.PDSInimigo)
corpo_de_manny(padrao, None, escala_de("almaPresa"))
sk_alma = carregar(SK["AlmaPresa"])
# tudo vira fumaça, menos os olhos e o ferro dos grilhões, que a prende
de_fumaca = [{"Brilho": m_olho_da_alma, "Laminas": m.get_editor_property("material_interface")}.get(str(m.get_editor_property("material_slot_name")), m_alma) for m in sk_alma.get_editor_property("materials")]
por_campos(padrao.get_editor_property("mesh"), skeletal_mesh_asset=sk_alma, override_materials=de_fumaca, anim_class=carregar(MANNY + "/Unarmed/ABP_Unarmed").generated_class())
por_campos(padrao, id_do_lutador="almaPresa", efeito_de_sumir=ns_alma_some, som_de_sumir=SOM["S_Alma_Some"])
por_campos(padrao.get_editor_property("combate"), montagens={"soco1": toque, "lamento": lamento}, projeteis={"lamento": bp_lamento.generated_class()}, osso_do_projetil="head",
           **{c: da_sombra.get_editor_property(c) for c in ("montagem_atingido", "montagem_bloqueio", "montagem_finalizado", "poses", "montagens_ao_ser_finalizado")})
por_campos(padrao.get_editor_property("sangue"), tipo_de_corpo=unreal.PDSCorpo.SOMBRA, efeito_da_fumaca=ns_alma_ferida)
dar_som(padrao)
# o corte dos outros vem com as partes (montar-pc11.py); ela não perde nenhuma, e a lâmina só rasga o ar
por_campos(padrao.get_editor_property("som"), impacto_de_corte=[carregar(SONS + "/S_Pano_%d" % n) for n in (1, 2, 3)])
unreal.BlueprintEditorLibrary.compile_blueprint(bp_alma)


def fumaca_no_corpo(bp):
    """A fumaça que sobe dela o tempo todo, presa no peito."""
    corpo_ = None
    for alca in subobjetos.k2_gather_subobject_data_for_blueprint(bp):
        dados = F.get_data(alca)
        if str(F.get_variable_name(dados)) == "Fumaca":
            return F.get_associated_object(dados)
        if isinstance(F.get_associated_object(dados), unreal.SkeletalMeshComponent):
            corpo_ = alca
    alca, erro = subobjetos.add_new_subobject(unreal.AddNewSubobjectParams(parent_handle=corpo_, new_class=unreal.NiagaraComponent.static_class(), blueprint_context=bp))
    if not erro.is_empty():
        raise RuntimeError("não pus a fumaça na alma: %s" % erro)
    subobjetos.rename_subobject(alca, unreal.Text("Fumaca"))
    return F.get_associated_object(F.get_data(alca))


por_campos(fumaca_no_corpo(bp_alma), asset=ns_corpo_de_alma, relative_location=unreal.Vector(0, 0, 105))
guardar(bp_alma)

bp_lobo, padrao = blueprint("BP_LoboRaiz", LUTADORES, unreal.PDSInimigo)
corpo_de_manny(padrao, None, escala_de("loboRaiz"))
por_campos(padrao.get_editor_property("mesh"), skeletal_mesh_asset=sk_lobo, override_materials=[], anim_class=abp_lobo.generated_class())
# O corpo dele no jogo vai de 27 cm atrás do meio da cápsula (fora o rabo) a 98 cm adiante, com a escala de 0,9.
por_campos(padrao, id_do_lutador="loboRaiz", anda_de_frente=True, ritmo_rodeando=300.0 / 700.0, corpo_adiante=75.0, corpo_atras=12.0, raio_do_corpo=26.0, velocidade_de_giro=360.0, pelo_ao_vento=True)
por_campos(padrao.get_editor_property("character_movement"), rotation_rate=unreal.Rotator(0.0, 0.0, 520.0))
por_campos(padrao.get_editor_property("combate"), montagens={"soco1": DELE["Mordida"], "investida": DELE["Salto"]}, montagem_atingido=DELE["Atingido"], montagem_finalizado=DELE["Morto"],
           montagens_ao_ser_finalizado={},
           poses=poses(AGARRADO=DELE["Agarrado"], ARREMESSADO=DELE["Lancado"], LANCADO=DELE["Lancado"], CAIDO=DELE["Caido"], MORTO=DELE["Morto"], LEVANTANDO=DELE["Levantar"], TONTO=DELE["Tonto"]))
dar_som(padrao)
por_campos(padrao.get_editor_property("som"), voz_de_dor=DO_LOBO["Gane"], voz_de_morte=DO_LOBO["Morre"], voz_de_ronda=DO_LOBO["Ronda"])
guardar(bp_lobo)

# O corte e o sangue de quem é de carne (montar-pc11.py).
PARTES = "/Game/PunhosDeShaolin/Partes"
DO_CLA = ("GuardaDaTorre", "LoboRaiz")
m_carne, m_osso, m_respingo, m_poca, ns_jato, ns_toco, ns_queima, ns_pingo = (carregar(EFEITOS + "/" + n) for n in (
    "M_Carne", "M_Osso", "M_Sangue_Respingo", "M_Sangue_Poca", "NS_Sangue_Jato", "NS_Sangue_Toco", "NS_Queima", "NS_Sangue_Pingo"))
exec(trecho("montar-pc11.py", "# ── 3. As partes", "unreal.log(").replace('(*DO_CLA, "Long", "Shen")', "DO_CLA"))

# ── 7. Quem os chama ─────────────────────────────────────────────────────────────────────────────────────────
# As fases 2 a 4 ainda não têm mapa (PC-90 em diante): por enquanto, quem os conhece é o diretor do Pátio.
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPAS + "/L_Fase1_Patio")
diretor = unreal.GameplayStatics.get_actor_of_class(mundo, unreal.PDSDiretorDaFase)
diretor.set_editor_property("inimigos", {**{str(k): v for k, v in diretor.get_editor_property("inimigos").items()}, "loboRaiz": bp_lobo.generated_class(),
                                         "almaPresa": bp_alma.generated_class(), "guardaDaTorre": bp_guarda.generated_class()})
if not unreal.EditorLoadingAndSavingUtils.save_map(mundo, MAPAS + "/L_Fase1_Patio"):
    raise RuntimeError("não consegui salvar o L_Fase1_Patio")
unreal.log_warning("[PC-15] montados o Lobo-Raiz (%d movimentos), a Alma Presa e o Guarda da Torre." % (len(DELE) + len(PASSOS)))

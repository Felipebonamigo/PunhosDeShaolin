# PUNHOS DE SHAOLIN — a passagem do Pátio ao Bambuzal, sem carregamento (PC-100): o portão dos três sinos e a descida em curva. A planta é a
# Tools/planta_da_passagem.py. Depois do montar-pc08.py, montar-pc83.py, montar-pc99.py e montar-pc100.py (usa as peças deles).
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-passagem.py
# Pode rodar de novo. Escreve o L_Passagem1 e liga os três mapas: o Pátio carrega a passagem assim que começa, e o portão carrega o Bambuzal.
# A lua, a névoa e o fundo da passagem são os do Bambuzal, no mesmo lugar do mundo: na segunda troca, nada muda na tela.
import os

import unreal

DO_08 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc08.py", encoding="utf-8").read()
exec(DO_08.split("TEMPLO, ITENS, PATIO, FUNDO =")[0])
import planta_da_passagem as planta      # noqa: E402

TEMPLO, ITENS, PATIO, FUNDO = ("/Game/PunhosDeShaolin/" + p for p in ("Templo", "Itens", "Patio", "Fundo"))
DO_PATIO, DO_BAMBUZAL, MAPA = MAPAS + "/L_Fase1_Patio", MAPAS + "/L_Fase2_Floresta", MAPAS + "/L_Passagem1"
CORES = {"Pedra": carregar(PATIO + "/M_PC02_PedraSeca"), "Reboco": carregar(PATIO + "/M_PC02_Reboco"), "Laca": carregar(PATIO + "/M_PC02_Madeira"),
         "Terra": carregar(TEMPLO + "/MI_TemploTerra")}
MALHAS = {n: carregar(TEMPLO + "/" + n) for n in sorted({p["nome"] for p in planta.LUGAR.PECAS} | {"SM_Sino", "SM_FolhaDoPortao"})}
cubo, plano = (carregar("/Engine/BasicShapes/" + n) for n in ("Cube", "Plane"))
fogo_, tremula = carregar(PATIO + "/M_PC02_Chama"), carregar(PATIO + "/LF_PC02_Fogo")
s_fogo, s_sino, s_abrir = (carregar(SONS + "/" + n) for n in ("S_Fogo", "S_Sino", "S_Tronco_Rola"))
atores = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
exec("def ator(" + DO_08.split("def ator(")[1].split("for n, p in enumerate(planta.PECAS):")[0])
exec("def invisivel(" + open(RAIZ + "Tools/montar-pc99.py", encoding="utf-8").read().split("def invisivel(")[1].split("# ── 1. O bambuzal")[0])
DO_AMBIENTE = {"PC02_Lua", "PC02_Atmosfera", "PC02_Ceu", "PC02_Nevoa", "PC02_Imagem", "Luz_Dos_Lutadores", "Som_Da_Noite"}


def abrir(mapa):
    mundo_ = unreal.EditorLoadingAndSavingUtils.load_map(mapa)
    todos = atores.get_all_level_actors()
    fundo = [a for a in todos if a.get_actor_label().startswith("Fundo_")]
    if not fundo:
        raise RuntimeError(mapa + " não tem o fundo pintado")
    for a in fundo:                     # o diretor apaga e acende pela etiqueta
        a.set_editor_property("tags", [unreal.Name("Ambiente")])
    diretores = [a for a in todos if isinstance(a, unreal.PDSDiretorDaFase)]
    if len(diretores) != 1:
        raise RuntimeError("%s tem %d diretores" % (mapa, len(diretores)))
    return mundo_, todos, diretores[0]


def salvar(mundo_, mapa):
    if not unreal.EditorLoadingAndSavingUtils.save_map(mundo_, mapa):
        raise RuntimeError("não consegui salvar " + mapa)


# Nasce do zero: salvar por cima do mapa de antes às vezes falha.
if os.path.exists(CONTEUDO + "Mapas/L_Passagem1.umap"):
    os.remove(CONTEUDO + "Mapas/L_Passagem1.umap")

# ── 1. Do Bambuzal ficam só a noite e o fundo, levados para onde ele vai estar ──────────────────────────────────────
mundo, todos, _ = abrir(DO_BAMBUZAL)
import planta_da_floresta               # noqa: E402
ultima = len(planta_da_floresta.BEIRAS) - 1     # as duas do fim da lista fecham o caminho: a do começo e a do fim
parede = next(a for a in todos if a.get_actor_label() == "Beira_%03d" % (ultima - 1))
if abs(parede.get_actor_location().x + 400) > 1:
    raise RuntimeError("a Beira_%03d não é a parede do começo" % (ultima - 1))
parede.set_editor_property("tags", [unreal.Name("ParedeDoComeco")])       # some quando se chega pela passagem
salvar(mundo, DO_BAMBUZAL)
x, y = planta.no_mapa(planta.ZERO_DO_BAMBUZAL)
BAMBUZAL = unreal.Transform(unreal.Vector(x, y, planta.ALTURA_DO_BAMBUZAL), unreal.Rotator(0, 0, planta.rumo(planta.ZERO_DO_BAMBUZAL)))
fica = [a for a in todos if a.get_actor_label() in DO_AMBIENTE or a.get_actor_label().startswith("Fundo_")]
atores.destroy_actors([a for a in todos if a not in fica and not isinstance(a, unreal.WorldSettings)])
for a in fica:
    if not isinstance(a, unreal.WorldSettings):
        a.root_component.set_mobility(unreal.ComponentMobility.MOVABLE)
        a.set_actor_transform(unreal.MathLibrary.compose_transforms(a.get_actor_transform(), BAMBUZAL), False, False)

# ── 2. O lugar ───────────────────────────────────────────────────────────────────────
por_o_lugar(planta.LUGAR)
invisivel("Piso", dict(onde=(2310, 0, -50), tamanho=(1860, 1300, 100), giro=0), False)
sinos = []
for nota, eixo, escala, gancho in sorted(planta.SINOS):
    x, y = planta.no_mapa(eixo, planta.LADO_DO_SINO)
    s = ator(unreal.PDSSinoDoPortao, "Sino_%d" % nota, (x, y, 130))
    por_campos(s, nota=nota, som=s_sino)
    por_campos(s.get_editor_property("malha"), static_mesh=MALHAS["SM_Sino"], relative_location=unreal.Vector(0, 0, gancho - 130),
               relative_scale3d=unreal.Vector(escala, escala, escala))
    sinos.append(s)
portao = ator(unreal.PDSPortaoDosSinos, "Portao", (planta.PORTAO, 0, 0))
por_campos(portao, sinos=sinos, som_do_sino=s_sino, som_de_abrir=s_abrir, onde_fica_o_lugar=BAMBUZAL)
for nome, y, giro in (("folha_esquerda", -240, 90), ("folha_direita", 240, -90)):
    por_campos(portao.get_editor_property(nome), static_mesh=MALHAS["SM_FolhaDoPortao"], relative_location=unreal.Vector(0, y, 0),
               relative_rotation=unreal.Rotator(0, 0, giro), relative_scale3d=unreal.Vector(1.3, 1.3, 1.3))
for n, (y, escala) in enumerate(((-130, 0.42), (0, 0.32), (130, 0.24))):
    por_campos(portao.get_editor_property("sinos_do_portao")[n], static_mesh=MALHAS["SM_Sino"], relative_location=unreal.Vector(-62, y, 372),
               relative_scale3d=unreal.Vector(escala, escala, escala))
    por_campos(portao.get_editor_property("luzes_do_portao")[n], relative_location=unreal.Vector(-120, 0, -90))

# ── 3. O diretor da passagem ──────────────────────────────────────────────────────────────
diretor = ator(unreal.PDSDiretorDaFase, "Diretor", (0, 0, 0))
por_campos(diretor, fase=2, passagem=True, comprimento_da_passagem=float(planta.COMPRIMENTO), inclinacao_da_camera=planta.INCLINACAO,
           profundidade_da_arena=2.0 * planta.BEIRA - 160.0, tocar_cenas=False, mostrar_arena=False, caminho_com_curva=True,
           inimigos={"sombra": carregar(LUTADORES + "/BP_Sombra").generated_class()},     # quem os sinos errados chamam
           classe_do_cha=carregar(ITENS + "/BP_Cha").generated_class(), classe_do_pergaminho=carregar(ITENS + "/BP_Pergaminho").generated_class())
caminho = diretor.get_editor_property("caminho")
caminho.set_spline_points([unreal.Vector(*p) for p in planta.CAMINHO], unreal.SplineCoordinateSpace.WORLD, True)
if caminho.get_number_of_spline_points() != len(planta.CAMINHO):
    raise RuntimeError("o caminho ficou com %d pontos" % caminho.get_number_of_spline_points())
for n, (inicio, fim_, mais, sobe, gira) in enumerate(planta.TRECHOS):
    meio = (inicio + fim_) / 2.0
    x, y = planta.no_mapa(meio)
    t = ator(unreal.PDSTrechoDaCamera, "Trecho_%d" % n, (x, y, planta.rampa(meio) + 150), (0, 0, planta.rumo(meio)))
    por_campos(t, distancia_extra=mais, inclinacao_extra=sobe, giro_extra=gira, inicio_no_eixo=inicio + planta.RECUO, fim_no_eixo=fim_ + planta.RECUO)
    t.get_editor_property("caixa").set_box_extent(unreal.Vector(min(400.0, (fim_ - inicio) / 2.0), 450, 150))
salvar(mundo, MAPA)
# O destino do portão só agora: antes de salvar com outro nome, o mapa aberto é o próprio Bambuzal, e a referência viraria a passagem.
mundo = unreal.EditorLoadingAndSavingUtils.load_map(MAPA)
portao = next(a for a in atores.get_all_level_actors() if isinstance(a, unreal.PDSPortaoDosSinos))
portao.set_editor_property("lugar_seguinte", carregar(DO_BAMBUZAL))
if portao.get_editor_property("lugar_seguinte").get_path_name().split(".")[0] != DO_BAMBUZAL:
    raise RuntimeError("o portão leva a " + portao.get_editor_property("lugar_seguinte").get_path_name())
salvar(mundo, MAPA)

# ── 4. O Pátio a chama ──────────────────────────────────────────────────────────────────
mundo, todos, diretor = abrir(DO_PATIO)
por_campos(diretor, lugar_seguinte=carregar(MAPA), onde_fica_o_lugar=unreal.Transform(unreal.Vector(*planta.ONDE_NO_PATIO), unreal.Rotator(0, 0, 0)))
salvar(mundo, DO_PATIO)
unreal.log_warning("[PC-100] Passagem montada: %d peças, %d pontos no caminho; o Bambuzal fica em %s." % (len(planta.LUGAR.PECAS), len(planta.CAMINHO), BAMBUZAL))

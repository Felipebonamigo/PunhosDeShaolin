# PUNHOS DE SHAOLIN — a reação imediata ao golpe e os pedaços de carne (pedidos do Felipe em 26/12/2026). Roda depois do montar-pc82.py.
# Antes, fora da Unreal:  blender -b --factory-startup -P Tools/blender/pedacos.py  →  Art/Pecas/SM_Pedaco_*.fbx
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/montar-reacao.py
# Pode rodar de novo. Quem refaz um lutador do zero (montar-pc05, 07, 09, 13, 15 e 82) apaga o que este põe: rodar este no fim.
# Cria em Content/PunhosDeShaolin:
#   Animacoes/  AM_Tranco_*: seis trancos das animações do Manny, por força e lado (Nucleo/PDSReacao.h escolhe)
#   Partes/     SM_Pedaco_* e BP_Pedaco_*
import json

import unreal

DO_12 = open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/montar-pc12.py", encoding="utf-8").read()
exec(DO_12.split("import unreal\n", 1)[1].split("# O que é refeito do zero")[0])

# ── 1. Os trancos ─────────────────────────────────────────────────────────────────────────────────────────────
def tranco(nome, fonte):
    anim = carregar(MANNY + "/Rifle/HitReact/MM_HitReact_" + fonte)
    fabrica = unreal.AnimMontageFactory()
    por_campos(fabrica, source_animation=anim, target_skeleton=anim.get_editor_property("skeleton"))
    m = criar("AM_Tranco_" + nome, ANIMS, unreal.AnimMontage, fabrica)
    # A saída é suave (volta à guarda sem estalo); a entrada quem manda é o jogo, seca.
    por_campos(m, blend_out=por_campos(unreal.AlphaBlend(), blend_time=0.15))
    biblioteca.save_loaded_asset(m, only_if_is_dirty=False)
    return m


# Só as que saem do lugar depressa. Medido, quanto a cabeça anda até o 5º quadro (EntradaDaReacao): Lgt_01 8 cm, Lgt_02 8, Med_02 11,
# Med_01 13, Hvy_01 9, Back_Med_01 7; a Lgt_03 anda 2 e a Lgt_04 3, e com elas o golpe parecia não ter pegado.
leves = [tranco("Leve_1", "Front_Lgt_01"), tranco("Leve_2", "Front_Lgt_02"), tranco("Leve_3", "Front_Med_02")]
fortes = [tranco("Forte_1", "Front_Med_01"), tranco("Forte_2", "Front_Hvy_01")]
costas = [tranco("Costas", "Back_Med_01")]

# ── 2. Os pedaços ─────────────────────────────────────────────────────────────────────────────────────────────
PARTES = "/Game/PunhosDeShaolin/Partes"
FICHAS = json.load(open(RAIZ + "Art/Pecas/pecas.json", encoding="utf-8"))
das_malhas = unreal.get_default_object(unreal.StaticMeshEditorSubsystem)
m_carne, m_osso, m_respingo, ns_pingo = (carregar(EFEITOS + "/" + n) for n in ("M_Carne", "M_Osso", "M_Sangue_Respingo", "NS_Sangue_Pingo"))
pedacos = []
for n in (1, 2, 3, 4):
    nome = "SM_Pedaco_%d" % n
    malha = peca_de_fora(nome, PARTES, FICHAS[nome]["lado"])
    encaixes = list(malha.get_editor_property("static_materials"))
    for encaixe in encaixes:
        por_campos(encaixe, material_interface=m_osso if str(encaixe.get_editor_property("material_slot_name")) == "Osso" else m_carne)
    malha.set_editor_property("static_materials", encaixes)
    das_malhas.remove_collisions(malha)
    das_malhas.add_simple_collisions(malha, unreal.ScriptCollisionShapeType.BOX)
    biblioteca.save_loaded_asset(malha, only_if_is_dirty=False)
    bp, padrao = blueprint("BP_Pedaco_%d" % n, PARTES, unreal.PDSParteArrancada)
    # Sem som: quatro caem juntos, e o som da parte arrancada já conta a queda.
    por_campos(padrao, material_da_mancha=m_respingo, tamanho_da_mancha=16.0, tempo_afundando=0.6)
    por_campos(padrao.get_editor_property("malha"), static_mesh=malha)
    por_campos(padrao.get_editor_property("pingo"), asset=ns_pingo)
    guardar(bp)
    pedacos.append(bp.generated_class())

# ── 3. Em cada lutador ────────────────────────────────────────────────────────────────────────────────────────
# O Shen e o Arqueiro seguram coisas com as duas mãos: ficam com o tranco próprio deles (montagem_atingido).
COM_AS_MAOS_CHEIAS = ("Shen", "Arqueiro", "GuardaDaTorre", "LoboRaiz")
feitos = []
for quem in ("Long", "Shen", "Sombra", "Garra", "Bruto", "Arqueiro", "MestreSombra", "GraoPresa", "Gigante", "Feiticeiro", "GuardaDaTorre", "AlmaPresa", "LoboRaiz"):
    if not biblioteca.does_asset_exist(LUTADORES + "/BP_" + quem):
        continue
    bp = carregar(LUTADORES + "/BP_" + quem)
    padrao = unreal.get_default_object(bp.generated_class())
    if quem not in COM_AS_MAOS_CHEIAS:
        por_campos(padrao.get_editor_property("combate"), trancos_leves=leves, trancos_fortes=fortes, trancos_nas_costas=costas)
    por_campos(padrao.get_editor_property("sangue"), pedacos=pedacos)
    guardar(bp)
    feitos.append(quem)
unreal.log_warning("[REACAO] 6 trancos, 4 pedaços, em %s" % ", ".join(feitos))

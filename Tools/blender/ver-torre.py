# PUNHOS DE SHAOLIN — mostra a planta da Torre do Feiticeiro (fase 4) pela câmera do jogo, sem a Unreal, com o ver-floresta.py e as peças do
# modelar-torre.py. Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/ver-torre.py -- <pasta> [eixo[a] ...]
import os
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [AQUI, os.path.dirname(AQUI)]
import planta_da_torre as floresta

for nome in ("SM_Penhasco", "SM_PisoDaPonte", "SM_PisoDaPorta", "SM_PisoDaGaleria", "SM_PisoDaEscada", "SM_PisoDoTerraco"):
    floresta.PECAS.append(dict(nome=nome, onde=(0, 0, 0), giro=0, escala=1, tomba=0))
floresta.PECAS.append(dict(nome="SM_MarDeNuvens", onde=(5000, 0, floresta.NUVENS), giro=0, escala=1, tomba=0))
floresta.peca("SM_FolhaDaPorta", floresta.PORTA, 0)
for n, (eixo, lado) in enumerate(floresta.SELOS):
    for nome in ("SM_SeloDaPorta", "SM_AroDoSelo", "SM_Desenho_%d" % n):
        floresta.peca(nome, eixo, lado, floresta.ALTURA_DO_SELO, floresta.GIRO_DO_SELO)
do_patio = open(os.path.join(AQUI, "ver-patio.py"), encoding="utf-8").read().replace('cor_do_calor(l["kelvin"])', 'l["cor"] or (1, 0.45, 0.15)').replace("lua.energy, lua.color, lua.angle = 0.55", "lua.energy, lua.color, lua.angle = 0.35")
texto = open(os.path.join(AQUI, "ver-floresta.py"), encoding="utf-8").read().split('sys.modules["planta_do_patio"]')[1]
for de, para in (('open(os.path.join(AQUI, "ver-patio.py"), encoding="utf-8").read()', "do_patio"), ("modelar-floresta", "modelar-torre"), ('["Veia"]', '["Verde"]'), ("(0.1, 1, 0.25, 1), 3", "(0.15, 1, 0.32, 1), 4"),
                 ('["100", "1250a", "2750a", "4500a", "6250a", "8000a", "9400"]', '["300", "1600", "2800", "4200", "5850a", "7350", "8950a"]'), ('"floresta_%s.png"', '"torre_%s.png"')):
    assert de in texto, de
    texto = texto.replace(de, para)
exec('sys.modules["planta_do_patio"]' + texto.replace("for parada in EXTRAS", 'cinabrio = bpy.data.materials["Cinabrio"].node_tree.nodes["Principled BSDF"]\ncinabrio.inputs["Emission Color"].default_value, cinabrio.inputs["Emission Strength"].default_value = (1, 0.16, 0.05, 1), 3\nfor parada in EXTRAS'))

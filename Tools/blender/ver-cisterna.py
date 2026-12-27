# PUNHOS DE SHAOLIN — mostra a planta da Cisterna dos Selos (fase 3) pela câmera do jogo, sem a Unreal, com o ver-floresta.py e as peças do
# modelar-cisterna.py. Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/ver-cisterna.py -- <pasta> [eixo[a] ...]
import os
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [AQUI, os.path.dirname(AQUI)]
import planta_da_cisterna as floresta

for n in range(6):
    floresta.PECAS.append(dict(nome="SM_Caverna_%d" % n, onde=(0, 0, 0), giro=0, escala=1, tomba=0))
floresta.PECAS.append(dict(nome="SM_AguaDaCisterna", onde=(0, 0, floresta.altura(4300) + floresta.AGUA[2]), giro=0, escala=1, tomba=0))
for eixo in floresta.GRADES:
    floresta.peca("SM_GradeDaCisterna", eixo, 0)
do_patio = open(os.path.join(AQUI, "ver-patio.py"), encoding="utf-8").read().replace('cor_do_calor(l["kelvin"])', 'l["cor"]').replace("lua.energy, lua.color, lua.angle = 0.55", "lua.energy, lua.color, lua.angle = 0.03")
texto = open(os.path.join(AQUI, "ver-floresta.py"), encoding="utf-8").read().split('sys.modules["planta_do_patio"]')[1]
for de, para in (('open(os.path.join(AQUI, "ver-patio.py"), encoding="utf-8").read()', "do_patio"), ("modelar-floresta", "modelar-cisterna"), ('["Veia"]', '["Alma"]'), ("(0.1, 1, 0.25, 1), 3", "(0.2, 0.55, 1, 1), 6"),
                 ('["100", "1250a", "2750a", "4500a", "6250a", "8000a", "9400"]', '["300", "1600", "2900", "4300", "5400", "6700a", "7700", "9300a"]'), ('"floresta_%s.png"', '"cisterna_%s.png"')):
    assert de in texto, de
    texto = texto.replace(de, para)
exec('sys.modules["planta_do_patio"]' + texto)

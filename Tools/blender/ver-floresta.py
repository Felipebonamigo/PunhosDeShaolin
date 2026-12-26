# PUNHOS DE SHAOLIN — mostra a planta do Bambuzal da Névoa (fase 2) pela câmera do jogo, sem a Unreal. Usa o ver-patio.py e as peças do
# modelar-floresta.py. Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/ver-floresta.py -- <pasta> [eixo[a] ...]
import os
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [AQUI, os.path.dirname(AQUI)]
import planta_da_floresta as floresta

for n in range(5):
    for nome in ("SM_Terreno_%d", "SM_Folhas_%d"):
        floresta.PECAS.append(dict(nome=nome % n, onde=(0, 0, 0), giro=0, escala=1, tomba=0))
floresta.PECAS.append(dict(nome="SM_Riacho", onde=(0, 0, 0), giro=0, escala=1, tomba=0))
floresta.PECAS = [p for p in floresta.PECAS if p["nome"] != "SM_Tronco"]
sys.modules["planta_do_patio"] = floresta
texto = open(os.path.join(AQUI, "ver-patio.py"), encoding="utf-8").read()
spec_ = "spec.loader.exec_module(templo)\n"
antes, depois = texto.split("for parada in PARADAS:")[0].split(spec_)
exec(antes + spec_)
s2 = importlib.util.spec_from_file_location("mata", os.path.join(AQUI, "modelar-floresta.py"))
mata = importlib.util.module_from_spec(s2)
s2.loader.exec_module(mata)
templo = mata.templo
templo.PECAS.update(mata.PECAS)
exec(depois)
veia = bpy.data.materials["Veia"].node_tree.nodes["Principled BSDF"]
veia.inputs["Emission Color"].default_value, veia.inputs["Emission Strength"].default_value = (0.1, 1, 0.25, 1), 3


def camera(eixo, arena):
    olha = eixo if arena else eixo + 200
    distancia, inclina, vira = (1250, planta.INCLINACAO - 10, 0) if arena else (900, planta.INCLINACAO, 0)
    for inicio, fim, mais, sobe, gira in planta.TRECHOS:
        peso = max(0.0, min(1.0, (olha - inicio + 200) / 400, (fim + 200 - olha) / 400))
        distancia, inclina, vira = distancia + mais * peso, inclina + sobe * peso, vira + (0 if arena else gira) * peso
    a, b = math.radians(inclina), math.radians(planta.rumo(olha) - 90 + vira)
    alvo = (*planta.no_mapa(olha), planta.altura(eixo) + 100)
    frente = (math.cos(a) * math.cos(b), math.cos(a) * math.sin(b), math.sin(a))
    return no_blender(*alvo), no_blender(*(p - f * distancia for p, f in zip(alvo, frente)))


for parada in EXTRAS[1:] or ["100", "1250a", "2750a", "4500a", "6250a", "8000a", "9400"]:
    arena, eixo = parada.endswith("a"), float(parada.rstrip("a"))
    alvo, cam.location = camera(eixo, arena)
    cam.rotation_euler = (alvo - cam.location).to_track_quat("-Z", "Y").to_euler()
    gente.location = no_blender(*planta.no_mapa(eixo), planta.altura(eixo) + 90)
    cena.render.filepath = os.path.join(PASTA, "floresta_%s.png" % parada)
    bpy.ops.render.render(write_still=True)

# PUNHOS DE SHAOLIN — mostra a planta da prova do caminho contínuo pela câmera do jogo, sem a Unreal. Usa o ver-patio.py.
# Uso, da raiz:  blender -b --factory-startup -t 4 -P Tools/blender/ver-caminho.py -- <pasta> [eixo[a] ...]     ("a": a câmera da arena)
import os
import sys

sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
import planta_do_caminho as caminho

for lista in ("PECAS", "BLOCOS", "LUZES", "FOGOS"):
    setattr(caminho, lista, getattr(caminho.PATIO, lista) + getattr(caminho.BAMBUZAL, lista))
for nota, eixo, escala, alto in caminho.SINOS:
    caminho.PECAS.append(dict(nome="SM_Sino", onde=(*caminho.no_mapa(eixo, caminho.LADO_DO_SINO), alto), giro=0, escala=escala, tomba=0))
for lado, giro in ((-1, 90), (1, -90)):
    caminho.PECAS.append(dict(nome="SM_FolhaDoPortao", onde=(caminho.PORTAO, lado * 240, 0), giro=giro, escala=1.3, tomba=0))
sys.modules["planta_do_patio"] = caminho
texto = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "ver-patio.py"), encoding="utf-8").read()
exec(texto.split("for parada in PARADAS:")[0])


def camera(eixo, arena):
    olha = eixo if arena else eixo + 200
    distancia, inclina, vira = (1250, planta.INCLINACAO - 10, 0) if arena else (900, planta.INCLINACAO, 0)
    for inicio, fim, mais, sobe, gira in planta.TRECHOS:
        peso = max(0.0, min(1.0, (olha - inicio + 200) / 400, (fim + 200 - olha) / 400))
        distancia, inclina, vira = distancia + mais * peso, inclina + sobe * peso, vira + (0 if arena else gira) * peso
    rumo = (planta.rumo(olha + 300) + planta.rumo(olha - 300)) / 2 - 90 + vira
    a, b = math.radians(inclina), math.radians(rumo)
    alvo = (*planta.no_mapa(olha), planta.altura(eixo) + 100)
    frente = (math.cos(a) * math.cos(b), math.cos(a) * math.sin(b), math.sin(a))
    return no_blender(*alvo), no_blender(*(p - f * distancia for p, f in zip(alvo, frente)))


for parada in EXTRAS[1:] or ["300", "1250a", "2100", "3500", "4400", "5300", "7700a", "8800"]:
    arena, eixo = parada.endswith("a"), float(parada.rstrip("a"))
    alvo, cam.location = camera(eixo, arena)
    cam.rotation_euler = (alvo - cam.location).to_track_quat("-Z", "Y").to_euler()
    gente.location = no_blender(*planta.no_mapa(eixo), planta.altura(eixo) + 90)
    cena.render.filepath = os.path.join(PASTA, "caminho_%s.png" % parada)
    bpy.ops.render.render(write_still=True)

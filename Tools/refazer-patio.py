# PUNHOS DE SHAOLIN — refaz só o mapa do Pátio do Templo (L_Fase1_Patio) com a planta_do_patio.py de agora, as peças e o fundo.
#   UnrealEditor-Cmd.exe PunhosDeShaolin.uproject -run=pythonscript -script=Tools/refazer-patio.py
# O montar-pc08.py inteiro também refaz o HUD, a Garra, o Bruto e as telas do jeito que eram no PC-08 e apaga o que os cartões seguintes puseram
# neles (o santuário, a pausa, os corpos do PC-82). Com o jogo já montado, usar este. Depois dele: montar-pc16.py, montar-pc104.py,
# montar-pc100.py e montar-passagem.py, que põem no mapa o que é deles.
import random

import unreal

PASTA_ = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"


def ler(nome):
    return open(PASTA_ + nome, encoding="utf-8").read()


def cortar(texto, de, ate):
    """O texto sem o que vai da marca `de` até antes da marca `ate`, que têm de aparecer uma vez só."""
    if texto.count(de) != 1 or texto.count(ate) != 1:
        raise RuntimeError("o script mudou: não achei %s e %s" % (de, ate))
    return texto.split(de)[0] + ate + texto.split(ate)[1]


DO_08 = cortar(cortar(ler("montar-pc08.py"), 'for velho in ("Interface/', "# ── 1. As peças do templo"), "# ── 2. A Garra e o Bruto", "# ── 5. O mapa")
antes, depois = DO_08.split("# ── 5. O mapa")
exec(antes)
INIMIGOS = {id_: carregar(LUTADORES + "/BP_" + nome) for id_, nome in (
    ("sombra", "Sombra"), ("mestreSombra", "MestreSombra"), ("garra", "Garra"), ("bruto", "Bruto"), ("arqueiro", "Arqueiro"), ("loboRaiz", "LoboRaiz"),
    ("almaPresa", "AlmaPresa"), ("guardaDaTorre", "GuardaDaTorre"))}
ITEM = {n: carregar(ITENS + "/" + n) for n in ("BP_Cha", "BP_Pergaminho")}
exec("# ── 5. O mapa" + depois)
# O piso até a borda da tela, para a câmera dos quatro (PC-10).
exec("# ── 4. O piso" + ler("montar-pc10.py").split("# ── 4. O piso")[1].split("unreal.log_warning(")[0])
unreal.log_warning("[PC-100] Mapa do Pátio refeito, com %d inimigos." % len(INIMIGOS))

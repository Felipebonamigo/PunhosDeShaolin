# PUNHOS DE SHAOLIN — o vídeo dos inimigos das fases 2 a 4 (PC-15, passo 7), na primeira arena do Pátio, um trecho por inimigo:
# -cenas=lobo (o bando), alma ou guarda, com o Long; com -Monge=Shen, com o Shen. Aproveita o Tools/gravar-pc82.py e roda como ele.
# O log diz o começo ("ROTEIRO") e o "FIM"; o som sai em Saved/Gravacao.
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/gravar-pc82.py", encoding="utf-8").read())
CONTROLES.update(lobo=1, alma=1, guarda=1)
CLA = [unreal.load_class(None, "/Game/PunhosDeShaolin/Lutadores/BP_%s.BP_%s_C" % (n, n)) for n in ("LoboRaiz", "AlmaPresa", "GuardaDaTorre")]
MONGE = "shen" if "-monge=shen" in unreal.SystemLibrary.get_command_line().lower() else "long"


def trecho_de(levas, limite):
    """`levas`: [(quem, [(x, y) contados da arena])]; cada leva entra quando a anterior quase acabou, para a arena seguir trancada."""
    def cena():
        yield from ate_a_luta(MONGE)
        p = e["long"]
        levar(ARENA + 12)
        comando("r.VSync 0")
        comando("t.MaxFPS 60")
        yield from ate(lambda: len(vivas()) >= 2, 12.0)
        da_onda = list(vivas())
        for i in da_onda:
            i.set_editor_property("ia_ligada", False)
            i.teleport(unreal.Vector(ARENA + 1100, onde(i).y, ALTURA), unreal.Rotator(0, 0, 180))
        levar(ARENA - 250)
        yield from quadros(ASSENTAR)
        yield from abrir_com_som()
        e["comeco"], socorros = agora(), 0
        for n, (quem, lugares) in enumerate(levas):
            for x, y in lugares:
                entrar(quem, ARENA + x, float(y))
            if n == 0:
                for i in da_onda:
                    i.destroy_actor()
            log("aos %.1f s, entram %d %s" % (agora() - e["comeco"], len(lugares), quem))
            sobra = 1 if n + 1 < len(levas) else 0
            socorros += yield from lutar(limite, lambda: len(vivas()) <= sobra)
        yield from quadros(2.0)
        guardar_o_som()
        log("FIM em %.1f s: vida %.0f, socorros %d" % (agora() - e["comeco"], vida(p), socorros))
    return cena


PARTES = {"lobo": (trecho_de([("LoboRaiz", [(700, -150), (780, 120), (-820, 0)]), ("LoboRaiz", [(850, 60), (-900, -180), (900, 220), (-820, 200)])], 18.0),),
          "alma": (trecho_de([("AlmaPresa", [(700, -120), (820, 180)]), ("AlmaPresa", [(-800, 0)])], 18.0),),
          "guarda": (trecho_de([("GuardaDaTorre", [(700, 0)]), ("GuardaDaTorre", [(-800, 120)])], 18.0),)}

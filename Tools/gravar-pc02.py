# PUNHOS DE SHAOLIN — o vídeo do pátio à noite (PC-02), jogado sozinho pelas ações do IMC_Luta: anda, corre, vira e
# para perto do braseiro. Antes do roteiro, mede o tempo de quadro com o Long parado (linha [PC-02] no log).
# Roda no jogo em janela, sem o editor:
#   UnrealEditor.exe PunhosDeShaolin.uproject /Game/PunhosDeShaolin/Mapas/L_PatioNoite -game -windowed -ResX=1920 -ResY=1080
#     -ExecCmds="py Tools/gravar-pc02.py"
# e o ffmpeg grava a janela, como no Tools/gravar-pc03.py. O log diz quando o roteiro começa.
import unreal

ENTRADA = "/Game/PunhosDeShaolin/Entrada/"
ACOES = {n: unreal.load_asset(ENTRADA + "IA_" + n) for n in ("Mover",)}
ASSENTAR, MEDIR = 12.0, 4.0   # segundos: sombreadores e Lumen assentam, depois a medida
# (x de destino em cm ou None, força do analógico ou segundos parado)
ROTEIRO = [(None, 0.8), (100, 0.45), (950, 1.0), (None, 1.0), (700, 0.45), (-850, 1.0), (None, 0.9), (-350, 0.45),
           (300, 1.0), (None, 3.0)]
e = {"t": 0.0, "fase": "assentar", "quadros": [], "long": None, "passo": 0}


def comando(texto):
    unreal.SystemLibrary.execute_console_command(e["long"].get_world(), texto)


def apertar(nome, x=1.0, y=0.0):
    entrada = [s for s in unreal.ObjectIterator(unreal.EnhancedInputLocalPlayerSubsystem)
               if not s.get_name().startswith("Default__")][-1]
    entrada.inject_input_vector_for_action(ACOES[nome], unreal.Vector(x, y, 0), [], [])


def a_cada_quadro(delta):
    if not e["long"]:
        for l in unreal.ObjectIterator(unreal.PDSLutador):
            if "Default__" not in l.get_name() and l.get_world():
                e["long"] = l
                comando("DisableAllScreenMessages")
                comando("t.MaxFPS 0")
                comando("r.VSync 0")
                break
        return
    e["t"] += delta
    if e["fase"] == "assentar" and e["t"] > ASSENTAR:
        e["fase"], e["t"] = "medir", 0.0
    elif e["fase"] == "medir":
        e["quadros"].append(delta * 1000.0)
        if e["t"] > MEDIR:
            q = sorted(e["quadros"])
            unreal.log_warning("[PC-02] quadro: média %.1f ms, 1%% pior %.1f ms (%d quadros)"
                               % (sum(q) / len(q), q[int(len(q) * 0.99)], len(q)))
            comando("t.MaxFPS 60")
            e["fase"], e["t"] = "roteiro", 0.0
            unreal.log_warning("[PC-02] ROTEIRO")
    elif e["fase"] == "roteiro":
        if e["passo"] == len(ROTEIRO):
            unreal.log_warning("[PC-02] FIM em %s" % e["long"].get_actor_location())
            unreal.unregister_slate_post_tick_callback(alca)
            unreal.SystemLibrary.quit_game(e["long"].get_world(), None, unreal.QuitPreference.QUIT, False)
            return
        destino, valor = ROTEIRO[e["passo"]]
        falta = 0.0 if destino is None else destino - e["long"].get_actor_location().x
        e.setdefault("lado", falta > 0)
        chegou = e["t"] > valor if destino is None else (falta > 0) != e["lado"]
        if chegou:
            e["passo"] += 1
            e["t"] = 0.0
            e.pop("lado")
        elif destino is not None:
            apertar("Mover", valor if falta > 0 else -valor)


alca = unreal.register_slate_post_tick_callback(a_cada_quadro)

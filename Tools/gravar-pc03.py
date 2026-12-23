# PUNHOS DE SHAOLIN — o vídeo do primeiro soco (PC-03, passo 8), jogado sozinho com o roteiro abaixo.
# Usa o Tools/testar-pc03-no-play.py (os mesmos botões), com outro roteiro e sem as conferências.
# Roda em tempo real, no jogo em janela (sem o editor):
#   UnrealEditor.exe PunhosDeShaolin.uproject /Game/PunhosDeShaolin/Mapas/L_Treino -game -windowed -ResX=1920 -ResY=1080 -ExecCmds="t.MaxFPS 60, py Tools/gravar-pc03.py"
# e, assim que a janela abrir, o ffmpeg grava só ela:
#   ffmpeg -filter_complex "gfxcapture=window_title='PunhosDeShaolin':capture_cursor=0,hwdownload,format=bgra,scale=1920:-2,format=yuv420p" -c:v h264_nvenc saida.mp4
import unreal

exec(open(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/testar-pc03-no-play.py",
          encoding="utf-8").read())


def mundo_do_jogo():
    for lutador in unreal.ObjectIterator(unreal.PDSLutador):
        if "Default__" not in lutador.get_name() and lutador.get_world():
            return lutador.get_world()
    return None


def fechar():
    unreal.unregister_slate_post_tick_callback(estado["alca"])
    unreal.SystemLibrary.quit_game(mundo_do_jogo(), None, unreal.QuitPreference.QUIT, False)


def foto(nome):
    pass


def vereditos():
    pass


def olhar_o_corpo():
    pass


def ritmo(valor):
    unreal.GameplayStatics.set_global_time_dilation(mundo_do_jogo(), valor)


def roteiro(bonecos):
    esq, meio, dir_ = bonecos
    soco, chute, pulo = lambda: apertar("Soco"), lambda: apertar("Chute"), lambda: apertar("Pular")
    estado["long"].get_editor_property("combate").set_editor_property("mostrar_acerto", False)

    def sequencia(t, boneco):
        """X, X, X, corre atrás, pula e chuta no ar."""
        return [(t, "em posição", lambda: ao_lado(boneco, -1, 0)), (t + 0.6, "soco 1", soco), (t + 0.72, "soco 2", soco),
                (t + 0.92, "soco 3", soco), (t + 1.2, "persegue", lambda: andar(1.0)), ("+0.05", "pulo", pulo),
                (0.12, "chute aéreo", chute), (0.3, "solta", lambda: andar(0.0))]

    return ([(0.8, "começo", lambda: None)] + sequencia(1.0, esq) + sequencia(5.0, dir_)
            + [(9.0, "o que defende", lambda: ao_lado(meio, -1, 0)), (9.5, "soco", soco), (10.1, "soco", soco),
               (10.9, "pelas costas", lambda: ao_lado(meio, 1, 180)), (11.4, "soco", soco), (11.52, "soco", soco),
               (13.0, "longe", lambda: por(estado["long"], dir_.get_actor_location().x - 600,
                                           dir_.get_actor_location().y, 0)),
               (13.2, "corre", lambda: andar(1.0)), (13.9, "investida", soco), (14.1, "solta", lambda: andar(0.0)),
               (16.4, "câmera lenta", lambda: ritmo(0.25))]
            + sequencia(16.5, esq) + [(19.6, "ritmo normal", lambda: ritmo(1.0)), (20.4, "fim", None)])


# Sem editor não há Play para pedir: espera o mapa do jogo assentar.
estado["fase"] = "esperando o play"

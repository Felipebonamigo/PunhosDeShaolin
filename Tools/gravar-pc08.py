# PUNHOS DE SHAOLIN — o vídeo do Pátio do Templo inteiro (PC-08, passo 8), com o Long jogado pelo robô do PC-05.
# Aproveita o Tools/gravar-pc07.py e roda igual a ele, com o mapa L_Fase1_Patio e  -ExecCmds="py Tools/gravar-pc08.py"
# Entre uma onda e outra o robô anda para a direita. O log diz o começo ("ROTEIRO"), cada onda e o "FIM".
# O som sai em Saved/Gravacao/som.wav, sem tocar nas caixas do PC. A tela começa preta, e a imagem aparece no mesmo quadro em
# que o som começa: é por esse clarão que o ffmpeg junta os dois. Ao lado fica trilha.txt, com o volume que o jogo dá a cada
# camada da trilha (segundo, base, percussão, tensão, chefe, Fúria), para ouvir uma música antes de pôr no jogo.
import os
import time

import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()) + "Tools/"
exec(open(PASTA + "gravar-pc07.py", encoding="utf-8").read().replace("L_PatioMestre", "L_Fase1_Patio"))
exec("def achar_atores" + open(PASTA + "testar-pc08-no-play.py", encoding="utf-8").read().split("def achar_atores")[1])
LIMITE = 240.0


def vivas():
    e["sombras"] = [i for i in unreal.GameplayStatics.get_all_actors_of_class(mundo_do_jogo(), unreal.PDSInimigo) if combate(i).esta_vivo()]
    return e["sombras"]


def jogar(limite, acabou):
    """O robô joga a fase: luta enquanto há inimigo e, sem ninguém, anda para a direita. Devolve os socorros que deu."""
    long_, d = e["long"], e["diretor"]
    comeco, socorros, onda, luta, cena = agora(), 0, d.get_onda(), None, None
    while not acabou() and agora() < comeco + limite:
        if d.get_onda() != onda:
            onda = d.get_onda()
            log("aos %.1f s, %d onda(s) vencida(s)" % (agora() - comeco, onda))      # GetOnda conta de 0
        # O vídeo é a fase inteira. Cada socorro vai para o diário, porque mede a dificuldade.
        if combate(long_).esta_vivo() and vida(long_) < 15:
            socorros += 1
            combate(long_).carregar_estado(60.0, combate(long_).get_chi(), combate(long_).get_pontos())
        chefe = [i for i in e["sombras"] if unreal.SystemLibrary.is_valid(i) and tocando(i, CENA)]
        if chefe:
            cena = cena or [agora(), list(PASSOS_DA_CENA)]
            if cena[1] and agora() >= cena[0] + cena[1][0][0]:
                apertar(cena[1].pop(0)[1])
            yield
            continue
        if vivas():
            luta = luta or robo(comeco + limite, 0.0)
            if next(luta, "acabou") != "acabou":
                yield
                continue
        luta = None
        if not d.esta_trancada() and combate(long_).esta_vivo():
            apertar("Mover", 1.0, max(-0.5, min(0.5, onde(long_).y / 100.0)))      # volta para o meio do caminho
        yield
    return socorros


def abrir_com_som():
    camera = unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0)
    camera.set_manual_camera_fade(1.0, unreal.LinearColor(0, 0, 0, 1), False)
    for linha in ("au.NeverDisableSubmixes 1", "au.DisableAppVolume 1", "au.LinearGainScalarForFinalOutut 0"):   # o silêncio também se grava
        comando(linha)
    log("ROTEIRO")
    yield from quadros(3.0)
    unreal.AudioMixerLibrary.start_recording_output(mundo_do_jogo(), LIMITE + 30.0)
    camera.stop_camera_fade()
    e.update(som=time.perf_counter(), camadas=[])


def anotar_a_trilha(trilha):
    segundo = time.perf_counter() - e["som"]
    if not e["camadas"] or segundo >= e["camadas"][-1][0] + 0.05:
        e["camadas"].append((segundo, *(trilha.get_volume_da_camada(i) for i in range(5))))


def guardar_o_som():
    pasta = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_saved_dir()) + "Gravacao/"
    os.makedirs(pasta, exist_ok=True)
    unreal.AudioMixerLibrary.stop_recording_output(mundo_do_jogo(), unreal.AudioRecordingExportType.WAV_FILE, "som", pasta)
    with open(pasta + "trilha.txt", "w") as f:
        f.writelines(" ".join("%.3f" % v for v in linha) + "\n" for linha in e["camadas"])


def medir_a_onda_3():
    """8 s de luta na onda maior, sem teto e sem gravar. O tempo de cada parte, quadro a quadro, sai em Saved/Profiling/CSV."""
    d, long_ = e["diretor"], e["long"]
    for onda, x in enumerate((1260, 2885, 4635)):
        long_.teleport(unreal.Vector(x, 0, 95), unreal.Rotator(0, 0, 0))
        yield from ate(d.esta_trancada, 2.0)
        yield from quadros(2.5 if onda == 2 else 0.5)
        if onda < 2:
            for i in vivas():
                combate(i).carregar_estado(0.0, 0, 0)
                i.destroy_actor()
            yield from ate(lambda: not d.esta_trancada(), 3.0)
    comando("t.MaxFPS 0")
    comando("r.GPUCsvStatsEnabled 1")
    comando("CsvProfile Start")
    medida.append([])
    luta, fim = robo(agora() + 30.0, 0.0), agora() + 8.0
    vivas()
    while agora() < fim and next(luta, "acabou") != "acabou":
        if vida(long_) < 30:
            combate(long_).carregar_estado(100.0, combate(long_).get_chi(), 0)
        yield
    relatar("onda 3, sem teto, com %d inimigos" % len(vivas()), medida[0])
    comando("CsvProfile Stop")
    yield from quadros(2.0)
    log("FIM da medida")


def tudo():
    d = e["diretor"]
    comando("DisableAllScreenMessages")
    comando("r.VSync 0")
    comando("t.MaxFPS 60")
    yield from quadros(ASSENTAR)
    if "-medir" in unreal.SystemLibrary.get_command_line():
        yield from medir_a_onda_3()
        return
    yield from abrir_com_som()
    medida.append([])
    comeco, na_onda_3 = agora(), []
    e["concluiu"] = False
    d.ao_fase_concluida.add_callable(lambda: e.update(concluiu=True))

    def concluiu_():
        anotar_a_trilha(d.trilha)
        if d.get_onda() == 2 and d.esta_trancada() and medida[0]:
            na_onda_3.append(medida[0][-1])
        return e["concluiu"]
    socorros = yield from jogar(LIMITE, concluiu_)
    relatar("onda 3, com o teto de 60 fps", na_onda_3)
    yield from quadros(3.0)
    guardar_o_som()
    log("FIM em %.1f s: concluiu %s, vida %.0f, vidas %d, socorros %d"
        % (agora() - comeco, e["concluiu"], vida(e["long"]), d.get_vidas(e["long"]), socorros))

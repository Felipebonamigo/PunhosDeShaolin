# PUNHOS DE SHAOLIN — do título à luta com o Shen, jogado sozinho pelo teclado (PC-09, passo 7), com o veredito no log ([SOMBRA]).
# Roda no jogo em janela, sem o editor, e do jeito que ele abre: pelo mapa do menu. O progresso e as fotos ficam numa pasta à
# parte (Saved/Teste...), porque aqui se ganha, se perde e se apaga:
#   UnrealEditor.exe PunhosDeShaolin.uproject -game -windowed -ResX=1280 -ResY=720 -UseFixedTimeStep -FPS=60
#     -UserDir=<projeto>/Saved/Teste -cenas=menu -ExecCmds="py Tools/testar-pc09-no-play.py"
# -cenas diz a parte: menu, shen, niveis, fase, ou volta (o jogo aberto de novo, depois da fase, na mesma pasta).
# As teclas vão como mensagens só para a janela do jogo e entram pelo Slate, como as do teclado: nenhuma outra janela as recebe.
import array
import ctypes
import os
import wave
from ctypes import wintypes

import unreal

PASTA = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())
exec(open(PASTA + "Tools/testar-pc08-no-play.py", encoding="utf-8").read())
ACOES["Agarrar"] = unreal.load_asset(ENTRADA + "IA_Agarrar")
SALVOS = unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_saved_dir())
ALTURA = 100    # o Shen é 4% maior que o Long
CARTAO, CONTROLES = "pc09", {}     # quem usa estes ajudantes troca; por parte, quantos controles fingir (um: o teclado é todo do 1)
P = unreal.PDSPaginaDoMenu
VK = {"enter": 0x0D, "esc": 0x1B, "espaco": 0x20, "esquerda": 0x25, "cima": 0x26, "direita": 0x27, "baixo": 0x28}
user32 = ctypes.windll.user32
user32.PostMessageW.argtypes = [wintypes.HWND, wintypes.UINT, wintypes.WPARAM, wintypes.LPARAM]
# (golpe, a que distância está o inimigo), dentro do alcance de Data/Golpes.csv.
GOLPES = (("soco1", 150), ("soco2", 160), ("soco3", 170), ("chute", 180), ("investida", 330), ("especial", 180), ("pisao", 170))


# ── O jogo, sem o editor ──────────────────────────────────────────────────────────────────────────────────
def jogo():
    if not e.get("jogo"):
        e["jogo"] = [j for j in unreal.ObjectIterator(unreal.PDSInstanciaDoJogo) if not j.get_name().startswith("Default__")][0]
    return e["jogo"]


def mundo_do_jogo():
    return jogo().get_world()


def agora():
    return e["t"]       # o relógio do mundo recomeça a cada mapa


def mapa():
    return unreal.GameplayStatics.get_current_level_name(mundo_do_jogo(), True)


def comando(texto_):
    unreal.SystemLibrary.execute_console_command(mundo_do_jogo(), texto_)


def foto(nome):
    """Com a interface; fica na pasta de salvos do teste, em Fotos."""
    e["fotos"] += 1
    comando('shot showui nosuffix filename="%sFotos/%s_%s_%02d_%s.png"' % (SALVOS, CARTAO, e["parte"], e["fotos"], nome))
    e["foto_a_sair"] = True


def janela():
    achadas = []

    def ver(h, _):
        dono, classe = wintypes.DWORD(), ctypes.create_unicode_buffer(64)
        user32.GetWindowThreadProcessId(h, ctypes.byref(dono))
        user32.GetClassNameW(h, classe, 64)
        if dono.value == os.getpid() and classe.value == "UnrealWindow" and user32.IsWindowVisible(h):
            achadas.append(h)
        return True
    user32.EnumWindows(ctypes.WINFUNCTYPE(ctypes.c_bool, wintypes.HWND, wintypes.LPARAM)(ver), 0)
    return achadas[0]


def tecla(nome, segundos=0.05):
    if e.pop("foto_a_sair", False):     # a foto sai um quadro depois: sem esperar, ela pegava a página seguinte
        yield from quadros(0.05)
    codigo = VK.get(nome) or ord(nome)
    user32.PostMessageW(janela(), 0x0100, codigo, 1)
    yield from quadros(segundos)
    user32.PostMessageW(janela(), 0x0101, codigo, 0xC0000001)
    yield from quadros(0.08)


def ouvir(segundos, *teclas_):
    """O mais alto que o jogo tocou neste tempo, de 0 a 1, medido na saída do motor: as caixas ficam mudas."""
    pasta, arquivo = SALVOS + "Gravacao/", SALVOS + "Gravacao/ouvido.wav"
    os.makedirs(pasta, exist_ok=True)
    if os.path.exists(arquivo):
        os.remove(arquivo)
    for linha in ("au.NeverDisableSubmixes 1", "au.DisableAppVolume 1", "au.LinearGainScalarForFinalOutut 0"):
        comando(linha)
    yield from quadros(0.3)
    unreal.AudioMixerLibrary.start_recording_output(mundo_do_jogo(), segundos + 5.0)
    for nome in teclas_:
        yield from tecla(nome)
    yield from quadros(segundos)
    unreal.AudioMixerLibrary.stop_recording_output(mundo_do_jogo(), unreal.AudioRecordingExportType.WAV_FILE, "ouvido", pasta)
    yield from ate(lambda: os.path.exists(arquivo) and os.path.getsize(arquivo) > 44, 5.0)
    yield from quadros(0.2)     # quem escreve é outra linha de execução
    with wave.open(arquivo) as w:
        amostras = array.array("h", w.readframes(w.getnframes()))
    return max(map(abs, amostras), default=0) / 32768.0


def esperar_mapa(nome):
    yield from ate(lambda: mapa() == nome and unreal.GameplayStatics.get_time_seconds(mundo_do_jogo()) > 1.0, 60.0)
    if mapa() != nome:
        raise RuntimeError("esperava o mapa %s e estou no %s" % (nome, mapa()))


# ── A tela do menu ────────────────────────────────────────────────────────────────────────────────────────
def menu():
    return tela(unreal.PDSTelaDoMenu)


def pagina():
    return menu().get_pagina()


def escrito_em(dono, peca):
    return str(dono.get_editor_property(peca).get_text())


def linhas():
    return {escrito_em(l, "nome"): l for l in menu().get_editor_property("linhas").get_all_children()}


def acesa():
    """O nome da linha com o foco; a pincelada tem de estar nela, e só nela."""
    foco = [n for n, l in linhas().items() if l.get_editor_property("botao").has_keyboard_focus()]
    marca = [n for n, l in linhas().items() if l.get_editor_property("marca").get_visibility() == unreal.SlateVisibility.HIT_TEST_INVISIBLE]
    return foco[0] if len(foco) == 1 and foco == marca else (foco, marca)


def ir_para(nome):
    """Desce até a linha, ou volta a ela se a página abriu no meio da tecla, e aperta."""
    yield from ate(lambda: isinstance(acesa(), str), 2.0)      # a página abriu: o foco e a pincelada já estão numa linha só
    for sentido in ["baixo"] * len(linhas()) + ["cima"] * len(linhas()):
        if acesa() == nome:
            break
        yield from tecla(sentido)
    if acesa() != nome:
        raise RuntimeError("não cheguei à linha %s: %s" % (nome, acesa()))
    yield from tecla("enter")


def monge(jogador=0):
    return str(jogo().get_monge(jogador)).lower()


def ate_a_luta(quem, nivel="Normal"):
    """Do título ou do menu até a fase, com este monge."""
    if pagina() == P.TITULO:
        yield from tecla("espaco")
    yield from ir_para("Novo jogo")
    for passo_ in ("cima", "baixo", "baixo"):
        if acesa() != nivel:
            yield from tecla(passo_)
    yield from ir_para(nivel)
    if monge() != quem:
        yield from tecla("direita")
    yield from tecla("enter")
    combo = []          # quanto se vê do texto do combo, quadro a quadro, no primeiro segundo da fase

    def olhar():
        luta = tela(unreal.PDSTelaDaLuta) if mapa() == "L_Fase1_Patio" else None
        if luta:
            combo.append(luta.get_editor_property("painel1").get_editor_property("combo").get_render_opacity())
        return luta and unreal.GameplayStatics.get_time_seconds(mundo_do_jogo()) > 1.0
    yield from ate(olhar, 60.0)
    yield from esperar_mapa("L_Fase1_Patio")
    conferir("a fase começa sem combo escrito na tela", len(combo) > 5 and max(combo) == 0.0, (len(combo), round(max(combo or [-1]), 2)))
    entrar_em_campo()
    # A cena de abertura prende o monge, e os guardas do Pátio, que já estão ali, viriam no meio do que se confere.
    yield from ate(lambda: not quem_dirige().esta_na_historia(), 45.0)
    dormir()


def entrar_em_campo():
    e["long"], e["diretor"], e["sombras"] = do_mundo(unreal.PDSLutador)[0], [d for d in do_mundo(unreal.PDSDiretorDaFase) if not d.esta_dormindo()][0], []


def chamar(x, y=0.0, giro=180.0):
    """Uma Sombra parada, à parte das ondas."""
    antes = set(vivos())
    comando("summon /Game/PunhosDeShaolin/Lutadores/BP_Sombra.BP_Sombra_C")
    s = [i for i in vivos() if i not in antes][0]
    s.set_editor_property("ia_ligada", False)
    s.teleport(unreal.Vector(x, y, 95), unreal.Rotator(0, 0, giro))
    return s


# ── As cenas ──────────────────────────────────────────────────────────────────────────────────────────────
def titulo_e_menu():
    palco = do_mundo(unreal.PDSPalcoDoMenu)[0]
    camera = unreal.GameplayStatics.get_player_controller(mundo_do_jogo(), 0).get_view_target()
    conferir("o jogo abre no título, no pátio à noite", (mapa(), pagina()) == ("L_Menu", P.TITULO), (mapa(), pagina()))
    conferir("quem filma é a câmera do palco", camera == palco, camera.get_name())
    foto("titulo")
    alto = yield from ouvir(1.0)
    conferir("a noite do pátio se ouve no título, baixa", 0.002 < alto < 0.06, "%.4f" % alto)
    alto = yield from ouvir(0.6, "espaco")
    conferir("o botão do título soa", alto > 0.08, "%.3f" % alto)
    conferir("qualquer tecla abre o menu; na primeira vez, sem Continuar", (pagina(), list(linhas())) == (P.PRINCIPAL, ["Novo jogo", "Opções", "Sair"]),
             list(linhas()))
    conferir("a primeira linha nasce acesa", acesa() == "Novo jogo", acesa())
    yield from quadros(0.5)
    foto("menu")
    yield from tecla("baixo")
    conferir("a seta desce uma linha", acesa() == "Opções", acesa())
    yield from tecla("cima")
    yield from tecla("cima")
    conferir("no alto, a seta não apaga o menu", acesa() in linhas(), acesa())
    alto = yield from ouvir(0.6, "esc")
    conferir("Esc volta ao título, e soa", pagina() == P.TITULO and alto > 0.08, (pagina(), "%.3f" % alto))
    yield from tecla("enter")


def escolha():
    j, palco = jogo(), do_mundo(unreal.PDSPalcoDoMenu)[0]
    yield from ir_para("Novo jogo")
    conferir("a dificuldade nasce no Normal", (pagina(), acesa()) == (P.DIFICULDADE, "Normal"), acesa())
    foto("dificuldade")
    yield from tecla("cima")
    yield from tecla("enter")
    conferir("a escolha abre com o Long", (pagina(), j.escolha_aberta(), monge()) == (P.ESCOLHA, True, "long"), (pagina(), monge()))
    yield from quadros(2.0)
    conferir("a câmera chegou perto dos monges", palco.get_perto() == 1.0, palco.get_perto())
    foto("escolha_long")
    yield from tecla("direita")
    conferir("a seta troca para o Shen", monge() == "shen" and "SHEN" in escrito_em(menu(), "vaga1"), escrito_em(menu(), "vaga1"))
    yield from quadros(1.0)
    foto("escolha_shen")
    yield from tecla("enter")
    visto = (j.jogador_confirmou(0), palco.esta_saudando("shen"), palco.esta_saudando("long"))
    conferir("confirmado, o Shen saúda e o Long não", visto == (True, True, False) and "PRONTO" in escrito_em(menu(), "vaga1"), visto)
    yield from quadros(0.25)
    foto("saudacao")
    yield from tecla("esc")
    visto = (pagina(), j.jogador_confirmou(0), palco.esta_saudando("shen"))
    conferir("Esc desfaz a tempo: a luta não começa", visto == (P.ESCOLHA, False, False), visto)
    # Com um controle só, ele é do jogador 1: o 2 fica de fora. Com dois, entra (o botão não dá para apertar daqui: vai a função dele).
    conferir("com um controle só, o jogador 2 não entra pelo dele", not j.entrar_jogador(1), escrito_em(menu(), "vaga2"))
    comando("pds.Controles 2")
    j.entrar_jogador(1)
    yield from quadros(1.0)
    conferir("o jogador 2 entra no outro monge", monge(1) == "long" and "LONG" in escrito_em(menu(), "vaga2"), escrito_em(menu(), "vaga2"))
    foto("dois_jogadores")
    yield from quadros(0.05)     # a foto sai um quadro depois
    j.voltar_na_escolha(1)
    comando("pds.Controles 1")
    yield from tecla("esc")
    visto = (pagina(), j.escolha_aberta(), j.get_dificuldade())
    conferir("Esc de novo volta ao menu, com a dificuldade de antes", visto == (P.PRINCIPAL, False, unreal.PDSDificuldade.NORMAL), visto)


def opcoes():
    j = jogo()

    def valor(nome):
        return escrito_em(linhas()[nome], "valor")
    yield from ir_para("Opções")
    certo = ["Música", "Efeitos", "Tremor da câmera", "Sangue", "Tela cheia", "Qualidade", "Apagar o progresso", "Voltar"]
    conferir("as opções", list(linhas()) == certo, list(linhas()))
    foto("opcoes")
    yield from tecla("esquerda")
    conferir("a música baixa de 70% para 60%", (round(j.get_opcoes().musica, 2), valor("Música")) == (0.6, "60%"), valor("Música"))
    for nome, campo in (("Tremor da câmera", "tremor"), ("Sangue", "sangue")):
        yield from ir_para(nome)
        visto = (j.get_opcoes().get_editor_property(campo), valor(nome))
        conferir("%s desliga" % nome, visto == (False, "Desligado"), visto)
    yield from tecla("direita")
    conferir("o sangue liga de novo com a seta", j.get_opcoes().sangue and valor("Sangue") == "Ligado", valor("Sangue"))
    # Só a escolha: no editor, e o -game é dele, o jogo não mexe na imagem (AplicarOpcoes). A aplicação se vê no log do executável.
    visto = [valor("Qualidade")]
    for apertar_ in (ir_para("Qualidade"), tecla("enter")):
        yield from apertar_
        visto.append((valor("Qualidade"), j.get_opcoes().qualidade))
    certo = ["Alta", ("Média", unreal.PDSQualidade.MEDIA), ("Alta", unreal.PDSQualidade.ALTA)]
    conferir("a qualidade troca e volta", visto == certo, visto)
    yield from ir_para("Apagar o progresso")
    conferir("apagar pergunta antes, com o Não aceso", (pagina(), acesa()) == (P.APAGAR, "Não"), acesa())
    foto("apagar")
    yield from tecla("enter")
    conferir("o Não volta às opções", pagina() == P.OPCOES, pagina())
    yield from ir_para("Voltar")
    conferir("Voltar volta", pagina() == P.PRINCIPAL, pagina())


def bastao():
    return [c for c in e["long"].get_components_by_class(unreal.PDSPecaPresa) if "Bastao" in c.get_name()][0]


def ponta():
    return unreal.MathLibrary.transform_location(bastao().get_world_transform(), unreal.Vector(0, 0, 130))


def quem_dirige():
    """O diretor acordado: o da passagem fica no mesmo mundo, dormindo, até a troca (PC-100)."""
    return [d for d in do_mundo(unreal.PDSDiretorDaFase) if unreal.SystemLibrary.is_valid(d) and not d.esta_dormindo()][0]


def seguir_para_a_passagem():
    """Do santuário à descida dos sinos, sem abrir mapa nenhum."""
    antes = e["diretor"]
    antes.seguir_do_santuario(0)
    yield from ate(lambda: quem_dirige() != antes, 15.0)
    conferir("do santuário se passa à descida dos sinos, no mesmo mapa", quem_dirige() != antes and mapa() == "L_Fase1_Patio", mapa())


def shen_em_campo():
    yield from ate_a_luta("shen")
    s = e["long"]
    visto = (str(combate(s).get_editor_property("lutador")).lower(), vida(s))
    conferir("quem entra é o Shen, com 120 de vida", visto == ("shen", 120.0), visto)
    anda = round(s.get_editor_property("character_movement").get_editor_property("max_walk_speed"))
    conferir("e anda mais devagar que o Long, na proporção da tabela (550 para 625)", anda == 396, anda)
    yield from quadros(1.5)
    x = onde(s).x
    yield from tecla("D", 0.5)
    conferir("o teclado voltou para a luta: D anda", onde(s).x > x + 100, round(onde(s).x - x))
    yield from quadros(0.4)
    for parada in (True, False):
        yield from tecla("esc")
        yield from quadros(0.3)
        visto = unreal.GameplayStatics.is_game_paused(mundo_do_jogo())
        conferir("o Esc para a luta" if parada else "e o Esc a traz de volta", visto == parada, visto)
    na_mao = (bastao().get_world_location() - s.get_editor_property("mesh").get_socket_location("hand_r")).length()
    conferir("o bastão está na mão", bastao().is_visible() and na_mao < 20, round(na_mao, 1))
    foto("guarda")


def golpes():
    s = e["long"]
    levar(500, 0)
    alvo = chamar(700)
    combate(s).set_editor_property("chi_infinito", True)
    for nome, longe in GOLPES:
        yield from quadros(0.5)
        yield from esperar_livre(s, alvo)
        combate(s).restaurar()
        combate(alvo).restaurar()
        alvo.teleport(unreal.Vector(1100, 300, 95), unreal.Rotator(0, 0, 180))
        s.teleport(unreal.Vector(500, 0, ALTURA), unreal.Rotator(0, 0, 0))
        alvo.teleport(unreal.Vector(500 + longe, 0, 95), unreal.Rotator(0, 0, 180))
        yield from quadros(0.25)
        if nome == "pisao":     # só vale em quem está no chão: a varrida o derruba primeiro
            combate(s).iniciar_golpe("chute")
            yield from ate(lambda: est(alvo) == "CAIDO", 3.0)
            yield from esperar_livre(s)
            alvo.teleport(unreal.Vector(500 + longe, 0, onde(alvo).z), unreal.Rotator(0, 0, 180))
            yield
        antes, comecou, acertou, golpes_ = vida(alvo), combate(s).iniciar_golpe(nome), None, 0
        fim, ultima, soltos = agora() + 1.0, antes, set()
        while agora() < fim:
            yield
            if nome == "especial":
                soltos |= {n.get_asset().get_name() for n in do_mundo(unreal.NiagaraComponent) if n.is_active() and n.get_asset()}
            if vida(alvo) < ultima:
                ultima, golpes_ = vida(alvo), golpes_ + 1
                if acertou is None:
                    acertou = (round(combate(s).get_tempo_no_golpe(), 2), round((ponta() - onde(alvo)).length()))
                    foto(nome)
        conferir("%s acerta" % nome, comecou and acertou, (comecou, acertou))
        if nome == "especial":
            conferir("e a Tempestade levanta o vento em volta dele", "NS_TempestadeDoBastao" in soltos, sorted(soltos))
        log("medida: %s tira %.1f em %d acerto(s); no primeiro, aos %s s, a ponta está a %s cm do meio do corpo"
            % ((nome, antes - ultima, golpes_) + (acertou or (None, None))))
    yield from quadros(0.6)
    alvo.destroy_actor()


def agarrao():
    s = e["long"]
    levar(500, 0)
    alvo = chamar(610)
    yield from esperar_livre(s, alvo)
    yield from quadros(0.4)
    yield from tecla("I")
    yield from quadros(0.25)
    conferir("o Shen agarra", (est(s), est(alvo)) == ("AGARRANDO", "AGARRADO"), (est(s), est(alvo)))
    foto("agarrando")
    antes = vida(alvo)
    yield from tecla("K")
    yield from quadros(0.15)
    conferir("a joelhada tira 8", antes - vida(alvo) == 8.0, antes - vida(alvo))
    yield from quadros(0.4)
    yield from tecla("J")
    yield from ate(lambda: est(alvo) == "ARREMESSADO", 0.5)
    conferir("e arremessa", est(alvo) == "ARREMESSADO", est(alvo))
    foto("arremesso")
    yield from quadros(1.5)
    alvo.destroy_actor()


def tremor():
    """O mesmo golpe forte, com a opção ligada e desligada: a câmera só pode sacudir com ela ligada."""
    s, j, sacudiu = e["long"], jogo(), []
    camera = unreal.GameplayStatics.get_player_camera_manager(mundo_do_jogo(), 0)
    for ligado in (True, False):
        o = j.get_opcoes()
        o.set_editor_property("tremor", ligado)
        j.definir_opcoes(o)
        yield from esperar_livre(s)
        levar(500, 0)
        alvo = chamar(500 + 170)
        yield from quadros(1.5)
        r = camera.get_camera_rotation()
        combate(s).iniciar_golpe("soco3")
        maior = 0.0
        for _ in quadros(0.6):
            v = camera.get_camera_rotation()
            maior = max(maior, abs(v.pitch - r.pitch) + abs(v.yaw - r.yaw) + abs(v.roll - r.roll))
            yield
        sacudiu.append(round(maior, 3))
        yield from quadros(0.8)
        alvo.destroy_actor()
    conferir("desligar o tremor tira o tremor", sacudiu[0] > 0.05 > sacudiu[1], sacudiu)


def perder_e_voltar_ao_menu():
    levar(800)
    yield from quadros(0.3)
    d, s = e["diretor"], e["long"]
    while d.get_vidas(s) > 1:
        yield from morrer()
        yield from ate(lambda: combate(s).esta_vivo(), 3.0)
        yield from quadros(2.8)     # os 2,5 s intocável
    fim = tela(unreal.PDSFimDeJogo)
    yield from morrer()
    yield from ate(lambda: opaca(fim.get_editor_property("tudo")) == 1.0, 6.0)
    yield from quadros(0.2)
    yield from tecla("baixo")
    conferir("no fim de jogo, a seta chega ao Voltar ao menu", fim.get_editor_property("menu").has_keyboard_focus(), escrito_em(fim, "texto_do_menu"))
    foto("fim_de_jogo")
    yield from tecla("enter")
    yield from esperar_mapa("L_Menu")
    yield from tecla("espaco")
    conferir("de volta ao menu, sem Continuar: a fase 1 não foi vencida", (pagina(), list(linhas())[0]) == (P.PRINCIPAL, "Novo jogo"), list(linhas()))
    pontos = jogo().get_recorde()
    conferir("com o recorde da partida embaixo do título", 0 < pontos < 1000 and escrito_em(menu(), "subtitulo") == "Recorde de pontos: %d" % pontos,
             (pontos, escrito_em(menu(), "subtitulo")))


def niveis():
    """Fácil: a Sombra tem menos vida e bate menos. Difícil: o contrário. O dano é inteiro: 6 x 0,65 dá 4, e 6 x 1,4 dá 8."""
    for nivel, vida_, dano in (("Fácil", 21.0, 4.0), ("Difícil", 39.0, 8.0)):
        yield from ate_a_luta("long", nivel)
        s = e["long"]
        levar(500, 0)
        alvo = chamar(500 + 110)
        yield from quadros(0.5)
        tem, antes = vida(alvo), vida(s)
        combate(alvo).iniciar_golpe("soco1")
        yield from quadros(0.6)
        visto = (round(tem, 1), round(antes - vida(s), 1))
        conferir("no %s, a Sombra tem %.0f de vida e o soco tira %.0f" % (nivel, vida_, dano), visto == (vida_, dano), visto)
        jogo().ir_para_menu()
        yield from esperar_mapa("L_Menu")


def fase_e_progresso():
    """A fase 1 vencida com o Shen: guarda, segue para a passagem sem abrir mapa, e o menu já tem o Continuar."""
    yield from ate_a_luta("shen")
    yield from ondas()
    yield from fim_da_fase()
    conferir("a fase 2 fica guardada", jogo().get_fase_alcancada() == 2, jogo().get_fase_alcancada())
    # Com a tela do santuário montada (PC-17), ele abre antes da próxima fase: aqui só se passa por ele.
    d = e["diretor"]
    yield from ate(d.esta_no_santuario, 40.0)
    yield from quadros(1.2)
    yield from seguir_para_a_passagem()
    jogo().ir_para_menu()
    yield from esperar_mapa("L_Menu")
    yield from tecla("espaco")
    conferir("agora o menu tem Continuar, e ele nasce aceso", acesa() == "Continuar", (list(linhas()), acesa()))


def volta():
    """O jogo fechado e aberto de novo, na pasta em que a fase 1 foi vencida."""
    j = jogo()
    yield from tecla("espaco")
    conferir("depois de reabrir, o Continuar está lá", list(linhas())[0] == "Continuar", list(linhas()))
    visto = (j.get_recorde(), escrito_em(menu(), "subtitulo"))
    conferir("sem recorde ainda (ele só é anotado no fim de jogo ou no fim da história), nada embaixo do título", visto == (0, ""), visto)
    foto("continuar")
    yield from tecla("enter")
    conferir("Continuar leva à escolha", pagina() == P.ESCOLHA, pagina())
    # A fase 2 abre sozinha, no mapa dela, sem o Pátio nem a passagem (PC-100).
    yield from tecla("enter")
    em_campo = lambda: [m for m in do_mundo(unreal.PDSLutador) if unreal.SystemLibrary.is_valid(m) and m.is_player_controlled()]      # noqa: E731
    yield from ate(lambda: mapa() == "L_Fase2_Floresta" and em_campo(), 60.0)
    yield from quadros(1.5)
    donos = [d for d in do_mundo(unreal.PDSDiretorDaFase) if unreal.SystemLibrary.is_valid(d) and not d.esta_dormindo()]
    conferir("Continuar abre o Bambuzal sozinho, com o monge em campo e um diretor só", (mapa(), j.get_fase_atual(), len(em_campo()), len(donos)) == ("L_Fase2_Floresta", 2, 1, 1),
             (mapa(), j.get_fase_atual(), len(em_campo()), len(donos)))
    foto("bambuzal")
    j.ir_para_menu()
    yield from esperar_mapa("L_Menu")
    yield from tecla("espaco")
    yield from ir_para("Opções")
    yield from ir_para("Apagar o progresso")
    yield from ir_para("Apagar")
    visto = (list(linhas())[0], j.get_fase_alcancada())
    conferir("apagado, o Continuar some", visto == ("Novo jogo", 1), visto)


PARTES = {"menu": (titulo_e_menu, escolha, opcoes), "shen": (shen_em_campo, golpes, agarrao, tremor, perder_e_voltar_ao_menu),
          "niveis": (niveis,), "fase": (fase_e_progresso,), "volta": (volta,)}


def tudo():
    # O modo de luta pausa quando a janela perde o foco, e isso se decide quando o mapa abre.
    comando("pds.PausarSemFoco 0")
    comando("DisableAllScreenMessages")
    comando("pds.Controles %d" % CONTROLES.get(e["parte"], 1))
    yield from quadros(2.0)
    for cena in PARTES[e["parte"]]:
        yield from cena()
    log("RESULTADO (%s): %d falha(s)" % (e["parte"], e["falhas"]))
    yield from quadros(0.5)     # a última foto ainda está indo para o disco


def achar_atores():
    if "/Saved/Teste" not in SALVOS:
        raise RuntimeError("sem a pasta à parte (-UserDir=<projeto>/Saved/Teste), o teste mexeria no progresso de quem joga: " + SALVOS)
    e["parte"] = unreal.SystemLibrary.parse_param_value(unreal.SystemLibrary.get_command_line(), "cenas=") or "menu"


quadro_do_teste = a_cada_quadro


# Com o quadro fixo, cada quadro vale 1/60 s de jogo, e a máquina folgada faz mais de 60 por segundo: pelo relógio de verdade,
# segurar um botão por 0,08 s já eram 0,2 s para o jogo. O tempo do teste é o do jogo sem a câmera lenta.
QUADRO = 1 / 60.0 if "-UseFixedTimeStep" in unreal.SystemLibrary.get_command_line() else None


def a_cada_quadro(delta):
    quadro_do_teste(QUADRO or delta)
    if e["fase"] == "fechando":
        unreal.unregister_slate_post_tick_callback(e["alca"])
        unreal.SystemLibrary.quit_game(mundo_do_jogo(), None, unreal.QuitPreference.QUIT, False)
        e["fase"] = "fechado"


# Sem editor não há Play para pedir: o jogo já está aberto.
unreal.unregister_slate_post_tick_callback(e["alca"])
e["fase"] = "esperando o play"
e["alca"] = unreal.register_slate_post_tick_callback(a_cada_quadro)

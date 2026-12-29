# PUNHOS DE SHAOLIN — a tinta de cada parte dos trajes (Data/Trajes.csv): a cor linear, a aspereza e quanto da cor do jogador
# ela toma (docs: a faixa inteira, a túnica um pouco). O molde e os mapas do pano são os mesmos em todos; só isto muda.
# Usam: Tools/blender/vestir.py (a foto de ensaio) e Tools/montar-trajes.py (os materiais do jogo).
POEIRA = (0.115, 0.090, 0.064)          # a terra do Pátio, que gruda na barra da calça e nas perneiras
QUANTA_POEIRA = 0.75
FIO = 0.0022                            # metros de pano por volta da textura da trama (dois fios)

TINTAS = {
    "longTemplo": {                     # "O açafrão de todo dia no pátio."
        "Tunica": ((0.42, 0.165, 0.022), 0.82, 0.0),
        "Faixa": ((0.27, 0.022, 0.012), 0.60, 1.0),
        "Vivo": ((0.20, 0.020, 0.012), 0.75, 0.0),          # a gola, o viés e as ligas
        "Calca": ((0.105, 0.042, 0.018), 0.88, 0.0),
        "Tiras": ((0.50, 0.41, 0.29), 0.90, 0.0),           # perneiras, bandagens, meias e a beira da sola
        "Sapato": ((0.016, 0.014, 0.014), 0.80, 0.0),
        "Contas": ((0.075, 0.022, 0.009), 0.32, 0.0),
    },
    "shenMontanha": {                   # "Gasta de tanto subir a trilha.": lã crua, camisa clara e um manto escuro
        "Tunica": ((0.255, 0.175, 0.085), 0.88, 0.0),
        "Camisa": ((0.44, 0.37, 0.265), 0.88, 0.0),
        "Manto": ((0.060, 0.050, 0.033), 0.90, 0.0),
        "Faixa": ((0.150, 0.034, 0.012), 0.66, 1.0),
        "Vivo": ((0.050, 0.026, 0.013), 0.80, 0.0),
        "Calca": ((0.066, 0.047, 0.030), 0.90, 0.0),
        "Tiras": ((0.44, 0.37, 0.265), 0.90, 0.0),
        "Sapato": ((0.034, 0.023, 0.016), 0.75, 0.0),
    },
    "sombra": {                         # a tropa do clã: panos de luto velhos, a faixa vinho; ninguém dentro do capuz
        "Tunica": ((0.072, 0.062, 0.092), 0.86, 0.0),
        "Capuz": ((0.052, 0.045, 0.070), 0.88, 0.0),
        "Rosto": ((0.080, 0.068, 0.066), 0.92, 0.0),
        "Faixa": ((0.200, 0.017, 0.024), 0.62, 0.0),
        "Vivo": ((0.075, 0.014, 0.020), 0.80, 0.0),
        "Calca": ((0.050, 0.043, 0.056), 0.90, 0.0),
        "Tiras": ((0.135, 0.115, 0.102), 0.92, 0.0),
        "Sapato": ((0.018, 0.016, 0.018), 0.80, 0.0),
        "Luvas": ((0.040, 0.034, 0.038), 0.66, 0.0),
    },
}


def outra(traje, **cores):
    """O mesmo traje com outra cor em algumas partes."""
    return {parte: (cores.get(parte, cor), aspero, do_jogador) for parte, (cor, aspero, do_jogador) in TINTAS[traje].items()}


# o resto do clã: a Garra de vermelho com a faixa de ferro, o Bruto de couro cru e o Mestre de preto, com a faixa vinho do clã e
# os debruns de bronze velho (preto com amarelo lembraria personagem de outro jogo)
TINTAS["garra"] = outra("sombra", Tunica=(0.185, 0.022, 0.018), Capuz=(0.135, 0.016, 0.014), Rosto=(0.055, 0.038, 0.036), Faixa=(0.120, 0.124, 0.135),
                        Vivo=(0.042, 0.038, 0.042), Calca=(0.058, 0.028, 0.027))
TINTAS["bruto"] = outra("sombra", Tunica=(0.180, 0.112, 0.060), Capuz=(0.130, 0.078, 0.041), Rosto=(0.082, 0.062, 0.045), Calca=(0.075, 0.054, 0.038),
                        Tiras=(0.165, 0.130, 0.090))
TINTAS["mestreSombra"] = outra("sombra", Tunica=(0.030, 0.024, 0.032), Capuz=(0.024, 0.020, 0.027), Rosto=(0.030, 0.027, 0.030), Faixa=(0.260, 0.016, 0.026),
                               Vivo=(0.260, 0.145, 0.065), Calca=(0.024, 0.021, 0.026), Tiras=(0.066, 0.057, 0.052))
# a luz fraca no contorno de cada um do clã: à noite, é ela que separa o vulto do fundo
TINTAS["garra"]["Laminas"] = ((0.40, 0.36, 0.30), 0.34, 0.0)
TINTAS["bruto"]["Placas"] = ((0.210, 0.165, 0.125), 0.46, 0.0)          # ferro velho, engraxado
TINTAS["mestreSombra"]["Placas"] = ((0.060, 0.050, 0.048), 0.30, 0.0)   # laca preta
TINTAS["mestreSombra"]["Brilho"] = ((0.0, 0.0, 0.0), 1.0, 0.0)
# o Arqueiro: capuz cor de osso, que se lê de longe, sobre pano cor de cinza esverdeada; o arco é de laca escura
TINTAS["arqueiro"] = outra("sombra", Tunica=(0.062, 0.067, 0.056), Capuz=(0.250, 0.215, 0.160), Rosto=(0.062, 0.058, 0.050), Calca=(0.050, 0.052, 0.044),
                           Tiras=(0.170, 0.145, 0.110))
TINTAS["arqueiro"].update(Couro=((0.092, 0.040, 0.018), 0.52, 0.0), Madeira=((0.060, 0.020, 0.010), 0.34, 0.0), Penas=((0.42, 0.37, 0.30), 0.80, 0.0),
                          Laminas=((0.50, 0.52, 0.55), 0.30, 0.0))
# a Grão-Presa: pano cor de musgo, ferro escuro, a máscara de laca cor de sangue seco e as presas de osso
TINTAS["graoPresa"] = outra("sombra", Tunica=(0.040, 0.052, 0.026), Capuz=(0.066, 0.050, 0.030), Rosto=(0.026, 0.024, 0.020), Faixa=(0.150, 0.075, 0.026),
                            Calca=(0.036, 0.036, 0.024), Tiras=(0.120, 0.100, 0.070))
TINTAS["graoPresa"].update(Placas=((0.085, 0.080, 0.072), 0.42, 0.0), Laminas=((0.50, 0.52, 0.55), 0.28, 0.0), Brilho=((0.0, 0.0, 0.0), 1.0, 0.0),
                           Mascara=((0.085, 0.014, 0.010), 0.40, 0.0), Presas=((0.52, 0.44, 0.30), 0.42, 0.0))
# o Feiticeiro: seda preta esverdeada que já foi rica, a faixa e os panos do rosto da cor de osso
TINTAS["feiticeiro"] = outra("sombra", Tunica=(0.020, 0.034, 0.028), Capuz=(0.012, 0.018, 0.016), Rosto=(0.270, 0.235, 0.165), Faixa=(0.310, 0.255, 0.150),
                             Vivo=(0.180, 0.125, 0.045), Calca=(0.018, 0.022, 0.019), Tiras=(0.230, 0.195, 0.135))
TINTAS["feiticeiro"].update(Brilho=((0.0, 0.0, 0.0), 1.0, 0.0), Presas=((0.44, 0.37, 0.25), 0.50, 0.0))
# o Guarda da Torre: pano azul-noite com debrum de cobre, laca verde-negra, chapéu de ferro escuro e penacho vinho
TINTAS["guardaDaTorre"] = outra("sombra", Tunica=(0.022, 0.034, 0.062), Capuz=(0.030, 0.032, 0.040), Rosto=(0.040, 0.038, 0.040), Faixa=(0.170, 0.070, 0.024),
                                Vivo=(0.210, 0.095, 0.036), Calca=(0.022, 0.024, 0.034), Tiras=(0.080, 0.074, 0.070))
TINTAS["guardaDaTorre"].update(Placas=((0.026, 0.046, 0.044), 0.32, 0.0), Laminas=((0.170, 0.165, 0.160), 0.38, 0.0), Penas=((0.200, 0.018, 0.024), 0.75, 0.0))
# a Alma Presa: no jogo ela é de fumaça azul (o material é o do Tools/montar-pc15.py); estas cores são as do ensaio
TINTAS["almaPresa"] = outra("sombra", Tunica=(0.090, 0.170, 0.260), Capuz=(0.080, 0.150, 0.240), Rosto=(0.050, 0.090, 0.140), Faixa=(0.140, 0.240, 0.330),
                            Vivo=(0.100, 0.180, 0.260), Calca=(0.060, 0.110, 0.170), Tiras=(0.170, 0.260, 0.340), Luvas=(0.120, 0.200, 0.280))
TINTAS["almaPresa"].update(Brilho=((0.0, 0.0, 0.0), 1.0, 0.0), Laminas=((0.110, 0.085, 0.070), 0.62, 0.0))
# o Gigante da Cisterna: pedra molhada, osso velho, o miolo escuro entre as pedras e o selo dos mestres aceso
TINTAS["gigante"] = {"Pedra": ((0.130, 0.128, 0.120), 0.72, 0.0), "Osso": ((0.360, 0.300, 0.205), 0.60, 0.0), "Miolo": ((0.014, 0.014, 0.014), 0.90, 0.0),
                     "Selo": ((0.0, 0.0, 0.0), 1.0, 0.0)}
# o que gruda no lugar da poeira do Pátio, e quanto: o limo da cisterna
SUJEIRA = {"Pedra": ((0.036, 0.052, 0.020), 0.75), "Osso": ((0.050, 0.055, 0.026), 0.60)}
# quanto é metal cada parte dura, e a luz própria dos olhos do Mestre
METAL = {"Laminas": 1.0, "Placas": 0.75, ("garra", "Laminas"): 0.5}      # metal puro, à noite, só espelha o céu, e a lâmina fina virava um traço azul
LUZES = {"Brilho": (9.0, 2.7, 0.35), "Selo": (0.35, 3.2, 2.5)}
LISAS = ("Contas", "Luvas", "Couro", "Madeira", "Penas", "Mascara", "Presas", "Pedra", "Osso", "Miolo", *METAL, *LUZES)       # sem fio, sem pelo e sem terra
BORDAS = {"sombra": (0.13, 0.05, 0.26), "garra": (0.28, 0.045, 0.02), "bruto": (0.42, 0.24, 0.09), "mestreSombra": (0.40, 0.10, 0.06),
          "arqueiro": (0.22, 0.23, 0.13), "graoPresa": (0.20, 0.30, 0.10), "gigante": (0.08, 0.14, 0.15), "feiticeiro": (0.10, 0.34, 0.16),
          "guardaDaTorre": (0.16, 0.24, 0.42), "almaPresa": (0.10, 0.34, 0.70)}

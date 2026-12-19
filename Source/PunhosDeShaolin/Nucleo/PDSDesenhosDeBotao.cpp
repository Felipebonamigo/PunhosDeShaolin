// PUNHOS DE SHAOLIN — o desenho de cada botão por aparelho (ver PDSDesenhosDeBotao.h).
#include "PDSDesenhosDeBotao.h"

#include "PDSTextosDaTela.h"

#include <cctype>

namespace PDS
{
namespace Regras
{

namespace
{

std::string Minusculas(const std::string& Texto)
{
    std::string Saida = Texto;
    for (char& C : Saida) C = static_cast<char>(std::tolower(static_cast<unsigned char>(C)));
    return Saida;
}

bool Contem(const std::string& Onde, const char* Parte)
{
    return Onde.find(Parte) != std::string::npos;
}

bool ComecaCom(const std::string& Texto, const char* Inicio)
{
    return Texto.rfind(Inicio, 0) == 0;
}

struct FPosicao
{
    const char* Tecla;
    const char* Posicao;
};

// A Unreal nomeia as teclas do controle pela posição; os eixos e as direções soltas do analógico viram o analógico.
const FPosicao Posicoes[] = {
    {"Gamepad_FaceButton_Bottom", "Baixo"},
    {"Gamepad_FaceButton_Right", "Direita"},
    {"Gamepad_FaceButton_Left", "Esquerda"},
    {"Gamepad_FaceButton_Top", "Cima"},
    {"Gamepad_LeftShoulder", "OmbroEsquerdo"},
    {"Gamepad_RightShoulder", "OmbroDireito"},
    {"Gamepad_LeftTrigger", "GatilhoEsquerdo"},
    {"Gamepad_LeftTriggerAxis", "GatilhoEsquerdo"},
    {"Gamepad_RightTrigger", "GatilhoDireito"},
    {"Gamepad_RightTriggerAxis", "GatilhoDireito"},
    {"Gamepad_LeftThumbstick", "CliqueEsquerdo"},
    {"Gamepad_RightThumbstick", "CliqueDireito"},
    {"Gamepad_LeftX", "AnalogicoEsquerdo"},
    {"Gamepad_LeftY", "AnalogicoEsquerdo"},
    {"Gamepad_Left2D", "AnalogicoEsquerdo"},
    {"Gamepad_LeftStick_Up", "AnalogicoEsquerdo"},
    {"Gamepad_LeftStick_Down", "AnalogicoEsquerdo"},
    {"Gamepad_LeftStick_Left", "AnalogicoEsquerdo"},
    {"Gamepad_LeftStick_Right", "AnalogicoEsquerdo"},
    {"Gamepad_RightX", "AnalogicoDireito"},
    {"Gamepad_RightY", "AnalogicoDireito"},
    {"Gamepad_Right2D", "AnalogicoDireito"},
    {"Gamepad_RightStick_Up", "AnalogicoDireito"},
    {"Gamepad_RightStick_Down", "AnalogicoDireito"},
    {"Gamepad_RightStick_Left", "AnalogicoDireito"},
    {"Gamepad_RightStick_Right", "AnalogicoDireito"},
    {"Gamepad_DPad_Up", "DirecionalCima"},
    {"Gamepad_DPad_Down", "DirecionalBaixo"},
    {"Gamepad_DPad_Left", "DirecionalEsquerda"},
    {"Gamepad_DPad_Right", "DirecionalDireita"},
    {"Gamepad_Special_Left", "EspecialEsquerdo"},
    {"Gamepad_Special_Right", "EspecialDireito"},
};

// O nome escrito de cada posição, por família (na ordem de PosicoesComDesenho()).
const char* const NomesDoXbox[] = {"A", "B", "X", "Y", "LB", "RB", "LT", "RT", "LS", "RS", PDS_TX("Analógico esquerdo"),
    PDS_TX("Analógico direito"), PDS_TX("Direcional para cima"), PDS_TX("Direcional para baixo"), PDS_TX("Direcional para a esquerda"),
    PDS_TX("Direcional para a direita"), PDS_TX("Exibir"), "Menu"};
const char* const NomesDoPlayStation[] = {PDS_TX("Cruz"), PDS_TX("Círculo"), PDS_TX("Quadrado"), PDS_TX("Triângulo"), "L1", "R1", "L2", "R2", "L3", "R3",
    PDS_TX("Analógico esquerdo"), PDS_TX("Analógico direito"), PDS_TX("Direcional para cima"), PDS_TX("Direcional para baixo"),
    PDS_TX("Direcional para a esquerda"), PDS_TX("Direcional para a direita"), PDS_TX("Criar"), "Options"};
const char* const NomesDaNintendo[] = {"B", "A", "Y", "X", "L", "R", "ZL", "ZR", PDS_TX("Analógico esquerdo (apertar)"),
    PDS_TX("Analógico direito (apertar)"), PDS_TX("Analógico esquerdo"), PDS_TX("Analógico direito"), PDS_TX("Direcional para cima"),
    PDS_TX("Direcional para baixo"), PDS_TX("Direcional para a esquerda"), PDS_TX("Direcional para a direita"), "-", "+"};

static_assert(sizeof(NomesDoXbox) / sizeof(NomesDoXbox[0]) == 18, "um nome por posição");
static_assert(sizeof(NomesDoPlayStation) / sizeof(NomesDoPlayStation[0]) == 18, "um nome por posição");
static_assert(sizeof(NomesDaNintendo) / sizeof(NomesDaNintendo[0]) == 18, "um nome por posição");

struct FNomeDeTecla
{
    const char* Tecla;
    const char* Nome;
};

const FNomeDeTecla NomesDoTeclado[] = {
    {"SpaceBar", PDS_TX("Espaço")}, {"Enter", "Enter"}, {"Escape", "Esc"}, {"Tab", "Tab"}, {"BackSpace", "Backspace"},
    {"LeftShift", "Shift"}, {"RightShift", PDS_TX("Shift direito")}, {"LeftControl", "Ctrl"}, {"RightControl", PDS_TX("Ctrl direito")},
    {"LeftAlt", "Alt"}, {"RightAlt", "Alt Gr"}, {"CapsLock", "Caps Lock"},
    {"Up", "↑"}, {"Down", "↓"}, {"Left", "←"}, {"Right", "→"},
    {"Zero", "0"}, {"One", "1"}, {"Two", "2"}, {"Three", "3"}, {"Four", "4"}, {"Five", "5"}, {"Six", "6"},
    {"Seven", "7"}, {"Eight", "8"}, {"Nine", "9"},
    {"NumPadZero", "Num 0"}, {"NumPadOne", "Num 1"}, {"NumPadTwo", "Num 2"}, {"NumPadThree", "Num 3"},
    {"NumPadFour", "Num 4"}, {"NumPadFive", "Num 5"}, {"NumPadSix", "Num 6"}, {"NumPadSeven", "Num 7"},
    {"NumPadEight", "Num 8"}, {"NumPadNine", "Num 9"},
    {"Semicolon", ";"}, {"Comma", ","}, {"Period", "."}, {"Slash", "/"}, {"Backslash", "\\"}, {"Hyphen", "-"},
    {"Equals", "="}, {"LeftBracket", "["}, {"RightBracket", "]"}, {"Apostrophe", "'"}, {"Tilde", "~"},
    {"Insert", "Insert"}, {"Delete", "Delete"}, {"Home", "Home"}, {"End", "End"}, {"PageUp", "Page Up"},
    {"PageDown", "Page Down"},
    {"LeftMouseButton", PDS_TX("Botão esquerdo do mouse")}, {"RightMouseButton", PDS_TX("Botão direito do mouse")},
    {"MiddleMouseButton", PDS_TX("Botão do meio do mouse")}, {"Quote", "'"},
};

const char* PrefixoDaFamilia(EFamiliaDeBotoes Familia)
{
    switch (Familia)
    {
    case EFamiliaDeBotoes::Xbox: return "Xbox";
    case EFamiliaDeBotoes::PlayStation: return "PlayStation";
    case EFamiliaDeBotoes::Nintendo: return "Nintendo";
    case EFamiliaDeBotoes::Teclado: break;
    }
    return "";
}

int IndiceDaPosicao(const std::string& Posicao)
{
    const std::vector<std::string>& Todas = PosicoesComDesenho();
    for (size_t i = 0; i < Todas.size(); ++i)
    {
        if (Todas[i] == Posicao) return static_cast<int>(i);
    }
    return -1;
}

enum class ETipoDeMarca { Botao, Mover, Direcional, Provocar, Confirmar, Voltar };

struct FMarca
{
    const char* Nome;
    ETipoDeMarca Tipo;
    EBotaoDoJogo Botao;
};

const FMarca Marcas[] = {
    {"soco", ETipoDeMarca::Botao, EBotaoDoJogo::Soco},
    {"chute", ETipoDeMarca::Botao, EBotaoDoJogo::Chute},
    {"poder", ETipoDeMarca::Botao, EBotaoDoJogo::Especial},
    {"defesa", ETipoDeMarca::Botao, EBotaoDoJogo::Defender},
    {"pular", ETipoDeMarca::Botao, EBotaoDoJogo::Pular},
    {"agarrar", ETipoDeMarca::Botao, EBotaoDoJogo::Agarrar},
    {"furia", ETipoDeMarca::Botao, EBotaoDoJogo::Furia},
    {"mover", ETipoDeMarca::Mover, EBotaoDoJogo::Soco},
    {"direcional", ETipoDeMarca::Direcional, EBotaoDoJogo::Soco},
    {"provocar", ETipoDeMarca::Provocar, EBotaoDoJogo::Soco},
    {"confirmar", ETipoDeMarca::Confirmar, EBotaoDoJogo::Soco},
    {"voltar", ETipoDeMarca::Voltar, EBotaoDoJogo::Soco},
};

const FMarca* AcharMarca(const std::string& Nome)
{
    for (const FMarca& M : Marcas)
    {
        if (Nome == M.Nome) return &M;
    }
    return nullptr;
}

// Controle sempre com o perfil do controle; teclado nunca com ele (o teclado sozinho usa o perfil "teclado").
EPerfilDeTeclas PerfilQueVale(EFamiliaDeBotoes Familia, EPerfilDeTeclas Perfil)
{
    if (Familia != EFamiliaDeBotoes::Teclado) return EPerfilDeTeclas::Controle;
    return Perfil == EPerfilDeTeclas::Controle ? EPerfilDeTeclas::Teclado : Perfil;
}

std::vector<std::string> TeclasDaMarca(const FMarca& Marca, EPerfilDeTeclas Perfil, const FTeclas& Teclas, const FTeclas& Padroes,
    const FTeclasFixas& Fixas)
{
    const FTeclasFixasDoPerfil& Fixo = Fixas.Perfis[static_cast<int>(Perfil)];
    switch (Marca.Tipo)
    {
    case ETipoDeMarca::Mover: return Fixo.Mover;
    case ETipoDeMarca::Direcional: return Fixo.Direcional;
    case ETipoDeMarca::Provocar: return Fixo.Provocar;
    case ETipoDeMarca::Confirmar:
    case ETipoDeMarca::Voltar:
    {
        const bool bConfirmar = Marca.Tipo == ETipoDeMarca::Confirmar;
        // No teclado, voltar um nível é o Backspace (IA_VoltarNaPausa): o Esc é a pausa e a fecharia inteira.
        if (Perfil != EPerfilDeTeclas::Controle) return {bConfirmar ? "Enter" : "BackSpace"};
        return {TeclaDoMenuNaPlataforma(bConfirmar ? "Gamepad_FaceButton_Bottom" : "Gamepad_FaceButton_Right", Fixas.ConfirmarADireita)};
    }
    case ETipoDeMarca::Botao: break;
    }
    const std::string& Tecla = TeclaEfetiva(Teclas, Padroes, Perfil, Marca.Botao);
    if (Tecla.empty()) return {};
    return {Tecla};
}

// O texto rico da Unreal lê &, <, > e " como marcação.
std::string Escapar(const std::string& Texto, bool bEscapar)
{
    if (!bEscapar) return Texto;
    std::string Saida;
    for (const char C : Texto)
    {
        switch (C)
        {
        case '&': Saida += "&amp;"; break;
        case '<': Saida += "&lt;"; break;
        case '>': Saida += "&gt;"; break;
        case '"': Saida += "&quot;"; break;
        default: Saida += C; break;
        }
    }
    return Saida;
}

std::string TrocarMarcasComo(const std::string& Texto, EFamiliaDeBotoes Familia, EPerfilDeTeclas Perfil, const FTeclas& Teclas,
    const FTeclas& Padroes, const FTeclasFixas& Fixas, bool bDesenho)
{
    const EPerfilDeTeclas Vale = PerfilQueVale(Familia, Perfil);
    std::string Saida;
    size_t i = 0;
    while (i < Texto.size())
    {
        const size_t Abre = Texto.find('{', i);
        if (Abre == std::string::npos)
        {
            Saida += Escapar(Texto.substr(i), bDesenho);
            break;
        }
        const size_t Fecha = Texto.find('}', Abre);
        if (Fecha == std::string::npos)
        {
            Saida += Escapar(Texto.substr(i), bDesenho);
            break;
        }
        Saida += Escapar(Texto.substr(i, Abre - i), bDesenho);
        const std::string Nome = Texto.substr(Abre + 1, Fecha - Abre - 1);
        i = Fecha + 1;
        const FMarca* Marca = AcharMarca(Nome);
        if (!Marca)
        {
            Saida += Escapar("[" + Nome + "]", bDesenho);
            continue;
        }
        std::vector<std::string> Usadas;      // sem repetir desenho (os quatro eixos do analógico são um desenho só)
        std::string Pedaco;
        for (const std::string& Tecla : TeclasDaMarca(*Marca, Vale, Teclas, Padroes, Fixas))
        {
            const std::string Linha = LinhaDoDesenho(Familia, Tecla);
            const std::string Chave = Linha.empty() ? Tecla : Linha;
            bool bJa = false;
            for (const std::string& U : Usadas) bJa = bJa || U == Chave;
            if (bJa) continue;
            Usadas.push_back(Chave);
            const std::string Escrito = NomeEscritoDaTecla(Familia, Tecla);
            if (!bDesenho)
            {
                if (!Pedaco.empty()) Pedaco += "/";
                Pedaco += Escrito;
            }
            else if (!Linha.empty())
            {
                Pedaco += "<img id=\"" + Linha + "\"/>";
            }
            else
            {
                Pedaco += "<tecla>" + Escapar(Escrito, true) + "</>";
            }
        }
        Saida += Pedaco.empty() ? Escapar("[" + Nome + "]", bDesenho) : Pedaco;
    }
    return Saida;
}

} // namespace

const char* NomeDaFamilia(EFamiliaDeBotoes Familia)
{
    switch (Familia)
    {
    case EFamiliaDeBotoes::Teclado: return "teclado";
    case EFamiliaDeBotoes::Xbox: return "xbox";
    case EFamiliaDeBotoes::PlayStation: return "playstation";
    case EFamiliaDeBotoes::Nintendo: return "nintendo";
    }
    return "teclado";
}

bool LerFamilia(const std::string& Nome, EFamiliaDeBotoes& Saida)
{
    for (int f = 0; f < NumeroDeFamilias; ++f)
    {
        const EFamiliaDeBotoes Familia = static_cast<EFamiliaDeBotoes>(f);
        if (Nome == NomeDaFamilia(Familia))
        {
            Saida = Familia;
            return true;
        }
    }
    return false;
}

bool FamiliaDaPlataforma(const std::string& NomeDaPlataforma, EFamiliaDeBotoes& Saida)
{
    const std::string Nome = Minusculas(NomeDaPlataforma);
    if (ComecaCom(Nome, "ps"))
    {
        Saida = EFamiliaDeBotoes::PlayStation;
        return true;
    }
    // A WinGDK é o PC pela loja da Microsoft: lá vale o aparelho, como em qualquer PC.
    if (Contem(Nome, "xbox") || Nome == "xsx" || Nome == "xb1")
    {
        Saida = EFamiliaDeBotoes::Xbox;
        return true;
    }
    if (Contem(Nome, "switch"))
    {
        Saida = EFamiliaDeBotoes::Nintendo;
        return true;
    }
    return false;
}

EFamiliaDeBotoes FamiliaDoAparelho(const std::string& NomeDoAparelho, bool bEhControle)
{
    if (!bEhControle) return EFamiliaDeBotoes::Teclado;
    const std::string Nome = Minusculas(NomeDoAparelho);
    if (Contem(Nome, "dualsense") || Contem(Nome, "dualshock") || Contem(Nome, "playstation") || Contem(Nome, "ps4")
        || Contem(Nome, "ps5"))
    {
        return EFamiliaDeBotoes::PlayStation;
    }
    if (Contem(Nome, "switch") || Contem(Nome, "nintendo") || Contem(Nome, "joycon") || Contem(Nome, "joy-con"))
    {
        return EFamiliaDeBotoes::Nintendo;
    }
    return EFamiliaDeBotoes::Xbox;
}

EFamiliaDeBotoes FamiliaDoJogador(const FControleDoJogador& Quem, bool bUsouAlgo, const std::string& NomeDoAparelho,
    bool bAparelhoEhControle, EFamiliaDeBotoes Antes)
{
    const bool bTeclado = Quem.Teclado != ETeclado::Nenhum;
    const bool bControle = Quem.Controle >= 0;
    if (bTeclado && !bControle) return EFamiliaDeBotoes::Teclado;
    if (bControle && !bTeclado)
    {
        if (bUsouAlgo && bAparelhoEhControle) return FamiliaDoAparelho(NomeDoAparelho, true);
        return Antes == EFamiliaDeBotoes::Teclado ? EFamiliaDeBotoes::Xbox : Antes;
    }
    if (bTeclado && bControle && bUsouAlgo) return FamiliaDoAparelho(NomeDoAparelho, bAparelhoEhControle);
    return Antes;
}

EFamiliaDeBotoes FamiliaQueVale(const std::string& NomeDaPlataforma, const std::string& NomeDoAparelho, bool bEhControle)
{
    EFamiliaDeBotoes DoConsole;
    if (FamiliaDaPlataforma(NomeDaPlataforma, DoConsole)) return DoConsole;
    return FamiliaDoAparelho(NomeDoAparelho, bEhControle);
}

std::string PosicaoDaTecla(const std::string& Tecla)
{
    for (const FPosicao& P : Posicoes)
    {
        if (Tecla == P.Tecla) return P.Posicao;
    }
    return "";
}

const std::vector<std::string>& PosicoesComDesenho()
{
    static const std::vector<std::string> Todas = {"Baixo", "Direita", "Esquerda", "Cima", "OmbroEsquerdo",
        "OmbroDireito", "GatilhoEsquerdo", "GatilhoDireito", "CliqueEsquerdo", "CliqueDireito", "AnalogicoEsquerdo",
        "AnalogicoDireito", "DirecionalCima", "DirecionalBaixo", "DirecionalEsquerda", "DirecionalDireita",
        "EspecialEsquerdo", "EspecialDireito"};
    return Todas;
}

std::string LinhaDoDesenho(EFamiliaDeBotoes Familia, const std::string& Tecla)
{
    if (Familia == EFamiliaDeBotoes::Teclado) return "";
    const std::string Posicao = PosicaoDaTecla(Tecla);
    if (Posicao.empty()) return "";
    return std::string(PrefixoDaFamilia(Familia)) + "_" + Posicao;
}

// Os nomes em palavras (PDS_TX nas listas acima) saem no idioma do jogo; os outros ("LB", "F5", "Enter") não estão
// na lista de traduções e ficam como são, sem aviso de falta (ver PDSTextosDaTela.h).
std::string NomeEscritoDaTecla(EFamiliaDeBotoes Familia, const std::string& Tecla)
{
    const int Indice = IndiceDaPosicao(PosicaoDaTecla(Tecla));
    if (Familia != EFamiliaDeBotoes::Teclado && Indice >= 0)
    {
        switch (Familia)
        {
        case EFamiliaDeBotoes::Xbox: return TextoDaTela(NomesDoXbox[Indice], false);
        case EFamiliaDeBotoes::PlayStation: return TextoDaTela(NomesDoPlayStation[Indice], false);
        case EFamiliaDeBotoes::Nintendo: return TextoDaTela(NomesDaNintendo[Indice], false);
        case EFamiliaDeBotoes::Teclado: break;
        }
    }
    for (const FNomeDeTecla& N : NomesDoTeclado)
    {
        if (Tecla == N.Tecla) return TextoDaTela(N.Nome, false);
    }
    return Tecla;
}

const std::vector<std::string>& MarcasConhecidas()
{
    static const std::vector<std::string> Todas = [] {
        std::vector<std::string> Nomes;
        for (const FMarca& M : Marcas) Nomes.push_back(M.Nome);
        return Nomes;
    }();
    return Todas;
}

std::vector<std::string> ConferirMarcas(const std::string& Texto)
{
    std::vector<std::string> Erros;
    size_t i = 0;
    while (i < Texto.size())
    {
        const size_t Abre = Texto.find_first_of("{}", i);
        if (Abre == std::string::npos) break;
        if (Texto[Abre] == '}')
        {
            Erros.push_back("} sem {");
            i = Abre + 1;
            continue;
        }
        const size_t Fecha = Texto.find_first_of("{}", Abre + 1);
        if (Fecha == std::string::npos || Texto[Fecha] == '{')
        {
            Erros.push_back("{ sem }");
            i = Abre + 1;
            continue;
        }
        const std::string Nome = Texto.substr(Abre + 1, Fecha - Abre - 1);
        if (!AcharMarca(Nome)) Erros.push_back("marca desconhecida: {" + Nome + "}");
        i = Fecha + 1;
    }
    return Erros;
}

EFamiliaDeBotoes FamiliaDoPerfil(EPerfilDeTeclas Perfil, EFamiliaDeBotoes DoJogador)
{
    if (Perfil != EPerfilDeTeclas::Controle) return EFamiliaDeBotoes::Teclado;
    return DoJogador == EFamiliaDeBotoes::Teclado ? EFamiliaDeBotoes::Xbox : DoJogador;
}

EFamiliaDeBotoes FamiliaDoControleNasOpcoes(EFamiliaDeBotoes DoJogador, EFamiliaDeBotoes UltimoControleDele,
    const std::vector<EFamiliaDeBotoes>& DosOutros)
{
    if (DoJogador != EFamiliaDeBotoes::Teclado) return DoJogador;
    if (UltimoControleDele != EFamiliaDeBotoes::Teclado) return UltimoControleDele;
    for (const EFamiliaDeBotoes Outro : DosOutros)
    {
        if (Outro != EFamiliaDeBotoes::Teclado) return Outro;
    }
    return EFamiliaDeBotoes::Xbox;
}

std::string DesenhoDaTecla(EFamiliaDeBotoes Familia, const std::string& Tecla)
{
    if (Tecla.empty()) return "";
    const std::string Linha = LinhaDoDesenho(Familia, Tecla);
    if (!Linha.empty()) return "<img id=\"" + Linha + "\"/>";
    return "<tecla>" + Escapar(NomeEscritoDaTecla(Familia, Tecla), true) + "</>";
}

std::string DesenhoDoBotao(EFamiliaDeBotoes DoJogador, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao, const FTeclas& Teclas,
    const FTeclas& Padroes)
{
    return DesenhoDaTecla(FamiliaDoPerfil(Perfil, DoJogador), TeclaEfetiva(Teclas, Padroes, Perfil, Botao));
}

std::string NomeDoBotaoNoAparelho(EFamiliaDeBotoes DoJogador, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao, const FTeclas& Teclas,
    const FTeclas& Padroes)
{
    const std::string& Tecla = TeclaEfetiva(Teclas, Padroes, Perfil, Botao);
    return Tecla.empty() ? "" : NomeEscritoDaTecla(FamiliaDoPerfil(Perfil, DoJogador), Tecla);
}

std::string TrocarMarcas(const std::string& Texto, EFamiliaDeBotoes Familia, EPerfilDeTeclas Perfil, const FTeclas& Teclas,
    const FTeclas& Padroes, const FTeclasFixas& Fixas)
{
    return TrocarMarcasComo(Texto, Familia, Perfil, Teclas, Padroes, Fixas, true);
}

std::string TrocarMarcasPorNomes(const std::string& Texto, EFamiliaDeBotoes Familia, EPerfilDeTeclas Perfil, const FTeclas& Teclas,
    const FTeclas& Padroes, const FTeclasFixas& Fixas)
{
    return TrocarMarcasComo(Texto, Familia, Perfil, Teclas, Padroes, Fixas, false);
}

EResultadoDaTroca ConferirTeclaFixa(const FTeclasFixas& Fixas, EPerfilDeTeclas Perfil, const std::string& Tecla)
{
    const auto FixaEm = [&Tecla](const FTeclasFixasDoPerfil& Deste)
    {
        for (const std::vector<std::string>* Lista : {&Deste.Mover, &Deste.Direcional, &Deste.Provocar, &Deste.Ocupadas})
            for (const std::string& Fixa : *Lista)
                if (Fixa == Tecla) return true;
        return false;
    };
    if (FixaEm(Fixas.Perfis[static_cast<int>(Perfil)])) return EResultadoDaTroca::NaoServe;
    if (Perfil == EPerfilDeTeclas::Setas || Perfil == EPerfilDeTeclas::Wasd)
    {
        const EPerfilDeTeclas Outro = Perfil == EPerfilDeTeclas::Setas ? EPerfilDeTeclas::Wasd : EPerfilDeTeclas::Setas;
        if (FixaEm(Fixas.Perfis[static_cast<int>(Outro)])) return EResultadoDaTroca::DoOutroLado;
    }
    return EResultadoDaTroca::Trocou;
}

} // namespace Regras
} // namespace PDS

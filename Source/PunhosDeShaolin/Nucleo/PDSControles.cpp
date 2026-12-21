// PUNHOS DE SHAOLIN — trocar os botões (ver PDSControles.h).
#include "PDSControles.h"

namespace PDS
{
namespace Regras
{

namespace
{
const char* const NomesDosBotoes[NumeroDeBotoes] = { "soco", "chute", "especial", "defender", "pular", "agarrar", "furia" };
const char* const NomesDosPerfis[NumeroDePerfis] = { "controle", "teclado", "setas", "wasd" };

// Andar, direcional, pausa, mudo (M) e o sistema: não trocam em nenhum perfil.
const char* const Reservadas[] = {
    "Escape", "Enter", "Tab", "M", "F1", "F11", "F12", "LeftCommand", "RightCommand", "LeftWindows", "RightWindows",
    "W", "A", "S", "D", "Up", "Down", "Left", "Right",
    "Gamepad_LeftX", "Gamepad_LeftY", "Gamepad_RightX", "Gamepad_RightY", "Gamepad_Left2D", "Gamepad_Right2D",
    "Gamepad_LeftStick_Up", "Gamepad_LeftStick_Down", "Gamepad_LeftStick_Left", "Gamepad_LeftStick_Right",
    "Gamepad_RightStick_Up", "Gamepad_RightStick_Down", "Gamepad_RightStick_Left", "Gamepad_RightStick_Right",
    "Gamepad_DPad_Up", "Gamepad_DPad_Down", "Gamepad_DPad_Left", "Gamepad_DPad_Right",
    "Gamepad_Special_Left", "Gamepad_Special_Right",
};

bool EhReservada(const std::string& Tecla)
{
    for (const char* R : Reservadas)
        if (Tecla == R) return true;
    return false;
}

bool ComecaCom(const std::string& Texto, const char* Prefixo)
{
    return Texto.compare(0, std::string(Prefixo).size(), Prefixo) == 0;
}

int Indice(EBotaoDoJogo Botao) { return static_cast<int>(Botao); }
int Indice(EPerfilDeTeclas Perfil) { return static_cast<int>(Perfil); }
} // namespace

const char* NomeDoBotao(EBotaoDoJogo Botao) { return NomesDosBotoes[Indice(Botao)]; }
const char* NomeDoPerfil(EPerfilDeTeclas Perfil) { return NomesDosPerfis[Indice(Perfil)]; }

bool LerBotao(const std::string& Nome, EBotaoDoJogo& Saida)
{
    for (int i = 0; i < NumeroDeBotoes; ++i)
    {
        if (Nome == NomesDosBotoes[i])
        {
            Saida = static_cast<EBotaoDoJogo>(i);
            return true;
        }
    }
    return false;
}

bool LerPerfil(const std::string& Nome, EPerfilDeTeclas& Saida)
{
    for (int i = 0; i < NumeroDePerfis; ++i)
    {
        if (Nome == NomesDosPerfis[i])
        {
            Saida = static_cast<EPerfilDeTeclas>(i);
            return true;
        }
    }
    return false;
}

bool EhTeclaDeControle(const std::string& Tecla)
{
    return ComecaCom(Tecla, "Gamepad_");
}

std::string TeclaComoBotao(const std::string& Tecla)
{
    if (Tecla == "Gamepad_LeftTriggerAxis") return "Gamepad_LeftTrigger";
    if (Tecla == "Gamepad_RightTriggerAxis") return "Gamepad_RightTrigger";
    return Tecla;
}

bool TeclaServeNoPerfil(EPerfilDeTeclas Perfil, const std::string& Tecla)
{
    if (Tecla.empty() || EhReservada(Tecla)) return false;
    if (Tecla.find("Mouse") != std::string::npos) return false;
    // Só botões do controle de verdade (não os eixos de gatilho analógico, que viram botão nos *_Trigger).
    if (Tecla == "Gamepad_LeftTriggerAxis" || Tecla == "Gamepad_RightTriggerAxis") return false;
    return (Perfil == EPerfilDeTeclas::Controle) == EhTeclaDeControle(Tecla);
}

const std::string& TeclaEfetiva(const FTeclas& Teclas, const FTeclas& Padroes, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao)
{
    const FTeclasDoPerfil& Deste = Teclas.Perfis[Indice(Perfil)];
    // Perfil mudado com um botão faltando (progresso antigo ou torto): esse botão fica no padrão.
    const std::string& DoJogador = Deste.Tecla[Indice(Botao)];
    return Deste.Mudado && !DoJogador.empty() ? DoJogador : Padroes.Perfis[Indice(Perfil)].Tecla[Indice(Botao)];
}

EResultadoDaTroca TrocarTecla(FTeclas& Teclas, const FTeclas& Padroes, EPerfilDeTeclas Perfil, EBotaoDoJogo Botao, const std::string& Tecla)
{
    if (!TeclaServeNoPerfil(Perfil, Tecla)) return EResultadoDaTroca::NaoServe;
    // Teclado dividido: as setas e o WASD são o mesmo teclado; um não pega tecla do outro.
    if (Perfil == EPerfilDeTeclas::Setas || Perfil == EPerfilDeTeclas::Wasd)
    {
        const EPerfilDeTeclas Outro = Perfil == EPerfilDeTeclas::Setas ? EPerfilDeTeclas::Wasd : EPerfilDeTeclas::Setas;
        for (int b = 0; b < NumeroDeBotoes; ++b)
        {
            if (TeclaEfetiva(Teclas, Padroes, Outro, static_cast<EBotaoDoJogo>(b)) == Tecla) return EResultadoDaTroca::DoOutroLado;
        }
    }
    FTeclasDoPerfil& Deste = Teclas.Perfis[Indice(Perfil)];
    // A mesma tecla: nada muda (nem o perfil passa a "mudado", o que congelaria o padrão no progresso).
    if (TeclaEfetiva(Teclas, Padroes, Perfil, Botao) == Tecla) return EResultadoDaTroca::Igual;
    // Primeiro a tabela inteira do perfil com o que vale agora; depois a troca.
    for (int b = 0; b < NumeroDeBotoes; ++b)
    {
        Deste.Tecla[b] = TeclaEfetiva(Teclas, Padroes, Perfil, static_cast<EBotaoDoJogo>(b));
    }
    Deste.Mudado = true;
    std::string& Atual = Deste.Tecla[Indice(Botao)];
    EResultadoDaTroca Resultado = EResultadoDaTroca::Trocou;
    for (int b = 0; b < NumeroDeBotoes; ++b)
    {
        if (b != Indice(Botao) && Deste.Tecla[b] == Tecla)
        {
            Deste.Tecla[b] = Atual;     // o outro botão fica com a tecla antiga (nenhum botão fica sem tecla)
            Resultado = EResultadoDaTroca::Permutou;
        }
    }
    Atual = Tecla;
    return Resultado;
}

void VoltarAoPadrao(FTeclas& Teclas, EPerfilDeTeclas Perfil)
{
    Teclas.Perfis[Indice(Perfil)] = FTeclasDoPerfil();
}

bool LerLinhaDasTeclas(FTeclas& Teclas, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "tecla.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Resto = Chave.substr(Prefixo.size());
    const size_t Ponto = Resto.find('.');
    EPerfilDeTeclas Perfil{};
    EBotaoDoJogo Botao{};
    if (Ponto == std::string::npos || !LerPerfil(Resto.substr(0, Ponto), Perfil) || !LerBotao(Resto.substr(Ponto + 1), Botao)) return true;
    if (!TeclaServeNoPerfil(Perfil, Valor)) return true;
    FTeclasDoPerfil& Deste = Teclas.Perfis[Indice(Perfil)];
    Deste.Mudado = true;
    Deste.Tecla[Indice(Botao)] = Valor;
    return true;
}

std::string EscreverTeclas(const FTeclas& Teclas)
{
    std::string T;
    for (int p = 0; p < NumeroDePerfis; ++p)
    {
        const FTeclasDoPerfil& Deste = Teclas.Perfis[p];
        if (!Deste.Mudado) continue;
        for (int b = 0; b < NumeroDeBotoes; ++b)
        {
            if (Deste.Tecla[b].empty()) continue;
            T += std::string("tecla.") + NomesDosPerfis[p] + "." + NomesDosBotoes[b] + "=" + Deste.Tecla[b] + "\n";
        }
    }
    return T;
}

bool ConfirmarFicaADireita(const std::string& TeclaDeConfirmarDaPlataforma)
{
    return TeclaDeConfirmarDaPlataforma == "Gamepad_FaceButton_Right";
}

std::vector<EPerfilDeTeclas> PerfisNasOpcoes(bool bTemTeclado)
{
    if (!bTemTeclado) return {EPerfilDeTeclas::Controle};
    return {EPerfilDeTeclas::Controle, EPerfilDeTeclas::Teclado, EPerfilDeTeclas::Setas, EPerfilDeTeclas::Wasd};
}

std::string TeclaDoMenuNaPlataforma(const std::string& Tecla, bool bConfirmarADireita)
{
    if (!bConfirmarADireita) return Tecla;
    if (Tecla == "Gamepad_FaceButton_Bottom") return "Gamepad_FaceButton_Right";
    if (Tecla == "Gamepad_FaceButton_Right") return "Gamepad_FaceButton_Bottom";
    return Tecla;
}

FTeclaNaEscolha TeclaNaEscolha(const std::string& Tecla, bool bConfirmarADireita)
{
    FTeclaNaEscolha Lida;
    using C = EComandoDaEscolha;
    if (EhTeclaDeControle(Tecla))
    {
        const std::string T = TeclaDoMenuNaPlataforma(Tecla, bConfirmarADireita);
        if (T == "Gamepad_Special_Right" || T == "Gamepad_FaceButton_Bottom") Lida.Comando = C::Confirmar;
        else if (T == "Gamepad_FaceButton_Right") Lida.Comando = C::Voltar;
        else if (T == "Gamepad_DPad_Left") Lida.Comando = C::Esquerda;
        else if (T == "Gamepad_DPad_Right") Lida.Comando = C::Direita;
        else if (T == "Gamepad_DPad_Up") Lida.Comando = C::TrajeAcima;
        else if (T == "Gamepad_DPad_Down") Lida.Comando = C::TrajeAbaixo;
        else if (T == "Gamepad_FaceButton_Top") Lida.Comando = C::Aprendiz;
        return Lida;
    }
    if (Tecla == "Enter" || Tecla == "SpaceBar") Lida.Comando = C::Confirmar;
    else if (Tecla == "Escape" || Tecla == "BackSpace") Lida.Comando = C::Voltar;
    else if (Tecla == "Left") Lida.Comando = C::Esquerda;
    else if (Tecla == "Right") Lida.Comando = C::Direita;
    else if (Tecla == "Up") Lida.Comando = C::TrajeAcima;
    else if (Tecla == "Down") Lida.Comando = C::TrajeAbaixo;
    else if (Tecla == "Tab") Lida.Comando = C::Aprendiz;
    else
    {
        Lida.DoWasd = true;
        if (Tecla == "J") Lida.Comando = C::Confirmar;
        else if (Tecla == "K") Lida.Comando = C::Voltar;
        else if (Tecla == "A") Lida.Comando = C::Esquerda;
        else if (Tecla == "D") Lida.Comando = C::Direita;
        else if (Tecla == "W") Lida.Comando = C::TrajeAcima;
        else if (Tecla == "S") Lida.Comando = C::TrajeAbaixo;
        else if (Tecla == "L") Lida.Comando = C::Aprendiz;
        else Lida.DoWasd = false;
    }
    return Lida;
}

} // namespace Regras
} // namespace PDS

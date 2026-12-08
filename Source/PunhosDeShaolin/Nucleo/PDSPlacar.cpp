// PUNHOS DE SHAOLIN — o placar local (ver PDSPlacar.h).
#include "PDSPlacar.h"

#include <cstdlib>

namespace PDS
{
namespace Regras
{

namespace
{
const std::string Alfabeto = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
const char* const NomesDosModos[ModosDoPlacar] = { "historia", "sobrevivencia" };

std::vector<FLinhaDoPlacar>& LinhasDe(FPlacar& Placar, EModoDoPlacar Modo) { return Placar.Linhas[static_cast<int>(Modo)]; }
const std::vector<FLinhaDoPlacar>& LinhasDe(const FPlacar& Placar, EModoDoPlacar Modo) { return Placar.Linhas[static_cast<int>(Modo)]; }

bool LerInteiroLongo(const std::string& Texto, long long& Saida)
{
    if (Texto.empty()) return false;
    char* Fim = nullptr;
    const long long Valor = std::strtoll(Texto.c_str(), &Fim, 10);
    if (!Fim || *Fim != '\0') return false;
    Saida = Valor;
    return true;
}
} // namespace

int PosicaoNoPlacar(const FPlacar& Placar, EModoDoPlacar Modo, long long Pontos)
{
    if (Pontos <= 0) return -1;
    const std::vector<FLinhaDoPlacar>& Linhas = LinhasDe(Placar, Modo);
    int Posicao = 0;
    while (Posicao < static_cast<int>(Linhas.size()) && Linhas[static_cast<size_t>(Posicao)].Pontos >= Pontos) ++Posicao;
    return Posicao < TamanhoDoPlacar ? Posicao : -1;
}

int InserirNoPlacar(FPlacar& Placar, EModoDoPlacar Modo, const FLinhaDoPlacar& Linha)
{
    const int Posicao = PosicaoNoPlacar(Placar, Modo, Linha.Pontos);
    if (Posicao < 0) return -1;
    std::vector<FLinhaDoPlacar>& Linhas = LinhasDe(Placar, Modo);
    Linhas.insert(Linhas.begin() + Posicao, Linha);
    if (static_cast<int>(Linhas.size()) > TamanhoDoPlacar) Linhas.resize(TamanhoDoPlacar);
    return Posicao;
}

bool IniciaisValidas(const std::string& Iniciais)
{
    if (static_cast<int>(Iniciais.size()) != LetrasDasIniciais) return false;
    for (char C : Iniciais)
        if (Alfabeto.find(C) == std::string::npos) return false;
    return true;
}

FEditorDeIniciais ComecarIniciais(const std::string& Ultimas)
{
    FEditorDeIniciais Editor;
    if (IniciaisValidas(Ultimas)) Editor.Letras = Ultimas;
    return Editor;
}

void MudarLetra(FEditorDeIniciais& Editor, int Passo)
{
    if (Editor.Pronto || Passo == 0) return;
    const int Total = static_cast<int>(Alfabeto.size());
    char& Letra = Editor.Letras[static_cast<size_t>(Editor.Cursor)];
    const size_t Onde = Alfabeto.find(Letra);
    const int Atual = Onde == std::string::npos ? 0 : static_cast<int>(Onde);
    const int Nova = ((Atual + (Passo > 0 ? 1 : -1)) % Total + Total) % Total;
    Letra = Alfabeto[static_cast<size_t>(Nova)];
}

void ConfirmarLetra(FEditorDeIniciais& Editor)
{
    if (Editor.Pronto) return;
    if (Editor.Cursor >= LetrasDasIniciais - 1) Editor.Pronto = true;
    else ++Editor.Cursor;
}

void VoltarLetra(FEditorDeIniciais& Editor)
{
    if (Editor.Pronto || Editor.Cursor == 0) return;
    --Editor.Cursor;
}

bool LerLinhaDoPlacar(FPlacar& Placar, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "placar.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Resto = Chave.substr(Prefixo.size());
    if (Resto == "iniciais")
    {
        if (IniciaisValidas(Valor)) Placar.UltimasIniciais = Valor;
        return true;
    }
    const size_t Ponto = Resto.find('.');
    if (Ponto == std::string::npos) return true;
    const std::string NomeDoModo = Resto.substr(0, Ponto);
    int Modo = -1;
    for (int m = 0; m < ModosDoPlacar; ++m)
        if (NomeDoModo == NomesDosModos[m]) Modo = m;
    if (Modo < 0) return true;
    // INI|pontos|alcance|jogadores|monges
    std::vector<std::string> Partes;
    size_t Inicio = 0;
    while (true)
    {
        const size_t Barra = Valor.find('|', Inicio);
        Partes.push_back(Valor.substr(Inicio, Barra == std::string::npos ? std::string::npos : Barra - Inicio));
        if (Barra == std::string::npos) break;
        Inicio = Barra + 1;
    }
    if (Partes.size() != 5) return true;
    FLinhaDoPlacar Linha;
    long long Alcance = 0, Jogadores = 0;
    if (!IniciaisValidas(Partes[0]) || !LerInteiroLongo(Partes[1], Linha.Pontos) || !LerInteiroLongo(Partes[2], Alcance)
        || !LerInteiroLongo(Partes[3], Jogadores) || Linha.Pontos <= 0 || Alcance < 0 || Jogadores < 1 || Jogadores > 4)
    {
        return true;
    }
    Linha.Iniciais = Partes[0];
    Linha.Alcance = static_cast<int>(Alcance);
    Linha.Jogadores = static_cast<int>(Jogadores);
    Linha.Monges = Partes[4];
    // Entra pela regra de sempre: a ordem do arquivo não importa e o placar nunca passa de dez.
    InserirNoPlacar(Placar, static_cast<EModoDoPlacar>(Modo), Linha);
    return true;
}

std::string EscreverPlacar(const FPlacar& Placar)
{
    std::string T = "placar.iniciais=" + Placar.UltimasIniciais + "\n";
    for (int m = 0; m < ModosDoPlacar; ++m)
    {
        const std::vector<FLinhaDoPlacar>& Linhas = Placar.Linhas[m];
        for (size_t i = 0; i < Linhas.size(); ++i)
        {
            const FLinhaDoPlacar& L = Linhas[i];
            T += std::string("placar.") + NomesDosModos[m] + "." + std::to_string(i + 1) + "=" + L.Iniciais + "|"
                + std::to_string(L.Pontos) + "|" + std::to_string(L.Alcance) + "|" + std::to_string(L.Jogadores) + "|" + L.Monges + "\n";
        }
    }
    return T;
}

} // namespace Regras
} // namespace PDS

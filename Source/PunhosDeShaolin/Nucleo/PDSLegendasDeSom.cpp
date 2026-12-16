// PUNHOS DE SHAOLIN — as legendas de som (ver PDSLegendasDeSom.h).
#include "PDSLegendasDeSom.h"
#include "PDSIds.h"

#include "PDSRegras.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

std::vector<FLegendaDeSom> LerLegendasDeSom(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FLegendaDeSom> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FLegendaDeSom L;
        std::string Prioridade, Duracao;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            if (Cabecalho[c] == "Id") L.Id = Linha.Campos[c];
            else if (Cabecalho[c] == "Texto") L.Texto = Linha.Campos[c];
            else if (Cabecalho[c] == "Prioridade") Prioridade = Linha.Campos[c];
            else if (Cabecalho[c] == "Duracao") Duracao = Linha.Campos[c];
        }
        std::string Problema;
        float P = 0, D = 0;
        if (L.Id.empty() || L.Texto.empty()) Problema = "sem id ou sem texto";
        else if (!LerNumeroDoCsv(Prioridade, P) || (P != 1 && P != 2 && P != 3)) Problema = "prioridade inválida: " + Prioridade;
        else if (!LerNumeroDoCsv(Duracao, D) || D < 0.5f || D > 10.f) Problema = "duração inválida: " + Duracao;
        else if (AcharLegendaDeSom(Todas, L.Id)) Problema = "id repetido: " + L.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        L.Prioridade = static_cast<int>(P);
        L.Duracao = D;
        Todas.push_back(L);
    }
    return Todas;
}

const FLegendaDeSom* AcharLegendaDeSom(const std::vector<FLegendaDeSom>& Todas, const std::string& Id)
{
    for (const FLegendaDeSom& L : Todas)
        if (MesmoId(L.Id, Id)) return &L;
    return nullptr;
}

ELadoDoSom LadoNaTela(float X)
{
    if (!(std::fabs(X) >= 0.35f)) return ELadoDoSom::Centro;     // NaN cai no centro
    return X < 0 ? ELadoDoSom::Esquerda : ELadoDoSom::Direita;
}

namespace
{
void TirarVencidas(FLegendas& Legendas, float Agora)
{
    Legendas.Linhas.erase(std::remove_if(Legendas.Linhas.begin(), Legendas.Linhas.end(),
        [Agora](const FLinhaDeLegenda& L) { return L.Ate <= Agora; }), Legendas.Linhas.end());
}
}

bool MostrarLegenda(FLegendas& Legendas, const FLegendaDeSom& Legenda, ELadoDoSom Lado, float Agora)
{
    TirarVencidas(Legendas, Agora);
    // O mesmo som do mesmo lado renova e conta; vai para baixo (a mais nova).
    for (size_t I = 0; I < Legendas.Linhas.size(); ++I)
    {
        FLinhaDeLegenda& L = Legendas.Linhas[I];
        if (L.Id == Legenda.Id && L.Lado == Lado)
        {
            FLinhaDeLegenda Renovada = L;
            ++Renovada.Vezes;
            Renovada.Ate = Agora + Legenda.Duracao;
            Legendas.Linhas.erase(Legendas.Linhas.begin() + static_cast<long>(I));
            Legendas.Linhas.push_back(Renovada);
            return true;
        }
    }
    if (static_cast<int>(Legendas.Linhas.size()) >= LinhasDeLegenda)
    {
        // A menos importante, e entre as iguais a que some antes.
        size_t Pior = 0;
        for (size_t I = 1; I < Legendas.Linhas.size(); ++I)
        {
            const FLinhaDeLegenda& A = Legendas.Linhas[I];
            const FLinhaDeLegenda& B = Legendas.Linhas[Pior];
            if (A.Prioridade < B.Prioridade || (A.Prioridade == B.Prioridade && A.Ate < B.Ate)) Pior = I;
        }
        if (Legendas.Linhas[Pior].Prioridade > Legenda.Prioridade) return false;
        Legendas.Linhas.erase(Legendas.Linhas.begin() + static_cast<long>(Pior));
    }
    FLinhaDeLegenda Nova;
    Nova.Id = Legenda.Id;
    Nova.Texto = Legenda.Texto;
    Nova.Lado = Lado;
    Nova.Prioridade = Legenda.Prioridade;
    Nova.Ate = Agora + Legenda.Duracao;
    Legendas.Linhas.push_back(Nova);
    return true;
}

const std::vector<FLinhaDeLegenda>& LinhasDaLegenda(FLegendas& Legendas, float Agora)
{
    TirarVencidas(Legendas, Agora);
    return Legendas.Linhas;
}

std::string TextoDaLegenda(const FLinhaDeLegenda& Linha)
{
    std::string T = "[" + Linha.Texto + "]";
    if (Linha.Vezes > 1) T += " \xC3\x97" + std::to_string(Linha.Vezes);             // ×
    if (Linha.Lado == ELadoDoSom::Esquerda) T = "\xE2\x97\x80 " + T;                 // ◀
    else if (Linha.Lado == ELadoDoSom::Direita) T += " \xE2\x96\xB6";                // ▶
    return T;
}

} // namespace Regras
} // namespace PDS

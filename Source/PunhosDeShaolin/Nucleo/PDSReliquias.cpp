// PUNHOS DE SHAOLIN — as relíquias escondidas (ver PDSReliquias.h).
#include "PDSReliquias.h"
#include "PDSIds.h"

#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

namespace
{
bool IdValido(const std::string& Id)
{
    if (Id.empty()) return false;
    for (char C : Id)
    {
        const bool Letra = (C >= 'a' && C <= 'z') || (C >= 'A' && C <= 'Z');
        const bool Digito = C >= '0' && C <= '9';
        if (!Letra && !Digito) return false;
    }
    return true;
}
}

std::vector<FReliquia> LerReliquias(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FReliquia> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FReliquia R;
        std::string Fase;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            if (Cabecalho[c] == "Id") R.Id = Linha.Campos[c];
            else if (Cabecalho[c] == "Fase") Fase = Linha.Campos[c];
            else if (Cabecalho[c] == "Nome") R.Nome = Linha.Campos[c];
            else if (Cabecalho[c] == "Texto") R.Texto = Linha.Campos[c];
        }
        std::string Problema;
        float Numero = 0;
        if (!IdValido(R.Id)) Problema = "id inválido: " + R.Id;
        else if (R.Nome.empty() || R.Texto.empty()) Problema = "sem nome ou sem texto";
        else if (LerNumeroDoCsv(Fase, Numero) && Numero >= 1 && Numero == static_cast<float>(static_cast<int>(Numero)))
            R.Fase = static_cast<int>(Numero);
        else Problema = "fase inválida: " + Fase;
        if (Problema.empty() && AcharReliquia(Todas, R.Id)) Problema = "id repetido: " + R.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todas.push_back(R);
    }
    return Todas;
}

const FReliquia* AcharReliquia(const std::vector<FReliquia>& Todas, const std::string& Id)
{
    for (const FReliquia& R : Todas)
        if (MesmoId(R.Id, Id)) return &R;
    return nullptr;
}

std::vector<const FReliquia*> ReliquiasDaFase(const std::vector<FReliquia>& Todas, int Fase)
{
    std::vector<const FReliquia*> Delas;
    for (const FReliquia& R : Todas)
        if (R.Fase == Fase) Delas.push_back(&R);
    return Delas;
}

bool TemReliquia(const FReliquiasAchadas& Achadas, const std::string& Id)
{
    for (const std::string& Ja : Achadas.Ids)
        if (MesmoId(Ja, Id)) return true;
    return false;
}

bool GuardarReliquia(FReliquiasAchadas& Achadas, const std::string& Id)
{
    if (!IdValido(Id) || TemReliquia(Achadas, Id)) return false;
    Achadas.Ids.push_back(Id);
    return true;
}

int ReliquiasAchadas(const std::vector<FReliquia>& Todas, const FReliquiasAchadas& Achadas, int Fase)
{
    int Quantas = 0;
    for (const FReliquia& R : Todas)
        if ((Fase == 0 || R.Fase == Fase) && TemReliquia(Achadas, R.Id)) ++Quantas;
    return Quantas;
}

int ReliquiasNaFase(const std::vector<FReliquia>& Todas, int Fase)
{
    int Quantas = 0;
    for (const FReliquia& R : Todas)
        if (Fase == 0 || R.Fase == Fase) ++Quantas;
    return Quantas;
}

void PodarReliquias(FReliquiasAchadas& Achadas, const std::vector<FReliquia>& Todas)
{
    std::vector<std::string> Ficam;
    for (const std::string& Id : Achadas.Ids)
        if (AcharReliquia(Todas, Id)) Ficam.push_back(Id);
    Achadas.Ids = Ficam;
}

bool LerLinhaDasReliquias(FReliquiasAchadas& Achadas, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "reliquia.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    if (Valor == "1") GuardarReliquia(Achadas, Chave.substr(Prefixo.size()));
    return true;
}

std::string EscreverReliquias(const FReliquiasAchadas& Achadas)
{
    std::string T;
    for (const std::string& Id : Achadas.Ids) T += "reliquia." + Id + "=1\n";
    return T;
}

} // namespace Regras
} // namespace PDS

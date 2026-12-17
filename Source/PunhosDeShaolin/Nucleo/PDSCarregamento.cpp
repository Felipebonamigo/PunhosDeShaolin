// PUNHOS DE SHAOLIN — a tela de carregamento (ver PDSCarregamento.h).
#include "PDSCarregamento.h"

#include "PDSHistoria.h"
#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

std::vector<FFraseDeCarregamento> LerFrasesDeCarregamento(const std::string& Csv, std::vector<std::string>& Erros)
{
    std::vector<std::string> Cabecalho;
    std::vector<FFraseDeCarregamento> Todas;
    for (const FLinhaCsv& Linha : LerCsv(Csv, Cabecalho, Erros))
    {
        FFraseDeCarregamento F;
        std::string Fase, Tipo;
        for (size_t c = 0; c < Cabecalho.size(); ++c)
        {
            if (Cabecalho[c] == "Id") F.Id = Linha.Campos[c];
            else if (Cabecalho[c] == "Fase") Fase = Linha.Campos[c];
            else if (Cabecalho[c] == "Tipo") Tipo = Linha.Campos[c];
            else if (Cabecalho[c] == "Texto") F.Texto = Linha.Campos[c];
        }
        std::string Problema;
        float Numero = 0;
        if (F.Id.empty() || F.Texto.empty()) Problema = "sem id ou sem texto";
        else if (Fase.empty() || Fase == "todas") F.Fase = FraseDeTodasAsFases;
        else if (LerNumeroDoCsv(Fase, Numero) && Numero >= 0 && Numero == static_cast<float>(static_cast<int>(Numero)))
            F.Fase = static_cast<int>(Numero);
        else Problema = "fase inválida: " + Fase;
        if (Problema.empty())
        {
            if (Tipo == "historia") F.Tipo = ETipoDaFrase::Historia;
            else if (Tipo == "conselho") F.Tipo = ETipoDaFrase::Conselho;
            else Problema = "tipo inválido: " + Tipo;
        }
        for (const FFraseDeCarregamento& Outra : Todas)
            if (Problema.empty() && Outra.Id == F.Id) Problema = "id repetido: " + F.Id;
        if (!Problema.empty())
        {
            Erros.push_back("linha " + std::to_string(Linha.Numero) + ": " + Problema);
            continue;
        }
        Todas.push_back(F);
    }
    return Todas;
}

std::vector<const FFraseDeCarregamento*> FrasesDaFase(const std::vector<FFraseDeCarregamento>& Todas, int Fase)
{
    std::vector<const FFraseDeCarregamento*> Delas;
    for (const FFraseDeCarregamento& F : Todas)
        if (F.Fase == FraseDeTodasAsFases || F.Fase == Fase) Delas.push_back(&F);
    return Delas;
}

const FFraseDeCarregamento* EscolherFraseDeCarregamento(const std::vector<FFraseDeCarregamento>& Todas, int Fase,
                                                         const std::string& Ultima, unsigned Sorteio, bool SoAsDeTodas)
{
    std::vector<const FFraseDeCarregamento*> Candidatas = FrasesDaFase(Todas, SoAsDeTodas ? FraseDeTodasAsFases : Fase);
    if (Candidatas.size() > 1 && !Ultima.empty())
    {
        std::vector<const FFraseDeCarregamento*> Novas;
        for (const FFraseDeCarregamento* F : Candidatas)
            if (F->Id != Ultima) Novas.push_back(F);
        if (!Novas.empty()) Candidatas = Novas;
    }
    if (Candidatas.empty()) return nullptr;
    return Candidatas[Sorteio % Candidatas.size()];
}

float TempoDoCarregamento(const std::string& Texto)
{
    const float Tempo = TempoDeLeitura(Texto);
    return Tempo < LeituraMinimaDoCarregamento ? LeituraMinimaDoCarregamento
         : (Tempo > LeituraMaximaDoCarregamento ? LeituraMaximaDoCarregamento : Tempo);
}

} // namespace Regras
} // namespace PDS

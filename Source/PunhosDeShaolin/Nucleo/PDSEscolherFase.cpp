// PUNHOS DE SHAOLIN — escolher fase (ver PDSEscolherFase.h).
#include "PDSEscolherFase.h"

#include "PDSProgresso.h"

namespace PDS
{
namespace Regras
{

bool PodeEscolherFase(int FaseAlcancada, int Fase)
{
    return Fase >= 1 && Fase <= UltimaFase && Fase <= FaseAlcancada;
}

std::vector<FFaseParaEscolher> FasesParaEscolher(const std::vector<FFase>& Fases, int FaseAlcancada,
                                                 const FRecordesDasFases& Recordes)
{
    std::vector<FFaseParaEscolher> Saida;
    for (int Numero = 1; Numero <= UltimaFase; ++Numero)
    {
        const FFase* Fase = AcharFase(Fases, Numero);
        if (!Fase) continue;
        FFaseParaEscolher F;
        F.Numero = Numero;
        F.Nome = Fase->Nome;
        F.Liberada = PodeEscolherFase(FaseAlcancada, Numero);
        if (const FRecordeDaFase* R = RecordeDaFase(Recordes, Numero))
        {
            F.Medalha = R->Medalha;
            F.MelhorTempo = R->MelhorTempo;
        }
        Saida.push_back(F);
    }
    return Saida;
}

FRegrasDaPartida RegrasDaPartida(bool Avulsa)
{
    FRegrasDaPartida R;
    if (Avulsa)
    {
        R.AvancaNaHistoria = false;
        R.ContaNoCaminho = false;
        R.EntraNoPlacar = false;
        R.ContaVitoria = false;
    }
    return R;
}

} // namespace Regras
} // namespace PDS

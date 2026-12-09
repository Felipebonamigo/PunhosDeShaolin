// PUNHOS DE SHAOLIN — correr e a investida (ver PDSCorrida.h).
#include "PDSCorrida.h"

#include "PDSPoderes.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

bool AvancarCorrida(FCorrida& Corrida, float Forca, bool PodeCorrer, float Dt)
{
    const bool Antes = Corrida.Correndo;
    if (!PodeCorrer || Forca < ForcaParaCorrer)
    {
        Corrida = FCorrida();
        return Antes;
    }
    Corrida.Empurrando += std::max(0.f, Dt);
    Corrida.Correndo = Corrida.Empurrando >= TempoParaCorrer;
    return Corrida.Correndo != Antes;
}

bool PararCorrida(FCorrida& Corrida)
{
    const bool Antes = Corrida.Correndo;
    Corrida = FCorrida();
    return Antes;
}

float RazaoDaCorrida(const FLutador& Lutador)
{
    if (Lutador.Velocidade <= 0.f || Lutador.Corrida <= Lutador.Velocidade) return 1.f;
    return Lutador.Corrida / Lutador.Velocidade;
}

float VelocidadeDoMonge(float Andar, float Razao, bool Correndo, bool NaFuria)
{
    return Andar * (Correndo ? std::max(1.f, Razao) : 1.f) * (NaFuria ? RapidezNaFuria : 1.f);
}

std::string GolpeDoSoco(bool NoAr, bool Correndo)
{
    return NoAr ? "chuteAereo" : Correndo ? "investida" : "soco1";
}

std::string GolpeDoChute(bool NoAr, bool Correndo)
{
    return NoAr ? "chuteAereo" : Correndo ? "investida" : "chute";
}

} // namespace Regras
} // namespace PDS

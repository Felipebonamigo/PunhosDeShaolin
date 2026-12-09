#include "PDSPostura.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

bool DefenderNaPostura(FPostura& P, float DanoDoGolpe, float Multiplicador)
{
    P.DesdeOUltimo = 0.f;
    P.Valor += (PosturaPorGolpe + PosturaPorDano * std::max(0.f, DanoDoGolpe)) * std::max(0.f, Multiplicador);
    if (P.Valor < PosturaMaxima) return false;
    P.Valor = 0.f;
    return true;
}

void AvancarPostura(FPostura& P, float Dt)
{
    Dt = std::max(0.f, Dt);
    const float Antes = P.DesdeOUltimo;
    P.DesdeOUltimo = std::min(99.f, P.DesdeOUltimo + Dt);
    // Só o tempo depois do descanso esvazia.
    const float Esvaziando = std::max(0.f, P.DesdeOUltimo - std::max(Antes, DescansoDaPostura));
    P.Valor = std::max(0.f, P.Valor - RecuperacaoDaPostura * Esvaziando);
}

void ZerarPostura(FPostura& P)
{
    P.Valor = 0.f;
}

float FracaoDaPostura(const FPostura& P)
{
    return std::min(1.f, std::max(0.f, P.Valor / PosturaMaxima));
}

float TempoDaGuardaQuebrada(bool Chefe)
{
    return Chefe ? GuardaQuebradaNoChefe : GuardaQuebrada;
}

} // namespace Regras
} // namespace PDS

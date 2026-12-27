// PUNHOS DE SHAOLIN — a beira que cai. Ver PDSBeira.h.
#include "PDSBeira.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

FBeira ComecarBeira(const std::vector<float>& Eixos)
{
    FBeira Beira;
    Beira.Eixos = Eixos;
    Beira.DePe.assign(Eixos.size(), true);
    return Beira;
}

int PisarNaBeira(FBeira& Beira, float Eixo)
{
    if (Beira.Tremendo >= 0) return -1;
    float Perto = AlcanceDaPisadaNaBeira;
    for (int k = 0; k < static_cast<int>(Beira.Eixos.size()); ++k)
    {
        const float Longe = std::fabs(Beira.Eixos[k] - Eixo);
        if (!Beira.DePe[k] || Longe > Perto) continue;
        Perto = Longe;
        Beira.Tremendo = k;
    }
    if (Beira.Tremendo >= 0) Beira.Falta = TempoDeTremer;
    return Beira.Tremendo;
}

int AvancarBeira(FBeira& Beira, float Dt)
{
    if (Beira.Tremendo < 0) return -1;
    Beira.Falta -= Dt;
    if (Beira.Falta > 0.f) return -1;
    const int Caiu = Beira.Tremendo;
    Beira.DePe[Caiu] = false;
    Beira.Tremendo = -1;
    return Caiu;
}

int LajesDePe(const FBeira& Beira)
{
    return static_cast<int>(std::count(Beira.DePe.begin(), Beira.DePe.end(), true));
}

} // namespace Regras
} // namespace PDS

// PUNHOS DE SHAOLIN — a reação imediata ao golpe. Ver PDSReacao.h.
#include "PDSReacao.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

EReacaoDoCorpo QualReacao(float Dano, bool GolpeVemDeFrente)
{
    if (!GolpeVemDeFrente) return EReacaoDoCorpo::Costas;
    return Dano >= DanoDaReacaoForte ? EReacaoDoCorpo::Forte : EReacaoDoCorpo::Leve;
}

int ProximaReacao(int Ultima, int Quantas)
{
    if (Quantas <= 0) return -1;
    return Ultima < 0 ? 0 : (Ultima + 1) % Quantas;
}

float TremidaDoImpacto(int Quadro, float Resta, float Pausa, float Dano)
{
    if (Pausa <= 0.f || Resta <= 0.f) return 0.f;
    const float Forca = std::min(TremidaNoMaximo, 1.5f + Dano * 0.2f);
    return (Quadro % 2 == 0 ? 1.f : -1.f) * Forca * std::min(1.f, Resta / Pausa);
}

bool ApanhouNoAperto(FAperto& Aperto)
{
    Aperto.SemApanhar = 0.f;
    if (++Aperto.Golpes < GolpesQueDerrubam) return false;
    Aperto.Golpes = 0;
    return true;
}

void AvancarAperto(FAperto& Aperto, float Dt)
{
    Aperto.SemApanhar += Dt;
    if (Aperto.SemApanhar >= JanelaDoAperto) Aperto.Golpes = 0;
}

} // namespace Regras
} // namespace PDS

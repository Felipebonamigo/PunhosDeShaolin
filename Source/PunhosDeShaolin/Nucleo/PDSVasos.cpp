// PUNHOS DE SHAOLIN — vasos quebráveis. Ver PDSVasos.h.
#include "PDSVasos.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

FVaso NovoVaso(int Resistencia)
{
    FVaso Vaso;
    Vaso.Resistencia = std::min(ResistenciaMaximaDoVaso, std::max(1, Resistencia));
    return Vaso;
}

bool AcertarVaso(FVaso& Vaso, bool DoJogador)
{
    if (Vaso.Quebrado || !DoJogador) return false;
    ++Vaso.Golpes;
    if (Vaso.Golpes < Vaso.Resistencia) return false;
    Vaso.Quebrado = true;
    return true;
}

int GolpesQueFaltam(const FVaso& Vaso)
{
    return Vaso.Quebrado ? 0 : std::max(0, Vaso.Resistencia - Vaso.Golpes);
}

EItem ItemDoVaso(EConteudoDoVaso Conteudo, bool AlguemPrecisaDeVida)
{
    switch (Conteudo)
    {
    case EConteudoDoVaso::Cha: return EItem::Cha;
    case EConteudoDoVaso::Pergaminho: return EItem::Pergaminho;
    case EConteudoDoVaso::Sorteado: return AlguemPrecisaDeVida ? EItem::Cha : EItem::Pergaminho;
    case EConteudoDoVaso::Nada: break;
    }
    return EItem::Nenhum;
}

} // namespace Regras
} // namespace PDS

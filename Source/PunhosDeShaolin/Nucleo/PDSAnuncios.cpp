// PUNHOS DE SHAOLIN — anúncios, clarões e tremores. Ver PDSAnuncios.h.
#include "PDSAnuncios.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

std::string TextoDoAnuncio(EAnuncio Anuncio)
{
    switch (Anuncio)
    {
    case EAnuncio::Arremesso: return "ARREMESSO!";
    case EAnuncio::Finalizacao: return "FINALIZAÇÃO";
    case EAnuncio::Finalize: return "FINALIZE!";
    case EAnuncio::Invocacao: return "INVOCAÇÃO";
    case EAnuncio::ChefeDerrotado: return "CHEFE DERROTADO";
    case EAnuncio::CaminhoLivre: return "CAMINHO LIVRE";
    case EAnuncio::Golpe:
    case EAnuncio::Especial:
    case EAnuncio::Combo:
        break;
    }
    return "";
}

bool PassouMarcoDoCombo(int Antes, int Depois)
{
    if (Depois <= Antes || Depois <= 0) return false;
    return Depois / PassoDoMarcoDoCombo > std::max(0, Antes) / PassoDoMarcoDoCombo;
}

std::string TextoDoCombo(int Contagem)
{
    return "COMBO ×" + std::to_string(Contagem);
}

FClarao DadosDoClarao(EClarao Clarao)
{
    FClarao C;
    switch (Clarao)
    {
    case EClarao::AcertoForte: C.Cor = { 1.f, 1.f, 1.f }; C.Duracao = 0.12f; break;
    case EClarao::Finalizacao: C.Cor = { 0.f, 0.f, 0.f }; C.Duracao = 0.25f; break;
    case EClarao::MorteFinalizada: C.Cor = { 1.f, 42.f / 255.f, 26.f / 255.f }; C.Duracao = 0.5f; break;
    case EClarao::FaseConcluida: C.Cor = { 1.f, 1.f, 1.f }; C.Duracao = 0.4f; break;
    }
    return C;
}

float OpacidadeDoClarao(const FClarao& Clarao, float Tempo, float Intensidade)
{
    const float Resta = Clarao.Duracao - std::max(0.f, Tempo);
    if (Resta <= 0.f) return 0.f;
    return std::min(OpacidadeMaximaDoClarao, Resta) * std::max(0.f, std::min(1.f, Intensidade));
}

} // namespace Regras
} // namespace PDS

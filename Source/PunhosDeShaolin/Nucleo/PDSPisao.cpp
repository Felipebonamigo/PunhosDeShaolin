#include "PDSPisao.h"

#include "PDSCorrida.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

bool ChuteViraPisao(bool NoAr, bool Correndo, const std::vector<FPlano>& Caidos, FPlano Frente)
{
    if (NoAr || Correndo || Caidos.empty()) return false;
    return EscolherAlvoNaDirecao(Caidos, Frente, AlcanceDoPisao, MeioConeDoPisao) >= 0;
}

std::string GolpeDoChuteOuPisao(bool NoAr, bool Correndo, const std::vector<FPlano>& Caidos, FPlano Frente)
{
    return ChuteViraPisao(NoAr, Correndo, Caidos, Frente) ? std::string(IdDoPisao) : GolpeDoChute(NoAr, Correndo);
}

bool AguentaPisao(int PisoesNestaQueda)
{
    return PisoesNestaQueda < MaximoDePisoesPorQueda;
}

FAcertoResultado ResolverPisao(const FAcertoEntrada& Golpe, const FAlvo& Alvo)
{
    FAcertoResultado R;
    const float Dano = std::max(0.f, std::round(Golpe.Dano));
    R.DanoAplicado = Dano;
    R.VidaRestante = std::max(0.f, Alvo.Vida - Dano);
    R.Reacao = R.VidaRestante <= 0.f ? EReacao::Morto : EReacao::Aguentou;
    R.Forte = true;
    return R;
}

} // namespace Regras
} // namespace PDS

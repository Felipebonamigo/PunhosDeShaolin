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
    // A distância para o lado conta no referencial de quem pisa: só vale o caído que a caixa do acerto alcança.
    const float Tamanho = std::sqrt(Frente.X * Frente.X + Frente.Y * Frente.Y);
    if (Tamanho <= 1e-4f) return false;
    std::vector<FPlano> Alcancaveis;
    for (const FPlano& C : Caidos)
    {
        const float Lado = std::fabs((C.X * -Frente.Y + C.Y * Frente.X) / Tamanho);
        if (Lado <= LarguraDoPisao) Alcancaveis.push_back(C);
    }
    return EscolherAlvoNaDirecao(Alcancaveis, Frente, AlcanceDoPisao, MeioConeDoPisao) >= 0;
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

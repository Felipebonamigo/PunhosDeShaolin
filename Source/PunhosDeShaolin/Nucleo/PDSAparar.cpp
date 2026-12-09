#include "PDSAparar.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

bool ApertouDefesa(FAparar& A)
{
    if (A.DesdeAJanela < IntervaloDoAparar) return false;
    A.DesdeAJanela = 0.f;
    return true;
}

void AvancarAparar(FAparar& A, float Dt)
{
    A.DesdeAJanela = std::min(99.f, A.DesdeAJanela + std::max(0.f, Dt));
}

bool NaJanelaDoAparar(const FAparar& A, float Folga)
{
    return A.DesdeAJanela <= JanelaDoAparar + std::max(0.f, Folga);
}

bool ApararGolpe(const FAparar& A, FEsquiva& E, FCombo& Combo, const FAcertoEntrada& Golpe, bool Defendendo,
                 bool VemDeFrente, float Folga)
{
    if (!Defendendo || !VemDeFrente || Golpe.IgnoraDefesa || !NaJanelaDoAparar(A, Folga)) return false;
    Combo.Chi = std::min(ChiMaximo, Combo.Chi + ChiDoAparar);
    E.Contra = JanelaDoContra;
    return true;
}

float DesequilibrioDeQuemBateu(bool Chefe)
{
    return Chefe ? DesequilibrioNoChefe : DesequilibrioDoAparar;
}

} // namespace Regras
} // namespace PDS

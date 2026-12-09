// PUNHOS DE SHAOLIN — o "Continuar?" do fim de jogo (ver PDSContinuar.h).
#include "PDSContinuar.h"

#include <cmath>

namespace PDS
{
namespace Regras
{

bool PodeContinuar(bool Sobrevivencia, bool DesafioDosQuatro)
{
    return !Sobrevivencia && !DesafioDosQuatro;
}

void AbrirContinuar(FContinuar& Continuar)
{
    Continuar.Aberto = true;
    Continuar.Restante = ContagemDoContinuar;
}

bool AvancarContinuar(FContinuar& Continuar, float Dt)
{
    if (!Continuar.Aberto || Dt <= 0) return false;
    Continuar.Restante -= Dt;
    if (Continuar.Restante > 0) return false;
    Continuar.Restante = 0;
    Continuar.Aberto = false;
    return true;
}

bool AceitarContinuar(FContinuar& Continuar)
{
    if (!Continuar.Aberto) return false;
    Continuar.Aberto = false;
    Continuar.Restante = 0;
    ++Continuar.Usados;
    return true;
}

int NumeroDoContinuar(const FContinuar& Continuar)
{
    if (!Continuar.Aberto) return 0;
    return static_cast<int>(std::ceil(Continuar.Restante - 1e-4f));
}

} // namespace Regras
} // namespace PDS

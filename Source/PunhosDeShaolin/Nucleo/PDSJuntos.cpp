// PUNHOS DE SHAOLIN — juntos é melhor. Ver PDSJuntos.h.
#include "PDSJuntos.h"

#include "PDSFase.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

bool AvancarLevantar(FLevantar& Levantar, int Ajudando, float Dt)
{
    if (Ajudando <= 0)
    {
        Levantar.Progresso = std::max(0.f, Levantar.Progresso - VoltaDoLevantar * Dt);
        return false;
    }
    const float Ritmo = 1.f + AjudaExtraPorMonge * static_cast<float>(std::min(Ajudando, MaximoDeJogadores - 1) - 1);
    Levantar.Progresso += Ritmo * Dt;
    if (Levantar.Progresso >= TempoParaLevantar)
    {
        Levantar.Progresso = 0.f;
        return true;
    }
    return false;
}

float FracaoDoLevantar(const FLevantar& Levantar)
{
    return std::min(1.f, std::max(0.f, Levantar.Progresso / TempoParaLevantar));
}

float MultiplicadorDoChefe(int Jogadores)
{
    const int J = std::min(MaximoDeJogadores, std::max(1, Jogadores));
    return 1.f + 0.5f * static_cast<float>(J - 1);
}

} // namespace Regras
} // namespace PDS

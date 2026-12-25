// PUNHOS DE SHAOLIN — a barra que mostra o golpe. Ver PDSBarraQueEspera.h.
#include "PDSBarraQueEspera.h"

#include "Components/ProgressBar.h"

namespace
{
constexpr double EsperaDaPerdida = 0.6;     // s sem golpe novo até a parte perdida descer
constexpr float DescidaDaPerdida = 0.5f;    // fração da barra por segundo
} // namespace

void FPDSBarraQueEspera::Andar(float Fracao, double Hora, float Passou, UProgressBar* Vida, UProgressBar* Resto)
{
    if (Fracao < Vista)
    {
        UltimoGolpeEm = Hora;
    }
    Vista = Fracao;
    Perdida = Hora - UltimoGolpeEm < EsperaDaPerdida
        ? FMath::Max(Perdida, Vista) : FMath::Max(Perdida - DescidaDaPerdida * Passou, Vista);
    Vida->SetPercent(Vista);
    Resto->SetPercent(Perdida);
}

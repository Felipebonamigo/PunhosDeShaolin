// PUNHOS DE SHAOLIN — a barra que mostra o golpe: a vida cai na hora, e a parte que se perdeu espera a sequência de
// golpes acabar para descer. Serve à barra do chefe e à de cada jogador.
#pragma once

#include "CoreMinimal.h"

class UProgressBar;

struct FPDSBarraQueEspera
{
    void Encher() { Vista = Perdida = 1.f; }

    // Fracao: quanto há agora (0 a 1). Hora: tempo real, em segundos. Passou: segundos desde o quadro anterior.
    void Andar(float Fracao, double Hora, float Passou, UProgressBar* Vida, UProgressBar* Resto);

private:
    float Vista = 1.f;
    float Perdida = 1.f;
    double UltimoGolpeEm = 0.0;
};

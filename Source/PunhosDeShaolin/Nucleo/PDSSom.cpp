// PUNHOS DE SHAOLIN — trilha e som do golpe. Ver PDSSom.h.
#include "PDSSom.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

float AlvoDaCamada(const FSituacaoDaLuta& S, ECamada Camada)
{
    if (S.Vitoria)
    {
        return Camada == ECamada::Base ? 1.f : 0.f;
    }
    const bool HaLuta = S.InimigosVivos > 0 || S.ChefeNaLuta;
    switch (Camada)
    {
    case ECamada::Base:
        return 1.f;
    case ECamada::Percussao:
        if (!HaLuta) return 0.f;
        return (S.DesdeOUltimoGolpe < LutaQuente || S.ChefeNaLuta) ? 1.f : 0.5f;
    case ECamada::Tensao:
        if (HaLuta && (S.InimigosVivos >= InimigosNoCerco || S.MenorVida < VidaNoPerigo)) return 1.f;
        if (S.InimigosVivos >= InimigosNaPressao) return 0.6f;
        return 0.f;
    case ECamada::Chefe:
        return S.ChefeNaLuta ? 1.f : 0.f;
    case ECamada::Furia:
        return (S.AlguemNaFuria || (S.ChefeNaLuta && S.ChefeNaFuria)) ? 1.f : 0.f;
    }
    return 0.f;
}

void AvancarTrilha(FTrilha& Trilha, const FSituacaoDaLuta& Situacao, float Dt)
{
    for (int i = 0; i < NumeroDeCamadas; ++i)
    {
        const float Alvo = AlvoDaCamada(Situacao, static_cast<ECamada>(i));
        float& V = Trilha.Volume[i];
        if (V < Alvo) V = std::min(Alvo, V + SubidaDaCamada * Dt);
        else if (V > Alvo) V = std::max(Alvo, V - DescidaDaCamada * Dt);
    }
}

float VolumeDaCamada(const FTrilha& Trilha, ECamada Camada)
{
    const int i = static_cast<int>(Camada);
    return (i >= 0 && i < NumeroDeCamadas) ? Trilha.Volume[i] : 0.f;
}

FSomDoGolpe SomDoAcerto(ENatureza Natureza, float Dano, EReacao Reacao, bool Forte)
{
    FSomDoGolpe S;
    S.Natureza = Natureza;
    if (Dano <= 0.f && Reacao != EReacao::Bloqueou)
    {
        S.Nada = true;
        return S;
    }
    S.Volume = std::min(1.f, std::max(0.6f, 0.6f + Dano / 40.f));
    S.Tom = 1.f - std::min(0.15f, std::max(0.f, Dano) / 200.f);
    if (Reacao == EReacao::Bloqueou)
    {
        S.Bloqueio = true;
        S.Volume = 0.7f;
        return S;
    }
    S.Impacto = true;
    S.Pano = Natureza != ENatureza::Fogo;
    S.Osso = Natureza == ENatureza::Pancada && (Forte || Dano >= DanoDoOsso);
    S.VozDeMorte = Reacao == EReacao::Morto;
    S.VozDeDor = !S.VozDeMorte && Reacao != EReacao::Aguentou;
    return S;
}

bool GritaNoGolpe(bool Especial, int& Contador)
{
    if (Especial) return true;
    Contador = (Contador + 1) % GolpesPorGrito;
    return Contador == 0;
}

int Sortear(FSorteioSemRepetir& Sorteio, int Quantas, FAleatorio& Aleatorio)
{
    if (Quantas <= 0) return -1;
    if (Quantas == 1)
    {
        Sorteio.Ultima = 0;
        return 0;
    }
    // Sorteia entre as outras Quantas-1 e pula a última.
    int Escolhida = static_cast<int>(Aleatorio.Proximo() * static_cast<float>(Quantas - 1));
    Escolhida = std::min(Escolhida, Quantas - 2);
    if (Sorteio.Ultima >= 0 && Sorteio.Ultima < Quantas && Escolhida >= Sorteio.Ultima) ++Escolhida;
    Sorteio.Ultima = Escolhida;
    return Escolhida;
}

bool PodeRosnar(FRondaDoBando& Ronda, float Agora, bool FoiOUltimo, FAleatorio& Aleatorio)
{
    if (Ronda.Proxima < 0.f)
    {
        Ronda.Proxima = Agora + Aleatorio.Entre(RondaMinima, RondaMaxima);
        return false;
    }
    if (Agora < Ronda.Proxima + (FoiOUltimo ? CedeAVez : 0.f)) return false;
    Ronda.Proxima = Agora + Aleatorio.Entre(RondaMinima, RondaMaxima);
    return true;
}

float VolumeDaPata(int Lobos)
{
    return 1.f / std::sqrt(static_cast<float>(std::max(1, Lobos)));
}

bool PataSoa(float& Ultima, float Agora)
{
    if (Ultima >= 0.f && Agora - Ultima < EntreAsPatas) return false;
    Ultima = Agora;
    return true;
}

} // namespace Regras
} // namespace PDS

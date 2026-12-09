// PUNHOS DE SHAOLIN — a câmera lenta do fim da luta (ver PDSCameraLenta.h).
#include "PDSCameraLenta.h"

namespace PDS
{
namespace Regras
{

namespace
{
float Suave(float T)
{
    T = T < 0 ? 0 : (T > 1 ? 1 : T);
    return T * T * (3.f - 2.f * T);
}
} // namespace

FDadosDaCameraLenta DadosDaCameraLenta(ECameraLenta Tipo)
{
    FDadosDaCameraLenta D;
    switch (Tipo)
    {
    case ECameraLenta::Chefe:
        D.Duracao = 2.4f; D.Ritmo = 0.25f; D.Entrada = 0.2f; D.Saida = 0.5f;
        D.Volta = 70.f; D.Aproximar = 0.55f; D.Inclinacao = -12.f; D.MoveCamera = true;
        break;
    case ECameraLenta::UltimoDaArena:
        D.Duracao = 0.9f; D.Ritmo = 0.35f; D.Entrada = 0.05f; D.Saida = 0.35f;
        break;
    }
    return D;
}

bool ComecarCameraLenta(FCameraLenta& Lenta, ECameraLenta Tipo)
{
    if (Lenta.Ativa && Lenta.Tipo == ECameraLenta::Chefe && Tipo != ECameraLenta::Chefe) return false;
    Lenta.Ativa = true;
    Lenta.Tipo = Tipo;
    Lenta.Tempo = 0;
    return true;
}

bool AvancarCameraLenta(FCameraLenta& Lenta, float DtReal)
{
    if (!Lenta.Ativa || DtReal <= 0) return false;
    Lenta.Tempo += DtReal;
    if (Lenta.Tempo < DadosDaCameraLenta(Lenta.Tipo).Duracao) return false;
    Lenta = FCameraLenta();
    return true;
}

float PesoDaCameraLenta(const FCameraLenta& Lenta)
{
    if (!Lenta.Ativa) return 0;
    const FDadosDaCameraLenta D = DadosDaCameraLenta(Lenta.Tipo);
    const float Subindo = D.Entrada > 0 ? Suave(Lenta.Tempo / D.Entrada) : 1.f;
    const float Descendo = D.Saida > 0 ? Suave((D.Duracao - Lenta.Tempo) / D.Saida) : 1.f;
    return Subindo < Descendo ? Subindo : Descendo;
}

float DilatacaoDaCameraLenta(const FCameraLenta& Lenta)
{
    if (!Lenta.Ativa) return 1;
    const FDadosDaCameraLenta D = DadosDaCameraLenta(Lenta.Tipo);
    return 1.f + (D.Ritmo - 1.f) * PesoDaCameraLenta(Lenta);
}

float GiroDaCameraLenta(const FCameraLenta& Lenta)
{
    if (!Lenta.Ativa) return 0;
    const FDadosDaCameraLenta D = DadosDaCameraLenta(Lenta.Tipo);
    return D.Volta * Suave(Lenta.Tempo / D.Duracao);
}

} // namespace Regras
} // namespace PDS

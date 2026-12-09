// PUNHOS DE SHAOLIN — o santuário entre as fases (ver PDSSantuario.h).
#include "PDSSantuario.h"

#include "PDSProgresso.h"

namespace PDS
{
namespace Regras
{

bool TemSantuario(int FaseVencida, int ProximaFase)
{
    return FaseVencida >= 1 && FaseVencida < UltimaFase && ProximaFase == FaseVencida + 1;
}

FTelaDeResultado ComecarSantuario(unsigned Presentes)
{
    return ComecarResultado(Presentes);
}

bool SeguirNoSantuario(FTelaDeResultado& Tela, int Jogador)
{
    if (Jogador < 0 || Jogador >= 32 || Tela.Tempo < MinimoNoSantuario) return false;
    const unsigned Bit = 1u << Jogador;
    if (!(Tela.Presentes & Bit) || (Tela.Prontos & Bit)) return false;
    Tela.Prontos |= Bit;
    return true;
}

bool VoltarNoSantuario(FTelaDeResultado& Tela, int Jogador)
{
    if (Jogador < 0 || Jogador >= 32) return false;
    const unsigned Bit = 1u << Jogador;
    if (!(Tela.Prontos & Bit)) return false;
    Tela.Prontos &= ~Bit;
    return true;
}

bool AvancarSantuario(FTelaDeResultado& Tela, float Dt)
{
    if (Dt > 0.f) Tela.Tempo += Dt;
    if (Tela.Tempo >= MaximoNoSantuario) return true;
    return Tela.Presentes != 0 && (Tela.Prontos & Tela.Presentes) == Tela.Presentes;
}

} // namespace Regras
} // namespace PDS

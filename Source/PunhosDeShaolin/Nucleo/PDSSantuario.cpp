// PUNHOS DE SHAOLIN — o santuário entre as fases (ver PDSSantuario.h).
#include "PDSSantuario.h"

#include "PDSProgresso.h"

#include <cmath>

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

bool AvisarAntesDeSeguir(FTelaDeResultado& Tela, int Jogador, bool bEscolheu)
{
    if (bEscolheu || Jogador < 0 || Jogador >= 32 || Tela.Tempo < MinimoNoSantuario) return false;
    const unsigned Bit = 1u << Jogador;
    if (!(Tela.Presentes & Bit) || ((Tela.Prontos | Tela.Avisados) & Bit)) return false;
    Tela.Avisados |= Bit;
    return true;
}

FCursorDoSantuario ComecarCursor(int LinhasDeHabilidade)
{
    FCursorDoSantuario Cursor;
    Cursor.Linha = LinhasDeHabilidade > 0 ? LinhasDeHabilidade - 1 : 0;
    return Cursor;
}

bool AndarNoSantuario(FCursorDoSantuario& Cursor, int LinhasDeHabilidade, int Melhorias, float X, float Y)
{
    if (X == 0.f && Y == 0.f) return false;
    const FCursorDoSantuario Antes = Cursor;
    if (std::fabs(Y) >= std::fabs(X))
    {
        const int Nova = Cursor.Linha + (Y > 0.f ? -1 : 1);
        if (Nova >= 0 && Nova < LinhasDeHabilidade + Melhorias) Cursor.Linha = Nova;
    }
    else if (Cursor.Linha < LinhasDeHabilidade)
    {
        Cursor.Lado = X > 0.f ? 1 : 0;
    }
    return Cursor.Linha != Antes.Linha || Cursor.Lado != Antes.Lado;
}

bool AvancarSantuario(FTelaDeResultado& Tela, float Dt)
{
    if (Dt > 0.f) Tela.Tempo += Dt;
    if (Tela.Tempo >= MaximoNoSantuario) return true;
    return Tela.Presentes != 0 && (Tela.Prontos & Tela.Presentes) == Tela.Presentes;
}

} // namespace Regras
} // namespace PDS

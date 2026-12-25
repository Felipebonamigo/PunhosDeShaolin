// PUNHOS DE SHAOLIN — esquiva e golpe direcional. Ver PDSEsquiva.h.
#include "PDSEsquiva.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

bool PodeEsquivar(const FEsquiva& E)
{
    return !EstaEsquivando(E) && E.Recarga <= 0.f;
}

bool ComecarEsquiva(FEsquiva& E)
{
    if (!PodeEsquivar(E)) return false;
    E.Tempo = 0.f;
    E.PerfeitaNesta = false;
    return true;
}

bool AvancarEsquiva(FEsquiva& E, float Dt)
{
    E.Contra = std::max(0.f, E.Contra - Dt);
    if (!EstaEsquivando(E))
    {
        E.Recarga = std::max(0.f, E.Recarga - Dt);
        return false;
    }
    E.Tempo += Dt;
    if (E.Tempo >= DuracaoDaEsquiva)
    {
        E.Tempo = -1.f;
        E.Recarga = RecargaDaEsquiva;
        return true;
    }
    return false;
}

bool EstaEsquivando(const FEsquiva& E)
{
    return E.Tempo >= 0.f;
}

bool EstaInvulneravel(const FEsquiva& E, float Folga)
{
    return E.Tempo >= InvulneravelDesde && E.Tempo <= InvulneravelAte + std::max(0.f, Folga);
}

float VelocidadeDaEsquiva()
{
    return DistanciaDaEsquiva / InvulneravelAte;
}

bool EsquivaAndando(const FEsquiva& E)
{
    return E.Tempo >= 0.f && E.Tempo < InvulneravelAte;
}

bool EsquivouGolpe(FEsquiva& E, FCombo& Combo, bool& Perfeita, float Folga)
{
    Perfeita = false;
    if (!EstaInvulneravel(E, Folga)) return false;
    if (!E.PerfeitaNesta)
    {
        E.PerfeitaNesta = true;
        E.Contra = JanelaDoContra;
        Combo.Chi = std::min(ChiMaximo, Combo.Chi + ChiDaEsquivaPerfeita);
        Perfeita = true;
    }
    return true;
}

float FracaoDoContra(const FEsquiva& E)
{
    return std::min(1.f, E.Contra / JanelaDoContra);
}

bool EmContra(const FEsquiva& E)
{
    return E.Contra > 0.f;
}

FAcertoEntrada GolpeNoContra(const FAcertoEntrada& Golpe, FEsquiva& E)
{
    if (!EmContra(E)) return Golpe;
    FAcertoEntrada Forte = Golpe;
    Forte.Dano = Golpe.Dano * DanoNoContra;
    E.Contra = 0.f;
    return Forte;
}

bool PetelecoNoAnalogico(FPlano Antes, FPlano Agora, float Limiar)
{
    const float L2 = Limiar * Limiar;
    return Antes.X * Antes.X + Antes.Y * Antes.Y < L2 && Agora.X * Agora.X + Agora.Y * Agora.Y >= L2;
}

int EscolherAlvoNaDirecao(const std::vector<FPlano>& Alvos, FPlano Direcao, float Alcance, float MeioConeGraus)
{
    const float TamanhoDaDirecao = std::sqrt(Direcao.X * Direcao.X + Direcao.Y * Direcao.Y);
    if (TamanhoDaDirecao <= 1e-4f) return -1;
    const float DX = Direcao.X / TamanhoDaDirecao;
    const float DY = Direcao.Y / TamanhoDaDirecao;
    const float CosDoCone = std::cos(MeioConeGraus * 3.14159265f / 180.f);
    int Melhor = -1;
    float MelhorNota = 0.f;
    for (size_t i = 0; i < Alvos.size(); ++i)
    {
        const float Distancia = std::sqrt(Alvos[i].X * Alvos[i].X + Alvos[i].Y * Alvos[i].Y);
        if (Distancia > Alcance) continue;
        const float Cos = Distancia > 1e-4f ? (Alvos[i].X * DX + Alvos[i].Y * DY) / Distancia : 1.f;
        if (Cos < CosDoCone) continue;
        // Perto pesa mais; desalinhado pesa contra (até o dobro na borda do cone).
        const float Desalinho = (1.f - Cos) / std::max(1e-4f, 1.f - CosDoCone);
        const float Nota = Distancia * (1.f + Desalinho);
        if (Melhor < 0 || Nota < MelhorNota)
        {
            Melhor = static_cast<int>(i);
            MelhorNota = Nota;
        }
    }
    return Melhor;
}

} // namespace Regras
} // namespace PDS

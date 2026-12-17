// PUNHOS DE SHAOLIN — o cerco de 360° (ver PDSCerco.h).
#include "PDSCerco.h"

#include <cmath>

namespace PDS
{
namespace Regras
{

namespace
{
constexpr float Pi = 3.14159265358979f;

float Normalizar(float Graus)
{
    float A = std::fmod(Graus, 360.f);
    if (A < 0.f) A += 360.f;
    return A;
}

FPlano Unitario(FPlano V)
{
    const float Tamanho = std::sqrt(V.X * V.X + V.Y * V.Y);
    if (Tamanho < 1e-6f) return FPlano{1.f, 0.f};
    return FPlano{V.X / Tamanho, V.Y / Tamanho};
}
} // namespace

std::vector<float> VagasDoCerco(int Quantos)
{
    const int N = Quantos < VagasMinimas ? VagasMinimas : Quantos;
    std::vector<float> Vagas;
    // Com número par, 0 e 180 caem nas vagas; com ímpar, gira meia vaga para as duas pontas ficarem nos lados.
    const float Passo = 360.f / static_cast<float>(N);
    const float Inicio = (N % 2 == 0) ? 0.f : 90.f;
    for (int I = 0; I < N; ++I) Vagas.push_back(Normalizar(Inicio + Passo * static_cast<float>(I)));
    return Vagas;
}

float DistanciaAngular(float A, float B)
{
    const float D = std::fabs(Normalizar(A) - Normalizar(B));
    return D > 180.f ? 360.f - D : D;
}

std::vector<int> DistribuirVagas(const std::vector<float>& AngulosAtuais, const std::vector<float>& Vagas)
{
    const size_t Quantos = AngulosAtuais.size();
    std::vector<int> Vaga(Quantos, -1);
    std::vector<bool> Ocupada(Vagas.size(), false);
    for (size_t Rodada = 0; Rodada < Quantos && Rodada < Vagas.size(); ++Rodada)
    {
        float Melhor = 1e9f;
        size_t Quem = Quantos, Onde = Vagas.size();
        for (size_t I = 0; I < Quantos; ++I)
        {
            if (Vaga[I] >= 0) continue;
            for (size_t V = 0; V < Vagas.size(); ++V)
            {
                if (Ocupada[V]) continue;
                const float D = DistanciaAngular(AngulosAtuais[I], Vagas[V]);
                if (D < Melhor - 1e-4f)
                {
                    Melhor = D;
                    Quem = I;
                    Onde = V;
                }
            }
        }
        if (Quem == Quantos) break;
        Vaga[Quem] = static_cast<int>(Onde);
        Ocupada[Onde] = true;
    }
    return Vaga;
}

float AnguloEmVolta(FPlano Relativo, FPlano Direita)
{
    const FPlano D = Unitario(Direita);
    // "Para dentro" é a direita girada 90° como na Unreal (canhota: com a direita em +X, a frente é -Y).
    const FPlano Dentro{D.Y, -D.X};
    const float NaDireita = Relativo.X * D.X + Relativo.Y * D.Y;
    const float NoDentro = Relativo.X * Dentro.X + Relativo.Y * Dentro.Y;
    if (std::fabs(NaDireita) < 1e-6f && std::fabs(NoDentro) < 1e-6f) return 0.f;
    return Normalizar(std::atan2(NoDentro, NaDireita) * 180.f / Pi);
}

float AnguloAteAVaga(float Atual, float Vaga)
{
    // A diferença com sinal, de -180 a 180 (180 exato vai pelo sentido positivo).
    float Diferenca = Normalizar(Vaga - Atual);
    if (Diferenca > 180.f) Diferenca -= 360.f;
    if (std::fabs(Diferenca) <= PassoNoArco + 1e-4f) return Normalizar(Vaga);
    return Normalizar(Atual + (Diferenca > 0.f ? PassoNoArco : -PassoNoArco));
}

float RaioDoContorno(float DistanciaAgora, float DistanciaDaVaga)
{
    const float Maior = DistanciaDaVaga + ContornoMaisLonge;
    return DistanciaAgora < DistanciaDaVaga ? DistanciaDaVaga : DistanciaAgora > Maior ? Maior : DistanciaAgora;
}

float VagaDoAtirador(float Atual)
{
    return DistanciaAngular(Atual, 180.f) < 90.f ? 180.f : 0.f;
}

FPlano DirecaoDaVaga(float Graus, FPlano Direita)
{
    const FPlano D = Unitario(Direita);
    const FPlano Dentro{D.Y, -D.X};
    const float R = Graus * Pi / 180.f;
    return FPlano{D.X * std::cos(R) + Dentro.X * std::sin(R), D.Y * std::cos(R) + Dentro.Y * std::sin(R)};
}

} // namespace Regras
} // namespace PDS

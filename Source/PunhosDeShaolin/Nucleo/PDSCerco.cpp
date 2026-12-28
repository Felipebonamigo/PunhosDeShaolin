// PUNHOS DE SHAOLIN — o cerco de 360° (ver PDSCerco.h).
#include "PDSCerco.h"

#include <algorithm>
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

namespace
{
FPlano NoTraco(const FCorpoNoChao& C, float Quanto)
{
    const FPlano F = Unitario(C.Frente);
    return FPlano{C.Centro.X + F.X * Quanto, C.Centro.Y + F.Y * Quanto};
}

// Do ponto do traço de C mais perto de P até P.
FPlano DoTracoAte(const FCorpoNoChao& C, FPlano P)
{
    const FPlano F = Unitario(C.Frente);
    const float Ao = (P.X - C.Centro.X) * F.X + (P.Y - C.Centro.Y) * F.Y;
    const FPlano Perto = NoTraco(C, std::min(C.Adiante, std::max(-C.Atras, Ao)));
    return FPlano{P.X - Perto.X, P.Y - Perto.Y};
}

float Lado(FPlano A, FPlano B, FPlano P)
{
    return (B.X - A.X) * (P.Y - A.Y) - (B.Y - A.Y) * (P.X - A.X);
}
} // namespace

FPlano EmpurraoEntreCorpos(const FCorpoNoChao& Eu, const std::vector<FCorpoNoChao>& Outros)
{
    FPlano Saida;
    const FPlano A0 = NoTraco(Eu, -Eu.Atras), A1 = NoTraco(Eu, Eu.Adiante);
    for (const FCorpoNoChao& Outro : Outros)
    {
        const FPlano B0 = NoTraco(Outro, -Outro.Atras), B1 = NoTraco(Outro, Outro.Adiante);
        // Entre dois traços que não se cruzam, a menor distância sai sempre de uma das quatro pontas.
        const FPlano DeB0 = DoTracoAte(Eu, B0), DeB1 = DoTracoAte(Eu, B1);
        const FPlano Caminhos[] = {DoTracoAte(Outro, A0), DoTracoAte(Outro, A1), FPlano{-DeB0.X, -DeB0.Y}, FPlano{-DeB1.X, -DeB1.Y}};
        FPlano Rumo = Caminhos[0];
        float Longe = std::hypot(Rumo.X, Rumo.Y);
        for (const FPlano& Caminho : Caminhos)
        {
            const float Dele = std::hypot(Caminho.X, Caminho.Y);
            if (Dele < Longe)
            {
                Longe = Dele;
                Rumo = Caminho;
            }
        }
        const bool bCruzam = Lado(A0, A1, B0) * Lado(A0, A1, B1) < 0.f && Lado(B0, B1, A0) * Lado(B0, B1, A1) < 0.f;
        if (bCruzam || Longe < 0.01f)
        {
            // Um em cima do outro: cada um sai para longe do meio do outro.
            Longe = 0.f;
            Rumo = FPlano{A0.X + A1.X - B0.X - B1.X, A0.Y + A1.Y - B0.Y - B1.Y};
        }
        const float Falta = Eu.Raio + Outro.Raio - Longe;
        if (Falta > 0.f && std::hypot(Rumo.X, Rumo.Y) > 1e-4f)
        {
            const FPlano U = Unitario(Rumo);
            Saida.X += U.X * Falta * Outro.Cede;
            Saida.Y += U.Y * Falta * Outro.Cede;
        }
    }
    return Saida;
}

} // namespace Regras
} // namespace PDS

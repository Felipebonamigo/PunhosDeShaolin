// PUNHOS DE SHAOLIN — acessibilidade (ver PDSAcessibilidade.h).
#include "PDSAcessibilidade.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

namespace
{
FCor Hex(unsigned Valor)
{
    return {static_cast<float>((Valor >> 16) & 0xFF) / 255.f, static_cast<float>((Valor >> 8) & 0xFF) / 255.f,
            static_cast<float>(Valor & 0xFF) / 255.f};
}

float Linear(float C)
{
    return C <= 0.04045f ? C / 12.92f : std::pow((C + 0.055f) / 1.055f, 2.4f);
}

float DeLinear(float C)
{
    C = std::min(1.f, std::max(0.f, C));
    return C <= 0.0031308f ? 12.92f * C : 1.055f * std::pow(C, 1.f / 2.4f) - 0.055f;
}

struct FLab
{
    float L = 0, A = 0, B = 0;
};

float F(float T)
{
    return T > 0.008856f ? std::cbrt(T) : 7.787f * T + 16.f / 116.f;
}

FLab ParaLab(const FCor& Cor)
{
    const float R = Linear(Cor.R), G = Linear(Cor.G), B = Linear(Cor.B);
    const float X = 0.4124f * R + 0.3576f * G + 0.1805f * B;
    const float Y = 0.2126f * R + 0.7152f * G + 0.0722f * B;
    const float Z = 0.0193f * R + 0.1192f * G + 0.9505f * B;
    const float Fx = F(X / 0.95047f), Fy = F(Y), Fz = F(Z / 1.08883f);
    return {116.f * Fy - 16.f, 500.f * (Fx - Fy), 200.f * (Fy - Fz)};
}
} // namespace

FCor CorDoJogador(EPaletaDosJogadores Paleta, int Jogador)
{
    if (Jogador < 0 || Jogador > 3) return {0.5f, 0.5f, 0.5f};
    if (Paleta == EPaletaDosJogadores::Daltonismo)
    {
        // Vermelhão, azul-céu, amarelo, rosa-púrpura (Okabe e Ito).
        static const unsigned Cores[4] = {0xD55E00, 0x56B4E9, 0xF0E442, 0xCC79A7};
        return Hex(Cores[Jogador]);
    }
    // Açafrão, azul, verde, vermelho (PC-10).
    static const FCor Cores[4] = {{0.96f, 0.62f, 0.10f}, {0.15f, 0.45f, 0.95f}, {0.20f, 0.75f, 0.30f}, {0.90f, 0.18f, 0.15f}};
    return Cores[Jogador];
}

EFormaDoJogador FormaDoJogador(int Jogador)
{
    switch (((Jogador % 4) + 4) % 4)
    {
    case 1: return EFormaDoJogador::Triangulo;
    case 2: return EFormaDoJogador::Quadrado;
    case 3: return EFormaDoJogador::Losango;
    default: return EFormaDoJogador::Circulo;
    }
}

FCor SimularVisao(const FCor& Cor, EVisaoDeCor Visao)
{
    static const float Matrizes[3][3][3] = {
        {{0.152286f, 1.052583f, -0.204868f}, {0.114503f, 0.786281f, 0.099216f}, {-0.003882f, -0.048116f, 1.051998f}},
        {{0.367322f, 0.860646f, -0.227968f}, {0.280085f, 0.672501f, 0.047413f}, {-0.011820f, 0.042940f, 0.968881f}},
        {{1.255528f, -0.076749f, -0.178779f}, {-0.078411f, 0.930809f, 0.147602f}, {0.004733f, 0.691367f, 0.303900f}},
    };
    if (Visao == EVisaoDeCor::Normal) return Cor;
    const float (&M)[3][3] = Matrizes[static_cast<int>(Visao) - 1];
    const float L[3] = {Linear(Cor.R), Linear(Cor.G), Linear(Cor.B)};
    float S[3] = {0, 0, 0};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) S[i] += M[i][j] * L[j];
    return {DeLinear(S[0]), DeLinear(S[1]), DeLinear(S[2])};
}

float DiferencaDeCor(const FCor& A, const FCor& B)
{
    const FLab La = ParaLab(A), Lb = ParaLab(B);
    return std::sqrt((La.L - Lb.L) * (La.L - Lb.L) + (La.A - Lb.A) * (La.A - Lb.A) + (La.B - Lb.B) * (La.B - Lb.B));
}

float MenorDiferencaDaPaleta(EPaletaDosJogadores Paleta, EVisaoDeCor Visao)
{
    float Menor = 1e9f;
    for (int i = 0; i < 4; ++i)
        for (int j = i + 1; j < 4; ++j)
            Menor = std::min(Menor, DiferencaDeCor(SimularVisao(CorDoJogador(Paleta, i), Visao), SimularVisao(CorDoJogador(Paleta, j), Visao)));
    return Menor;
}

FAjudaDoAprendiz AjudaDoAprendiz(bool Aprendiz)
{
    FAjudaDoAprendiz Ajuda;
    if (Aprendiz)
    {
        Ajuda.DanoRecebido = 0.6f;
        Ajuda.ChiExtraPorAcerto = 2;
        Ajuda.FolgaDaEsquiva = 0.1f;
        Ajuda.FolgaDoAparar = 0.1f;
    }
    return Ajuda;
}

FDificuldade DificuldadeDoMonge(const FDificuldade& DoJogo, bool Aprendiz)
{
    FDificuldade Saida = DoJogo;
    Saida.Dano *= AjudaDoAprendiz(Aprendiz).DanoRecebido;
    return Saida;
}

float LimitarTamanhoDoTexto(float Escala)
{
    if (Escala != Escala) return 1.f;   // NaN
    return std::min(MaiorTexto, std::max(MenorTexto, Escala));
}

} // namespace Regras
} // namespace PDS

// PUNHOS DE SHAOLIN — a câmera de todos. Ver PDSCamera.h.
#include "PDSCamera.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

FEnquadramento EnquadrarGrupo(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento,
                              const FEnquadramento& Atual)
{
    if (Vivos.empty()) return Atual;
    float SomaLado = 0;
    float MinEixo = Vivos.front().Eixo, MaxEixo = MinEixo, MinLado = Vivos.front().Lado, MaxLado = MinLado;
    for (const FNoChao& P : Vivos)
    {
        SomaLado += P.Lado;
        MinEixo = std::min(MinEixo, P.Eixo);
        MaxEixo = std::max(MaxEixo, P.Eixo);
        MinLado = std::min(MinLado, P.Lado);
        MaxLado = std::max(MaxLado, P.Lado);
    }
    const float N = static_cast<float>(Vivos.size());
    FEnquadramento Alvo;
    // O meio da caixa que cabe todos (não a média: dois de um lado e um do outro ainda cabem).
    const float Meio = (MinEixo + MaxEixo) * 0.5f;
    if (Estado.Travado)
        Alvo.Eixo = std::max(Estado.CentroDaArena - FolgaNaArena, std::min(Estado.CentroDaArena + FolgaNaArena, Meio));
    else
        Alvo.Eixo = std::max(0.f, std::min(Comprimento, Meio + OlharAdiante));
    Alvo.Lado = (SomaLado / N) * 0.5f;
    const float Espalhamento = std::max(MaxEixo - MinEixo, (MaxLado - MinLado) * PesoDoLado);
    Alvo.Distancia = std::max(DistanciaMinimaDaCamera, std::min(DistanciaMaximaDaCamera,
        DistanciaMinimaDaCamera + std::max(0.f, Espalhamento - EspalhamentoSemAfastar) * AfastamentoPorCm));
    return Alvo;
}

FEnquadramento SuavizarCamera(const FEnquadramento& Atual, const FEnquadramento& Alvo, float Dt)
{
    const float K = 1.f - std::exp(-RapidezDaCamera * std::max(0.f, Dt));
    FEnquadramento Novo;
    Novo.Eixo = Atual.Eixo + (Alvo.Eixo - Atual.Eixo) * K;
    Novo.Lado = Atual.Lado + (Alvo.Lado - Atual.Lado) * K;
    Novo.Distancia = Atual.Distancia + (Alvo.Distancia - Atual.Distancia) * K;
    return Novo;
}

void LimitesNoGrupo(const std::vector<float>& OutrosNoEixo, float& Minimo, float& Maximo)
{
    if (OutrosNoEixo.empty()) return;
    const float MaisAtras = *std::min_element(OutrosNoEixo.begin(), OutrosNoEixo.end());
    const float MaisAdiante = *std::max_element(OutrosNoEixo.begin(), OutrosNoEixo.end());
    const float NovoMinimo = std::max(Minimo, MaisAdiante - SeparacaoMaxima);
    const float NovoMaximo = std::min(Maximo, MaisAtras + SeparacaoMaxima);
    // Se os outros já estão longe demais entre si (alguém acabou de renascer), não prende ninguém num vão vazio.
    if (NovoMinimo <= NovoMaximo)
    {
        Minimo = NovoMinimo;
        Maximo = NovoMaximo;
    }
}

float EixoDeEntrada(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento)
{
    float Minimo = 0, Maximo = 0;
    LimitesDoJogador(Estado, Comprimento, Minimo, Maximo);
    float Onde = Estado.Travado ? Estado.CentroDaArena : 0.f;
    if (!Vivos.empty())
    {
        float Soma = 0;
        for (const FNoChao& P : Vivos) Soma += P.Eixo;
        Onde = Soma / static_cast<float>(Vivos.size()) - EntradaAtrasDoGrupo;
    }
    return std::max(Minimo, std::min(Maximo, Onde));
}

} // namespace Regras
} // namespace PDS

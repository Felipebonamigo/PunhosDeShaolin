// PUNHOS DE SHAOLIN — a câmera de todos. Ver PDSCamera.h.
#include "PDSCamera.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{
namespace
{
// A distância em que todos cabem na imagem que olha para o Alvo, com a margem. Maxima limita o recuo pela largura; por
// cima dela entra a profundidade: quem está mais perto da câmera que o ponto olhado cabe em menos largura, e a câmera
// recua esse tanto. (A inclinação encurta um pouco essa diferença: sem contar com ela, sobra margem.)
float DistanciaQueCabe(const std::vector<FNoChao>& Vivos, const FEnquadramento& Alvo, float Maxima)
{
    float Cabe = 0;
    for (const FNoChao& P : Vivos)
    {
        const float PelaLargura = std::min(Maxima, (std::fabs(P.Eixo - Alvo.Eixo) + MargemNaTela) / MeiaLarguraPorDistancia);
        Cabe = std::max(Cabe, PelaLargura + std::max(0.f, P.Lado - Alvo.Lado));
    }
    return Cabe;
}
} // namespace

FEnquadramento EnquadrarGrupo(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento,
                              const FEnquadramento& Atual, const std::vector<FNoChao>& Inimigos)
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
    Alvo.Lado = (SomaLado / N) * 0.5f;
    float Espalhamento = std::max(MaxEixo - MinEixo, (MaxLado - MinLado) * PesoDoLado);
    if (!Estado.Travado)
    {
        const float Pedida = std::max(DistanciaMinimaDaCamera, std::min(DistanciaMaximaDaCamera,
            DistanciaMinimaDaCamera + std::max(0.f, Espalhamento - EspalhamentoSemAfastar) * AfastamentoPorCm));
        // Olha adiante só o que sobra na imagem depois do de trás (espalhados, o olhar encolhe até zero).
        const float Sobra = Pedida * MeiaLarguraPorDistancia - MargemNaTela - (MaxEixo - MinEixo) * 0.5f;
        Alvo.Eixo = std::max(0.f, std::min(Comprimento, Meio + std::max(0.f, std::min(OlharAdiante, Sobra))));
        Alvo.Caber = DistanciaQueCabe(Vivos, Alvo, DistanciaMaximaDaCamera);
        Alvo.Distancia = std::max(Pedida, Alvo.Caber);
        return Alvo;
    }
    Alvo.Eixo = std::max(Estado.CentroDaArena - FolgaNaArena, std::min(Estado.CentroDaArena + FolgaNaArena, Meio));
    // Arena: o cerco entra no quadro (os inimigos da arena, não os que ainda vêm de longe), com peso menor.
    for (const FNoChao& I : Inimigos)
    {
        if (std::fabs(I.Eixo - Estado.CentroDaArena) > FolgaNaArena + InimigoAlemDaArena) continue;
        MinEixo = std::min(MinEixo, I.Eixo);
        MaxEixo = std::max(MaxEixo, I.Eixo);
        MinLado = std::min(MinLado, I.Lado);
        MaxLado = std::max(MaxLado, I.Lado);
    }
    const float ComInimigos = std::max(MaxEixo - MinEixo, (MaxLado - MinLado) * PesoDoLado);
    Espalhamento = std::max(Espalhamento, Espalhamento + (ComInimigos - Espalhamento) * PesoDosInimigos);
    const float Pedida = std::max(DistanciaMinimaNaArena, std::min(DistanciaMaximaNaArena,
        DistanciaMinimaNaArena + std::max(0.f, Espalhamento - EspalhamentoSemAfastar) * AfastamentoPorCm));
    // O meio fica perto do centro da arena: quem foi até a parede cabe porque a câmera recua.
    Alvo.Caber = DistanciaQueCabe(Vivos, Alvo, DistanciaMaximaNaArena);
    Alvo.Distancia = std::max(Pedida, Alvo.Caber);
    Alvo.Inclinacao = InclinacaoNaArena;
    return Alvo;
}

float PesoDoTrecho(const FTrechoDaCamera& Trecho, float Eixo)
{
    const float Inicio = std::min(Trecho.Inicio, Trecho.Fim);
    const float Fim = std::max(Trecho.Inicio, Trecho.Fim);
    // A mistura fica metade para fora e metade para dentro da borda.
    const float Meia = TransicaoDoTrecho * 0.5f;
    const float Entrando = (Eixo - (Inicio - Meia)) / TransicaoDoTrecho;
    const float Saindo = ((Fim + Meia) - Eixo) / TransicaoDoTrecho;
    return std::max(0.f, std::min(1.f, std::min(Entrando, Saindo)));
}

FEnquadramento AplicarTrechos(const FEnquadramento& Alvo, const std::vector<FTrechoDaCamera>& Trechos, bool NaArena)
{
    float Peso = 0, Distancia = 0, Inclinacao = 0, Lado = 0, Giro = 0;
    for (const FTrechoDaCamera& T : Trechos)
    {
        const float P = PesoDoTrecho(T, Alvo.Eixo);
        if (P <= 0.f) continue;
        Peso += P;
        Distancia += (NaArena ? std::max(0.f, T.DistanciaExtra) : T.DistanciaExtra) * P;
        Inclinacao += T.InclinacaoExtra * P;
        Lado += T.LadoExtra * P;
        Giro += (NaArena ? 0.f : T.GiroExtra) * P;
    }
    FEnquadramento Novo = Alvo;
    if (Peso <= 0.f) return Novo;
    // Dois trechos encostados: a média (sem somar os dois na emenda).
    const float Divisor = std::max(1.f, Peso);
    Novo.Distancia = std::max(std::max(DistanciaMinimaAbsoluta, Alvo.Caber), Alvo.Distancia + Distancia / Divisor);
    Novo.Inclinacao = Alvo.Inclinacao + Inclinacao / Divisor;
    Novo.Lado = Alvo.Lado + Lado / Divisor;
    Novo.Giro = Alvo.Giro + Giro / Divisor;
    return Novo;
}

float CampoDeVisaoNaTela(float Aspecto)
{
    if (!(Aspecto > AspectoDaCamera)) return CampoDeVisaoDaCamera;
    const float MeiaAltura = MeiaLarguraPorDistancia / AspectoDaCamera;
    return 2.f * std::atan(MeiaAltura * Aspecto) * 57.29578f;
}

FEnquadramento SuavizarCamera(const FEnquadramento& Atual, const FEnquadramento& Alvo, float Dt)
{
    const float K = 1.f - std::exp(-RapidezDaCamera * std::max(0.f, Dt));
    FEnquadramento Novo;
    Novo.Eixo = Atual.Eixo + (Alvo.Eixo - Atual.Eixo) * K;
    Novo.Lado = Atual.Lado + (Alvo.Lado - Atual.Lado) * K;
    Novo.Distancia = Atual.Distancia + (Alvo.Distancia - Atual.Distancia) * K;
    Novo.Inclinacao = Atual.Inclinacao + (Alvo.Inclinacao - Atual.Inclinacao) * K;
    Novo.Giro = Atual.Giro + (Alvo.Giro - Atual.Giro) * K;
    Novo.Caber = Alvo.Caber;
    return Novo;
}

FFocoNoPar FocarNoPar(const FNoChao& Meio, float Linha, const std::vector<FNoChao>& Outros, float Distancia, float Inclinacao,
    float Salto)
{
    FFocoNoPar Foco;
    const float Perto = DistanciaNoPar + std::max(0.f, Salto) * AfastarNoSalto;
    if (!Outros.empty())
    {
        FEnquadramento NoMeio;
        NoMeio.Eixo = Meio.Eixo;
        NoMeio.Lado = Meio.Lado;
        Foco.Distancia = std::max(Perto, DistanciaQueCabe(Outros, NoMeio, 1e9f));
        Foco.Inclinacao = Inclinacao;
        Foco.Vale = Foco.Distancia < Distancia;
        return Foco;
    }
    Foco.Vale = true;
    Foco.Distancia = std::min(Perto, Distancia);
    Foco.Inclinacao = InclinacaoNoPar;
    // Tanto faz quem está de que lado: a linha se dobra para -90 a 90.
    const float Dobrada = Linha - 180.f * std::floor(Linha / 180.f + 0.5f);
    if (std::fabs(Dobrada) < LinhaDoPar) Foco.Giro = Dobrada < 0.f ? Dobrada + LinhaDoPar : Dobrada - LinhaDoPar;
    return Foco;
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

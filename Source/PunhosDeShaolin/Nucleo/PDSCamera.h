// PUNHOS DE SHAOLIN — a câmera de todos e o grupo na mesma tela. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Até 4 jogadores dividem UMA câmera, alta e de lado, como no gênero. Ela olha para o meio de quem está vivo, um
// pouco adiante para onde a fase anda, e se afasta quando o grupo se espalha. Para ninguém sumir da tela, um jogador
// não se afasta do resto além de SeparacaoMaxima. Unidades: cm e s, no eixo da fase (Eixo) e de lado (Lado).
#pragma once

#include "PDSFase.h"

#include <vector>

namespace PDS
{
namespace Regras
{

struct FNoChao
{
    float Eixo = 0;
    float Lado = 0;
};

struct FEnquadramento
{
    float Eixo = 0;             // ponto que a câmera olha, no eixo da fase
    float Lado = 0;             // e de lado
    float Distancia = 0;        // da câmera até esse ponto (o "zoom")
};

constexpr float DistanciaMinimaDaCamera = 900.f;     // um jogador, ou todos juntos
constexpr float DistanciaMaximaDaCamera = 1600.f;    // o grupo espalhado ao máximo
constexpr float EspalhamentoSemAfastar = 600.f;      // até aqui a câmera não se afasta
constexpr float AfastamentoPorCm = 0.7f;             // cm de distância por cm de espalhamento além disso
constexpr float PesoDoLado = 1.6f;                   // a profundidade aparece menos: pesa mais no espalhamento
constexpr float OlharAdiante = 200.f;                // a câmera olha um pouco para onde a fase anda
constexpr float FolgaNaArena = 400.f;                // arena trancada: o meio pode andar isso para cada lado
constexpr float SeparacaoMaxima = 1800.f;            // no eixo, entre o jogador e o mais distante do grupo
constexpr float RapidezDaCamera = 7.f;               // a mesma suavização do protótipo
constexpr float IntocavelAoEntrar = 2.f;             // quem entra no meio da fase (o protótipo dava 2 s)
constexpr float EntradaAtrasDoGrupo = 150.f;         // e nasce um pouco atrás do meio do grupo

// Onde a câmera quer estar. Sem ninguém vivo, mantém o Atual.
FEnquadramento EnquadrarGrupo(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento,
                              const FEnquadramento& Atual);
// Anda do Atual para o Alvo sem tranco.
FEnquadramento SuavizarCamera(const FEnquadramento& Atual, const FEnquadramento& Alvo, float Dt);

// Aperta os limites de um jogador (os de LimitesDoJogador) para ele não se separar dos outros vivos.
void LimitesNoGrupo(const std::vector<float>& OutrosNoEixo, float& Minimo, float& Maximo);

// Onde nasce quem entra no meio da fase (no eixo).
float EixoDeEntrada(const std::vector<FNoChao>& Vivos, const FEstadoDaFase& Estado, float Comprimento);

} // namespace Regras
} // namespace PDS

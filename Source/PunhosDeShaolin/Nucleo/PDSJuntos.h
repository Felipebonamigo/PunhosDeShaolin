// PUNHOS DE SHAOLIN — juntos é melhor (bíblia, pilar 4). Regras puras, sem Unreal (ver PDSRegras.h).
//
// LEVANTAR O COMPANHEIRO: o monge que caiu sem vidas não sai do jogo de vez. Um companheiro vivo fica ao lado dele
// segurando o agarrar por TempoParaLevantar s (dois ajudando, mais rápido) e ele volta com uma parte da vida. Soltar
// ou se afastar faz o progresso voltar devagar. Quem ajuda fica parado e exposto: é a decisão do cooperativo.
//
// O CHEFE CRESCE COM O GRUPO: com mais monges, mais vida (os inimigos comuns já vêm em maior número, QuemNasce).
#pragma once

#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

constexpr float TempoParaLevantar = 2.5f;          // s com um ajudando
constexpr float AjudaExtraPorMonge = 0.5f;         // cada ajudante além do primeiro acelera 50%
constexpr float VoltaDoLevantar = 1.f;             // progresso (s) perdido por s sem ninguém ajudando
constexpr float DistanciaParaLevantar = 180.f;     // cm
constexpr float VidaAoLevantar = 0.4f;             // fração da vida máxima

struct FLevantar
{
    float Progresso = 0.f;      // s acumulados (TempoParaLevantar = pronto)
};

// Um passo. `Ajudando`: quantos companheiros vivos estão perto segurando o agarrar. Devolve true quando levanta
// (e zera o progresso).
bool AvancarLevantar(FLevantar& Levantar, int Ajudando, float Dt);
// 0 a 1, para o círculo sobre o monge caído.
float FracaoDoLevantar(const FLevantar& Levantar);

// Vida do chefe com `Jogadores` monges: 1×, 1,5×, 2×, 2,5×.
float MultiplicadorDoChefe(int Jogadores);

} // namespace Regras
} // namespace PDS

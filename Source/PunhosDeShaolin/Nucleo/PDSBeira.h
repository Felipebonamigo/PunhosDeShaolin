// PUNHOS DE SHAOLIN — a beira da arena do Gigante, que cai aos pedaços (docs/caminho-vivo.md). Regras puras, sem Unreal.
//
// A beira do abismo é uma fila de lajes. Cada pisada do Gigante faz tremer a laje de pé mais perto dele; ela avisa por TempoDeTremer e cai.
//   - Uma laje de cada vez: a pisada dada enquanto outra treme não derruba mais nada.
//   - Só a beira cai: o meio do caminho não tem laje, então sempre sobra onde lutar.
#pragma once

#include <vector>

namespace PDS
{
namespace Regras
{

constexpr float TempoDeTremer = 1.1f;           // s de aviso, para sair de cima
constexpr float AlcanceDaPisadaNaBeira = 700.f; // cm, ao longo do caminho

struct FBeira
{
    std::vector<float> Eixos;   // o meio de cada laje, em cm no caminho
    std::vector<bool> DePe;
    int Tremendo = -1;
    float Falta = 0.f;          // s para a que treme cair
};

FBeira ComecarBeira(const std::vector<float>& Eixos);
// A laje que começou a tremer, ou -1.
int PisarNaBeira(FBeira& Beira, float Eixo);
// A laje que caiu agora, ou -1.
int AvancarBeira(FBeira& Beira, float Dt);
int LajesDePe(const FBeira& Beira);

} // namespace Regras
} // namespace PDS

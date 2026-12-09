// PUNHOS DE SHAOLIN — o cerco de 360°: onde cada inimigo para em volta do monge. Regras puras, sem Unreal (ver
// PDSRegras.h).
//
// A bíblia pede inimigos "de todos os lados". Em volta de cada monge abrem-se vagas espaçadas por igual: com um ou
// dois inimigos, os dois lados da tela (o mais legível, como no protótipo); com mais, um círculo inteiro, sempre com
// uma vaga em cada lado da tela. Cada inimigo fica com a vaga livre mais perto do ângulo em que já está, o par mais
// perto primeiro: ninguém atravessa o monge para chegar ao outro lado, e quem chega preenche o buraco.
// Ângulos em graus, 0 = direita da tela, 90 = para dentro da tela (longe da câmera), 180 = esquerda, 270 = perto da
// câmera. Os eixos são os da Unreal (canhota): com a direita da tela em +X, "para dentro" é -Y.
#pragma once

#include "PDSEsquiva.h"

#include <vector>

namespace PDS
{
namespace Regras
{

constexpr int VagasMinimas = 2;

// As vagas para Quantos inimigos em volta do mesmo monge (pelo menos VagasMinimas).
std::vector<float> VagasDoCerco(int Quantos);

// Distância entre dois ângulos, de 0 a 180.
float DistanciaAngular(float A, float B);

// Para cada inimigo (pelo ângulo em que está agora), o índice da vaga dele. Mais inimigos que vagas não acontece
// (VagasDoCerco(Quantos) dá uma para cada).
std::vector<int> DistribuirVagas(const std::vector<float>& AngulosAtuais, const std::vector<float>& Vagas);

// O ângulo de um ponto em volta do monge: Relativo é (ponto − monge) no chão; Direita é o lado direito da tela no
// chão (os dois em coordenadas do mundo).
float AnguloEmVolta(FPlano Relativo, FPlano Direita);

// A direção (unitária, no mundo) de uma vaga.
FPlano DirecaoDaVaga(float Graus, FPlano Direita);

} // namespace Regras
} // namespace PDS

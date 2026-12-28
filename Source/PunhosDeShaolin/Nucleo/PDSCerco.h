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
constexpr float PassoNoArco = 45.f;             // graus: a vaga mais longe que isto do ângulo de agora é contornada
constexpr float FolgaDaVaga = 40.f;             // cm: mais longe que isto da vaga, quem espera a ficha se ajeita
constexpr float ContornoMaisLonge = 100.f;      // cm além da vaga: o raio maior do contorno
constexpr float PertoDeOutroMonge = 70.f;       // cm: a vaga mais perto que isto de outro monge não serve
constexpr float RitmoAoRodear = 0.5f;           // do andar: quem se ajeita na vaga anda devagar, de frente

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

// Para onde andar agora até a vaga: a própria vaga, se ela está a até PassoNoArco do ângulo de agora; senão,
// PassoNoArco adiante pelo lado mais curto. Assim o inimigo contorna o monge em vez de cortar por ele (e de parar do
// lado errado, porque a IA para de andar quando chega perto do monge).
float AnguloAteAVaga(float Atual, float Vaga);

// O raio do passo no contorno: o de agora, entre a distância da vaga e ContornoMaisLonge além dela (quem vem de
// longe fecha enquanto contorna; quem está dentro abre até a vaga).
float RaioDoContorno(float DistanciaAgora, float DistanciaDaVaga);

// O atirador não entra no círculo nem tira vaga de ninguém: fica longe, no lado da tela em que já está (0 ou 180).
float VagaDoAtirador(float Atual);

// O corpo de alguém no chão: um traço que vai de Atras até Adiante do Centro, no rumo da Frente, com Raio de grossura.
// Quem anda em pé é um ponto grosso (Adiante e Atras 0); o lobo é comprido, e a cápsula dele não cobre o corpo.
struct FCorpoNoChao
{
    FPlano Centro;
    FPlano Frente;
    float Adiante = 0.f;    // cm
    float Atras = 0.f;      // cm
    float Raio = 35.f;      // cm
    float Cede = 1.f;       // quanto da sobreposição com ESTE corpo o outro desfaz sozinho: 0,5 se os dois saem, 1 se só o outro
};

// Para onde (e quanto, em cm) Eu sai para o corpo deixar de atravessar os Outros. Zero se não toca em ninguém.
FPlano EmpurraoEntreCorpos(const FCorpoNoChao& Eu, const std::vector<FCorpoNoChao>& Outros);

} // namespace Regras
} // namespace PDS

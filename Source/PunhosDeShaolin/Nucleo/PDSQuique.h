// PUNHOS DE SHAOLIN — o quique na parede e no chão. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Plano, seção 5, e bíblia, seção 50: "lançamento e combos no ar, quique na parede e no chão".
//   - PAREDE: o inimigo lançado que bate numa parede rápido o bastante (VelocidadeParaQuicar cm/s contra ela) leva
//     DanoDaParede, sobe um pouco e volta para o meio da luta, ainda no ar: dá para emendar o malabarismo. Uma vez
//     por voo. O estilo e o ponto são de quem o lançou.
//   - CHÃO: o monge NO AR que acerta um inimigo no ar com o chute aéreo o CRAVA: o inimigo
//     desce rápido, bate no chão, leva DanoDoQuiqueNoChao e quica de volta para o alto, pronto para mais. Uma vez
//     por voo; no segundo, é o malabarismo de sempre.
#pragma once

#include "PDSEsquiva.h"
#include "PDSRegras.h"

namespace PDS
{
namespace Regras
{

constexpr float VelocidadeParaQuicar = 300.f;   // cm/s contra a parede (o terceiro soco lança a 350-400)
constexpr float RetornoDaParede = 0.6f;         // fração da velocidade contra a parede que volta
constexpr float AtritoDaParede = 0.5f;          // fração da velocidade ao longo da parede que fica
constexpr float SubidaDaParede = 750.f;         // cm/s para cima depois da parede (como o malabarismo)
constexpr float DanoDaParede = 6.f;
constexpr float VelocidadeCravada = 1400.f;     // cm/s para baixo
constexpr float SubidaDoQuiqueNoChao = 700.f;   // cm/s para cima depois de bater no chão
constexpr float DanoDoQuiqueNoChao = 4.f;

struct FQuique
{
    bool ParedeNesteVoo = false;
    bool ChaoNesteVoo = false;
    bool VaiQuicarNoChao = false;   // cravado: quica quando tocar o chão
};

// Começou outro voo (caiu no chão de vez, levantou, renasceu): os quiques voltam.
void NovoVoo(FQuique& Q);

// A velocidade (horizontal) e a normal da parede (para fora dela, horizontal) no referencial do mundo.
bool QuicaNaParede(const FQuique& Q, FPlano Velocidade, FPlano NormalDaParede);
// A velocidade horizontal depois do quique: o que ia contra a parede volta, com perda; o resto desliza menos.
FPlano VelocidadeDepoisDaParede(FPlano Velocidade, FPlano NormalDaParede);
// O golpe da parede (fura a defesa: quem voa não defende). Marca o quique do voo.
FAcertoEntrada AcertoDaParede(FQuique& Q);

// O golpe crava? (quem bate está no ar, o golpe derruba, o alvo está no ar e ainda não quicou no chão neste voo).
// Só o chute aéreo: a ponte passa GolpeDerruba falso para os outros (giro, poderes).
constexpr const char* GolpeQueCrava = "chuteAereo";
bool CravaNoChao(const FQuique& DoAlvo, bool AtacanteNoAr, bool GolpeDerruba, bool AlvoNoAr);
// Tocou o chão: devolve true se deve quicar agora (e marca o quique do voo).
bool QuicarAoTocarOChao(FQuique& Q);
// O golpe do chão: lança de volta para o alto.
FAcertoEntrada AcertoDoQuiqueNoChao();

} // namespace Regras
} // namespace PDS

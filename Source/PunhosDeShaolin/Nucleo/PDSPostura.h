// PUNHOS DE SHAOLIN — a postura e a quebra da guarda. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Bíblia, seção 49: defender segura 80% do golpe, mas cada golpe defendido enche a POSTURA de quem defende
// (PosturaPorGolpe mais PosturaPorDano por ponto de dano do golpe, antes da defesa). Cheia, a guarda QUEBRA: quem
// defendia fica aberto, cambaleando, por GuardaQuebrada s (o chefe, menos), e a postura volta a zero. Sem defender
// nada por DescansoDaPostura s, ela esvazia RecuperacaoDaPostura por segundo. Aparar (Nucleo/PDSAparar.h) zera a
// postura: é a recompensa de defender no tempo. Vale para os dois lados: o monge que só defende quebra, e o
// inimigo que defende também (cinco ou seis socos seguidos abrem a guarda dele). O Aprendiz enche mais devagar.
#pragma once

namespace PDS
{
namespace Regras
{

constexpr float PosturaMaxima = 100.f;
constexpr float PosturaPorGolpe = 8.f;
constexpr float PosturaPorDano = 1.5f;
constexpr float DescansoDaPostura = 1.f;        // s sem defender golpe até começar a esvaziar
constexpr float RecuperacaoDaPostura = 30.f;    // por segundo
constexpr float GuardaQuebrada = 1.2f;          // s aberto
constexpr float GuardaQuebradaNoChefe = 0.6f;
constexpr float PosturaNoAprendiz = 0.7f;       // multiplica o que enche

struct FPostura
{
    float Valor = 0.f;
    float DesdeOUltimo = 99.f;  // s desde o último golpe defendido
};

// Um golpe foi defendido. Devolve true se a guarda quebrou agora (e zera a postura).
bool DefenderNaPostura(FPostura& P, float DanoDoGolpe, float Multiplicador = 1.f);
void AvancarPostura(FPostura& P, float Dt);
// Aparou: a postura zera.
void ZerarPostura(FPostura& P);
// 0 a 1, para a barra na tela.
float FracaoDaPostura(const FPostura& P);
float TempoDaGuardaQuebrada(bool Chefe);

} // namespace Regras
} // namespace PDS

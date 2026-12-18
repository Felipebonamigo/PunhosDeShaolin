// PUNHOS DE SHAOLIN — Desafio dos Quatro: liberado depois de vencer a história, os quatro chefes em sequência na
// arena da Sobrevivência (Mestre Sombra, Grão-Presa, Gigante da Cisterna, Feiticeiro). Entre um e outro, um descanso
// curto que devolve parte da vida. Vale o tempo total de luta (o descanso não conta); o melhor tempo fica guardado.
// Regras puras, sem Unreal (ver PDSRegras.h).
#pragma once

#include <string>

namespace PDS
{
namespace Regras
{

constexpr int ChefesDoDesafio = 4;
constexpr float EntradaDoChefe = 2.f;           // s entre a arena vazia e o chefe entrar
constexpr float DescansoEntreChefes = 6.f;      // s
constexpr float CuraEntreChefes = 0.35f;        // fração da vida máxima devolvida no descanso

// O chefe de cada etapa (0 a 3), pelo id de Data/Lutadores.csv; vazio fora disso.
std::string ChefeDoDesafio(int Etapa);
bool DesafioDosQuatroLiberado(long long VitoriasNaHistoria);
// A vida depois do descanso (nunca acima da máxima; caído continua caído).
float CurarEntreChefes(float Vida, float VidaMax);

enum class EEtapaDoDesafio { Entrada, Lutando, Descanso, Vencido };
enum class EEventoDoDesafio { Nada, ChefeEntra, ChefeVencido, Venceu };

struct FDesafioDosQuatro
{
    EEtapaDoDesafio Etapa = EEtapaDoDesafio::Entrada;
    int Chefe = 0;                  // qual chefe agora (0 a 3); no fim, 4
    float Tempo = 0;                // s na etapa
    float TempoDeLuta = 0;          // s lutando, somado (o que vale no recorde)
};

// Inimigos vivos: o chefe e os que ele invocou. O chefe só conta vencido com a arena vazia.
EEventoDoDesafio AvancarDesafioDosQuatro(FDesafioDosQuatro& D, float Dt, int InimigosVivos);
int ChefesVencidos(const FDesafioDosQuatro& D);

// O que vai no progresso (o novo jogo não zera).
struct FRecordeDosQuatro
{
    long long MelhorTempo = 0;      // milissegundos; 0 = nunca venceu
    long long Vitorias = 0;
    int MaisLonge = 0;              // mais chefes vencidos numa partida (0 a 4)
};

// Devolve verdadeiro se é melhor tempo novo (só vencendo).
bool RegistrarDesafioDosQuatro(FRecordeDosQuatro& R, bool Venceu, int Chefes, float Tempo);

// Progresso: "quatro.melhorTempo", "quatro.vitorias", "quatro.maisLonge". Falso se a chave não é deste modo.
bool LerLinhaDoDesafioDosQuatro(FRecordeDosQuatro& R, const std::string& Chave, const std::string& Valor);
std::string EscreverDesafioDosQuatro(const FRecordeDosQuatro& R);

} // namespace Regras
} // namespace PDS

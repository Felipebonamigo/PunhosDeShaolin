// PUNHOS DE SHAOLIN — esquiva e golpe direcional. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Bíblia, seção 3: RB com direção é esquiva; o analógico direito ataca na direção apontada (cercos de 360°).
//
// Esquiva: um passo rápido de DistanciaDaEsquiva cm em DuracaoDaEsquiva s, invulnerável no meio. Golpe que chega
// na invulnerabilidade não pega, e a primeira vez em cada esquiva é a ESQUIVA PERFEITA: chi, câmera lenta curta e a
// janela de contra-ataque, em que o próximo golpe tira DanoNoContra vezes mais. Depois da esquiva há uma recarga
// curta (não dá para atravessar a fase esquivando).
//
// Golpe direcional: um "peteleco" no analógico direito (passar do Limiar vindo de dentro dele) gira o monge e soca.
// Se houver inimigo no cone da direção, o monge mira nele (o mais perto, e o mais alinhado desempata).
#pragma once

#include "PDSRegras.h"

#include <vector>

namespace PDS
{
namespace Regras
{

constexpr float DuracaoDaEsquiva = 0.4f;
constexpr float InvulneravelDesde = 0.03f;
constexpr float InvulneravelAte = 0.28f;
constexpr float DistanciaDaEsquiva = 380.f;         // cm
constexpr float RecargaDaEsquiva = 0.3f;            // s depois do fim
constexpr int ChiDaEsquivaPerfeita = 15;
constexpr float JanelaDoContra = 1.2f;              // s
constexpr float DanoNoContra = 1.5f;
constexpr float CameraLentaDaEsquiva = 0.35f;       // s de tempo real
constexpr float RitmoDaCameraLenta = 0.35f;

struct FEsquiva
{
    float Tempo = -1.f;         // s desde o começo; negativo = fora
    float Recarga = 0.f;
    bool PerfeitaNesta = false;
    float Contra = 0.f;         // s que ainda restam da janela de contra-ataque
};

bool PodeEsquivar(const FEsquiva& E);
// Começa (falso se já está esquivando ou na recarga).
bool ComecarEsquiva(FEsquiva& E);
// Devolve true no quadro em que a esquiva acaba.
bool AvancarEsquiva(FEsquiva& E, float Dt);
bool EstaEsquivando(const FEsquiva& E);
// Folga: s a mais no fim da invulnerabilidade (modo Aprendiz, Nucleo/PDSAcessibilidade.h).
bool EstaInvulneravel(const FEsquiva& E, float Folga = 0.f);
// Velocidade do passo (cm/s), para cobrir a distância antes do fim da invulnerabilidade.
float VelocidadeDaEsquiva();
// O passo anda com a velocidade cheia até o fim da invulnerabilidade (a ponte reaplica a cada quadro: um impulso só,
// o atrito do chão parava o monge em cerca de 1 m); depois freia.
bool EsquivaAndando(const FEsquiva& E);

// Um golpe chegou. Na invulnerabilidade, não pega (devolve true); na primeira de cada esquiva, é a perfeita: enche
// chi e abre o contra-ataque (Perfeita = true).
bool EsquivouGolpe(FEsquiva& E, FCombo& Combo, bool& Perfeita, float Folga = 0.f);

bool EmContra(const FEsquiva& E);
// Quanto resta da janela do contra-ataque, de 1 (acabou de abrir) a 0 (fechada): é a força do brilho no monge.
float FracaoDoContra(const FEsquiva& E);
// O golpe que sai na janela do contra-ataque tira mais, e fecha a janela.
FAcertoEntrada GolpeNoContra(const FAcertoEntrada& Golpe, FEsquiva& E);

// ── Golpe direcional ─────────────────────────────────────────────────────────────────────
struct FPlano
{
    float X = 0.f;
    float Y = 0.f;
};

constexpr float LimiarDoDirecional = 0.6f;
constexpr float AlcanceDoDirecional = 450.f;        // cm
constexpr float MeioConeDoDirecional = 50.f;        // graus para cada lado

// O analógico passou do limiar agora (estava dentro e saiu).
bool PetelecoNoAnalogico(FPlano Antes, FPlano Agora, float Limiar = LimiarDoDirecional);

// Alvos relativos ao monge. O índice do escolhido, ou -1 se ninguém está no cone e no alcance.
int EscolherAlvoNaDirecao(const std::vector<FPlano>& Alvos, FPlano Direcao,
                          float Alcance = AlcanceDoDirecional, float MeioConeGraus = MeioConeDoDirecional);

} // namespace Regras
} // namespace PDS

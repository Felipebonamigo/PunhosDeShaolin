// PUNHOS DE SHAOLIN — correr e a investida. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Empurrar o analógico até o fim por um instante faz o monge correr (no teclado, segurar a direção). Correndo, o soco
// ou o chute viram a investida do monge (o Voo do Dragão do Long, a Estocada do Shen), como no protótipo. Soltar,
// golpear, apanhar ou sair do chão param a corrida. A velocidade de correr é a de andar vezes a razão Corrida /
// Velocidade da linha do monge em Data/Lutadores.csv: assim o andar afinado no PC continua valendo.
#pragma once

#include "PDSRegras.h"

#include <string>

namespace PDS
{
namespace Regras
{

constexpr float ForcaParaCorrer = 0.9f;        // do analógico (0 a 1)
constexpr float TempoParaCorrer = 0.3f;        // s empurrando até o fim antes de correr

struct FCorrida
{
    float Empurrando = 0.f;                    // s com o analógico no fim
    bool Correndo = false;
};

// Um quadro: Forca é o tamanho do analógico; PodeCorrer é falso quando o monge não pode andar livre (golpeando,
// apanhando, no ar). Devolve verdadeiro no quadro em que começa ou para de correr.
bool AvancarCorrida(FCorrida& Corrida, float Forca, bool PodeCorrer, float Dt);

// Para a corrida (golpe, investida, queda). Devolve verdadeiro se estava correndo.
bool PararCorrida(FCorrida& Corrida);

// A razão entre correr e andar da linha do lutador (1 se a linha não tem corrida).
float RazaoDaCorrida(const FLutador& Lutador);

// A velocidade do monge neste quadro: a de andar, vezes a razão se corre, vezes a rapidez da Fúria se está nela.
float VelocidadeDoMonge(float Andar, float Razao, bool Correndo, bool NaFuria);

// O golpe que o botão dispara: no ar, o aéreo; correndo, a investida; senão, o do botão.
std::string GolpeDoSoco(bool NoAr, bool Correndo);
std::string GolpeDoChute(bool NoAr, bool Correndo);

} // namespace Regras
} // namespace PDS

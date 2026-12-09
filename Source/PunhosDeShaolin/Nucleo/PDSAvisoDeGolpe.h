// PUNHOS DE SHAOLIN — o aviso de golpe pelas costas. Regras puras, sem Unreal (ver PDSRegras.h).
//
// No cerco de 360° o inimigo de trás prepara o golpe onde o jogador não vê. Enquanto um inimigo prepara um golpe
// contra um monge, de costas para ele (fora do cone de 100° para cada lado da frente) e perto o bastante para
// acertar, o monge ganha um aviso: uma marca no chão em volta dele, na cor do jogador, apontando para o inimigo, que
// enche até a hora do acerto. Assim dá para esquivar ou defender o que não se vê. Até 3 avisos por monge, os mais
// urgentes.
#pragma once

#include <vector>

namespace PDS
{
namespace Regras
{

constexpr float ConeDaFrenteDoAviso = 100.f;    // graus para cada lado da frente: dentro dele, o monge vê
constexpr float FolgaDoAviso = 150.f;           // cm além do alcance do golpe
constexpr int MaximoDeAvisos = 3;

// No plano do chão, nos eixos do mundo da Unreal (olhando para +X, a direita é +Y).
struct FPontoNoChao
{
    float X = 0;
    float Y = 0;
};

struct FAmeaca
{
    FPontoNoChao Posicao;
    float PreparoTotal = 0;     // s do começo do golpe até o acerto ligar (o Inicio do golpe)
    float PreparoRestante = 0;  // s que faltam; 0 já bateu ou não está preparando
    float Alcance = 0;          // cm
    bool ContraEsteMonge = false;   // o alvo do inimigo é este monge
};

struct FAvisoDeGolpe
{
    int Ameaca = -1;            // índice na lista de ameaças
    float Angulo = 0;           // graus na tela: 0 para cima, 90 para a direita, -90 para a esquerda, 180 para baixo
    float Urgencia = 0;         // 0 começou a preparar, 1 é a hora do acerto
};

// O monge na Posicao, olhando para Frente (não precisa estar normalizada); a câmera olhando para FrenteDaCamera no
// chão (o "para cima" da tela). Devolve os avisos, do mais urgente ao menos.
std::vector<FAvisoDeGolpe> AvisosDeGolpe(FPontoNoChao Posicao, FPontoNoChao Frente, FPontoNoChao FrenteDaCamera,
    const std::vector<FAmeaca>& Ameacas);

} // namespace Regras
} // namespace PDS

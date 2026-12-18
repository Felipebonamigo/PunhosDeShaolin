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
constexpr float RaioDoMongeNoAviso = 40.f;      // cm: a cápsula do monge, somada à largura do golpe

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

// O monge está onde o golpe pega: na faixa à frente do inimigo (do corpo até o Alcance mais a folga, na Largura do
// acerto mais o raio do monge) ou, no golpe dos dois lados, também na de trás. Vale para quem não é o alvo (dois
// monges colados, a pancada larga do Bruto); quem saiu de lado no preparo não recebe aviso de um golpe que erra, e
// a provocação no meio do preparo não muda para onde o golpe já está virado.
bool MongeNaFaixaDoGolpe(FPontoNoChao Inimigo, FPontoNoChao FrenteDoInimigo, FPontoNoChao Monge, float Alcance,
    float Largura, bool DosDoisLados);

// Um projétil em voo na Posicao com a Velocidade (cm/s, no chão): se mais adiante ele passa a menos de RaioDoAcerto
// do monge, Tempo recebe os segundos até o ponto mais perto e devolve verdadeiro (já passou, parado ou longe: falso).
bool ProjetilVemNoMonge(FPontoNoChao Posicao, FPontoNoChao Velocidade, FPontoNoChao Monge, float RaioDoAcerto,
    float& Tempo);

// O monge na Posicao, olhando para Frente (não precisa estar normalizada); a câmera olhando para FrenteDaCamera no
// chão (o "para cima" da tela). Devolve os avisos, do mais urgente ao menos.
std::vector<FAvisoDeGolpe> AvisosDeGolpe(FPontoNoChao Posicao, FPontoNoChao Frente, FPontoNoChao FrenteDaCamera,
    const std::vector<FAmeaca>& Ameacas);

} // namespace Regras
} // namespace PDS

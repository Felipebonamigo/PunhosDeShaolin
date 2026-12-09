// PUNHOS DE SHAOLIN — a provocação. Regras puras, sem Unreal (ver PDSRegras.h).
//
// O monge para, encara os inimigos e chama para a luta (direcional para baixo; T no teclado). Os inimigos mais perto,
// até MaximoPuxadosPelaProvocacao e dentro do raio, largam quem estavam caçando e vêm nele. É a ferramenta do
// cooperativo: tirar o cerco de cima do companheiro caído enquanto outro o levanta (PDSJuntos.h), ou do que está
// sem vida. Os chefes não caem nisso. Durante a provocação o monge não age nem defende; se aguentar até o fim sem
// apanhar, e tiver puxado alguém, ganha chi. Uma recarga impede de provocar sem parar.
#pragma once

#include <vector>

namespace PDS
{
namespace Regras
{

constexpr float DuracaoDaProvocacao = 1.2f;         // s parado
constexpr float RecargaDaProvocacao = 8.f;          // s entre uma e outra (conta do começo)
constexpr int ChiDaProvocacao = 12;                 // ao terminar sem apanhar, se puxou alguém
constexpr float RaioDaProvocacao = 1000.f;          // cm
constexpr int MaximoPuxadosPelaProvocacao = 4;      // não puxa a fase inteira

struct FProvocacao
{
    float Recarga = 0;
    bool Provocando = false;
    bool PuxouAlguem = false;
};

// Um inimigo em volta, para decidir quem a provocação puxa.
struct FPuxavel
{
    float Distancia = 0;    // cm, no chão
    bool Chefe = false;
    bool PodeTrocar = true; // vivo e solto (não agarrado, não arremessado, não sendo finalizado)
};

// Livre (de pé, sem golpe), vivo e fora da recarga.
bool PodeProvocar(const FProvocacao& Provocacao, bool Livre);
// Começa: a recarga corre a partir daqui. Devolve os índices de Inimigos puxados (os mais perto primeiro).
std::vector<int> ComecarProvocacao(FProvocacao& Provocacao, const std::vector<FPuxavel>& Inimigos);
void PassarRecargaDaProvocacao(FProvocacao& Provocacao, float Dt);
// Acabou: Completou é ter chegado ao fim parado (apanhou ou foi agarrado no meio: não). Devolve o chi ganho.
int TerminarProvocacao(FProvocacao& Provocacao, bool Completou);

} // namespace Regras
} // namespace PDS

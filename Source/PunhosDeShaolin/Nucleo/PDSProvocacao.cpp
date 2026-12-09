// PUNHOS DE SHAOLIN — a provocação (ver PDSProvocacao.h).
#include "PDSProvocacao.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

bool PodeProvocar(const FProvocacao& Provocacao, bool Livre)
{
    return Livre && !Provocacao.Provocando && Provocacao.Recarga <= 0;
}

std::vector<int> ComecarProvocacao(FProvocacao& Provocacao, const std::vector<FPuxavel>& Inimigos)
{
    Provocacao.Provocando = true;
    Provocacao.Recarga = RecargaDaProvocacao;
    std::vector<int> Perto;
    for (size_t I = 0; I < Inimigos.size(); ++I)
    {
        const FPuxavel& P = Inimigos[I];
        if (!P.Chefe && P.PodeTrocar && P.Distancia <= RaioDaProvocacao) Perto.push_back(static_cast<int>(I));
    }
    // Os mais perto primeiro; empate fica na ordem de entrada.
    std::stable_sort(Perto.begin(), Perto.end(), [&Inimigos](int A, int B) {
        return Inimigos[static_cast<size_t>(A)].Distancia < Inimigos[static_cast<size_t>(B)].Distancia;
    });
    if (Perto.size() > static_cast<size_t>(MaximoPuxadosPelaProvocacao)) Perto.resize(MaximoPuxadosPelaProvocacao);
    Provocacao.PuxouAlguem = !Perto.empty();
    return Perto;
}

void PassarRecargaDaProvocacao(FProvocacao& Provocacao, float Dt)
{
    if (Dt <= 0) return;
    Provocacao.Recarga = std::max(0.f, Provocacao.Recarga - Dt);
}

int TerminarProvocacao(FProvocacao& Provocacao, bool Completou)
{
    if (!Provocacao.Provocando) return 0;
    const int Chi = Completou && Provocacao.PuxouAlguem ? ChiDaProvocacao : 0;
    Provocacao.Provocando = false;
    Provocacao.PuxouAlguem = false;
    return Chi;
}

} // namespace Regras
} // namespace PDS

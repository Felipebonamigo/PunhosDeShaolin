// PUNHOS DE SHAOLIN — o Caminho do Mestre (ver PDSCaminhoDoMestre.h).
#include "PDSCaminhoDoMestre.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

bool CaminhoDoMestreLiberado(const FProgresso& Progresso)
{
    return Progresso.Estatisticas.Vitorias > 0;
}

FDificuldade DificuldadeNoMestre(FDificuldade Base, bool Mestre)
{
    if (Mestre)
    {
        Base.Vida *= VidaNoMestre;
        Base.Dano *= DanoNoMestre;
    }
    return Base;
}

float ChanceDeEliteNoMestre(float Chance, bool Mestre)
{
    // A fase sem elite (o treino, o começo da fase 1) continua sem: o Mestre só aperta onde já há.
    if (!Mestre || Chance <= 0) return Chance;
    return std::min(1.f, Chance + EliteAMaisNoMestre);
}

void ComecarVolta(FProgresso& Progresso, bool Mestre)
{
    Mestre = Mestre && CaminhoDoMestreLiberado(Progresso);
    if (Mestre)
    {
        Progresso.Caminho.Finalizados = 0;
        Progresso.Caminho.Poupados = 0;
    }
    else
    {
        ComecarHistoria(Progresso);
    }
    Progresso.CaminhoDoMestre = Mestre;
    Progresso.FaseDoMestre = 1;
}

} // namespace Regras
} // namespace PDS

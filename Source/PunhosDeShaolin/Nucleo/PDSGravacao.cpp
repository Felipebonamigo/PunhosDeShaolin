// PUNHOS DE SHAOLIN — gravar o progresso sem travar o jogo (ver PDSGravacao.h).
#include "PDSGravacao.h"

namespace PDS
{
namespace Regras
{

namespace
{

void Comecar(FGravacao& Estado, const std::string& Texto, double Agora)
{
    if (!Estado.Gravando)
    {
        Estado.InicioDoAviso = Agora;
    }
    Estado.Gravando = true;
    Estado.EmCurso = Texto;
    Estado.FimDoAviso = 1.0e18;
}

} // namespace

bool PedirGravacao(FGravacao& Estado, const std::string& Texto, double Agora)
{
    if (Estado.Gravando)
    {
        Estado.TemPendente = true;
        Estado.Pendente = Texto;
        return false;
    }
    Estado.Tentativas = 0;
    Comecar(Estado, Texto, Agora);
    return true;
}

bool TerminouGravacao(FGravacao& Estado, bool bDeuCerto, double Agora, std::string& Proximo)
{
    if (!Estado.Gravando)
    {
        return false;   // resposta perdida (o jogo já tinha fechado a fila): nada a fazer
    }
    if (bDeuCerto)
    {
        ++Estado.Gravacoes;
        Estado.Tentativas = 0;
    }
    else
    {
        ++Estado.Tentativas;
        // Sem um texto mais novo esperando, tenta o mesmo de novo, até o limite.
        if (!Estado.TemPendente && Estado.Tentativas < MaximoDeTentativas)
        {
            Proximo = Estado.EmCurso;
            Comecar(Estado, Proximo, Agora);
            return true;
        }
        if (Estado.Tentativas >= MaximoDeTentativas)
        {
            Estado.ErroAte = Agora + TempoDoAvisoDeErro;
        }
    }
    if (Estado.TemPendente)
    {
        Proximo = Estado.Pendente;
        Estado.TemPendente = false;
        Estado.Pendente.clear();
        if (bDeuCerto || Estado.Tentativas >= MaximoDeTentativas) Estado.Tentativas = 0;
        Comecar(Estado, Proximo, Agora);
        return true;
    }
    Estado.Gravando = false;
    Estado.EmCurso.clear();
    Estado.Tentativas = 0;
    Estado.FimDoAviso = Agora;
    return false;
}

void GravarNaHora(FGravacao& Estado, const std::string& Texto, double Agora, bool bDeuCerto)
{
    if (Estado.Gravando)
    {
        // A de segundo plano pode terminar depois desta e ficar por cima: regrava o texto novo depois dela.
        Estado.TemPendente = true;
        Estado.Pendente = Texto;
    }
    else
    {
        Estado.InicioDoAviso = Agora;
        Estado.FimDoAviso = Agora;
    }
    if (bDeuCerto)
    {
        ++Estado.Gravacoes;
    }
    else
    {
        Estado.ErroAte = Agora + TempoDoAvisoDeErro;
    }
}

bool AvisoDeSalvandoVisivel(const FGravacao& Estado, double Agora)
{
    if (Estado.Gravando) return true;
    const double Ate = Estado.FimDoAviso > Estado.InicioDoAviso + TempoMinimoDoAviso
        ? Estado.FimDoAviso : Estado.InicioDoAviso + TempoMinimoDoAviso;
    return Agora >= Estado.InicioDoAviso && Agora < Ate;
}

bool AvisoDeErroVisivel(const FGravacao& Estado, double Agora)
{
    return Agora < Estado.ErroAte;
}

} // namespace Regras
} // namespace PDS

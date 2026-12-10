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
    if (!Estado.Gravando && Agora >= Estado.FimDoAviso)
    {
        Estado.InicioDoAviso = Agora;
    }
    Estado.Gravando = true;
    Estado.EmCurso = Texto;
    Estado.FimDoAviso = 1.0e18;
}

bool TirarPendente(FGravacao& Estado, double Agora, std::string& Proximo)
{
    if (Estado.Fechada || Estado.Gravando || !Estado.TemPendente || Agora < Estado.EsperarAte) return false;
    Proximo = Estado.Pendente;
    Estado.TemPendente = false;
    Estado.Pendente.clear();
    Comecar(Estado, Proximo, Agora);
    return true;
}

} // namespace

bool PedirGravacao(FGravacao& Estado, const std::string& Texto, double Agora)
{
    if (Estado.Gravando || Estado.Fechada || Agora < Estado.EsperarAte)
    {
        Estado.TemPendente = true;
        Estado.Pendente = Texto;
        return false;
    }
    Comecar(Estado, Texto, Agora);
    return true;
}

bool TerminouGravacao(FGravacao& Estado, bool bDeuCerto, double Agora, std::string& Proximo)
{
    if (!Estado.Gravando)
    {
        return false;   // resposta perdida: nada a fazer
    }
    const std::string Feito = Estado.EmCurso;
    Estado.Gravando = false;
    Estado.EmCurso.clear();
    if (bDeuCerto)
    {
        ++Estado.Gravacoes;
        Estado.Falhas = 0;
        Estado.ErroAte = -1.0e9;
        Estado.EsperarAte = -1.0e9;
    }
    else
    {
        ++Estado.Falhas;
        if (Estado.Falhas >= MaximoDeTentativas)
        {
            // Desiste deste texto; um pedido novo (ou o pendente, mais novo) tenta outra vez do zero.
            Estado.ErroAte = Agora + TempoDoAvisoDeErro;
            Estado.Falhas = 0;
        }
        else
        {
            if (!Estado.TemPendente && !Estado.Fechada)
            {
                Estado.TemPendente = true;
                Estado.Pendente = Feito;
            }
            Estado.EsperarAte = Agora + RespiroDaNovaTentativa * Estado.Falhas;
        }
    }
    if (TirarPendente(Estado, Agora, Proximo)) return true;
    if (!Estado.TemPendente || Estado.Fechada) Estado.FimDoAviso = Agora;
    return false;
}

bool PassarTempoDaGravacao(FGravacao& Estado, double Agora, std::string& Proximo)
{
    return TirarPendente(Estado, Agora, Proximo);
}

void FecharFila(FGravacao& Estado)
{
    Estado.Fechada = true;
    Estado.TemPendente = false;
    Estado.Pendente.clear();
}

void GravouNaHora(FGravacao& Estado, double Agora, bool bDeuCerto, bool bReabrir)
{
    if (!Estado.Gravando && Agora >= Estado.FimDoAviso)
    {
        Estado.InicioDoAviso = Agora;
    }
    if (!Estado.Gravando) Estado.FimDoAviso = Agora;
    if (bDeuCerto)
    {
        ++Estado.Gravacoes;
        Estado.Falhas = 0;
        Estado.ErroAte = -1.0e9;
        Estado.EsperarAte = -1.0e9;
    }
    else
    {
        Estado.ErroAte = Agora + TempoDoAvisoDeErro;
    }
    Estado.Fechada = !bReabrir;
}

bool AvisoDeSalvandoVisivel(const FGravacao& Estado, double Agora)
{
    if (AvisoDeErroVisivel(Estado, Agora)) return false;
    if (Estado.Gravando || Estado.TemPendente) return true;
    const double Ate = Estado.FimDoAviso > Estado.InicioDoAviso + TempoMinimoDoAviso
        ? Estado.FimDoAviso : Estado.InicioDoAviso + TempoMinimoDoAviso;
    return Agora >= Estado.InicioDoAviso && Agora < Ate;
}

bool AvisoDeErroVisivel(const FGravacao& Estado, double Agora)
{
    return Agora < Estado.ErroAte;
}

EResultadoDaLeitura AvaliarLeitura(const std::vector<FLeituraDoArquivo>& Arquivos)
{
    bool bAlgumExiste = false;
    bool bAlgumFalhou = false;
    for (const FLeituraDoArquivo& A : Arquivos)
    {
        if (A.Existe && A.Leu && A.Parece) return EResultadoDaLeitura::Lido;
        bAlgumExiste = bAlgumExiste || A.Existe;
        bAlgumFalhou = bAlgumFalhou || (A.Existe && !A.Leu);
    }
    if (!bAlgumExiste) return EResultadoDaLeitura::Novo;
    return bAlgumFalhou ? EResultadoDaLeitura::Falhou : EResultadoDaLeitura::Estragado;
}

bool LerDeNovo(EResultadoDaLeitura Resultado)
{
    return Resultado == EResultadoDaLeitura::Falhou;
}

bool PodeGravarPorCima(EResultadoDaLeitura Resultado)
{
    return Resultado != EResultadoDaLeitura::Falhou;
}

} // namespace Regras
} // namespace PDS

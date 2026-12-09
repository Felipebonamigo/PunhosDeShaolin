// PUNHOS DE SHAOLIN — Desafio dos Quatro (ver PDSDesafioDosQuatro.h).
#include "PDSDesafioDosQuatro.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace PDS
{
namespace Regras
{

std::string ChefeDoDesafio(int Etapa)
{
    static const char* const Ordem[ChefesDoDesafio] = {"mestreSombra", "graoPresa", "gigante", "feiticeiro"};
    return Etapa >= 0 && Etapa < ChefesDoDesafio ? std::string(Ordem[Etapa]) : std::string();
}

bool DesafioDosQuatroLiberado(long long VitoriasNaHistoria)
{
    return VitoriasNaHistoria >= 1;
}

float CurarEntreChefes(float Vida, float VidaMax)
{
    if (Vida <= 0.f || VidaMax <= 0.f) return Vida;
    return std::min(VidaMax, Vida + VidaMax * CuraEntreChefes);
}

EEventoDoDesafio AvancarDesafioDosQuatro(FDesafioDosQuatro& D, float Dt, int InimigosVivos)
{
    if (D.Etapa == EEtapaDoDesafio::Vencido) return EEventoDoDesafio::Nada;
    D.Tempo += Dt;
    switch (D.Etapa)
    {
    case EEtapaDoDesafio::Entrada:
    case EEtapaDoDesafio::Descanso:
    {
        const float Espera = D.Etapa == EEtapaDoDesafio::Entrada ? EntradaDoChefe : DescansoEntreChefes;
        if (D.Tempo < Espera) return EEventoDoDesafio::Nada;
        D.Etapa = EEtapaDoDesafio::Lutando;
        D.Tempo = 0;
        return EEventoDoDesafio::ChefeEntra;
    }
    case EEtapaDoDesafio::Lutando:
        D.TempoDeLuta += Dt;
        // Um quadro de folga: o chefe recém-nascido ainda pode não estar contado.
        if (InimigosVivos > 0 || D.Tempo < 0.5f) return EEventoDoDesafio::Nada;
        ++D.Chefe;
        D.Tempo = 0;
        if (D.Chefe >= ChefesDoDesafio)
        {
            D.Etapa = EEtapaDoDesafio::Vencido;
            return EEventoDoDesafio::Venceu;
        }
        D.Etapa = EEtapaDoDesafio::Descanso;
        return EEventoDoDesafio::ChefeVencido;
    case EEtapaDoDesafio::Vencido:
        break;
    }
    return EEventoDoDesafio::Nada;
}

int ChefesVencidos(const FDesafioDosQuatro& D)
{
    return std::min(D.Chefe, ChefesDoDesafio);
}

bool RegistrarDesafioDosQuatro(FRecordeDosQuatro& R, bool Venceu, int Chefes, float Tempo)
{
    R.MaisLonge = std::max(R.MaisLonge, std::min(std::max(Chefes, 0), ChefesDoDesafio));
    if (!Venceu) return false;
    ++R.Vitorias;
    const long long Ms = std::max(1LL, static_cast<long long>(std::lround(std::max(Tempo, 0.f) * 1000.f)));
    if (R.MelhorTempo != 0 && Ms >= R.MelhorTempo) return false;
    R.MelhorTempo = Ms;
    return true;
}

bool LerLinhaDoDesafioDosQuatro(FRecordeDosQuatro& R, const std::string& Chave, const std::string& Valor)
{
    const std::string Prefixo = "quatro.";
    if (Chave.compare(0, Prefixo.size(), Prefixo) != 0) return false;
    const std::string Campo = Chave.substr(Prefixo.size());
    char* Fim = nullptr;
    const long long Numero = std::strtoll(Valor.c_str(), &Fim, 10);
    if (Valor.empty() || !Fim || *Fim != '\0' || Numero < 0) return true;
    if (Campo == "melhorTempo") R.MelhorTempo = Numero;
    else if (Campo == "vitorias") R.Vitorias = Numero;
    else if (Campo == "maisLonge") R.MaisLonge = static_cast<int>(std::min<long long>(Numero, ChefesDoDesafio));
    return true;
}

std::string EscreverDesafioDosQuatro(const FRecordeDosQuatro& R)
{
    if (R.MelhorTempo == 0 && R.Vitorias == 0 && R.MaisLonge == 0) return std::string();
    return "quatro.melhorTempo=" + std::to_string(R.MelhorTempo) + "\n"
        + "quatro.vitorias=" + std::to_string(R.Vitorias) + "\n"
        + "quatro.maisLonge=" + std::to_string(R.MaisLonge) + "\n";
}

} // namespace Regras
} // namespace PDS

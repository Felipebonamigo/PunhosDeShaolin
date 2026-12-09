// PUNHOS DE SHAOLIN — a vibração do controle (ver PDSVibracao.h).
#include "PDSVibracao.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

FDadosDaVibracao DadosDaVibracao(EVibracao Tipo)
{
    switch (Tipo)
    {
    case EVibracao::AcertouLeve:        return {0.f, 0.25f, 0.08f};
    case EVibracao::AcertouForte:       return {0.45f, 0.35f, 0.15f};
    case EVibracao::Bloqueou:           return {0.f, 0.4f, 0.06f};
    case EVibracao::Apanhou:            return {0.35f, 0.2f, 0.15f};
    case EVibracao::ApanhouForte:       return {0.7f, 0.4f, 0.3f};
    case EVibracao::Caiu:               return {1.f, 0.5f, 0.6f};
    case EVibracao::Finalizacao:        return {0.8f, 0.6f, 0.5f};
    case EVibracao::Agarrou:            return {0.2f, 0.2f, 0.1f};
    case EVibracao::Arremessou:         return {0.6f, 0.3f, 0.25f};
    case EVibracao::EsquivaPerfeita:    return {0.f, 0.6f, 0.12f};
    case EVibracao::Furia:              return {0.9f, 0.9f, 0.7f};
    }
    return {};
}

EVibracao VibracaoDeAcertar(bool Bloqueado, bool Forte)
{
    if (Bloqueado) return EVibracao::Bloqueou;
    return Forte ? EVibracao::AcertouForte : EVibracao::AcertouLeve;
}

EVibracao VibracaoDeReceber(bool Bloqueou, bool Forte, bool Morreu)
{
    if (Morreu) return EVibracao::Caiu;
    if (Bloqueou) return EVibracao::Bloqueou;
    return Forte ? EVibracao::ApanhouForte : EVibracao::Apanhou;
}

bool Vibrar(FVibracao& Vibracao, EVibracao Tipo, float Escala)
{
    Escala = std::min(Escala, 1.f);
    if (!(Escala > 0)) return false;
    const FDadosDaVibracao Dados = DadosDaVibracao(Tipo);
    int Lugar = 0;
    for (int I = 1; I < PulsosDaVibracao; ++I)
    {
        if (Vibracao.Pulsos[I].Restante < Vibracao.Pulsos[Lugar].Restante) Lugar = I;
    }
    FPulsoDaVibracao& Pulso = Vibracao.Pulsos[Lugar];
    Pulso.Forte = Dados.Forte * Escala;
    Pulso.Fraco = Dados.Fraco * Escala;
    Pulso.Duracao = Dados.Duracao;
    Pulso.Restante = Dados.Duracao;
    return true;
}

void AvancarVibracao(FVibracao& Vibracao, float Dt)
{
    if (!(Dt > 0)) return;
    for (FPulsoDaVibracao& Pulso : Vibracao.Pulsos)
    {
        Pulso.Restante = std::max(0.f, Pulso.Restante - Dt);
    }
}

FMotores MotoresDaVibracao(const FVibracao& Vibracao)
{
    FMotores Motores;
    for (const FPulsoDaVibracao& Pulso : Vibracao.Pulsos)
    {
        if (Pulso.Restante <= 0 || Pulso.Duracao <= 0) continue;
        // Cheio na primeira metade, some em linha reta na segunda.
        const float Peso = std::min(1.f, Pulso.Restante / (Pulso.Duracao * 0.5f));
        Motores.Forte = std::max(Motores.Forte, Pulso.Forte * Peso);
        Motores.Fraco = std::max(Motores.Fraco, Pulso.Fraco * Peso);
    }
    Motores.Forte = std::min(Motores.Forte, 1.f);
    Motores.Fraco = std::min(Motores.Fraco, 1.f);
    return Motores;
}

void PararVibracao(FVibracao& Vibracao)
{
    Vibracao = FVibracao();
}

} // namespace Regras
} // namespace PDS

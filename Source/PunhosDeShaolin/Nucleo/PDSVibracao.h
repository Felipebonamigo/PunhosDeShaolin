// PUNHOS DE SHAOLIN — a vibração do controle. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Cada controle sente o próprio monge: o soco que entra dá um toque curto no motor pequeno, o golpe que derruba e o
// que se leva batem no grande, a finalização e a Fúria sacodem os dois. Até 4 pulsos ao mesmo tempo; cada motor
// segue o pulso mais forte, que some suave na segunda metade. A opção "vibração" (0 a 1) escala tudo; 0 desliga.
#pragma once

namespace PDS
{
namespace Regras
{

enum class EVibracao
{
    AcertouLeve,
    AcertouForte,       // derrubou, lançou ou matou
    Bloqueou,           // o golpe bateu na defesa (dado ou levado)
    Apanhou,
    ApanhouForte,       // foi derrubado ou lançado
    Caiu,               // perdeu a vida
    Finalizacao,
    Agarrou,
    Arremessou,
    EsquivaPerfeita,
    Furia,
};

struct FDadosDaVibracao
{
    float Forte = 0;    // o motor grande (o baque)
    float Fraco = 0;    // o motor pequeno (o zumbido)
    float Duracao = 0;  // s
};

FDadosDaVibracao DadosDaVibracao(EVibracao Tipo);

// O golpe dado e o levado, pelo resultado.
EVibracao VibracaoDeAcertar(bool Bloqueado, bool Forte);
EVibracao VibracaoDeReceber(bool Bloqueou, bool Forte, bool Morreu);

constexpr int PulsosDaVibracao = 4;

struct FPulsoDaVibracao
{
    float Forte = 0;
    float Fraco = 0;
    float Duracao = 0;
    float Restante = 0;     // > 0: tocando
};

struct FVibracao
{
    FPulsoDaVibracao Pulsos[PulsosDaVibracao];
};

struct FMotores
{
    float Forte = 0;
    float Fraco = 0;
};

// Toca um pulso com a escala da opção. Sem lugar livre, troca o que está mais perto de acabar. Falso se a escala
// desliga.
bool Vibrar(FVibracao& Vibracao, EVibracao Tipo, float Escala);
void AvancarVibracao(FVibracao& Vibracao, float Dt);
// A força de cada motor agora (0 a 1).
FMotores MotoresDaVibracao(const FVibracao& Vibracao);
void PararVibracao(FVibracao& Vibracao);

} // namespace Regras
} // namespace PDS

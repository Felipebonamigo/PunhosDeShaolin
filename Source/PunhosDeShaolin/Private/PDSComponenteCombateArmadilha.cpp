// PUNHOS DE SHAOLIN — a parte do combate que as armadilhas do cenário usam (APDSArmadilha). As regras estão no
// núcleo (Nucleo/PDSArmadilha.h).
#include "PDSComponenteCombate.h"

#include "Animation/AnimMontage.h"
#include "GameFramework/CharacterMovementComponent.h"

using namespace PDS::Regras;

namespace
{
// Quem não pode ficar tonto (o chefe) só cambaleia com o sino, no máximo isto.
constexpr float DuracaoAtingidoDoSino = 0.6f;

bool EstaDePe(EPDSEstado E)
{
    return E == EPDSEstado::Livre || E == EPDSEstado::Atacando || E == EPDSEstado::Defendendo
        || E == EPDSEstado::Atingido || E == EPDSEstado::Tonto;
}
} // namespace

EComoChegou UPDSComponenteCombate::ComoEstaChegando() const
{
    if (Estado == EPDSEstado::Arremessado)
    {
        return EComoChegou::Arremessado;
    }
    if (Estado == EPDSEstado::Lancado)
    {
        return EComoChegou::Lancado;
    }
    return EComoChegou::Andando;
}

UPDSComponenteCombate* UPDSComponenteCombate::GetQuemMeJogou() const
{
    if (Estado == EPDSEstado::Arremessado && Arremessador.IsValid())
    {
        return Arremessador.Get();
    }
    return QuemMeLancou.Get();
}

void UPDSComponenteCombate::Atordoar(float Segundos)
{
    if (!EstaVivo() || !EstaDePe(Estado) || Segundos <= 0.f)
    {
        return;
    }
    InterromperGolpe();
    SoltarPreso();
    MudarEstado(bPodeFicarTonto ? EPDSEstado::Tonto : EPDSEstado::Atingido);
    DuracaoForcada = bPodeFicarTonto ? Segundos : FMath::Min(Segundos, DuracaoAtingidoDoSino);
    if (MontagemAtingido)
    {
        TocarMontagem(MontagemAtingido, MontagemAtingido->GetPlayLength());
    }
}

void UPDSComponenteCombate::Prender(float Segundos)
{
    if (!EstaVivo() || !EstaDePe(Estado) || Segundos <= 0.f)
    {
        return;
    }
    InterromperGolpe();
    MudarEstado(EPDSEstado::Atingido);
    DuracaoForcada = Segundos;
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
}

int32 UPDSComponenteCombate::GanharEstilo(const FArmadilha& Armadilha)
{
    return EstiloDaArmadilha(Combo, Armadilha);
}

// PUNHOS DE SHAOLIN — o que o componente de combate faz pelos chefes e pelo Golpe Conjunto (regras em
// Nucleo/PDSChefe.h). O chefe (APDSInimigo) decide as etapas; o subsistema da luta junta os pedidos do Conjunto.
#include "PDSComponenteCombate.h"

#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"

using namespace PDS::Regras;

void UPDSComponenteCombate::SairDaLuta()
{
    InterromperGolpe();
    SoltarPreso();
    bProtegido = false;
    PisoDeVida = 0.f;
    MudarEstado(EPDSEstado::Morto);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
        Movimento->GravityScale = GravidadeNormal;
    }
}

void UPDSComponenteCombate::FazerGolpeConjunto()
{
    InterromperGolpe();
    SoltarPreso();
    if (!bChiInfinito)
    {
        Combo.Chi = 0;
    }
    bNoConjunto = true;
    MudarEstado(EPDSEstado::Finalizando);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    FicarIntocavel(DuracaoDoConjunto);
    TocarUmaVez(MontagemDoConjunto);
}

void UPDSComponenteCombate::EntrarNaCena(float Segundos)
{
    // A cena começa com todos de pé: quem estava caído, no ar, tonto, defendendo, esquivando ou no meio de um golpe
    // volta ao normal. Quem está preso por outro ou finalizando só para (soltar ali desmontava o par).
    if (EstaVivo() && Estado != EPDSEstado::Agarrado && Estado != EPDSEstado::Finalizando)
    {
        Recompor();
    }
    else
    {
        InterromperGolpe();
        SoltarPreso();
        if (UCharacterMovementComponent* Movimento = GetMovimento())
        {
            Movimento->StopMovementImmediately();
        }
    }
    FicarIntocavel(Segundos);
}

float UPDSComponenteCombate::GetPediuOPoderHa() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? static_cast<float>(Mundo->GetTimeSeconds() - PediuOPoderEm) : 1.0e9f;
}

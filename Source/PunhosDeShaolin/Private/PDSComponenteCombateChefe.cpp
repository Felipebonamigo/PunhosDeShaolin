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
    InterromperGolpe();
    SoltarPreso();
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    FicarIntocavel(Segundos);
}

float UPDSComponenteCombate::GetPediuOPoderHa() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? static_cast<float>(Mundo->GetTimeSeconds() - PediuOPoderEm) : 1.0e9f;
}

// PUNHOS DE SHAOLIN — a coluna de pedra do Golpe Conjunto. Ver PDSColunaDoConjunto.h.
#include "PDSColunaDoConjunto.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"

APDSColunaDoConjunto::APDSColunaDoConjunto()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(RootComponent);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APDSColunaDoConjunto::BeginPlay()
{
    Super::BeginPlay();
    if (const UStaticMesh* Pedra = Malha->GetStaticMesh())
    {
        Altura = static_cast<float>(Pedra->GetBoundingBox().Max.Z);
        Material = Malha->CreateDynamicMaterialInstance(0);
    }
    Mostrar();
}

void APDSColunaDoConjunto::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Idade += DeltaSeconds;
    Mostrar();
}

void APDSColunaDoConjunto::Mostrar()
{
    // Rompe o chão depressa e freia no alto.
    const float Falta = 1.f - FMath::Clamp(Idade / Subida, 0.f, 1.f);
    Malha->SetRelativeLocation(FVector(0.f, 0.f, -Altura * Falta * Falta * Falta));
    if (Material)
    {
        Material->SetScalarParameterValue(TEXT("Fogo"), FMath::Clamp((Idade - FogoDe) / FMath::Max(0.01f, FogoAte - FogoDe), 0.f, 1.f));
    }
}

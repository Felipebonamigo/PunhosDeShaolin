// PUNHOS DE SHAOLIN — a tempestade da Torre. Ver PDSTempestade.h.
#include "PDSTempestade.h"

#include "Camera/PlayerCameraManager.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "PDSInstanciaDoJogo.h"
#include "Sound/SoundBase.h"

namespace
{
constexpr float DuraOClarao = 0.9f;             // s

// Uma subida, uma queda e um eco mais fraco: duas batidas por clarão, bem abaixo de três por segundo.
float FormaDoClarao(float Tempo)
{
    if (Tempo < 0.f || Tempo > DuraOClarao)
    {
        return 0.f;
    }
    const float Primeira = FMath::SmoothStep(0.f, 0.05f, Tempo) * FMath::Exp(-Tempo * 7.f);
    const float Segunda = 0.6f * FMath::SmoothStep(0.36f, 0.42f, Tempo) * FMath::Exp(-FMath::Max(0.f, Tempo - 0.42f) * 7.f);
    return FMath::Max(Primeira, Segunda) * (1.f - FMath::SmoothStep(0.75f, DuraOClarao, Tempo));
}
}

APDSTempestade::APDSTempestade()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));

    Ceu = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ceu"));
    MarDeNuvens = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MarDeNuvens"));
    Chuva = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Chuva"));
    for (UStaticMeshComponent* Pano : { Ceu.Get(), MarDeNuvens.Get(), Chuva.Get() })
    {
        Pano->SetupAttachment(RootComponent);
        Pano->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Pano->SetCastShadow(false);
    }

    LuzDoClarao = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("LuzDoClarao"));
    LuzDoClarao->SetupAttachment(RootComponent);
    LuzDoClarao->SetMobility(EComponentMobility::Movable);
    LuzDoClarao->SetIntensity(0.f);
    LuzDoClarao->SetLightColor(FLinearColor(0.62f, 0.76f, 1.f));
    LuzDoClarao->SetAtmosphereSunLight(false);
}

void APDSTempestade::BeginPlay()
{
    Super::BeginPlay();
    for (UStaticMeshComponent* Pano : { Ceu.Get(), MarDeNuvens.Get() })
    {
        if (Pano->GetStaticMesh())
        {
            Nuvens.Add(Pano->CreateDynamicMaterialInstance(0));
        }
    }
}

void APDSTempestade::Clarear()
{
    Desde = 0.f;
    Falta = FMath::FRandRange(static_cast<float>(Intervalo.X), static_cast<float>(Intervalo.Y));
    Trovao = FMath::FRandRange(0.5f, 1.8f);
}

void APDSTempestade::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0))
    {
        Chuva->SetWorldLocation(Camera->GetCameraLocation());
    }
    // O sorteio é só da imagem: não mexe na luta.
    Falta -= DeltaSeconds;
    if (Falta <= 0.f)
    {
        Clarear();
    }
    Desde += DeltaSeconds;
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    Clarao = FormaDoClarao(Desde) * (Instancia ? Instancia->GetIntensidadeDosClaroes() : 1.f);
    LuzDoClarao->SetIntensity(ForcaDoClarao * Clarao);
    static const FName NomeDoClarao(TEXT("Clarao"));
    for (UMaterialInstanceDynamic* Nuvem : Nuvens)
    {
        if (Nuvem)
        {
            Nuvem->SetScalarParameterValue(NomeDoClarao, Clarao);
        }
    }
    if (Trovao >= 0.f)
    {
        Trovao -= DeltaSeconds;
        if (Trovao < 0.f && SomDoTrovao)
        {
            UGameplayStatics::PlaySound2D(this, SomDoTrovao, FMath::FRandRange(0.25f, 0.5f), FMath::FRandRange(0.55f, 0.8f));
        }
    }
}

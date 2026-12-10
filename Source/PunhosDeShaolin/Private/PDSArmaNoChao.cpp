// PUNHOS DE SHAOLIN — arma no chão. Ver PDSArmaNoChao.h.
#include "PDSArmaNoChao.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

APDSArmaNoChao::APDSArmaNoChao()
{
    PrimaryActorTick.bCanEverTick = false;

    Area = CreateDefaultSubobject<USphereComponent>(TEXT("Area"));
    Area->InitSphereRadius(60.f);
    Area->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Area->SetCollisionObjectType(ECC_WorldDynamic);
    Area->SetCollisionResponseToAllChannels(ECR_Ignore);
    RootComponent = Area;

    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(Area);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APDSArmaNoChao::BeginPlay()
{
    Super::BeginPlay();
    // Caiu de um arremesso ou de um inimigo no ar: desce até o chão (a malha fica deitada pelo Blueprint).
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return;
    }
    FHitResult Chao;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSArmaNoChao), false, this);
    const FVector Inicio = GetActorLocation() + FVector(0.f, 0.f, 50.f);
    // Pelo tipo do objeto, não pelo canal: a cápsula ou o corpo de um lutador embaixo não é chão.
    if (Mundo->LineTraceSingleByObjectType(Chao, Inicio, Inicio - FVector(0.f, 0.f, 1000.f), FCollisionObjectQueryParams(ECC_WorldStatic), Parametros))
    {
        SetActorLocation(Chao.ImpactPoint + FVector(0.f, 0.f, 5.f));
    }
}

APDSArmaNoChao* APDSArmaNoChao::MaisPerto(const AActor* Quem, float Raio)
{
    UWorld* Mundo = Quem ? Quem->GetWorld() : nullptr;
    if (!Mundo)
    {
        return nullptr;
    }
    APDSArmaNoChao* Melhor = nullptr;
    float MelhorDistancia = Raio * Raio;
    for (TActorIterator<APDSArmaNoChao> It(Mundo); It; ++It)
    {
        if (It->bPega)
        {
            continue;
        }
        const float Distancia = static_cast<float>(FVector::DistSquared2D(It->GetActorLocation(), Quem->GetActorLocation()));
        if (Distancia <= MelhorDistancia)
        {
            MelhorDistancia = Distancia;
            Melhor = *It;
        }
    }
    return Melhor;
}

bool APDSArmaNoChao::SerPega(UPDSComponenteCombate* Combate)
{
    if (bPega || !Combate)
    {
        return false;
    }
    const UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    const FArma* Arma = Luta ? Luta->AcharArma(IdDaArma) : nullptr;
    if (!Arma)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: a arma '%s' não está em Data/Armas.csv."), *GetName(), *IdDaArma.ToString());
        return false;
    }
    bPega = true;
    Combate->PegarArma(*Arma, Usos, GetClass());
    if (SomDePegar)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDePegar, GetActorLocation());
    }
    Destroy();
    return true;
}

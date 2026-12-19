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
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
// Armas caídas ao mesmo tempo no mapa (a Sobrevivência tranca a arena a partida toda; as que vão para fora do
// alcance e as dos 8% dos inimigos iam se somando).
constexpr int32 TetoDeArmasCaidas = 8;
// Desnível (cm) até onde o agarrar alcança a arma: o centro do monge fica uns 90 cm acima do chão.
constexpr float DesnivelDePegarArma = 150.f;
} // namespace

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
    else if (bCaida)
    {
        // Sem chão em 10 m: caiu no abismo (o inimigo que morreu no vão, o bastão que parou sobre ele). Some.
        Destroy();
        return;
    }
    if (!bCaida)
    {
        return;
    }
    // O teto das caídas: passando dele, a mais velha que ninguém pegou some.
    APDSArmaNoChao* MaisVelha = nullptr;
    int32 Caidas = 0;
    for (TActorIterator<APDSArmaNoChao> It(Mundo); It; ++It)
    {
        if (*It == this || !It->bCaida || It->bPega || It->IsActorBeingDestroyed())
        {
            continue;
        }
        ++Caidas;
        if (!MaisVelha || It->GetGameTimeSinceCreation() > MaisVelha->GetGameTimeSinceCreation())
        {
            MaisVelha = *It;
        }
    }
    if (Caidas >= TetoDeArmasCaidas && MaisVelha)
    {
        MaisVelha->Destroy();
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
        if (It->bPega || FMath::Abs(It->GetActorLocation().Z - Quem->GetActorLocation().Z) > DesnivelDePegarArma)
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

// PUNHOS DE SHAOLIN — item no chão. Ver PDSItem.h.
#include "PDSItem.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSFase.h"
#include "PDSInstanciaDoJogo.h"

APDSItem::APDSItem()
{
    PrimaryActorTick.bCanEverTick = true;

    Area = CreateDefaultSubobject<USphereComponent>(TEXT("Area"));
    Area->InitSphereRadius(75.f);   // 30 px de tolerância do protótipo
    Area->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Area->SetCollisionObjectType(ECC_WorldDynamic);
    Area->SetCollisionResponseToAllChannels(ECR_Ignore);
    Area->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Area->SetGenerateOverlapEvents(true);
    RootComponent = Area;

    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(Area);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APDSItem::BeginPlay()
{
    Super::BeginPlay();
    Area->OnComponentBeginOverlap.AddDynamic(this, &APDSItem::QuandoEncostar);
    UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("itemNoChao"));
    // Nasceu em cima de alguém: pega na hora.
    TArray<AActor*> JaEncostados;
    Area->GetOverlappingActors(JaEncostados);
    for (AActor* Outro : JaEncostados)
    {
        if (TentarPegar(Outro))
        {
            break;
        }
    }
}

void APDSItem::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Malha)
    {
        Malha->AddLocalRotation(FRotator(0.f, Giro * DeltaSeconds, 0.f));
    }
}

void APDSItem::QuandoEncostar(UPrimitiveComponent* Componente, AActor* Outro, UPrimitiveComponent* OutroComponente,
                              int32 Indice, bool bVarredura, const FHitResult& Batida)
{
    TentarPegar(Outro);
}

bool APDSItem::TentarPegar(AActor* Outro)
{
    if (bPego || !Outro)
    {
        return false;
    }
    UPDSComponenteCombate* Combate = Outro->FindComponentByClass<UPDSComponenteCombate>();
    if (!Combate || Combate->Lado != EPDSLado::Jogador || !Combate->EstaVivo())
    {
        return false;
    }
    bPego = true;
    if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        Instancia->ContarItem();
    }
    Combate->PegarItem(Tipo == EPDSItem::Cha ? PDS::Regras::EItem::Cha : PDS::Regras::EItem::Pergaminho);
    if (SomDePegar)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDePegar, GetActorLocation());
    }
    AoPegar.Broadcast(Outro);
    Destroy();
    return true;
}

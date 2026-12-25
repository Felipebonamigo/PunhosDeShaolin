// PUNHOS DE SHAOLIN — uma parte arrancada de um corpo. Ver PDSParteArrancada.h.
#include "PDSParteArrancada.h"

#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/HitResult.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "NiagaraComponent.h"
#include "PDSComponenteSangue.h"
#include "PDSInstanciaDoJogo.h"
#include "Sound/SoundBase.h"

namespace
{
// Rolando ela encosta no chão a todo quadro: só conta a batida que muda a velocidade dela, e só as primeiras.
constexpr float VelocidadeQueConta = 120.f;     // cm/s
constexpr float EntreBatidas = 0.25f;           // s
constexpr int32 BatidasQueMancham = 2;
} // namespace

APDSParteArrancada::APDSParteArrancada()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.2f;       // até a hora de afundar, só olha o relógio

    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    SetRootComponent(Malha);
    Malha->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
    Malha->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
    Malha->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Malha->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);   // a mancha é do chão, não do braço caído nele
    Malha->SetSimulatePhysics(true);
    Malha->SetNotifyRigidBodyCollision(true);
    Malha->SetAngularDamping(1.5f);             // um braço não rola como um cano
    Malha->BodyInstance.bUseCCD = true;         // voa a mais de 10 m/s: não atravessa a laje
    // Nasce encostada no corpo que cai: sem limite, a física a cospe longe.
    Malha->BodyInstance.SetMaxDepenetrationVelocity(200.f);
    Malha->SetCanEverAffectNavigation(false);
    Malha->bReceivesDecals = false;
    Malha->LightingChannels.bChannel1 = true;   // a luz dos lutadores: a parte não escurece ao sair do corpo

    Pingo = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Pingo"));
    Pingo->SetupAttachment(Malha);
}

void APDSParteArrancada::BeginPlay()
{
    Super::BeginPlay();
    Malha->OnComponentHit.AddDynamic(this, &APDSParteArrancada::QuandoBater);
    UPDSInstanciaDoJogo::EscalarEfeito(Pingo);
}

void APDSParteArrancada::CopiarPele(UStaticMeshComponent& Para, const USkeletalMeshComponent& Corpo)
{
    const TArray<FName> Nomes = Corpo.GetMaterialSlotNames();
    for (int32 i = 0; i < Nomes.Num(); ++i)
    {
        if (Para.GetMaterialIndex(Nomes[i]) != INDEX_NONE)
        {
            Para.SetMaterialByName(Nomes[i], Corpo.GetMaterial(i));
        }
    }
}

void APDSParteArrancada::Vestir(const USkeletalMeshComponent& Corpo, FName Osso, const TArray<UStaticMeshComponent*>& Pecas)
{
    CopiarPele(*Malha, Corpo);
    const USkeletalMesh* Modelo = Corpo.GetSkeletalMeshAsset();
    if (!Modelo)
    {
        return;
    }
    const FReferenceSkeleton& Esqueleto = Modelo->GetRefSkeleton();
    const int32 Cortado = Esqueleto.FindBoneIndex(Osso);
    for (const UStaticMeshComponent* Peca : Pecas)
    {
        // A parte tem a forma da pose de referência: a peça vai para onde o osso dela está nessa pose.
        FTransform Lugar = Peca->GetRelativeTransform();
        const FName Preso = Peca->GetAttachSocketName();
        const FName DoOsso = Corpo.GetSocketBoneName(Preso);
        if (Preso != DoOsso)
        {
            Lugar *= Corpo.GetSocketTransform(Preso, RTS_ParentBoneSpace);
        }
        for (int32 i = Esqueleto.FindBoneIndex(DoOsso); i != INDEX_NONE && i != Cortado; i = Esqueleto.GetParentIndex(i))
        {
            Lugar *= Esqueleto.GetRefBonePose()[i];
        }
        UStaticMeshComponent* Levada = NewObject<UStaticMeshComponent>(this);
        Levada->SetStaticMesh(Peca->GetStaticMesh());
        for (int32 i = 0; i < Peca->GetNumMaterials(); ++i)
        {
            Levada->SetMaterial(i, Peca->GetMaterial(i));
        }
        Levada->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Levada->bReceivesDecals = false;
        Levada->SetupAttachment(Malha);
        Levada->SetRelativeTransform(Lugar);
        Levada->RegisterComponent();
    }
}

void APDSParteArrancada::QuandoBater(UPrimitiveComponent* /*Peca*/, AActor* /*Outro*/, UPrimitiveComponent* /*OutraPeca*/, FVector Impulso,
                                     const FHitResult& Batida)
{
    const float Agora = GetWorld()->GetTimeSeconds();
    if (Batidas >= BatidasQueMancham || (Batidas > 0 && Agora - UltimaBatida < EntreBatidas)
        || Impulso.Size() < VelocidadeQueConta * Malha->GetMass())
    {
        return;
    }
    ++Batidas;
    UltimaBatida = Agora;
    Pingo->Deactivate();
    if (SomDaBatida)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDaBatida, Batida.ImpactPoint);
    }
    if (MaterialDaMancha)
    {
        UPDSComponenteSangue::PintarChao(*this, *MaterialDaMancha, Malha->Bounds.Origin, TamanhoDaMancha / Batidas, FVector::ZeroVector, 0.1f);
    }
}

void APDSParteArrancada::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (Fundura <= 0.f)
    {
        const float Resta = GetLifeSpan();      // zero: sem hora para sumir
        if (Resta <= 0.f || Resta > TempoAfundando)
        {
            return;
        }
        Fundura = 2.f * Malha->Bounds.BoxExtent.Z + 5.f;
        SetActorTickInterval(0.f);
        Malha->SetSimulatePhysics(false);
        Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        return;
    }
    AddActorWorldOffset(FVector(0.f, 0.f, -Fundura * DeltaTime / TempoAfundando));
}

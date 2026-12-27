// PUNHOS DE SHAOLIN — o cenário que se mexe durante a luta. Ver PDSCenarioVivo.h.
#include "PDSCenarioVivo.h"

#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "PDSArmadilhaDoCenario.h"
#include "PDSDiretorDaFase.h"
#include "PDSSubsistemaLuta.h"
#include "Engine/World.h"
#include "Sound/SoundBase.h"

namespace
{
constexpr float TremorDaBarreira = 0.5f;
constexpr float TremorDaPeca = 0.8f;

void Tremer(const AActor& De, float Forca)
{
    if (UPDSSubsistemaLuta* Luta = De.GetWorld() ? De.GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->TremerATela(Forca);
    }
}
} // namespace

APDSBarreira::APDSBarreira()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(RootComponent);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Malha->SetVisibility(false);
    LuzDoFogo = CreateDefaultSubobject<UPointLightComponent>(TEXT("LuzDoFogo"));
    LuzDoFogo->SetupAttachment(RootComponent);
    LuzDoFogo->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
    LuzDoFogo->SetIntensityUnits(ELightUnits::Lumens);
    LuzDoFogo->SetIntensity(0.f);
    LuzDoFogo->SetAttenuationRadius(1100.f);
    LuzDoFogo->SetLightColor(FLinearColor(1.f, 0.46f, 0.16f));
    LuzDoFogo->SetCastShadows(false);
}

void APDSBarreira::Subir()
{
    if (bSubindo || bDescendo)
    {
        return;
    }
    bSubindo = true;
    Por();
    Malha->SetVisibility(true);
    if (AlturaDaQueda <= 0.f)
    {
        Assentar();
    }
}

void APDSBarreira::Assentar()
{
    Tremer(*this, TremorDaBarreira);
    if (EfeitoAoSubir)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoAoSubir, GetActorLocation(), GetActorRotation());
    }
    if (SomAoSubir)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomAoSubir, GetActorLocation());
    }
    LuzDoFogo->SetIntensity(LumensDoFogo);
}

void APDSBarreira::Descer()
{
    bDescendo = true;
    LuzDoFogo->SetIntensity(0.f);
}

void APDSBarreira::Por()
{
    if (AlturaDaQueda > 0.f && !bDescendo)
    {
        Malha->SetRelativeLocation(FVector(0.f, 0.f, AlturaDaQueda * (1.f - Quanto * Quanto)));
        return;
    }
    Malha->SetRelativeLocation(FVector(0.f, 0.f, -Altura * (1.f - FMath::InterpEaseOut(0.f, 1.f, Quanto, 3.f))));
}

void APDSBarreira::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bDescendo)
    {
        Quanto -= DeltaSeconds / Segundos;
        if (Quanto <= 0.f)
        {
            Destroy();
            return;
        }
        Por();
    }
    else if (bSubindo && Quanto < 1.f)
    {
        Quanto = FMath::Min(1.f, Quanto + DeltaSeconds / Segundos);
        Por();
        if (Quanto >= 1.f && AlturaDaQueda > 0.f)
        {
            Assentar();
        }
    }
}

APDSSomDoCaminho::APDSSomDoCaminho()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
}

void APDSSomDoCaminho::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Tempo < 0.f)
    {
        const APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this);
        if (!Diretor || Diretor->GetAvancoDoGrupo() < Distancia || Diretor->EstaTrancada())
        {
            return;
        }
        Tempo = 0.f;
        UPDSSubsistemaLuta::LegendarPor(this, Legenda, GetActorLocation());
    }
    else
    {
        Tempo += DeltaSeconds;
    }
    while (Tocados < Toques.Num() && Tempo >= Toques[Tocados])
    {
        if (Som)
        {
            UGameplayStatics::PlaySoundAtLocation(this, Som, GetActorLocation(), 1.f, Tons.IsValidIndex(Tocados) ? Tons[Tocados] : 1.f);
        }
        ++Tocados;
    }
    if (Tocados >= Toques.Num())
    {
        SetActorTickEnabled(false);
    }
}

APDSPecaQueCai::APDSPecaQueCai()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(RootComponent);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APDSPecaQueCai::Cair()
{
    if (bCaindo || bCaiu)
    {
        return;
    }
    bCaindo = true;
    DePe = Malha->GetRelativeRotation().Quaternion();
    EscalaDePe = Malha->GetRelativeScale3D();
    SetActorTickEnabled(true);
}

void APDSPecaQueCai::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Tempo += DeltaSeconds;
    if (Tempo < Espera)
    {
        return;
    }
    const float Quanto = FMath::Clamp((Tempo - Espera) / Segundos, 0.f, 1.f);
    // Começa devagar e cai cada vez mais depressa.
    Malha->SetRelativeRotation(FQuat::Slerp(DePe, DePe * Tombo.Quaternion(), Quanto * Quanto));
    Malha->SetRelativeScale3D(EscalaDePe * FVector(1.f, 1.f, FMath::Lerp(1.f, AlturaQueSobra, Quanto * Quanto)));
    if (Quanto < 1.f)
    {
        return;
    }
    bCaindo = false;
    bCaiu = true;
    SetActorTickEnabled(false);
    Tremer(*this, TremorDaPeca);
    if (EfeitoAoBater)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoAoBater, GetActorLocation(), GetActorRotation());
    }
    if (SomAoBater)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomAoBater, GetActorLocation());
    }
    for (APDSArmadilhaDoCenario* Armadilha : Acende)
    {
        if (IsValid(Armadilha))
        {
            Armadilha->Acender();
        }
    }
}

// PUNHOS DE SHAOLIN — boneco de treino. Ver PDSBonecoDeTreino.h.
#include "PDSBonecoDeTreino.h"

#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "PDSComponenteCombate.h"
#include "TimerManager.h"
#include "UObject/Class.h"

APDSBonecoDeTreino::APDSBonecoDeTreino()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);

    Combate = CreateDefaultSubobject<UPDSComponenteCombate>(TEXT("Combate"));
    Combate->Lutador = TEXT("sombra");
    Combate->Lado = EPDSLado::Inimigo;
    Combate->VidaMaxima = 100.f;
}

void APDSBonecoDeTreino::BeginPlay()
{
    Super::BeginPlay();
    Combate->AoReceber.AddDynamic(this, &APDSBonecoDeTreino::QuandoReceber);
    Combate->AoMorrer.AddDynamic(this, &APDSBonecoDeTreino::QuandoMorrer);
}

void APDSBonecoDeTreino::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bSempreDefendendo && Combate->GetEstado() == EPDSEstado::Livre)
    {
        Combate->DefinirDefesa(true);
    }
}

void APDSBonecoDeTreino::QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante)
{
    if (!bMostrarDano)
    {
        return;
    }
    const FString NomeDaReacao = StaticEnum<EPDSReacao>()->GetNameStringByValue(static_cast<int64>(Reacao));
    const FString Texto = FString::Printf(TEXT("-%.0f %s (%.0f)"), Dano, *NomeDaReacao, VidaRestante);
    DrawDebugString(GetWorld(), FVector(0.f, 0.f, 120.f), Texto, this, FColor::Yellow, 1.2f, true, 1.4f);
}

void APDSBonecoDeTreino::QuandoMorrer(AActor* Origem)
{
    GetWorldTimerManager().SetTimer(TimerVoltar, this, &APDSBonecoDeTreino::Voltar, FMath::Max(TempoParaVoltar, 0.01f), false);
}

void APDSBonecoDeTreino::Voltar()
{
    Combate->Restaurar();
}

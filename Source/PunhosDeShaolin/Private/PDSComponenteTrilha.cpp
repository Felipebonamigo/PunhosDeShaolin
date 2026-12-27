// PUNHOS DE SHAOLIN — a trilha que acompanha a luta. Ver PDSComponenteTrilha.h.
#include "PDSComponenteTrilha.h"

#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSInimigo.h"
#include "PDSSubsistemaLuta.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

UPDSComponenteTrilha::UPDSComponenteTrilha()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UPDSComponenteTrilha::BeginPlay()
{
    Super::BeginPlay();
    // Todas começam juntas (mudas, menos a base), para ficarem no mesmo compasso.
    USoundBase* Camadas[NumeroDeCamadas] = { Base, Percussao, Tensao, Chefe, Furia };
    for (int32 i = 0; i < NumeroDeCamadas; ++i)
    {
        UAudioComponent* Audio = Camadas[i]
            ? UGameplayStatics::SpawnSound2D(this, Camadas[i], 1.f, 1.f, 0.f, nullptr, false, false) : nullptr;
        if (Audio)
        {
            Audio->SetVolumeMultiplier(0.f);
        }
        Tocando.Add(Audio);
    }
}

void UPDSComponenteTrilha::Calar(bool bCalada)
{
    SetComponentTickEnabled(!bCalada);
    if (bCalada)
    {
        for (UAudioComponent* Audio : Tocando)
        {
            if (Audio)
            {
                Audio->SetVolumeMultiplier(0.f);
            }
        }
    }
}

void UPDSComponenteTrilha::EndPlay(const EEndPlayReason::Type Motivo)
{
    for (UAudioComponent* Audio : Tocando)
    {
        if (Audio)
        {
            Audio->Stop();
        }
    }
    Tocando.Reset();
    Super::EndPlay(Motivo);
}

FSituacaoDaLuta UPDSComponenteTrilha::LerALuta() const
{
    FSituacaoDaLuta S;
    S.Vitoria = bVitoria;
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return S;
    }
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        const UPDSComponenteCombate* Combate = It->FindComponentByClass<UPDSComponenteCombate>();
        if (!Combate || !Combate->EstaVivo())
        {
            continue;
        }
        if (Combate->Lado == EPDSLado::Inimigo)
        {
            // Quem ainda não notou o grupo não é luta.
            const APDSInimigo* Inimigo = Cast<APDSInimigo>(*It);
            S.InimigosVivos += Inimigo && Inimigo->EstaDistraido() ? 0 : 1;
            continue;
        }
        S.AlguemNaFuria = S.AlguemNaFuria || Combate->EstaNaFuria();
        if (Combate->VidaMaxima > 0.f)
        {
            S.MenorVida = FMath::Min(S.MenorVida, Combate->GetVida() / Combate->VidaMaxima);
        }
    }
    if (const UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>())
    {
        S.DesdeOUltimoGolpe = Luta->DesdeOUltimoGolpe();
        const APDSInimigo* OChefe = Luta->GetChefe();
        if (OChefe && OChefe->Combate && OChefe->Combate->EstaVivo())
        {
            S.ChefeNaLuta = true;
            S.ChefeNaFuria = OChefe->EstaNaFuriaDoChefe();
        }
    }
    return S;
}

void UPDSComponenteTrilha::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    AvancarTrilha(Trilha, LerALuta(), DeltaTime);
    for (int32 i = 0; i < Tocando.Num() && i < NumeroDeCamadas; ++i)
    {
        if (Tocando[i])
        {
            Tocando[i]->SetVolumeMultiplier(FMath::Max(0.001f, Trilha.Volume[i]));
        }
    }
}

float UPDSComponenteTrilha::GetVolumeDaCamada(int32 Camada) const
{
    return Camada >= 0 && Camada < NumeroDeCamadas ? Trilha.Volume[Camada] : 0.f;
}

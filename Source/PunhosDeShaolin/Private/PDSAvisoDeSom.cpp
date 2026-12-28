// PUNHOS DE SHAOLIN — o som sorteado de uma animação. Ver PDSAvisoDeSom.h.
#include "PDSAvisoDeSom.h"

#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "PDSSubsistemaLuta.h"
#include "Sound/SoundBase.h"

void UPDSAvisoDeSom::Notify(USkeletalMeshComponent* Malha, UAnimSequenceBase* Animacao, const FAnimNotifyEventReference& Evento)
{
    Super::Notify(Malha, Animacao, Evento);
    const AActor* Dono = Malha ? Malha->GetOwner() : nullptr;
    UWorld* Mundo = Malha ? Malha->GetWorld() : nullptr;
    // No visualizador de animação do editor não há luta para sortear.
    UPDSSubsistemaLuta* Luta = Mundo && Mundo->IsGameWorld() ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    if (!Dono || !Luta)
    {
        return;
    }
    const float NoBando = bPata ? Luta->VolumeDaPataDe(*Dono) : 1.f;
    if (NoBando <= 0.f)
    {
        return;
    }
    if (USoundBase* Som = Luta->SortearSom(Sons))
    {
        UGameplayStatics::PlaySoundAtLocation(Mundo, Som, Dono->GetActorLocation(), Volume * NoBando);
    }
}

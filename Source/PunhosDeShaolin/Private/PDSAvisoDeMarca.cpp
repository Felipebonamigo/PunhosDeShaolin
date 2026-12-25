// PUNHOS DE SHAOLIN — a marca no chão de uma montagem. Ver PDSAvisoDeMarca.h.
#include "PDSAvisoDeMarca.h"

#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "PDSComponenteSangue.h"

namespace
{
// A busca do chão parte da altura do joelho: quem bate num degrau marca o degrau.
constexpr double AlturaDaBusca = 50.0;
} // namespace

void UPDSAvisoDeMarca::Notify(USkeletalMeshComponent* Malha, UAnimSequenceBase* Animacao, const FAnimNotifyEventReference& Evento)
{
    Super::Notify(Malha, Animacao, Evento);
    AActor* Dono = Malha ? Malha->GetOwner() : nullptr;
    const UWorld* Mundo = Malha ? Malha->GetWorld() : nullptr;
    // No visualizador de animação do editor não há chão para marcar.
    if (!Dono || !Material || !Mundo || !Mundo->IsGameWorld())
    {
        return;
    }
    const FVector De = Malha->GetComponentTransform().TransformPosition(Lugar + FVector(0.0, 0.0, AlturaDaBusca));
    UPDSComponenteSangue::PintarChao(*Dono, *Material, De, Tamanho, FVector::ZeroVector, Abre);
}

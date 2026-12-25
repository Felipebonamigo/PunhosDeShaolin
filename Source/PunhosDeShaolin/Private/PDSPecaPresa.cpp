// PUNHOS DE SHAOLIN — a peça presa num osso. Ver PDSPecaPresa.h.
#include "PDSPecaPresa.h"

#include "GameFramework/Actor.h"
#include "PDSComponenteCombate.h"

UPDSPecaPresa::UPDSPecaPresa()
{
    // Só a arma que se arremessa precisa do quadro a quadro (BeginPlay liga).
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = false;
    // Só enfeite: quem bate, apanha e é empurrado é o corpo.
    SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetGenerateOverlapEvents(false);
    SetCanEverAffectNavigation(false);
}

void UPDSPecaPresa::OnRegister()
{
    Super::OnRegister();
    // O registro a prendeu na malha inteira, que é o que o Blueprint sabe dizer: daqui ela passa para o osso.
    if (!Osso.IsNone() && GetAttachParent() && GetAttachSocketName() != Osso)
    {
        AttachToComponent(GetAttachParent(), FAttachmentTransformRules::KeepRelativeTransform, Osso);
    }
}

void UPDSPecaPresa::BeginPlay()
{
    Super::BeginPlay();
    Combate = bSomeArremessada && GetOwner() ? GetOwner()->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    SetComponentTickEnabled(Combate != nullptr);
}

void UPDSPecaPresa::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    SetHiddenInGame(Combate && Combate->EstaComOBastaoNoAr());
}

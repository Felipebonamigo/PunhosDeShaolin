// PUNHOS DE SHAOLIN — a peça presa num osso. Ver PDSPecaPresa.h.
#include "PDSPecaPresa.h"

UPDSPecaPresa::UPDSPecaPresa()
{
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

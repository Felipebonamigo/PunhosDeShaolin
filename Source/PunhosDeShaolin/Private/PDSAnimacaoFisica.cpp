// PUNHOS DE SHAOLIN — as molas que devolvem à pose a parte do corpo que cedeu ao golpe.
#include "PDSAnimacaoFisica.h"

#include "Components/SkeletalMeshComponent.h"
#include "PunhosDeShaolin.h"

void UPDSAnimacaoFisica::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    if (USkeletalMeshComponent* Malha = GetSkeletalMesh())
    {
        // Espera o cálculo da pose, se houver um em curso; se ela está na mistura com a física, continua vazia.
        Malha->GetBoneSpaceTransformsView();
        if (Malha->GetEditableComponentSpaceTransforms().IsEmpty())
        {
            UE_LOG(LogPunhos, Verbose, TEXT("%s: a pose está na mistura com a física; as molas esperam um quadro."), *GetNameSafe(GetOwner()));
            return;
        }
    }
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

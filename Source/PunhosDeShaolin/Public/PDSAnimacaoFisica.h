// PUNHOS DE SHAOLIN — as molas que devolvem à pose a parte do corpo que cedeu ao golpe (ver PDSComponenteCorpo).
#pragma once

#include "CoreMinimal.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "PDSAnimacaoFisica.generated.h"

/**
 * A da engine cria as molas no tique, lendo a pose. Quando um golpe liga a física no meio do quadro (um projétil, por exemplo), esse tique pode
 * cair enquanto a pose está emprestada à mistura com a física, noutra linha de execução, e o vetor está vazio: o jogo cai. A engine se protege
 * disso em UpdateTargetActors, mas não em UpdatePhysicsEngineImp. Aqui, sem pose, as molas esperam o quadro seguinte.
 */
UCLASS()
class PUNHOSDESHAOLIN_API UPDSAnimacaoFisica : public UPhysicalAnimationComponent
{
    GENERATED_BODY()

public:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};

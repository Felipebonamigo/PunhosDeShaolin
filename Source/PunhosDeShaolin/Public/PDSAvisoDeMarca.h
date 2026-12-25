// PUNHOS DE SHAOLIN — marca o chão na hora certa de uma montagem: a rachadura onde a Montanha que Cai bate, por exemplo.
// É efeito, não resultado: não muda a luta. A marca entra na mesma conta das manchas de sangue (quantas cabem e quanto duram).
#pragma once

#include "Animation/AnimNotifies/AnimNotify.h"
#include "CoreMinimal.h"
#include "PDSAvisoDeMarca.generated.h"

class UMaterialInterface;

UCLASS(meta = (DisplayName = "Marca no chão"))
class PUNHOSDESHAOLIN_API UPDSAvisoDeMarca : public UAnimNotify
{
    GENERATED_BODY()

public:
    // O desenho da marca, feito como o das manchas de sangue: a cor do decal traz o sorteio (R) e o tamanho em metros (G).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Marca")
    TObjectPtr<UMaterialInterface> Material;

    // Onde, contado dos pés de quem anima, em cm (o rosto olha para +Y).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Marca")
    FVector Lugar = FVector(0.0, 100.0, 0.0);

    // Do meio até a beira, em cm.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Marca", meta = (ClampMin = "1"))
    float Tamanho = 150.f;

    // Em quantos segundos ela se abre inteira.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Marca", meta = (ClampMin = "0"))
    float Abre = 0.12f;

    virtual void Notify(USkeletalMeshComponent* Malha, UAnimSequenceBase* Animacao, const FAnimNotifyEventReference& Evento) override;
};

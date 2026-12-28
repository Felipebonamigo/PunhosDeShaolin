// PUNHOS DE SHAOLIN — toca um som na hora certa de uma animação, sorteado de uma lista. O aviso de som da Unreal toca sempre
// o mesmo, e um bando de lobos rosnando igual soa como máquina. É efeito, não resultado: não muda a luta.
#pragma once

#include "Animation/AnimNotifies/AnimNotify.h"
#include "CoreMinimal.h"
#include "PDSAvisoDeSom.generated.h"

class USoundBase;

UCLASS(meta = (DisplayName = "Som sorteado"))
class PUNHOSDESHAOLIN_API UPDSAvisoDeSom : public UAnimNotify
{
    GENERATED_BODY()

public:
    // As versões do mesmo som. A mesma não sai duas vezes seguidas, nem entre lutadores diferentes.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Som")
    TArray<TObjectPtr<USoundBase>> Sons;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Som", meta = (ClampMin = "0"))
    float Volume = 1.f;

    // Uma pata no chão: com o bando inteiro correndo, cada uma fica mais baixa e algumas se calam (Nucleo/PDSSom.h).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Som")
    bool bPata = false;

    virtual void Notify(USkeletalMeshComponent* Malha, UAnimSequenceBase* Animacao, const FAnimNotifyEventReference& Evento) override;
};

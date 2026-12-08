// PUNHOS DE SHAOLIN — item no chão: chá (cura) ou pergaminho (chi). Cai de inimigo derrotado; o jogador pega
// passando por cima. As regras (quanto cura, quanto chi, pontos) são do núcleo (Nucleo/PDSFase.h).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSTipos.h"
#include "PDSItem.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoPegarItem, AActor*, Quem);

UCLASS()
class PUNHOSDESHAOLIN_API APDSItem : public AActor
{
    GENERATED_BODY()

public:
    APDSItem();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
    TObjectPtr<USphereComponent> Area;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
    TObjectPtr<UStaticMeshComponent> Malha;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    EPDSItem Tipo = EPDSItem::Cha;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    TObjectPtr<USoundBase> SomDePegar = nullptr;

    // Graus por segundo girando no chão (para chamar o olho).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    float Giro = 90.f;

    UPROPERTY(BlueprintAssignable, Category = "Item")
    FPDSAoPegarItem AoPegar;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UFUNCTION()
    void QuandoEncostar(UPrimitiveComponent* Componente, AActor* Outro, UPrimitiveComponent* OutroComponente,
                        int32 Indice, bool bVarredura, const FHitResult& Batida);

    bool TentarPegar(AActor* Outro);
    bool bPego = false;
};

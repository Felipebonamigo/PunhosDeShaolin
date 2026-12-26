// PUNHOS DE SHAOLIN — a coluna de pedra do Golpe Conjunto: o Shen a ergue do chão e o Long a acende de baixo para cima.
// Só cena: não bate em ninguém nem segura ninguém. Quem acerta é o UPDSSubsistemaLuta, na hora em que ela estoura.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSColunaDoConjunto.generated.h"

class UMaterialInstanceDynamic;
class UStaticMeshComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSColunaDoConjunto : public AActor
{
    GENERATED_BODY()

public:
    APDSColunaDoConjunto();
    virtual void Tick(float DeltaSeconds) override;

    // O zero da malha é o pé da coluna. O material recebe "Fogo", de 0 (pedra fria) a 1 (acesa até o alto).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Conjunto")
    TObjectPtr<UStaticMeshComponent> Malha;

    // Segundos até ela sair inteira do chão.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Conjunto", meta = (ClampMin = "0.01"))
    float Subida = 0.42f;

    // Segundos depois de nascer: quando o fogo começa a subir e quando chega ao alto.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Conjunto", meta = (ClampMin = "0"))
    float FogoDe = 0.22f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Conjunto", meta = (ClampMin = "0"))
    float FogoAte = 0.75f;

protected:
    virtual void BeginPlay() override;

private:
    void Mostrar();

    UPROPERTY(Transient)
    TObjectPtr<UMaterialInstanceDynamic> Material;

    float Idade = 0.f;
    float Altura = 0.f;
};

// PUNHOS DE SHAOLIN — a tempestade da Torre: a chuva em volta da câmera, o céu de nuvens e os clarões, com o trovão depois. Só imagem e som:
// o raio que fere é a armadilha (PDSArmadilhaDoCenario).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSTempestade.generated.h"

class UDirectionalLightComponent;
class UMaterialInstanceDynamic;
class USoundBase;
class UStaticMeshComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSTempestade : public AActor
{
    GENERATED_BODY()

public:
    APDSTempestade();

    // A abóbada das nuvens. O material dela tem o parâmetro Clarao, de 0 a 1.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tempestade")
    TObjectPtr<UStaticMeshComponent> Ceu;

    // O mar de nuvens debaixo da torre, com o mesmo parâmetro.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tempestade")
    TObjectPtr<UStaticMeshComponent> MarDeNuvens;

    // Os panos de chuva, que andam com a câmera.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tempestade")
    TObjectPtr<UStaticMeshComponent> Chuva;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tempestade")
    TObjectPtr<UDirectionalLightComponent> LuzDoClarao;

    // Lux do clarão mais forte.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tempestade")
    float ForcaDoClarao = 9.f;

    // S entre um clarão e outro.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tempestade")
    FVector2D Intervalo = FVector2D(6.0, 14.0);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tempestade")
    TObjectPtr<USoundBase> SomDoTrovao = nullptr;

    // Um clarão agora (o começo da fase mostra a torre com ele).
    UFUNCTION(BlueprintCallable, Category = "Tempestade")
    void Clarear();

    UFUNCTION(BlueprintPure, Category = "Tempestade")
    float GetClarao() const { return Clarao; }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY()
    TArray<TObjectPtr<UMaterialInstanceDynamic>> Nuvens;

    float Clarao = 0.f;
    float Falta = 2.f;          // s para o próximo
    float Desde = 1e6f;         // s desde que o de agora começou
    float Trovao = -1.f;        // s para o trovão dele; negativo, nenhum vem
};

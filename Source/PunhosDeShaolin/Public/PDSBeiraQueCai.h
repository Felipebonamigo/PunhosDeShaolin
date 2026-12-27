// PUNHOS DE SHAOLIN — a beira da arena do Gigante (Nucleo/PDSBeira.h, docs/caminho-vivo.md). Lajes soltas tapam o vão; a cada pisada do chefe
// a de pé mais perto dele treme e cai. Quem cai junto é com o abismo que já está embaixo (PDSArmadilhaDoCenario).
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSBeira.h"
#include "PDSBeiraQueCai.generated.h"

class AStaticMeshActor;
class UNiagaraSystem;
class USoundBase;

UCLASS()
class PUNHOSDESHAOLIN_API APDSBeiraQueCai : public AActor
{
    GENERATED_BODY()

public:
    APDSBeiraQueCai();

    // Na ordem do caminho. São móveis e seguram quem pisa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Beira")
    TArray<TObjectPtr<AStaticMeshActor>> Lajes;

    // O golpe do chefe que derruba a beira.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Beira")
    FName Golpe = TEXT("pisada");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Beira")
    TObjectPtr<UNiagaraSystem> Poeira = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Beira")
    TObjectPtr<USoundBase> SomDeTremer = nullptr;

    UFUNCTION(BlueprintPure, Category = "Beira")
    int32 GetLajesDePe() const { return PDS::Regras::LajesDePe(Beira); }

    UFUNCTION(BlueprintPure, Category = "Beira")
    int32 GetTremendo() const { return Beira.Tremendo; }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    // O golpe do chefe bateu no chão neste quadro? Devolve onde.
    bool Pisou(FVector& Onde);
    void Avisar(int32 Laje);
    void Cair(int32 Laje);

    PDS::Regras::FBeira Beira;
    TArray<FTransform> Lugares;
    TArray<float> CaindoHa;     // s desde que cada uma se soltou; negativo: ainda no lugar
    bool bPeNoChao = false;     // a pisada de agora já foi contada
    bool bMediu = false;
};

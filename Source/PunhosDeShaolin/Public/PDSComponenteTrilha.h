// PUNHOS DE SHAOLIN — a trilha que acompanha a luta. Fica no diretor da fase. As camadas (base, percussão, tensão,
// chefe, Fúria) são gravações do mesmo tamanho tocando juntas em laço; o núcleo (Nucleo/PDSSom.h) diz o volume de
// cada uma pela situação da luta, e aqui só se lê a luta e se aplica.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PDSSom.h"
#include "PDSComponenteTrilha.generated.h"

class UAudioComponent;
class USoundBase;

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSComponenteTrilha : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDSComponenteTrilha();

    // As 5 camadas, na ordem: base, percussão, tensão, chefe, Fúria. Em laço e com "tocar mesmo em silêncio"
    // (Virtualization Mode: Play When Silent), para não saírem de compasso.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trilha")
    TObjectPtr<USoundBase> Base = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trilha")
    TObjectPtr<USoundBase> Percussao = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trilha")
    TObjectPtr<USoundBase> Tensao = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trilha")
    TObjectPtr<USoundBase> Chefe = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trilha")
    TObjectPtr<USoundBase> Furia = nullptr;

    // A fase acabou bem: só a base fica.
    UFUNCTION(BlueprintCallable, Category = "Trilha")
    void TocarVitoria() { bVitoria = true; }

    // A fase que dorme não toca (as camadas ficam mudas, no compasso); a que acorda sobe com a luta.
    void Calar(bool bCalada);

    UFUNCTION(BlueprintPure, Category = "Trilha")
    float GetVolumeDaCamada(int32 Camada) const;

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;

private:
    PDS::Regras::FSituacaoDaLuta LerALuta() const;

    PDS::Regras::FTrilha Trilha;
    bool bVitoria = false;

    UPROPERTY()
    TArray<TObjectPtr<UAudioComponent>> Tocando;
};

// PUNHOS DE SHAOLIN — uma peça rígida presa num osso do corpo: o capuz na cabeça, a faixa na cintura, a ombreira.
// No Blueprint do lutador, ela entra como filha da malha (Mesh) e diz o osso; o lugar e o giro são em relação a ele.
// Existe porque o Python do editor, que monta os Blueprints, não alcança o "Parent Socket" de um componente comum.
#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "PDSPecaPresa.generated.h"

class UPDSComponenteCombate;

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSPecaPresa : public UStaticMeshComponent
{
    GENERATED_BODY()

public:
    UPDSPecaPresa();

    // O osso (ou soquete) da malha que carrega a peça. Vazio: fica presa na malha inteira.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça")
    FName Osso = NAME_None;

    // Some enquanto o dono tem o bastão no ar (Bastão Eco): a peça da mão e a que voa são a mesma.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça")
    bool bSomeArremessada = false;

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
    virtual void OnRegister() override;
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UPDSComponenteCombate> Combate;
};

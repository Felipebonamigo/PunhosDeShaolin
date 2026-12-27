// PUNHOS DE SHAOLIN — as telas da luta (a barra do chefe; depois vida, chi e avisos). Os até 4 jogadores dividem a mesma
// tela: elas nascem uma vez só, com o primeiro jogador deste aparelho. Quais são, quem diz é o Blueprint filho
// (BP_HudDaLuta), que o modo de jogo escolhe.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Templates/SubclassOf.h"
#include "PDSHudDaLuta.generated.h"

class UUserWidget;

UCLASS()
class PUNHOSDESHAOLIN_API APDSHudDaLuta : public AHUD
{
    GENERATED_BODY()

public:
    // Na ordem em que entram: a última fica por cima.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Interface")
    TArray<TSubclassOf<UUserWidget>> Telas;

    // Outra fase assumiu sem carregar mapa (PC-100): as telas nascem de novo, ligadas ao diretor dela.
    void Refazer();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TArray<TObjectPtr<UUserWidget>> Abertas;
};

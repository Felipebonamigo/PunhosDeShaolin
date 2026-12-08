// PUNHOS DE SHAOLIN — o modo de jogo das fases: põe em campo o monge que cada jogador escolheu no menu.
//
// No Blueprint filho (BP_ModoDeLuta) a tabela Monges liga o id da escolha ao Blueprint do monge
// (long → BP_Long, shen → BP_Shen). Sem instância do jogo (mapa aberto direto no editor) ou sem escolha,
// nasce o DefaultPawnClass de sempre.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PDSModoDeLuta.generated.h"

class APDSLutador;

UCLASS()
class PUNHOSDESHAOLIN_API APDSModoDeLuta : public AGameModeBase
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Luta")
    TMap<FName, TSubclassOf<APDSLutador>> Monges;

    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* Controle) override;
};

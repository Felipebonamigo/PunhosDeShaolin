// PUNHOS DE SHAOLIN — o modo de jogo das fases: até 4 jogadores na mesma tela, cada um com o monge que escolheu.
//
// No começo da fase cria os 4 jogadores locais (sem tela dividida: a câmera é uma só, a do diretor). Só ganha
// lutador quem entrou na escolha; os outros entram no meio da fase com Start. No Blueprint filho (BP_ModoDeLuta) a
// tabela Monges liga o id da escolha ao Blueprint do monge (long → BP_Long, shen → BP_Shen). Sem instância do jogo
// (mapa aberto direto no editor), só o jogador 1, com o DefaultPawnClass de sempre.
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
    APDSModoDeLuta();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Luta")
    TMap<FName, TSubclassOf<APDSLutador>> Monges;

    // Entra no meio da fase (0 a 3). Falso se já está dentro ou não tem com o que jogar.
    UFUNCTION(BlueprintCallable, Category = "Luta")
    bool EntrarNaLuta(int32 Jogador);

    virtual void StartPlay() override;
    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* Controle) override;
    virtual bool PlayerCanRestart_Implementation(APlayerController* Jogador) override;
};

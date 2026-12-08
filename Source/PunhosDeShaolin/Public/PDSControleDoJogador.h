// PUNHOS DE SHAOLIN — o controle de cada jogador, até 4 na mesma tela.
//
// Os 4 controles existem desde o começo da fase, com ou sem lutador. Quem está fora entra no meio da fase
// apertando Start no próprio controle (AcaoEntrar, no MapaDeQuemEstaFora). Todos olham pela mesma câmera, a do
// diretor da fase.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PDSControleDoJogador.generated.h"

class UInputAction;
class UInputMappingContext;

UCLASS()
class PUNHOSDESHAOLIN_API APDSControleDoJogador : public APlayerController
{
    GENERATED_BODY()

public:
    // Mapa com só o Start do controle (e o Enter do teclado): ligado enquanto o jogador não tem lutador.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputMappingContext> MapaDeQuemEstaFora;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoEntrar;

    // 0 a 3.
    UFUNCTION(BlueprintPure, Category = "Controles")
    int32 GetIndiceDoJogador() const;

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void OnPossess(APawn* Peao) override;
    virtual void OnUnPossess() override;

private:
    void ApertouEntrar();
    void LigarMapaDeQuemEstaFora(bool bLigar);
};

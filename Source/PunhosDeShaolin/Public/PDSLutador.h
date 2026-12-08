// PUNHOS DE SHAOLIN — o lutador do jogador: anda, bate, defende. A câmera é a do gênero: alta, de lado, guiada,
// sem o jogador girar. O combate mora no UPDSComponenteCombate.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PDSLutador.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class UPDSComponenteCombate;
class USpringArmComponent;
struct FInputActionValue;

UCLASS()
class PUNHOSDESHAOLIN_API APDSLutador : public ACharacter
{
    GENERATED_BODY()

public:
    APDSLutador();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteCombate> Combate;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Câmera")
    TObjectPtr<USpringArmComponent> BracoDaCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Câmera")
    TObjectPtr<UCameraComponent> Camera;

    // ── Controles (assets de Enhanced Input criados no editor, em Content/PunhosDeShaolin/Entrada/) ──
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputMappingContext> MapaDeControles;

    // Valor 2D (analógico esquerdo, WASD).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoMover;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoSoco;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoChute;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoEspecial;

    // Segurar para defender.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoDefender;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoPular;

    // Agarrar: no tonto finaliza, em quem dá para segurar agarra, no vazio soca. Segurando, arremessa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoAgarrar;

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void Mover(const FInputActionValue& Valor);
    void SoltouMover();
    void ApertouAgarrar();
    void ApertouSoco();
    void ApertouChute();
    void ApertouEspecial();
    void ComecouDefesa();
    void SoltouDefesa();
    void ApertouPulo();
};

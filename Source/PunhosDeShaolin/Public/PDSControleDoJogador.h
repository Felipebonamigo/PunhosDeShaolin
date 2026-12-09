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
struct FInputActionValue;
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

    // A pausa: Start (Esc) pausa; no menu, cima e baixo (valor de um eixo), confirmar e voltar. As quatro ações
    // ficam no mapa dos monges, com "Trigger when Paused" ligado nos assets (senão nada responde com o jogo parado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoPausar;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoNavegarNaPausa;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoConfirmarNaPausa;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoVoltarNaPausa;

    // M no teclado: mudo (UPDSInstanciaDoJogo::AlternarMudo). Também com "Trigger when Paused".
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoMudo;

    // 0 a 3.
    UFUNCTION(BlueprintPure, Category = "Controles")
    int32 GetIndiceDoJogador() const;

    // Os jogadores 2 a 4 nascem depois do Play: o BeginPlay deles roda antes de terem o jogador local, então o mapa
    // de entrar é ligado aqui (quando o jogador local chega).
    virtual void ReceivedPlayer() override;

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void OnPossess(APawn* Peao) override;
    virtual void OnUnPossess() override;

private:
    void ApertouEntrar();
    void ApertouPausar();
    void NavegouNaPausa(const FInputActionValue& Valor);
    void ConfirmouNaPausa();
    void VoltouNaPausa();
    void ApertouMudo();
    class APDSModoDeLuta* GetModo() const;
    void LigarMapaDeQuemEstaFora(bool bLigar);
};

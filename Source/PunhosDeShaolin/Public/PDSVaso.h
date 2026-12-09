// PUNHOS DE SHAOLIN — vaso quebrável do cenário (Nucleo/PDSVasos.h). Posto no nível pelo Blueprint filho
// (BP_Vaso, BP_Urna), com o que guarda: chá, pergaminho, nada ou sorteado na hora. Golpe de monge quebra (a urna
// aguenta mais); golpe de inimigo não. O item cai pelo diretor da fase, com os mesmos Blueprints do item que cai
// de inimigo. Os cacos (Geometry Collection ou Niagara) e o som ficam no Blueprint, no AoQuebrar.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSTipos.h"
#include "PDSVasos.h"
#include "PDSVaso.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoQuebrarVaso, AActor*, Quem);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoTrincarVaso, AActor*, Quem, int32, GolpesQueFaltam);

UCLASS()
class PUNHOSDESHAOLIN_API APDSVaso : public AActor
{
    GENERATED_BODY()

public:
    APDSVaso();

    // Bloqueia quem anda (o monge contorna ou quebra) e recebe a caixa do golpe.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vaso")
    TObjectPtr<UBoxComponent> Corpo;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vaso")
    TObjectPtr<UStaticMeshComponent> Malha;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vaso")
    EPDSConteudoDoVaso Conteudo = EPDSConteudoDoVaso::Sorteado;

    // Golpes para quebrar (1 a 5): o vaso comum é 1, a urna grande 3.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vaso", meta = (ClampMin = "1", ClampMax = "5"))
    int32 Resistencia = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vaso")
    TObjectPtr<USoundBase> SomDeQuebrar = nullptr;

    // Segundos até o ator sumir depois de quebrar (os cacos ficam esse tempo no chão).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vaso")
    float TempoDosCacos = 8.f;

    UPROPERTY(BlueprintAssignable, Category = "Vaso")
    FPDSAoQuebrarVaso AoQuebrar;

    // Golpe que não quebrou (a urna): o Blueprint mostra a trinca.
    UPROPERTY(BlueprintAssignable, Category = "Vaso")
    FPDSAoTrincarVaso AoTrincar;

    // Um golpe no vaso. Devolve verdadeiro se contou (golpe de monge num vaso inteiro).
    UFUNCTION(BlueprintCallable, Category = "Vaso")
    bool Acertar(AActor* Quem, bool bDoJogador);

    UFUNCTION(BlueprintPure, Category = "Vaso")
    bool EstaQuebrado() const { return Estado.Quebrado; }

protected:
    virtual void BeginPlay() override;

private:
    PDS::Regras::FVaso Estado;
};

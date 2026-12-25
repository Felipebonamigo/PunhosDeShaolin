// PUNHOS DE SHAOLIN — o palco do menu (PC-09): a câmera que passeia devagar pelo pátio à noite e, na escolha, chega perto
// dos monges nos pedestais. A luz de quem foi escolhido cresce; a do outro fica baixa; quem o jogador confirma faz a
// saudação. Quem diz o que está escolhido é a UPDSInstanciaDoJogo: a tela do menu não precisa saber que este ator existe.
#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraActor.h"
#include "PDSPalcoDoMenu.generated.h"

class ACharacter;
class ALight;
class UAnimMontage;

UCLASS()
class PUNHOSDESHAOLIN_API APDSPalcoDoMenu : public ACameraActor
{
    GENERATED_BODY()

public:
    APDSPalcoDoMenu();
    virtual void Tick(float DeltaSeconds) override;

    // O ponto do mundo que a câmera olha, entre os dois monges.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    FVector Alvo = FVector::ZeroVector;

    // De onde se olha no menu e na escolha, a partir do Alvo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    FVector DeLonge = FVector(0.f, 760.f, 40.f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    FVector DePerto = FVector(0.f, 430.f, 20.f);

    // No menu a câmera olha para o lado dos monges, e eles vão para a direita da tela: a esquerda é das palavras. Na
    // escolha, eles ficam no meio.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    FVector DeLado = FVector(-170.f, 0.f, 0.f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu", meta = (ClampMin = "0.1"))
    float SegundosAteChegar = 1.6f;

    // O passeio, em cm para cada lado; de perto ele encolhe para um terço.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    FVector Passeio = FVector(95.f, 30.f, 16.f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu", meta = (ClampMin = "1"))
    float VoltaDoPasseio = 34.f;    // s

    // A luz de cada monge, pelo id ("long", "shen"). A intensidade posta no mapa é a de quem está escolhido.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    TMap<FName, TObjectPtr<ALight>> Luzes;

    // Quanto sobra da luz, na escolha, de quem ninguém escolheu; no resto do menu todos ficam no meio-termo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu", meta = (ClampMin = "0", ClampMax = "1"))
    float LuzDoOutro = 0.12f;

    // Os monges do pedestal, o gesto em que cada um espera (em laço) e a saudação de quando alguém o confirma.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    TMap<FName, TObjectPtr<ACharacter>> Monges;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    TMap<FName, TObjectPtr<UAnimMontage>> Esperas;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
    TMap<FName, TObjectPtr<UAnimMontage>> Saudacoes;

    // 0 longe, 1 perto.
    UFUNCTION(BlueprintPure, Category = "Menu")
    float GetPerto() const { return Perto; }

    UFUNCTION(BlueprintPure, Category = "Menu")
    bool EstaSaudando(FName Monge) const { return Saudando.Contains(Monge); }

protected:
    virtual void BeginPlay() override;

private:
    void Enquadrar();
    void Gesto(FName Monge, bool bSaudar);

    TMap<FName, float> IntensidadeCheia;
    TSet<FName> Saudando;
    float Perto = 0.f;
    float Relogio = 0.f;
};

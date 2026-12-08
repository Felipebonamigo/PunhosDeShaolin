// PUNHOS DE SHAOLIN — boneco de treino: um inimigo que não ataca, mostra o dano que leva e volta à vida.
// Serve para sentir o golpe (PC-03) e ajustar a tabela sem a IA no caminho.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PDSTipos.h"
#include "PDSBonecoDeTreino.generated.h"

class UPDSComponenteCombate;

UCLASS()
class PUNHOSDESHAOLIN_API APDSBonecoDeTreino : public ACharacter
{
    GENERATED_BODY()

public:
    APDSBonecoDeTreino();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combate")
    TObjectPtr<UPDSComponenteCombate> Combate;

    // Segundos até voltar à vida depois de morrer.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Treino", meta = (ClampMin = "0"))
    float TempoParaVoltar = 2.f;

    // Defende sempre (para testar a defesa e o golpe pelas costas).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Treino")
    bool bSempreDefendendo = false;

    // Escreve o dano e a reação sobre o boneco.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Treino")
    bool bMostrarDano = true;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UFUNCTION()
    void QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);

    UFUNCTION()
    void QuandoMorrer(AActor* Origem);

    void Voltar();

    FTimerHandle TimerVoltar;
};

// PUNHOS DE SHAOLIN — boneco de treino: um inimigo sem IA, que mostra o dano que leva e volta à vida.
// Serve para sentir o golpe (PC-03) e ajustar a tabela sem a IA no caminho. Por padrão não ataca; com
// IntervaloDoAtaque, solta um soco lento no monge perto (para treinar a esquiva perfeita dos desafios).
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

    // Segundos entre um soco e outro no monge que está perto (0: não ataca). O soco é o "soco1" do lutador do
    // boneco (o do Sombra: devagar e bem anunciado), para a esquiva perfeita dos desafios.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Treino", meta = (ClampMin = "0"))
    float IntervaloDoAtaque = 0.f;

    // Até onde (cm) o monge precisa estar para o boneco atacar.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Treino", meta = (ClampMin = "0"))
    float AlcanceDoAtaque = 220.f;

    // Levanta sempre tonto, com qualquer vida: o desafio que pede finalizar.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Treino")
    bool bTontoAoLevantar = false;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UFUNCTION()
    void QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);

    UFUNCTION()
    void QuandoMorrer(AActor* Origem);

    void Voltar();
    void TentarAtacar(float DeltaSeconds);

    FTimerHandle TimerVoltar;
    float TempoSemAtacar = 0.f;
};

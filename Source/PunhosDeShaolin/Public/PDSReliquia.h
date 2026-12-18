// PUNHOS DE SHAOLIN — relíquia escondida no mapa (Nucleo/PDSReliquias.h, Data/Reliquias.csv). O PC põe duas em cada
// fase, fora do caminho; o monge que passa por cima guarda para o grupo e o HUD avisa (AoAcharReliquia da instância).
// Já achada num jogo anterior, ela continua no lugar, apagada (bJaAchada), e não conta de novo.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSReliquia.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class USoundBase;

UCLASS()
class PUNHOSDESHAOLIN_API APDSReliquia : public AActor
{
    GENERATED_BODY()

public:
    APDSReliquia();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Relíquia")
    TObjectPtr<USphereComponent> Area;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Relíquia")
    TObjectPtr<UStaticMeshComponent> Malha;

    // A linha de Data/Reliquias.csv.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Relíquia")
    FName Id;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Relíquia")
    TObjectPtr<USoundBase> SomDeAchar = nullptr;

    // Graus por segundo girando (para chamar o olho de quem passa perto).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Relíquia")
    float Giro = 45.f;

    // Já estava guardada quando a fase começou: o Blueprint a deixa apagada (material translúcido, sem brilho).
    UPROPERTY(BlueprintReadOnly, Category = "Relíquia")
    bool bJaAchada = false;

    // Achada agora (nova): o Blueprint toca o brilho antes de ela sumir.
    UFUNCTION(BlueprintImplementableEvent, Category = "Relíquia")
    void AoSerAchada(AActor* Quem);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UFUNCTION()
    void QuandoEncostar(UPrimitiveComponent* Componente, AActor* Outro, UPrimitiveComponent* OutroComponente,
                        int32 Indice, bool bVarredura, const FHitResult& Batida);
    void TentarAchar(AActor* Outro);
    float DesdeQueConferiuDentro = 0.f;     // o tique tenta de novo com quem já está dentro (reviveu em cima)
    bool bSemTabela = false;    // Id fora de Data/Reliquias.csv: fica parada e avisa uma vez
};

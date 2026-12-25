// PUNHOS DE SHAOLIN — uma parte arrancada de um corpo (a cabeça, um braço, uma perna): voa, cai, mancha e some.
//
// Quem a cria é o UPDSComponenteSangue, no lugar do osso que sumiu da malha. Ela veste os materiais do dono (com a
// sujeira de sangue e o queimado dele) e leva o que estava preso naquele osso: o capuz vai com a cabeça, a garra vai com a
// mão. Pinga enquanto voa, mancha o chão nas primeiras batidas e, no fim do tempo dela, afunda em vez de piscar.
// Um Blueprint filho por parte (BP_Parte_*) escolhe a malha, o pingo, a mancha e o som.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSParteArrancada.generated.h"

class UMaterialInterface;
class UNiagaraComponent;
class USkeletalMeshComponent;
class USoundBase;
class UStaticMeshComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSParteArrancada : public AActor
{
    GENERATED_BODY()

public:
    APDSParteArrancada();

    // O zero da malha é a junta do corte, com os eixos do osso (Tools/blender/cortar-corpo.py). A física é dela.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Parte")
    TObjectPtr<UStaticMeshComponent> Malha;

    // O sangue que pinga do corte enquanto ela voa. Para na primeira batida.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Parte")
    TObjectPtr<UNiagaraComponent> Pingo;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parte")
    TObjectPtr<UMaterialInterface> MaterialDaMancha;

    // Meia largura (cm) da mancha de cada batida.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parte")
    float TamanhoDaMancha = 40.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parte")
    TObjectPtr<USoundBase> SomDaBatida;

    // Segundos, no fim da vida dela, em que afunda no chão.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Parte", meta = (ClampMin = "0.1"))
    float TempoAfundando = 1.5f;

    // Põe nela os materiais do corpo (os de mesmo nome) e as peças que estavam presas no osso cortado ou abaixo dele.
    void Vestir(const USkeletalMeshComponent& Corpo, FName Osso, const TArray<UStaticMeshComponent*>& Pecas);

    // Os materiais do corpo (com o sangue e a cor do jogador que já têm) nos encaixes de mesmo nome da peça cortada.
    static void CopiarPele(UStaticMeshComponent& Para, const USkeletalMeshComponent& Corpo);

    virtual void Tick(float DeltaTime) override;

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void QuandoBater(UPrimitiveComponent* Peca, AActor* Outro, UPrimitiveComponent* OutraPeca, FVector Impulso, const FHitResult& Batida);

    int32 Batidas = 0;
    float UltimaBatida = 0.f;
    float Fundura = 0.f;    // quanto afunda (cm); zero: ainda não começou
};

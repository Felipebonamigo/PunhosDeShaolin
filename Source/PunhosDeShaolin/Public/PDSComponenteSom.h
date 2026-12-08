// PUNHOS DE SHAOLIN — o som do golpe em camadas, em quem apanha (impacto, pano, osso, voz) e em quem bate (o
// grito). Quais camadas tocam, o volume e o tom são do núcleo (Nucleo/PDSSom.h); aqui só se escolhe a variação e se
// toca no lugar. As listas ficam no Blueprint do lutador (sons do repositório de arte).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PDSSom.h"
#include "PDSTipos.h"
#include "PDSComponenteSom.generated.h"

class UPDSComponenteCombate;
class USoundBase;

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSComponenteSom : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDSComponenteSom();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> ImpactoDePancada;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> ImpactoDeCorte;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> ImpactoDeFogo;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> Bloqueio;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Corpo")
    TArray<TObjectPtr<USoundBase>> Pano;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Corpo")
    TArray<TObjectPtr<USoundBase>> Osso;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz")
    TArray<TObjectPtr<USoundBase>> VozDeDor;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz")
    TArray<TObjectPtr<USoundBase>> VozDeMorte;

    // O kiai de quem bate.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz")
    TArray<TObjectPtr<USoundBase>> Grito;

    // Tom da voz deste lutador (o Shen um pouco mais grave, o Sombra mais rouco).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz", meta = (ClampMin = "0.5", ClampMax = "2"))
    float TomDaVoz = 1.f;

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);

    UFUNCTION()
    void QuandoIniciarGolpe(FName Golpe, bool bEspecial);

    void Tocar(const TArray<TObjectPtr<USoundBase>>& Lista, PDS::Regras::FSorteioSemRepetir& Sorteio, float Volume, float Tom);

    UPROPERTY()
    TObjectPtr<UPDSComponenteCombate> Combate;

    PDS::Regras::FSorteioSemRepetir SorteioDoImpacto;
    PDS::Regras::FSorteioSemRepetir SorteioDoBloqueio;
    PDS::Regras::FSorteioSemRepetir SorteioDoPano;
    PDS::Regras::FSorteioSemRepetir SorteioDoOsso;
    PDS::Regras::FSorteioSemRepetir SorteioDaDor;
    PDS::Regras::FSorteioSemRepetir SorteioDaMorte;
    PDS::Regras::FSorteioSemRepetir SorteioDoGrito;
    int32 ContadorDeGritos = 0;
};

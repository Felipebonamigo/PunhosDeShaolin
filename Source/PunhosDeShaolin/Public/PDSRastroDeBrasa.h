// PUNHOS DE SHAOLIN — o corredor em chamas que o Sopro do Dragão deixa com a habilidade Rastro de Brasa (PC-97).
//
// As regras (onde a brasa cai, quanto queima, quem é interrompido) são as do núcleo (Nucleo/PDSBrasa.h). Aqui fica o que se vê e
// se ouve, e o encontro com os inimigos. Nasce com o projétil, que informa por onde passa; o corredor fica quando ele explode.
// O Blueprint filho (BP_RastroDeBrasa) escolhe as chamas, a marca no chão e o som.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSBrasa.h"
#include "PDSRastroDeBrasa.generated.h"

class UAudioComponent;
class UDecalComponent;
class UMaterialInterface;
class UNiagaraComponent;
class UNiagaraSystem;
class UPDSComponenteCombate;
class UPointLightComponent;
class USoundBase;

UCLASS()
class PUNHOSDESHAOLIN_API APDSRastroDeBrasa : public AActor
{
    GENERATED_BODY()

public:
    APDSRastroDeBrasa();

    // As chamas de um ponto do corredor, em laço: apagam quando a brasa dele esfria.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Brasa")
    TObjectPtr<UNiagaraSystem> Chamas;

    // A brasa no chão. O material lê na cor do decal: vermelho, o sorteio do desenho; verde, o calor (1 em brasa, 0 cinza).
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Brasa")
    TObjectPtr<UMaterialInterface> MarcaNoChao;

    // Em laço, enquanto o corredor queima.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Brasa")
    TObjectPtr<USoundBase> Som;

    // Uma luz a cada tantos pontos, sem sombra.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Brasa", meta = (ClampMin = "1"))
    int32 PontosPorLuz = 3;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Brasa", meta = (ClampMin = "0"))
    float IntensidadeDaLuz = 9000.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Brasa", meta = (ClampMin = "1"))
    float AlcanceDaLuz = 480.f;

    // O fogo passou por aqui: procura o chão embaixo e deixa cair a brasa do caminho.
    void Passar(const FVector& Onde);

    UFUNCTION(BlueprintPure, Category = "Brasa")
    int32 GetPontosAcesos() const;

    // Este lugar (os pés de alguém) está em chamas?
    UFUNCTION(BlueprintPure, Category = "Brasa")
    bool EstaNoFogo(FVector Pes) const;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    void AcenderPonto(size_t Indice);
    void Mostrar(float DeltaSeconds);
    void QueimarQuemPisa();

    PDS::Regras::FNumerosDaBrasa Numeros;
    PDS::Regras::FRastroDeBrasa Rastro;

    // Um por ponto do núcleo, na mesma ordem. Marca e luz podem faltar.
    UPROPERTY(Transient)
    TArray<TObjectPtr<UNiagaraComponent>> Fogos;
    UPROPERTY(Transient)
    TArray<TObjectPtr<UDecalComponent>> Marcas;
    UPROPERTY(Transient)
    TArray<TObjectPtr<UPointLightComponent>> Luzes;
    UPROPERTY(Transient)
    TObjectPtr<UAudioComponent> Chiado;

    float Relogio = 0.f;
    float ApagadoHa = 0.f;
};

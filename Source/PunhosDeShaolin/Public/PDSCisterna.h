// PUNHOS DE SHAOLIN — a cisterna das quatro comportas (Nucleo/PDSComportas.h, docs/historia-longa.md, seção 9). Quatro rodas de ferro à beira do
// caminho, uma por comporta: no soco do monge, ou com alguém jogado nela, a roda vira a água de duas câmaras. A água do caminho sobe e desce com
// elas, e a grade do fim só desce com tudo vazio.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSComportas.h"
#include "PDSCisterna.generated.h"

class APDSCisterna;
class UBoxComponent;
class UPointLightComponent;
class USoundBase;
class UStaticMeshComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSRodaDaComporta : public AActor
{
    GENERATED_BODY()

public:
    APDSRodaDaComporta();

    // Recebe a caixa do golpe e quem chega voando; não bloqueia quem anda (como o sino).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roda")
    TObjectPtr<UBoxComponent> Corpo;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roda")
    TObjectPtr<UStaticMeshComponent> Malha;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Roda")
    TObjectPtr<UPointLightComponent> Luz;

    // O golpe do monge. O do inimigo não vira.
    void Bater(bool bDoJogador);
    void AcenderDica(bool bAcesa) { bDica = bAcesa; }
    // A água virou mesmo (uma sequência de socos vira uma vez só): a roda gira.
    void Girar();

    int32 Numero = 0;
    TWeakObjectPtr<APDSCisterna> Cisterna;

protected:
    virtual void Tick(float DeltaSeconds) override;

private:
    float Giro = 0.f;           // graus, e para onde vai
    float GiroPedido = 0.f;
    bool bAlguemVoandoDentro = false;
    bool bDica = false;
};

UCLASS()
class PUNHOSDESHAOLIN_API APDSCisterna : public AActor
{
    GENERATED_BODY()

public:
    APDSCisterna();

    // A água do caminho: desce AlturaDaAgua cm, da cheia à vazia.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TObjectPtr<UStaticMeshComponent> Agua;

    // A grade do fim da cisterna, que desce para dentro do chão.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TObjectPtr<UStaticMeshComponent> Grade;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TObjectPtr<UBoxComponent> Barreira;

    // A queda-d'água e a luz de cada câmara, na ordem do caminho: caem enquanto ela está cheia.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TArray<TObjectPtr<UStaticMeshComponent>> Quedas;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TArray<TObjectPtr<UPointLightComponent>> LuzesDasCamaras;

    // Na ordem do caminho.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TArray<TObjectPtr<APDSRodaDaComporta>> Rodas;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cisterna")
    float AlturaDaAgua = 100.f;

    // Cm: a esta distância de uma roda, sem luta trancada, o puzzle começa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cisterna")
    float RaioDeChegada = 700.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TObjectPtr<USoundBase> SomDaRoda = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cisterna")
    TObjectPtr<USoundBase> SomDeAbrir = nullptr;

    void Bateram(int32 Comporta);

    UFUNCTION(BlueprintPure, Category = "Cisterna")
    bool EstaAcordada() const { return Puzzle.Acordado; }

    UFUNCTION(BlueprintPure, Category = "Cisterna")
    bool EstaAberta() const { return Puzzle.Aberto; }

    UFUNCTION(BlueprintPure, Category = "Cisterna")
    bool DaPassagem() const { return Abertura >= 1.f; }

    UFUNCTION(BlueprintPure, Category = "Cisterna")
    bool TevePremio() const { return Puzzle.ComPremio; }

    UFUNCTION(BlueprintPure, Category = "Cisterna")
    bool CamaraCheia(int32 Camara) const;

    UFUNCTION(BlueprintPure, Category = "Cisterna")
    int32 GetFaltam() const { return PDS::Regras::BatidasQueFaltam(Puzzle); }

    UFUNCTION(BlueprintPure, Category = "Cisterna")
    int32 GetComportaDaDica() const { return PDS::Regras::ComportaDaDica(Puzzle); }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    bool ChegouAlguem() const;
    void Mostrar(float DeltaSeconds);

    PDS::Regras::FPuzzleDasComportas Puzzle;
    FVector LugarDaAgua = FVector::ZeroVector;
    FVector LugarDaGrade = FVector::ZeroVector;
    TArray<FVector> TamanhoDasQuedas;
    float Correndo[PDS::Regras::QuantasComportas] = {};     // 1: a queda inteira; 0: seca
    float Abertura = 0.f;
    bool bSorteou = false;
    bool bAbrindo = false;
};

// PUNHOS DE SHAOLIN — o que o cenário faz durante a luta (docs/caminho-vivo.md): o que fecha o caminho à vista e a
// peça que cai com o chefe. Quem manda nos dois é o APDSDiretorDaFase.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSCenarioVivo.generated.h"

class APDSArmadilhaDoCenario;
class UNiagaraSystem;
class UPointLightComponent;
class USoundBase;
class UStaticMeshComponent;

// Sobe do chão (ou cai do alto) quando a arena tranca e desce quando ela abre. Só se vê: quem segura os monges é a arena, e o clã
// atravessa (as raízes são da corrupção que o move).
UCLASS()
class PUNHOSDESHAOLIN_API APDSBarreira : public AActor
{
    GENERATED_BODY()

public:
    APDSBarreira();
    virtual void Tick(float DeltaSeconds) override;

    void Subir();
    // Desce e some.
    void Descer();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Barreira")
    TObjectPtr<UStaticMeshComponent> Malha;

    // Quanto a malha fica embaixo do chão antes de subir (cm).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Barreira", meta = (ClampMin = "1"))
    float Altura = 260.f;

    // Acima de 0, cai desta altura (cm) em vez de subir do chão: a viga em chamas.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Barreira", meta = (ClampMin = "0"))
    float AlturaDaQueda = 0.f;

    // A luz do que arde nela (as labaredas são da malha). 0, não arde.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Barreira", meta = (ClampMin = "0"))
    float LumensDoFogo = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Barreira")
    TObjectPtr<UPointLightComponent> LuzDoFogo;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Barreira", meta = (ClampMin = "0.05"))
    float Segundos = 0.9f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Barreira")
    TObjectPtr<UNiagaraSystem> EfeitoAoSubir;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Barreira")
    TObjectPtr<USoundBase> SomAoSubir;

    UFUNCTION(BlueprintPure, Category = "Barreira")
    bool EstaDePe() const { return bSubindo && Quanto >= 1.f; }

private:
    void Por();
    void Assentar();
    float Quanto = 0.f;
    bool bSubindo = false;
    bool bDescendo = false;
};

// Um som que chega de longe quando o grupo passa de um ponto do caminho (o sino que toca errado). Uma vez por fase.
UCLASS()
class PUNHOSDESHAOLIN_API APDSSomDoCaminho : public AActor
{
    GENERATED_BODY()

public:
    APDSSomDoCaminho();
    virtual void Tick(float DeltaSeconds) override;

    // cm do início da fase.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som do caminho")
    float Distancia = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som do caminho")
    TObjectPtr<USoundBase> Som;

    // Os segundos de cada toque depois do primeiro instante, e o tom de cada um.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som do caminho")
    TArray<float> Toques = { 0.f };

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som do caminho")
    TArray<float> Tons = { 1.f };

    // A legenda de som (Data/LegendasDeSom.csv).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som do caminho")
    FName Legenda;

    UFUNCTION(BlueprintPure, Category = "Som do caminho")
    int32 GetTocados() const { return Tocados; }

private:
    float Tempo = -1.f;
    int32 Tocados = 0;
};

UENUM(BlueprintType)
enum class EPDSQuandoCai : uint8
{
    ChegadaDoChefe,
    FuriaDoChefe,
};

// A tenda (ou outra peça) que tomba com o chefe; o fogo que ela solta passa a ser uma armadilha da arena.
UCLASS()
class PUNHOSDESHAOLIN_API APDSPecaQueCai : public AActor
{
    GENERATED_BODY()

public:
    APDSPecaQueCai();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Peça que cai")
    TObjectPtr<UStaticMeshComponent> Malha;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça que cai")
    EPDSQuandoCai Quando = EPDSQuandoCai::FuriaDoChefe;

    // Para onde tomba, no espaço dela (graus), e quanto demora.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça que cai")
    FRotator Tombo = FRotator(0.f, 0.f, 78.f);

    // Quanto da altura sobra no chão: 1 tomba inteira (poste, árvore); perto de 0, murcha (a lona da tenda).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça que cai", meta = (ClampMin = "0.05", ClampMax = "1"))
    float AlturaQueSobra = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça que cai", meta = (ClampMin = "0.05"))
    float Segundos = 0.7f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça que cai", meta = (ClampMin = "0"))
    float Espera = 0.f;

    // As armadilhas apagadas (bApagada) que se acendem quando ela bate no chão.
    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Peça que cai")
    TArray<TObjectPtr<APDSArmadilhaDoCenario>> Acende;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça que cai")
    TObjectPtr<UNiagaraSystem> EfeitoAoBater;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Peça que cai")
    TObjectPtr<USoundBase> SomAoBater;

    void Cair();

    UFUNCTION(BlueprintPure, Category = "Peça que cai")
    bool Caiu() const { return bCaiu; }

private:
    FQuat DePe = FQuat::Identity;
    FVector EscalaDePe = FVector::OneVector;
    float Tempo = 0.f;
    bool bCaindo = false;
    bool bCaiu = false;
};

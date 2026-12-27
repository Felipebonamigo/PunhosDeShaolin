// PUNHOS DE SHAOLIN — o portão dos três sinos (Nucleo/PDSSinos.h, docs/historia-longa.md, seção 9). O portão repete a
// melodia; os sinos tocam no soco do monge ou com alguém jogado neles. Enquanto se resolve, o lugar seguinte carrega em
// segundo plano: o portão só se abre com ele pronto, e por isso ninguém vê carregamento.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSSinos.h"
#include "PDSPortaoDosSinos.generated.h"

class APDSDiretorDaFase;
class APDSPortaoDosSinos;
class UBoxComponent;
class ULevelStreamingDynamic;
class UPointLightComponent;
class USoundBase;
class UStaticMeshComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSSinoDoPortao : public AActor
{
    GENERATED_BODY()

public:
    APDSSinoDoPortao();

    // Recebe a caixa do golpe e quem chega voando; não bloqueia quem anda (como o vaso).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sino")
    TObjectPtr<UBoxComponent> Corpo;

    // O sino: balança em volta deste ponto (o gancho).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sino")
    TObjectPtr<UStaticMeshComponent> Malha;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sino")
    TObjectPtr<UPointLightComponent> Luz;

    // 0 grave, 1 médio, 2 agudo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino", meta = (ClampMin = "0", ClampMax = "2"))
    int32 Nota = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino")
    TObjectPtr<USoundBase> Som = nullptr;

    // O golpe do monge. O do inimigo não toca.
    void Bater(bool bDoJogador);
    void AcenderDica(bool bAcesa) { bDica = bAcesa; }

    // O som de cada nota, igual no sino e no portão.
    static float TomDaNota(int32 Nota);

    TWeakObjectPtr<APDSPortaoDosSinos> Portao;

protected:
    virtual void Tick(float DeltaSeconds) override;

private:
    void Tocar();

    float DesdeOToque = 1e9f;
    bool bAlguemVoandoDentro = false;
    bool bDica = false;
};

UCLASS()
class PUNHOSDESHAOLIN_API APDSPortaoDosSinos : public AActor
{
    GENERATED_BODY()

public:
    APDSPortaoDosSinos();

    // As folhas descem para dentro do chão: aberta em pé, a do lado da câmera tapava o grupo.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portão")
    TObjectPtr<UStaticMeshComponent> FolhaEsquerda;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portão")
    TObjectPtr<UStaticMeshComponent> FolhaDireita;

    // Fecha a passagem inteira até o portão abrir.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portão")
    TObjectPtr<UBoxComponent> Barreira;

    // Os três sinos pequenos do portão, do grave ao agudo, com a luz que acende em cada nota.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portão")
    TArray<TObjectPtr<UStaticMeshComponent>> SinosDoPortao;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portão")
    TArray<TObjectPtr<UPointLightComponent>> LuzesDoPortao;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    TArray<TObjectPtr<APDSSinoDoPortao>> Sinos;

    // Cm: a esta distância, sem inimigo de pé, o puzzle começa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    float RaioDeChegada = 1300.f;

    // O mapa do lugar seguinte.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    TSoftObjectPtr<UWorld> LugarSeguinte;

    // Onde fica o zero dele, contado do zero do mapa deste portão (que também pode ter entrado deslocado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    FTransform OndeFicaOLugar;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    TObjectPtr<USoundBase> SomDoSino = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    TObjectPtr<USoundBase> SomDeAbrir = nullptr;

    // Quem vem quando se erra, e quantas vezes no máximo.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    FName QuemVemNoErro = TEXT("sombra");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Portão")
    int32 VezesQueVem = 2;

    void Bateram(int32 Nota);

    UFUNCTION(BlueprintPure, Category = "Portão")
    bool EstaAcordado() const { return Puzzle.Acordado; }

    // Resolvido (ou vencido pelo tempo); as folhas ainda podem estar descendo.
    UFUNCTION(BlueprintPure, Category = "Portão")
    bool EstaAberto() const { return Puzzle.Aberto; }

    UFUNCTION(BlueprintPure, Category = "Portão")
    bool DaPassagem() const { return Abertura >= 1.f; }

    UFUNCTION(BlueprintPure, Category = "Portão")
    bool TevePremio() const { return Puzzle.ComPremio; }

    UFUNCTION(BlueprintPure, Category = "Portão")
    int32 GetPasso() const { return Puzzle.Passo; }

    UFUNCTION(BlueprintPure, Category = "Portão")
    int32 GetErros() const { return Puzzle.Erros; }

    UFUNCTION(BlueprintPure, Category = "Portão")
    int32 GetSinoDaDica() const { return PDS::Regras::SinoDaDica(Puzzle); }

    // Carregado e à vista. Sem lugar seguinte, sempre pronto.
    UFUNCTION(BlueprintPure, Category = "Portão")
    bool LugarSeguintePronto() const;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    bool ChegouAlguem() const;
    void Acordar();
    void TocarNota(int32 Nota);
    void Abrir(float DeltaSeconds);
    APDSDiretorDaFase* AcharDiretor() const;

    PDS::Regras::FPuzzleDosSinos Puzzle;

    UPROPERTY(Transient)
    TObjectPtr<ULevelStreamingDynamic> Lugar = nullptr;

    float DesdeANota[PDS::Regras::QuantosSinos] = { 1e9f, 1e9f, 1e9f };
    float Abertura = 0.f;       // 0 fechado, 1 aberto
    bool bPediuLugar = false;
    bool bAbrindo = false;
    FVector LugarDaEsquerda = FVector::ZeroVector;
    FVector LugarDaDireita = FVector::ZeroVector;
};

// PUNHOS DE SHAOLIN — o caminho da névoa, o puzzle do Bambuzal (Nucleo/PDSNevoa.h, docs/historia-longa.md, seção 9). Três bocas de trilha
// lado a lado, cada uma com a sua lanterna: só a da trilha certa balança contra o vento. Entrar numa errada devolve o grupo.
// O X do ator é o rumo do caminho; as bocas ficam no plano dele.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSNevoa.h"
#include "PDSCaminhoDaNevoa.generated.h"

class APDSDiretorDaFase;
class APDSLutador;
class ULocalFogVolumeComponent;
class UPointLightComponent;
class USoundBase;
class UStaticMeshComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSCaminhoDaNevoa : public AActor
{
    GENERATED_BODY()

public:
    APDSCaminhoDaNevoa();

    // Da esquerda para a direita. O zero de cada lanterna é o gancho: ela balança em volta dele.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Névoa")
    TArray<TObjectPtr<UStaticMeshComponent>> Lanternas;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Névoa")
    TArray<TObjectPtr<UPointLightComponent>> Luzes;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Névoa")
    TArray<TObjectPtr<ULocalFogVolumeComponent>> Nevoas;

    // Cm: a esta distância o puzzle começa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Névoa")
    float RaioDeChegada = 900.f;

    // Cm: a largura de cada boca.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Névoa")
    float LarguraDaBoca = 337.f;

    // Cm para trás das bocas: onde o grupo reaparece depois do erro.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Névoa")
    float Devolve = 620.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Névoa")
    FName QuemVemNoErro = TEXT("loboRaiz");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Névoa")
    TObjectPtr<USoundBase> SomDoErro = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Névoa")
    TObjectPtr<USoundBase> SomDeAbrir = nullptr;

    UFUNCTION(BlueprintPure, Category = "Névoa")
    bool EstaAcordado() const { return Puzzle.Acordado; }

    UFUNCTION(BlueprintPure, Category = "Névoa")
    bool EstaAberto() const { return Puzzle.Aberto; }

    UFUNCTION(BlueprintPure, Category = "Névoa")
    bool TevePremio() const { return Puzzle.ComPremio; }

    UFUNCTION(BlueprintPure, Category = "Névoa")
    int32 GetErros() const { return Puzzle.Erros; }

    UFUNCTION(BlueprintPure, Category = "Névoa")
    int32 GetCerta() const { return Puzzle.Certa; }

    UFUNCTION(BlueprintPure, Category = "Névoa")
    int32 GetTrilhaDaDica() const { return PDS::Regras::TrilhaDaDica(Puzzle); }

protected:
    virtual void Tick(float DeltaSeconds) override;

private:
    void Entrou(int32 Trilha, APDSDiretorDaFase& Diretor);
    void Devolver();
    void Mostrar(float DeltaSeconds);

    PDS::Regras::FPuzzleDaNevoa Puzzle;
    // Onde cada monge estava no quadro anterior, no X do ator: só quem anda pela boca escolhe a trilha.
    TMap<TWeakObjectPtr<APDSLutador>, float> Antes;
    float Densidades[PDS::Regras::TrilhasDaNevoa] = { 1.f, 1.f, 1.f };      // 1 fechada, 0 dissipada
    bool bSorteou = false;
};

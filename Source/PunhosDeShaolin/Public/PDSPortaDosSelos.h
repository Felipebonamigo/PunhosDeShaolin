// PUNHOS DE SHAOLIN — a porta da Torre e os quatro selos dela (Nucleo/PDSSelos.h, docs/historia-longa.md, seção 9). Só um selo fica aceso por
// vez, e cada um quebra com um golpe: fraco, forte, alguém jogado nele e um poder. O golpe errado chama um raio em quem bateu. Do terceiro sai
// uma Sombra para arremessar, e no quarto ninguém fica sem chi.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSSelos.h"
#include "PDSPortaDosSelos.generated.h"

class APDSArmadilhaDoCenario;
class APDSPortaDosSelos;
class UBoxComponent;
class UMaterialInstanceDynamic;
class UNiagaraSystem;
class UPDSComponenteCombate;
class UPointLightComponent;
class USoundBase;
class UStaticMeshComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSSeloDaPorta : public AActor
{
    GENERATED_BODY()

public:
    APDSSeloDaPorta();

    // Recebe a caixa do golpe, o poder e quem chega voando; não bloqueia quem anda (como o sino).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Selo")
    TObjectPtr<UBoxComponent> Corpo;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Selo")
    TObjectPtr<UStaticMeshComponent> Pedra;

    // O aro que acende na vez dele, e o desenho do golpe que ele pede. O material dos dois tem o parâmetro Brilho.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Selo")
    TObjectPtr<UStaticMeshComponent> Aro;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Selo")
    TObjectPtr<UStaticMeshComponent> Desenho;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Selo")
    TObjectPtr<UPointLightComponent> Luz;

    // O golpe do monge que alcançou a pedra. O do inimigo não conta.
    void Bater(PDS::Regras::EGolpeDoSelo Golpe, const UPDSComponenteCombate* QuemBateu);
    void Mostrar(bool bAceso, bool bComDica, bool bInteiro, float DeltaSeconds);

    int32 Numero = 0;
    TWeakObjectPtr<APDSPortaDosSelos> Porta;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> TintaDoAro = nullptr;

    UPROPERTY()
    TObjectPtr<UMaterialInstanceDynamic> TintaDoDesenho = nullptr;

    float Acende = 0.f;         // de 0 a 1
    bool bAlguemVoandoDentro = false;
};

UCLASS()
class PUNHOSDESHAOLIN_API APDSPortaDosSelos : public AActor
{
    GENERATED_BODY()

public:
    APDSPortaDosSelos();

    // Uma laje só, que desce para dentro do chão: folhas abertas ficariam entre a câmera e o grupo.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta")
    TObjectPtr<UStaticMeshComponent> Folha;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta")
    TObjectPtr<UBoxComponent> Barreira;

    // Na ordem em que acendem.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    TArray<TObjectPtr<APDSSeloDaPorta>> Selos;

    // Cm: a esta distância da porta, sem luta trancada, o puzzle começa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    float RaioDeChegada = 800.f;

    // O raio que o golpe errado chama: a armadilha da tempestade, uma vez só, em cima de quem bateu.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    TSubclassOf<APDSArmadilhaDoCenario> ClasseDoRaio;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    TObjectPtr<UNiagaraSystem> EfeitoDaQuebra = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    TObjectPtr<UNiagaraSystem> EfeitoDeQuemSai = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    TObjectPtr<USoundBase> SomDaQuebra = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    TObjectPtr<USoundBase> SomDoErro = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
    TObjectPtr<USoundBase> SomDeAbrir = nullptr;

    void Bateram(int32 Selo, PDS::Regras::EGolpeDoSelo Golpe, const UPDSComponenteCombate* QuemBateu);

    UFUNCTION(BlueprintPure, Category = "Porta")
    bool EstaAcordada() const { return Puzzle.Acordado; }

    UFUNCTION(BlueprintPure, Category = "Porta")
    bool EstaAberta() const { return Puzzle.Aberto; }

    UFUNCTION(BlueprintPure, Category = "Porta")
    bool DaPassagem() const { return Abertura >= 1.f; }

    UFUNCTION(BlueprintPure, Category = "Porta")
    bool TevePremio() const { return Puzzle.ComPremio; }

    UFUNCTION(BlueprintPure, Category = "Porta")
    int32 GetSeloAceso() const { return PDS::Regras::SeloAceso(Puzzle); }

    UFUNCTION(BlueprintPure, Category = "Porta")
    int32 GetErros() const { return Puzzle.Erros; }

    UFUNCTION(BlueprintPure, Category = "Porta")
    bool MostraADica() const { return PDS::Regras::MostraODesenho(Puzzle); }

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    bool ChegouAlguem() const;
    // Há um inimigo de pé a até Raio cm deste ponto?
    bool TemInimigoPerto(const FVector& Onde, float Raio) const;
    void ChamarORaio(const FVector& Onde);
    void AjudarNoPasso(float DeltaSeconds);

    PDS::Regras::FPuzzleDosSelos Puzzle;
    float SemNinguem = 0.f;     // s sem ninguém para arremessar no terceiro selo
    float Abertura = 0.f;
    bool bAbrindo = false;
    FVector LugarDaFolha = FVector::ZeroVector;
};

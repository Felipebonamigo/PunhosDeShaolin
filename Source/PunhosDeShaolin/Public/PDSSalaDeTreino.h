// PUNHOS DE SHAOLIN — a sala de treino: os desafios de combo de cada monge (Data/Desafios.csv, Nucleo/PDSDesafios.h).
//
// Um ator posto no L_Treino. Cada monge que entra ganha um ouvinte nos eventos do combate dele (acerto, golpe
// especial, agarrar, arremessar, esquiva perfeita, finalização), que vira ação do desafio. O desafio de cada monge é
// o primeiro ainda não feito da lista dele; feito, passa ao próximo e fica no progresso.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UObject/Object.h"
#include "PDSDesafios.h"
#include "PDSTipos.h"
#include "PDSSalaDeTreino.generated.h"

class APDSLutador;
class APDSSalaDeTreino;
class UPDSComponenteCombate;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FPDSAoMudarDesafio, int32, Jogador, FText, Nome, FText, Dica, int32, Passos);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FPDSAoPassoDoDesafio, int32, Jogador, int32, Passo, bool, bErrou);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPDSAoDesafioFeito, int32, Jogador, FText, Nome);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPDSAoTodosOsDesafios, int32, Jogador);

// Liga os eventos do combate de um monge à sala (os delegates dinâmicos não dizem quem mandou).
UCLASS()
class PUNHOSDESHAOLIN_API UPDSOuvinteDoTreino : public UObject
{
    GENERATED_BODY()

public:
    void Ligar(APDSSalaDeTreino* NovaSala, UPDSComponenteCombate* NovoCombate, int32 NovoJogador);
    void Desligar();

    int32 Jogador = 0;
    TWeakObjectPtr<APDSSalaDeTreino> Sala;
    TWeakObjectPtr<UPDSComponenteCombate> Combate;

private:
    UFUNCTION()
    void Acertou(AActor* Alvo, float Dano, EPDSReacao Reacao, FVector Local);

    UFUNCTION()
    void IniciouGolpe(FName Golpe, bool bEspecial);

    UFUNCTION()
    void Agarrou(AActor* Preso);

    UFUNCTION()
    void Arremessou(AActor* Preso);

    UFUNCTION()
    void Esquivou(bool bPerfeita);

    UFUNCTION()
    void Finalizou(AActor* Alvo, int32 Pontos);

    void Avisar(const TCHAR* Acao) const;
};

UCLASS()
class PUNHOSDESHAOLIN_API APDSSalaDeTreino : public AActor
{
    GENERATED_BODY()

public:
    APDSSalaDeTreino();

    // O desafio do monge mudou (entrou, fez o anterior ou trocou): nome, dica e quantos passos.
    UPROPERTY(BlueprintAssignable, Category = "Treino")
    FPDSAoMudarDesafio AoMudarDesafio;

    // Passo: quantos já foram (0 = recomeçou). bErrou: recomeçou por ação fora da ordem ou demora.
    UPROPERTY(BlueprintAssignable, Category = "Treino")
    FPDSAoPassoDoDesafio AoPassoDoDesafio;

    UPROPERTY(BlueprintAssignable, Category = "Treino")
    FPDSAoDesafioFeito AoDesafioFeito;

    // Fez o último dos desafios ainda não feitos (só na hora: ao entrar na sala, ver FezTodosOsDesafios).
    UPROPERTY(BlueprintAssignable, Category = "Treino")
    FPDSAoTodosOsDesafios AoTodosOsDesafios;

    // O monge já fez todos os desafios da lista dele (para o selo; ele continua treinando a partir do primeiro).
    UFUNCTION(BlueprintPure, Category = "Treino")
    bool FezTodosOsDesafios(int32 Jogador) const;

    // Os passos do desafio atual do monge (para desenhar os botões).
    UFUNCTION(BlueprintPure, Category = "Treino")
    TArray<FName> GetPassosDoDesafio(int32 Jogador) const;

    UFUNCTION(BlueprintPure, Category = "Treino")
    int32 GetPassoAtual(int32 Jogador) const;

    // De 1 a 0: quanto falta da janela para o próximo passo (0 sem desafio começado).
    UFUNCTION(BlueprintPure, Category = "Treino")
    float GetJanelaQueFalta(int32 Jogador) const;

    // Escolher outro desafio da lista do monge (Delta -1 ou +1), mesmo já feito: para treinar de novo.
    UFUNCTION(BlueprintCallable, Category = "Treino")
    void TrocarDesafio(int32 Jogador, int32 Delta);

    // Do ouvinte: uma ação do monge.
    void AvisarAcao(int32 Jogador, const FString& Acao);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;

private:
    const PDS::Regras::FDesafio* DesafioDe(int32 Jogador) const;
    void EscolherDesafio(int32 Jogador, int32 Indice);
    void LigarMonges();

    // O Golpe Conjunto engole o especial de quem entrou nele: conta como "especial" para os dois.
    UFUNCTION()
    void QuandoGolpeConjunto(AActor* MongeA, AActor* MongeB, bool bSolo, FVector Centro);

    UPROPERTY(Transient)
    TArray<TObjectPtr<UPDSOuvinteDoTreino>> Ouvintes;

    std::vector<PDS::Regras::FDesafio> TodosOsDesafios;
    std::vector<std::vector<PDS::Regras::FDesafio>> DesafiosPorJogador;   // a lista do lutador de cada monge
    std::vector<PDS::Regras::FTreinoDeDesafio> Treinos;
    TArray<int32> IndiceDoDesafio;      // -1: sem desafio (fez todos ou não entrou)
};

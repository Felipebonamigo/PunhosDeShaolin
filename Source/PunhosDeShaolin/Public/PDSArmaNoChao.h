// PUNHOS DE SHAOLIN — arma no chão: bastão, lança, jarro, tocha. Fica posta no cenário (o nível já traz algumas) ou
// cai de inimigo derrotado; o monge pega com o botão de agarrar quando está perto. As regras (usos, dano, alcance,
// arremesso) são do núcleo (Nucleo/PDSArmas.h) e os números de Data/Armas.csv.
// Um Blueprint filho por arma (BP_Arma_Bastao) escolhe a malha e põe o IdDaArma.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSArmaNoChao.generated.h"

class USoundBase;
class USphereComponent;
class UStaticMeshComponent;
class UPDSComponenteCombate;

UCLASS()
class PUNHOSDESHAOLIN_API APDSArmaNoChao : public AActor
{
    GENERATED_BODY()

public:
    APDSArmaNoChao();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Arma")
    TObjectPtr<USphereComponent> Area;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Arma")
    TObjectPtr<UStaticMeshComponent> Malha;

    // Linha de Data/Armas.csv (bastaoDeTreino, lancaQuebrada...).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arma")
    FName IdDaArma = NAME_None;

    // Usos que ainda restam (0 = arma nova, com os usos da tabela). A arma que alguém largou volta gasta.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arma", meta = (ClampMin = "0"))
    int32 Usos = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arma")
    TObjectPtr<USoundBase> SomDePegar = nullptr;

    // A arma mais perto de quem quer pegar, dentro do raio (cm) e sem desnível grande (a do fundo do vão não vem para
    // quem está na beirada); nula se não há.
    static APDSArmaNoChao* MaisPerto(const AActor* Quem, float Raio);

    // Nasceu na luta (largada, caída de inimigo, arremessada), não posta no nível: sem chão embaixo (o abismo) some, e
    // entra no teto das armas caídas (a mais velha some quando passa dele). Quem a faz nascer marca antes do
    // FinishSpawning.
    bool bCaida = false;

    // Entrega a arma a quem pegou e some. Falso se a arma não está na tabela ou já foi pega.
    bool SerPega(UPDSComponenteCombate* Combate);

protected:
    virtual void BeginPlay() override;

private:
    bool bPega = false;
};

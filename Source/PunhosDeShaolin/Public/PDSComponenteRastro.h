// PUNHOS DE SHAOLIN — o que a esquiva deixa ver: o corpo que fica para trás em cada pedaço do passo, a sombra de ouro no
// lugar onde o golpe passou em vão (a esquiva perfeita) e o brilho no monge enquanto vale o contra-ataque. E a Fúria: a
// aura em volta dele, o brilho por cima do corpo e os olhos acesos.
// É efeito, não resultado: escuta o combate e não muda a luta (docs/online-depois.md).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PDSComponenteRastro.generated.h"

class UMaterialInterface;
class UNiagaraComponent;
class UNiagaraSystem;
class UPDSComponenteCombate;
class UPoseableMeshComponent;
class USkeletalMeshComponent;

// Uma cópia parada do corpo. Fica pronta desde o começo e é reaproveitada a cada passo.
USTRUCT()
struct FPDSSombraDoPasso
{
    GENERATED_BODY()

    UPROPERTY()
    TObjectPtr<UPoseableMeshComponent> Corpo;

    float Resta = 0.f;      // s até sumir
    float Dura = 1.f;       // s que ela dura ao todo
    float Forca = 1.f;      // o clarão pedido nas opções (só a de ouro)
};

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSComponenteRastro : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDSComponenteRastro();

    // O material das sombras. No dado da peça vêm a cor do jogador (0 a 3), o quanto a sombra ainda aparece (4) e o ouro (5).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Esquiva")
    TObjectPtr<UMaterialInterface> MaterialDaSombra;

    // O brilho por cima do corpo e do que ele carrega enquanto vale o contra-ataque: a força vem no dado da peça (4).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Esquiva")
    TObjectPtr<UMaterialInterface> MaterialDoContra;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Esquiva", meta = (ClampMin = "0.05"))
    float TempoDaSombra = 0.28f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Esquiva", meta = (ClampMin = "0.05"))
    float TempoDaSombraDeOuro = 0.45f;

    // O nível de detalhe da sombra (1 é a malha inteira): some depressa e ninguém a vê de perto.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Esquiva", meta = (ClampMin = "0"))
    int32 DetalheDaSombra = 3;

    // O brilho da Fúria: a força vem no dado da peça (4), como a do contra-ataque, que espera a vez dele.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fúria")
    TObjectPtr<UMaterialInterface> MaterialDaFuria;

    // O que sobe em volta do monge enquanto ela dura (brasas no Long, pedrinhas e poeira no Shen).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fúria")
    TObjectPtr<UNiagaraSystem> EfeitoDaFuria;

    // A força da Fúria agora, de 0 a 1: acende os olhos (dado 6 da peça).
    UFUNCTION(BlueprintPure, Category = "Fúria")
    float GetForcaDaFuria() const { return Furia; }

    // Quantas sombras aparecem agora.
    UFUNCTION(BlueprintPure, Category = "Esquiva")
    int32 GetSombras() const;

    // A força do brilho do contra-ataque agora, de 0 a 1.
    UFUNCTION(BlueprintPure, Category = "Esquiva")
    float GetBrilho() const { return Brilho; }

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void QuandoEsquivar(bool bPerfeita);

    // Põe no corpo da sombra a malha do monge, com o material dela em todas as partes.
    void Vestir(UPoseableMeshComponent& Corpo) const;

    // Deixa uma sombra no lugar e na pose em que o monge está.
    void Deixar(float Dura, bool bDeOuro);

    // Acende e apaga a aura.
    void AtualizarFuria(float DeltaTime);

    // Passa a força do brilho ao corpo e ao que ele carrega (o bastão).
    void Iluminar() const;

    // Desligada a opção de clarões, o ouro continua lá, mas suave.
    float ForcaDosClaroes() const;

    UPROPERTY()
    TArray<FPDSSombraDoPasso> Sombras;

    UPROPERTY()
    TObjectPtr<USkeletalMeshComponent> Malha;

    UPROPERTY()
    TObjectPtr<UPDSComponenteCombate> Combate;

    UPROPERTY()
    TObjectPtr<UNiagaraComponent> Aura;

    int32 Proxima = 0;          // a sombra que vai ser usada (a mais velha)
    int32 FaltamNoPasso = 0;    // quantas ainda ficam neste passo
    float AteAProxima = 0.f;    // s
    float Brilho = 0.f;
    float Furia = 0.f;
};

// PUNHOS DE SHAOLIN — projétil: Sopro do Dragão, flecha, estrela, caveira.
//
// As regras (dano, derrubar, tempo de vida, não encher chi) são as do núcleo (PDS::Regras::FProjetil). Aqui fica o
// corpo: a esfera que encosta nos lutadores, o movimento reto, o efeito do Niagara, a luz que ilumina o cenário
// enquanto ele voa (com Lumen, o fogo que passa pinta a parede e o chão) e a explosão no impacto.
// Um Blueprint filho por tipo (BP_SoproDoDragao) escolhe o efeito, a luz e o som.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PDSRegras.h"
#include "PDSProjetil.generated.h"

class APDSArmaNoChao;
class UNiagaraComponent;
class UNiagaraSystem;
class UPDSComponenteCombate;
class UPointLightComponent;
class UProjectileMovementComponent;
class USoundBase;
class USphereComponent;

UCLASS()
class PUNHOSDESHAOLIN_API APDSProjetil : public AActor
{
    GENERATED_BODY()

public:
    APDSProjetil();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projétil")
    TObjectPtr<USphereComponent> Esfera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projétil")
    TObjectPtr<UProjectileMovementComponent> Movimento;

    // O efeito em voo (fogo, rastro). O asset vem do Blueprint filho.
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projétil")
    TObjectPtr<UNiagaraComponent> Efeito;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projétil")
    TObjectPtr<UPointLightComponent> Luz;

    // Efeito e som no impacto (acertando alguém ou batendo na parede).
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projétil")
    TObjectPtr<UNiagaraSystem> EfeitoDeImpacto;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projétil")
    TObjectPtr<USoundBase> SomDeDisparo;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projétil")
    TObjectPtr<USoundBase> SomDeImpacto;

    // Intensidade média da luz em voo (a luz tremeluz em volta dela). 0 apaga a luz (flecha, faca, arma jogada).
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projétil", meta = (ClampMin = "0"))
    float IntensidadeDaLuz = 20000.f;

    // Sombra da luz em voo: cara com vários tiros na tela (e no Switch 2); ligar só no poder que pede (PC-04).
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projétil")
    bool bLuzComSombra = false;

    // Tremeluzir da luz: 0 = luz parada; 0,3 = fogo vivo.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projétil", meta = (ClampMin = "0", ClampMax = "1"))
    float Tremeluzir = 0.3f;

    // Chamado por quem dispara, logo depois de criar o ator.
    void Iniciar(const PDS::Regras::FProjetil& InDados, UPDSComponenteCombate* InDono, const FVector& Direcao);

    // Arma arremessada que não quebra: onde o projétil parar, ela volta ao chão com os usos que tinha.
    void DeixarArma(TSubclassOf<APDSArmaNoChao> Classe, FName Id, int32 Usos);

protected:
    virtual void Tick(float DeltaSeconds) override;

private:
    UFUNCTION()
    void QuandoEncostar(UPrimitiveComponent* Componente, AActor* Outro, UPrimitiveComponent* OutroComponente,
        int32 IndiceDoCorpo, bool bDeVarredura, const FHitResult& Varredura);

    UFUNCTION()
    void QuandoParar(const FHitResult& Batida);

    bool TentarAcertar(AActor* Outro);
    void Explodir(const FVector& Local);

    PDS::Regras::FProjetil Dados;
    // Quem já levou nesta ida (projétil que atravessa: cada um uma vez; na volta, de novo).
    TArray<TWeakObjectPtr<AActor>> Acertados;
    void Voltar();
    TWeakObjectPtr<UPDSComponenteCombate> Dono;
    // Qual golpe de quem disparou soltou este tiro: só ele conta como "acertou no golpe" (para emendar).
    int32 GolpeDeOrigem = INDEX_NONE;
    bool bIniciado = false;
    bool bAcabou = false;
    UPROPERTY(Transient)
    TSubclassOf<APDSArmaNoChao> ArmaQueSobra;
    FName IdDaArmaQueSobra = NAME_None;
    int32 UsosDaArmaQueSobra = 0;
    float Relogio = 0.f;
};

// PUNHOS DE SHAOLIN — o som do golpe em camadas, em quem apanha (impacto, pano, osso, voz) e em quem bate (o
// grito). Quais camadas tocam, o volume e o tom são do núcleo (Nucleo/PDSSom.h); aqui só se escolhe a variação e se
// toca no lugar. As listas ficam no Blueprint do lutador (sons do repositório de arte).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PDSSom.h"
#include "PDSTipos.h"
#include "PDSComponenteSom.generated.h"

class UAudioComponent;
class UPDSComponenteCombate;
class USoundBase;
class USoundMix;

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSComponenteSom : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDSComponenteSom();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> ImpactoDePancada;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> ImpactoDeCorte;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> ImpactoDeFogo;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Impacto")
    TArray<TObjectPtr<USoundBase>> Bloqueio;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Corpo")
    TArray<TObjectPtr<USoundBase>> Pano;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Corpo")
    TArray<TObjectPtr<USoundBase>> Osso;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz")
    TArray<TObjectPtr<USoundBase>> VozDeDor;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz")
    TArray<TObjectPtr<USoundBase>> VozDeMorte;

    // O passo da esquiva: o pano estala e o pé raspa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Esquiva")
    TArray<TObjectPtr<USoundBase>> Passo;

    // A esquiva perfeita: o tempo que para, grave.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Esquiva")
    TArray<TObjectPtr<USoundBase>> TempoParando;

    // A Fúria que começa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Fúria")
    TArray<TObjectPtr<USoundBase>> FuriaAcende;

    // O coração do monge enquanto a Fúria dura, em laço.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Fúria")
    TObjectPtr<USoundBase> Coracao;

    // O kiai de quem bate.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz")
    TArray<TObjectPtr<USoundBase>> Grito;

    // O rosnado baixo de quem ronda: no bando, um por vez (Nucleo/PDSSom.h). Vazia, ele ronda calado.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz")
    TArray<TObjectPtr<USoundBase>> VozDeRonda;

    // Tom da voz deste lutador (o Shen um pouco mais grave, o Sombra mais rouco).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Voz", meta = (ClampMin = "0.5", ClampMax = "2"))
    float TomDaVoz = 1.f;

    // O silêncio curto no instante mais forte da finalização: este mix abaixa o ambiente e a música enquanto a câmera lenta
    // dura, e o golpe soa sozinho.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Som|Finalização")
    TObjectPtr<USoundMix> SilencioDaLenta;

    // Um golpe do roteiro da finalização pegou neste lutador: o impacto cheio, o osso e a dor.
    void TocarCorte();

    // Chamado a cada quadro por quem está solto, à espera da vez de bater.
    void Rondar();

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);

    UFUNCTION()
    void QuandoIniciarGolpe(FName Golpe, bool bEspecial);

    UFUNCTION()
    void QuandoCameraLenta(bool bLigada);

    UFUNCTION()
    void QuandoEsquivar(bool bPerfeita);

    UFUNCTION()
    void QuandoMudarFuria(bool bNaFuria);

    void TocarCamadas(const PDS::Regras::FSomDoGolpe& Som);

    // O sorteio sem repetir e o limite por quadro ficam no subsistema da luta (comuns a todos os lutadores).
    void Tocar(const TArray<TObjectPtr<USoundBase>>& Lista, float Volume, float Tom);

    UPROPERTY()
    TObjectPtr<UPDSComponenteCombate> Combate;

    // Bateu ou apanhou: o rosnado da ronda se cala na hora.
    void CalarRonda();

    UPROPERTY()
    TObjectPtr<UAudioComponent> CoracaoBatendo;

    UPROPERTY()
    TObjectPtr<UAudioComponent> Rosnando;

    int32 ContadorDeGritos = 0;
};

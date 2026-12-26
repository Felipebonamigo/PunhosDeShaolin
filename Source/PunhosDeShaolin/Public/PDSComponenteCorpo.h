// PUNHOS DE SHAOLIN — a camada do corpo (Nucleo/PDSCorpo.h): o golpe chega ao alvo e o corpo atingido cede onde
// apanhou. Quanto andar, para onde girar, quanto a física manda e por quanto tempo são do núcleo. Aqui:
//   - o ajuste do golpe vai para o Motion Warping do lutador (alvo `NomeDoAlvo`). A montagem do golpe precisa de
//     uma janela de Motion Warping com esse nome no preparo (Skew Warp, "Ignore Z Axis" ligado). Sem a janela, nada
//     muda: o golpe sai como antes. Na investida, que anda sozinha no ativo e só gira, a janela vai com "Warp
//     Translation" desligado (o alvo fica onde ela está: com a translação ligada, o passo do preparo sumiria);
//   - a reação liga a física por baixo do osso da parte atingida, misturada com a animação, com as molas da
//     animação física puxando de volta para a pose, e se desliga sozinha (as molas saem junto);
//   - o morto cai solto (boneco de pano), menos o monge (renasce), o chefe (tem cena) e quem morre na finalização
//     (a animação em par já termina no chão). O inimigo morto, solto ou não, depois some quando sai da tela, ou se
//     desfaz (ParametroDeSumir) se houver mortos demais na tela: quem decide é o subsistema da luta, com
//     Nucleo/PDSCorpo.h.
// Desligável por lutador (bAjustarGolpe, bReagirComFisica, bBonecoDePanoNaMorte) e por todos, no console:
// `pds.Corpo 0` (para comparar com e sem, no canto bonito).
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "PhysicsEngine/PhysicalAnimationComponent.h"
#include "PDSCorpo.h"
#include "PDSTipos.h"
#include "PDSComponenteCorpo.generated.h"

class ACharacter;
class UMotionWarpingComponent;
class UPDSComponenteCombate;
class USkeletalMeshComponent;

UCLASS(ClassGroup = (Punhos), meta = (BlueprintSpawnableComponent))
class PUNHOSDESHAOLIN_API UPDSComponenteCorpo : public UActorComponent
{
    GENERATED_BODY()

public:
    UPDSComponenteCorpo();

    // ── Ajuste do golpe ──
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Ajuste")
    bool bAjustarGolpe = true;

    // O nome da janela de Motion Warping nas montagens dos golpes.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Ajuste")
    FName NomeDoAlvo = TEXT("Alvo");

    // ── Reação ──
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação")
    bool bReagirComFisica = true;

    // Os ossos de cada parte (os do esqueleto da Epic, que o MetaHuman também usa). A física liga deste osso para
    // baixo na hierarquia: no peito, o tronco de cima, os braços e a cabeça balançam juntos.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação")
    FName OssoDaCabeca = TEXT("neck_01");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação")
    FName OssoDoPeito = TEXT("spine_03");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação")
    FName OssoDaBarriga = TEXT("spine_01");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação")
    FName OssoDaPernaEsquerda = TEXT("thigh_l");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação")
    FName OssoDaPernaDireita = TEXT("thigh_r");

    // Ajuste fino por lutador, por cima do núcleo (o Bruto cede menos, o Sombra mais).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação", meta = (ClampMin = "0", ClampMax = "2"))
    float MultiplicadorDoPeso = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação", meta = (ClampMin = "0", ClampMax = "3"))
    float MultiplicadorDoImpulso = 1.f;

    // As molas que puxam a parte de volta para a pose da animação enquanto ela cede.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Reação")
    FPhysicalAnimationData MolasDaReacao;

    // ── Morte ──
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Morte")
    bool bBonecoDePanoNaMorte = true;

    // Depois de quanto tempo o corpo solto dorme na física, se já tiver parado (senão, espera parar, até o quádruplo
    // disto); volta se algo o empurrar. O morto fica no chão até sair da tela: sem isto, cada um seguiria
    // simulando. A animação do corpo solto já para ao soltar.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Morte", meta = (ClampMin = "1", ClampMax = "30"))
    float SegundosAteAquietar = 5.f;

    // O parâmetro escalar, de 0 a 1, que dissolve os materiais do morto (ver Desfazer), em todas as malhas dele.
    // Vazio (o padrão, enquanto a arte não o tiver): o morto some de uma vez.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Corpo|Morte")
    FName ParametroDeSumir;

    // O corpo já está solto (boneco de pano).
    UFUNCTION(BlueprintPure, Category = "Corpo")
    bool EstaSolto() const { return bSolto; }

    // O morto de uma finalização usando o cenário: cai solto ali, ou fica preso pelo peito onde está (as estacas).
    void SoltarNoLugar(bool bPreso);

    // O morto se desfaz em TempoDeDesfazer (Nucleo/PDSCorpo.h) e some; sem ParametroDeSumir, some já. Quem chama é
    // o subsistema da luta, quando há mortos demais na tela.
    void Desfazer();
    bool EstaSeDesfazendo() const { return bDesfazendo; }

    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    UFUNCTION()
    void QuandoIniciarGolpe(FName Golpe, bool bEspecial);

    UFUNCTION()
    void QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);

    void Ceder(const PDS::Regras::FReacaoDoCorpo& Reacao);
    void PararDeCeder();
    void Soltar(const PDS::Regras::FReacaoDoCorpo& Reacao);
    bool PodeSoltar() const;
    FName OssoDa(PDS::Regras::EParteDoCorpo Parte, bool bPelaDireita) const;
    ACharacter* GetPersonagem() const;
    USkeletalMeshComponent* GetMalha() const;

    UPROPERTY()
    TObjectPtr<UPDSComponenteCombate> Combate;

    UPROPERTY()
    TObjectPtr<UMotionWarpingComponent> Ajuste;

    UPROPERTY()
    TObjectPtr<UPhysicalAnimationComponent> AnimacaoFisica;

    FName OssoCedendo;
    float PesoNoComeco = 0.f;
    float TempoCedendo = 0.f;
    float DuracaoCedendo = 0.f;
    TEnumAsByte<ECollisionEnabled::Type> ColisaoAntes = ECollisionEnabled::QueryOnly;
    bool bSolto = false;
    // O golpe que mata congela os dois; a física do Chaos não sente o CustomTimeDilation e o corpo voaria no meio do
    // congelamento. O corpo solta no primeiro quadro depois dele (o tique espera; nada mais roda nesse meio-tempo).
    bool bSoltarPendente = false;
    PDS::Regras::FReacaoDoCorpo SoltarDepois;
    float TempoSolto = 0.f;
    bool bDesfazendo = false;
    float TempoSeDesfazendo = 0.f;
    bool bAvisouOsso = false;
};

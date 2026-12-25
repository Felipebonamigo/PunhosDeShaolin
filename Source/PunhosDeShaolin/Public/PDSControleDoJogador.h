// PUNHOS DE SHAOLIN — o controle de cada jogador, até 4 na mesma tela.
//
// Os 4 controles existem desde o começo da fase, com ou sem lutador. Quem está fora entra no meio da fase
// apertando Start no próprio controle (AcaoEntrar, no MapaDeQuemEstaFora). Todos olham pela mesma câmera, a do
// diretor da fase.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PDSTipos.h"
#include "PDSVibracao.h"
#include "PDSControleDoJogador.generated.h"

class UInputAction;
struct FInputActionValue;
class UInputMappingContext;
class UPDSComponenteCombate;

UCLASS()
class PUNHOSDESHAOLIN_API APDSControleDoJogador : public APlayerController
{
    GENERATED_BODY()

public:
    // Mapa com só o Start do controle (e o Enter do teclado): ligado enquanto o jogador não tem lutador.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputMappingContext> MapaDeQuemEstaFora;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoEntrar;

    // A pausa: Start (Esc) pausa; no menu, cima e baixo (valor de um eixo), confirmar e voltar. As quatro ações
    // ficam no mapa dos monges, com "Trigger when Paused" ligado nos assets (senão nada responde com o jogo parado).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoPausar;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoNavegarNaPausa;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoConfirmarNaPausa;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Pausa")
    TObjectPtr<UInputAction> AcaoVoltarNaPausa;

    // M no teclado: mudo (UPDSInstanciaDoJogo::AlternarMudo). Também com "Trigger when Paused".
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles")
    TObjectPtr<UInputAction> AcaoMudo;

    // O modo foto (APDSModoDeLuta): mapa ligado só no controle do dono da pausa enquanto a foto está aberta, com
    // prioridade acima do mapa dos monges (os analógicos dele tapam os da pausa). Todas com "Trigger when Paused".
    // Mover: analógico esquerdo (WASD), eixo 2D; Girar: analógico direito (setas), 2D; Subir: gatilho direito
    // menos o esquerdo (E e Q), 1D; Ajustar: direcional esquerda e direita (Z e C), 1D. Cima e baixo do
    // painel, Confirmar (esconder o painel) e Voltar (sair da foto) são as ações da pausa.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Foto")
    TObjectPtr<UInputMappingContext> MapaDaFoto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Foto")
    TObjectPtr<UInputAction> AcaoMoverNaFoto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Foto")
    TObjectPtr<UInputAction> AcaoGirarNaFoto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Foto")
    TObjectPtr<UInputAction> AcaoSubirNaFoto;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Controles|Foto")
    TObjectPtr<UInputAction> AcaoAjustarNaFoto;

    // 0 a 3.
    UFUNCTION(BlueprintPure, Category = "Controles")
    int32 GetIndiceDoJogador() const;

    // Os golpes que vêm pelas costas do meu monge, do mais urgente ao menos (até 3). A interface desenha a marca no
    // chão em volta dele, na cor do jogador.
    UFUNCTION(BlueprintPure, Category = "Controles|Aviso de golpe")
    const TArray<FPDSAvisoDeGolpe>& GetAvisosDeGolpe() const { return AvisosDeGolpe; }

    // Os jogadores 2 a 4 nascem depois do Play: o BeginPlay deles roda antes de terem o jogador local, então o mapa
    // de entrar é ligado aqui (quando o jogador local chega).
    virtual void ReceivedPlayer() override;

    // A pausa cala o controle na hora e o resto do pulso não volta depois (o modo de luta chama).
    void CalarVibracao();

    // A pausa apaga as marcas de golpe pelas costas: o PlayerTick não roda pausado, e a última ficaria acesa na
    // pausa e no modo foto (o modo de luta chama).
    void LimparAvisosDeGolpe() { AvisosDeGolpe.Reset(); }

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
    virtual void OnPossess(APawn* Peao) override;
    virtual void OnUnPossess() override;
    virtual void PlayerTick(float DeltaTime) override;
    virtual void EndPlay(const EEndPlayReason::Type Motivo) override;

private:
    void ApertouEntrar();
    void ApertouPausar();
    void NavegouNaPausa(const FInputActionValue& Valor);
    void ConfirmouNaPausa();
    void VoltouNaPausa();
    void ApertouMudo();
    void MoveuNaFoto(const FInputActionValue& Valor);
    void GirouNaFoto(const FInputActionValue& Valor);
    void SubiuNaFoto(const FInputActionValue& Valor);
    void AjustouNaFoto(const FInputActionValue& Valor);
    class APDSModoDeLuta* GetModo() const;
    void LigarMapaDeQuemEstaFora(bool bLigar);

    // A vibração do controle: o controle sente o próprio monge (Nucleo/PDSVibracao.h).
    PDS::Regras::FVibracao Vibracao;
    TWeakObjectPtr<UPDSComponenteCombate> CombateOuvido;
    uint64 PuxadorForte = 0;        // FDynamicForceFeedbackHandle do motor grande
    uint64 PuxadorFraco = 0;        // e do pequeno
    void OuvirCombate(APawn* Peao);
    void TocarVibracao(PDS::Regras::EVibracao Tipo);
    uint64 MandarMotor(uint64 Puxador, float Forca, bool bGrande);

    TArray<FPDSAvisoDeGolpe> AvisosDeGolpe;
    void OlharAsCostas();
    UFUNCTION()
    void QuandoMeuAcerto(AActor* Alvo, float Dano, EPDSReacao Reacao, FVector Local);
    UFUNCTION()
    void QuandoMeuGolpeRecebido(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante);
    UFUNCTION()
    void QuandoMinhaFinalizacao(AActor* Alvo, int32 Pontos);
    UFUNCTION()
    void QuandoMeuGolpeDaFinalizacao(bool bFinal);
    UFUNCTION()
    void QuandoMeuAgarrao(AActor* Preso);
    UFUNCTION()
    void QuandoMeuArremesso(AActor* Preso);
    UFUNCTION()
    void QuandoMinhaEsquiva(bool bPerfeita);
    UFUNCTION()
    void QuandoMeuAparo(AActor* QuemBateu);
    UFUNCTION()
    void QuandoMinhaFuria(bool bNaFuria);
};

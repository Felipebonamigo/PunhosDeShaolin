// PUNHOS DE SHAOLIN — a tela da luta: o canto de cada jogador, os avisos da fase ("ONDA 2/4", "SIGA", "FASE CONCLUÍDA") e o
// nome da finalização.
// O desenho é do WBP_Luta (filho desta classe, com peças destes nomes). Ela escuta o diretor da fase e nunca decide nada;
// num mapa sem diretor, só os painéis andam.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSTipos.h"
#include "PDSTelaDaLuta.generated.h"

class APDSDiretorDaFase;
class UPDSPainelDoJogador;
class UTextBlock;

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSTelaDaLuta : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidget))
    TObjectPtr<UPDSPainelDoJogador> Painel1;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UPDSPainelDoJogador> Painel2;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UPDSPainelDoJogador> Painel3;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UPDSPainelDoJogador> Painel4;

    // O texto grande no alto da tela: o nome da fase, a onda, o caminho livre, o fim.
    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidget))
    TObjectPtr<UTextBlock> Aviso;

    // A seta com o "SIGA", do lado para onde a fase anda: pulsa entre uma onda e outra.
    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidget))
    TObjectPtr<UWidget> Siga;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidget))
    TObjectPtr<UTextBlock> TextoDoSiga;

    // O nome da finalização, grande e embaixo, por um instante: a peça inteira (com a tinta atrás) e a palavra.
    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UWidget> Finalizacao;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> NomeDaFinalizacao;

    // "+500 ESTILO", subindo de quem jogou alguém no cenário: um por jogador, soltos no painel que cobre a tela.
    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> Estilo1;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> Estilo2;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> Estilo3;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> Estilo4;

    // A fala da história, embaixo: quem fala e o que diz. Aparece andando ou lutando, sem parar o jogo.
    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UWidget> CaixaDaFala;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> QuemEstaFalando;

    UPROPERTY(BlueprintReadOnly, Category = "Luta", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> TextoDaFala;

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UFUNCTION()
    void QuandoOndaComecar(int32 Onda, int32 Total);

    UFUNCTION()
    void QuandoOndaVencida(int32 Onda, int32 Total);

    UFUNCTION()
    void QuandoCaminhoLivre();

    UFUNCTION()
    void QuandoFaseConcluida();

    UFUNCTION()
    void QuandoFimDeJogo();

    UFUNCTION()
    void QuandoAnunciar(FText Texto, EPDSAnuncio Tipo, AActor* Sobre, FVector Onde);

    UFUNCTION()
    void QuandoFala(FName Quem, FText Texto, float Duracao);

    // Tempo do mundo sem a câmera lenta: a queda do último inimigo deixa a luta devagar, e o aviso não.
    double Agora() const;
    void Avisar(const FString& Texto, float Segundos);
    void SubirEstilos(double Hora);

    // Os textos de estilo no ar: em cima de quem, e desde quando.
    struct FEstiloNoAr
    {
        TWeakObjectPtr<AActor> Quem;
        double Desde = -1000.0;
    };
    FEstiloNoAr EstilosNoAr[4];

    TWeakObjectPtr<APDSDiretorDaFase> Diretor;
    double UltimoQuadroEm = 0.0;
    double AvisoEntrouEm = 0.0;
    double AvisoSaiEm = 0.0;
    double FinalizacaoEntrouEm = -1000.0;
    double FalaAte = -1.0;
    bool bDisseAFase = false;
    bool bSeguir = false;
    bool bEstavaParada = false;
};

// PUNHOS DE SHAOLIN — a barra de vida do chefe: larga, embaixo da tela, com o nome. Entra quando o chefe aparece e sai
// quando ele cai. Na entrada, o nome surge grande no meio da tela por 2 s.
//
// O desenho é do WBP_BarraDoChefe (filho desta classe, com peças destes nomes); aqui só entra o que ela mostra. Ela
// escuta o subsistema da luta e nunca decide nada.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSBarraQueEspera.h"
#include "PDSBarraDoChefe.generated.h"

class APDSInimigo;
class UProgressBar;
class UTextBlock;

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSBarraDoChefe : public UUserWidget
{
    GENERATED_BODY()

public:
    // O nome pequeno, a moldura e a vida: entram e saem juntos.
    UPROPERTY(BlueprintReadOnly, Category = "Chefe", meta = (BindWidget))
    TObjectPtr<UWidget> Faixa;

    UPROPERTY(BlueprintReadOnly, Category = "Chefe", meta = (BindWidget))
    TObjectPtr<UTextBlock> Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Chefe", meta = (BindWidget))
    TObjectPtr<UProgressBar> Vida;

    // Atrás da vida: o que a sequência de golpes acabou de tirar. Espera ela acabar e desce.
    UPROPERTY(BlueprintReadOnly, Category = "Chefe", meta = (BindWidget))
    TObjectPtr<UProgressBar> Perdida;

    UPROPERTY(BlueprintReadOnly, Category = "Chefe", meta = (BindWidget))
    TObjectPtr<UTextBlock> NomeGrande;

    // "PROTEGIDO", acima da vida, enquanto só o Golpe Conjunto o derruba. A tela sem esta peça continua valendo.
    UPROPERTY(BlueprintReadOnly, Category = "Chefe", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> Aviso;

    // A cor da vida: na luta, na fúria e com a proteção de pé.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chefe")
    FLinearColor CorDaVida = FLinearColor(0.42f, 0.012f, 0.016f);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chefe")
    FLinearColor CorDaFuria = FLinearColor(0.95f, 0.13f, 0.01f);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chefe")
    FLinearColor CorProtegida = FLinearColor(0.10f, 0.62f, 0.30f);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chefe", meta = (ClampMin = "0"))
    float SegundosDoNomeGrande = 2.f;

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UFUNCTION()
    void QuandoChefeAparecer(APDSInimigo* Novo);

    UFUNCTION()
    void QuandoChefeCair(APDSInimigo* Quem);

    // Tempo do mundo sem a câmera lenta: o golpe final deixa a luta devagar, e a barra não.
    double Agora() const;

    TWeakObjectPtr<APDSInimigo> Chefe;
    double EntrouEm = 0.0;
    double CaiuEm = 0.0;
    double UltimoQuadroEm = 0.0;
    FPDSBarraQueEspera Barra;
    float Opacidade = 0.f;
    bool bNaLuta = false;
};

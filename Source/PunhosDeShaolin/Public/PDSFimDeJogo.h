// PUNHOS DE SHAOLIN — a tela de fim de jogo: quando ninguém mais está de pé nem tem vida, "Tentar de novo" recomeça a
// fase e "Voltar ao menu" sai dela. O desenho é do WBP_FimDeJogo (filho desta classe, com peças destes nomes).
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSFimDeJogo.generated.h"

class APDSDiretorDaFase;
class UButton;
class UTextBlock;

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSFimDeJogo : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Fim de jogo", meta = (BindWidget))
    TObjectPtr<UWidget> Tudo;

    UPROPERTY(BlueprintReadOnly, Category = "Fim de jogo", meta = (BindWidget))
    TObjectPtr<UTextBlock> Titulo;

    UPROPERTY(BlueprintReadOnly, Category = "Fim de jogo", meta = (BindWidget))
    TObjectPtr<UButton> Tentar;

    UPROPERTY(BlueprintReadOnly, Category = "Fim de jogo", meta = (BindWidget))
    TObjectPtr<UTextBlock> TextoDoTentar;

    // Sem estes dois no desenho (antes de haver menu), a tela fica só com o "Tentar de novo".
    UPROPERTY(BlueprintReadOnly, Category = "Fim de jogo", meta = (BindWidgetOptional))
    TObjectPtr<UButton> Menu;

    UPROPERTY(BlueprintReadOnly, Category = "Fim de jogo", meta = (BindWidgetOptional))
    TObjectPtr<UTextBlock> TextoDoMenu;

    // O último monge ainda está caindo quando a luta acaba: a tela espera a queda.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fim de jogo", meta = (ClampMin = "0"))
    float SegundosAteAbrir = 1.5f;

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UFUNCTION()
    void QuandoFimDeJogo();

    UFUNCTION()
    void TentarDeNovo();

    UFUNCTION()
    void VoltarAoMenu();

    void Abrir();
    void DevolverOsControles();

    TWeakObjectPtr<APDSDiretorDaFase> Diretor;
    double AcabouEm = -1.0;
    bool bAberta = false;
};

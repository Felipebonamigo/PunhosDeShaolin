// PUNHOS DE SHAOLIN — o santuário entre as fases: o altar à luz de velas, a experiência do grupo (um caixa só) e uma coluna
// por jogador presente. O desenho é do WBP_Santuario (filho desta classe, com peças destes nomes). Ela escuta o diretor da
// fase; quem decide quando abre, quem seguiu e quando a próxima fase vem é ele.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSTelaDoSantuario.generated.h"

class APDSDiretorDaFase;
class UPDSColunaDoSantuario;
class USoundBase;
class UTextBlock;

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSTelaDoSantuario : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UWidget> Tudo;

    // O mesmo altar com as velas mais fortes, por cima do outro: a chama treme mudando quanto dele aparece.
    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UWidget> Chamas;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Titulo;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Experiencia;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UTextBlock> Tempo;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UPDSColunaDoSantuario> Coluna1;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UPDSColunaDoSantuario> Coluna2;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UPDSColunaDoSantuario> Coluna3;

    UPROPERTY(BlueprintReadOnly, Category = "Santuário", meta = (BindWidget))
    TObjectPtr<UPDSColunaDoSantuario> Coluna4;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Santuário")
    TObjectPtr<USoundBase> SomDePassar;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Santuário")
    TObjectPtr<USoundBase> SomDeEscolher;

    // O gongo da compra.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Santuário")
    TObjectPtr<USoundBase> SomDeComprar;

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UFUNCTION()
    void QuandoAbrir();

    UFUNCTION()
    void QuandoFechar();

    UFUNCTION()
    void QuandoAndar(int32 Jogador, FVector2D Direcao);

    UFUNCTION()
    void QuandoConfirmar(int32 Jogador);

    UFUNCTION()
    void QuandoSeguir(int32 Jogador, bool bSeguiu);

    UFUNCTION()
    void QuandoAvisar(int32 Jogador);

    UPDSColunaDoSantuario* Coluna(int32 Jogador) const;
    void AtualizarColunas();
    void Tocar(USoundBase* Som);

    TWeakObjectPtr<APDSDiretorDaFase> Diretor;
    bool bAberta = false;
    float NaTela = 0.f;
    double UltimoQuadroEm = 0.0;
    // O número que está escrito, correndo até o de verdade.
    float Contando = 0.f;
    float PorSegundo = 1.f;
    int64 Escrito = -1;
    int32 SegundosEscritos = -1;
};

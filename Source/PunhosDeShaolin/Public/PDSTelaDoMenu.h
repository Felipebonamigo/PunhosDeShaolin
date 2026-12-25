// PUNHOS DE SHAOLIN — a tela do menu (PC-09): título, menu, dificuldade, escolha dos monges, opções e vitória. O desenho é
// do WBP_Menu (filho desta classe, com peças destes nomes); as regras são da UPDSInstanciaDoJogo, que na escolha também
// lê as teclas de cada aparelho. Tudo anda pelo controle e pelo teclado, sem depender do mouse.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSTipos.h"
#include "Templates/SubclassOf.h"
#include "PDSTelaDoMenu.generated.h"

class UPanelWidget;
class UPDSInstanciaDoJogo;
class UPDSLinhaDoMenu;
class USoundBase;
class UTextBlock;

UENUM(BlueprintType)
enum class EPDSPaginaDoMenu : uint8
{
    Titulo,
    Principal,
    Dificuldade,
    Escolha,
    Opcoes,
    Apagar,
    Vitoria,
};

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSTelaDoMenu : public UUserWidget
{
    GENERATED_BODY()

public:
    // O lado das palavras: título, subtítulo e linhas. Some na escolha dos monges.
    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UPanelWidget> Lado;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Titulo;

    // Debaixo do título: "Aperte qualquer botão", o recorde, a pergunta.
    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Subtitulo;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UPanelWidget> Linhas;

    // A escolha dos monges: uma vaga por jogador, com o nome, o título e se já confirmou. Ela toma a tela inteira (os
    // monges ficam no meio) e tem o próprio título, no alto.
    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UPanelWidget> Escolha;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> TituloDaEscolha;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Vaga1;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Vaga2;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Vaga3;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Vaga4;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
    TSubclassOf<UPDSLinhaDoMenu> ClasseDaLinha;

    // Entre o último "pronto" e a luta: dá para ver que confirmou, e para desistir.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu", meta = (ClampMin = "0"))
    float EsperaAntesDaLuta = 0.8f;

    // Onde não há linhas nem botões na tela (o título, o Esc e a escolha dos monges), quem toca é ela.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
    TObjectPtr<USoundBase> SomDePassar;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
    TObjectPtr<USoundBase> SomDeConfirmar;

    UFUNCTION(BlueprintPure, Category = "Menu")
    EPDSPaginaDoMenu GetPagina() const { return Pagina; }

protected:
    virtual void NativeOnInitialized() override;
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
    virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
    virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

private:
    UFUNCTION()
    void QuandoMudarEscolha();

    UFUNCTION()
    void QuandoSairDaEscolha();

    UPDSInstanciaDoJogo* Jogo() const;
    void IrPara(EPDSPaginaDoMenu Nova, int32 LinhaComFoco = 0);
    int32 EscreverVagas();
    void Voltar();
    // Qualquer botão no título ou na vitória abre o menu. Falso: não estava em nenhum dos dois.
    bool SairDoTitulo();
    UPDSLinhaDoMenu* NovaLinha(const FString& Nome, TFunction<void()> AoEscolher);
    void NovaOpcao(const FString& Nome, TFunction<FString(const FPDSOpcoes&)> Ler, TFunction<void(FPDSOpcoes&, int32)> Mudar);
    void MontarPrincipal();
    void MontarDificuldade();
    void MontarOpcoes();

    EPDSPaginaDoMenu Pagina = EPDSPaginaDoMenu::Titulo;
    // Um botão só vale para uma página: o que fechou a escolha não volta mais uma no mesmo quadro.
    uint64 QuadroDaTroca = 0;
    float ProntosHa = 0.f;
    int32 Prontos = 0;      // quantos já confirmaram
    // A linha que recebe o foco no próximo quadro (recém-criada, ela ainda não está na tela); -1 é a própria tela.
    int32 FocoPendente = -1;
    bool bFocar = false;
};

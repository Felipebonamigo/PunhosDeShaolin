// PUNHOS DE SHAOLIN — uma linha do menu: um botão com o nome e, nas opções, o valor. Cima e baixo trocam de linha (a
// navegação da própria Unreal); esquerda e direita mudam o valor. O desenho é do WBP_LinhaDoMenu.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PDSLinhaDoMenu.generated.h"

class UButton;
class USoundBase;
class UTextBlock;

UCLASS(Abstract)
class PUNHOSDESHAOLIN_API UPDSLinhaDoMenu : public UUserWidget
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UButton> Botao;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Nome;

    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UTextBlock> Valor;

    // A pincelada atrás do nome: só aparece na linha que tem o foco (o botão da Unreal não mostra quem está com ele).
    UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidget))
    TObjectPtr<UWidget> Marca;

    // Ao chegar nesta linha pelo teclado, pelo controle ou pelo mouse (não quando a página abre). O som de escolher é o do botão.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
    TObjectPtr<USoundBase> SomDePassar;

    // Quem monta a linha diz o que ela faz. Sem AoMudar, esquerda e direita não fazem nada.
    TFunction<void()> AoEscolher;
    TFunction<void(int32 Passo)> AoMudar;

    void Escrever(const FString& NovoNome, const FString& NovoValor = FString());

    // Também é o que o mouse faz ao passar por cima: uma linha acesa só, venha de onde vier.
    UFUNCTION()
    void Focar();

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;
    virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;
    virtual FNavigationReply NativeOnNavigation(const FGeometry& MyGeometry, const FNavigationEvent& InNavigationEvent,
                                                const FNavigationReply& InDefaultReply) override;

private:
    UFUNCTION()
    void QuandoApertar();
};

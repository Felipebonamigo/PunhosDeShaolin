// PUNHOS DE SHAOLIN — uma linha do menu. Ver PDSLinhaDoMenu.h.
#include "PDSLinhaDoMenu.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UPDSLinhaDoMenu::NativeConstruct()
{
    Super::NativeConstruct();
    Botao->OnClicked.AddUniqueDynamic(this, &UPDSLinhaDoMenu::QuandoApertar);
    Botao->OnHovered.AddUniqueDynamic(this, &UPDSLinhaDoMenu::Focar);
    Marca->SetVisibility(ESlateVisibility::Hidden);
}

void UPDSLinhaDoMenu::NativeDestruct()
{
    Botao->OnClicked.RemoveDynamic(this, &UPDSLinhaDoMenu::QuandoApertar);
    Botao->OnHovered.RemoveDynamic(this, &UPDSLinhaDoMenu::Focar);
    Super::NativeDestruct();
}

void UPDSLinhaDoMenu::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
    Super::NativeOnAddedToFocusPath(InFocusEvent);
    Marca->SetVisibility(ESlateVisibility::HitTestInvisible);
    if (SomDePassar && (InFocusEvent.GetCause() == EFocusCause::Navigation || Botao->IsHovered()))
    {
        PlaySound(SomDePassar);
    }
}

void UPDSLinhaDoMenu::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
    Super::NativeOnRemovedFromFocusPath(InFocusEvent);
    Marca->SetVisibility(ESlateVisibility::Hidden);
}

void UPDSLinhaDoMenu::Escrever(const FString& NovoNome, const FString& NovoValor)
{
    Nome->SetText(FText::FromString(NovoNome));
    Valor->SetText(FText::FromString(NovoValor));
    Valor->SetVisibility(NovoValor.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

void UPDSLinhaDoMenu::Focar()
{
    Botao->SetKeyboardFocus();
}

FNavigationReply UPDSLinhaDoMenu::NativeOnNavigation(const FGeometry& MyGeometry, const FNavigationEvent& InNavigationEvent,
                                                     const FNavigationReply& InDefaultReply)
{
    const EUINavigation Para = InNavigationEvent.GetNavigationType();
    if (Para == EUINavigation::Left || Para == EUINavigation::Right)
    {
        if (AoMudar)
        {
            AoMudar(Para == EUINavigation::Right ? 1 : -1);
        }
        return FNavigationReply::Stop();
    }
    return Super::NativeOnNavigation(MyGeometry, InNavigationEvent, InDefaultReply);
}

void UPDSLinhaDoMenu::QuandoApertar()
{
    // Cópia: escolher troca de página e pode destruir esta linha no meio da chamada.
    if (const TFunction<void()> Fazer = AoEscolher)
    {
        Fazer();
    }
    else if (const TFunction<void(int32)> Mudar = AoMudar)
    {
        Mudar(1);
    }
}

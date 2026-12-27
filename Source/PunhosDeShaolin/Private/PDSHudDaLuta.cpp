// PUNHOS DE SHAOLIN — as telas da luta. Ver PDSHudDaLuta.h.
#include "PDSHudDaLuta.h"

#include "Blueprint/UserWidget.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"

void APDSHudDaLuta::BeginPlay()
{
    Super::BeginPlay();
    Refazer();
}

void APDSHudDaLuta::Refazer()
{
    for (UUserWidget* Aberta : Abertas)
    {
        if (Aberta)
        {
            Aberta->RemoveFromParent();
        }
    }
    Abertas.Reset();
    APlayerController* Jogador = GetOwningPlayerController();
    const ULocalPlayer* Local = Jogador ? Jogador->GetLocalPlayer() : nullptr;
    const UGameInstance* Instancia = GetGameInstance();
    if (!Local || !Instancia || Local != Instancia->GetFirstGamePlayer())
    {
        return;
    }
    for (const TSubclassOf<UUserWidget>& Tela : Telas)
    {
        if (UUserWidget* Nova = Tela ? CreateWidget<UUserWidget>(Jogador, Tela) : nullptr)
        {
            Nova->AddToViewport();
            Abertas.Add(Nova);
        }
    }
}

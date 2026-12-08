// PUNHOS DE SHAOLIN — o controle de cada jogador. Ver PDSControleDoJogador.h.
#include "PDSControleDoJogador.h"

#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"
#include "PDSModoDeLuta.h"

int32 APDSControleDoJogador::GetIndiceDoJogador() const
{
    return UGameplayStatics::GetPlayerControllerID(const_cast<APDSControleDoJogador*>(this));
}

void APDSControleDoJogador::BeginPlay()
{
    Super::BeginPlay();
    LigarMapaDeQuemEstaFora(GetPawn() == nullptr);
}

void APDSControleDoJogador::ReceivedPlayer()
{
    Super::ReceivedPlayer();
    LigarMapaDeQuemEstaFora(GetPawn() == nullptr);
}

void APDSControleDoJogador::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (UEnhancedInputComponent* Entrada = Cast<UEnhancedInputComponent>(InputComponent))
    {
        if (AcaoEntrar)
        {
            Entrada->BindAction(AcaoEntrar, ETriggerEvent::Started, this, &APDSControleDoJogador::ApertouEntrar);
        }
    }
}

void APDSControleDoJogador::OnPossess(APawn* Peao)
{
    Super::OnPossess(Peao);
    LigarMapaDeQuemEstaFora(false);
}

void APDSControleDoJogador::OnUnPossess()
{
    Super::OnUnPossess();
    LigarMapaDeQuemEstaFora(true);
}

void APDSControleDoJogador::ApertouEntrar()
{
    if (GetPawn())
    {
        return;
    }
    if (APDSModoDeLuta* Modo = GetWorld()->GetAuthGameMode<APDSModoDeLuta>())
    {
        Modo->EntrarNaLuta(GetIndiceDoJogador());
    }
}

void APDSControleDoJogador::LigarMapaDeQuemEstaFora(bool bLigar)
{
    if (!MapaDeQuemEstaFora || !GetLocalPlayer())
    {
        return;
    }
    if (UEnhancedInputLocalPlayerSubsystem* Subsistema = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (bLigar)
        {
            Subsistema->AddMappingContext(MapaDeQuemEstaFora, 1);
        }
        else
        {
            Subsistema->RemoveMappingContext(MapaDeQuemEstaFora);
        }
    }
}

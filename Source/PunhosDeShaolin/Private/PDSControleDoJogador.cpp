// PUNHOS DE SHAOLIN — o controle de cada jogador. Ver PDSControleDoJogador.h.
#include "PDSControleDoJogador.h"

#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"
#include "PDSInstanciaDoJogo.h"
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
        if (AcaoPausar)
        {
            Entrada->BindAction(AcaoPausar, ETriggerEvent::Started, this, &APDSControleDoJogador::ApertouPausar);
        }
        if (AcaoNavegarNaPausa)
        {
            Entrada->BindAction(AcaoNavegarNaPausa, ETriggerEvent::Started, this, &APDSControleDoJogador::NavegouNaPausa);
        }
        if (AcaoConfirmarNaPausa)
        {
            Entrada->BindAction(AcaoConfirmarNaPausa, ETriggerEvent::Started, this, &APDSControleDoJogador::ConfirmouNaPausa);
        }
        if (AcaoVoltarNaPausa)
        {
            Entrada->BindAction(AcaoVoltarNaPausa, ETriggerEvent::Started, this, &APDSControleDoJogador::VoltouNaPausa);
        }
        if (AcaoMudo)
        {
            Entrada->BindAction(AcaoMudo, ETriggerEvent::Started, this, &APDSControleDoJogador::ApertouMudo);
        }
        // O modo foto: os analógicos a cada quadro (Triggered), o ajuste a cada toque.
        if (AcaoMoverNaFoto)
        {
            Entrada->BindAction(AcaoMoverNaFoto, ETriggerEvent::Triggered, this, &APDSControleDoJogador::MoveuNaFoto);
        }
        if (AcaoGirarNaFoto)
        {
            Entrada->BindAction(AcaoGirarNaFoto, ETriggerEvent::Triggered, this, &APDSControleDoJogador::GirouNaFoto);
        }
        if (AcaoSubirNaFoto)
        {
            Entrada->BindAction(AcaoSubirNaFoto, ETriggerEvent::Triggered, this, &APDSControleDoJogador::SubiuNaFoto);
        }
        if (AcaoAjustarNaFoto)
        {
            Entrada->BindAction(AcaoAjustarNaFoto, ETriggerEvent::Started, this, &APDSControleDoJogador::AjustouNaFoto);
        }
    }
}

void APDSControleDoJogador::ApertouMudo()
{
    if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        Instancia->AlternarMudo();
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

APDSModoDeLuta* APDSControleDoJogador::GetModo() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? Mundo->GetAuthGameMode<APDSModoDeLuta>() : nullptr;
}

void APDSControleDoJogador::ApertouPausar()
{
    // Só quem está na luta pausa (quem está fora usa o Start para entrar).
    APDSModoDeLuta* Modo = GetModo();
    if (Modo && (GetPawn() || Modo->EstaPausado()))
    {
        Modo->ApertouPausa(GetIndiceDoJogador());
    }
}

void APDSControleDoJogador::NavegouNaPausa(const FInputActionValue& Valor)
{
    const float Eixo = Valor.Get<float>();
    APDSModoDeLuta* Modo = GetModo();
    if (Modo && FMath::Abs(Eixo) > 0.5f)
    {
        // Para cima no analógico ou na seta é o item de cima.
        Modo->NavegouNaPausa(GetIndiceDoJogador(), Eixo > 0.f ? -1 : 1);
    }
}

void APDSControleDoJogador::ConfirmouNaPausa()
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->ConfirmouNaPausa(GetIndiceDoJogador());
    }
}

void APDSControleDoJogador::VoltouNaPausa()
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->VoltouNaPausa(GetIndiceDoJogador());
    }
}

void APDSControleDoJogador::MoveuNaFoto(const FInputActionValue& Valor)
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->MoverNaFoto(GetIndiceDoJogador(), Valor.Get<FVector2D>());
    }
}

void APDSControleDoJogador::GirouNaFoto(const FInputActionValue& Valor)
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->GirarNaFoto(GetIndiceDoJogador(), Valor.Get<FVector2D>());
    }
}

void APDSControleDoJogador::SubiuNaFoto(const FInputActionValue& Valor)
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->SubirNaFoto(GetIndiceDoJogador(), Valor.Get<float>());
    }
}

void APDSControleDoJogador::AjustouNaFoto(const FInputActionValue& Valor)
{
    const float Eixo = Valor.Get<float>();
    APDSModoDeLuta* Modo = GetModo();
    if (Modo && FMath::Abs(Eixo) > 0.5f)
    {
        Modo->AjustouNaFoto(GetIndiceDoJogador(), Eixo > 0.f ? 1 : -1);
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

// PUNHOS DE SHAOLIN — o lutador do jogador. Ver PDSLutador.h.
#include "PDSLutador.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Math/RotationMatrix.h"
#include "PDSComponenteCombate.h"

APDSLutador::APDSLutador()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);

    // O corpo vira para onde anda; a câmera não segue a rotação do controle.
    bUseControllerRotationYaw = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
    UCharacterMovementComponent* Movimento = GetCharacterMovement();
    Movimento->bOrientRotationToMovement = true;
    Movimento->RotationRate = FRotator(0.f, 900.f, 0.f);
    Movimento->MaxWalkSpeed = 450.f;
    Movimento->BrakingDecelerationWalking = 2400.f;
    Movimento->BrakingFrictionFactor = 1.f;
    Movimento->JumpZVelocity = 700.f;
    Movimento->AirControl = 0.35f;

    // Câmera do gênero: alta e afastada, olhando a arena de lado e de cima, em rotação fixa no mundo.
    BracoDaCamera = CreateDefaultSubobject<USpringArmComponent>(TEXT("BracoDaCamera"));
    BracoDaCamera->SetupAttachment(RootComponent);
    BracoDaCamera->SetUsingAbsoluteRotation(true);
    BracoDaCamera->SetRelativeRotation(FRotator(-28.f, -90.f, 0.f));
    BracoDaCamera->TargetArmLength = 900.f;
    BracoDaCamera->bDoCollisionTest = false;
    BracoDaCamera->bEnableCameraLag = true;
    BracoDaCamera->CameraLagSpeed = 6.f;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(BracoDaCamera, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;
    Camera->SetFieldOfView(55.f);

    Combate = CreateDefaultSubobject<UPDSComponenteCombate>(TEXT("Combate"));
}

void APDSLutador::BeginPlay()
{
    Super::BeginPlay();
    const APlayerController* Controle = Cast<APlayerController>(GetController());
    if (Controle && MapaDeControles)
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsistema = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controle->GetLocalPlayer()))
        {
            Subsistema->AddMappingContext(MapaDeControles, 0);
        }
    }
}

void APDSLutador::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    UEnhancedInputComponent* Entrada = Cast<UEnhancedInputComponent>(PlayerInputComponent);
    if (!Entrada)
    {
        return;
    }
    if (AcaoMover)
    {
        Entrada->BindAction(AcaoMover, ETriggerEvent::Triggered, this, &APDSLutador::Mover);
        Entrada->BindAction(AcaoMover, ETriggerEvent::Completed, this, &APDSLutador::SoltouMover);
    }
    if (AcaoAgarrar) { Entrada->BindAction(AcaoAgarrar, ETriggerEvent::Started, this, &APDSLutador::ApertouAgarrar); }
    if (AcaoSoco) { Entrada->BindAction(AcaoSoco, ETriggerEvent::Started, this, &APDSLutador::ApertouSoco); }
    if (AcaoChute) { Entrada->BindAction(AcaoChute, ETriggerEvent::Started, this, &APDSLutador::ApertouChute); }
    if (AcaoEspecial) { Entrada->BindAction(AcaoEspecial, ETriggerEvent::Started, this, &APDSLutador::ApertouEspecial); }
    if (AcaoDefender)
    {
        Entrada->BindAction(AcaoDefender, ETriggerEvent::Started, this, &APDSLutador::ComecouDefesa);
        Entrada->BindAction(AcaoDefender, ETriggerEvent::Completed, this, &APDSLutador::SoltouDefesa);
    }
    if (AcaoPular) { Entrada->BindAction(AcaoPular, ETriggerEvent::Started, this, &APDSLutador::ApertouPulo); }
}

void APDSLutador::Mover(const FInputActionValue& Valor)
{
    if (!Combate)
    {
        return;
    }
    // A direção é relativa à câmera: "para cima" no analógico é "para dentro da tela".
    const FVector2D Eixo = Valor.Get<FVector2D>();
    const FRotator GiroDaCamera(0.f, BracoDaCamera->GetComponentRotation().Yaw, 0.f);
    const FVector ParaDentro = FRotationMatrix(GiroDaCamera).GetUnitAxis(EAxis::X);
    const FVector ParaDireita = FRotationMatrix(GiroDaCamera).GetUnitAxis(EAxis::Y);
    // A mira vale mesmo parado (segurando alguém, o analógico escolhe para onde arremessar).
    Combate->DefinirMira(ParaDentro * Eixo.Y + ParaDireita * Eixo.X);
    if (!Combate->PodeAndar())
    {
        return;
    }
    AddMovementInput(ParaDentro, Eixo.Y);
    AddMovementInput(ParaDireita, Eixo.X);
}

void APDSLutador::SoltouMover()
{
    if (Combate) { Combate->DefinirMira(FVector::ZeroVector); }
}

void APDSLutador::ApertouAgarrar()
{
    if (Combate) { Combate->Agarrar(); }
}

void APDSLutador::ApertouSoco()
{
    if (Combate) { Combate->Soco(); }
}

void APDSLutador::ApertouChute()
{
    if (Combate) { Combate->Chute(); }
}

void APDSLutador::ApertouEspecial()
{
    if (Combate) { Combate->Especial(); }
}

void APDSLutador::ComecouDefesa()
{
    if (Combate) { Combate->DefinirDefesa(true); }
}

void APDSLutador::SoltouDefesa()
{
    if (Combate) { Combate->DefinirDefesa(false); }
}

void APDSLutador::ApertouPulo()
{
    if (Combate && Combate->PodeAndar())
    {
        Jump();
    }
}

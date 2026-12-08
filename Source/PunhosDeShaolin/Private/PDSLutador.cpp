// PUNHOS DE SHAOLIN — o lutador do jogador. Ver PDSLutador.h.
#include "PDSLutador.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Math/RotationMatrix.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSComponenteSangue.h"
#include "PDSComponenteSom.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSModoDeLuta.h"
#include "PDSSubsistemaLuta.h"
#include "Camera/PlayerCameraManager.h"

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
    Sangue = CreateDefaultSubobject<UPDSComponenteSangue>(TEXT("Sangue"));
    Som = CreateDefaultSubobject<UPDSComponenteSom>(TEXT("Som"));
}

void APDSLutador::NotifyControllerChanged()
{
    Super::NotifyControllerChanged();
    // Aqui e não no BeginPlay: o lutador que o modo de jogo faz nascer só ganha o controle depois do BeginPlay.
    LigarMapas();
}

void APDSLutador::LigarMapas()
{
    const APlayerController* Controle = Cast<APlayerController>(GetController());
    UEnhancedInputLocalPlayerSubsystem* Subsistema = Controle && Controle->GetLocalPlayer()
        ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controle->GetLocalPlayer()) : nullptr;
    if (!Subsistema)
    {
        return;
    }
    for (UInputMappingContext* Mapa : { MapaDeControles.Get(), MapaDasSetas.Get(), MapaDoWasd.Get() })
    {
        if (Mapa) { Subsistema->RemoveMappingContext(Mapa); }
    }
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    const bool bDividido = Instancia && Instancia->TecladoDividido() && MapaDasSetas && MapaDoWasd;
    const int32 Indice = UGameplayStatics::GetPlayerControllerID(const_cast<APlayerController*>(Controle));
    if (!bDividido)
    {
        if (MapaDeControles) { Subsistema->AddMappingContext(MapaDeControles, 0); }
        return;
    }
    // Teclado dividido: o 1 fica com as setas e repassa o WASD; o 2 não recebe nada direto (o teclado é do 1).
    if (Indice == 0)
    {
        Subsistema->AddMappingContext(MapaDasSetas, 0);
        Subsistema->AddMappingContext(MapaDoWasd, 0);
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
    if (AcaoAgarrar)
    {
        Entrada->BindAction(AcaoAgarrar, ETriggerEvent::Started, this, &APDSLutador::ApertouAgarrar);
        Entrada->BindAction(AcaoAgarrar, ETriggerEvent::Completed, this, &APDSLutador::SoltouAgarrar);
    }
    if (AcaoSoco) { Entrada->BindAction(AcaoSoco, ETriggerEvent::Started, this, &APDSLutador::ApertouSoco); }
    if (AcaoChute) { Entrada->BindAction(AcaoChute, ETriggerEvent::Started, this, &APDSLutador::ApertouChute); }
    if (AcaoEspecial) { Entrada->BindAction(AcaoEspecial, ETriggerEvent::Started, this, &APDSLutador::ApertouEspecial); }
    if (AcaoDefender)
    {
        Entrada->BindAction(AcaoDefender, ETriggerEvent::Started, this, &APDSLutador::ComecouDefesa);
        Entrada->BindAction(AcaoDefender, ETriggerEvent::Completed, this, &APDSLutador::SoltouDefesa);
    }
    if (AcaoPular) { Entrada->BindAction(AcaoPular, ETriggerEvent::Started, this, &APDSLutador::ApertouPulo); }
    if (AcaoFuria)
    {
        Entrada->BindAction(AcaoFuria, ETriggerEvent::Started, this, &APDSLutador::ComecouFuria);
        Entrada->BindAction(AcaoFuria, ETriggerEvent::Completed, this, &APDSLutador::SoltouFuria);
    }

    if (AcaoDirecional)
    {
        Entrada->BindAction(AcaoDirecional, ETriggerEvent::Triggered, this, &APDSLutador::Direcional);
        Entrada->BindAction(AcaoDirecional, ETriggerEvent::Completed, this, &APDSLutador::SoltouDirecional);
    }

    const FPDSAcoes& W = AcoesDoWasd;
    if (W.Mover)
    {
        Entrada->BindAction(W.Mover, ETriggerEvent::Triggered, this, &APDSLutador::VizinhoMover);
        Entrada->BindAction(W.Mover, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouMover);
    }
    if (W.Soco) { Entrada->BindAction(W.Soco, ETriggerEvent::Started, this, &APDSLutador::VizinhoSoco); }
    if (W.Chute) { Entrada->BindAction(W.Chute, ETriggerEvent::Started, this, &APDSLutador::VizinhoChute); }
    if (W.Especial) { Entrada->BindAction(W.Especial, ETriggerEvent::Started, this, &APDSLutador::VizinhoEspecial); }
    if (W.Defender)
    {
        Entrada->BindAction(W.Defender, ETriggerEvent::Started, this, &APDSLutador::VizinhoComecouDefesa);
        Entrada->BindAction(W.Defender, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouDefesa);
    }
    if (W.Pular) { Entrada->BindAction(W.Pular, ETriggerEvent::Started, this, &APDSLutador::VizinhoPulo); }
    if (W.Agarrar)
    {
        Entrada->BindAction(W.Agarrar, ETriggerEvent::Started, this, &APDSLutador::VizinhoAgarrar);
        Entrada->BindAction(W.Agarrar, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouAgarrar);
    }
    if (W.Furia)
    {
        Entrada->BindAction(W.Furia, ETriggerEvent::Started, this, &APDSLutador::VizinhoComecouFuria);
        Entrada->BindAction(W.Furia, ETriggerEvent::Completed, this, &APDSLutador::VizinhoSoltouFuria);
    }
}

APDSLutador* APDSLutador::Vizinho() const
{
    APDSLutador* Outro = Cast<APDSLutador>(UGameplayStatics::GetPlayerPawn(this, 1));
    return Outro != this ? Outro : nullptr;
}

void APDSLutador::VizinhoMover(const FInputActionValue& Valor) { if (APDSLutador* V = Vizinho()) { V->Mover(Valor); } }
void APDSLutador::VizinhoSoltouMover() { if (APDSLutador* V = Vizinho()) { V->SoltouMover(); } }
void APDSLutador::VizinhoChute() { if (APDSLutador* V = Vizinho()) { V->ApertouChute(); } }
void APDSLutador::VizinhoEspecial() { if (APDSLutador* V = Vizinho()) { V->ApertouEspecial(); } }
void APDSLutador::VizinhoComecouDefesa() { if (APDSLutador* V = Vizinho()) { V->ComecouDefesa(); } }
void APDSLutador::VizinhoSoltouDefesa() { if (APDSLutador* V = Vizinho()) { V->SoltouDefesa(); } }
void APDSLutador::VizinhoPulo() { if (APDSLutador* V = Vizinho()) { V->ApertouPulo(); } }
void APDSLutador::VizinhoAgarrar() { if (APDSLutador* V = Vizinho()) { V->ApertouAgarrar(); } }
void APDSLutador::VizinhoComecouFuria() { if (APDSLutador* V = Vizinho()) { V->ComecouFuria(); } }
void APDSLutador::VizinhoSoltouFuria() { if (APDSLutador* V = Vizinho()) { V->SoltouFuria(); } }
void APDSLutador::VizinhoSoltouAgarrar() { if (APDSLutador* V = Vizinho()) { V->SoltouAgarrar(); } }

void APDSLutador::ComecouFuria()
{
    if (Combate) { Combate->DefinirFuria(true); }
}

void APDSLutador::SoltouFuria()
{
    if (Combate) { Combate->DefinirFuria(false); }
}

void APDSLutador::VizinhoSoco()
{
    if (APDSLutador* V = Vizinho())
    {
        V->ApertouSoco();
        return;
    }
    // O jogador 2 ainda fora: o soco dele (J) o faz entrar, como no protótipo.
    if (APDSModoDeLuta* Modo = GetWorld()->GetAuthGameMode<APDSModoDeLuta>())
    {
        Modo->EntrarNaLuta(1);
    }
}

void APDSLutador::Mover(const FInputActionValue& Valor)
{
    if (!Combate || CenaRodando())
    {
        return;
    }
    const FVector2D Eixo = Valor.Get<FVector2D>();
    const FVector NoChao = DirecaoNoChao(Eixo);
    // A mira vale mesmo parado (segurando alguém, o analógico escolhe para onde arremessar).
    Combate->DefinirMira(NoChao);
    if (!Combate->PodeAndar())
    {
        return;
    }
    AddMovementInput(NoChao.GetSafeNormal(), NoChao.Size());
}

FVector APDSLutador::DirecaoNoChao(const FVector2D& Eixo) const
{
    // A direção é relativa à câmera: "para cima" no analógico é "para dentro da tela".
    // A câmera que se vê: a do grupo (diretor da fase) ou, sem diretor, a do próprio lutador.
    const APlayerController* Controle = Cast<APlayerController>(GetController());
    const float Giro = Controle && Controle->PlayerCameraManager
        ? Controle->PlayerCameraManager->GetCameraRotation().Yaw : BracoDaCamera->GetComponentRotation().Yaw;
    const FRotator GiroDaCamera(0.f, Giro, 0.f);
    const FVector ParaDentro = FRotationMatrix(GiroDaCamera).GetUnitAxis(EAxis::X);
    const FVector ParaDireita = FRotationMatrix(GiroDaCamera).GetUnitAxis(EAxis::Y);
    return ParaDentro * Eixo.Y + ParaDireita * Eixo.X;
}

void APDSLutador::Direcional(const FInputActionValue& Valor)
{
    const FVector2D Eixo = Valor.Get<FVector2D>();
    const PDS::Regras::FPlano Antes{ static_cast<float>(UltimoDirecional.X), static_cast<float>(UltimoDirecional.Y) };
    const PDS::Regras::FPlano Agora{ static_cast<float>(Eixo.X), static_cast<float>(Eixo.Y) };
    UltimoDirecional = Eixo;
    if (Combate && !CenaRodando() && PDS::Regras::PetelecoNoAnalogico(Antes, Agora))
    {
        Combate->GolpeNaDirecao(DirecaoNoChao(Eixo));
    }
}

bool APDSLutador::CenaRodando() const
{
    const UWorld* Mundo = GetWorld();
    const UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    return Luta && (Luta->CenaFinalRodando() || Luta->HistoriaRodando());
}

bool APDSLutador::BotaoDaCena(EPDSBotaoDoFim Botao)
{
    UWorld* Mundo = GetWorld();
    UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    return Luta && (Luta->ApertarNaHistoria(this) || Luta->ApertarNaCenaFinal(this, Botao));
}

void APDSLutador::SoltouDirecional()
{
    UltimoDirecional = FVector2D::ZeroVector;
}

void APDSLutador::SoltouMover()
{
    if (Combate) { Combate->DefinirMira(FVector::ZeroVector); }
}

void APDSLutador::ApertouAgarrar()
{
    // Segurar vale antes da cena: segurar o agarrar por 1 s pula a cena da história.
    if (Combate)
    {
        Combate->DefinirSegurandoAgarrar(true);
    }
    if (BotaoDaCena(EPDSBotaoDoFim::Agarrar))
    {
        return;
    }
    if (Combate)
    {
        Combate->Agarrar();
    }
}

void APDSLutador::SoltouAgarrar()
{
    if (Combate) { Combate->DefinirSegurandoAgarrar(false); }
}

void APDSLutador::ApertouSoco()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Soco)) { return; }
    if (Combate) { Combate->Soco(); }
}

void APDSLutador::ApertouChute()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Chute)) { return; }
    if (Combate) { Combate->Chute(); }
}

void APDSLutador::ApertouEspecial()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Poder)) { return; }
    if (Combate) { Combate->Especial(); }
}

void APDSLutador::ComecouDefesa()
{
    if (BotaoDaCena(EPDSBotaoDoFim::Defesa)) { return; }
    if (Combate) { Combate->DefinirDefesa(true); }
}

void APDSLutador::SoltouDefesa()
{
    if (Combate) { Combate->DefinirDefesa(false); }
}

void APDSLutador::ApertouPulo()
{
    if (Combate && Combate->PodeAndar() && !CenaRodando())
    {
        Jump();
    }
}

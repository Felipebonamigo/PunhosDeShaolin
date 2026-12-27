// PUNHOS DE SHAOLIN — o caminho da névoa. Ver PDSCaminhoDaNevoa.h.
#include "PDSCaminhoDaNevoa.h"

#include "Camera/PlayerCameraManager.h"
#include "Components/LocalFogVolumeComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSDiretorDaFase.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
constexpr float ForcaDaLanterna = 260.f;        // lúmens
constexpr float ForcaDaDica = 900.f;
constexpr float NevoaNaDica = 0.3f;             // a névoa da certa rareia: a dica se vê pela forma, e não só pelo brilho
constexpr float TamanhoDaLanterna = 1.6f;
constexpr float ExtincaoDaNevoa = 1.f;         // a do componente: fechada e aberta saem do mesmo valor, sem salto
constexpr float TempoDeDissipar = 2.f;          // s
constexpr float PassoMaximo = 160.f;            // cm num quadro: mais que isso não é andar (é um teleporte)
constexpr float ClaraoDaNevoa = 0.7f;           // s do branco que cobre a volta
constexpr int32 QuantosVemNoErro = 2;
}

APDSCaminhoDaNevoa::APDSCaminhoDaNevoa()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
    for (int32 Trilha = 0; Trilha < TrilhasDaNevoa; ++Trilha)
    {
        const float Lado = (Trilha - (TrilhasDaNevoa - 1) * 0.5f) * LarguraDaBoca;
        UStaticMeshComponent* Lanterna = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Lanterna%d"), Trilha));
        Lanterna->SetupAttachment(RootComponent);
        Lanterna->SetRelativeLocation(FVector(0.f, Lado, 312.f));
        // Maior que as do templo: a inclinação é a pista, e tem de se ver com os quatro na tela.
        Lanterna->SetRelativeScale3D(FVector(TamanhoDaLanterna));
        Lanterna->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Lanternas.Add(Lanterna);

        UPointLightComponent* Luz = CreateDefaultSubobject<UPointLightComponent>(*FString::Printf(TEXT("Luz%d"), Trilha));
        Luz->SetupAttachment(Lanterna);
        Luz->SetRelativeLocation(FVector(0.f, 0.f, -45.f));
        Luz->SetIntensityUnits(ELightUnits::Lumens);
        Luz->SetIntensity(ForcaDaLanterna);
        Luz->SetAttenuationRadius(650.f);
        Luz->SetLightColor(FLinearColor(1.f, 0.62f, 0.26f));
        Luz->SetCastShadows(false);
        Luzes.Add(Luz);

        ULocalFogVolumeComponent* Nevoa = CreateDefaultSubobject<ULocalFogVolumeComponent>(*FString::Printf(TEXT("Nevoa%d"), Trilha));
        Nevoa->SetupAttachment(RootComponent);
        Nevoa->SetRelativeLocation(FVector(260.f, Lado, 110.f));
        // O volume mede 5 m de raio na escala 1.
        Nevoa->SetRelativeScale3D(FVector(0.5f));
        Nevoas.Add(Nevoa);
    }
}

void APDSCaminhoDaNevoa::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this);
    Mostrar(DeltaSeconds);
    // Só com a fase deste mapa em jogo.
    if (!Luta || !Diretor || Diretor->GetLevel() != GetLevel() || Luta->HistoriaRodando() || Luta->CenaFinalRodando())
    {
        Antes.Reset();
        return;
    }
    if (!bSorteou)
    {
        bSorteou = true;
        Puzzle = ComecarNevoa(Luta->GetAleatorio());
    }
    if (Puzzle.Aberto)
    {
        return;
    }

    int32 Escolhida = INDEX_NONE;
    TMap<TWeakObjectPtr<APDSLutador>, float> Agora;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        if (!It->Combate || !It->Combate->EstaVivo())
        {
            continue;
        }
        const FVector Onde = GetActorTransform().InverseTransformPosition(It->GetActorLocation());
        if (!Puzzle.Acordado && FMath::Abs(Onde.X) <= RaioDeChegada)
        {
            AcordarNevoa(Puzzle);
        }
        const float* Anterior = Antes.Find(*It);
        if (Escolhida == INDEX_NONE && Anterior && *Anterior < 0.f && Onde.X >= 0.f && Onde.X - *Anterior < PassoMaximo)
        {
            Escolhida = FMath::Clamp(FMath::FloorToInt32(Onde.Y / LarguraDaBoca + TrilhasDaNevoa * 0.5f), 0, TrilhasDaNevoa - 1);
        }
        Agora.Add(*It, Onde.X);
    }
    Antes = MoveTemp(Agora);

    const bool bEstavaFechado = Puzzle.Acordado;
    if (Escolhida != INDEX_NONE)
    {
        Entrou(Escolhida, *Diretor);
    }
    AvancarNevoa(Puzzle, DeltaSeconds);
    if (bEstavaFechado)
    {
        Diretor->FecharPassagem(!Puzzle.Aberto);
    }
    if (Puzzle.Aberto && SomDeAbrir)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeAbrir, GetActorLocation());
    }
}

void APDSCaminhoDaNevoa::Entrou(int32 Trilha, APDSDiretorDaFase& Diretor)
{
    switch (EntrarNaTrilha(Puzzle, Trilha))
    {
    case EEventoDaNevoa::ErradaComLobos:
        Devolver();
        Diretor.ChamarReforco(QuemVemNoErro, QuantosVemNoErro);
        break;
    case EEventoDaNevoa::Errada:
        Devolver();
        break;
    case EEventoDaNevoa::Resolvido:
        Diretor.SoltarPremio(GetActorLocation() + GetActorForwardVector() * 300.f);
        break;
    case EEventoDaNevoa::Nada:
        break;
    }
}

void APDSCaminhoDaNevoa::Devolver()
{
    if (SomDoErro)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoErro, GetActorLocation());
    }
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        const FVector Onde = GetActorTransform().InverseTransformPosition(It->GetActorLocation());
        // Quem ficou bem para trás segue onde está; o caído vem junto, para o grupo não se partir.
        if (Onde.X > -Devolve)
        {
            const FVector Volta = GetActorTransform().TransformPosition(FVector(-Devolve, Onde.Y, 0.f));
            It->SetActorLocation(FVector(Volta.X, Volta.Y, It->GetActorLocation().Z + 20.f), false, nullptr, ETeleportType::TeleportPhysics);
        }
    }
    Antes.Reset();
    // A névoa cobre a tela enquanto a câmera volta com eles. Cinza, e não branco: não vira um clarão para quem é sensível a luz.
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (APlayerCameraManager* Cabeca = It->Get() ? It->Get()->PlayerCameraManager : nullptr)
        {
            Cabeca->StartCameraFade(1.f, 0.f, ClaraoDaNevoa, FLinearColor(0.20f, 0.24f, 0.26f));
        }
    }
}

void APDSCaminhoDaNevoa::Mostrar(float DeltaSeconds)
{
    const float Hora = static_cast<float>(GetWorld()->GetTimeSeconds());
    const int32 Dica = TrilhaDaDica(Puzzle);
    for (int32 Trilha = 0; Trilha < TrilhasDaNevoa; ++Trilha)
    {
        // O vento cruza a trilha: as lanternas pendem para um lado, e a certa, para o outro.
        Lanternas[Trilha]->SetRelativeRotation(FRotator(0.f, 0.f, bSorteou ? InclinacaoDaLanterna(Puzzle, Trilha, Hora) : 0.f));
        Luzes[Trilha]->SetIntensity(Trilha == Dica ? ForcaDaDica * (0.7f + 0.3f * FMath::Sin(Hora * 4.f)) : ForcaDaLanterna);
        const float Desta = Puzzle.Aberto ? 0.f : Trilha == Dica ? NevoaNaDica : 1.f;
        if (Desta != Densidades[Trilha])
        {
            Densidades[Trilha] = FMath::FInterpConstantTo(Densidades[Trilha], Desta, DeltaSeconds, 1.f / TempoDeDissipar);
            Nevoas[Trilha]->SetRadialFogExtinction(ExtincaoDaNevoa * Densidades[Trilha]);
            Nevoas[Trilha]->SetHeightFogExtinction(ExtincaoDaNevoa * Densidades[Trilha]);
        }
    }
}

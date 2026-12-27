// PUNHOS DE SHAOLIN — o portão dos três sinos. Ver PDSPortaoDosSinos.h.
#include "PDSPortaoDosSinos.h"

#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/LevelStreamingDynamic.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSDiretorDaFase.h"
#include "PDSInimigo.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
constexpr float ForcaDaLuz = 900.f;             // lúmens no auge do toque
constexpr float ForcaDaDica = 500.f;
constexpr float TempoDaLuz = 0.9f;              // s até apagar
constexpr float TempoDoBalanco = 2.2f;
constexpr float GrausDoBalanco = 16.f;
constexpr float TempoDeAbrirAsFolhas = 2.5f;    // s
constexpr float DescidaDaFolha = 385.f;       // cm: some no chão. Aberta em pé, a folha do lado da câmera tapava o grupo.
constexpr float SoltaAPassagemEm = 0.85f;        // fração da abertura em que a barreira some
constexpr int32 QuantosVemNoErro = 2;

float BrilhoDoToque(float Desde)
{
    return FMath::Clamp(1.f - Desde / TempoDaLuz, 0.f, 1.f);
}
}

// ── O sino ──────────────────────────────────────────────────────────────────────────────

APDSSinoDoPortao::APDSSinoDoPortao()
{
    PrimaryActorTick.bCanEverTick = true;

    Corpo = CreateDefaultSubobject<UBoxComponent>(TEXT("Corpo"));
    Corpo->InitBoxExtent(FVector(70.f, 60.f, 130.f));
    // Como o vaso (PDSVaso.cpp): só consulta, e ninguém empaca nele.
    Corpo->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Corpo->SetCollisionObjectType(ECC_WorldDynamic);
    Corpo->SetCollisionResponseToAllChannels(ECR_Ignore);
    Corpo->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
    Corpo->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Corpo->SetGenerateOverlapEvents(true);
    Corpo->SetCanEverAffectNavigation(false);
    RootComponent = Corpo;

    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(Corpo);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Luz = CreateDefaultSubobject<UPointLightComponent>(TEXT("Luz"));
    Luz->SetupAttachment(Corpo);
    Luz->SetRelativeLocation(FVector(0.f, 90.f, 40.f));
    Luz->SetIntensityUnits(ELightUnits::Lumens);
    Luz->SetIntensity(0.f);
    Luz->SetAttenuationRadius(700.f);
    Luz->SetLightColor(FLinearColor(1.f, 0.72f, 0.32f));
    Luz->SetCastShadows(false);
}

float APDSSinoDoPortao::TomDaNota(int32 Nota)
{
    constexpr float Tons[QuantosSinos] = { 0.7f, 1.05f, 1.6f };
    return Tons[FMath::Clamp(Nota, 0, QuantosSinos - 1)];
}

void APDSSinoDoPortao::Bater(bool bDoJogador)
{
    if (bDoJogador)
    {
        Tocar();
    }
}

void APDSSinoDoPortao::Tocar()
{
    DesdeOToque = 0.f;
    if (Som)
    {
        UGameplayStatics::PlaySoundAtLocation(this, Som, GetActorLocation(), 1.f, TomDaNota(Nota));
    }
    UPDSSubsistemaLuta::LegendarPor(this, TEXT("sino"), GetActorLocation());
    if (APDSPortaoDosSinos* Dono = Portao.Get())
    {
        Dono->Bateram(Nota);
    }
}

void APDSSinoDoPortao::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    DesdeOToque += DeltaSeconds;

    // Alguém jogado no sino toca uma vez, ao entrar.
    bool bVoando = false;
    TArray<AActor*> Dentro;
    Corpo->GetOverlappingActors(Dentro, APawn::StaticClass());
    for (const AActor* Ator : Dentro)
    {
        const UPDSComponenteCombate* Combate = Ator ? Ator->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        const EComoChegou Como = Combate ? Combate->ComoEstaChegando() : EComoChegou::Andando;
        bVoando = bVoando || Como == EComoChegou::Arremessado || Como == EComoChegou::Lancado;
    }
    if (bVoando && !bAlguemVoandoDentro)
    {
        Tocar();
    }
    bAlguemVoandoDentro = bVoando;

    const float Resta = FMath::Clamp(1.f - DesdeOToque / TempoDoBalanco, 0.f, 1.f);
    Malha->SetRelativeRotation(FRotator(0.f, 0.f, GrausDoBalanco * Resta * Resta * FMath::Sin(DesdeOToque * 7.f)));
    const float DaDica = bDica ? ForcaDaDica * (0.6f + 0.4f * FMath::Sin(static_cast<float>(GetWorld()->GetTimeSeconds()) * 4.f)) : 0.f;
    Luz->SetIntensity(FMath::Max(ForcaDaLuz * BrilhoDoToque(DesdeOToque), DaDica));
}

// ── O portão ────────────────────────────────────────────────────────────────────────────

APDSPortaoDosSinos::APDSPortaoDosSinos()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));

    FolhaEsquerda = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FolhaEsquerda"));
    FolhaDireita = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FolhaDireita"));
    for (UStaticMeshComponent* Folha : { FolhaEsquerda.Get(), FolhaDireita.Get() })
    {
        Folha->SetupAttachment(RootComponent);
        Folha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    Barreira = CreateDefaultSubobject<UBoxComponent>(TEXT("Barreira"));
    Barreira->SetupAttachment(RootComponent);
    Barreira->InitBoxExtent(FVector(30.f, 520.f, 400.f));
    Barreira->SetRelativeLocation(FVector(0.f, 0.f, 400.f));
    Barreira->SetCollisionObjectType(ECC_WorldStatic);
    Barreira->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Barreira->SetCollisionResponseToAllChannels(ECR_Ignore);
    Barreira->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
    Barreira->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Block);

    for (int32 Indice = 0; Indice < QuantosSinos; ++Indice)
    {
        UStaticMeshComponent* Sino = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("SinoDoPortao%d"), Indice));
        Sino->SetupAttachment(RootComponent);
        Sino->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        SinosDoPortao.Add(Sino);
        UPointLightComponent* LuzDaNota = CreateDefaultSubobject<UPointLightComponent>(*FString::Printf(TEXT("LuzDoPortao%d"), Indice));
        LuzDaNota->SetupAttachment(Sino);
        LuzDaNota->SetIntensityUnits(ELightUnits::Lumens);
        LuzDaNota->SetIntensity(0.f);
        LuzDaNota->SetAttenuationRadius(450.f);
        LuzDaNota->SetLightColor(FLinearColor(1.f, 0.72f, 0.32f));
        LuzDaNota->SetCastShadows(false);
        LuzesDoPortao.Add(LuzDaNota);
    }
}

void APDSPortaoDosSinos::BeginPlay()
{
    Super::BeginPlay();
    LugarDaEsquerda = FolhaEsquerda->GetRelativeLocation();
    LugarDaDireita = FolhaDireita->GetRelativeLocation();
    for (APDSSinoDoPortao* Sino : Sinos)
    {
        if (Sino)
        {
            Sino->Portao = this;
        }
    }
    if (Sinos.Num() != QuantosSinos)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: %d sinos ligados; são %d. O portão só abre pelo tempo."), *GetName(), Sinos.Num(), QuantosSinos);
    }
}

APDSDiretorDaFase* APDSPortaoDosSinos::AcharDiretor() const
{
    return APDSDiretorDaFase::Acordado(this);
}

bool APDSPortaoDosSinos::ChegouAlguem() const
{
    const APDSDiretorDaFase* Diretor = AcharDiretor();
    if (Diretor && Diretor->EstaTrancada())
    {
        return false;
    }
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        if (It->Combate && It->Combate->EstaVivo()
            && FVector::DistSquared2D(It->GetActorLocation(), GetActorLocation()) <= FMath::Square(RaioDeChegada))
        {
            return true;
        }
    }
    return false;
}

void APDSPortaoDosSinos::Acordar()
{
    AcordarSinos(Puzzle);
    if (!LugarSeguinte.IsNull() && !bPediuLugar)
    {
        bPediuLugar = true;
        bool bDeuCerto = false;
        const ULevelStreaming* Meu = ULevelStreaming::FindStreamingLevel(GetLevel());
        const FTransform DesteMapa = Meu ? Meu->LevelTransform : FTransform::Identity;
        Lugar = ULevelStreamingDynamic::LoadLevelInstanceBySoftObjectPtr(this, LugarSeguinte, OndeFicaOLugar * DesteMapa, bDeuCerto);
        if (!bDeuCerto || !Lugar)
        {
            // Sem o lugar, o portão abre assim mesmo: melhor um vazio à vista que a partida presa.
            UE_LOG(LogPunhos, Error, TEXT("%s: não consegui carregar %s."), *GetName(), *LugarSeguinte.ToString());
            Lugar = nullptr;
        }
    }
}

bool APDSPortaoDosSinos::LugarSeguintePronto() const
{
    if (LugarSeguinte.IsNull())
    {
        return true;
    }
    return bPediuLugar && (!Lugar || Lugar->IsLevelVisible());
}

void APDSPortaoDosSinos::TocarNota(int32 Nota)
{
    if (Nota < 0 || Nota >= QuantosSinos)
    {
        return;
    }
    DesdeANota[Nota] = 0.f;
    if (SomDoSino)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoSino, GetActorLocation(), 0.55f, APDSSinoDoPortao::TomDaNota(Nota));
    }
}

void APDSPortaoDosSinos::Bateram(int32 Nota)
{
    switch (BaterNoSino(Puzzle, Nota))
    {
    case EEventoDosSinos::Certo:
        DesdeANota[Nota] = 0.f;
        break;
    case EEventoDosSinos::Errado:
        // Errar chama gente, com um limite: quem não entendeu não fica preso numa luta sem fim.
        if (Puzzle.Erros <= VezesQueVem)
        {
            if (APDSDiretorDaFase* Diretor = AcharDiretor())
            {
                Diretor->ChamarReforco(QuemVemNoErro, QuantosVemNoErro);
            }
        }
        break;
    case EEventoDosSinos::Resolvido:
        if (APDSDiretorDaFase* Diretor = AcharDiretor())
        {
            Diretor->SoltarPremio(GetActorLocation() - GetActorForwardVector() * 260.f);
        }
        break;
    case EEventoDosSinos::Nada:
        break;
    }
}

void APDSPortaoDosSinos::Abrir(float DeltaSeconds)
{
    if (!bAbrindo)
    {
        bAbrindo = true;
        if (SomDeAbrir)
        {
            UGameplayStatics::PlaySoundAtLocation(this, SomDeAbrir, GetActorLocation());
        }
    }
    Abertura = FMath::Min(1.f, Abertura + DeltaSeconds / TempoDeAbrirAsFolhas);
    const FVector Desce(0.f, 0.f, -DescidaDaFolha * FMath::SmoothStep(0.f, 1.f, Abertura));
    FolhaEsquerda->SetRelativeLocation(LugarDaEsquerda + Desce);
    FolhaDireita->SetRelativeLocation(LugarDaDireita + Desce);
    if (Abertura >= SoltaAPassagemEm)
    {
        Barreira->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void APDSPortaoDosSinos::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    if (Luta && (Luta->HistoriaRodando() || Luta->CenaFinalRodando()))
    {
        return;
    }
    if (!Puzzle.Acordado && ChegouAlguem())
    {
        Acordar();
    }
    if (APDSDiretorDaFase* Diretor = AcharDiretor())
    {
        Diretor->FecharPassagem(Puzzle.Acordado && !bAbrindo);
    }
    TocarNota(AvancarSinos(Puzzle, DeltaSeconds).Nota);

    const int32 Dica = SinoDaDica(Puzzle);
    for (APDSSinoDoPortao* Sino : Sinos)
    {
        if (Sino)
        {
            Sino->AcenderDica(Sino->Nota == Dica);
        }
    }
    for (int32 Indice = 0; Indice < QuantosSinos; ++Indice)
    {
        DesdeANota[Indice] += DeltaSeconds;
        // As que já foram acertadas ficam acesas.
        const float Acesa = Puzzle.ComPremio || Indice < Puzzle.Passo ? 0.55f : 0.f;
        LuzesDoPortao[Indice]->SetIntensity(ForcaDaLuz * FMath::Max(Acesa, BrilhoDoToque(DesdeANota[Indice])));
    }
    if (Puzzle.Aberto && Abertura < 1.f && LugarSeguintePronto())
    {
        Abrir(DeltaSeconds);
    }
}

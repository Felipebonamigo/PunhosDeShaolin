// PUNHOS DE SHAOLIN — a cisterna das quatro comportas. Ver PDSCisterna.h.
#include "PDSCisterna.h"

#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSDiretorDaFase.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
constexpr float ForcaDaDicaDaRoda = 1100.f;     // lúmens
constexpr float ForcaDaRoda = 160.f;            // sempre acesa de leve: a roda tem de ser vista no escuro
constexpr float ForcaDaCamara = 700.f;
constexpr float GrausPorBatida = 180.f;
constexpr float RapidezDaRoda = 220.f;          // graus por segundo
constexpr float TempoDaQueda = 0.7f;            // s para a queda-d'água encher ou secar
constexpr float TempoDaGrade = 2.f;
constexpr float DescidaDaGrade = 400.f;         // cm
constexpr float SoltaAGradeEm = 0.85f;          // fração da abertura em que a barreira some

const FLinearColor AzulDaAlma(0.22f, 0.52f, 1.f);
}

// ── A roda ──────────────────────────────────────────────────────────────────────────────

APDSRodaDaComporta::APDSRodaDaComporta()
{
    PrimaryActorTick.bCanEverTick = true;

    Corpo = CreateDefaultSubobject<UBoxComponent>(TEXT("Corpo"));
    Corpo->InitBoxExtent(FVector(70.f, 60.f, 110.f));
    // Como o sino (PDSPortaoDosSinos.cpp): só consulta, e ninguém empaca nela.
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
    // A roda olha para o caminho com o lado negativo.
    Luz->SetRelativeLocation(FVector(0.f, -90.f, 60.f));
    Luz->SetIntensityUnits(ELightUnits::Lumens);
    Luz->SetIntensity(0.f);
    Luz->SetAttenuationRadius(600.f);
    Luz->SetLightColor(AzulDaAlma);
    Luz->SetCastShadows(false);
}

void APDSRodaDaComporta::Bater(bool bDoJogador)
{
    if (APDSCisterna* Dona = bDoJogador ? Cisterna.Get() : nullptr)
    {
        Dona->Bateram(Numero);
    }
}

void APDSRodaDaComporta::Girar()
{
    GiroPedido += GrausPorBatida;
}

void APDSRodaDaComporta::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // Alguém jogado na roda vira uma vez, ao entrar.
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
        Bater(true);
    }
    bAlguemVoandoDentro = bVoando;

    Giro = FMath::FInterpConstantTo(Giro, GiroPedido, DeltaSeconds, RapidezDaRoda);
    Malha->SetRelativeRotation(FRotator(Giro, 0.f, 0.f));
    Luz->SetIntensity(bDica ? ForcaDaDicaDaRoda * (0.6f + 0.4f * FMath::Sin(static_cast<float>(GetWorld()->GetTimeSeconds()) * 4.f)) : ForcaDaRoda);
}

// ── A cisterna ──────────────────────────────────────────────────────────────────────────

APDSCisterna::APDSCisterna()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));

    Agua = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Agua"));
    Grade = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Grade"));
    for (UStaticMeshComponent* Parte : { Agua.Get(), Grade.Get() })
    {
        Parte->SetupAttachment(RootComponent);
        Parte->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    Barreira = CreateDefaultSubobject<UBoxComponent>(TEXT("Barreira"));
    Barreira->SetupAttachment(RootComponent);
    Barreira->InitBoxExtent(FVector(30.f, 620.f, 400.f));
    Barreira->SetCollisionObjectType(ECC_WorldStatic);
    Barreira->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Barreira->SetCollisionResponseToAllChannels(ECR_Ignore);
    Barreira->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
    Barreira->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Block);

    for (int32 Camara = 0; Camara < QuantasComportas; ++Camara)
    {
        UStaticMeshComponent* Queda = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Queda%d"), Camara));
        Queda->SetupAttachment(RootComponent);
        Queda->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Quedas.Add(Queda);
        UPointLightComponent* LuzDela = CreateDefaultSubobject<UPointLightComponent>(*FString::Printf(TEXT("LuzDaCamara%d"), Camara));
        LuzDela->SetupAttachment(RootComponent);
        LuzDela->SetIntensityUnits(ELightUnits::Lumens);
        LuzDela->SetIntensity(0.f);
        LuzDela->SetAttenuationRadius(900.f);
        LuzDela->SetLightColor(AzulDaAlma);
        LuzDela->SetCastShadows(false);
        LuzesDasCamaras.Add(LuzDela);
    }
}

void APDSCisterna::BeginPlay()
{
    Super::BeginPlay();
    LugarDaAgua = Agua->GetRelativeLocation();
    LugarDaGrade = Grade->GetRelativeLocation();
    for (const UStaticMeshComponent* Queda : Quedas)
    {
        TamanhoDasQuedas.Add(Queda->GetRelativeScale3D());
    }
    for (int32 Numero = 0; Numero < Rodas.Num(); ++Numero)
    {
        if (APDSRodaDaComporta* Roda = Rodas[Numero])
        {
            Roda->Numero = Numero;
            Roda->Cisterna = this;
        }
    }
    if (Rodas.Num() != QuantasComportas)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: %d rodas ligadas; são %d. A cisterna só abre pelo tempo."), *GetName(), Rodas.Num(), QuantasComportas);
    }
}

bool APDSCisterna::CamaraCheia(int32 Camara) const
{
    return Camara >= 0 && Camara < QuantasComportas && Puzzle.Cheia[Camara];
}

bool APDSCisterna::ChegouAlguem() const
{
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        if (!It->Combate || !It->Combate->EstaVivo())
        {
            continue;
        }
        for (const APDSRodaDaComporta* Roda : Rodas)
        {
            if (Roda && FVector::DistSquared2D(It->GetActorLocation(), Roda->GetActorLocation()) <= FMath::Square(RaioDeChegada))
            {
                return true;
            }
        }
    }
    return false;
}

void APDSCisterna::Bateram(int32 Comporta)
{
    const EEventoDasComportas Evento = BaterNaComporta(Puzzle, Comporta);
    if (Evento == EEventoDasComportas::Nada)
    {
        return;
    }
    if (APDSRodaDaComporta* Roda = Rodas.IsValidIndex(Comporta) ? Rodas[Comporta].Get() : nullptr)
    {
        Roda->Girar();
        if (SomDaRoda)
        {
            UGameplayStatics::PlaySoundAtLocation(this, SomDaRoda, Roda->GetActorLocation());
        }
    }
    if (Evento == EEventoDasComportas::Resolvido)
    {
        if (APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this))
        {
            Diretor->SoltarPremio(Barreira->GetComponentLocation() - GetActorForwardVector() * 300.f);
        }
    }
}

void APDSCisterna::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this);
    if (Luta && !bSorteou)
    {
        // Antes da primeira imagem, para a água nascer na altura certa.
        bSorteou = true;
        Puzzle = ComecarComportas(Luta->GetAleatorio());
        for (int32 Camara = 0; Camara < QuantasComportas; ++Camara)
        {
            Correndo[Camara] = Puzzle.Cheia[Camara] ? 1.f : 0.f;
        }
    }
    // Só com a fase deste mapa em jogo.
    const bool bEmJogo = Luta && Diretor && Diretor->GetLevel() == GetLevel() && !Luta->HistoriaRodando() && !Luta->CenaFinalRodando();
    if (bEmJogo)
    {
        if (!Puzzle.Acordado && !Diretor->EstaTrancada() && ChegouAlguem())
        {
            AcordarComportas(Puzzle);
        }
        AvancarComportas(Puzzle, DeltaSeconds);
        if (Puzzle.Acordado && !bAbrindo)
        {
            Diretor->FecharPassagem(!Puzzle.Aberto);
        }
    }
    Mostrar(DeltaSeconds);
}

void APDSCisterna::Mostrar(float DeltaSeconds)
{
    Agua->SetRelativeLocation(LugarDaAgua - FVector(0.f, 0.f, AlturaDaAgua * (1.f - Puzzle.Altura)));
    const int32 Dica = ComportaDaDica(Puzzle);
    for (int32 Numero = 0; Numero < Rodas.Num(); ++Numero)
    {
        if (Rodas[Numero])
        {
            Rodas[Numero]->AcenderDica(Numero == Dica);
        }
    }
    for (int32 Camara = 0; Camara < QuantasComportas; ++Camara)
    {
        Correndo[Camara] = FMath::FInterpConstantTo(Correndo[Camara], Puzzle.Cheia[Camara] ? 1.f : 0.f, DeltaSeconds, 1.f / TempoDaQueda);
        // A queda afina até secar.
        const FVector Inteira = TamanhoDasQuedas[Camara];
        Quedas[Camara]->SetVisibility(Correndo[Camara] > 0.01f);
        Quedas[Camara]->SetRelativeScale3D(FVector(Inteira.X * FMath::Max(0.01f, Correndo[Camara]), Inteira.Y, Inteira.Z));
        LuzesDasCamaras[Camara]->SetIntensity(ForcaDaCamara * Correndo[Camara]);
    }
    // A grade espera a água baixar.
    if (Puzzle.Aberto && Abertura < 1.f && Puzzle.Altura <= 0.f)
    {
        if (!bAbrindo)
        {
            bAbrindo = true;
            if (SomDeAbrir)
            {
                UGameplayStatics::PlaySoundAtLocation(this, SomDeAbrir, Barreira->GetComponentLocation());
            }
        }
        Abertura = FMath::Min(1.f, Abertura + DeltaSeconds / TempoDaGrade);
        Grade->SetRelativeLocation(LugarDaGrade - FVector(0.f, 0.f, DescidaDaGrade * FMath::SmoothStep(0.f, 1.f, Abertura)));
        if (Abertura >= SoltaAGradeEm)
        {
            Barreira->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        }
    }
}

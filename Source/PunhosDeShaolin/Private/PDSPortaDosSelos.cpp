// PUNHOS DE SHAOLIN — a porta dos quatro selos. Ver PDSPortaDosSelos.h.
#include "PDSPortaDosSelos.h"

#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "PDSArmadilhaDoCenario.h"
#include "PDSComponenteCombate.h"
#include "PDSDiretorDaFase.h"
#include "PDSInimigo.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
constexpr float BrilhoApagado = 0.02f;
constexpr float BrilhoDoAro = 5.f;
constexpr float BrilhoDoDesenho = 1.6f;         // na vez dele; com a dica, o da dica
constexpr float BrilhoDaDica = 11.f;
constexpr float ForcaDoSelo = 900.f;            // lúmens
constexpr float TempoDeAcender = 0.6f;          // s
constexpr float PertoDoSelo = 260.f;            // cm: um inimigo a esta distância, e o golpe que sobra na pedra não é erro
constexpr float LongeDemaisParaJogar = 1100.f;  // cm: quem está mais longe que isto não serve para o terceiro selo
constexpr float EsperaPorAlguem = 1.2f;         // s sem ninguém até sair outra Sombra
constexpr int32 ChiDoQuartoSelo = 40;           // o bastante para qualquer poder
constexpr float AlturaDaCaixaDoRaio = 110.f;    // meia altura (Tools/planta_das_armadilhas.py): o zero dela é o meio
constexpr float SobraDoRaio = 0.4f;             // s que a armadilha fica depois de cair
constexpr float TempoDaPorta = 2.4f;
constexpr float DescidaDaPorta = 420.f;         // cm
constexpr float SoltaAPortaEm = 0.85f;           // fração da abertura em que a barreira some

const FLinearColor Cinabrio(1.f, 0.16f, 0.05f);
}

// ── O selo ──────────────────────────────────────────────────────────────────────────────

APDSSeloDaPorta::APDSSeloDaPorta()
{
    PrimaryActorTick.bCanEverTick = true;

    Corpo = CreateDefaultSubobject<UBoxComponent>(TEXT("Corpo"));
    // Do chão até acima da cabeça: a onda de pedra corre rente ao chão, e quem é jogado chega no alto.
    Corpo->InitBoxExtent(FVector(75.f, 80.f, 130.f));
    Corpo->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Corpo->SetCollisionObjectType(ECC_WorldDynamic);
    Corpo->SetCollisionResponseToAllChannels(ECR_Ignore);
    Corpo->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
    Corpo->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Corpo->SetGenerateOverlapEvents(true);
    Corpo->SetCanEverAffectNavigation(false);
    RootComponent = Corpo;

    Pedra = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pedra"));
    Aro = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Aro"));
    Desenho = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Desenho"));
    for (UStaticMeshComponent* Parte : { Pedra.Get(), Aro.Get(), Desenho.Get() })
    {
        Parte->SetupAttachment(Corpo);
        Parte->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    Aro->SetCastShadow(false);
    Desenho->SetCastShadow(false);

    Luz = CreateDefaultSubobject<UPointLightComponent>(TEXT("Luz"));
    Luz->SetupAttachment(Corpo);
    Luz->SetRelativeLocation(FVector(-60.f, 0.f, 20.f));
    Luz->SetIntensityUnits(ELightUnits::Lumens);
    Luz->SetIntensity(0.f);
    Luz->SetAttenuationRadius(520.f);
    Luz->SetLightColor(Cinabrio);
    Luz->SetCastShadows(false);
}

void APDSSeloDaPorta::BeginPlay()
{
    Super::BeginPlay();
    TintaDoAro = Aro->GetStaticMesh() ? Aro->CreateDynamicMaterialInstance(0) : nullptr;
    TintaDoDesenho = Desenho->GetStaticMesh() ? Desenho->CreateDynamicMaterialInstance(0) : nullptr;
}

void APDSSeloDaPorta::Bater(EGolpeDoSelo Golpe, const UPDSComponenteCombate* QuemBateu)
{
    if (APDSPortaDosSelos* Dona = Porta.Get())
    {
        Dona->Bateram(Numero, Golpe, QuemBateu);
    }
}

void APDSSeloDaPorta::Mostrar(bool bAceso, bool bComDica, bool bInteiro, float DeltaSeconds)
{
    for (UStaticMeshComponent* Parte : { Pedra.Get(), Aro.Get(), Desenho.Get() })
    {
        Parte->SetVisibility(bInteiro);
    }
    Acende = bInteiro ? FMath::FInterpConstantTo(Acende, bAceso ? 1.f : 0.f, DeltaSeconds, 1.f / TempoDeAcender) : 0.f;
    // Respira devagar: nada aqui pisca.
    const float Sopro = 0.8f + 0.2f * FMath::Sin(static_cast<float>(GetWorld()->GetTimeSeconds()) * 2.6f);
    static const FName Brilho(TEXT("Brilho"));
    if (TintaDoAro)
    {
        TintaDoAro->SetScalarParameterValue(Brilho, FMath::Lerp(BrilhoApagado, BrilhoDoAro * Sopro, Acende));
    }
    if (TintaDoDesenho)
    {
        TintaDoDesenho->SetScalarParameterValue(Brilho, FMath::Lerp(BrilhoApagado, bComDica ? BrilhoDaDica * Sopro : BrilhoDoDesenho, Acende));
    }
    Luz->SetIntensity(ForcaDoSelo * Acende * Sopro);
}

void APDSSeloDaPorta::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // Alguém jogado no selo conta uma vez, ao entrar.
    const UPDSComponenteCombate* Voando = nullptr;
    TArray<AActor*> Dentro;
    Corpo->GetOverlappingActors(Dentro, APawn::StaticClass());
    for (const AActor* Ator : Dentro)
    {
        const UPDSComponenteCombate* Combate = Ator ? Ator->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        const EComoChegou Como = Combate ? Combate->ComoEstaChegando() : EComoChegou::Andando;
        if (Combate && Combate->Lado == EPDSLado::Inimigo && (Como == EComoChegou::Arremessado || Como == EComoChegou::Lancado))
        {
            Voando = Combate;
        }
    }
    if (Voando && !bAlguemVoandoDentro)
    {
        Bater(EGolpeDoSelo::Arremesso, nullptr);
    }
    bAlguemVoandoDentro = Voando != nullptr;
}

// ── A porta ─────────────────────────────────────────────────────────────────────────────

APDSPortaDosSelos::APDSPortaDosSelos()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));

    Folha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Folha"));
    Folha->SetupAttachment(RootComponent);
    Folha->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Barreira = CreateDefaultSubobject<UBoxComponent>(TEXT("Barreira"));
    Barreira->SetupAttachment(RootComponent);
    Barreira->InitBoxExtent(FVector(30.f, 620.f, 400.f));
    Barreira->SetCollisionObjectType(ECC_WorldStatic);
    Barreira->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Barreira->SetCollisionResponseToAllChannels(ECR_Ignore);
    Barreira->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
    Barreira->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Block);
    Barreira->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);       // o poder explode na porta
}

void APDSPortaDosSelos::BeginPlay()
{
    Super::BeginPlay();
    LugarDaFolha = Folha->GetRelativeLocation();
    for (int32 Numero = 0; Numero < Selos.Num(); ++Numero)
    {
        if (APDSSeloDaPorta* Selo = Selos[Numero])
        {
            Selo->Numero = Numero;
            Selo->Porta = this;
        }
    }
    if (Selos.Num() != QuantosSelos)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: %d selos ligados; são %d. A porta só abre pelo tempo."), *GetName(), Selos.Num(), QuantosSelos);
    }
}

bool APDSPortaDosSelos::ChegouAlguem() const
{
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        if (It->Combate && It->Combate->EstaVivo() && FVector::DistSquared2D(It->GetActorLocation(), GetActorLocation()) <= FMath::Square(RaioDeChegada))
        {
            return true;
        }
    }
    return false;
}

bool APDSPortaDosSelos::TemInimigoPerto(const FVector& Onde, float Raio) const
{
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        if (It->Combate && It->Combate->EstaVivo() && FVector::DistSquared2D(It->GetActorLocation(), Onde) <= FMath::Square(Raio))
        {
            return true;
        }
    }
    return false;
}

void APDSPortaDosSelos::Bateram(int32 Numero, EGolpeDoSelo Golpe, const UPDSComponenteCombate* QuemBateu)
{
    APDSSeloDaPorta* Selo = Selos.IsValidIndex(Numero) ? Selos[Numero].Get() : nullptr;
    if (!Selo)
    {
        return;
    }
    const EEventoDosSelos Evento = BaterNoSelo(Puzzle, Numero, Golpe, TemInimigoPerto(Selo->GetActorLocation(), PertoDoSelo));
    switch (Evento)
    {
    case EEventoDosSelos::Nada:
        return;
    case EEventoDosSelos::Errado:
        if (SomDoErro)
        {
            UGameplayStatics::PlaySoundAtLocation(this, SomDoErro, Selo->GetActorLocation());
        }
        if (const AActor* Quem = QuemBateu ? QuemBateu->GetOwner() : nullptr)
        {
            ChamarORaio(Quem->GetActorLocation());
        }
        return;
    case EEventoDosSelos::Quebrou:
    case EEventoDosSelos::Resolvido:
        break;
    }
    if (EfeitoDaQuebra)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoDaQuebra, Selo->GetActorLocation() + FVector(0.0, 0.0, 30.0)));
    }
    if (SomDaQuebra)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDaQuebra, Selo->GetActorLocation());
    }
    if (Evento == EEventoDosSelos::Resolvido)
    {
        if (APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this))
        {
            Diretor->SoltarPremio(GetActorLocation() - GetActorForwardVector() * 300.f);
        }
    }
}

void APDSPortaDosSelos::ChamarORaio(const FVector& Onde)
{
    if (!ClasseDoRaio)
    {
        return;
    }
    // O chão debaixo de quem bateu: a marca fica nele, e dá tempo de sair.
    FHitResult Chao;
    const FCollisionQueryParams Consulta(TEXT("ChaoDoRaio"), false, this);
    const bool bAchou = GetWorld()->LineTraceSingleByObjectType(Chao, Onde, Onde - FVector(0.0, 0.0, 600.0), FCollisionObjectQueryParams(ECC_WorldStatic), Consulta);
    const FTransform Lugar(FRotator::ZeroRotator, (bAchou ? Chao.ImpactPoint : Onde - FVector(0.0, 0.0, 90.0)) + FVector(0.0, 0.0, AlturaDaCaixaDoRaio));
    if (APDSArmadilhaDoCenario* Raio = GetWorld()->SpawnActorDeferred<APDSArmadilhaDoCenario>(ClasseDoRaio, Lugar, this, nullptr,
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
    {
        Raio->Desfase = 1.f;        // o relógio começa no aviso
        Raio->FinishSpawning(Lugar);
        const FArmadilha* Dados = Raio->GetDados();
        Raio->SetLifeSpan((Dados ? Dados->Aviso : 1.f) + SobraDoRaio);
    }
}

void APDSPortaDosSelos::AjudarNoPasso(float DeltaSeconds)
{
    if (PedeAlguemParaArremessar(Puzzle) && Selos.IsValidIndex(Puzzle.Passo) && Selos[Puzzle.Passo])
    {
        const FVector DoSelo = Selos[Puzzle.Passo]->GetActorLocation();
        SemNinguem = TemInimigoPerto(DoSelo, LongeDemaisParaJogar) ? 0.f : SemNinguem + DeltaSeconds;
        if (SemNinguem >= EsperaPorAlguem)
        {
            SemNinguem = 0.f;
            const FVector Sai = DoSelo - GetActorForwardVector() * 190.f;
            if (EfeitoDeQuemSai)
            {
                UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoDeQuemSai, Sai));
            }
            if (APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this))
            {
                Diretor->ChamarAqui(TEXT("sombra"), Sai);
            }
        }
    }
    if (PedeChi(Puzzle))
    {
        for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
        {
            if (It->Combate && It->Combate->EstaVivo())
            {
                It->Combate->GarantirChi(ChiDoQuartoSelo);
            }
        }
    }
}

void APDSPortaDosSelos::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this);
    // Só com a fase deste mapa em jogo.
    if (Luta && Diretor && Diretor->GetLevel() == GetLevel() && !Luta->HistoriaRodando() && !Luta->CenaFinalRodando())
    {
        if (!Puzzle.Acordado && !Diretor->EstaTrancada() && ChegouAlguem())
        {
            AcordarSelos(Puzzle);
        }
        AvancarSelos(Puzzle, DeltaSeconds);
        AjudarNoPasso(DeltaSeconds);
        if (Puzzle.Acordado && !bAbrindo)
        {
            Diretor->FecharPassagem(!Puzzle.Aberto);
        }
    }
    const int32 Aceso = SeloAceso(Puzzle);
    for (int32 Numero = 0; Numero < Selos.Num(); ++Numero)
    {
        if (Selos[Numero])
        {
            Selos[Numero]->Mostrar(Numero == Aceso, MostraODesenho(Puzzle), !Puzzle.Aberto && Numero >= Puzzle.Passo, DeltaSeconds);
        }
    }
    if (Puzzle.Aberto && Abertura < 1.f)
    {
        if (!bAbrindo)
        {
            bAbrindo = true;
            if (SomDeAbrir)
            {
                UGameplayStatics::PlaySoundAtLocation(this, SomDeAbrir, GetActorLocation());
            }
        }
        Abertura = FMath::Min(1.f, Abertura + DeltaSeconds / TempoDaPorta);
        Folha->SetRelativeLocation(LugarDaFolha - FVector(0.f, 0.f, DescidaDaPorta * FMath::SmoothStep(0.f, 1.f, Abertura)));
        if (Abertura >= SoltaAPortaEm)
        {
            Barreira->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        }
    }
}

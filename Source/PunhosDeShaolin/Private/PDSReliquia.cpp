// PUNHOS DE SHAOLIN — relíquia escondida. Ver PDSReliquia.h.
#include "PDSReliquia.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSInstanciaDoJogo.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundBase.h"

APDSReliquia::APDSReliquia()
{
    PrimaryActorTick.bCanEverTick = true;

    Area = CreateDefaultSubobject<USphereComponent>(TEXT("Area"));
    Area->InitSphereRadius(80.f);
    Area->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Area->SetCollisionObjectType(ECC_WorldDynamic);
    Area->SetCollisionResponseToAllChannels(ECR_Ignore);
    Area->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Area->SetGenerateOverlapEvents(true);
    RootComponent = Area;

    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(Area);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APDSReliquia::BeginPlay()
{
    // Antes do Super: o BeginPlay do Blueprint já vê o bJaAchada (para o material apagado).
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Instancia && !Instancia->ReliquiaExiste(Id))
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: a relíquia %s não está em Data/Reliquias.csv (Id errado no mapa?)"),
            *GetName(), *Id.ToString());
        bSemTabela = true;
    }
    bJaAchada = Instancia && Instancia->TemReliquiaAchada(Id);
    const bool bQuieta = bJaAchada || bSemTabela;
    if (bQuieta)
    {
        // Fica de enfeite: não conta.
        Area->SetGenerateOverlapEvents(false);
    }
    Super::BeginPlay();
    if (bQuieta)
    {
        // Nem gira. Depois do Super: o BeginPlay do ator registra o tique de novo e o ligaria outra vez.
        SetActorTickEnabled(false);
        return;
    }
    Area->OnComponentBeginOverlap.AddDynamic(this, &APDSReliquia::QuandoEncostar);
    // Alguém já em cima quando a fase começa: pega na hora (a sobreposição antiga não dispara de novo).
    TArray<AActor*> JaEncostados;
    Area->GetOverlappingActors(JaEncostados);
    for (AActor* Outro : JaEncostados)
    {
        TentarAchar(Outro);
        if (bJaAchada)
        {
            break;
        }
    }
}

void APDSReliquia::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Malha)
    {
        Malha->AddLocalRotation(FRotator(0.f, Giro * DeltaSeconds, 0.f));
    }
    // Quem já estava dentro e só agora pode pegar (reviveu ou levantou em cima dela) não gera nova sobreposição:
    // de tempos em tempos, tenta de novo com os que estão dentro.
    DesdeQueConferiuDentro += DeltaSeconds;
    if (DesdeQueConferiuDentro >= 0.25f && Area)
    {
        DesdeQueConferiuDentro = 0.f;
        TArray<AActor*> Dentro;
        Area->GetOverlappingActors(Dentro);
        for (AActor* Outro : Dentro)
        {
            TentarAchar(Outro);
            if (bJaAchada)
            {
                break;
            }
        }
    }
}

void APDSReliquia::QuandoEncostar(UPrimitiveComponent* Componente, AActor* Outro, UPrimitiveComponent* OutroComponente,
                                  int32 Indice, bool bVarredura, const FHitResult& Batida)
{
    TentarAchar(Outro);
}

void APDSReliquia::TentarAchar(AActor* Outro)
{
    if (bJaAchada || bSemTabela || !Outro)
    {
        return;
    }
    const UPDSComponenteCombate* Combate = Outro->FindComponentByClass<UPDSComponenteCombate>();
    if (!Combate || Combate->Lado != EPDSLado::Jogador || !Combate->EstaVivo())
    {
        return;
    }
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Instancia || !Instancia->GuardarReliquiaAchada(Id))
    {
        return;
    }
    bJaAchada = true;
    if (SomDeAchar)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeAchar, GetActorLocation());
    }
    AoSerAchada(Outro);
    SetLifeSpan(1.5f);      // o brilho do Blueprint antes de sumir
    SetActorTickEnabled(false);
}

// PUNHOS DE SHAOLIN — a beira que cai. Ver PDSBeiraQueCai.h.
#include "PDSBeiraQueCai.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSComponenteCombate.h"
#include "PDSDiretorDaFase.h"
#include "PDSInimigo.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
constexpr float BalancoDaLaje = 2.5f;       // cm
constexpr float GravidadeDaLaje = 980.f;
constexpr float TombaPorSegundo = 22.f;     // graus: a borda de fora desce antes
constexpr float SomeDepoisDe = 2.5f;        // s: já está no escuro do vão
}

APDSBeiraQueCai::APDSBeiraQueCai()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
}

void APDSBeiraQueCai::BeginPlay()
{
    Super::BeginPlay();
    for (const AStaticMeshActor* Laje : Lajes)
    {
        Lugares.Add(Laje ? Laje->GetActorTransform() : FTransform::Identity);
        CaindoHa.Add(-1.f);
        if (!Laje)
        {
            UE_LOG(LogPunhos, Error, TEXT("%s: laje sem ator."), *GetName());
        }
    }
}

bool APDSBeiraQueCai::Pisou(FVector& Onde)
{
    bool bBatendo = false;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        const UPDSComponenteCombate* Combate = It->FindComponentByClass<UPDSComponenteCombate>();
        if (!Combate || !Combate->EhChefe() || !Combate->EstaVivo())
        {
            continue;
        }
        const FGolpe& DoChefe = Combate->GetGolpeAtual();
        if (Combate->GetTempoNoGolpe() > 0.f && Combate->GetTempoNoGolpe() >= DoChefe.Inicio && Golpe == FName(UTF8_TO_TCHAR(DoChefe.Id.c_str())))
        {
            bBatendo = true;
            Onde = It->GetActorLocation();
        }
    }
    const bool bAgora = bBatendo && !bPeNoChao;
    bPeNoChao = bBatendo;
    return bAgora;
}

void APDSBeiraQueCai::Avisar(int32 Laje)
{
    const FVector Onde = Lugares[Laje].GetLocation();
    if (SomDeTremer)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeTremer, Onde);
    }
    if (Poeira)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, Poeira, Onde);
    }
    UPDSSubsistemaLuta::LegendarPor(this, TEXT("pedraRachando"), Onde, true);
}

void APDSBeiraQueCai::Cair(int32 Laje)
{
    CaindoHa[Laje] = 0.f;
    if (AStaticMeshActor* Peca = Lajes[Laje])
    {
        // Solta na hora: quem está em cima cai com ela.
        Peca->SetActorEnableCollision(false);
    }
}

void APDSBeiraQueCai::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    const APDSDiretorDaFase* Diretor = APDSDiretorDaFase::Acordado(this);
    if (!Diretor || Diretor->GetLevel() != GetLevel())
    {
        return;
    }
    if (!bMediu)
    {
        bMediu = true;
        std::vector<float> Eixos;
        for (const FTransform& Lugar : Lugares)
        {
            Eixos.push_back(Diretor->NoEixo(Lugar.GetLocation()));
        }
        Beira = ComecarBeira(Eixos);
    }
    // Na cena final o chefe já se rendeu: a beira espera.
    if (Luta && !Luta->HistoriaRodando() && !Luta->CenaFinalRodando())
    {
        FVector Onde;
        if (Pisou(Onde))
        {
            const int32 Laje = PisarNaBeira(Beira, Diretor->NoEixo(Onde));
            if (Laje >= 0)
            {
                Avisar(Laje);
            }
        }
        const int32 Caiu = AvancarBeira(Beira, DeltaSeconds);
        if (Caiu >= 0)
        {
            Cair(Caiu);
        }
    }
    const float Agora = static_cast<float>(GetWorld()->GetTimeSeconds());
    for (int32 Laje = 0; Laje < Lajes.Num(); ++Laje)
    {
        AStaticMeshActor* Peca = Lajes[Laje];
        if (!Peca || Peca->IsHidden())
        {
            continue;
        }
        if (Laje == Beira.Tremendo)
        {
            // Só para os lados e para baixo: quem está em cima continua pisando firme.
            const FVector Balanco(BalancoDaLaje * FMath::Sin(Agora * 61.f), BalancoDaLaje * FMath::Sin(Agora * 47.f), -BalancoDaLaje);
            Peca->SetActorLocation(Lugares[Laje].GetLocation() + Balanco);
        }
        else if (CaindoHa[Laje] >= 0.f)
        {
            CaindoHa[Laje] += DeltaSeconds;
            const float Ha = CaindoHa[Laje];
            const FQuat Tomba = Lugares[Laje].GetRotation() * FRotator(0.f, 0.f, -TombaPorSegundo * Ha).Quaternion();
            Peca->SetActorLocationAndRotation(Lugares[Laje].GetLocation() - FVector(0.f, 0.f, 0.5f * GravidadeDaLaje * Ha * Ha), Tomba);
            Peca->SetActorHiddenInGame(Ha > SomeDepoisDe);
        }
    }
}

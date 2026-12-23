// PUNHOS DE SHAOLIN — boneco de treino. Ver PDSBonecoDeTreino.h.
#include "PDSBonecoDeTreino.h"

#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "PDSComponenteCombate.h"
#include "PDSLutador.h"
#include "TimerManager.h"
#include "UObject/Class.h"

APDSBonecoDeTreino::APDSBonecoDeTreino()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);

    Combate = CreateDefaultSubobject<UPDSComponenteCombate>(TEXT("Combate"));
    Combate->Lutador = TEXT("sombra");
    Combate->Lado = EPDSLado::Inimigo;
    Combate->VidaMaxima = 100.f;
    // Voa mais devagar que o monge (5): é o que deixa o chute aéreo alcançar o lançado (PC-03, aprovado em 23/12/2026).
    Combate->GravidadeNoAr = 3.f;
}

void APDSBonecoDeTreino::BeginPlay()
{
    Super::BeginPlay();
    Combate->AoReceber.AddDynamic(this, &APDSBonecoDeTreino::QuandoReceber);
    Combate->AoMorrer.AddDynamic(this, &APDSBonecoDeTreino::QuandoMorrer);
    Combate->bSempreTontoAoLevantar = bTontoAoLevantar;
}

void APDSBonecoDeTreino::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bSempreDefendendo && Combate->GetEstado() == EPDSEstado::Livre)
    {
        Combate->DefinirDefesa(true);
    }
    TentarAtacar(DeltaSeconds);
}

void APDSBonecoDeTreino::TentarAtacar(float DeltaSeconds)
{
    if (IntervaloDoAtaque <= 0.f || !Combate->EstaVivo())
    {
        TempoSemAtacar = 0.f;
        return;
    }
    TempoSemAtacar += DeltaSeconds;
    if (TempoSemAtacar < IntervaloDoAtaque || Combate->GetEstado() != EPDSEstado::Livre)
    {
        return;
    }
    // O monge vivo mais perto, dentro do alcance: vira para ele e solta o soco.
    const APDSLutador* Alvo = nullptr;
    float MaisPerto = AlcanceDoAtaque * AlcanceDoAtaque;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        const float Distancia = static_cast<float>(FVector::DistSquared2D(It->GetActorLocation(), GetActorLocation()));
        if (It->Combate && It->Combate->EstaVivo() && Distancia <= MaisPerto)
        {
            MaisPerto = Distancia;
            Alvo = *It;
        }
    }
    if (!Alvo)
    {
        return;
    }
    const FVector Para = (Alvo->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    if (!Para.IsNearlyZero())
    {
        SetActorRotation(Para.Rotation());
    }
    if (Combate->IniciarGolpe(TEXT("soco1")))
    {
        TempoSemAtacar = 0.f;
    }
}

void APDSBonecoDeTreino::QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante)
{
    if (!bMostrarDano)
    {
        return;
    }
    const FString NomeDaReacao = StaticEnum<EPDSReacao>()->GetNameStringByValue(static_cast<int64>(Reacao));
    const FString Texto = FString::Printf(TEXT("-%.0f %s (%.0f)"), Dano, *NomeDaReacao, VidaRestante);
    DrawDebugString(GetWorld(), FVector(0.f, 0.f, 120.f), Texto, this, FColor::Yellow, 1.2f, true, 1.4f);
}

void APDSBonecoDeTreino::QuandoMorrer(AActor* Origem)
{
    GetWorldTimerManager().SetTimer(TimerVoltar, this, &APDSBonecoDeTreino::Voltar, FMath::Max(TempoParaVoltar, 0.01f), false);
}

void APDSBonecoDeTreino::Voltar()
{
    Combate->Restaurar();
}

// PUNHOS DE SHAOLIN — armadilha do cenário. Ver PDSArmadilhaDoCenario.h.
#include "PDSArmadilhaDoCenario.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSComponenteCombate.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

namespace
{
// Dano que mata qualquer inimigo comum (o piso de vida do chefe segura, e o núcleo só manda matar inimigo comum).
constexpr float DanoQueMata = 100000.f;
}

APDSArmadilhaDoCenario::APDSArmadilhaDoCenario()
{
    PrimaryActorTick.bCanEverTick = true;

    Area = CreateDefaultSubobject<UBoxComponent>(TEXT("Area"));
    Area->InitBoxExtent(FVector(100.f, 100.f, 60.f));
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

void APDSArmadilhaDoCenario::BeginPlay()
{
    Super::BeginPlay();
    const UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    const FArmadilha* Linha = Luta ? Luta->AcharArmadilha(IdDaArmadilha) : nullptr;
    if (!Linha)
    {
        UE_LOG(LogPunhos, Error, TEXT("Armadilha %s: '%s' não está em Data/Armadilhas.csv; fica desligada."),
            *GetName(), *IdDaArmadilha.ToString());
        SetActorTickEnabled(false);
        return;
    }
    Dados = *Linha;
    bTemDados = true;
    Relogio = ComecarRaio(Dados, Desfase);
    if (EfeitoParado)
    {
        UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoParado, Area, NAME_None, FVector::ZeroVector, FRotator::ZeroRotator,
            EAttachLocation::KeepRelativeOffset, false);
    }
}

void APDSArmadilhaDoCenario::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bTemDados)
    {
        return;
    }

    // O raio da torre anda no relógio dele.
    switch (AvancarRaio(Dados, Relogio, DeltaSeconds))
    {
    case EEventoDoRaio::AcenderMarca:
        if (EfeitoDaMarca && !Marca)
        {
            Marca = UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDaMarca, Area, NAME_None, FVector::ZeroVector,
                FRotator::ZeroRotator, EAttachLocation::KeepRelativeOffset, false);
        }
        break;
    case EEventoDoRaio::Cair:
        CairORaio();
        break;
    case EEventoDoRaio::Nada:
        break;
    }

    // Quem está na caixa: voando (arremessado, lançado) ou andando.
    TArray<AActor*> Dentro;
    Area->GetOverlappingActors(Dentro, APawn::StaticClass());
    for (AActor* Ator : Dentro)
    {
        Tocar(Ator);
    }
}

void APDSArmadilhaDoCenario::Tocar(AActor* Ator)
{
    UPDSComponenteCombate* Combate = Ator ? Ator->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    UWorld* Mundo = GetWorld();
    if (!Combate || !Combate->EstaVivo() || !Mundo)
    {
        return;
    }
    const double Agora = Mundo->GetTimeSeconds();
    FContato Contato;
    Contato.Como = Combate->ComoEstaChegando();
    Contato.Lado = Combate->Lado == EPDSLado::Jogador ? ELado::Jogador : ELado::Inimigo;
    Contato.Chefe = Combate->EhChefe();
    if (const double* Ultimo = UltimoToque.Find(Ator))
    {
        Contato.DesdeOUltimo = static_cast<float>(Agora - *Ultimo);
    }
    const FEfeitoDaArmadilha Efeito = TocarArmadilha(Dados, Contato);
    if (Efeito.Nada)
    {
        return;
    }
    UltimoToque.Add(Ator, Agora);

    // Quem jogou: lido antes do golpe (o golpe muda o estado e esquece o arremessador).
    UPDSComponenteCombate* QuemJogou = Efeito.DaEstilo ? Combate->GetQuemMeJogou() : nullptr;
    const FVector Onde = Ator->GetActorLocation();

    if (Efeito.Acerto.Dano > 0.f)
    {
        FAcertoEntrada Entrada = Efeito.Acerto;
        if (Efeito.Mata)
        {
            Entrada.Dano = DanoQueMata;
        }
        Combate->ReceberGolpe(Entrada, this);
    }
    if (Efeito.Preso > 0.f)
    {
        Combate->Prender(Efeito.Preso);
    }
    if (Efeito.Badalou)
    {
        Badalar(Onde);
    }
    if (QuemJogou)
    {
        const int32 Pontos = QuemJogou->GanharEstilo(Dados);
        if (Pontos > 0)
        {
            AoEstilo.Broadcast(QuemJogou->GetOwner(), Pontos);
        }
    }

    // O monge que caiu no abismo volta pela beirada (com o dano já levado).
    if (Contato.Lado == ELado::Jogador && !PontoDeVolta.IsNearlyZero() && Combate->EstaVivo())
    {
        Ator->TeleportTo(GetActorTransform().TransformPosition(PontoDeVolta), Ator->GetActorRotation());
    }

    if (EfeitoDoToque)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoToque, Onde);
    }
    if (SomDoToque)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoToque, Onde);
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("armadilha"), Onde, true);
    }
    AoCairNaArmadilha.Broadcast(Ator, Efeito.Mata);
}

void APDSArmadilhaDoCenario::Badalar(const FVector& Centro)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return;
    }
    if (EfeitoDaBadalada)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDaBadalada, GetActorLocation());
    }
    if (SomDaBadalada)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDaBadalada, GetActorLocation());
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("sino"), GetActorLocation());
    }
    // Só os inimigos ficam tontos: o sino é a ferramenta dos monges.
    const float RaioAoQuadrado = Dados.RaioDoTonto * Dados.RaioDoTonto;
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        UPDSComponenteCombate* Combate = It->FindComponentByClass<UPDSComponenteCombate>();
        if (Combate && Combate->Lado == EPDSLado::Inimigo
            && FVector::DistSquared2D(It->GetActorLocation(), Centro) <= RaioAoQuadrado)
        {
            Combate->Atordoar(Dados.TontoPor);
        }
    }
}

void APDSArmadilhaDoCenario::CairORaio()
{
    ApagarMarca();
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return;
    }
    if (EfeitoDoRaio)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoRaio, GetActorLocation());
    }
    if (SomDoRaio)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoRaio, GetActorLocation());
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("trovao"), GetActorLocation());
    }
    const FAcertoEntrada Raio = AcertoDoRaio(Dados);
    TArray<AActor*> Dentro;
    Area->GetOverlappingActors(Dentro, APawn::StaticClass());
    for (AActor* Ator : Dentro)
    {
        UPDSComponenteCombate* Combate = Ator ? Ator->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Combate || !Combate->EstaVivo())
        {
            continue;
        }
        if (Combate->Lado == EPDSLado::Jogador && !Dados.AfetaMonges)
        {
            continue;
        }
        Combate->ReceberGolpe(Raio, this);
        AoCairNaArmadilha.Broadcast(Ator, false);
    }
}

void APDSArmadilhaDoCenario::ApagarMarca()
{
    if (Marca)
    {
        Marca->Deactivate();
        Marca = nullptr;
    }
}

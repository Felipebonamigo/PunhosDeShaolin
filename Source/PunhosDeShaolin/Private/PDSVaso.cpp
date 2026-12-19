// PUNHOS DE SHAOLIN — vaso quebrável. Ver PDSVaso.h.
#include "PDSVaso.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

static_assert(static_cast<int>(EPDSConteudoDoVaso::Sorteado) == static_cast<int>(EConteudoDoVaso::Sorteado),
    "EPDSConteudoDoVaso tem de espelhar PDS::Regras::EConteudoDoVaso");

APDSVaso::APDSVaso()
{
    PrimaryActorTick.bCanEverTick = false;

    Corpo = CreateDefaultSubobject<UBoxComponent>(TEXT("Corpo"));
    Corpo->InitBoxExtent(FVector(35.f, 35.f, 50.f));
    // Só consulta, sem física, e nada bloqueia: ninguém empaca no vaso (a IA anda reto até a vaga do cerco e inimigo
    // não quebra vaso), a câmera não é puxada, e o boneco de pano, os corpos, os membros e a poça de sangue (canal
    // Visibility) não param em cima de uma caixa invisível quando alguém morre perto. A caixa do golpe acha o vaso
    // pelo tipo (WorldDynamic, consulta por tipo não olha a resposta); o poder de chi (esfera WorldDynamic) pega no
    // overlap.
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
}

void APDSVaso::BeginPlay()
{
    Super::BeginPlay();
    Estado = NovoVaso(Resistencia);
}

bool APDSVaso::Acertar(AActor* Quem, bool bDoJogador)
{
    if (!AcertarVaso(Estado, bDoJogador))
    {
        // Não quebrou: se o golpe contou (urna), avisa a trinca.
        const bool bContou = bDoJogador && !Estado.Quebrado && Estado.Golpes > 0;
        if (bContou)
        {
            AoTrincar.Broadcast(Quem, GolpesQueFaltam(Estado));
        }
        return bContou;
    }

    // Quebrou: some o corpo (ninguém mais tropeça nele), o Blueprint solta os cacos, o diretor solta o item.
    Corpo->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Malha->SetVisibility(false);
    if (SomDeQuebrar)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeQuebrar, GetActorLocation());
    }
    bool bAlguemPrecisa = false;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        const UPDSComponenteCombate* Combate = It->Combate;
        bAlguemPrecisa = bAlguemPrecisa || (Combate && Combate->EstaVivo() && Combate->GetVida() < Combate->VidaMaxima * PrecisaDeVida);
    }
    const EItem Item = ItemDoVaso(static_cast<EConteudoDoVaso>(Conteudo), bAlguemPrecisa);
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->VasoQuebrou(this, Item != EItem::Nenhum, Item == EItem::Cha ? EPDSItem::Cha : EPDSItem::Pergaminho);
    }
    // A conquista Oleiro Desastrado (30 vasos): só chega aqui o golpe do monge.
    UPDSInstanciaDoJogo::MedirPor(this, TEXT("vasos"));
    AoQuebrar.Broadcast(Quem);
    SetLifeSpan(FMath::Max(0.1f, TempoDosCacos));
    return true;
}

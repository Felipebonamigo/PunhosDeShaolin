// PUNHOS DE SHAOLIN — som do golpe. Ver PDSComponenteSom.h.
#include "PDSComponenteSom.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSSubsistemaLuta.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
ENatureza NaturezaPelaReacao(const UPDSComponenteCombate* Combate)
{
    return Combate ? Combate->GetUltimoAcerto().Natureza : ENatureza::Pancada;
}

EReacao ParaNucleo(EPDSReacao Reacao)
{
    switch (Reacao)
    {
    case EPDSReacao::Bloqueou: return EReacao::Bloqueou;
    case EPDSReacao::Atingido: return EReacao::Atingido;
    case EPDSReacao::Lancado: return EReacao::Lancado;
    case EPDSReacao::Malabarismo: return EReacao::Malabarismo;
    case EPDSReacao::Derrubado: return EReacao::Derrubado;
    case EPDSReacao::Aguentou: return EReacao::Aguentou;
    case EPDSReacao::Morto: return EReacao::Morto;
    }
    return EReacao::Atingido;
}
} // namespace

UPDSComponenteSom::UPDSComponenteSom()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UPDSComponenteSom::BeginPlay()
{
    Super::BeginPlay();
    Combate = GetOwner() ? GetOwner()->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    if (!Combate)
    {
        return;
    }
    Combate->AoReceber.AddDynamic(this, &UPDSComponenteSom::QuandoReceber);
    Combate->AoIniciarGolpe.AddDynamic(this, &UPDSComponenteSom::QuandoIniciarGolpe);
}

void UPDSComponenteSom::QuandoReceber(AActor* /*Origem*/, float Dano, EPDSReacao Reacao, float /*VidaRestante*/)
{
    const EReacao NoNucleo = ParaNucleo(Reacao);
    const bool bForte = Dano >= 12.f || NoNucleo == EReacao::Derrubado || NoNucleo == EReacao::Lancado || NoNucleo == EReacao::Morto;
    const FSomDoGolpe Som = SomDoAcerto(NaturezaPelaReacao(Combate), Dano, NoNucleo, bForte);

    // A trilha ouve: houve golpe agora.
    if (UWorld* Mundo = GetWorld())
    {
        if (UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>())
        {
            Luta->MarcarGolpe();
        }
    }
    if (Som.Nada)
    {
        return;
    }
    if (Som.Bloqueio)
    {
        Tocar(Bloqueio, SorteioDoBloqueio, Som.Volume, Som.Tom);
        return;
    }
    if (Som.Impacto)
    {
        const TArray<TObjectPtr<USoundBase>>& Lista = Som.Natureza == ENatureza::Corte ? ImpactoDeCorte
            : (Som.Natureza == ENatureza::Fogo ? ImpactoDeFogo : ImpactoDePancada);
        Tocar(Lista, SorteioDoImpacto, Som.Volume, Som.Tom);
    }
    if (Som.Pano) { Tocar(Pano, SorteioDoPano, Som.Volume * 0.7f, 1.f); }
    if (Som.Osso) { Tocar(Osso, SorteioDoOsso, Som.Volume, Som.Tom); }
    if (Som.VozDeDor) { Tocar(VozDeDor, SorteioDaDor, Som.Volume, TomDaVoz); }
    if (Som.VozDeMorte) { Tocar(VozDeMorte, SorteioDaMorte, 1.f, TomDaVoz); }
}

void UPDSComponenteSom::QuandoIniciarGolpe(FName /*Golpe*/, bool bEspecial)
{
    if (GritaNoGolpe(bEspecial, ContadorDeGritos))
    {
        Tocar(Grito, SorteioDoGrito, bEspecial ? 1.f : 0.8f, TomDaVoz);
    }
}

void UPDSComponenteSom::Tocar(const TArray<TObjectPtr<USoundBase>>& Lista, FSorteioSemRepetir& Sorteio, float Volume, float Tom)
{
    UWorld* Mundo = GetWorld();
    UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    if (!Luta || Lista.Num() == 0 || !GetOwner())
    {
        return;
    }
    const int Indice = Sortear(Sorteio, Lista.Num(), Luta->GetAleatorio());
    if (Lista.IsValidIndex(Indice) && Lista[Indice])
    {
        UGameplayStatics::PlaySoundAtLocation(this, Lista[Indice], GetOwner()->GetActorLocation(), Volume, Tom);
    }
}

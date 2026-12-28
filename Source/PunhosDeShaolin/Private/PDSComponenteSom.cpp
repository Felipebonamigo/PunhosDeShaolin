// PUNHOS DE SHAOLIN — som do golpe. Ver PDSComponenteSom.h.
#include "PDSComponenteSom.h"

#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSSubsistemaLuta.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundMix.h"

using namespace PDS::Regras;

namespace
{
// A morte na finalização soa como golpe cheio: o dano dela é só a vida que restava, quase sempre pouca.
constexpr float DanoDoSomDaFinalizacao = 20.f;
constexpr float SumidaDoCoracao = 0.6f;     // s
constexpr float SumidaDoRosnado = 0.08f;    // s
constexpr float VolumeDaRonda = 0.9f;

ENatureza NaturezaPelaReacao(const UPDSComponenteCombate* Combate, bool bFinalizado)
{
    if (!Combate)
    {
        return ENatureza::Pancada;
    }
    // A finalização não passa pelo ReceberGolpe: a natureza é a dela (fogo, corte), não a do último golpe.
    return bFinalizado ? Combate->GetNaturezaDaFinalizacao() : Combate->GetUltimoAcerto().Natureza;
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
    Combate->AoCameraLentaDaFinalizacao.AddDynamic(this, &UPDSComponenteSom::QuandoCameraLenta);
    Combate->AoEsquivar.AddDynamic(this, &UPDSComponenteSom::QuandoEsquivar);
    Combate->AoMudarFuria.AddDynamic(this, &UPDSComponenteSom::QuandoMudarFuria);
}

void UPDSComponenteSom::QuandoReceber(AActor* /*Origem*/, float Dano, EPDSReacao Reacao, float /*VidaRestante*/)
{
    CalarRonda();
    const EReacao NoNucleo = ParaNucleo(Reacao);
    const bool bFinalizado = NoNucleo == EReacao::Morto && Combate && Combate->FoiFinalizado();
    if (bFinalizado)
    {
        Dano = FMath::Max(Dano, DanoDoSomDaFinalizacao);
    }
    const bool bForte = Dano >= 12.f || NoNucleo == EReacao::Derrubado || NoNucleo == EReacao::Lancado || NoNucleo == EReacao::Morto;
    const FSomDoGolpe Som = SomDoAcerto(NaturezaPelaReacao(Combate, bFinalizado), Dano, NoNucleo, bForte);

    // A trilha ouve: houve golpe agora.
    if (UWorld* Mundo = GetWorld())
    {
        if (UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>())
        {
            Luta->MarcarGolpe();
        }
    }
    TocarCamadas(Som);
}

void UPDSComponenteSom::TocarCorte()
{
    TocarCamadas(SomDoAcerto(NaturezaPelaReacao(Combate, true), DanoDoSomDaFinalizacao, EReacao::Atingido, true));
}

void UPDSComponenteSom::QuandoCameraLenta(bool bLigada)
{
    if (SilencioDaLenta && bLigada)
    {
        UGameplayStatics::PushSoundMixModifier(this, SilencioDaLenta);
    }
    else if (SilencioDaLenta)
    {
        UGameplayStatics::PopSoundMixModifier(this, SilencioDaLenta);
    }
}

void UPDSComponenteSom::QuandoEsquivar(bool bPerfeita)
{
    Tocar(bPerfeita ? TempoParando : Passo, 1.f, 1.f);
}

void UPDSComponenteSom::QuandoMudarFuria(bool bNaFuria)
{
    if (CoracaoBatendo)
    {
        CoracaoBatendo->FadeOut(SumidaDoCoracao, 0.f);
        CoracaoBatendo = nullptr;
    }
    if (!bNaFuria || !GetOwner())
    {
        return;
    }
    Tocar(FuriaAcende, 1.f, 1.f);
    if (Coracao)
    {
        // true: quem sai do jogo no meio da Fúria leva o coração junto.
        CoracaoBatendo = UGameplayStatics::SpawnSoundAttached(Coracao, GetOwner()->GetRootComponent(), NAME_None, FVector::ZeroVector,
            EAttachLocation::KeepRelativeOffset, true);
    }
}

void UPDSComponenteSom::TocarCamadas(const FSomDoGolpe& Som)
{
    if (Som.Nada)
    {
        return;
    }
    if (Som.Bloqueio)
    {
        Tocar(Bloqueio, Som.Volume, Som.Tom);
        return;
    }
    if (Som.Impacto)
    {
        const TArray<TObjectPtr<USoundBase>>& Lista = Som.Natureza == ENatureza::Corte ? ImpactoDeCorte
            : (Som.Natureza == ENatureza::Fogo ? ImpactoDeFogo : ImpactoDePancada);
        Tocar(Lista, Som.Volume, Som.Tom);
    }
    if (Som.Pano) { Tocar(Pano, Som.Volume * 0.7f, 1.f); }
    if (Som.Osso) { Tocar(Osso, Som.Volume, Som.Tom); }
    if (Som.VozDeDor) { Tocar(VozDeDor, Som.Volume, TomDaVoz); }
    if (Som.VozDeMorte) { Tocar(VozDeMorte, 1.f, TomDaVoz); }
}

void UPDSComponenteSom::Rondar()
{
    UPDSSubsistemaLuta* Luta = VozDeRonda.Num() > 0 && GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    if (!Luta || !GetOwner() || !Luta->PedirRosnado(*GetOwner()))
    {
        return;
    }
    if (USoundBase* Som = Luta->SortearSom(VozDeRonda))
    {
        // true: quem sai do jogo no meio do rosnado o leva junto.
        Rosnando = UGameplayStatics::SpawnSoundAttached(Som, GetOwner()->GetRootComponent(), NAME_None, FVector::ZeroVector,
            EAttachLocation::KeepRelativeOffset, true, VolumeDaRonda, TomDaVoz);
    }
}

void UPDSComponenteSom::CalarRonda()
{
    if (IsValid(Rosnando))
    {
        Rosnando->FadeOut(SumidaDoRosnado, 0.f);
    }
    Rosnando = nullptr;
}

void UPDSComponenteSom::QuandoIniciarGolpe(FName /*Golpe*/, bool bEspecial)
{
    CalarRonda();
    if (GritaNoGolpe(bEspecial, ContadorDeGritos))
    {
        Tocar(Grito, bEspecial ? 1.f : 0.8f, TomDaVoz);
    }
}

void UPDSComponenteSom::Tocar(const TArray<TObjectPtr<USoundBase>>& Lista, float Volume, float Tom)
{
    UWorld* Mundo = GetWorld();
    UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    if (!Luta || Lista.Num() == 0 || !GetOwner())
    {
        return;
    }
    if (USoundBase* Som = Luta->SortearSom(Lista))
    {
        UGameplayStatics::PlaySoundAtLocation(this, Som, GetOwner()->GetActorLocation(), Volume, Tom);
    }
}

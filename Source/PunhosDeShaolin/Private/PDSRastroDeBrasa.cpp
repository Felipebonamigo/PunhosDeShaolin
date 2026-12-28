// PUNHOS DE SHAOLIN — o Rastro de Brasa. Ver PDSRastroDeBrasa.h.
#include "PDSRastroDeBrasa.h"

#include "Components/AudioComponent.h"
#include "Components/DecalComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSComponenteCombate.h"
#include "PDSInimigo.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSSubsistemaLuta.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
constexpr double BuscaDoChao = 250.0;       // cm abaixo do fogo: mais alto que isto, ele não queima o chão
constexpr float ParaAcender = 0.12f;        // s
constexpr float ParaMorrer = 0.7f;          // s antes do fim em que as chamas param de nascer e a luz cai
constexpr float CinzaFica = 4.f;            // s que o chão preto fica depois do fogo

// Onde ele não queima agora: já caído, voando nas mãos de alguém ou no meio de uma finalização.
bool ForaDoAlcance(EPDSEstado Estado)
{
    switch (Estado)
    {
    case EPDSEstado::Caido:
    case EPDSEstado::Levantando:
    case EPDSEstado::Morto:
    case EPDSEstado::Agarrado:
    case EPDSEstado::Arremessado:
    case EPDSEstado::Finalizando:
    case EPDSEstado::Finalizado:
        return true;
    default:
        return false;
    }
}
} // namespace

APDSRastroDeBrasa::APDSRastroDeBrasa()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
}

void APDSRastroDeBrasa::BeginPlay()
{
    Super::BeginPlay();
    if (const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        Numeros = Instancia->GetNumerosDaBrasa();
    }
}

void APDSRastroDeBrasa::Passar(const FVector& Onde)
{
    FHitResult Chao;
    const FCollisionQueryParams Consulta(TEXT("ChaoDaBrasa"), false, this);
    const bool bTemChao = GetWorld()->LineTraceSingleByObjectType(Chao, Onde + FVector(0.0, 0.0, 20.0), Onde - FVector(0.0, 0.0, BuscaDoChao),
                              FCollisionObjectQueryParams(ECC_WorldStatic), Consulta)
        && !Chao.bStartPenetrating && Chao.ImpactNormal.Z >= 0.7;
    const FVector Lugar = bTemChao ? Chao.ImpactPoint : Onde;
    const size_t Antes = Rastro.Pontos.size();
    PassarOFogo(Rastro, Numeros, static_cast<float>(Lugar.X), static_cast<float>(Lugar.Y), static_cast<float>(Lugar.Z), bTemChao);
    for (size_t i = Antes; i < Rastro.Pontos.size(); ++i)
    {
        AcenderPonto(i);
    }
}

void APDSRastroDeBrasa::AcenderPonto(size_t Indice)
{
    const FPontoDeBrasa& Ponto = Rastro.Pontos[Indice];
    const FVector Lugar(Ponto.X, Ponto.Y, Ponto.Z);
    UNiagaraComponent* Fogo = nullptr;
    if (Chamas)
    {
        Fogo = UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, Chamas, Lugar, FRotator::ZeroRotator));
    }
    Fogos.Add(Fogo);

    UDecalComponent* Marca = nullptr;
    if (MarcaNoChao)
    {
        // Maior que o passo entre os pontos: as marcas se encostam e o corredor sai inteiro.
        const float Raio = Numeros.MeiaLargura * 1.35f;
        Marca = UGameplayStatics::SpawnDecalAtLocation(this, MarcaNoChao, FVector(25.f, Raio, Raio), Lugar,
            FRotator(-90.f, FMath::FRandRange(0.f, 360.f), 0.f));
        if (Marca)
        {
            Marca->SetFadeScreenSize(0.f);
            Marca->SetDecalColor(FLinearColor(FMath::FRand(), 1.f, 0.f, 1.f));
            Marca->SetFadeOut(Numeros.Duracao + CinzaFica * 0.4f, CinzaFica * 0.6f);
        }
    }
    Marcas.Add(Marca);

    UPointLightComponent* Luz = nullptr;
    const int32 Grupo = FMath::Max(1, PontosPorLuz);
    if (IntensidadeDaLuz > 0.f && static_cast<int32>(Indice) % Grupo == Grupo / 2)
    {
        Luz = NewObject<UPointLightComponent>(this);
        Luz->SetupAttachment(RootComponent);
        Luz->SetLightColor(FLinearColor(1.f, 0.42f, 0.13f));
        Luz->SetIntensity(0.f);
        Luz->SetAttenuationRadius(AlcanceDaLuz);
        Luz->SetCastShadows(false);
        Luz->RegisterComponent();
        Luz->SetWorldLocation(Lugar + FVector(0.0, 0.0, 55.0));
    }
    Luzes.Add(Luz);

    if (!Chiado && Som)
    {
        Chiado = UGameplayStatics::SpawnSoundAtLocation(this, Som, Lugar);
    }
    else if (Chiado)
    {
        // No meio do corredor.
        const FPontoDeBrasa& Primeiro = Rastro.Pontos.front();
        Chiado->SetWorldLocation((FVector(Primeiro.X, Primeiro.Y, Primeiro.Z) + Lugar) * 0.5);
    }
}

void APDSRastroDeBrasa::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AvancarBrasa(Rastro, DeltaSeconds);
    Mostrar(DeltaSeconds);
    QueimarQuemPisa();
    if (RastroAceso(Rastro))
    {
        ApagadoHa = 0.f;
        return;
    }
    // As marcas têm vida própria; aqui basta esperar as últimas chamas sumirem (e o projétil que ainda voa sem chão embaixo).
    ApagadoHa += DeltaSeconds;
    if (ApagadoHa > 3.f)
    {
        Destroy();
    }
}

void APDSRastroDeBrasa::Mostrar(float DeltaSeconds)
{
    Relogio += DeltaSeconds;
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    const float Claroes = Instancia ? Instancia->GetIntensidadeDosClaroes() : 1.f;
    bool bAlgumaAcesa = false;
    for (int32 i = 0; i < Fogos.Num(); ++i)
    {
        const float Resta = Rastro.Pontos[static_cast<size_t>(i)].Resta;
        const float Idade = Numeros.Duracao - Resta;
        const bool bAcesa = Resta > ParaMorrer;
        bAlgumaAcesa = bAlgumaAcesa || bAcesa;
        if (!bAcesa && Fogos[i])
        {
            // Para de nascer chama; as que já saíram terminam sozinhas.
            Fogos[i]->Deactivate();
            Fogos[i] = nullptr;
        }
        if (Marcas[i])
        {
            FLinearColor Cor = Marcas[i]->DecalColor;
            Cor.G = Numeros.Duracao > 0.f ? FMath::Clamp(Resta / Numeros.Duracao, 0.f, 1.f) : 0.f;
            Marcas[i]->SetDecalColor(Cor);
            if (Resta <= 0.f)
            {
                Marcas[i] = nullptr;
            }
        }
        if (Luzes[i])
        {
            const float Ruido = FMath::PerlinNoise1D(Relogio * 9.f + static_cast<float>(i) * 17.3f);
            const float Forca = FMath::Clamp(Idade / ParaAcender, 0.f, 1.f) * FMath::Clamp(Resta / ParaMorrer, 0.f, 1.f);
            // Com os clarões desligados, menos luz e sem tremer.
            Luzes[i]->SetIntensity(IntensidadeDaLuz * Claroes * Forca * (Claroes < 1.f ? 1.f : 1.f + 0.35f * Ruido));
        }
    }
    if (Chiado && Fogos.Num() > 0 && !bAlgumaAcesa)
    {
        Chiado->FadeOut(ParaMorrer, 0.f);
        Chiado = nullptr;
    }
}

void APDSRastroDeBrasa::QueimarQuemPisa()
{
    UWorld* Mundo = GetWorld();
    const UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    if (!Mundo || (Luta && (Luta->HistoriaRodando() || Luta->CenaFinalRodando())))
    {
        return;
    }
    // Um corredor só faz a conta por todos: dois que se cruzam não queimam em dobro.
    TArray<APDSRastroDeBrasa*> Todos;
    for (TActorIterator<APDSRastroDeBrasa> It(Mundo); It; ++It)
    {
        Todos.Add(*It);
    }
    if (Todos.Num() == 0 || Todos[0] != this)
    {
        return;
    }
    const double Agora = Mundo->GetTimeSeconds();
    for (TActorIterator<APDSInimigo> It(Mundo); It; ++It)
    {
        APDSInimigo* Quem = *It;
        UPDSComponenteCombate* Alvo = Quem ? Quem->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Alvo || !Alvo->EstaVivo())
        {
            continue;
        }
        const float Passou = static_cast<float>(FMath::Min(1.0e6, Agora - Alvo->PeNaBrasaEm));
        Alvo->PeNaBrasaEm = Agora;
        if (ForaDoAlcance(Alvo->GetEstado()) || Alvo->EstaIntocavelOuProtegido())
        {
            continue;
        }
        const FVector Pes = Quem->GetActorLocation() - FVector(0.0, 0.0, Quem->GetSimpleCollisionHalfHeight());
        APDSRastroDeBrasa* const* EmQual = Todos.FindByPredicate([&Pes](const APDSRastroDeBrasa* R) { return R->EstaNoFogo(Pes); });
        // O tempo em que nenhum corredor existiu também é tempo fora do fogo.
        if (EmQual && Passou > 0.25f)
        {
            PisarNaBrasa(Alvo->PeNaBrasa, Numeros, false, Passou);
        }
        const EToqueDaBrasa Toque = PisarNaBrasa(Alvo->PeNaBrasa, Numeros, EmQual != nullptr, Passou);
        if (Toque == EToqueDaBrasa::Nada || !EmQual)
        {
            continue;
        }
        // O tonto espera a finalização: o fogo o queima, mas não o tira dali.
        const bool bInterrompe = Toque == EToqueDaBrasa::Interrompe && Alvo->GetEstado() != EPDSEstado::Tonto;
        const FAcertoResultado Resultado = Alvo->ReceberGolpe(AcertoDaBrasa(Numeros, bInterrompe), *EmQual);
        const APawn* const Monge = (*EmQual)->GetInstigator();
        UPDSComponenteCombate* const DeQuem = Monge ? Monge->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        // Só o primeiro passo entra no combo: o fogo sozinho não o mantém vivo.
        if (DeQuem && Toque == EToqueDaBrasa::Interrompe && Resultado.DanoAplicado > 0.f)
        {
            DeQuem->RegistrarAcertoSemChi(Quem, Resultado);
        }
    }
}

int32 APDSRastroDeBrasa::GetPontosAcesos() const
{
    int32 Acesos = 0;
    for (const FPontoDeBrasa& Ponto : Rastro.Pontos)
    {
        Acesos += Ponto.Resta > 0.f ? 1 : 0;
    }
    return Acesos;
}

bool APDSRastroDeBrasa::EstaNoFogo(FVector Pes) const
{
    return NaBrasa(Rastro, Numeros, static_cast<float>(Pes.X), static_cast<float>(Pes.Y), static_cast<float>(Pes.Z));
}

// PUNHOS DE SHAOLIN — projétil. Ver PDSProjetil.h.
#include "PDSProjetil.h"

#include "PunhosDeShaolin.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Engine/World.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSComponenteCombate.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

APDSProjetil::APDSProjetil()
{
    PrimaryActorTick.bCanEverTick = true;
    InitialLifeSpan = VidaDoProjetil + 1.f;   // rede de segurança: o núcleo encerra antes

    // Encosta nos lutadores (sobreposição) e para na parede (bloqueio).
    Esfera = CreateDefaultSubobject<USphereComponent>(TEXT("Esfera"));
    Esfera->InitSphereRadius(30.f);
    Esfera->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Esfera->SetCollisionObjectType(ECC_WorldDynamic);
    Esfera->SetCollisionResponseToAllChannels(ECR_Ignore);
    Esfera->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Esfera->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
    Esfera->SetGenerateOverlapEvents(true);
    RootComponent = Esfera;

    Movimento = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movimento"));
    Movimento->UpdatedComponent = Esfera;
    Movimento->InitialSpeed = 0.f;           // a velocidade vem da tabela, em Iniciar
    Movimento->ProjectileGravityScale = 0.f;
    Movimento->bRotationFollowsVelocity = true;
    Movimento->bShouldBounce = false;

    Efeito = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Efeito"));
    Efeito->SetupAttachment(Esfera);

    // Luz de fogo: quente, com sombra, para o Lumen pintar o cenário por onde passa.
    Luz = CreateDefaultSubobject<UPointLightComponent>(TEXT("Luz"));
    Luz->SetupAttachment(Esfera);
    Luz->SetLightColor(FLinearColor(1.f, 0.45f, 0.15f));
    Luz->SetIntensity(20000.f);
    Luz->SetAttenuationRadius(700.f);
    Luz->SetCastShadows(true);
}

void APDSProjetil::Iniciar(const FProjetil& InDados, UPDSComponenteCombate* InDono, const FVector& Direcao)
{
    Dados = InDados;
    Dono = InDono;
    bIniciado = true;
    if (Luz)
    {
        Luz->SetIntensity(IntensidadeDaLuz);
    }

    if (AActor* QuemDisparou = InDono ? InDono->GetOwner() : nullptr)
    {
        Esfera->IgnoreActorWhenMoving(QuemDisparou, true);
    }
    Movimento->Velocity = Direcao.GetSafeNormal() * Dados.Velocidade;
    Esfera->OnComponentBeginOverlap.AddDynamic(this, &APDSProjetil::QuandoEncostar);
    Movimento->OnProjectileStop.AddDynamic(this, &APDSProjetil::QuandoParar);

    if (SomDeDisparo)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeDisparo, GetActorLocation());
    }

    // Quem já estava encostado na hora do disparo (inimigo colado no Long) também é acertado.
    TArray<AActor*> JaEncostados;
    Esfera->GetOverlappingActors(JaEncostados);
    for (AActor* Encostado : JaEncostados)
    {
        if (TentarAcertar(Encostado))
        {
            return;
        }
    }
}

void APDSProjetil::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bIniciado || bAcabou)
    {
        return;
    }
    if (!AvancarProjetil(Dados, DeltaSeconds))
    {
        Explodir(GetActorLocation());
        return;
    }
    if (Luz && Tremeluzir > 0.f)
    {
        Relogio += DeltaSeconds;
        const float Ruido = FMath::PerlinNoise1D(Relogio * 12.f);   // -1 a 1
        Luz->SetIntensity(IntensidadeDaLuz * (1.f + Ruido * Tremeluzir));
    }
}

void APDSProjetil::QuandoEncostar(UPrimitiveComponent* Componente, AActor* Outro, UPrimitiveComponent* OutroComponente,
    int32 IndiceDoCorpo, bool bDeVarredura, const FHitResult& Varredura)
{
    TentarAcertar(Outro);
}

void APDSProjetil::QuandoParar(const FHitResult& Batida)
{
    if (!bAcabou)
    {
        Explodir(Batida.ImpactPoint);
    }
}

bool APDSProjetil::TentarAcertar(AActor* Outro)
{
    if (!bIniciado || bAcabou || !Outro)
    {
        return false;
    }
    UPDSComponenteCombate* Alvo = Outro->FindComponentByClass<UPDSComponenteCombate>();
    if (!Alvo || !Alvo->EstaVivo())
    {
        return false;
    }
    const ELado LadoDoAlvo = Alvo->Lado == EPDSLado::Jogador ? ELado::Jogador : ELado::Inimigo;
    if (LadoDoAlvo == Dados.Lado)
    {
        return false;
    }
    // Caído no chão não é acertado (como no protótipo).
    if (Alvo->GetEstado() == EPDSEstado::Caido || Alvo->GetEstado() == EPDSEstado::Levantando)
    {
        return false;
    }

    // A origem do golpe é o próprio projétil: o alvo é empurrado no sentido em que o fogo vinha, e a defesa
    // segura se o fogo chega pela frente, mesmo que quem disparou esteja de lado.
    const FAcertoResultado Resultado = Alvo->ReceberGolpe(AcertoDoProjetil(Dados), this);
    Alvo->Congelar(Dados.Congela);
    if (UPDSComponenteCombate* QuemDisparou = Dono.Get())
    {
        QuemDisparou->RegistrarAcertoDeProjetil(Outro, Resultado);
    }
    Explodir(GetActorLocation());
    return true;
}

void APDSProjetil::Explodir(const FVector& Local)
{
    if (bAcabou)
    {
        return;
    }
    bAcabou = true;
    if (EfeitoDeImpacto)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoDeImpacto, Local, GetActorRotation());
    }
    if (SomDeImpacto)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeImpacto, Local);
    }
    Destroy();
}

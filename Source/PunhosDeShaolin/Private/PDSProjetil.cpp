// PUNHOS DE SHAOLIN — projétil. Ver PDSProjetil.h.
#include "PDSProjetil.h"
#include "PDSAvisoDeGolpe.h"
#include "PDSSubsistemaLuta.h"

#include "PunhosDeShaolin.h"
#include "Components/DecalComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSArmaNoChao.h"
#include "PDSComponenteCombate.h"
#include "PDSComponenteSangue.h"
#include "PDSDiretorDaFase.h"
#include "PDSLutador.h"
#include "PDSPortaDosSelos.h"
#include "PDSRastroDeBrasa.h"
#include "PDSVaso.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
// O tiro rente ao chão sobe e desce este tanto (cm) de um quadro para o outro; no disparo, desce da mão até o chão.
constexpr double DegrauDoTiro = 45.0;
constexpr double DescidaDoDisparo = 300.0;
constexpr float AbrirDaMarcaNoCaminho = 0.08f;      // s
} // namespace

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
    Esfera->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);   // os vasos: o poder quebra e segue
    Esfera->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
    Esfera->SetGenerateOverlapEvents(true);
    RootComponent = Esfera;

    Movimento = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movimento"));
    Movimento->UpdatedComponent = Esfera;
    Movimento->InitialSpeed = 0.f;           // a velocidade vem da tabela, em Iniciar
    Movimento->ProjectileGravityScale = 0.f;
    Movimento->bRotationFollowsVelocity = true;
    Movimento->bShouldBounce = false;

    Malha = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malha"));
    Malha->SetupAttachment(Esfera);
    Malha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Malha->SetGenerateOverlapEvents(false);

    Efeito = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Efeito"));
    Efeito->SetupAttachment(Esfera);

    // Luz de fogo: quente, para o Lumen pintar o cenário por onde passa. Sem sombra por padrão (bLuzComSombra).
    Luz = CreateDefaultSubobject<UPointLightComponent>(TEXT("Luz"));
    Luz->SetupAttachment(Esfera);
    Luz->SetLightColor(FLinearColor(1.f, 0.45f, 0.15f));
    Luz->SetIntensity(20000.f);
    Luz->SetAttenuationRadius(700.f);
    Luz->SetCastShadows(false);
}

FVector APDSProjetil::GetRumo() const
{
    return Movimento ? Movimento->Velocity.GetSafeNormal2D() : FVector::ZeroVector;
}

bool APDSProjetil::LerAmeaca(const FVector& Monge, float& Restante, float& Total) const
{
    if (!bIniciado || bAcabou || Dados.Lado != ELado::Inimigo || !Movimento || !Esfera)
    {
        return false;
    }
    const FVector Aqui = GetActorLocation();
    const FVector Velocidade = Movimento->Velocity;
    const float RaioDoAcerto = Esfera->GetScaledSphereRadius() + PDS::Regras::RaioDoMongeNoAviso;
    float Tempo = 0.f;
    if (!PDS::Regras::ProjetilVemNoMonge({static_cast<float>(Aqui.X), static_cast<float>(Aqui.Y)},
            {static_cast<float>(Velocidade.X), static_cast<float>(Velocidade.Y)},
            {static_cast<float>(Monge.X), static_cast<float>(Monge.Y)}, RaioDoAcerto, Tempo))
    {
        return false;
    }
    Restante = Tempo;
    Total = PreparoDoDisparo + static_cast<float>(GetGameTimeSinceCreation()) + Tempo;
    return true;
}

void APDSProjetil::Iniciar(const FProjetil& InDados, UPDSComponenteCombate* InDono, const FVector& Direcao)
{
    Dados = InDados;
    Dono = InDono;
    GolpeDeOrigem = InDono ? InDono->GetNumeroDoGolpe() : INDEX_NONE;
    PreparoDoDisparo = InDono ? FMath::Max(0.f, InDono->GetGolpeAtual().Inicio) : 0.f;
    bIniciado = true;
    if (Luz)
    {
        // Flecha e faca não brilham: com intensidade 0 a luz nem entra na cena.
        Luz->SetIntensity(IntensidadeDaLuz);
        Luz->SetCastShadows(bLuzComSombra);
        Luz->SetVisibility(IntensidadeDaLuz > 0.f);
    }

    if (AActor* QuemDisparou = InDono ? InDono->GetOwner() : nullptr)
    {
        Esfera->IgnoreActorWhenMoving(QuemDisparou, true);
    }
    Movimento->Velocity = Direcao.GetSafeNormal() * Dados.Velocidade;
    Esfera->OnComponentBeginOverlap.AddDynamic(this, &APDSProjetil::QuandoEncostar);
    Movimento->OnProjectileStop.AddDynamic(this, &APDSProjetil::QuandoParar);
    if (bRenteAoChao)
    {
        UltimaMarca = GetActorLocation();       // onde o golpe bateu já há marca: a primeira do caminho vem adiante
        SeguirOChao(DescidaDoDisparo);
    }

    AcenderORastro();
    if (SomDeDisparo)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeDisparo, GetActorLocation());
    }
    // O tiro de inimigo que sai de fora da tela vira legenda.
    if (Dados.Lado == ELado::Inimigo)
    {
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("projetil"), GetActorLocation(), true);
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

void APDSProjetil::AcenderORastro()
{
    APDSLutador* const Monge = RastroDeBrasa && Dados.Lado == ELado::Jogador && Dono.IsValid() ? Cast<APDSLutador>(Dono->GetOwner()) : nullptr;
    const UPDSInstanciaDoJogo* const Instancia = Monge ? UPDSInstanciaDoJogo::Obter(this) : nullptr;
    if (!Instancia || !Instancia->TemHabilidade(APDSDiretorDaFase::IndiceDoJogador(Monge), TEXT("rastroDeBrasa")))
    {
        return;
    }
    FActorSpawnParameters Parametros;
    Parametros.Owner = Monge;
    Parametros.Instigator = Monge;      // quem morre no fogo é do monge que o soltou
    Parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    Brasa = GetWorld()->SpawnActor<APDSRastroDeBrasa>(RastroDeBrasa, GetActorLocation(), FRotator::ZeroRotator, Parametros);
    if (Brasa.IsValid())
    {
        Brasa->Passar(GetActorLocation());
    }
}

void APDSProjetil::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bIniciado || bAcabou)
    {
        return;
    }
    if (Brasa.IsValid())
    {
        Brasa->Passar(GetActorLocation());
    }
    if (!AvancarProjetil(Dados, DeltaSeconds))
    {
        // O que voltava e não alcançou a mão a tempo (o dono correu para longe) é pego sem explosão.
        if (Dados.Voltando)
        {
            bAcabou = true;
            Destroy();
            return;
        }
        Explodir(GetActorLocation());
        return;
    }
    if (Dados.VirouAgora)
    {
        Acertados.Reset();
    }
    if (Dados.Voltando)
    {
        Voltar();
        if (bAcabou)
        {
            return;
        }
    }
    if (bRenteAoChao && !SeguirOChao(DegrauDoTiro) && !bAcabou)
    {
        Explodir(GetActorLocation());
    }
    if (bAcabou)
    {
        return;
    }
    if (!GiroDaMalha.IsZero())
    {
        Malha->AddLocalRotation(GiroDaMalha * DeltaSeconds);
        // Roda em volta do meio dela, não do zero: o zero do bastão é onde a mão pega.
        if (const UStaticMesh* const Peca = Malha->GetStaticMesh())
        {
            const FTransform Lugar = Malha->GetRelativeTransform();
            Malha->SetRelativeLocation(-Lugar.TransformVector(Peca->GetBounds().Origin));
        }
    }
    if (Luz && Tremeluzir > 0.f && IntensidadeDaLuz > 0.f)
    {
        Relogio += DeltaSeconds;
        const float Ruido = FMath::PerlinNoise1D(Relogio * 12.f);   // -1 a 1
        Luz->SetIntensity(IntensidadeDaLuz * (1.f + Ruido * Tremeluzir));
    }
}

bool APDSProjetil::SeguirOChao(double Descida)
{
    const FVector Aqui = GetActorLocation();
    FHitResult Chao;
    const FCollisionQueryParams Consulta(TEXT("ChaoDoTiro"), false, this);
    if (!GetWorld()->LineTraceSingleByObjectType(Chao, Aqui + FVector(0.0, 0.0, DegrauDoTiro),
            Aqui - FVector(0.0, 0.0, AlturaDoChao + Descida), FCollisionObjectQueryParams(ECC_WorldStatic), Consulta))
    {
        return false;
    }
    SetActorLocation(FVector(Aqui.X, Aqui.Y, Chao.ImpactPoint.Z + AlturaDoChao));
    if (MarcaNoCaminho && FVector::DistSquared2D(Aqui, UltimaMarca) >= FMath::Square(EntreAsMarcas))
    {
        UltimaMarca = Aqui;
        UPDSComponenteSangue::PintarChao(*this, *MarcaNoCaminho, GetActorLocation(), RaioDaMarcaNoCaminho, GetRumo(), AbrirDaMarcaNoCaminho);
    }
    return true;
}

void APDSProjetil::QuandoEncostar(UPrimitiveComponent* Componente, AActor* Outro, UPrimitiveComponent* OutroComponente,
    int32 IndiceDoCorpo, bool bDeVarredura, const FHitResult& Varredura)
{
    // Peça móvel que bloqueia as outras (portão, porta que se mexe): a esfera só a sobrepõe por causa dos vasos, mas
    // o tiro para nela como na parede. Vaso (quebra e deixa seguir) e lutador ficam com o TentarAcertar; o que voa
    // pela física (membro cortado, destroço) não segura o tiro.
    if (Outro && OutroComponente && !Cast<APDSVaso>(Outro) && !Outro->FindComponentByClass<UPDSComponenteCombate>()
        && !OutroComponente->IsSimulatingPhysics()
        && OutroComponente->GetCollisionObjectType() == ECC_WorldDynamic
        && OutroComponente->GetCollisionResponseToChannel(ECC_WorldDynamic) == ECR_Block)
    {
        if (bIniciado && !bAcabou)
        {
            Explodir(GetActorLocation());
        }
        return;
    }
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
    // O poder do monge quebra o vaso no caminho e segue voando.
    if (APDSVaso* Vaso = Cast<APDSVaso>(Outro))
    {
        Vaso->Acertar(Dono.IsValid() && Dono->GetOwner() ? Dono->GetOwner() : static_cast<AActor*>(this), Dados.Lado == ELado::Jogador);
        return false;
    }
    // O poder que chega ao selo da Torre bate nele e segue até a porta.
    if (APDSSeloDaPorta* Selo = Cast<APDSSeloDaPorta>(Outro))
    {
        if (Dados.Lado == ELado::Jogador && Dados.Especial && !Acertados.Contains(Outro))
        {
            Acertados.Add(Outro);
            Selo->Bater(EGolpeDoSelo::Poder, Dono.Get());
        }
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

    // Quem já levou nesta ida (o que atravessa) ou já se esquivou dele não é acertado de novo.
    if (Acertados.Contains(Outro))
    {
        return false;
    }

    // A origem do golpe é o próprio projétil: o alvo é empurrado no sentido em que o fogo vinha, e a defesa
    // segura se o fogo chega pela frente, mesmo que quem disparou esteja de lado.
    const FAcertoResultado Resultado = Alvo->ReceberGolpe(AcertoDoProjetil(Dados), this);
    // Intocável (finalizando, renascendo) ou protegido: o fogo bate e não pega, como o golpe de perto. Congelar quem
    // finaliza atrasava a montagem e o roteiro dele, e o par saía de sincronia.
    const bool bPegou = !Resultado.Aparado && !(Resultado.Reacao == EReacao::Aguentou && Resultado.DanoAplicado <= 0.f);
    // Esquivou (o passo ainda corre): o tiro passa por ele e segue, como o golpe de perto que pega o vento.
    if (!bPegou && Alvo->GetEstado() == EPDSEstado::Esquivando)
    {
        Acertados.Add(Outro);
        return false;
    }
    if (bPegou)
    {
        Alvo->Congelar(Dados.Congela);
    }
    UPDSComponenteCombate* QuemDisparou = bPegou ? Dono.Get() : nullptr;
    if (QuemDisparou)
    {
        // O poder do monge conta como especial no estilo; só o golpe que soltou o tiro vale para emendar.
        QuemDisparou->RegistrarAcertoSemChi(Outro, Resultado, QuemDisparou->GetNumeroDoGolpe() == GolpeDeOrigem,
            Dados.Especial);
    }
    // O que atravessa (onda de pedra, bastão) segue em frente; os outros explodem no primeiro.
    if (Dados.Atravessa)
    {
        Acertados.Add(Outro);
        if (EfeitoDeImpacto)
        {
            UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoDeImpacto, Outro->GetActorLocation(), GetActorRotation()));
        }
        return false;
    }
    Explodir(GetActorLocation());
    return true;
}

// De volta para a mão de quem jogou (Bastão Eco): segue o dono e some ao chegar nele.
void APDSProjetil::Voltar()
{
    const UPDSComponenteCombate* QuemJogou = Dono.Get();
    const AActor* Mao = QuemJogou ? QuemJogou->GetOwner() : nullptr;
    if (!Mao)
    {
        Explodir(GetActorLocation());
        return;
    }
    const FVector Ate = Mao->GetActorLocation() + FVector(0.f, 0.f, 40.f);
    if (FVector::Dist(Ate, GetActorLocation()) < 100.f)
    {
        bAcabou = true;     // pegou de volta: sem explosão
        Destroy();
        return;
    }
    Movimento->Velocity = (Ate - GetActorLocation()).GetSafeNormal() * Dados.Velocidade;
}

void APDSProjetil::Explodir(const FVector& Local)
{
    if (bAcabou)
    {
        return;
    }
    bAcabou = true;
    if (Brasa.IsValid())
    {
        // O centro da esfera, e não o ponto da batida, que fica na face da parede.
        Brasa->Passar(GetActorLocation());
    }
    if (EfeitoDeImpacto)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoDeImpacto, Local, GetActorRotation()));
    }
    if (SomDeImpacto)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeImpacto, Local);
    }
    MarcarOChao(Local);
    UWorld* Mundo = GetWorld();
    if (ArmaQueSobra && Mundo)
    {
        // A arma volta onde o projétil está (o centro da esfera, fora da parede), não no ponto da batida, que fica
        // na superfície e a deixava meio enterrada.
        const FTransform Lugar(GetActorLocation());
        if (APDSArmaNoChao* NoChao = Mundo->SpawnActorDeferred<APDSArmaNoChao>(ArmaQueSobra, Lugar, nullptr, nullptr,
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
        {
            NoChao->IdDaArma = IdDaArmaQueSobra;
            NoChao->Usos = UsosDaArmaQueSobra;
            NoChao->bCaida = true;
            NoChao->FinishSpawning(Lugar);
        }
    }
    Apagar();
}

void APDSProjetil::MarcarOChao(const FVector& Local) const
{
    UWorld* Mundo = GetWorld();
    if (!MarcaNoChao || !Mundo)
    {
        return;
    }
    // Só o chão perto: um estouro no alto não queima nada.
    FHitResult Chao;
    FCollisionQueryParams Consulta;
    Consulta.AddIgnoredActor(this);
    if (!Mundo->LineTraceSingleByObjectType(Chao, Local + FVector(0.f, 0.f, 20.f), Local - FVector(0.f, 0.f, 250.f),
            FCollisionObjectQueryParams(ECC_WorldStatic), Consulta))
    {
        return;
    }
    // Estourou na parede: a busca começa dentro dela, e a marca, que é projetada para baixo, sairia nela como uma faixa.
    if (Chao.bStartPenetrating || Chao.ImpactNormal.Z < 0.7f)
    {
        return;
    }
    const FRotator ParaBaixo(-90.f, FMath::FRandRange(0.f, 360.f), 0.f);
    if (UDecalComponent* Marca = UGameplayStatics::SpawnDecalAtLocation(Mundo, MarcaNoChao,
            FVector(20.f, RaioDaMarca, RaioDaMarca), Chao.ImpactPoint, ParaBaixo))
    {
        Marca->SetFadeScreenSize(0.f);
        Marca->SetFadeOut(3.f, 2.f);
    }
}

void APDSProjetil::Apagar()
{
    if (!Efeito || !Efeito->GetAsset())
    {
        Destroy();
        return;
    }
    Esfera->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Movimento->StopMovementImmediately();
    Movimento->SetComponentTickEnabled(false);
    Luz->SetVisibility(false);
    Malha->SetVisibility(false);
    Efeito->Deactivate();
    SetLifeSpan(1.5f);
}

void APDSProjetil::DeixarArma(TSubclassOf<APDSArmaNoChao> Classe, FName Id, int32 Usos)
{
    ArmaQueSobra = Classe;
    IdDaArmaQueSobra = Id;
    UsosDaArmaQueSobra = Usos;
}

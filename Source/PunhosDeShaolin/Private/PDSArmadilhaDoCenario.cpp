// PUNHOS DE SHAOLIN — armadilha do cenário. Ver PDSArmadilhaDoCenario.h.
#include "PDSArmadilhaDoCenario.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CollisionQueryParams.h"
#include "Engine/HitResult.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSComponenteCombate.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

namespace
{
// Dano que mata qualquer inimigo comum (o piso de vida do chefe segura, e o núcleo só manda matar inimigo comum).
constexpr float DanoQueMata = 100000.f;
// Escadaria: o pulinho de cada degrau (cm/s para cima), para o corpo seguir rolando até o pé da escada.
constexpr float SubidaNaEscada = 250.f;
// Troncos: quantas voltas o tronco dá por segundo (só a imagem).
constexpr float GirosDoTroncoPorSegundo = 1.5f;
// Escadaria: sem tocar os degraus por mais que isto, a próxima vez é outra queda (zera a conta de degraus).
constexpr float TempoQueEncerraAQueda = 1.f;
// Troncos: o mínimo que o tronco empurra quem atropela, no sentido em que rola (cm/s).
constexpr float RecuoDoTronco = 500.f;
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

    Tronco = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tronco"));
    Tronco->SetupAttachment(Area);
    Tronco->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Tronco->SetVisibility(false);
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
    if (Dados.Rola > 0.f && LegendaDoGolpe == FName(TEXT("trovao")))
    {
        UE_LOG(LogPunhos, Warning, TEXT("Armadilha %s: tronco com a legenda 'trovao' no golpe; trocar LegendaDoGolpe no BP."), *GetName());
    }
    if (EfeitoParado)
    {
        Parado = UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoParado, Area, NAME_None, FVector::ZeroVector, FRotator::ZeroRotator,
            EAttachLocation::KeepRelativeOffset, false));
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
        AcenderAviso();
        break;
    case EEventoDoRaio::Cair:
        if (Dados.Rola > 0.f)
        {
            SoltarTronco();
        }
        else
        {
            CairORaio();
        }
        break;
    case EEventoDoRaio::Nada:
        break;
    }
    if (bTroncoRolando)
    {
        AvancarTronco(DeltaSeconds);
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
    if (bQuebrada || !Combate || !Combate->EstaVivo() || !Mundo)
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
    // Escadaria: os degraus contam enquanto ele segue rolando; parou mais de um segundo, é outra queda.
    int32& Degraus = DegrausNaQueda.FindOrAdd(Ator);
    if (Contato.DesdeOUltimo > TempoQueEncerraAQueda)
    {
        Degraus = 0;
    }
    Contato.Degraus = Degraus;
    const FEfeitoDaArmadilha Efeito = TocarArmadilha(Dados, Contato);
    if (Efeito.Nada)
    {
        return;
    }
    UltimoToque.Add(Ator, Agora);

    // Quem jogou: lido antes do golpe (o golpe muda o estado e esquece o arremessador).
    UPDSComponenteCombate* QuemJogou = Efeito.DaEstilo ? Combate->GetQuemMeJogou() : nullptr;
    const FVector Onde = Ator->GetActorLocation();

    // Pegou: o golpe do cenário entrou (não estava intocável nem com a proteção do chefe).
    bool bPegou = !Combate->EstaIntocavelOuProtegido();
    if (Efeito.Acerto.Dano > 0.f)
    {
        FAcertoEntrada Entrada = Efeito.Acerto;
        if (Efeito.Mata)
        {
            Entrada.Dano = DanoQueMata;
        }
        const FAcertoResultado Resultado = Combate->ReceberGolpe(Entrada, this);
        bPegou = Resultado.DanoAplicado > 0.f || Resultado.Reacao != EReacao::Aguentou;
    }
    if (bPegou && Efeito.Preso > 0.f && Combate->EstaVivo())
    {
        // No voo (correntes): enroscado; andando (raízes): preso de pé.
        if (Efeito.Enroscou)
        {
            Combate->Enroscar(Efeito.Preso);
        }
        else
        {
            Combate->Prender(Efeito.Preso);
        }
    }
    if (bPegou && Efeito.Desce > 0.f && Combate->EstaVivo())
    {
        ++Degraus;
        Rolar(Ator, Efeito.Desce);
    }
    if (!bPegou)
    {
        QuemJogou = nullptr;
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
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoToque, Onde));
    }
    if (SomDoToque)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoToque, Onde);
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("armadilha"), Onde, true);
    }
    AoCairNaArmadilha.Broadcast(Ator, Efeito.Mata);
    if (Efeito.Quebrou)
    {
        Quebrar();
    }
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
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDaBadalada, GetActorLocation()));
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
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoRaio, GetActorLocation()));
    }
    if (SomDoRaio)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoRaio, GetActorLocation());
        if (!LegendaDoGolpe.IsNone())
        {
            UPDSSubsistemaLuta::LegendarPor(this, LegendaDoGolpe, GetActorLocation());
        }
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

void APDSArmadilhaDoCenario::AcenderAviso()
{
    if (EfeitoDaMarca && !Marca)
    {
        Marca = UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDaMarca, Area, NAME_None, FVector::ZeroVector,
            FRotator::ZeroRotator, EAttachLocation::KeepRelativeOffset, false));
    }
    // O aviso dos troncos vem de onde o tronco sai.
    const FVector Onde = Dados.Rola > 0.f ? GetActorTransform().TransformPosition(InicioDoTronco) : GetActorLocation();
    if (SomDoAviso)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoAviso, Onde);
        if (!LegendaDoAviso.IsNone())
        {
            UPDSSubsistemaLuta::LegendarPor(this, LegendaDoAviso, Onde);
        }
    }
}

void APDSArmadilhaDoCenario::Quebrar()
{
    if (bQuebrada)
    {
        return;
    }
    bQuebrada = true;
    PararTronco();
    ApagarMarca();
    Malha->SetVisibility(false);
    if (Parado)
    {
        Parado->Deactivate();
        Parado = nullptr;
    }
    Area->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetActorTickEnabled(false);
    UWorld* Mundo = GetWorld();
    if (EfeitoDaQuebra && Mundo)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDaQuebra, GetActorLocation()));
    }
    if (SomDaQuebra)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDaQuebra, GetActorLocation());
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("vidro"), GetActorLocation());
    }
}

void APDSArmadilhaDoCenario::Rolar(AActor* Ator, float Desce)
{
    ACharacter* Personagem = Cast<ACharacter>(Ator);
    if (!Personagem)
    {
        return;
    }
    // Escada abaixo é a frente da armadilha, no plano; o pulinho mantém o corpo no ar de degrau em degrau.
    const FVector Abaixo = GetActorForwardVector().GetSafeNormal2D();
    Personagem->LaunchCharacter(Abaixo * Desce + FVector(0.f, 0.f, SubidaNaEscada), true, true);
}

void APDSArmadilhaDoCenario::SoltarTronco()
{
    ApagarMarca();
    bTroncoRolando = true;
    DesdeQueSoltou = 0.f;
    AtropeladosNestaPassada.Reset();
    Tronco->SetRelativeLocation(InicioDoTronco);
    Tronco->SetVisibility(true);
    if (SomDoRaio)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoRaio, GetActorTransform().TransformPosition(InicioDoTronco));
        if (!LegendaDoGolpe.IsNone())
        {
            UPDSSubsistemaLuta::LegendarPor(this, LegendaDoGolpe, GetActorTransform().TransformPosition(InicioDoTronco));
        }
    }
}

void APDSArmadilhaDoCenario::AvancarTronco(float DeltaSeconds)
{
    DesdeQueSoltou += DeltaSeconds;
    UWorld* Mundo = GetWorld();
    if (!Mundo || !TroncoRolando(Dados, DesdeQueSoltou))
    {
        PararTronco();
        return;
    }
    const float Fracao = FMath::Clamp(FracaoDoTronco(Dados, DesdeQueSoltou), 0.f, 1.f);
    const FVector Relativo = FMath::Lerp(InicioDoTronco, FimDoTronco, Fracao);
    Tronco->SetRelativeLocation(Relativo);
    Tronco->AddLocalRotation(FRotator(-360.f * GirosDoTroncoPorSegundo * DeltaSeconds, 0.f, 0.f));
    const FVector Onde = GetActorTransform().TransformPosition(Relativo);

    TArray<FOverlapResult> Sobrepostos;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSTronco), false, this);
    Mundo->OverlapMultiByObjectType(Sobrepostos, Onde, FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn),
        FCollisionShape::MakeSphere(RaioDoTronco), Parametros);
    const FAcertoEntrada Pancada = AcertoDoRaio(Dados);
    for (const FOverlapResult& Sobreposto : Sobrepostos)
    {
        AActor* Ator = Sobreposto.GetActor();
        if (!Ator || AtropeladosNestaPassada.Contains(Ator))
        {
            continue;
        }
        UPDSComponenteCombate* Combate = Ator->FindComponentByClass<UPDSComponenteCombate>();
        if (!Combate || !Combate->EstaVivo())
        {
            continue;
        }
        if (Combate->Lado == EPDSLado::Jogador && !Dados.AfetaMonges)
        {
            continue;
        }
        // Atrás de parede ou embaixo do piso, o tronco não pega.
        FHitResult Parede;
        FCollisionQueryParams ParametrosDaParede(SCENE_QUERY_STAT(PDSTroncoParede), false, this);
        ParametrosDaParede.AddIgnoredActor(Ator);
        if (Mundo->LineTraceSingleByChannel(Parede, Onde, Ator->GetActorLocation(), ECC_WorldStatic, ParametrosDaParede))
        {
            continue;
        }
        AtropeladosNestaPassada.Add(Ator);
        const FAcertoResultado Resultado = Combate->ReceberGolpe(Pancada, this);
        // O tronco joga para onde rola, não para longe do centro da encosta.
        ACharacter* Personagem = Cast<ACharacter>(Ator);
        if (Personagem && Combate->EstaVivo() && Resultado.VelocidadeVertical > 0.f)
        {
            const FVector Sentido = GetActorTransform().TransformVector(FimDoTronco - InicioDoTronco).GetSafeNormal2D();
            Personagem->LaunchCharacter(Sentido * FMath::Max(Resultado.VelocidadeHorizontal, RecuoDoTronco)
                + FVector(0.f, 0.f, Resultado.VelocidadeVertical), true, true);
        }
        if (EfeitoDoToque)
        {
            UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoToque, Ator->GetActorLocation()));
        }
        AoCairNaArmadilha.Broadcast(Ator, false);
    }
}

void APDSArmadilhaDoCenario::PararTronco()
{
    bTroncoRolando = false;
    if (Tronco)
    {
        Tronco->SetVisibility(false);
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

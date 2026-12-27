// PUNHOS DE SHAOLIN — armadilha do cenário. Ver PDSArmadilhaDoCenario.h.
#include "PDSArmadilhaDoCenario.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "CollisionQueryParams.h"
#include "Engine/HitResult.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSAnuncios.h"
#include "PDSBonecoDeTreino.h"
#include "PDSDiretorDaFase.h"
#include "PDSIds.h"
#include "PDSInimigo.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSComponenteCombate.h"
#include "PDSComponenteCorpo.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "Engine/StaticMesh.h"
#include "Sound/SoundBase.h"

using namespace PDS::Regras;

namespace
{
// Dano que mata qualquer inimigo comum (o piso de vida do chefe segura, e o núcleo só manda matar inimigo comum).
constexpr float DanoQueMata = 100000.f;
// Troncos: quantas voltas o tronco dá por segundo (só a imagem).
constexpr float GirosDoTroncoPorSegundo = 1.5f;
// Escadaria: sem tocar os degraus por mais que isto, a próxima vez é outra queda (zera a conta de degraus).
constexpr float TempoQueEncerraAQueda = 1.f;
// Troncos: o mínimo que o tronco empurra quem atropela, no sentido em que rola (cm/s).
constexpr float RecuoDoTronco = 500.f;
// Abismo e beirada: o PontoDeVolta ocupado (quatro monges caindo juntos) tenta a esta distância, em volta (cm).
constexpr float AfastarNaVolta = 90.f;
// Raio, troncos e ritual: o som, a legenda e o clarão do relógio só tocam a até isto da câmera (cm). O golpe vale
// sempre; o que fica longe da luta não enche a tela de legendas.
constexpr float DistanciaDosEfeitosDoRelogio = 4000.f;
// Raízes: quanto levam para sair do chão e para voltar (s).
constexpr float SubidaNoPe = 0.12f;
constexpr float DescidaDoPe = 0.35f;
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
    // Só o raio troveja: os troncos e o ritual que ficaram com a legenda padrão mostram "[trovão]" sem trovão.
    if (Dados.Ciclo > 0.f && !MesmoId(Dados.Id, "raio") && LegendaDoGolpe == FName(TEXT("trovao")))
    {
        UE_LOG(LogPunhos, Warning, TEXT("Armadilha %s (%s): legenda 'trovao' no golpe; trocar LegendaDoGolpe no BP."),
            *GetName(), *IdDaArmadilha.ToString());
    }
    Malha->SetVisibility(!bApagada);
    if (!bApagada)
    {
        LigarEfeitoParado();
    }
}

void APDSArmadilhaDoCenario::LigarEfeitoParado()
{
    if (EfeitoParado)
    {
        // Sem a escala do perfil (o portátil): o efeito parado mostra a área que pega (o fogo do braseiro).
        Parado = UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoParado, Area, NAME_None, FVector::ZeroVector, FRotator::ZeroRotator,
            EAttachLocation::KeepRelativeOffset, false);
    }
}

void APDSArmadilhaDoCenario::Acender()
{
    if (bApagada)
    {
        bApagada = false;
        Malha->SetVisibility(true);
        LigarEfeitoParado();
    }
}

bool APDSArmadilhaDoCenario::HoraDeRolar()
{
    if (QuandoRola == EPDSQuandoRola::Sempre)
    {
        return true;
    }
    if (!Diretor.IsValid())
    {
        for (TActorIterator<APDSDiretorDaFase> It(GetWorld()); It; ++It)
        {
            Diretor = *It;
            break;
        }
    }
    const bool bHora = Diretor.IsValid() && (QuandoRola == EPDSQuandoRola::NaCorrida ? Diretor->EstaNaCorrida() : Diretor->GetChefeMenor() != nullptr);
    if (!bHora)
    {
        Relogio = ComecarRaio(Dados, Desfase);
    }
    return bHora;
}

void APDSArmadilhaDoCenario::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bTemDados || bApagada)
    {
        return;
    }
    // Nas cenas da história e na cena final do chefe, o cenário espera: o relógio do raio para, ninguém queima nem é
    // lançado enquanto os botões estão travados, e o tronco que rolava some (a câmera está na cena).
    const UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    if (Luta && (Luta->HistoriaRodando() || Luta->CenaFinalRodando()))
    {
        if (bTroncoRolando)
        {
            PararTronco();
        }
        return;
    }

    AvancarNosPes(DeltaSeconds);

    // O raio da torre anda no relógio dele.
    switch (HoraDeRolar() ? AvancarRaio(Dados, Relogio, DeltaSeconds) : EEventoDoRaio::Nada)
    {
    case EEventoDoRaio::AcenderMarca:
        AcenderAviso();
        if (APDSInimigo* Dono = QuandoRola == EPDSQuandoRola::NoChefeMenor ? Diretor->GetChefeMenor() : nullptr)
        {
            // A pancada no chão é o sinal: se ele está livre, bate; se está apanhando, o tronco vem assim mesmo.
            Dono->Combate->IniciarGolpe(TEXT("pancada"));
        }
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
    // Quem ainda nem viu o grupo vive ali e sabe onde não pisar: a armadilha não o acorda (o acampamento tem raízes no meio).
    const APDSInimigo* Quieto = Cast<APDSInimigo>(Combate->GetOwner());
    if (Quieto && Quieto->EstaDistraido() && Combate->GetEstado() == EPDSEstado::Livre)
    {
        return;
    }
    const double Agora = Mundo->GetTimeSeconds();
    const EPDSEstado EstadoDaVitima = Combate->GetEstado();
    FContato Contato;
    Contato.Como = Combate->ComoEstaChegando();
    Contato.Lado = Combate->Lado == EPDSLado::Jogador ? ELado::Jogador : ELado::Inimigo;
    Contato.Chefe = Combate->EhChefe();
    Contato.Levantando = EstadoDaVitima == EPDSEstado::Levantando;
    Contato.NoAgarrao = EstadoDaVitima == EPDSEstado::Agarrando || EstadoDaVitima == EPDSEstado::Agarrado;
    if (const double* Ultimo = UltimoToque.Find(Ator))
    {
        Contato.DesdeOUltimo = static_cast<float>(Agora - *Ultimo);
    }
    if (const double* UltimoNoVoo = UltimoVoo.Find(Ator))
    {
        Contato.DesdeOUltimoVoo = static_cast<float>(Agora - *UltimoNoVoo);
    }
    // Escadaria: os degraus contam enquanto ele segue rolando; parou mais de um segundo, é outra queda.
    int32& Degraus = DegrausNaQueda.FindOrAdd(Ator);
    if (Contato.DesdeOUltimo > TempoQueEncerraAQueda)
    {
        Degraus = 0;
    }
    Contato.Degraus = Degraus;
    const FEfeitoDaArmadilha Efeito = TocarArmadilha(Dados, Contato);
    // Abismo e beirada (os que têm PontoDeVolta): ninguém fica no vão, chegue como chegar (andando, empurrado pelo
    // grito, de novo antes da recarga).
    const bool bVao = !PontoDeVolta.IsNearlyZero();
    if (Efeito.Nada)
    {
        if (bVao)
        {
            TirarDoVao(Ator, *Combate);
        }
        return;
    }
    UltimoToque.Add(Ator, Agora);
    if (Efeito.DoVoo)
    {
        UltimoVoo.Add(Ator, Agora);
    }

    // Quem jogou: lido antes do golpe (o golpe muda o estado e esquece o arremessador).
    UPDSComponenteCombate* QuemJogou = Efeito.DaEstilo ? Combate->GetQuemMeJogou() : nullptr;
    const FVector Onde = Ator->GetActorLocation();

    // Pegou: o golpe do cenário entrou (não estava intocável nem com a proteção do chefe).
    bool bPegou = !Combate->EstaIntocavelOuProtegido();
    if (Efeito.Acerto.Dano > 0.f)
    {
        FAcertoEntrada Entrada = Efeito.Acerto;
        Entrada.NoVao = bVao;
        if (Efeito.Mata)
        {
            Entrada.Dano = DanoQueMata;
        }
        const FAcertoResultado Resultado = Combate->ReceberGolpe(Entrada, this);
        bPegou = Resultado.DanoAplicado > 0.f || Resultado.Reacao != EReacao::Aguentou;
    }
    if (bPegou && Efeito.Preso > 0.f && Combate->EstaVivo())
    {
        // No voo (correntes): enroscado; andando (raízes): preso de pé. As raízes não tiram o tonto (a finalização).
        if (Efeito.Enroscou)
        {
            Combate->Enroscar(Efeito.Preso);
        }
        else if (Combate->GetEstado() != EPDSEstado::Tonto)
        {
            Combate->Prender(Efeito.Preso);
            SubirNoPe(*Ator, Efeito.Preso);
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
        // O boneco da sala de treino dá o estilo (para treinar), mas não conta para a conquista.
        const int32 Pontos = QuemJogou->GanharEstilo(Dados, !Ator->IsA<APDSBonecoDeTreino>());
        if (Pontos > 0)
        {
            AoEstilo.Broadcast(QuemJogou->GetOwner(), Pontos);
            if (UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>())
            {
                Luta->Anunciar(EPDSAnuncio::Estilo, FText::FromString(UTF8_TO_TCHAR(TextoDoEstilo(Pontos).c_str())), QuemJogou->GetOwner());
            }
        }
    }

    // O monge (e o chefe) que caiu no vão volta pela beirada, com o dano já levado.
    if (bVao)
    {
        TirarDoVao(Ator, *Combate);
    }

    // O vitral quebra com quem bate nele, mesmo intocável; o resto (faíscas, som, aviso) só quando o golpe pegou.
    if (bPegou)
    {
        if (EfeitoDoToque)
        {
            UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoToque, Onde));
        }
        // O sangue do toque (as estacas) respeita a opção de sangue do menu.
        const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
        if (EfeitoDeSangueDoToque && (!Instancia || Instancia->QuerSangue()))
        {
            UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDeSangueDoToque, Onde));
        }
        // Escadaria: o som e o aviso só no primeiro degrau da queda (não oito vezes por queda).
        const bool bDegrauSeguinte = Efeito.Desce > 0.f && Contato.Degraus > 0;
        if (SomDoToque && !bDegrauSeguinte)
        {
            UGameplayStatics::PlaySoundAtLocation(this, SomDoToque, Onde);
            UPDSSubsistemaLuta::LegendarPor(this, TEXT("armadilha"), Onde, true);
        }
        if (!bDegrauSeguinte)
        {
            AoCairNaArmadilha.Broadcast(Ator, Efeito.Mata && !Combate->EstaVivo());
        }
    }
    if (Efeito.Quebrou)
    {
        Quebrar();
    }
}

void APDSArmadilhaDoCenario::TirarDoVao(AActor* Ator, UPDSComponenteCombate& Combate)
{
    // Só quem está caindo: de pé na terra, na beira da caixa, ninguém é tirado. No agarrão, quem segura está na terra
    // e o preso está na mão dele: o arremesso decide.
    ACharacter* Personagem = Cast<ACharacter>(Ator);
    UCharacterMovementComponent* Movimento = Personagem ? Personagem->GetCharacterMovement() : nullptr;
    const EPDSEstado EstadoNoVao = Combate.GetEstado();
    if (!Movimento || !Movimento->IsFalling() || !Combate.EstaVivo() || EstadoNoVao == EPDSEstado::Agarrando
        || EstadoNoVao == EPDSEstado::Agarrado)
    {
        return;
    }
    // O inimigo comum que cai no vão morre ali (sem ficar caindo até o fim do mundo): os pontos, o item e o bestiário
    // vêm como de qualquer morte, e os pontos vão para quem o empurrou (o cenário não tem combate).
    if (Combate.Lado == EPDSLado::Inimigo && !Combate.EhChefe())
    {
        // Mesmo o que chegou intocável (levantando de uma queda): o vão não tem volta para ele.
        Combate.PerderIntocavel();
        FAcertoEntrada Entrada = GolpeDoCenario(DanoQueMata, Dados.Natureza);
        Entrada.NoVao = true;
        Combate.ReceberGolpe(Entrada, this);
        return;
    }
    // O monge e o chefe voltam pela beirada, parados: sem o resto do voo nem o lançamento do golpe que levaram agora.
    Movimento->ClearAccumulatedForces();
    Movimento->StopMovementImmediately();
    // Com mais de um voltando ao mesmo tempo, o ponto pode estar ocupado: tenta em volta dele.
    const FVector Volta = GetActorTransform().TransformPosition(PontoDeVolta);
    const FVector Desvios[] = { FVector::ZeroVector, FVector(AfastarNaVolta, 0.f, 0.f), FVector(-AfastarNaVolta, 0.f, 0.f),
                                FVector(0.f, AfastarNaVolta, 0.f), FVector(0.f, -AfastarNaVolta, 0.f) };
    for (const FVector& Desvio : Desvios)
    {
        if (Ator->TeleportTo(Volta + Desvio, Ator->GetActorRotation()))
        {
            return;
        }
    }
    UE_LOG(LogPunhos, Warning, TEXT("Armadilha %s: %s não coube no PontoDeVolta; afastar o ponto da parede."),
        *GetName(), *Ator->GetName());
}

float APDSArmadilhaDoCenario::DistanciaDaBeira(const FVector& Onde) const
{
    const FVector Dentro = Area->GetComponentTransform().InverseTransformPositionNoScale(Onde);
    const FVector Meia = Area->GetScaledBoxExtent();
    return static_cast<float>(FVector2D(FMath::Max(0.0, FMath::Abs(Dentro.X) - Meia.X), FMath::Max(0.0, FMath::Abs(Dentro.Y) - Meia.Y)).Size());
}

void APDSArmadilhaDoCenario::ReceberFinalizado(AActor& Vitima)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo || !GetDados())
    {
        return;
    }
    const FVector Onde = Vitima.GetActorLocation();
    if (EfeitoDoToque)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoToque, Onde));
    }
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (EfeitoDeSangueDoToque && (!Instancia || Instancia->QuerSangue()))
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDeSangueDoToque, Onde));
    }
    if (SomDoToque)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoToque, Onde);
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("armadilha"), Onde, true);
    }
    if (Dados.RaioDoTonto > 0.f)
    {
        Badalar(Onde);
    }
    if (UPDSComponenteCorpo* Corpo = Vitima.FindComponentByClass<UPDSComponenteCorpo>())
    {
        Corpo->SoltarNoLugar(bSeguraOCorpo);
    }
    AoCairNaArmadilha.Broadcast(&Vitima, true);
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
        // Sem a escala do perfil: a onda mostra o alcance do tonto.
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDaBadalada, GetActorLocation());
    }
    if (SomDaBadalada)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDaBadalada, GetActorLocation());
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("sino"), GetActorLocation());
    }
    // Só os inimigos ficam tontos: o sino é a ferramenta dos monges. O chefe intocável (no grito, na fuga) ou protegido
    // não cambaleia: a badalada não corta o grito.
    const float RaioAoQuadrado = Dados.RaioDoTonto * Dados.RaioDoTonto;
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        UPDSComponenteCombate* Combate = It->FindComponentByClass<UPDSComponenteCombate>();
        if (Combate && Combate->Lado == EPDSLado::Inimigo && !Combate->EstaIntocavelOuProtegido()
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
    const bool bPerto = PertoDaCamera(GetActorLocation());
    if (EfeitoDoRaio && bPerto)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(Mundo, EfeitoDoRaio, GetActorLocation()));
    }
    if (SomDoRaio && bPerto)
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
    // A marca se destrói sozinha quando apaga (bAutoDestroy): uma por ciclo, sem acumular componentes no ator.
    if (EfeitoDaMarca && !IsValid(Marca))
    {
        // Sem a escala do perfil (o portátil): a marca é o aviso de onde o golpe vem e não pode ficar mais fraca.
        Marca = UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDaMarca, Area, NAME_None, FVector::ZeroVector,
            FRotator::ZeroRotator, EAttachLocation::KeepRelativeOffset, true);
    }
    // O aviso dos troncos vem de onde o tronco sai.
    const FVector Onde = Dados.Rola > 0.f ? GetActorTransform().TransformPosition(InicioDoTronco) : GetActorLocation();
    if (SomDoAviso && PertoDaCamera(Onde))
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoAviso, Onde);
        if (!LegendaDoAviso.IsNone())
        {
            UPDSSubsistemaLuta::LegendarPor(this, LegendaDoAviso, Onde);
        }
    }
}

void APDSArmadilhaDoCenario::SubirNoPe(const AActor& Ator, float Segundos)
{
    if (!MalhaNoPe)
    {
        return;
    }
    UStaticMeshComponent* Peca = NewObject<UStaticMeshComponent>(this);
    Peca->SetStaticMesh(MalhaNoPe);
    Peca->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Peca->SetupAttachment(Area);
    Peca->SetUsingAbsoluteLocation(true);
    Peca->SetUsingAbsoluteRotation(true);
    Peca->SetUsingAbsoluteScale(true);
    Peca->RegisterComponent();
    FNoPe& Novo = NosPes.AddDefaulted_GetRef();
    Novo.Peca = Peca;
    Novo.Chao = Ator.GetActorLocation() - FVector(0.f, 0.f, Ator.GetSimpleCollisionHalfHeight());
    Novo.Fica = Segundos;
    // Cada uma para um lado, para não parecerem a mesma.
    Peca->SetWorldLocationAndRotation(Novo.Chao - FVector(0.f, 0.f, MalhaNoPe->GetBounds().BoxExtent.Z * 2.f),
        FRotator(0.f, 137.5f * NosPes.Num() + Ator.GetActorRotation().Yaw, 0.f));
}

void APDSArmadilhaDoCenario::AvancarNosPes(float DeltaSeconds)
{
    for (int32 I = NosPes.Num() - 1; I >= 0; --I)
    {
        FNoPe& Este = NosPes[I];
        UStaticMeshComponent* Peca = Este.Peca.Get();
        Este.Ha += DeltaSeconds;
        if (!Peca || !Peca->GetStaticMesh() || Este.Ha >= Este.Fica + DescidaDoPe)
        {
            if (Peca)
            {
                Peca->DestroyComponent();
            }
            NosPes.RemoveAt(I);
            continue;
        }
        const float Fora = FMath::Clamp(FMath::Min(Este.Ha / SubidaNoPe, (Este.Fica + DescidaDoPe - Este.Ha) / DescidaDoPe), 0.f, 1.f);
        const float Altura = Peca->GetStaticMesh()->GetBounds().BoxExtent.Z * 2.f;
        Peca->SetWorldLocation(Este.Chao - FVector(0.f, 0.f, Altura * (1.f - Fora)));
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
    // Deitado atravessado no caminho (o eixo Y da malha), seja qual for o sentido de Início a Fim: o giro do avanço
    // (em volta do Y da malha) fica então sempre no sentido em que rola.
    Tronco->SetWorldRotation(FRotationMatrix::MakeFromYZ(EixoDoTronco(), FVector::UpVector).Rotator());
    Tronco->SetVisibility(true);
    if (SomDoRaio && PertoDaCamera(GetActorTransform().TransformPosition(InicioDoTronco)))
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoRaio, GetActorTransform().TransformPosition(InicioDoTronco));
        if (!LegendaDoGolpe.IsNone())
        {
            UPDSSubsistemaLuta::LegendarPor(this, LegendaDoGolpe, GetActorTransform().TransformPosition(InicioDoTronco));
        }
    }
}

FVector APDSArmadilhaDoCenario::SentidoDoTronco() const
{
    const FVector Sentido = GetActorTransform().TransformVector(FimDoTronco - InicioDoTronco).GetSafeNormal2D();
    return Sentido.IsNearlyZero() ? GetActorForwardVector().GetSafeNormal2D() : Sentido;
}

FVector APDSArmadilhaDoCenario::EixoDoTronco() const
{
    return FVector::CrossProduct(FVector::UpVector, SentidoDoTronco()).GetSafeNormal();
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
    // Uma caixa do tamanho do tronco, atravessada no caminho: pega também quem está nas pontas.
    const FVector Sentido = SentidoDoTronco();
    Mundo->OverlapMultiByObjectType(Sobrepostos, Onde, FRotationMatrix::MakeFromXZ(Sentido, FVector::UpVector).ToQuat(),
        FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeBox(FVector(RaioDoTronco, LarguraDoTronco, RaioDoTronco)),
        Parametros);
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
        // Atrás de parede ou embaixo do piso, o tronco não pega. Só o cenário parado conta como parede (por tipo de
        // objeto: outro lutador ou um corpo no caminho não protege ninguém).
        FHitResult Parede;
        FCollisionQueryParams ParametrosDaParede(SCENE_QUERY_STAT(PDSTroncoParede), false, this);
        ParametrosDaParede.AddIgnoredActor(Ator);
        if (Mundo->LineTraceSingleByObjectType(Parede, Onde, Ator->GetActorLocation(), FCollisionObjectQueryParams(ECC_WorldStatic),
                ParametrosDaParede))
        {
            continue;
        }
        AtropeladosNestaPassada.Add(Ator);
        const FAcertoResultado Resultado = Combate->ReceberGolpe(Pancada, this);
        // O tronco joga para onde rola, não para longe do centro da encosta (também quem morreu nele).
        ACharacter* Personagem = Cast<ACharacter>(Ator);
        if (Personagem && Resultado.VelocidadeVertical > 0.f)
        {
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
    if (IsValid(Marca))
    {
        Marca->Deactivate();
    }
    Marca = nullptr;
}

bool APDSArmadilhaDoCenario::PertoDaCamera(const FVector& Onde) const
{
    // Uma câmera só para todos os monges: a do primeiro jogador basta.
    const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
    return !Camera || FVector::DistSquared(Camera->GetCameraLocation(), Onde) <= FMath::Square(DistanciaDosEfeitosDoRelogio);
}

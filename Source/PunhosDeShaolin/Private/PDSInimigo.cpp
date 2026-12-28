// PUNHOS DE SHAOLIN — o inimigo que luta de volta. Ver PDSInimigo.h.
#include "PDSInimigo.h"
#include "PDSCaminhoDoMestre.h"
#include "PDSArmadilha.h"
#include "PDSArmadilhaDoCenario.h"
#include "PDSDiretorDaFase.h"
#include "PDSLutador.h"

#include "AIController.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PDSComponenteCombate.h"
#include "PDSComponenteSangue.h"
#include "PDSComponenteSom.h"
#include "PDSComponenteCorpo.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "MotionWarpingComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "PDSAnimacaoFisica.h"
#include "Sound/SoundBase.h"
#include "PDSCerco.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

namespace
{
constexpr float TremorDoGrito = 1.4f;
constexpr float SustoDeQuemFoge = 0.6f;       // s parado, olhando o grupo, antes de correr
constexpr float AlcanceDoPosto = 420.f;        // cm: mais perto que isso, o atirador da passagem larga o posto

FDificuldade DificuldadeDaPartida(const UObject* Contexto)
{
    FDificuldade Base = FDificuldade::Normal();
    switch (UPDSInstanciaDoJogo::DificuldadeAtual(Contexto))
    {
    case EPDSDificuldade::Facil: Base = FDificuldade::Facil(); break;
    case EPDSDificuldade::Dificil: Base = FDificuldade::Dificil(); break;
    default: break;
    }
    return DificuldadeNoMestre(Base, UPDSInstanciaDoJogo::MestreNestaFase(Contexto));
}
EPDSEtapaDoChefe NaUnreal(EEtapaDoChefe Etapa)
{
    switch (Etapa)
    {
    case EEtapaDoChefe::Gritando: return EPDSEtapaDoChefe::Gritando;
    case EEtapaDoChefe::Furia: return EPDSEtapaDoChefe::Furia;
    case EEtapaDoChefe::Transformando: return EPDSEtapaDoChefe::Transformando;
    case EEtapaDoChefe::Protegido: return EPDSEtapaDoChefe::Protegido;
    case EEtapaDoChefe::Fugindo: return EPDSEtapaDoChefe::Fugindo;
    case EEtapaDoChefe::Rendido: return EPDSEtapaDoChefe::Rendido;
    case EEtapaDoChefe::Vencido: return EPDSEtapaDoChefe::Vencido;
    case EEtapaDoChefe::Normal: break;
    }
    return EPDSEtapaDoChefe::Normal;
}

EPDSCorpo NaUnreal(ECorpo Corpo)
{
    switch (Corpo)
    {
    case ECorpo::Pedra: return EPDSCorpo::Pedra;
    case ECorpo::Sombra: return EPDSCorpo::Sombra;
    case ECorpo::Carne: break;
    }
    return EPDSCorpo::Carne;
}
} // namespace

APDSInimigo::APDSInimigo()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);

    // Um AIController simples só para o movimento do personagem rodar; quem pensa é o cérebro do núcleo.
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    bUseControllerRotationYaw = false;
    UCharacterMovementComponent* Movimento = GetCharacterMovement();
    Movimento->bOrientRotationToMovement = true;
    Movimento->RotationRate = FRotator(0.f, 720.f, 0.f);
    Movimento->MaxWalkSpeed = 400.f;
    Movimento->BrakingDecelerationWalking = 2400.f;

    Combate = CreateDefaultSubobject<UPDSComponenteCombate>(TEXT("Combate"));
    Sangue = CreateDefaultSubobject<UPDSComponenteSangue>(TEXT("Sangue"));
    Som = CreateDefaultSubobject<UPDSComponenteSom>(TEXT("Som"));
    Corpo = CreateDefaultSubobject<UPDSComponenteCorpo>(TEXT("Corpo"));
    AjusteDoGolpe = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("AjusteDoGolpe"));
    AnimacaoFisica = CreateDefaultSubobject<UPDSAnimacaoFisica>(TEXT("AnimacaoFisica"));
    Combate->Lutador = IdDoLutador;
    Combate->Lado = EPDSLado::Inimigo;
    Combate->VidaMaxima = 30.f;
    // Voa mais devagar que o monge (5): é o que deixa o chute aéreo alcançar o lançado (PC-03, aprovado em 23/12/2026).
    Combate->GravidadeNoAr = 3.f;
}

void APDSInimigo::BeginPlay()
{
    // A tabela vem antes do BeginPlay do componente, que lê os golpes do lutador e enche a vida.
    AplicarTabela();
    Super::BeginPlay();
    Combate->AoMorrer.AddDynamic(this, &APDSInimigo::QuandoMorrer);
    Combate->AoReceber.AddDynamic(this, &APDSInimigo::QuandoReceber);
    if (bPeloAoVento)
    {
        // Cada lobo começa a brisa num ponto, para o bando não balançar junto. É só de ver: não gasta o sorteio da luta.
        constexpr int32 DadoDaBrisa = 1;
        GetMesh()->SetCustomPrimitiveDataFloat(DadoDaBrisa, FMath::FRandRange(0.f, 20.f));
    }
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Cerebro = CriarCerebro(Luta->GetAleatorio());
        if (Combate->bChefe || EhChefeMenor())
        {
            Luta->AnunciarChefe(this);
        }
    }
}

void APDSInimigo::EndPlay(const EEndPlayReason::Type Motivo)
{
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->DevolverFicha(IdDaFicha());
        Luta->TerminouCenaFinal(this);      // sumiu no meio da cena: os botões voltam a ser golpes
    }
    // O chefe destruído de pé (caiu fora do mundo): a barra e a fase não ficam esperando por ele.
    if (Motivo == EEndPlayReason::Destroyed && Combate && (Combate->bChefe || EhChefeMenor()) && Combate->EstaVivo())
    {
        AvisarQueOChefeCaiu();
    }
    Super::EndPlay(Motivo);
}

void APDSInimigo::FellOutOfWorld(const UDamageType& TipoDoDano)
{
    // Sem isto, a Unreal o destruía sem AoMorrer: nem pontos, nem item, nem estatística, nem bestiário. O chefe é
    // tratado no EndPlay (a barra e a fase não ficam esperando por ele).
    if (Combate && Combate->EstaVivo() && !Combate->EhChefe())
    {
        Combate->PerderIntocavel();
        Combate->ReceberGolpe(GolpeDoCenario(100000.f, ENatureza::Pancada), this);
    }
    Super::FellOutOfWorld(TipoDoDano);
}

void APDSInimigo::AplicarTabela()
{
    Combate->Lutador = IdDoLutador;
    const UPDSSubsistemaLuta* Luta = GetLuta();
    const FLutador* Linha = Luta ? Luta->AcharLutador(IdDoLutador) : nullptr;
    if (!Linha)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: o lutador '%s' não está em Data/Lutadores.csv; fica sem IA."), *GetName(), *IdDoLutador.ToString());
        bIaLigada = false;
        return;
    }
    Perfil = Linha->Ia;
    // A IA ataca da distância escalada pelo tamanho; a caixa do golpe cresce junto (senão o soco não chega).
    Combate->EscalaDoAlcance = Linha->Escala;
    NomeNaTela = EhChefeMenor() ? NomeDeChefeMenor : FText::FromString(UTF8_TO_TCHAR(Linha->Nome.c_str()));
    if (bUsarTabela)
    {
        // A vida da tabela é a do Normal; Fácil e Difícil mudam a dos inimigos (0,7× e 1,3×), como no protótipo.
        // A elite mexe na vida, na armadura, nos pontos e na pressa; o dano vai no combate.
        const FLutador Valores = bElite ? AplicarElite(*Linha, Elite) : *Linha;
        Combate->VidaMaxima = Valores.Vida * DificuldadeDaPartida(this).Vida * FMath::Max(0.1f, MultiplicadorDeVida);
        Combate->bArmadura = Valores.Armadura;
        Combate->bFirme = bElite && Elite.Armadura;
        Combate->bChefe = Valores.Chefe;
        Combate->Pontos = FMath::RoundToInt(Valores.Pontos * FMath::Max(0.1f, MultiplicadorDePontos));
        Combate->DefinirMultiplicadorDeDano((bElite ? Elite.Dano : 1.f) * FMath::Max(0.1f, MultiplicadorDeDanoExtra));
        GetCharacterMovement()->MaxWalkSpeed = Valores.Velocidade * EscalaDaVelocidade;
    }
    else
    {
        // Valores do Blueprint: a elite e o desafio do dia multiplicam o que ele trouxe (senão a elite só brilharia).
        Combate->VidaMaxima *= (bElite ? Elite.Vida : 1.f) * FMath::Max(0.1f, MultiplicadorDeVida);
        Combate->bArmadura = Combate->bArmadura || (bElite && Elite.Armadura);
        Combate->bFirme = Combate->bFirme || (bElite && Elite.Armadura);
        Combate->Pontos = FMath::RoundToInt(Combate->Pontos * (bElite ? Elite.Pontos : 1.f) * FMath::Max(0.1f, MultiplicadorDePontos));
        Combate->DefinirMultiplicadorDeDano((bElite ? Elite.Dano : 1.f) * FMath::Max(0.1f, MultiplicadorDeDanoExtra));
        GetCharacterMovement()->MaxWalkSpeed *= (bElite ? Elite.Velocidade : 1.f) * EscalaDaVelocidade;
    }
    VelocidadeDaTabela = GetCharacterMovement()->MaxWalkSpeed;

    // Chefe com etapas: fúria, fim e corpo vêm de Data/Chefes.csv.
    const FChefe* Etapas = Linha->Chefe && Luta ? Luta->AcharChefe(IdDoLutador) : nullptr;
    bTemEtapas = Etapas != nullptr;
    if (bTemEtapas)
    {
        LutaDoChefe = *Etapas;
        EstadoDoChefe = FEstadoDoChefe();
        Combate->bPodeFicarTonto = ChefePodeFicarTonto(LutaDoChefe);
        AplicarEtapa();
    }
}

EPDSEtapaDoChefe APDSInimigo::GetEtapaDoChefe() const
{
    return NaUnreal(EstadoDoChefe.Etapa);
}

void APDSInimigo::CrescerComOGrupo(float Razao)
{
    if (!Combate || !Combate->EstaVivo() || Razao <= 1.f)
    {
        return;
    }
    const float Fracao = Combate->GetVida() / FMath::Max(1.f, Combate->VidaMaxima);
    Combate->VidaMaxima *= Razao;
    Combate->DefinirVida(Combate->VidaMaxima * Fracao);
    if (bTemEtapas)
    {
        AplicarEtapa();
    }
}

// O que a etapa muda no corpo: piso de vida, proteção, velocidade e de que é feito o corpo.
void APDSInimigo::AplicarEtapa()
{
    Combate->DefinirPisoDeVida(PisoDeVida(LutaDoChefe, EstadoDoChefe, Combate->VidaMaxima));
    Combate->DefinirProtecao(EstadoDoChefe.Etapa == EEtapaDoChefe::Protegido);
    GetCharacterMovement()->MaxWalkSpeed = VelocidadeNaEtapa(VelocidadeDaTabela, LutaDoChefe, EstadoDoChefe);
    if (Sangue)
    {
        Sangue->TipoDeCorpo = NaUnreal(CorpoNaEtapa(LutaDoChefe, EstadoDoChefe));
    }
    VestirDeSombra(CorpoNaEtapa(LutaDoChefe, EstadoDoChefe) == ECorpo::Sombra);
    MostrarProtecao(EstadoDoChefe.Etapa == EEtapaDoChefe::Protegido);
}

void APDSInimigo::MostrarProtecao(bool bErguida)
{
    if (!bErguida)
    {
        if (EsferaDaProtecao)
        {
            EsferaDaProtecao->DestroyComponent();
            EsferaDaProtecao = nullptr;
        }
        return;
    }
    if (EsferaDaProtecao || !MalhaDaProtecao || !MaterialDaProtecao)
    {
        return;
    }
    EsferaDaProtecao = NewObject<UStaticMeshComponent>(this);
    EsferaDaProtecao->SetStaticMesh(MalhaDaProtecao);
    EsferaDaProtecao->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    EsferaDaProtecao->SetCastShadow(false);
    EsferaDaProtecao->SetupAttachment(GetRootComponent());
    EsferaDaProtecao->RegisterComponent();
    const float DaMalha = FMath::Max(1.f, static_cast<float>(MalhaDaProtecao->GetBounds().BoxExtent.X));
    EsferaDaProtecao->SetWorldScale3D(FVector(RaioDaProtecao * Perfil.Escala / DaMalha));
    if (UMaterialInstanceDynamic* Material = EsferaDaProtecao->CreateDynamicMaterialInstance(0, MaterialDaProtecao))
    {
        Material->SetScalarParameterValue(TEXT("Ergueu"), GetWorld()->GetTimeSeconds());
        Material->SetScalarParameterValue(TEXT("Batida"), -100.f);
    }
}

void APDSInimigo::VestirDeSombra(bool bSombra)
{
    if (bSombra == bDeSombra || !MaterialDaSombra || !GetMesh())
    {
        return;
    }
    bDeSombra = bSombra;
    if (bSombra)
    {
        TrajeDeCarne = GetMesh()->GetMaterials();
        for (int32 Encaixe = 0; Encaixe < TrajeDeCarne.Num(); ++Encaixe)
        {
            GetMesh()->SetMaterial(Encaixe, MaterialDaSombra);
        }
        if (EfeitoDaSombra)
        {
            FumacaDaSombra = UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDaSombra, GetMesh(), TEXT("spine_03"),
                FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget, false));
        }
        return;
    }
    for (int32 Encaixe = 0; Encaixe < TrajeDeCarne.Num(); ++Encaixe)
    {
        GetMesh()->SetMaterial(Encaixe, TrajeDeCarne[Encaixe]);
    }
    TrajeDeCarne.Reset();
    if (FumacaDaSombra)
    {
        FumacaDaSombra->Deactivate();
        FumacaDaSombra = nullptr;
    }
}

void APDSInimigo::AvancarEtapas(float DeltaSeconds)
{
    // Nascido junto com o chefe, o efeito não liga sozinho.
    if (FumacaDaSombra && !FumacaDaSombra->IsActive())
    {
        FumacaDaSombra->Activate(true);
    }
    // Lançado pelo golpe (o que cruzou os 50% ou o que o levou ao piso): a etapa vira quando ele toca o chão. Sem isto
    // o Recompor parava o voo no ar e ele gritava ou abria a cena flutuando. A queda do chefe já saiu no golpe.
    const EPDSEstado NoCorpo = Combate->GetEstado();
    if (NoCorpo == EPDSEstado::Lancado || NoCorpo == EPDSEstado::Arremessado)
    {
        return;
    }
    for (const EEventoDoChefe Evento : AvancarChefe(LutaDoChefe, EstadoDoChefe, Combate->GetVida(), Combate->VidaMaxima, DeltaSeconds))
    {
        switch (Evento)
        {
        case EEventoDoChefe::Gritar:
            Gritar();
            break;
        case EEventoDoChefe::VirarFuria:
            break;
        case EEventoDoChefe::Transformar:
            Combate->Recompor();
            if (UPDSSubsistemaLuta* Luta = GetLuta()) { Luta->DevolverFicha(IdDaFicha()); }
            break;
        case EEventoDoChefe::Libertar:
            // O liberto volta com a segunda vida e chama ajuda de novo.
            Combate->DefinirVida(VidaAoLibertar(LutaDoChefe, Combate->VidaMaxima));
            MemoriaDoChefe = FMemoriaDoChefe();
            break;
        case EEventoDoChefe::ErguerProtecao:
            if (UPDSSubsistemaLuta* Luta = GetLuta()) { Luta->EncherChiDosMonges(); }
            UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("chefeProtegido"));
            break;
        case EEventoDoChefe::Fugir:
            Combate->Recompor();
            if (UPDSSubsistemaLuta* Luta = GetLuta()) { Luta->DevolverFicha(IdDaFicha()); }
            // Antes da fumaça, os monges ainda tentam alcançá-lo: a fuga (e o aviso da etapa, que a bomba de fumaça
            // escuta) vem quando a cena acaba.
            bEtapaEsperaACena = AbrirCenaFinal(EDepoisDaCena::Seguir, nullptr);
            break;
        case EEventoDoChefe::Sumir:
            SoltarFumaca(GetActorLocation(), 1.f);
            TerminarComoVencido(true);
            break;
        case EEventoDoChefe::Render:
            // Os monges acalmam o guardião (ele ajoelha quando a cena acaba); sem cena, ele se rende na hora.
            bEtapaEsperaACena = AbrirCenaFinal(EDepoisDaCena::Render, nullptr);
            if (!bEtapaEsperaACena)
            {
                TerminarComoVencido(false);
            }
            break;
        case EEventoDoChefe::QuebrarProtecao:
            break;
        }
        AplicarEtapa();
        if (!bEtapaEsperaACena)
        {
            AvisarEtapa();
        }
    }
    // Gritando, transformando, fugindo ou rendido: ninguém encosta.
    if (ChefeIntocavel(EstadoDoChefe) && Combate->EstaVivo())
    {
        Combate->FicarIntocavel(0.2f);
    }
}

void APDSInimigo::Gritar()
{
    Combate->Recompor();
    if (UPDSSubsistemaLuta* Luta = GetLuta()) { Luta->DevolverFicha(IdDaFicha()); }
    if (EstouroDoGrito <= 0.f)
    {
        EmpurrarComOGrito();
        return;
    }
    FTimerHandle Timer;
    GetWorldTimerManager().SetTimer(Timer, this, &APDSInimigo::EmpurrarComOGrito, EstouroDoGrito, false);
}

// Quem está perto é jogado longe, na hora em que o gesto do grito se abre.
void APDSInimigo::EmpurrarComOGrito()
{
    if (!Combate->EstaVivo())
    {
        return;
    }
    if (UPDSSubsistemaLuta* Luta = GetLuta()) { Luta->TremerATela(TremorDoGrito); }
    const float Raio = LutaDoChefe.RaioDoGrito * Perfil.Escala;
    for (TActorIterator<ACharacter> It(GetWorld()); It; ++It)
    {
        ACharacter* Perto = *It;
        UPDSComponenteCombate* Outro = Perto ? Perto->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        // Quem está finalizando fica: voar no meio separava o par.
        if (!Outro || Outro->Lado != EPDSLado::Jogador || !Outro->EstaVivo() || Outro->GetEstado() == EPDSEstado::Finalizando)
        {
            continue;
        }
        const FVector Afastar = (Perto->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
        if (FVector::Dist2D(Perto->GetActorLocation(), GetActorLocation()) <= Raio)
        {
            // Voando, o gesto da provocação não segue (seguia no ar e pagava o chi no fim).
            Outro->CortarProvocacao();
            // A gravidade dos monges é forte (o pulo seco): com menos subida que isto, ele só escorrega.
            Perto->LaunchCharacter(Afastar * LutaDoChefe.EmpurraoDoGrito + FVector(0.f, 0.f, 550.f), true, true);
        }
    }
}

// Fugiu (some) ou se rendeu (fica ajoelhado): sai da luta sem morrer e conta como chefe vencido.
void APDSInimigo::TerminarComoVencido(bool bSumir)
{
    Combate->SairDaLuta();
    // O rendido fica ajoelhado no caminho: os monges passam por ele (como pelo morto).
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
    AvisarQueOChefeCaiu();
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->DevolverFicha(IdDaFicha());
        Luta->InimigoMorreu(this, UltimoAgressor.Get());
    }
    if (bSumir)
    {
        SetActorHiddenInGame(true);
        SetActorEnableCollision(false);
        SetLifeSpan(0.5f);
    }
}

void APDSInimigo::AvisarEtapa()
{
    const EPDSEtapaDoChefe Etapa = GetEtapaDoChefe();
    if (const TObjectPtr<UAnimMontage>* Gesto = MontagensDasEtapas.Find(Etapa); Gesto && *Gesto)
    {
        PlayAnimMontage(*Gesto);
    }
    AoMudarEtapa.Broadcast(Etapa);
}

void APDSInimigo::SoltarFumaca(const FVector& Onde, float Tom) const
{
    if (EfeitoDeSumir)
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, EfeitoDeSumir, Onde));
    }
    if (SomDeSumir)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDeSumir, Onde, 1.f, Tom);
    }
}

void APDSInimigo::AvisarQueOChefeCaiu()
{
    if (bChefeJaCaiu)
    {
        return;
    }
    bChefeJaCaiu = true;
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->ChefeCaiu(this);
    }
}

bool APDSInimigo::ConjuntoAcertou(AActor* Origem)
{
    if (!bTemEtapas || !ConjuntoAcertouChefe(EstadoDoChefe))
    {
        return false;
    }
    // A proteção quebrou: a cena final e, no fim dela (ou já, sem cena), o golpe que sobrou leva o chefe de vez. O
    // aviso da etapa (vencido) espera a cena, como a fuga e a rendição.
    AplicarEtapa();
    bEtapaEsperaACena = AbrirCenaFinal(EDepoisDaCena::Morrer, Origem);
    if (!bEtapaEsperaACena)
    {
        AvisarEtapa();
        MatarDeVez(Origem);
    }
    return true;
}

void APDSInimigo::MatarDeVez(AActor* Origem)
{
    Combate->PerderIntocavel();
    FAcertoEntrada Final = AcertoDoConjunto();
    Final.Dano = Combate->GetVida() * 10.f + 1000.f;
    Combate->ReceberGolpe(Final, Origem);
}

// ── Cena final ───────────────────────────────────────────────────────────────────────────

FText APDSInimigo::GetNomeDaCenaFinal() const
{
    return bNaCenaFinal ? FText::FromString(UTF8_TO_TCHAR(Cena.Golpe.Nome.c_str())) : FText::GetEmpty();
}

bool APDSInimigo::FinalizarComCena(AActor* Quem)
{
    // Só quem morre (a Grão-Presa) troca a finalização do monge pela cena; os outros acabam do jeito deles.
    if (!bTemEtapas || LutaDoChefe.Fim != EFimDoChefe::Morre || bNaCenaFinal)
    {
        return false;
    }
    if (!AbrirCenaFinal(EDepoisDaCena::Morrer, Quem))
    {
        return false;
    }
    Combate->MarcarFinalizado();
    return true;
}

bool APDSInimigo::AbrirCenaFinal(EDepoisDaCena Depois, AActor* Origem)
{
    UPDSSubsistemaLuta* Luta = GetLuta();
    const FGolpeFinal* Golpe = Luta ? Luta->AcharGolpeFinal(IdDoLutador) : nullptr;
    if (!Golpe || bNaCenaFinal)
    {
        return false;
    }
    const TArray<UPDSComponenteCombate*> Monges = Luta->GetMongesVivos();
    if (Monges.Num() == 0)
    {
        return false;
    }
    MongesNaCena.Reset();
    for (UPDSComponenteCombate* Monge : Monges)
    {
        if (MongesNaCena.Num() >= MaximoDeMongesNoFim)
        {
            break;
        }
        MongesNaCena.Add(Monge);
        // Parados e intocáveis enquanto a cena roda (os botões vão para ela, não viram golpe).
        Monge->EntrarNaCena(Golpe->Duracao + 0.3f);
    }
    Cena = ComecarCenaFinal(*Golpe, MongesNaCena.Num());
    bNaCenaFinal = true;
    DepoisDaCena = Depois;
    OrigemDaCena = Origem;
    Combate->EntrarNaCena(0.2f);
    if (UAnimInstance* Animacao = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr)
    {
        if (MontagemDaCenaFinal)
        {
            Animacao->Montage_Play(MontagemDaCenaFinal);
        }
    }
    Luta->DevolverFicha(IdDaFicha());
    Luta->ComecouCenaFinal(this);
    // A cena dura uns 2 s: a dica não espera a fila (tira a que estiver na tela).
    UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("cenaFinal"), true);
    AoCenaFinal.Broadcast(true, false, 0);
    return true;
}

void APDSInimigo::RodarCenaFinal(float DeltaSeconds)
{
    Combate->FicarIntocavel(0.2f);
    // Quem entrou na luta ou voltou com a cena rodando assiste de fora: os botões dele também são da cena (não viram
    // golpe), então fica intocável como os outros.
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        for (UPDSComponenteCombate* Monge : Luta->GetMongesVivos())
        {
            Monge->FicarIntocavel(0.2f);
        }
    }
    for (const FEventoDaCena& Evento : AvancarCenaFinal(Cena, DeltaSeconds))
    {
        TratarEventoDaCena(Evento);
        if (!bNaCenaFinal)
        {
            return;
        }
    }
}

bool APDSInimigo::ReceberApertoNaCena(AActor* Monge, EPDSBotaoDoFim Botao)
{
    if (!bNaCenaFinal || !Monge)
    {
        return false;
    }
    int32 Indice = INDEX_NONE;
    for (int32 i = 0; i < MongesNaCena.Num(); ++i)
    {
        if (MongesNaCena[i].IsValid() && MongesNaCena[i]->GetOwner() == Monge)
        {
            Indice = i;
            break;
        }
    }
    if (Indice == INDEX_NONE)
    {
        return false;
    }
    for (const FEventoDaCena& Evento : ApertarNaCena(Cena, Indice, static_cast<EBotaoDoFim>(Botao)))
    {
        TratarEventoDaCena(Evento);
    }
    return true;
}

void APDSInimigo::TratarEventoDaCena(const FEventoDaCena& Evento)
{
    UPDSComponenteCombate* Monge = MongesNaCena.IsValidIndex(Evento.Monge) ? MongesNaCena[Evento.Monge].Get() : nullptr;
    AActor* AtorDoMonge = Monge ? Monge->GetOwner() : nullptr;
    switch (Evento.Tipo)
    {
    case EEventoDaCena::Mostrar:
    {
        const EBotaoDoFim Botao = Cena.Golpe.Passos[static_cast<size_t>(Evento.Passo)].Botao;
        AoBotaoDaCena.Broadcast(Evento.Passo, static_cast<EPDSBotaoDoFim>(Botao), AtorDoMonge);
        break;
    }
    case EEventoDaCena::Acertou:
        TocarSecaoDaCena(TEXT("Acerto"), Evento.Passo);
        if (Monge)
        {
            Monge->RegistrarEstilo(EAcaoDeEstilo::Especial);
        }
        AoPassoDaCena.Broadcast(Evento.Passo, true, AtorDoMonge);
        break;
    case EEventoDaCena::Vacilou:
        AoVacilarNaCena.Broadcast(Evento.Passo, AtorDoMonge);
        break;
    case EEventoDaCena::Errou:
        TocarSecaoDaCena(TEXT("Falha"), Evento.Passo);
        AoPassoDaCena.Broadcast(Evento.Passo, false, AtorDoMonge);
        break;
    case EEventoDaCena::Fim:
        FecharCenaFinal();
        break;
    }
}

void APDSInimigo::TocarSecaoDaCena(const TCHAR* Prefixo, int32 Passo)
{
    UAnimInstance* Animacao = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
    if (!Animacao || !MontagemDaCenaFinal)
    {
        return;
    }
    const FName Secao(*FString::Printf(TEXT("%s%d"), Prefixo, Passo + 1));
    if (MontagemDaCenaFinal->GetSectionIndex(Secao) != INDEX_NONE)
    {
        Animacao->Montage_JumpToSection(Secao, MontagemDaCenaFinal);
    }
}

void APDSInimigo::FecharCenaFinal()
{
    bNaCenaFinal = false;
    // Os pontos se dividem entre os monges da cena; quem fez a cena perfeita ganha estilo de finalização.
    const int32 Pontos = PontosDaCena(Cena);
    const bool bPerfeita = CenaPerfeita(Cena);
    const int32 Vivos = FMath::Max(1, MongesNaCena.Num());
    for (const TWeakObjectPtr<UPDSComponenteCombate>& Monge : MongesNaCena)
    {
        if (UPDSComponenteCombate* M = Monge.Get())
        {
            M->GanharPontos(Pontos / Vivos);
            if (bPerfeita)
            {
                M->RegistrarEstilo(EAcaoDeEstilo::Finalizacao);
            }
        }
    }
    if (bPerfeita)
    {
        UPDSInstanciaDoJogo::MedirPor(this, TEXT("cenasPerfeitas"));
    }
    MongesNaCena.Reset();
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->TerminouCenaFinal(this);
    }
    AoCenaFinal.Broadcast(false, bPerfeita, Pontos);
    // A etapa que a cena segurou (a fuga, a rendição) começa agora: a bomba de fumaça e o ajoelhar escutam isto.
    if (bEtapaEsperaACena)
    {
        bEtapaEsperaACena = false;
        AvisarEtapa();
    }

    switch (DepoisDaCena)
    {
    case EDepoisDaCena::Seguir:
        break;      // a fuga continua nas etapas
    case EDepoisDaCena::Render:
        TerminarComoVencido(false);
        break;
    case EDepoisDaCena::Morrer:
        MatarDeVez(OrigemDaCena.Get());
        break;
    }
}

void APDSInimigo::DefinirElite(const FElite& Qual)
{
    Elite = Qual;
    bElite = true;
}

FName APDSInimigo::GetIdDaElite() const
{
    return bElite ? FName(UTF8_TO_TCHAR(Elite.Id.c_str())) : NAME_None;
}

FText APDSInimigo::GetNomeDaElite() const
{
    return bElite ? FText::FromString(UTF8_TO_TCHAR(Elite.Nome.c_str())) : FText::GetEmpty();
}

FLinearColor APDSInimigo::GetCorDaElite() const
{
    // A cor da tabela é sRGB; o material quer linear.
    return bElite ? FLinearColor(FColor(static_cast<uint8>(Elite.Cor.R * 255.f + 0.5f), static_cast<uint8>(Elite.Cor.G * 255.f + 0.5f),
        static_cast<uint8>(Elite.Cor.B * 255.f + 0.5f))) : FLinearColor::White;
}

void APDSInimigo::QuandoMorrer(AActor* Origem)
{
    if (bElite)
    {
        UPDSInstanciaDoJogo::MedirPor(this, TEXT("elites"));
    }
    // O morto no chão não segura os lutadores (o finalizado, o chefe e quem não cai solto ficam com a cápsula de pé;
    // o boneco de pano já a desliga toda).
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->DevolverFicha(IdDaFicha());
        if (Combate->bChefe || EhChefeMenor())
        {
            AvisarQueOChefeCaiu();
        }
        Luta->InimigoMorreu(this, Origem);
        // Some quando sair da tela ou quando houver mortos demais. O chefe, na história, fica (a fase acaba nele);
        // na Sobrevivência e no Desafio dos Quatro, quem o registra é o diretor.
        if (!Combate->bChefe)
        {
            Luta->RegistrarMorto(this);
        }
    }
}

void APDSInimigo::QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante)
{
    Notar(0.f);
    // Quem guarda um lugar e apanha nele sai para brigar.
    bNoPosto = false;
    // O golpe que a proteção segurou acende a esfera.
    if (UMaterialInstanceDynamic* Material = EsferaDaProtecao ? Cast<UMaterialInstanceDynamic>(EsferaDaProtecao->GetMaterial(0)) : nullptr)
    {
        Material->SetScalarParameterValue(TEXT("Batida"), GetWorld()->GetTimeSeconds());
        if (SomDaProtecao)
        {
            UGameplayStatics::PlaySoundAtLocation(this, SomDaProtecao, GetActorLocation());
        }
    }
    // Quem bateu, como lutador: o projétil some logo, e o crédito do chefe que foge ou se rende vem segundos depois.
    // Do cenário, quem o empurrou até lá; sem ninguém, fica o último que bateu.
    if (Origem)
    {
        AActor* Autor = Origem->GetInstigator() ? Origem->GetInstigator() : Origem;
        if (Autor->FindComponentByClass<UPDSComponenteCombate>())
        {
            UltimoAgressor = Autor;
        }
        else if (const UPDSComponenteCombate* Empurrou = Combate->GetQuemMeEmpurrou())
        {
            UltimoAgressor = Empurrou->GetOwner();
        }
    }
    // O golpe que o levou ao piso do fim (fuga ou rendição): a queda do chefe é agora (anúncio, barra, câmera lenta),
    // não quando a cena e a fuga acabam.
    if (bTemEtapas && ChefeVencidoNoPiso(LutaDoChefe, EstadoDoChefe, Combate->GetVida(), Combate->VidaMaxima))
    {
        AvisarQueOChefeCaiu();
    }
    // Segurou o golpe e segue defendendo: insiste na defesa (até a guarda quebrar, Nucleo/PDSPostura.h).
    if (Reacao == EPDSReacao::Bloqueou && Combate->GetEstado() == EPDSEstado::Defendendo)
    {
        PDS::Regras::ManterDefesaAoBloquear(Cerebro);
    }
    // Para o teleporte do chefe: conta o golpe que passou (defendido não conta).
    if (Reacao != EPDSReacao::Bloqueou && Dano > 0.f)
    {
        ChefeApanhou(MemoriaDoChefe);
    }
}

bool APDSInimigo::UsarPoderDeChefe(AActor* OAlvo)
{
    if (Perfil.Teleporta <= 0 && !Perfil.Invoca)
    {
        return false;
    }
    const EPDSEstado Estado = Combate->GetEstado();
    const bool bNoChao = !GetCharacterMovement()->IsFalling();
    const bool bPodeSumir = bNoChao && (Estado == EPDSEstado::Livre || Estado == EPDSEstado::Atingido);
    switch (PensarChefe(Perfil, MemoriaDoChefe, Combate->GetVida(), Combate->VidaMaxima, bPodeSumir, OAlvo != nullptr))
    {
    case EAcaoDoChefe::Teleportar:
    {
        const FVector Antes = GetActorLocation();
        if (!Teleportar(OAlvo, DistanciaDoTeleporte * Perfil.Escala))
        {
            return false;
        }
        // A Alma Presa também some (coluna Teleporta), a cada dois golpes: a legenda de chefe ficaria errada nela.
        UPDSSubsistemaLuta::LegendarPor(this, Combate->EhChefe() ? FName(TEXT("chefeSome")) : FName(TEXT("inimigoSome")), Antes);
        return true;
    }
    case EAcaoDoChefe::Invocar:
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("chefeInvoca"), GetActorLocation());
        Invocar();
        // Depois de chamar ajuda, some para longe, atrás do alvo, se puder agir.
        if (Estado == EPDSEstado::Livre)
        {
            Teleportar(OAlvo, DistanciaDoTeleporteDaInvocacao);
        }
        return true;
    case EAcaoDoChefe::Nada:
        break;
    }
    return false;
}

bool APDSInimigo::Teleportar(AActor* OAlvo, float Distancia)
{
    UWorld* Mundo = GetWorld();
    if (!OAlvo || !Mundo)
    {
        return false;
    }
    const FVector De = GetActorLocation();
    const FVector NoAlvo = OAlvo->GetActorLocation();
    const FVector Costas = -OAlvo->GetActorForwardVector().GetSafeNormal2D();
    const float Meia = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSTeleporteDoChefe), false, this);
    Parametros.AddIgnoredActor(OAlvo);
    const FCollisionObjectQueryParams Cenario(ECC_WorldStatic);
    // Atrás de quem bateu (do lado contrário para onde ele olha); com parede ou vazio ali, de um lado ou do outro.
    const float Giros[] = { 0.f, 90.f, -90.f };
    for (const float Giro : Giros)
    {
        FVector Para = NoAlvo + Costas.RotateAngleAxis(Giro, FVector::UpVector) * Distancia;
        // Nada de parede entre o alvo e o ponto (não aparece do outro lado do muro)...
        FHitResult Parede;
        if (Mundo->LineTraceSingleByObjectType(Parede, NoAlvo, FVector(Para.X, Para.Y, NoAlvo.Z), Cenario, Parametros))
        {
            continue;
        }
        // ... e chão embaixo dele (sem chão, é a beira de um abismo).
        FHitResult Chao;
        const FVector Alto(Para.X, Para.Y, NoAlvo.Z + Meia);
        if (!Mundo->LineTraceSingleByObjectType(Chao, Alto, Alto - FVector(0.f, 0.f, Meia * 2.f + 300.f), Cenario, Parametros))
        {
            continue;
        }
        Para.Z = Chao.ImpactPoint.Z + Meia + 2.f;
        const FRotator Olhando(0.f, (NoAlvo - Para).Rotation().Yaw, 0.f);
        // TeleportTo ainda ajeita o ponto se houver um lutador em cima.
        if (!TeleportTo(Para, Olhando))
        {
            continue;
        }
        if (UPDSSubsistemaLuta* Luta = GetLuta())
        {
            Luta->DevolverFicha(IdDaFicha());
        }
        Combate->Recompor();
        Teleportou(MemoriaDoChefe, Cerebro);
        // Dois sons iguais no mesmo instante viram um só mais alto: o de quem chega é mais grave.
        SoltarFumaca(De, 1.f);
        SoltarFumaca(GetActorLocation(), 0.8f);
        AoTeleportar.Broadcast(De, GetActorLocation());
        return true;
    }
    // Sem lugar: desiste desta vez (sem isto, o chefe tentava de novo a cada quadro, parado, apanhando).
    MemoriaDoChefe.GolpesLevados = 0;
    return false;
}

void APDSInimigo::Invocar()
{
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return;
    }
    TSubclassOf<APDSInimigo> Classe = ClasseDosInvocados ? ClasseDosInvocados : TSubclassOf<APDSInimigo>(APDSInimigo::StaticClass());
    const FVector Eixo = DireitaDaTela();
    TArray<APDSInimigo*> Invocados;
    for (int32 i = 0; i < InvocadosPorVez; ++i)
    {
        const float Lado = (i % 2 == 0) ? 1.f : -1.f;
        const FVector Onde = GetActorLocation() + Eixo * (Lado * DistanciaDosInvocados);
        FActorSpawnParameters Parametros;
        Parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        if (APDSInimigo* Novo = Mundo->SpawnActor<APDSInimigo>(Classe, Onde, GetActorRotation(), Parametros))
        {
            Invocados.Add(Novo);
        }
    }
    AoInvocar.Broadcast(Invocados);
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->AnunciarFixo(EPDSAnuncio::Invocacao, this);
    }
}

FVector APDSInimigo::DireitaDaTela() const
{
    // O trilho da câmera do grupo: a volta da câmera lenta do chefe não gira o cerco de quem ainda está de pé.
    float Guinada = 0.f;
    if (APDSDiretorDaFase::GiroDoTrilho(this, Guinada))
    {
        return FRotationMatrix(FRotator(0.f, Guinada, 0.f)).GetUnitAxis(EAxis::Y).GetSafeNormal2D();
    }
    const UWorld* Mundo = GetWorld();
    const APlayerController* Controle = Mundo ? Mundo->GetFirstPlayerController() : nullptr;
    if (Controle && Controle->PlayerCameraManager)
    {
        const FVector Direita = FRotationMatrix(FRotator(0.f, Controle->PlayerCameraManager->GetCameraRotation().Yaw, 0.f))
            .GetUnitAxis(EAxis::Y);
        if (!Direita.IsNearlyZero())
        {
            return Direita.GetSafeNormal2D();
        }
    }
    const FVector Eixo = EixoDoCerco.GetSafeNormal2D();
    return Eixo.IsNearlyZero() ? FVector(1.f, 0.f, 0.f) : Eixo;
}

FVector APDSInimigo::PontoNoCerco(const AActor* OAlvo, float Distancia) const
{
    using PDS::Regras::FPlano;
    const FVector Centro = OAlvo->GetActorLocation();
    const FVector Direita = DireitaDaTela();
    const FPlano DireitaNoPlano{ static_cast<float>(Direita.X), static_cast<float>(Direita.Y) };
    auto AnguloDe = [&](const AActor* Quem)
    {
        const FVector Relativo = Quem->GetActorLocation() - Centro;
        return PDS::Regras::AnguloEmVolta(FPlano{ static_cast<float>(Relativo.X), static_cast<float>(Relativo.Y) }, DireitaNoPlano);
    };

    auto PontoEm = [&](float Graus, float Raio)
    {
        const FPlano Direcao = PDS::Regras::DirecaoDaVaga(Graus, DireitaNoPlano);
        return Centro + FVector(Direcao.X, Direcao.Y, 0.f) * Raio;
    };

    const float Atual = AnguloDe(this);
    float Graus = Atual;
    if (Perfil.DistanciaMax > 0)
    {
        // O atirador não entra no círculo (senão a vaga dele cairia do lado da câmera, fora do quadro).
        Graus = PDS::Regras::VagaDoAtirador(Atual);
    }
    else
    {
        // Os corpo a corpo vivos que miram o mesmo alvo (este incluso), sempre na mesma ordem do iterador para a conta
        // bater entre eles. O atirador não tira vaga de ninguém.
        std::vector<float> Angulos;
        int32 Eu = -1;
        for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
        {
            const APDSInimigo* Outro = *It;
            if (Outro != this && (Outro->GetAlvo() != OAlvo || !Outro->Combate || !Outro->Combate->EstaVivo()
                || Outro->Perfil.DistanciaMax > 0))
            {
                continue;
            }
            if (Outro == this)
            {
                Eu = static_cast<int32>(Angulos.size());
            }
            Angulos.push_back(AnguloDe(Outro));
        }
        const std::vector<float> Vagas = PDS::Regras::VagasDoCerco(static_cast<int>(Angulos.size()));
        const std::vector<int> DeCada = PDS::Regras::DistribuirVagas(Angulos, Vagas);
        Graus = (Eu >= 0 && DeCada[Eu] >= 0) ? Vagas[DeCada[Eu]] : Atual;
        // A vaga na parede, no vão, na armadilha ou em cima de outro monge não serve: vem pelo lado em que está.
        if (!VagaServe(OAlvo, PontoEm(Graus, Distancia)))
        {
            Graus = Atual;
        }
    }
    // Contorna o monge até a vaga (45° por vez), em vez de cortar por ele e parar do lado errado.
    const float Passo = PDS::Regras::AnguloAteAVaga(Atual, Graus);
    if (PDS::Regras::DistanciaAngular(Passo, Graus) < 0.01f)
    {
        return PontoEm(Graus, Distancia);
    }
    const float Agora = static_cast<float>(FVector::Dist2D(GetActorLocation(), Centro));
    return PontoEm(Passo, PDS::Regras::RaioDoContorno(Agora, Distancia));
}

bool APDSInimigo::VagaServe(const AActor* OAlvo, const FVector& Ponto) const
{
    UWorld* Mundo = GetWorld();
    if (!Mundo || !OAlvo)
    {
        return true;
    }
    const FVector NoAlvo = OAlvo->GetActorLocation();
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSVagaDoCerco), false, this);
    Parametros.AddIgnoredActor(OAlvo);
    const FCollisionObjectQueryParams Cenario(ECC_WorldStatic);
    // Nada de parede entre o alvo e a vaga (como no teleporte do chefe)...
    FHitResult Parede;
    if (Mundo->LineTraceSingleByObjectType(Parede, NoAlvo, FVector(Ponto.X, Ponto.Y, NoAlvo.Z), Cenario, Parametros))
    {
        return false;
    }
    // ... chão embaixo (sem chão é a beira de um vão: o inimigo cairia e morreria sem ninguém bater)...
    const float Meia = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const FVector Alto(Ponto.X, Ponto.Y, NoAlvo.Z + Meia);
    FHitResult Chao;
    if (!Mundo->LineTraceSingleByObjectType(Chao, Alto, Alto - FVector(0.f, 0.f, Meia * 2.f + 300.f), Cenario, Parametros))
    {
        return false;
    }
    // ... fora da área das armadilhas (o braseiro queima quem para em cima)...
    const float Raio = GetCapsuleComponent()->GetScaledCapsuleRadius();
    for (TActorIterator<APDSArmadilhaDoCenario> It(Mundo); It; ++It)
    {
        const UBoxComponent* Area = It->Area;
        if (Area && Area->Bounds.GetBox().ExpandBy(Raio).IsInsideXY(Ponto))
        {
            return false;
        }
    }
    // ... e longe de outro monge (o cerco de cada um não sabe do vizinho: a vaga cairia no corpo dele).
    for (TActorIterator<APDSLutador> It(Mundo); It; ++It)
    {
        if (*It != OAlvo && It->Combate && It->Combate->EstaVivo()
            && FVector::Dist2D(It->GetActorLocation(), Ponto) < PDS::Regras::PertoDeOutroMonge)
        {
            return false;
        }
    }
    return true;
}

void APDSInimigo::SoprarOPelo(float DeltaSeconds)
{
    // Os lugares que o M_LoboPele lê no corpo.
    constexpr int32 DadoDoVento = 0;
    constexpr float VentoCheio = 650.f;
    const float Antes = Vento;
    Vento = FMath::FInterpTo(Vento, FMath::Min(GetVelocity().Size() / VentoCheio, 1.5f), DeltaSeconds, 7.f);
    if (!FMath::IsNearlyEqual(Vento, Antes, 0.001f))
    {
        GetMesh()->SetCustomPrimitiveDataFloat(DadoDoVento, Vento);
    }
}

void APDSInimigo::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bPeloAoVento)
    {
        SoprarOPelo(DeltaSeconds);
    }
    DevolverFichaSeAcabou();
    UPDSSubsistemaLuta* Luta = GetLuta();
    if (!Luta || !Combate->EstaVivo())
    {
        return;
    }
    // Cena final rodando: o chefe só faz a cena (as etapas esperam).
    if (bNaCenaFinal)
    {
        RodarCenaFinal(DeltaSeconds);
        return;
    }
    // As etapas do chefe correm mesmo com a IA desligada (para ensaiar o grito, a fuga, a rendição).
    if (bTemEtapas)
    {
        AvancarEtapas(DeltaSeconds);
        // A proteção só cai com o Conjunto: quem gastou o chi (ou voltou à luta) recebe de novo, para a luta não
        // ficar sem saída.
        if (Combate->EstaProtegido())
        {
            TempoParaEncherChi -= DeltaSeconds;
            if (TempoParaEncherChi <= 0.f)
            {
                Luta->EncherChiDosMonges();
                TempoParaEncherChi = RecargaNaProtecao;
            }
        }
        if (!ChefePodeAgir(EstadoDoChefe) || !Combate->EstaVivo())
        {
            return;
        }
    }
    if (!bIaLigada)
    {
        return;
    }
    if (bDistraido)
    {
        ViverDistraido(DeltaSeconds);
        return;
    }
    if (bFugindo)
    {
        // O susto é a chance de alcançá-lo: depois dele, só um golpe que chega longe.
        SustoQueFalta -= DeltaSeconds;
        if (SustoQueFalta <= 0.f && Combate->GetEstado() == EPDSEstado::Livre)
        {
            GetCharacterMovement()->bOrientRotationToMovement = true;
            AndarAte(PontoDaFuga, 1.f);
        }
        return;
    }
    // Golpeando: o soco só emenda na recuperação de um golpe que acertou (regra do núcleo); fora disso não faz nada.
    if (bEmendaSequencia && Combate->GetEstado() == EPDSEstado::Atacando)
    {
        Combate->Soco();
    }

    // Troca de alvo só quando o atual sai da luta (no cooperativo, vai em quem estiver mais perto).
    const UPDSComponenteCombate* CombateDoAlvo = Alvo.IsValid() ? Alvo->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    if (!CombateDoAlvo || !CombateDoAlvo->EstaVivo())
    {
        Alvo = ProcurarAlvo();
        CombateDoAlvo = Alvo.IsValid() ? Alvo->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    }

    // Chefe: sumir e chamar ajuda vêm antes do cérebro comum (como no protótipo).
    if (CombateDoAlvo && UsarPoderDeChefe(Alvo.Get()))
    {
        return;
    }

    const FVisaoIa Visao = Olhar(Alvo.Get(), CombateDoAlvo, DeltaSeconds);
    FDecisaoIa Decisao;
    if (bTemEtapas)
    {
        // Na fúria: menos pausa, investida e arremesso, e os golpes da fúria.
        const std::vector<FGolpe> Golpes = GolpesNaEtapa(Combate->GetGolpes(), LutaDoChefe, EstadoDoChefe);
        Decisao = PensarIa(PerfilNaEtapa(Perfil, LutaDoChefe, EstadoDoChefe), Golpes, Cerebro, Visao, DeltaSeconds, Luta->GetAleatorio());
    }
    else
    {
        Decisao = PensarIa(Perfil, Combate->GetGolpes(), Cerebro, Visao, DeltaSeconds, Luta->GetAleatorio());
    }
    Obedecer(Decisao, Alvo.Get(), DeltaSeconds);
    SairDeCima(DeltaSeconds);
    if (CombateDoAlvo && Combate->GetEstado() == EPDSEstado::Livre)
    {
        Som->Rondar();
    }
}

void APDSInimigo::SairDeCima(float DeltaSeconds)
{
    if (CorpoAdiante <= 0.f || Combate->GetEstado() != EPDSEstado::Livre)
    {
        return;     // no bote, no golpe que leva e no chão, os corpos se tocam mesmo
    }
    const auto CorpoDe = [](const ACharacter* Quem, float Adiante, float Atras, float Raio, float Cede)
    {
        const FVector Onde = Quem->GetActorLocation();
        const FVector Frente = Quem->GetActorForwardVector();
        FCorpoNoChao Tracado;
        Tracado.Centro = FPlano{static_cast<float>(Onde.X), static_cast<float>(Onde.Y)};
        Tracado.Frente = FPlano{static_cast<float>(Frente.X), static_cast<float>(Frente.Y)};
        Tracado.Adiante = Adiante;
        Tracado.Atras = Atras;
        Tracado.Raio = Raio;
        Tracado.Cede = Cede;
        return Tracado;
    };
    const auto DePe = [this](const ACharacter* Quem, const UPDSComponenteCombate* CombateDele)
    {
        return CombateDele && CombateDele->EstaVivo() && CombateDele->GetEstado() != EPDSEstado::Caido
            && FMath::Abs(Quem->GetActorLocation().Z - GetActorLocation().Z) < 120.0;
    };
    std::vector<FCorpoNoChao> Outros;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        if (*It != this && DePe(*It, It->Combate))
        {
            const bool bComprido = It->CorpoAdiante > 0.f;
            const bool bTambemSai = bComprido && It->Combate->GetEstado() == EPDSEstado::Livre;
            Outros.push_back(CorpoDe(*It, It->CorpoAdiante, It->CorpoAtras,
                bComprido ? It->RaioDoCorpo : It->GetCapsuleComponent()->GetScaledCapsuleRadius(), bTambemSai ? 0.5f : 1.f));
        }
    }
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        if (DePe(*It, It->Combate))
        {
            Outros.push_back(CorpoDe(*It, 0.f, 0.f, It->GetCapsuleComponent()->GetScaledCapsuleRadius(), 1.f));
        }
    }
    const FPlano Sai = PDS::Regras::EmpurraoEntreCorpos(CorpoDe(this, CorpoAdiante, CorpoAtras, RaioDoCorpo, 1.f), Outros);
    const FVector Passo = FVector(Sai.X, Sai.Y, 0.f).GetClampedToMaxSize2D(VelocidadeAoSair * DeltaSeconds);
    if (!Passo.IsNearlyZero(0.01))
    {
        AddActorWorldOffset(Passo, true);
    }
}

void APDSInimigo::Ocupar(FName Fazendo, const FVector& Centro)
{
    bDistraido = true;
    OQueFaz = Fazendo;
    CentroDoQueFaz = Centro;
    LugarDoQueFaz = GetActorLocation();
    SentidoDaRonda = Centro.Y > LugarDoQueFaz.Y ? 1.f : -1.f;
    // Cada um no seu tempo: o bando não morde junto.
    TempoFazendo = static_cast<float>(GetUniqueID() % 17) * 0.11f;
    const FVector Direcao = (Centro - LugarDoQueFaz).GetSafeNormal2D();
    if (!Direcao.IsNearlyZero())
    {
        SetActorRotation(FRotator(0.f, Direcao.Rotation().Yaw, 0.f));
    }
}

void APDSInimigo::Notar(float Demora)
{
    if (!bDistraido)
    {
        return;
    }
    bDistraido = false;
    Cerebro.Pausa = Demora;
    if (MontagemDoQueFaz && GetCurrentMontage() == MontagemDoQueFaz)
    {
        StopAnimMontage(MontagemDoQueFaz);
    }
}

void APDSInimigo::FugirPara(const FVector& Ponto)
{
    if (!bFugindo)
    {
        bFugindo = true;
        SustoQueFalta = SustoDeQuemFoge;
    }
    PontoDaFuga = Ponto;
}

void APDSInimigo::ViverDistraido(float DeltaSeconds)
{
    // Agarrado, jogado ou atordoado também é notar.
    if (Combate->GetEstado() != EPDSEstado::Livre)
    {
        Notar(0.f);
        return;
    }
    if (OQueFaz == FName(TEXT("vigiar")))
    {
        // Vai e volta perto do lugar dele, devagar.
        const FVector Meta = LugarDoQueFaz + FVector(0.f, SentidoDaRonda * 130.f, 0.f);
        if (FVector::Dist2D(Meta, GetActorLocation()) < 35.f)
        {
            TempoFazendo -= DeltaSeconds;
            if (TempoFazendo <= 0.f)
            {
                SentidoDaRonda = -SentidoDaRonda;
                TempoFazendo = 1.8f;
            }
            return;
        }
        GetCharacterMovement()->bOrientRotationToMovement = true;
        AndarAte(Meta, 0.22f);
        return;
    }
    TempoFazendo -= DeltaSeconds;
    if (MontagemDoQueFaz && TempoFazendo <= 0.f && !GetCurrentMontage())
    {
        PlayAnimMontage(MontagemDoQueFaz, 0.7f);
        TempoFazendo = MontagemDoQueFaz->GetPlayLength() / 0.7f + 0.35f;
    }
}

void APDSInimigo::SerProvocado(AActor* Provocador)
{
    Notar(0.f);
    if (Provocador && Provocador != Alvo.Get())
    {
        Alvo = Provocador;
        // Reage na hora, sem terminar a pausa em que estava.
        Cerebro.Pausa = 0.f;
    }
}

AActor* APDSInimigo::ProcurarAlvo() const
{
    // O mais perto, descontando quem já está com inimigos em cima (regra do núcleo): com vários monges, o bando se divide.
    TArray<APawn*> Candidatos;
    std::vector<PDS::Regras::FMongeNaMira> Monges;
    for (TActorIterator<APawn> It(GetWorld()); It; ++It)
    {
        APawn* Candidato = *It;
        const UPDSComponenteCombate* Outro = Candidato ? Candidato->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Outro || Outro->Lado != EPDSLado::Jogador || !Outro->EstaVivo())
        {
            continue;
        }
        PDS::Regras::FMongeNaMira Monge;
        Monge.Distancia = static_cast<float>(FVector::Dist2D(Candidato->GetActorLocation(), GetActorLocation()));
        Candidatos.Add(Candidato);
        Monges.push_back(Monge);
    }
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        const int32 Mirado = *It != this && It->Combate && It->Combate->EstaVivo() ? Candidatos.IndexOfByKey(It->Alvo.Get()) : INDEX_NONE;
        if (Mirado != INDEX_NONE)
        {
            ++Monges[Mirado].JaMiram;
        }
    }
    const int32 Escolhido = PDS::Regras::EscolherQuemAtacar(Monges);
    return Escolhido >= 0 ? Candidatos[Escolhido] : nullptr;
}

FVisaoIa APDSInimigo::Olhar(const AActor* OAlvo, const UPDSComponenteCombate* CombateDoAlvo, float DeltaSeconds)
{
    FVisaoIa Visao;
    Visao.TemAlvo = OAlvo != nullptr && CombateDoAlvo != nullptr;
    Visao.PodeAgir = Combate->GetEstado() == EPDSEstado::Livre;
    if (Visao.TemAlvo)
    {
        Visao.Distancia = static_cast<float>(FVector::Dist2D(OAlvo->GetActorLocation(), GetActorLocation()));
    }
    // Um golpe é novo quando o alvo começa a golpear, troca de golpe (o tempo volta) ou é outro alvo. Ele só conta se
    // ainda está no comecinho: no quadro em que começou, ou na janela de reação se o quadro foi curto.
    if (Visao.TemAlvo && CombateDoAlvo->GetEstado() == EPDSEstado::Atacando)
    {
        const float Tempo = CombateDoAlvo->GetTempoNoGolpe();
        if (GolpeVistoDe.Get() != CombateDoAlvo || Tempo < TempoDoGolpeVisto)
        {
            Visao.AlvoIniciandoGolpe = Tempo <= FMath::Max(JanelaDeReacao, DeltaSeconds);
            GolpeVistoDe = const_cast<UPDSComponenteCombate*>(CombateDoAlvo);
        }
        TempoDoGolpeVisto = Tempo;
    }
    else
    {
        GolpeVistoDe = nullptr;
        TempoDoGolpeVisto = 0.f;
    }
    const UPDSSubsistemaLuta* Luta = GetLuta();
    Visao.FichaLivre = Luta && Luta->FichaLivre(IdDaFicha());
    return Visao;
}

void APDSInimigo::Obedecer(const FDecisaoIa& Decisao, const AActor* OAlvo, float DeltaSeconds)
{
    bRodeando = false;
    if (bNoPosto && OAlvo && (Decisao.Acao == EAcaoIa::Aproximar || Decisao.Acao == EAcaoIa::Afastar))
    {
        // Só larga o posto com alguém em cima dele.
        bNoPosto = FVector::Dist2D(OAlvo->GetActorLocation(), GetActorLocation()) > AlcanceDoPosto;
        Encarar(OAlvo, DeltaSeconds, false);
        return;
    }
    if (Decisao.Acao != EAcaoIa::Defender && Combate->GetEstado() == EPDSEstado::Defendendo)
    {
        Combate->DefinirDefesa(false);
    }

    switch (Decisao.Acao)
    {
    case EAcaoIa::Nada:
        break;
    case EAcaoIa::Esperar:
        // O corpo a corpo que espera a ficha longe da vaga dele (chegou pelo lado errado, alguém morreu e abriu um
        // buraco, o monge andou) se ajeita até ela, devagar e de frente para o alvo.
        if (OAlvo && Perfil.DistanciaMax <= 0 && Combate->GetEstado() == EPDSEstado::Livre)
        {
            const UPDSSubsistemaLuta* Luta = GetLuta();
            // Dentro da arena: com o monge no limite dela, quem recua para fora ficaria onde ninguém o alcança.
            const FVector Vaga = APDSDiretorDaFase::DentroDaArena(this,
                PontoNoCerco(OAlvo, PDS::Regras::DistanciaDoCerco(Perfil, Cerebro, Luta && Luta->FichaLivre(IdDaFicha()))));
            if (FVector::Dist2D(Vaga, GetActorLocation()) > PDS::Regras::FolgaDaVaga)
            {
                bRodeando = true;
                AndarAte(Vaga, RitmoRodeando);
            }
        }
        // Quem atira de longe e já está na distância certa, mas fora da arena, entra: lá fora o monge não o alcança.
        if (OAlvo && Perfil.DistanciaMax > 0 && Combate->GetEstado() == EPDSEstado::Livre)
        {
            const FVector Dentro = APDSDiretorDaFase::DentroDaArena(this, GetActorLocation());
            if (FVector::Dist2D(Dentro, GetActorLocation()) > PDS::Regras::FolgaDaVaga)
            {
                AndarAte(Dentro);
            }
        }
        if (!(bRodeando && bAndaDeFrente))
        {
            Encarar(OAlvo, DeltaSeconds, false);
        }
        break;
    case EAcaoIa::Defender:
        // A guarda sobe só de pé e livre, virando na hora para o golpe; já defendendo, vira no passo normal (dá para
        // contornar a guarda). Caído, tonto ou preso, o tempo de defesa corre sem girar o corpo.
        if (Combate->GetEstado() == EPDSEstado::Livre || Combate->GetEstado() == EPDSEstado::Defendendo)
        {
            Encarar(OAlvo, DeltaSeconds, Combate->GetEstado() == EPDSEstado::Livre);
            Combate->DefinirDefesa(true);
        }
        break;
    case EAcaoIa::Aproximar:
        if (OAlvo)
        {
            // Chega pela vaga do cerco de 360° (com um ou dois inimigos, os lados da tela, como no protótipo).
            AndarAte(APDSDiretorDaFase::DentroDaArena(this, PontoNoCerco(OAlvo, Decisao.DistanciaAlvo)));
        }
        break;
    case EAcaoIa::Afastar:
        if (OAlvo)
        {
            const FVector Fuga = (GetActorLocation() - OAlvo->GetActorLocation()).GetSafeNormal2D();
            AndarAte(APDSDiretorDaFase::DentroDaArena(this, OAlvo->GetActorLocation() + Fuga * Decisao.DistanciaAlvo));
        }
        break;
    case EAcaoIa::Atacar:
    {
        UPDSSubsistemaLuta* Luta = GetLuta();
        if (Decisao.PedeFicha && (!Luta || !Luta->PedirFicha(IdDaFicha())))
        {
            break;
        }
        Encarar(OAlvo, DeltaSeconds, true);
        if (!Combate->IniciarGolpe(FName(UTF8_TO_TCHAR(Decisao.Golpe.c_str()))) && Decisao.PedeFicha && Luta)
        {
            Luta->DevolverFicha(IdDaFicha());
        }
        break;
    }
    }

    if (bMostrarDecisao)
    {
        static const TCHAR* Nomes[] = { TEXT("nada"), TEXT("espera"), TEXT("vem"), TEXT("recua"), TEXT("ataca"), TEXT("defende") };
        const int32 Indice = FMath::Clamp(static_cast<int32>(Decisao.Acao), 0, 5);
        const FString Texto = Decisao.Golpe.empty() ? FString(Nomes[Indice])
                                                    : FString::Printf(TEXT("%s %s"), Nomes[Indice], UTF8_TO_TCHAR(Decisao.Golpe.c_str()));
        DrawDebugString(GetWorld(), FVector(0.f, 0.f, 140.f), Texto, this, FColor::Cyan, 0.f, true, 1.1f);
    }

    // Rodeando, anda de lado sem virar as costas para o alvo (o Encarar decide para onde olha); andando para chegar ou
    // fugir, o corpo vira para onde vai.
    if (UCharacterMovementComponent* Movimento = GetCharacterMovement())
    {
        Movimento->bOrientRotationToMovement = !bRodeando || bAndaDeFrente;
    }
}

void APDSInimigo::AndarAte(const FVector& Destino, float Ritmo)
{
    FVector Caminho = Destino - GetActorLocation();
    Caminho.Z = 0.f;
    if (Caminho.SizeSquared() > FMath::Square(ToleranciaDeChegada))
    {
        AddMovementInput(Caminho.GetSafeNormal(), Ritmo);
    }
}

void APDSInimigo::Encarar(const AActor* OAlvo, float DeltaSeconds, bool bNaHora)
{
    if (!OAlvo)
    {
        return;
    }
    const FVector Direcao = (OAlvo->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    if (Direcao.IsNearlyZero())
    {
        return;
    }
    const FRotator Desejada(0.f, Direcao.Rotation().Yaw, 0.f);
    SetActorRotation(bNaHora ? Desejada : FMath::RInterpConstantTo(GetActorRotation(), Desejada, DeltaSeconds, VelocidadeDeGiro));
}

void APDSInimigo::DevolverFichaSeAcabou()
{
    UPDSSubsistemaLuta* Luta = GetLuta();
    if (Luta && Combate->GetEstado() != EPDSEstado::Atacando && Luta->TemFicha(IdDaFicha()))
    {
        Luta->DevolverFicha(IdDaFicha());
    }
}

UPDSSubsistemaLuta* APDSInimigo::GetLuta() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
}

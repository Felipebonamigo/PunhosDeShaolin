// PUNHOS DE SHAOLIN — o inimigo que luta de volta. Ver PDSInimigo.h.
#include "PDSInimigo.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PDSComponenteCombate.h"
#include "PDSComponenteSangue.h"
#include "PDSComponenteSom.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

namespace
{
FDificuldade DificuldadeDaPartida(const UObject* Contexto)
{
    switch (UPDSInstanciaDoJogo::DificuldadeAtual(Contexto))
    {
    case EPDSDificuldade::Facil: return FDificuldade::Facil();
    case EPDSDificuldade::Dificil: return FDificuldade::Dificil();
    default: return FDificuldade::Normal();
    }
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
    Combate->Lutador = IdDoLutador;
    Combate->Lado = EPDSLado::Inimigo;
    Combate->VidaMaxima = 30.f;
}

void APDSInimigo::BeginPlay()
{
    // A tabela vem antes do BeginPlay do componente, que lê os golpes do lutador e enche a vida.
    AplicarTabela();
    Super::BeginPlay();
    Combate->AoMorrer.AddDynamic(this, &APDSInimigo::QuandoMorrer);
    Combate->AoReceber.AddDynamic(this, &APDSInimigo::QuandoReceber);
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Cerebro = CriarCerebro(Luta->GetAleatorio());
        if (Combate->bChefe)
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
    }
    Super::EndPlay(Motivo);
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
    NomeNaTela = FText::FromString(UTF8_TO_TCHAR(Linha->Nome.c_str()));
    if (bUsarTabela)
    {
        // A vida da tabela é a do Normal; Fácil e Difícil mudam a dos inimigos (0,7× e 1,3×), como no protótipo.
        Combate->VidaMaxima = Linha->Vida * DificuldadeDaPartida(this).Vida * FMath::Max(0.1f, MultiplicadorDeVida);
        Combate->bArmadura = Linha->Armadura;
        Combate->bChefe = Linha->Chefe;
        Combate->Pontos = Linha->Pontos;
        GetCharacterMovement()->MaxWalkSpeed = Linha->Velocidade * EscalaDaVelocidade;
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
}

void APDSInimigo::AvancarEtapas(float DeltaSeconds)
{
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
            break;
        case EEventoDoChefe::Fugir:
            Combate->Recompor();
            if (UPDSSubsistemaLuta* Luta = GetLuta()) { Luta->DevolverFicha(IdDaFicha()); }
            break;
        case EEventoDoChefe::Sumir:
            TerminarComoVencido(true);
            break;
        case EEventoDoChefe::Render:
            TerminarComoVencido(false);
            break;
        case EEventoDoChefe::QuebrarProtecao:
            break;
        }
        AplicarEtapa();
        AoMudarEtapa.Broadcast(GetEtapaDoChefe());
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
    // Quem está perto é jogado longe.
    const float Raio = LutaDoChefe.RaioDoGrito * Perfil.Escala;
    for (TActorIterator<ACharacter> It(GetWorld()); It; ++It)
    {
        ACharacter* Perto = *It;
        const UPDSComponenteCombate* Outro = Perto ? Perto->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Outro || Outro->Lado != EPDSLado::Jogador || !Outro->EstaVivo())
        {
            continue;
        }
        const FVector Afastar = (Perto->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
        if (FVector::Dist2D(Perto->GetActorLocation(), GetActorLocation()) <= Raio)
        {
            Perto->LaunchCharacter(Afastar * LutaDoChefe.EmpurraoDoGrito + FVector(0.f, 0.f, 300.f), true, true);
        }
    }
}

// Fugiu (some) ou se rendeu (fica ajoelhado): sai da luta sem morrer e conta como chefe vencido.
void APDSInimigo::TerminarComoVencido(bool bSumir)
{
    Combate->SairDaLuta();
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->DevolverFicha(IdDaFicha());
        Luta->ChefeCaiu(this);
        Luta->InimigoMorreu(this, UltimoAgressor.Get());
    }
    if (bSumir)
    {
        SetActorHiddenInGame(true);
        SetActorEnableCollision(false);
        SetLifeSpan(0.5f);
    }
}

bool APDSInimigo::ConjuntoAcertou(AActor* Origem)
{
    if (!bTemEtapas || !ConjuntoAcertouChefe(EstadoDoChefe))
    {
        return false;
    }
    // A proteção quebrou: o golpe que sobrou leva o chefe de vez.
    AplicarEtapa();
    AoMudarEtapa.Broadcast(GetEtapaDoChefe());
    FAcertoEntrada Final = AcertoDoConjunto();
    Final.Dano = Combate->GetVida() * 10.f + 1000.f;
    Combate->ReceberGolpe(Final, Origem);
    return true;
}

void APDSInimigo::QuandoMorrer(AActor* Origem)
{
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->DevolverFicha(IdDaFicha());
        if (Combate->bChefe)
        {
            Luta->ChefeCaiu(this);
        }
        Luta->InimigoMorreu(this, Origem);
    }
}

void APDSInimigo::QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante)
{
    if (Origem)
    {
        UltimoAgressor = Origem;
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
        Teleportar(OAlvo, DistanciaDoTeleporte * Perfil.Escala);
        return true;
    case EAcaoDoChefe::Invocar:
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

void APDSInimigo::Teleportar(AActor* OAlvo, float Distancia)
{
    if (!OAlvo)
    {
        return;
    }
    const FVector De = GetActorLocation();
    // Atrás de quem bateu: do lado contrário para onde ele olha.
    FVector Para = OAlvo->GetActorLocation() - OAlvo->GetActorForwardVector().GetSafeNormal2D() * Distancia;
    Para.Z = De.Z;
    const FRotator Olhando(0.f, (OAlvo->GetActorLocation() - Para).Rotation().Yaw, 0.f);
    // TeleportTo procura um lugar livre perto do pedido (parede, outro lutador).
    if (!TeleportTo(Para, Olhando))
    {
        return;
    }
    if (UPDSSubsistemaLuta* Luta = GetLuta())
    {
        Luta->DevolverFicha(IdDaFicha());
    }
    Combate->Recompor();
    Teleportou(MemoriaDoChefe, Cerebro);
    AoTeleportar.Broadcast(De, GetActorLocation());
}

void APDSInimigo::Invocar()
{
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return;
    }
    TSubclassOf<APDSInimigo> Classe = ClasseDosInvocados ? ClasseDosInvocados : TSubclassOf<APDSInimigo>(APDSInimigo::StaticClass());
    const FVector Eixo = EixoDoCerco.GetSafeNormal2D();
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
}

void APDSInimigo::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    DevolverFichaSeAcabou();
    UPDSSubsistemaLuta* Luta = GetLuta();
    if (!Luta || !Combate->EstaVivo())
    {
        return;
    }
    // As etapas do chefe correm mesmo com a IA desligada (para ensaiar o grito, a fuga, a rendição).
    if (bTemEtapas)
    {
        AvancarEtapas(DeltaSeconds);
        if (!ChefePodeAgir(EstadoDoChefe) || !Combate->EstaVivo())
        {
            return;
        }
    }
    if (!bIaLigada)
    {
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

    const FVisaoIa Visao = Olhar(Alvo.Get(), CombateDoAlvo);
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
}

AActor* APDSInimigo::ProcurarAlvo() const
{
    AActor* Melhor = nullptr;
    float MelhorDistancia = TNumericLimits<float>::Max();
    for (TActorIterator<APawn> It(GetWorld()); It; ++It)
    {
        APawn* Candidato = *It;
        const UPDSComponenteCombate* Outro = Candidato ? Candidato->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Outro || Outro->Lado != EPDSLado::Jogador || !Outro->EstaVivo())
        {
            continue;
        }
        const float Distancia = FVector::DistSquared2D(Candidato->GetActorLocation(), GetActorLocation());
        if (Distancia < MelhorDistancia)
        {
            MelhorDistancia = Distancia;
            Melhor = Candidato;
        }
    }
    return Melhor;
}

FVisaoIa APDSInimigo::Olhar(const AActor* OAlvo, const UPDSComponenteCombate* CombateDoAlvo) const
{
    FVisaoIa Visao;
    Visao.TemAlvo = OAlvo != nullptr && CombateDoAlvo != nullptr;
    Visao.PodeAgir = Combate->GetEstado() == EPDSEstado::Livre;
    if (Visao.TemAlvo)
    {
        Visao.Distancia = FVector::Dist2D(OAlvo->GetActorLocation(), GetActorLocation());
        Visao.AlvoIniciandoGolpe = CombateDoAlvo->GetEstado() == EPDSEstado::Atacando && CombateDoAlvo->GetTempoNoGolpe() < JanelaDeReacao;
    }
    const UPDSSubsistemaLuta* Luta = GetLuta();
    Visao.FichaLivre = Luta && Luta->FichaLivre(IdDaFicha());
    return Visao;
}

void APDSInimigo::Obedecer(const FDecisaoIa& Decisao, const AActor* OAlvo, float DeltaSeconds)
{
    if (Decisao.Acao != EAcaoIa::Defender && Combate->GetEstado() == EPDSEstado::Defendendo)
    {
        Combate->DefinirDefesa(false);
    }

    switch (Decisao.Acao)
    {
    case EAcaoIa::Nada:
        break;
    case EAcaoIa::Esperar:
        Encarar(OAlvo, DeltaSeconds, false);
        break;
    case EAcaoIa::Defender:
        Encarar(OAlvo, DeltaSeconds, true);
        Combate->DefinirDefesa(true);
        break;
    case EAcaoIa::Aproximar:
        if (OAlvo)
        {
            // Chega pelo lado do cerco, no eixo da tela (como no protótipo, que cercava pela esquerda e pela direita).
            const FVector Eixo = EixoDoCerco.GetSafeNormal2D();
            AndarAte(OAlvo->GetActorLocation() + Eixo * (Decisao.LadoDoCerco * Decisao.DistanciaAlvo));
        }
        break;
    case EAcaoIa::Afastar:
        if (OAlvo)
        {
            const FVector Fuga = (GetActorLocation() - OAlvo->GetActorLocation()).GetSafeNormal2D();
            AndarAte(OAlvo->GetActorLocation() + Fuga * Decisao.DistanciaAlvo);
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
}

void APDSInimigo::AndarAte(const FVector& Destino)
{
    FVector Caminho = Destino - GetActorLocation();
    Caminho.Z = 0.f;
    if (Caminho.SizeSquared() > FMath::Square(ToleranciaDeChegada))
    {
        AddMovementInput(Caminho.GetSafeNormal());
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

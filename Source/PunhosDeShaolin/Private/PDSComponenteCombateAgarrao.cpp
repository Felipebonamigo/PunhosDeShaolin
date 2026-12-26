// PUNHOS DE SHAOLIN — agarrão, arremesso e finalização do componente de combate. Ver PDSComponenteCombate.h.
//
// As regras (quem dá para agarrar, quanto dura, joelhadas, danos do arremesso, pontos da finalização) são do núcleo
// (Nucleo/PDSRegras.h, seção Agarrão). Aqui só se prende o corpo na frente, se lança o preso e se toca a montagem.
#include "PDSComponenteCombate.h"
#include "PDSArmaNoChao.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSJuntos.h"
#include "PDSSubsistemaLuta.h"

#include "PunhosDeShaolin.h"
#include "Animation/AnimMontage.h"
#include "CollisionQueryParams.h"
#include "Components/CapsuleComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/CharacterMovementComponent.h"

using namespace PDS::Regras;

namespace
{
// Como no corpo lançado: o primeiro quadro do voo ainda está no chão.
constexpr float TempoMinimoDoVoo = 0.1f;
}

AActor* UPDSComponenteCombate::GetPreso() const
{
    return Preso.IsValid() ? Preso->GetOwner() : nullptr;
}

bool UPDSComponenteCombate::TemCompanheiroCaidoPerto() const
{
    const AActor* Dono = GetOwner();
    UWorld* Mundo = GetWorld();
    if (!Dono || !Mundo || Lado != EPDSLado::Jogador)
    {
        return false;
    }
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        const UPDSComponenteCombate* Outro = *It != Dono ? It->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (Outro && Outro->Lado == EPDSLado::Jogador && !Outro->EstaVivo()
            && FVector::Dist2D(It->GetActorLocation(), Dono->GetActorLocation()) <= DistanciaParaLevantar)
        {
            return true;
        }
    }
    return false;
}

// ── O botão ──────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCombate::Agarrar()
{
    if (Estado == EPDSEstado::Agarrando)
    {
        Arremessar();
        return;
    }
    if (Estado != EPDSEstado::Livre)
    {
        return;
    }
    UPDSComponenteCombate* Alvo = AcharQuemAgarrar();
    const EAgarrar Decisao = DecidirAgarrar(Alvo ? Alvo->RetratoParaAgarrar() : FAlvoDoAgarrao());
    // O tonto é finalizado mesmo com arma na mão (ela cai no chão). Fora isso, a arma na mão vai arremessada; e
    // mão vazia sem ninguém para segurar pega a arma do chão que estiver perto.
    if (TemArma())
    {
        if (Decisao == EAgarrar::Finalizar)
        {
            SoltarArma();
        }
        else
        {
            ArremessarArmaDaMao();
            return;
        }
    }
    else if (Decisao == EAgarrar::Soco && Lado == EPDSLado::Jogador)
    {
        if (APDSArmaNoChao* Arma = APDSArmaNoChao::MaisPerto(GetOwner(), RaioDePegarArma))
        {
            if (Arma->SerPega(this))
            {
                return;
            }
        }
    }
    switch (Decisao)
    {
    case EAgarrar::Finalizar: Finalizar(Alvo, ComandoContra(Alvo, false)); break;
    case EAgarrar::Agarrar: ComecarAgarrao(Alvo); break;
    case EAgarrar::Soco: IniciarGolpe(TEXT("soco1")); break;
    }
}

UPDSComponenteCombate* UPDSComponenteCombate::AcharQuemAgarrar() const
{
    const AActor* Dono = GetOwner();
    UWorld* Mundo = GetWorld();
    if (!Dono || !Mundo)
    {
        return nullptr;
    }
    TArray<FOverlapResult> Sobrepostos;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSAgarrao), false, Dono);
    Mundo->OverlapMultiByObjectType(Sobrepostos, Dono->GetActorLocation(), FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn),
        FCollisionShape::MakeSphere(FMath::Max(AlcanceDoAgarrao, AlcanceDaFinalizacao)), Parametros);

    const FVector Frente = Dono->GetActorForwardVector().GetSafeNormal2D();
    // Para onde ele olhava antes de virar para a mira (ver AMaoAcha).
    float AntesX = 0.f;
    float AntesY = 0.f;
    OlharParaOComando(OlharDaMira, static_cast<float>(Frente.X), static_cast<float>(Frente.Y), AntesX, AntesY);
    const FVector Antes = FVector(AntesX, AntesY, 0.f).GetSafeNormal2D();
    UPDSComponenteCombate* Melhor = nullptr;
    float MelhorDistancia = TNumericLimits<float>::Max();
    int32 MelhorPreferencia = -1;
    for (const FOverlapResult& Sobreposto : Sobrepostos)
    {
        AActor* Outro = Sobreposto.GetActor();
        UPDSComponenteCombate* Combate = Outro ? Outro->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Combate || Combate == this || Combate->Lado == Lado || !Combate->EstaVivo() || Combate->Captor.IsValid())
        {
            continue;
        }
        const FVector Para = Outro->GetActorLocation() - Dono->GetActorLocation();
        const float Distancia = static_cast<float>(Para.Size2D());
        const FVector Rumo = Para.GetSafeNormal2D();
        const EAgarrar Decisao = DecidirAgarrar(Combate->RetratoParaAgarrar());
        if (Distancia > AlcanceDaMao(Decisao) || !AMaoAcha(static_cast<float>(FVector::DotProduct(Frente, Rumo)), static_cast<float>(FVector::DotProduct(Antes, Rumo)), Decisao))
        {
            continue;
        }
        // Um caído na frente não rouba o botão de quem está em pé logo atrás dele.
        const int32 Preferencia = Decisao == EAgarrar::Finalizar ? 2 : Decisao == EAgarrar::Agarrar ? 1 : 0;
        if (Preferencia > MelhorPreferencia || (Preferencia == MelhorPreferencia && Distancia < MelhorDistancia))
        {
            MelhorPreferencia = Preferencia;
            MelhorDistancia = Distancia;
            Melhor = Combate;
        }
    }
    return Melhor;
}

FAlvoDoAgarrao UPDSComponenteCombate::RetratoParaAgarrar() const
{
    FAlvoDoAgarrao Retrato;
    Retrato.Existe = true;
    Retrato.NoChao = !EstaNoAr() && Estado != EPDSEstado::Lancado;
    Retrato.EmPe = Estado == EPDSEstado::Livre || Estado == EPDSEstado::Atacando || Estado == EPDSEstado::Atingido
        || Estado == EPDSEstado::Defendendo || Estado == EPDSEstado::Tonto;
    Retrato.Tonto = Estado == EPDSEstado::Tonto;
    Retrato.Chefe = bChefe;
    Retrato.Armadura = bArmadura;
    return Retrato;
}

// ── Segurando ────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCombate::ComecarAgarrao(UPDSComponenteCombate* Alvo)
{
    if (!Alvo)
    {
        return;
    }
    InterromperGolpe();
    Encarar(Alvo->GetOwner());
    Preso = Alvo;
    Agarrao = FAgarrao();
    JoelhadaRestante = 0.f;
    MudarEstado(EPDSEstado::Agarrando);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    TocarUmaVez(MontagemAgarrar);
    Alvo->SerAgarrado(this);
    AoAgarrar.Broadcast(Alvo->GetOwner());
    if (Lado == EPDSLado::Jogador)
    {
        UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("segurandoInimigo"));
    }
}

void UPDSComponenteCombate::SerAgarrado(UPDSComponenteCombate* Quem)
{
    InterromperGolpe();
    SoltarPreso();
    Captor = Quem;
    MudarEstado(EPDSEstado::Agarrado);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    TocarUmaVez(MontagemAgarrado);
}

void UPDSComponenteCombate::AtualizarAgarrao(float DeltaTime)
{
    if (!Preso.IsValid() || Preso->Estado != EPDSEstado::Agarrado || Preso->Captor.Get() != this)
    {
        Preso.Reset();
        MudarEstado(EPDSEstado::Livre);
        return;
    }
    if (JoelhadaRestante > 0.f)
    {
        JoelhadaRestante = FMath::Max(0.f, JoelhadaRestante - DeltaTime);
        if (JoelhadaRestante <= 0.f)
        {
            // A joelhada e o susto dela tomaram o lugar das poses, e o estado não mudou para trazê-las de volta.
            TocarPose();
            Preso->TocarPose();
        }
    }
    if (!AvancarAgarrao(Agarrao, DeltaTime))
    {
        // Ninguém fez nada: o preso se solta sozinho.
        SoltarPreso();
        MudarEstado(EPDSEstado::Livre);
        return;
    }
    // Prende o corpo na frente, olhando para mim.
    AActor* Dono = GetOwner();
    AActor* Outro = Preso->GetOwner();
    if (Dono && Outro)
    {
        FVector Lugar = Dono->GetActorLocation() + Dono->GetActorForwardVector().GetSafeNormal2D() * DistanciaDoAgarrao;
        Lugar.Z = Outro->GetActorLocation().Z;
        // Com varredura: o preso não entra na parede (os lutadores ele atravessa, AtualizarAtravessar).
        Outro->SetActorLocation(Lugar, true);
        Preso->Encarar(Dono);
    }
}

void UPDSComponenteCombate::Joelhada()
{
    UPDSComponenteCombate* Alvo = Preso.Get();
    if (!Alvo || JoelhadaRestante > 0.f)
    {
        return;
    }
    if (PedirJoelhada(Agarrao) == EJoelhada::Arremesso)
    {
        Arremessar();
        return;
    }
    const FGolpe* Dados = AcharGolpe(TEXT("joelhada"));
    if (!Dados)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: o lutador '%s' não tem 'joelhada' em Data/Golpes.csv."), *GetNameSafe(GetOwner()), *Lutador.ToString());
        return;
    }
    if (const TObjectPtr<UAnimMontage>* Montagem = Montagens.Find(TEXT("joelhada")))
    {
        TocarMontagem(*Montagem, Dados->Total);
    }
    JoelhadaRestante = Dados->Total;

    AActor* AlvoAtor = Alvo->GetOwner();
    FAcertoEntrada AcertoDoJoelho = AcertoDaJoelhada(*Dados);
    AcertoDoJoelho.Dano *= MultiplicadorDeDano;
    const FAcertoResultado Resultado = Alvo->ReceberGolpe(AcertoDoJoelho, GetOwner());
    if (Lado == EPDSLado::Jogador)
    {
        SomarAcerto(Resultado.DanoAplicado, !PDS::Regras::EstaNaFuria(Furia));
        TremerCamera(Resultado.Forte ? 1.f : TremorLeve);
    }
    Congelar(Dados->Congela);
    Alvo->Congelar(Dados->Congela);
    GolpeDoUltimoAcerto = TEXT("joelhada");
    AoAcertar.Broadcast(AlvoAtor, Resultado.DanoAplicado, PDSParaReacao(Resultado.Reacao), AlvoAtor ? AlvoAtor->GetActorLocation() : FVector::ZeroVector);
    if (Resultado.Reacao == EReacao::Morto)
    {
        Preso.Reset();
        MudarEstado(EPDSEstado::Livre);
    }
}

void UPDSComponenteCombate::SoltarPreso()
{
    if (UPDSComponenteCombate* Alvo = Preso.Get())
    {
        if (Alvo->Captor.Get() == this)
        {
            Alvo->SerSolto();
        }
    }
    Preso.Reset();
}

void UPDSComponenteCombate::SerSolto()
{
    Captor.Reset();
    if (Estado == EPDSEstado::Agarrado)
    {
        if (ACharacter* Personagem = GetPersonagem())
        {
            Personagem->StopAnimMontage();
        }
        MudarEstado(EPDSEstado::Livre);
    }
}

// ── Arremesso ────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCombate::Arremessar()
{
    UPDSComponenteCombate* Alvo = Preso.Get();
    AActor* Dono = GetOwner();
    if (!Alvo || !Dono)
    {
        Preso.Reset();
        MudarEstado(EPDSEstado::Livre);
        return;
    }
    // Para onde o analógico aponta; sem analógico, para a frente.
    FVector Direcao = Mira.GetSafeNormal2D();
    if (Mira.Size2D() < 0.3f)
    {
        Direcao = Dono->GetActorForwardVector().GetSafeNormal2D();
    }
    Dono->SetActorRotation(FRotator(0.f, Direcao.Rotation().Yaw, 0.f));
    // O preso passa para o lado do arremesso antes de voar: jogado para trás, ele não sai de dentro do monge.
    if (AActor* AlvoAtor = Alvo->GetOwner())
    {
        FVector Lugar = Dono->GetActorLocation() + Direcao * DistanciaDoAgarrao;
        Lugar.Z = AlvoAtor->GetActorLocation().Z;
        AlvoAtor->SetActorLocation(Lugar, true);
    }

    Preso.Reset();
    Agarrao = FAgarrao();
    MudarEstado(EPDSEstado::Arremessando);
    TocarUmaVez(MontagemArremessar);
    Alvo->SerArremessado(this, Direcao);
    RegistrarEstilo(EAcaoDeEstilo::Arremesso);
    AoArremessar.Broadcast(Alvo->GetOwner());
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->AnunciarFixo(EPDSAnuncio::Arremesso, GetOwner());
    }
}

void UPDSComponenteCombate::SerArremessado(UPDSComponenteCombate* Quem, const FVector& Direcao)
{
    Captor.Reset();
    Arremessador = Quem;
    LembrarEmpurrao(Quem);
    Atropelados.Reset();
    MudarEstado(EPDSEstado::Arremessado);
    if (Quem)
    {
        Encarar(Quem->GetOwner());
    }
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->GravityScale = GravidadeNoAr;
    }
    if (ACharacter* Personagem = GetPersonagem())
    {
        Personagem->StopAnimMontage();
        Personagem->LaunchCharacter(Direcao * VelocidadeDoArremesso + FVector(0.f, 0.f, SubidaDoArremesso), true, true);
    }
    TocarUmaVez(MontagemArremessado);
}

void UPDSComponenteCombate::AtualizarArremessado()
{
    ACharacter* Personagem = GetPersonagem();
    UCharacterMovementComponent* Movimento = GetMovimento();
    UWorld* Mundo = GetWorld();
    if (!Personagem || !Movimento || !Mundo)
    {
        return;
    }
    UPDSComponenteCombate* QuemJogou = Arremessador.Get();

    // Pousou: machuca na queda e fica caído (ou morre).
    if (TempoNoEstado >= TempoMinimoDoVoo && Movimento->IsMovingOnGround())
    {
        Movimento->GravityScale = GravidadeNormal;
        Movimento->Velocity *= 0.2f;
        UltimoAcerto = AcertoDaQuedaDoArremesso();
        DirecaoDoUltimoAcerto = FVector::ZeroVector;
        const FAcertoResultado Resultado = ResolverAcerto(UltimoAcerto, RetratoComoAlvo(nullptr), DificuldadeDasRegras());
        Vida = Resultado.VidaRestante;
        const bool bMorreu = Resultado.Reacao == EReacao::Morto;
        MudarEstado(bMorreu ? EPDSEstado::Morto : EPDSEstado::Caido);
        AActor* Origem = QuemJogou ? QuemJogou->GetOwner() : nullptr;
        if (QuemJogou)
        {
            QuemJogou->RegistrarAcertoSemChi(Personagem, Resultado);
            QuemJogou->TremerCamera(TremorDoArremessoNoChao);
        }
        AoReceber.Broadcast(Origem, Resultado.DanoAplicado, bMorreu ? EPDSReacao::Morto : EPDSReacao::Derrubado, Vida);
        if (bMorreu)
        {
            AoMorrer.Broadcast(Origem);
        }
        Arremessador.Reset();
        return;
    }

    // No voo: atropela os companheiros dele (uma vez cada).
    const float Raio = Personagem->GetCapsuleComponent() ? Personagem->GetCapsuleComponent()->GetScaledCapsuleRadius() * 2.f : 70.f;
    TArray<FOverlapResult> Sobrepostos;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSAtropelo), false, Personagem);
    Mundo->OverlapMultiByObjectType(Sobrepostos, Personagem->GetActorLocation(), FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn),
        FCollisionShape::MakeSphere(Raio), Parametros);
    for (const FOverlapResult& Sobreposto : Sobrepostos)
    {
        AActor* Outro = Sobreposto.GetActor();
        UPDSComponenteCombate* Combate = Outro ? Outro->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Combate || Combate == this || Combate->Lado != Lado || !Combate->EstaVivo() || Atropelados.Contains(Outro))
        {
            continue;
        }
        if (Combate->GetEstado() == EPDSEstado::Caido || Combate->GetEstado() == EPDSEstado::Levantando)
        {
            continue;
        }
        Atropelados.Add(Outro);
        // O atropelo é de quem jogou: os pontos, o estilo e a morte vão para ele (sem ele, para o corpo voando).
        AActor* Autor = QuemJogou && QuemJogou->GetOwner() ? QuemJogou->GetOwner() : Personagem;
        const FAcertoResultado Resultado = Combate->ReceberGolpe(AcertoDoAtropelo(), Autor);
        Combate->Congelar(CongelamentoDoAtropelo);
        if (QuemJogou)
        {
            QuemJogou->RegistrarAcertoSemChi(Outro, Resultado);
        }
    }
}

// ── Finalização ──────────────────────────────────────────────────────────────────────────
// Finalizar (o roteiro de cada finalização) mora em PDSComponenteCombateFinalizacao.cpp.

void UPDSComponenteCombate::SerFinalizado(UPDSComponenteCombate* Quem)
{
    InterromperGolpe();
    SoltarPreso();
    Captor.Reset();
    Finalizador = Quem;
    bFoiFinalizado = true;
    MudarEstado(EPDSEstado::Finalizado);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    if (Quem)
    {
        Encarar(Quem->GetOwner());
    }
    TocarUmaVez(MontagemFinalizado);
}

void UPDSComponenteCombate::MorrerNaFinalizacao()
{
    UPDSComponenteCombate* Quem = Finalizador.Get();
    AActor* Origem = Quem ? Quem->GetOwner() : nullptr;
    const float Dano = Vida;
    Vida = 0.f;
    MudarEstado(EPDSEstado::Morto);
    if (Quem)
    {
        Quem->TremerCamera(1.2f);
    }
    if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
    {
        Luta->Clarear(EPDSClarao::MorteFinalizada);
    }
    AoReceber.Broadcast(Origem, Dano, EPDSReacao::Morto, 0.f);
    AoMorrer.Broadcast(Origem);
    Finalizador.Reset();
}

// ── Ajudantes ────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCombate::Encarar(const AActor* Outro)
{
    AActor* Dono = GetOwner();
    if (!Dono || !Outro)
    {
        return;
    }
    const FVector Para = (Outro->GetActorLocation() - Dono->GetActorLocation()).GetSafeNormal2D();
    if (!Para.IsNearlyZero())
    {
        Dono->SetActorRotation(FRotator(0.f, Para.Rotation().Yaw, 0.f));
    }
}

void UPDSComponenteCombate::TocarUmaVez(UAnimMontage* Montagem)
{
    if (Montagem)
    {
        TocarMontagem(Montagem, Montagem->GetPlayLength());
    }
}

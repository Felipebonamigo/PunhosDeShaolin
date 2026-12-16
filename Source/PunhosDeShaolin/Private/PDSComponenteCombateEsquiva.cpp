// PUNHOS DE SHAOLIN — esquiva e golpe direcional no combate. As regras estão em Nucleo/PDSEsquiva.h.
#include "PDSComponenteCombate.h"

#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "PDSInstanciaDoJogo.h"
#include "TimerManager.h"

using namespace PDS::Regras;

void UPDSComponenteCombate::DefinirMira(FVector Direcao)
{
    const bool bEraFraca = Mira.SizeSquared() < FMath::Square(LimiarDoDirecional);
    Mira = Direcao;
    // Segurando a defesa, empurrar o analógico é esquiva.
    if (Estado == EPDSEstado::Defendendo && bEraFraca && Mira.SizeSquared() >= FMath::Square(LimiarDoDirecional))
    {
        Esquivar(Mira);
    }
}

bool UPDSComponenteCombate::Esquivar(FVector Direcao)
{
    ACharacter* Personagem = GetPersonagem();
    UCharacterMovementComponent* Movimento = GetMovimento();
    const FVector Para = Direcao.GetSafeNormal2D();
    if (!Personagem || !Movimento || Para.IsNearlyZero() || EstaNoAr())
    {
        return false;
    }
    if (Estado != EPDSEstado::Livre && Estado != EPDSEstado::Defendendo)
    {
        return false;
    }
    if (!ComecarEsquiva(Esquiva))
    {
        return false;
    }
    MudarEstado(EPDSEstado::Esquivando);
    DirecaoDaEsquiva = Para;
    Personagem->LaunchCharacter(Para * VelocidadeDaEsquiva(), true, false);

    // O passo certo para o lado em relação a onde o monge olha (ele não gira na esquiva).
    const FVector Frente = Personagem->GetActorForwardVector().GetSafeNormal2D();
    const FVector Direita = Personagem->GetActorRightVector().GetSafeNormal2D();
    const float NaFrente = static_cast<float>(FVector::DotProduct(Para, Frente));
    const float NaDireita = static_cast<float>(FVector::DotProduct(Para, Direita));
    UAnimMontage* Passo = FMath::Abs(NaFrente) >= FMath::Abs(NaDireita)
        ? (NaFrente >= 0.f ? MontagemEsquivaFrente : MontagemEsquivaTras)
        : (NaDireita >= 0.f ? MontagemEsquivaDireita : MontagemEsquivaEsquerda);
    if (Passo)
    {
        TocarMontagem(Passo, DuracaoDaEsquiva);
    }
    AoEsquivar.Broadcast(false);
    return true;
}

void UPDSComponenteCombate::AtualizarEsquiva(float DeltaTime)
{
    // O passo anda inteiro: a velocidade é reaplicada até o fim da invulnerabilidade (como o avanço dos golpes).
    if (Estado == EPDSEstado::Esquivando && EsquivaAndando(Esquiva))
    {
        if (UCharacterMovementComponent* Movimento = GetMovimento())
        {
            const FVector Passo = DirecaoDaEsquiva * VelocidadeDaEsquiva();
            Movimento->Velocity.X = Passo.X;
            Movimento->Velocity.Y = Passo.Y;
        }
    }
    if (AvancarEsquiva(Esquiva, DeltaTime) && Estado == EPDSEstado::Esquivando)
    {
        if (UCharacterMovementComponent* Movimento = GetMovimento())
        {
            Movimento->Velocity *= 0.2f;
        }
        MudarEstado(EPDSEstado::Livre);
    }
}

void UPDSComponenteCombate::CameraLentaDaEsquiva()
{
    // Não briga com a câmera lenta da finalização, nem com outra esquiva perfeita já lenta.
    if (bCameraLentaLigada || bLentaDaEsquiva || UGameplayStatics::GetGlobalTimeDilation(this) < 0.99f
        || !UPDSInstanciaDoJogo::CameraLentaPermitida(this))
    {
        return;
    }
    UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return;
    }
    bLentaDaEsquiva = true;
    UGameplayStatics::SetGlobalTimeDilation(this, RitmoDaCameraLenta);
    // O relógio do mundo anda devagar: o tempo real vira tempo de jogo vezes o ritmo.
    Mundo->GetTimerManager().SetTimer(TimerDaEsquiva, FTimerDelegate::CreateWeakLambda(this, [this]()
    {
        if (bLentaDaEsquiva && !bCameraLentaLigada && !OutroComCameraLenta())
        {
            UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
        }
        bLentaDaEsquiva = false;
    }), PDS::Regras::CameraLentaDaEsquiva * RitmoDaCameraLenta, false);
}

void UPDSComponenteCombate::GolpeNaDirecao(FVector Direcao)
{
    AActor* Dono = GetOwner();
    UWorld* Mundo = GetWorld();
    const FVector Para = Direcao.GetSafeNormal2D();
    if (!Dono || !Mundo || Para.IsNearlyZero())
    {
        return;
    }
    // A direção vale só para este soco (o arremesso de quem está agarrando a lê): a mira do analógico esquerdo volta
    // logo depois, senão a defesa virava esquiva, o poder e o pulo saíam para o lado do soco.
    const FVector MiraDoAnalogico = Mira;
    Mira = Para;
    // Só gira se o soco vai mesmo sair (livre, ou emendando a sequência).
    const bool bVaiGolpear = Estado == EPDSEstado::Livre
        || (Estado == EPDSEstado::Atacando && bTemGolpe && PodeEmendar(GolpeAtual, TempoNoGolpe, bAcertouNoGolpe));
    if (bVaiGolpear)
    {
        // Os inimigos vivos, relativos ao monge; mira no que estiver no cone.
        TArray<AActor*> Candidatos;
        std::vector<FPlano> Relativos;
        const FVector Aqui = Dono->GetActorLocation();
        for (TActorIterator<APawn> It(Mundo); It; ++It)
        {
            const UPDSComponenteCombate* Outro = It->FindComponentByClass<UPDSComponenteCombate>();
            // O caído e o que levanta ficam de fora: o soco passa por cima deles.
            if (!Outro || Outro == this || Outro->Lado == Lado || !Outro->EstaVivo()
                || Outro->GetEstado() == EPDSEstado::Caido || Outro->GetEstado() == EPDSEstado::Levantando)
            {
                continue;
            }
            const FVector Rel = It->GetActorLocation() - Aqui;
            Candidatos.Add(*It);
            Relativos.push_back(FPlano{ static_cast<float>(Rel.X), static_cast<float>(Rel.Y) });
        }
        const int Escolhido = EscolherAlvoNaDirecao(Relativos, FPlano{ static_cast<float>(Para.X), static_cast<float>(Para.Y) });
        const FVector Olhar = Candidatos.IsValidIndex(Escolhido)
            ? (Candidatos[Escolhido]->GetActorLocation() - Aqui).GetSafeNormal2D() : Para;
        if (!Olhar.IsNearlyZero())
        {
            Dono->SetActorRotation(FRotator(0.f, Olhar.Rotation().Yaw, 0.f));
        }
    }
    Soco();
    Mira = MiraDoAnalogico;
}

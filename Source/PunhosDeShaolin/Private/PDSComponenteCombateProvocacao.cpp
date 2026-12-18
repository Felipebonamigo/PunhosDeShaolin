// PUNHOS DE SHAOLIN — a provocação no combate. As regras estão em Nucleo/PDSProvocacao.h.
#include "PDSComponenteCombate.h"

#include "Animation/AnimMontage.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PDSInimigo.h"
#include "PDSInstanciaDoJogo.h"

using namespace PDS::Regras;

namespace
{
// Quem está solto para trocar de alvo (agarrado, voando ou sendo finalizado não muda de ideia).
bool PodeTrocarDeAlvo(const UPDSComponenteCombate* Combate)
{
    if (!Combate || !Combate->EstaVivo())
    {
        return false;
    }
    switch (Combate->GetEstado())
    {
    case EPDSEstado::Agarrado:
    case EPDSEstado::Arremessado:
    case EPDSEstado::Finalizando:
    case EPDSEstado::Finalizado:
        return false;
    default:
        return true;
    }
}
} // namespace

bool UPDSComponenteCombate::Provocar()
{
    AActor* Dono = GetOwner();
    // Só no chão: o pulo também é Livre, e o gesto parava o monge no ar (por cima do vão, caía reto no abismo).
    if (!Dono || Lado != EPDSLado::Jogador || !PodeProvocar(Provocacao, Estado == EPDSEstado::Livre && !EstaNoAr()))
    {
        return false;
    }
    // Os inimigos em volta, e quem deles a provocação puxa.
    TArray<APDSInimigo*> Inimigos;
    std::vector<FPuxavel> Puxaveis;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        APDSInimigo* Inimigo = *It;
        const UPDSComponenteCombate* Outro = Inimigo ? Inimigo->Combate.Get() : nullptr;
        if (!Outro)
        {
            continue;
        }
        FPuxavel P;
        P.Distancia = static_cast<float>(FVector::Dist2D(Inimigo->GetActorLocation(), Dono->GetActorLocation()));
        P.Chefe = Outro->EhChefe();
        P.PodeTrocar = PodeTrocarDeAlvo(Outro);
        Puxaveis.push_back(P);
        Inimigos.Add(Inimigo);
    }
    const std::vector<int> Puxados = ComecarProvocacao(Provocacao, Puxaveis);
    for (const int Indice : Puxados)
    {
        Inimigos[Indice]->SerProvocado(Dono);
    }
    if (Provocacao.PuxouAlguem)
    {
        UPDSInstanciaDoJogo::MedirPor(this, TEXT("provocacoes"));
    }
    // Larga o levantar o companheiro (quem levanta é quem segura o agarrar: um provoca, o outro levanta).
    bSegurandoAgarrar = false;
    // Para no lugar e faz o gesto.
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->StopMovementImmediately();
    }
    MudarEstado(EPDSEstado::Provocando);
    if (MontagemDaProvocacao)
    {
        TocarMontagem(MontagemDaProvocacao, DuracaoDaProvocacao);
    }
    return true;
}

void UPDSComponenteCombate::CortarProvocacao()
{
    if (Estado == EPDSEstado::Provocando)
    {
        MudarEstado(EPDSEstado::Livre);
    }
}

void UPDSComponenteCombate::AtualizarProvocacao(float DeltaTime)
{
    PassarRecargaDaProvocacao(Provocacao, DeltaTime);
    if (Estado != EPDSEstado::Provocando || TempoNoEstado < DuracaoDaProvocacao)
    {
        return;
    }
    // Aguentou até o fim: o chi entra antes de voltar a ficar livre (MudarEstado não paga nada).
    const int Ganho = TerminarProvocacao(Provocacao, true);
    Combo.Chi = FMath::Min(ChiMaximo, Combo.Chi + Ganho);
    MudarEstado(EPDSEstado::Livre);
}

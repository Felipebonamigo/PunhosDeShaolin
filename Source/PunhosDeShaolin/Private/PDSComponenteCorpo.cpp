// PUNHOS DE SHAOLIN — a camada do corpo. Ver PDSComponenteCorpo.h.
#include "PDSComponenteCorpo.h"

#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HAL/IConsoleManager.h"
#include "Components/MeshComponent.h"
#include "MotionWarpingComponent.h"
#include "NiagaraComponent.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "PDSComponenteCombate.h"
#include "PDSPisao.h"
#include "PunhosDeShaolin.h"

using namespace PDS::Regras;

namespace
{
TAutoConsoleVariable<int32> CVarPDSCorpo(
    TEXT("pds.Corpo"), 1,
    TEXT("Camada do corpo (ajuste do golpe, reação com física, boneco de pano): 1 ligada, 0 desligada, para comparar."),
    ECVF_Default);

bool CorpoLigado()
{
    return CVarPDSCorpo.GetValueOnGameThread() != 0;
}

// Nome próprio (não "ParaNucleo"): no unity build os .cpp se juntam e os namespaces anônimos também.
EReacao ReacaoDoCorpoNoNucleo(EPDSReacao Reacao)
{
    switch (Reacao)
    {
    case EPDSReacao::Bloqueou: return EReacao::Bloqueou;
    case EPDSReacao::Atingido: return EReacao::Atingido;
    case EPDSReacao::Lancado: return EReacao::Lancado;
    case EPDSReacao::Malabarismo: return EReacao::Malabarismo;
    case EPDSReacao::Derrubado: return EReacao::Derrubado;
    case EPDSReacao::Aguentou: return EReacao::Aguentou;
    case EPDSReacao::Morto: return EReacao::Morto;
    }
    return EReacao::Atingido;
}
} // namespace

UPDSComponenteCorpo::UPDSComponenteCorpo()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = false;
    // Molas firmes: a parte balança e volta, não fica mole como um boneco.
    MolasDaReacao.bIsLocalSimulation = false;
    MolasDaReacao.OrientationStrength = 1000.f;
    MolasDaReacao.AngularVelocityStrength = 100.f;
    MolasDaReacao.PositionStrength = 1000.f;
    MolasDaReacao.VelocityStrength = 100.f;
}

void UPDSComponenteCorpo::BeginPlay()
{
    Super::BeginPlay();
    AActor* Dono = GetOwner();
    Combate = Dono ? Dono->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    if (!Combate)
    {
        return;
    }
    Combate->AoIniciarGolpe.AddDynamic(this, &UPDSComponenteCorpo::QuandoIniciarGolpe);
    Combate->AoReceber.AddDynamic(this, &UPDSComponenteCorpo::QuandoReceber);
    Ajuste = Dono->FindComponentByClass<UMotionWarpingComponent>();
    AnimacaoFisica = Dono->FindComponentByClass<UPhysicalAnimationComponent>();
    if (AnimacaoFisica)
    {
        AnimacaoFisica->SetSkeletalMeshComponent(GetMalha());
    }
    if (bAjustarGolpe && !Ajuste)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: sem UMotionWarpingComponent; o golpe não se ajusta ao alvo."), *GetNameSafe(Dono));
    }
}

void UPDSComponenteCorpo::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (Combate)
    {
        Combate->AoIniciarGolpe.RemoveDynamic(this, &UPDSComponenteCorpo::QuandoIniciarGolpe);
        Combate->AoReceber.RemoveDynamic(this, &UPDSComponenteCorpo::QuandoReceber);
    }
    Super::EndPlay(EndPlayReason);
}

ACharacter* UPDSComponenteCorpo::GetPersonagem() const
{
    return Cast<ACharacter>(GetOwner());
}

USkeletalMeshComponent* UPDSComponenteCorpo::GetMalha() const
{
    const ACharacter* Personagem = GetPersonagem();
    return Personagem ? Personagem->GetMesh() : nullptr;
}

// ── Ajuste do golpe ──────────────────────────────────────────────────────────────────────
void UPDSComponenteCorpo::QuandoIniciarGolpe(FName /*Golpe*/, bool /*bEspecial*/)
{
    AActor* Dono = GetOwner();
    UWorld* Mundo = GetWorld();
    if (!Dono || !Mundo || !Combate || !Ajuste)
    {
        return;
    }
    if (!bAjustarGolpe || !CorpoLigado())
    {
        Ajuste->RemoveWarpTarget(NomeDoAlvo);
        return;
    }
    const FGolpe& Golpe = Combate->GetGolpeAtual();
    const bool bPisao = Golpe.Id == IdDoPisao;
    // Os adversários vivos, relativos a este lutador. Caído só conta para o pisão (o soco não mergulha no chão).
    std::vector<FPlano> Relativos;
    const FVector Aqui = Dono->GetActorLocation();
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        const UPDSComponenteCombate* Outro = It->FindComponentByClass<UPDSComponenteCombate>();
        if (!Outro || Outro == Combate || Outro->Lado == Combate->Lado || !Outro->EstaVivo())
        {
            continue;
        }
        if ((Outro->GetEstado() == EPDSEstado::Caido) != bPisao)
        {
            continue;
        }
        const FVector Rel = It->GetActorLocation() - Aqui;
        Relativos.push_back(FPlano{ static_cast<float>(Rel.X), static_cast<float>(Rel.Y) });
    }
    const FVector Frente = Dono->GetActorForwardVector().GetSafeNormal2D();
    const FAjusteDoGolpe Resultado = AjustarGolpe(Golpe, Relativos, FPlano{ static_cast<float>(Frente.X), static_cast<float>(Frente.Y) });
    if (!Resultado.TemAlvo)
    {
        Ajuste->RemoveWarpTarget(NomeDoAlvo);
        return;
    }
    const FVector Destino = Aqui + FVector(Resultado.Destino.X, Resultado.Destino.Y, 0.f);
    Ajuste->AddOrUpdateWarpTargetFromLocationAndRotation(NomeDoAlvo, Destino, FRotator(0.f, Resultado.Rumo, 0.f));
}

// ── Reação ───────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCorpo::QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float /*VidaRestante*/)
{
    const AActor* Dono = GetOwner();
    if (!Dono || !Combate || bSolto || bSoltarPendente || !CorpoLigado())
    {
        return;
    }
    FPancada Pancada;
    Pancada.Dano = Dano;
    Pancada.Reacao = ReacaoDoCorpoNoNucleo(Reacao);
    // A parte: a do golpe que está saindo de quem bateu. Projétil e arremesso não têm golpe na mão: o peito.
    const UPDSComponenteCombate* Quem = Origem ? Origem->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    Pancada.Parte = Quem && Quem->TemGolpe() ? ParteDoGolpe(Quem->GetGolpeAtual()) : EParteDoCorpo::Peito;
    // De onde veio: de quem bateu (o projétil está onde acertou); sem origem, ou do cenário (a armadilha empurra no
    // rumo do voo, ver ReceberGolpe), ao contrário do último acerto.
    const FVector Aqui = Dono->GetActorLocation();
    // O baque na parede também: vem de quem lançou, mas o corpo vai para longe da parede.
    const bool bDoCenario = (Origem && !Quem && !Origem->GetInstigator()) || Combate->NoBaqueDaParede();
    const FVector DeOnde = Origem && !bDoCenario ? (Origem->GetActorLocation() - Aqui)
                                                 : -Combate->GetDirecaoDoUltimoAcerto() * 100.f;
    Pancada.DeOnde = FPlano{ static_cast<float>(DeOnde.X), static_cast<float>(DeOnde.Y) };
    const FVector Frente = Dono->GetActorForwardVector().GetSafeNormal2D();
    Pancada.Frente = FPlano{ static_cast<float>(Frente.X), static_cast<float>(Frente.Y) };
    // O pisão só pega o caído: morto por ele, o corpo já está deitado. O combate grava o acerto antes de avisar.
    Pancada.NoChao = Combate->GetUltimoAcerto().NoChao;
    Pancada.NoVao = Combate->GetUltimoAcerto().NoVao;

    const FReacaoDoCorpo Resultado = ReagirNoCorpo(Pancada);
    if (Resultado.BonecoDePano)
    {
        if (PodeSoltar())
        {
            bSoltarPendente = true;
            SoltarDepois = Resultado;
            SetComponentTickEnabled(true);
        }
        return;
    }
    if (Resultado.Fisica && bReagirComFisica)
    {
        Ceder(Resultado);
    }
}

FName UPDSComponenteCorpo::OssoDa(EParteDoCorpo Parte, bool bPelaDireita) const
{
    switch (Parte)
    {
    case EParteDoCorpo::Cabeca: return OssoDaCabeca;
    case EParteDoCorpo::Peito: return OssoDoPeito;
    case EParteDoCorpo::Barriga: return OssoDaBarriga;
    case EParteDoCorpo::Pernas: return bPelaDireita ? OssoDaPernaDireita : OssoDaPernaEsquerda;
    }
    return OssoDoPeito;
}

void UPDSComponenteCorpo::Ceder(const FReacaoDoCorpo& Reacao)
{
    USkeletalMeshComponent* Malha = GetMalha();
    if (!Malha)
    {
        return;
    }
    const FName Osso = OssoDa(Reacao.Parte, Reacao.PelaDireita);
    if (Osso.IsNone() || !Malha->GetBodyInstance(Osso))
    {
        if (!bAvisouOsso)
        {
            bAvisouOsso = true;
            UE_LOG(LogPunhos, Warning, TEXT("%s: o osso '%s' não tem corpo no Physics Asset; sem reação com física."),
                *GetNameSafe(GetOwner()), *Osso.ToString());
        }
        return;
    }
    // Uma parte por vez: um golpe novo noutra parte termina a anterior.
    if (!OssoCedendo.IsNone() && OssoCedendo != Osso)
    {
        PararDeCeder();
    }
    if (OssoCedendo.IsNone())
    {
        ColisaoAntes = Malha->GetCollisionEnabled();
        if (ColisaoAntes != ECollisionEnabled::QueryAndPhysics)
        {
            Malha->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        }
    }
    if (AnimacaoFisica)
    {
        AnimacaoFisica->ApplyPhysicalAnimationSettingsBelow(Osso, MolasDaReacao, true);
    }
    Malha->SetAllBodiesBelowSimulatePhysics(Osso, true, true);
    PesoNoComeco = FMath::Clamp(Reacao.Peso * MultiplicadorDoPeso, 0.f, 1.f);
    Malha->SetAllBodiesBelowPhysicsBlendWeight(Osso, PesoNoComeco, false, true);
    Malha->AddImpulse(FVector(Reacao.Impulso.X, Reacao.Impulso.Y, 0.f) * MultiplicadorDoImpulso, Osso, true);
    OssoCedendo = Osso;
    TempoCedendo = 0.f;
    DuracaoCedendo = FMath::Max(Reacao.Duracao, 0.05f);
    SetComponentTickEnabled(true);
}

void UPDSComponenteCorpo::PararDeCeder()
{
    USkeletalMeshComponent* Malha = GetMalha();
    if (Malha && !OssoCedendo.IsNone())
    {
        // Tira as molas da parte: sem isto elas ficam na física e puxam o corpo de volta à pose quando ele se soltar.
        if (AnimacaoFisica)
        {
            FPhysicalAnimationData SemMolas = MolasDaReacao;
            SemMolas.OrientationStrength = 0.f;
            SemMolas.AngularVelocityStrength = 0.f;
            SemMolas.PositionStrength = 0.f;
            SemMolas.VelocityStrength = 0.f;
            AnimacaoFisica->ApplyPhysicalAnimationSettingsBelow(OssoCedendo, SemMolas, true);
        }
        Malha->SetAllBodiesBelowPhysicsBlendWeight(OssoCedendo, 0.f, false, true);
        Malha->SetAllBodiesBelowSimulatePhysics(OssoCedendo, false, true);
        if (!bSolto && ColisaoAntes != ECollisionEnabled::QueryAndPhysics)
        {
            Malha->SetCollisionEnabled(ColisaoAntes);
        }
    }
    OssoCedendo = NAME_None;
    SetComponentTickEnabled(false);
}

void UPDSComponenteCorpo::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if (bSoltarPendente)
    {
        const AActor* Dono = GetOwner();
        if (Dono && Dono->CustomTimeDilation < 1.f)
        {
            return;
        }
        bSoltarPendente = false;
        if (PodeSoltar())
        {
            Soltar(SoltarDepois);
        }
        return;
    }
    if (bDesfazendo)
    {
        TempoSeDesfazendo += DeltaTime;
        const float Quanto = FMath::Clamp(TempoSeDesfazendo / TempoDeDesfazer, 0.f, 1.f);
        AActor* Dono = GetOwner();
        if (!Dono)
        {
            return;
        }
        // Todas as malhas do morto: o corpo, a tampa do toco (malha estática) e o que o Blueprint pendurar.
        TArray<UMeshComponent*> Malhas;
        Dono->GetComponents<UMeshComponent>(Malhas);
        for (UMeshComponent* Cada : Malhas)
        {
            Cada->SetScalarParameterValueOnMaterials(ParametroDeSumir, Quanto);
        }
        if (Quanto >= 1.f)
        {
            Dono->Destroy();
        }
        return;
    }
    USkeletalMeshComponent* Malha = GetMalha();
    if (Malha && bSolto)
    {
        // Dorme quando parar (caindo ou escorregando, dormir o congelaria no ar); se nunca parar, no quádruplo.
        constexpr float VelocidadeDoCorpoQuieto = 20.f;     // cm/s na pelve
        TempoSolto += DeltaTime;
        const bool bParado = Malha->GetPhysicsLinearVelocity().SizeSquared() <= FMath::Square(VelocidadeDoCorpoQuieto);
        if (TempoSolto >= SegundosAteAquietar && (bParado || TempoSolto >= SegundosAteAquietar * 4.f))
        {
            Malha->PutAllRigidBodiesToSleep();
            SetComponentTickEnabled(false);
        }
        return;
    }
    if (!Malha || OssoCedendo.IsNone())
    {
        SetComponentTickEnabled(false);
        return;
    }
    TempoCedendo += DeltaTime;
    const float Falta = 1.f - TempoCedendo / DuracaoCedendo;
    if (Falta <= 0.f)
    {
        PararDeCeder();
        return;
    }
    Malha->SetAllBodiesBelowPhysicsBlendWeight(OssoCedendo, PesoNoComeco * Falta, false, true);
}

// ── Morte ────────────────────────────────────────────────────────────────────────────────
bool UPDSComponenteCorpo::PodeSoltar() const
{
    // Sem Physics Asset não há corpo para soltar: o morto ficaria congelado de pé, sem o voo da morte.
    const USkeletalMeshComponent* Malha = GetMalha();
    return bBonecoDePanoNaMorte && Combate && Combate->Lado == EPDSLado::Inimigo && !Combate->EhChefe()
        && !Combate->EstaSendoFinalizado() && Malha && Malha->GetPhysicsAsset();
}

void UPDSComponenteCorpo::Soltar(const FReacaoDoCorpo& Reacao)
{
    ACharacter* Personagem = GetPersonagem();
    USkeletalMeshComponent* Malha = GetMalha();
    if (!Personagem || !Malha)
    {
        return;
    }
    PararDeCeder();
    bSolto = true;
    // Nenhuma mola no corpo solto (as de outras partes que já cederam, inclusive) e nada mais a atualizar nelas.
    if (AnimacaoFisica)
    {
        AnimacaoFisica->SetStrengthMultiplyer(0.f);
        AnimacaoFisica->SetComponentTickEnabled(false);
    }
    // Com a física mandando em tudo, a animação não aparece mais: para de calcular.
    Malha->bPauseAnims = true;
    // O corpo solto bate no cenário, não nos lutadores nem na câmera.
    Malha->SetCollisionProfileName(TEXT("Ragdoll"));
    Malha->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
    Malha->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
    Malha->SetAllBodiesSimulatePhysics(true);
    Malha->SetAllBodiesPhysicsBlendWeight(1.f);
    Malha->WakeAllRigidBodies();
    const FVector Impulso = FVector(Reacao.Impulso.X, Reacao.Impulso.Y, Reacao.Subida) * MultiplicadorDoImpulso;
    // A velocidade do lutador é para a gravidade dele no ar, várias vezes a do mundo; o corpo solto cai com a do mundo.
    // Dividida pela raiz, ele faz o mesmo arco (sem isto, o morto subia a 4 m e saía pelo alto da tela).
    const float NaGravidadeDoMundo = 1.f / FMath::Sqrt(FMath::Max(1.f, Combate ? Combate->GravidadeNoAr : 1.f));
    FVector DoVoo = Personagem->GetVelocity() * NaGravidadeDoMundo;
    if (Reacao.CaiReto)
    {
        DoVoo = FVector(0.f, 0.f, FMath::Min(DoVoo.Z, 0.f));
    }
    Malha->SetAllPhysicsLinearVelocity(DoVoo + Impulso);
    // A cápsula fica onde morreu, longe do corpo que voa: sem colisão nenhuma, não segura lutador, parte arrancada
    // nem câmera. Nada procura o morto pela cápsula (as buscas filtram por EstaVivo).
    if (UCapsuleComponent* Capsula = Personagem->GetCapsuleComponent())
    {
        Capsula->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (UCharacterMovementComponent* Movimento = Personagem->GetCharacterMovement())
    {
        Movimento->StopMovementImmediately();
        Movimento->DisableMovement();
    }
    TempoSolto = 0.f;
    SetComponentTickEnabled(true);
}

void UPDSComponenteCorpo::SoltarNoLugar(bool bPreso)
{
    USkeletalMeshComponent* Malha = GetMalha();
    if (!bBonecoDePanoNaMorte || bSolto || !Malha || !Malha->GetPhysicsAsset())
    {
        return;
    }
    bSoltarPendente = false;
    FReacaoDoCorpo Parado;
    Parado.CaiReto = true;
    Soltar(Parado);
    if (bPreso)
    {
        // O peito fica parado onde entrou; a cabeça, os braços e as pernas pendem dele.
        // (Tirar só o peito da física não serve: ele seguiria a malha, que segue o quadril, e tudo escorregava junto.)
        UPhysicsHandleComponent* Mao = NewObject<UPhysicsHandleComponent>(GetOwner());
        Mao->bSoftLinearConstraint = false;
        Mao->RegisterComponent();
        Mao->GrabComponentAtLocation(Malha, OssoDoPeito, Malha->GetBoneLocation(OssoDoPeito));
    }
}

void UPDSComponenteCorpo::Desfazer()
{
    AActor* Dono = GetOwner();
    if (bDesfazendo || !Dono)
    {
        return;
    }
    // Sem o parâmetro no material não há o que mostrar: parado 1,5 s e sumindo de estalo seria pior. Some já.
    if (ParametroDeSumir.IsNone())
    {
        Dono->Destroy();
        return;
    }
    bDesfazendo = true;
    TempoSeDesfazendo = 0.f;
    // Os efeitos presos ao corpo (o jorro, a queima) param de soltar partículas e acabam sozinhos.
    TArray<UNiagaraComponent*> Efeitos;
    Dono->GetComponents<UNiagaraComponent>(Efeitos);
    for (UNiagaraComponent* Efeito : Efeitos)
    {
        Efeito->Deactivate();
    }
    SetComponentTickEnabled(true);
}

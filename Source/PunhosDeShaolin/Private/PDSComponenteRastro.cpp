// PUNHOS DE SHAOLIN — o rastro da esquiva, o brilho do contra-ataque e a aura da Fúria. Ver PDSComponenteRastro.h.
#include "PDSComponenteRastro.h"

#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/Character.h"
#include "Materials/MaterialInterface.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSComponenteCombate.h"
#include "PDSEsquiva.h"
#include "PDSInstanciaDoJogo.h"

namespace
{
// Os lugares do dado da peça. De 0 a 3 fica a cor do jogador (APDSLutador::PintarNaCorDoJogador).
constexpr int32 DadoDaCor = 0;
constexpr int32 DadoDaForca = 4;
constexpr int32 DadoDoOuro = 5;
constexpr int32 DadoDosOlhos = 6;

// O brilho acompanha a janela, mas não some antes dela; gasto o contra-ataque, apaga nesta velocidade (por segundo).
constexpr float BrilhoNoFimDaJanela = 0.35f;
constexpr float VelocidadeDeApagar = 6.f;

// No fim da Fúria a aura míngua neste tempo (s) até esta força, para o jogador sentir que ela acaba. Sem piscar.
constexpr float AvisoDoFimDaFuria = 1.5f;
constexpr float FuriaNoFim = 0.35f;
} // namespace

UPDSComponenteRastro::UPDSComponenteRastro()
{
    PrimaryComponentTick.bCanEverTick = true;
    // Depois da animação: a sombra copia a pose deste quadro.
    PrimaryComponentTick.TickGroup = TG_PostPhysics;
}

void UPDSComponenteRastro::BeginPlay()
{
    Super::BeginPlay();
    const ACharacter* Dono = Cast<ACharacter>(GetOwner());
    Malha = Dono ? Dono->GetMesh() : nullptr;
    Combate = Dono ? Dono->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    if (!Malha || !Combate)
    {
        SetComponentTickEnabled(false);
        return;
    }
    Combate->AoEsquivar.AddDynamic(this, &UPDSComponenteRastro::QuandoEsquivar);

    // Uma a mais do que o passo deixa: a de ouro.
    const int32 Quantas = MaterialDaSombra ? UPDSInstanciaDoJogo::LimitesDeEfeitos().SombrasDaEsquiva + 1 : 0;
    for (int32 I = 0; I < Quantas; ++I)
    {
        UPoseableMeshComponent* Corpo = NewObject<UPoseableMeshComponent>(GetOwner());
        Corpo->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Corpo->SetCanEverAffectNavigation(false);
        Corpo->SetCastShadow(false);
        Corpo->SetReceivesDecals(false);
        Corpo->SetForcedLOD(DetalheDaSombra);
        Corpo->SetVisibility(false);
        Corpo->RegisterComponent();
        Vestir(*Corpo);
        Sombras.AddDefaulted_GetRef().Corpo = Corpo;
    }
    // Os dois brilhos entram agora, fracos demais para se ver, e saem no primeiro quadro: a placa prepara o desenho deles na
    // abertura da fase, e não no meio da primeira esquiva perfeita ou da primeira Fúria.
    for (float* Qual : { &Brilho, &Furia })
    {
        *Qual = UE_KINDA_SMALL_NUMBER;
        Iluminar();
    }
}

void UPDSComponenteRastro::Vestir(UPoseableMeshComponent& Corpo) const
{
    Corpo.SetSkinnedAssetAndUpdate(Malha->GetSkeletalMeshAsset());
    for (int32 I = 0; I < Corpo.GetNumMaterials(); ++I)
    {
        Corpo.SetMaterial(I, MaterialDaSombra);
    }
}

void UPDSComponenteRastro::QuandoEsquivar(bool bPerfeita)
{
    if (bPerfeita)
    {
        Deixar(TempoDaSombraDeOuro, true);
        return;
    }
    FaltamNoPasso = UPDSInstanciaDoJogo::LimitesDeEfeitos().SombrasDaEsquiva;
    AteAProxima = 0.f;
}

void UPDSComponenteRastro::Deixar(float Dura, bool bDeOuro)
{
    if (!Sombras.IsValidIndex(Proxima) || !Malha->GetSkeletalMeshAsset())
    {
        return;
    }
    FPDSSombraDoPasso& Sombra = Sombras[Proxima];
    Proxima = (Proxima + 1) % Sombras.Num();
    UPoseableMeshComponent& Corpo = *Sombra.Corpo;
    if (Corpo.GetSkinnedAsset() != Malha->GetSkeletalMeshAsset())
    {
        Vestir(Corpo);      // o monge trocou de roupa
    }
    Corpo.SetWorldTransform(Malha->GetComponentTransform());
    Corpo.CopyPoseFromSkeletalComponent(Malha);
    Corpo.RefreshBoneTransforms();      // já: no quadro que vem ela apareceria aqui com a pose antiga

    const TArray<float>& DoMonge = Malha->GetCustomPrimitiveData().Data;
    Corpo.SetCustomPrimitiveDataVector4(DadoDaCor, DoMonge.Num() > DadoDaCor + 3
        ? FVector4(DoMonge[DadoDaCor], DoMonge[DadoDaCor + 1], DoMonge[DadoDaCor + 2], DoMonge[DadoDaCor + 3])
        : FVector4(0.0, 0.0, 0.0, 0.0));
    Sombra.Resta = Sombra.Dura = Dura;
    Sombra.Forca = bDeOuro ? ForcaDosClaroes() : 1.f;
    Corpo.SetCustomPrimitiveDataFloat(DadoDaForca, Sombra.Forca);
    Corpo.SetCustomPrimitiveDataFloat(DadoDoOuro, bDeOuro ? 1.f : 0.f);
    Corpo.SetVisibility(true);
}

void UPDSComponenteRastro::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    for (FPDSSombraDoPasso& Sombra : Sombras)
    {
        if (Sombra.Resta <= 0.f)
        {
            continue;
        }
        Sombra.Resta -= DeltaTime;
        Sombra.Corpo->SetVisibility(Sombra.Resta > 0.f);
        Sombra.Corpo->SetCustomPrimitiveDataFloat(DadoDaForca, Sombra.Forca * FMath::Square(FMath::Max(Sombra.Resta, 0.f) / Sombra.Dura));
    }

    // Espalhadas pelo trecho em que o passo anda. Quem levou o golpe no começo parou de andar: não deixa mais nenhuma.
    if (Combate->GetEstado() != EPDSEstado::Esquivando)
    {
        FaltamNoPasso = 0;
    }
    if (FaltamNoPasso > 0)
    {
        AteAProxima -= DeltaTime;
        if (AteAProxima <= 0.f)
        {
            Deixar(TempoDaSombra, false);
            --FaltamNoPasso;
            AteAProxima += PDS::Regras::InvulneravelAte / UPDSInstanciaDoJogo::LimitesDeEfeitos().SombrasDaEsquiva;
        }
    }

    const float Falta = Combate->GetFracaoDoContra();
    const float Alvo = Falta > 0.f ? FMath::Lerp(BrilhoNoFimDaJanela, 1.f, Falta) : 0.f;
    Brilho = Alvo >= Brilho ? Alvo : FMath::FInterpConstantTo(Brilho, Alvo, DeltaTime, VelocidadeDeApagar);
    AtualizarFuria(DeltaTime);
    Iluminar();
}

void UPDSComponenteRastro::AtualizarFuria(float DeltaTime)
{
    const float Resta = Combate->GetFuriaRestante();
    const float Alvo = Resta > 0.f ? FMath::Lerp(FuriaNoFim, 1.f, FMath::Min(Resta / AvisoDoFimDaFuria, 1.f)) : 0.f;
    Furia = FMath::FInterpConstantTo(Furia, Alvo, DeltaTime, VelocidadeDeApagar);
    if (Resta > 0.f && !Aura && EfeitoDaFuria)
    {
        Aura = UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDaFuria, Malha, NAME_None, FVector::ZeroVector, FRotator::ZeroRotator,
            EAttachLocation::SnapToTarget, true);
    }
    else if (Resta <= 0.f && Aura)
    {
        Aura->Deactivate();     // o que já saiu termina de subir; o componente se apaga sozinho
        Aura = nullptr;
    }
}

void UPDSComponenteRastro::Iluminar() const
{
    // Um brilho por vez: o da Fúria vence o do contra-ataque.
    const bool bFuria = Furia > 0.f && MaterialDaFuria;
    UMaterialInterface* const PorCima = bFuria ? MaterialDaFuria.Get() : Brilho > 0.f ? MaterialDoContra.Get() : nullptr;
    const float Forca = (bFuria ? Furia : Brilho) * ForcaDosClaroes();
    const auto Acender = [this, PorCima, Forca](UMeshComponent& Peca)
    {
        Peca.SetOverlayMaterial(PorCima);
        Peca.SetCustomPrimitiveDataFloat(DadoDaForca, Forca);
        Peca.SetCustomPrimitiveDataFloat(DadoDosOlhos, Furia);
    };
    Acender(*Malha);
    for (USceneComponent* Filho : Malha->GetAttachChildren())
    {
        if (UMeshComponent* Peca = Cast<UMeshComponent>(Filho))
        {
            Acender(*Peca);
        }
    }
}

float UPDSComponenteRastro::ForcaDosClaroes() const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    return Instancia ? Instancia->GetIntensidadeDosClaroes() : 1.f;
}

int32 UPDSComponenteRastro::GetSombras() const
{
    int32 Quantas = 0;
    for (const FPDSSombraDoPasso& Sombra : Sombras)
    {
        Quantas += Sombra.Resta > 0.f ? 1 : 0;
    }
    return Quantas;
}

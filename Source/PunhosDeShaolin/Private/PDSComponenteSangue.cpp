// PUNHOS DE SHAOLIN — o sangue e o desmembramento de um lutador. Ver PDSComponenteSangue.h.
#include "PDSComponenteSangue.h"

#include "Components/DecalComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PDSComponenteCombate.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "TimerManager.h"

using namespace PDS::Regras;

namespace
{
EReacao NoNucleo(EPDSReacao Reacao)
{
    switch (Reacao)
    {
    case EPDSReacao::Bloqueou: return EReacao::Bloqueou;
    case EPDSReacao::Lancado: return EReacao::Lancado;
    case EPDSReacao::Malabarismo: return EReacao::Malabarismo;
    case EPDSReacao::Derrubado: return EReacao::Derrubado;
    case EPDSReacao::Aguentou: return EReacao::Aguentou;
    case EPDSReacao::Morto: return EReacao::Morto;
    case EPDSReacao::Atingido: break;
    }
    return EReacao::Atingido;
}

EPDSParte NaUnreal(EParte Parte)
{
    switch (Parte)
    {
    case EParte::Cabeca: return EPDSParte::Cabeca;
    case EParte::BracoEsquerdo: return EPDSParte::BracoEsquerdo;
    case EParte::BracoDireito: return EPDSParte::BracoDireito;
    case EParte::PernaEsquerda: return EPDSParte::PernaEsquerda;
    case EParte::PernaDireita: return EPDSParte::PernaDireita;
    case EParte::Nenhuma: break;
    }
    return EPDSParte::Nenhuma;
}

ECorpo NoNucleo(EPDSCorpo Corpo)
{
    switch (Corpo)
    {
    case EPDSCorpo::Pedra: return ECorpo::Pedra;
    case EPDSCorpo::Sombra: return ECorpo::Sombra;
    case EPDSCorpo::Carne: break;
    }
    return ECorpo::Carne;
}

EParte NoNucleo(EPDSParte Parte)
{
    switch (Parte)
    {
    case EPDSParte::Cabeca: return EParte::Cabeca;
    case EPDSParte::BracoEsquerdo: return EParte::BracoEsquerdo;
    case EPDSParte::BracoDireito: return EParte::BracoDireito;
    case EPDSParte::PernaEsquerda: return EParte::PernaEsquerda;
    case EPDSParte::PernaDireita: return EParte::PernaDireita;
    case EPDSParte::Nenhuma: break;
    }
    return EParte::Nenhuma;
}
} // namespace

UPDSComponenteSangue::UPDSComponenteSangue()
{
    PrimaryComponentTick.bCanEverTick = false;
    // Esqueleto da Epic (UE5 Manny e MetaHuman).
    Ossos.Add(EPDSParte::Cabeca, TEXT("head"));
    Ossos.Add(EPDSParte::BracoEsquerdo, TEXT("upperarm_l"));
    Ossos.Add(EPDSParte::BracoDireito, TEXT("upperarm_r"));
    Ossos.Add(EPDSParte::PernaEsquerda, TEXT("thigh_l"));
    Ossos.Add(EPDSParte::PernaDireita, TEXT("thigh_r"));
}

void UPDSComponenteSangue::BeginPlay()
{
    Super::BeginPlay();
    Combate = GetOwner() ? GetOwner()->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    if (!Combate)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: componente de sangue sem componente de combate; não sangra."), *GetNameSafe(GetOwner()));
        return;
    }
    Combate->AoReceber.AddDynamic(this, &UPDSComponenteSangue::QuandoReceber);
}

bool UPDSComponenteSangue::SangueLigado() const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    return !Instancia || Instancia->QuerSangue();
}

USkeletalMeshComponent* UPDSComponenteSangue::GetCorpo() const
{
    return GetOwner() ? GetOwner()->FindComponentByClass<USkeletalMeshComponent>() : nullptr;
}

void UPDSComponenteSangue::QuandoReceber(AActor* Origem, float Dano, EPDSReacao Reacao, float /*VidaRestante*/)
{
    if (!Combate)
    {
        return;
    }
    const bool bLigado = SangueLigado();
    const bool bFinalizacao = Reacao == EPDSReacao::Morto && Combate->FoiFinalizado();

    // A finalização não passa pelo ReceberGolpe: o golpe dela é um corte forte, com o dano que restava.
    FAcertoEntrada Entrada = Combate->GetUltimoAcerto();
    FVector Direcao = Combate->GetDirecaoDoUltimoAcerto();
    if (bFinalizacao)
    {
        Entrada = FAcertoEntrada();
        Entrada.Dano = FMath::Max(Dano, DanoDeSangueCheio);
        Entrada.Natureza = Combate->GetNaturezaDaFinalizacao();
        Direcao = Origem && GetOwner() ? (GetOwner()->GetActorLocation() - Origem->GetActorLocation()).GetSafeNormal2D() : FVector::ZeroVector;
    }
    if (Direcao.IsNearlyZero() && GetOwner())
    {
        Direcao = -GetOwner()->GetActorForwardVector();
    }

    // Lasca de pedra não é sangue: sai mesmo com o sangue desligado.
    const ECorpo Feito = NoNucleo(TipoDeCorpo);
    Sangrar(SangueNoCorpo(SangueDoAcerto(Entrada, NoNucleo(Reacao), bLigado || Feito == ECorpo::Pedra), Feito), Direcao);

    // Só inimigo perde parte: o jogador renasce inteiro. Finalização com roteiro já arrancou o que tinha de arrancar.
    if (Reacao != EPDSReacao::Morto || Combate->Lado != EPDSLado::Inimigo || (bFinalizacao && Combate->FinalizadoComRoteiro()))
    {
        return;
    }
    UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    if (!Luta)
    {
        return;
    }
    FPedidoDeCorte Pedido;
    Pedido.Entrada = Entrada;
    Pedido.Morreu = true;
    Pedido.Finalizacao = bFinalizacao;
    Pedido.Chefe = Combate->bChefe;
    // O golpe vem do lado direito do alvo quando quem bate está à direita dele (a direção aponta para a esquerda).
    Pedido.GolpeDaDireita = FVector::DotProduct(Direcao, GetOwner()->GetActorRightVector()) < 0.f;
    Pedido.SangueLigado = bLigado;
    Pedido.Corpo = Feito;
    FazerCorte(DecidirCorte(Pedido, Corpo, Luta->GetAleatorio()), Direcao);
}

void UPDSComponenteSangue::Sangrar(const FSangue& Sangue, const FVector& Direcao)
{
    AActor* Dono = GetOwner();
    if (!Dono)
    {
        return;
    }
    if (Sangue.Queima)
    {
        if (EfeitoDaQueima)
        {
            UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDaQueima,
                GetCorpo() ? static_cast<USceneComponent*>(GetCorpo()) : Dono->GetRootComponent(),
                NAME_None, FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true));
        }
        Queimado = FMath::Min(1.f, Queimado + 0.35f);
        SujarCorpo(ParametroDeQueimado, Queimado);
        return;
    }
    if (Sangue.Jatos <= 0)
    {
        return;
    }
    // Na altura do peito, do lado de onde veio o golpe.
    const FVector Ponto = Dono->GetActorLocation() + FVector(0.f, 0.f, 40.f) - Direcao * 25.f;
    UNiagaraSystem* Efeito = EfeitoDoJato;
    if (TipoDeCorpo == EPDSCorpo::Pedra) { Efeito = EfeitoDasLascas; }
    else if (TipoDeCorpo == EPDSCorpo::Sombra) { Efeito = EfeitoDaFumaca; }
    if (Efeito)
    {
        if (UNiagaraComponent* Jato = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, Efeito, Ponto, Direcao.Rotation()))
        {
            // No perfil portátil, menos jatos e menos partículas (a força do golpe é a mesma).
            Jato->SetVariableInt(TEXT("Jatos"), FMath::Min(Sangue.Jatos, UPDSInstanciaDoJogo::LimitesDeEfeitos().Jatos));
            UPDSInstanciaDoJogo::EscalarEfeito(Jato);
            Jato->SetVariableFloat(TEXT("Intensidade"), Sangue.Intensidade);
            Jato->SetVariableVec3(TEXT("Direcao"), Direcao);
        }
    }
    if (Sangue.Respingo)
    {
        Manchar(MaterialDoRespingo, TamanhoDoRespingo * FMath::Max(0.4f, Sangue.Intensidade), 0.f);
    }
    if (Sangue.Poca)
    {
        // A poça vem depois que o corpo cai.
        Manchar(MaterialDaPoca, TamanhoDaPoca, 0.8f);
    }
    Sujeira = FMath::Min(1.f, Sujeira + Sangue.SujarCorpo);
    SujarCorpo(ParametroDeSangue, Sujeira);
}

void UPDSComponenteSangue::Manchar(UMaterialInterface* Material, float Tamanho, float Atraso)
{
    AActor* Dono = GetOwner();
    if (!Material || !Dono)
    {
        return;
    }
    TWeakObjectPtr<UPDSComponenteSangue> Eu(this);
    TWeakObjectPtr<UMaterialInterface> Mat(Material);
    auto Pintar = [Eu, Mat, Tamanho]()
    {
        UPDSComponenteSangue* Este = Eu.Get();
        AActor* Ator = Este ? Este->GetOwner() : nullptr;
        if (!Ator || !Mat.IsValid())
        {
            return;
        }
        // Procura o chão embaixo do lutador (ele pode estar voando). Solto (boneco de pano, PDSComponenteCorpo), o
        // corpo já não está na cápsula, que ficou onde ele morreu: procura embaixo do corpo.
        FHitResult Chao;
        const USkeletalMeshComponent* MalhaSolta = Este->GetCorpo();
        const FVector De = MalhaSolta && MalhaSolta->IsSimulatingPhysics() ? MalhaSolta->Bounds.Origin : Ator->GetActorLocation();
        FCollisionQueryParams Parametros(TEXT("ChaoDoSangue"), false, Ator);
        if (!Ator->GetWorld()->LineTraceSingleByChannel(Chao, De, De - FVector(0.f, 0.f, 600.f), ECC_Visibility, Parametros))
        {
            return;
        }
        const FRotator Giro(-90.f, 0.f, FMath::FRandRange(0.f, 360.f));
        UDecalComponent* Mancha = UGameplayStatics::SpawnDecalAtLocation(Ator, Mat.Get(), FVector(40.f, Tamanho, Tamanho),
                                                                          Chao.ImpactPoint, Giro, UPDSInstanciaDoJogo::LimitesDeEfeitos().TempoDasManchas);
        if (Mancha)
        {
            Mancha->SetFadeOut(UPDSInstanciaDoJogo::LimitesDeEfeitos().TempoDasManchas - 5.f, 5.f, false);
            // false: o dono do decal criado assim não é a mancha (é o mundo ou o ator); o tempo de vida já a apaga.
            if (UPDSSubsistemaLuta* Luta = Ator->GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
            {
                Luta->RegistrarMancha(Mancha);
            }
        }
    };
    if (Atraso <= 0.f)
    {
        Pintar();
        return;
    }
    FTimerHandle Timer;
    Dono->GetWorldTimerManager().SetTimer(Timer, FTimerDelegate::CreateWeakLambda(this, Pintar), Atraso, false);
}

void UPDSComponenteSangue::SujarCorpo(FName Parametro, float Valor) const
{
    if (!GetOwner() || Parametro.IsNone())
    {
        return;
    }
    TArray<USkeletalMeshComponent*> Malhas;
    GetOwner()->GetComponents<USkeletalMeshComponent>(Malhas);
    for (USkeletalMeshComponent* Malha : Malhas)
    {
        Malha->SetScalarParameterValueOnMaterials(Parametro, Valor);
    }
}

bool UPDSComponenteSangue::Arrancar(EPDSParte Parte, FVector Direcao, float Impulso, float Subida)
{
    const EParte NaRegra = NoNucleo(Parte);
    if (NaRegra == EParte::Nenhuma || !SangueLigado() || !CorpoPerdeParte(NoNucleo(TipoDeCorpo)) || Corpo.Arrancada[static_cast<int>(NaRegra) - 1])
    {
        return false;
    }
    Corpo.Arrancada[static_cast<int>(NaRegra) - 1] = true;
    FCorte Corte;
    Corte.Parte = NaRegra;
    Corte.Impulso = Impulso;
    Corte.Subida = Subida;
    Corte.Giro = FMath::FRandRange(-720.f, 720.f);
    return FazerCorte(Corte, Direcao.GetSafeNormal());
}

bool UPDSComponenteSangue::ArrancarNoRoteiro(EParte Parte, const FVector& Direcao)
{
    if (Parte == EParte::Nenhuma || !SangueLigado() || !CorpoPerdeParte(NoNucleo(TipoDeCorpo)) || Corpo.Arrancada[static_cast<int>(Parte) - 1])
    {
        return false;
    }
    Corpo.Arrancada[static_cast<int>(Parte) - 1] = true;
    FCorte Corte;
    Corte.Parte = Parte;
    Corte.Impulso = ImpulsoBase + DanoDeSangueCheio * ImpulsoPorDano;
    Corte.Subida = Parte == EParte::Cabeca ? SubidaDaCabeca : SubidaDaParte;
    Corte.Giro = FMath::FRandRange(-720.f, 720.f);
    // Cada parte que sai espirra como um corte forte.
    FAcertoEntrada Forte;
    Forte.Dano = DanoDeSangueCheio;
    Forte.Natureza = ENatureza::Corte;
    Sangrar(SangueDoAcerto(Forte, EReacao::Atingido, true), Direcao);
    return FazerCorte(Corte, Direcao);
}

bool UPDSComponenteSangue::FazerCorte(const FCorte& Corte, const FVector& Direcao)
{
    const EPDSParte Parte = NaUnreal(Corte.Parte);
    const FName* Osso = Ossos.Find(Parte);
    USkeletalMeshComponent* Malha = GetCorpo();
    if (Parte == EPDSParte::Nenhuma || !Osso || !Malha || Malha->GetBoneIndex(*Osso) == INDEX_NONE)
    {
        if (Parte != EPDSParte::Nenhuma)
        {
            UE_LOG(LogPunhos, Warning, TEXT("%s: sem o osso da parte %d; não arrancou."), *GetNameSafe(GetOwner()), static_cast<int32>(Parte));
        }
        return false;
    }

    // Onde a parte estava, antes de sumir da malha.
    const FTransform NoOsso = Malha->GetSocketTransform(*Osso, RTS_World);
    const FName Pai = Malha->GetParentBone(*Osso);

    // Some da malha (e das outras malhas que seguem o mesmo esqueleto: rosto, cabelo, roupa).
    TArray<USkeletalMeshComponent*> Malhas;
    GetOwner()->GetComponents<USkeletalMeshComponent>(Malhas);
    for (USkeletalMeshComponent* Cada : Malhas)
    {
        if (Cada->GetBoneIndex(*Osso) != INDEX_NONE)
        {
            Cada->HideBoneByName(*Osso, EPhysBodyOp::PBO_Term);
        }
    }

    // A tampa do corte no toco.
    if (const TObjectPtr<UStaticMesh>* Tampa = Tampas.Find(Parte))
    {
        if (*Tampa && !Pai.IsNone())
        {
            UStaticMeshComponent* NoToco = NewObject<UStaticMeshComponent>(GetOwner());
            NoToco->SetStaticMesh(*Tampa);
            NoToco->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            NoToco->SetupAttachment(Malha, Pai);
            NoToco->RegisterComponent();
        }
    }

    // O toco jorra por alguns segundos.
    if (EfeitoDoToco && !Pai.IsNone())
    {
        if (UNiagaraComponent* Jorro = UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDoToco, Malha, Pai, FVector::ZeroVector,
                                                                                    FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true))
        {
            UPDSInstanciaDoJogo::EscalarEfeito(Jorro);
            TWeakObjectPtr<UNiagaraComponent> Fraco(Jorro);
            FTimerHandle Timer;
            GetOwner()->GetWorldTimerManager().SetTimer(Timer, FTimerDelegate::CreateWeakLambda(this, [Fraco]()
            {
                if (Fraco.IsValid()) { Fraco->Deactivate(); }
            }), FMath::Max(0.1f, TempoDoJorro), false);
        }
    }

    // A parte voa.
    AActor* NoChao = nullptr;
    if (const TSubclassOf<AActor>* Classe = Partes.Find(Parte))
    {
        if (*Classe)
        {
            FActorSpawnParameters Parametros;
            Parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
            NoChao = GetWorld()->SpawnActor<AActor>(*Classe, NoOsso, Parametros);
        }
    }
    if (NoChao)
    {
        NoChao->SetLifeSpan(UPDSInstanciaDoJogo::LimitesDeEfeitos().TempoDasPartes);
        if (UPrimitiveComponent* Raiz = Cast<UPrimitiveComponent>(NoChao->GetRootComponent()))
        {
            if (Raiz->IsSimulatingPhysics())
            {
                Raiz->SetPhysicsLinearVelocity(Direcao * Corte.Impulso + FVector(0.f, 0.f, Corte.Subida));
                Raiz->SetPhysicsAngularVelocityInDegrees(FMath::VRand() * Corte.Giro);
            }
        }
        if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
        {
            Luta->RegistrarParte(NoChao);
        }
    }
    AoArrancar.Broadcast(Parte, NoChao);
    return true;
}

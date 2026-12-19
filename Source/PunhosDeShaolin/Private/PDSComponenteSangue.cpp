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
#include "NiagaraSystem.h"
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

// A poça espera o corpo parar: solto, ele ainda voa com o último golpe por mais de um segundo.
constexpr float VelocidadeDoCorpoParado = 60.f;   // cm/s
constexpr float IntervaloDaEsperaDaPoca = 0.3f;   // s
constexpr int32 EsperasDaPoca = 10;               // até 3 s a mais
// O jato sai um pouco para fora do osso, do lado de onde veio o golpe.
constexpr float AfastarDoOsso = 12.f;             // cm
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
    const FSangue Sangue = SangueNoCorpo(SangueDoAcerto(Entrada, NoNucleo(Reacao), bLigado || Feito == ECorpo::Pedra), Feito);
    Sangrar(Sangue, Direcao);
    // A finalização de fogo (Brasa Interior) deixa o corpo carbonizado de vez, não só chamuscado.
    if (bFinalizacao && Sangue.Queima)
    {
        Queimado = 1.f;
        SujarCorpo(ParametroDeQueimado, Queimado);
    }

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

void UPDSComponenteSangue::Sangrar(const FSangue& Sangue, const FVector& Direcao, FName Osso)
{
    AActor* Dono = GetOwner();
    if (!Dono)
    {
        return;
    }
    if (Sangue.Queima)
    {
        Queimar();
        Queimado = FMath::Min(1.f, Queimado + 0.35f);
        SujarCorpo(ParametroDeQueimado, Queimado);
        return;
    }
    if (Sangue.Jatos <= 0)
    {
        return;
    }
    const FVector Ponto = PontoDoJato(Direcao, Osso);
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
        // A poça vem depois que o corpo cai e para.
        Manchar(MaterialDaPoca, TamanhoDaPoca, 0.8f, EsperasDaPoca);
    }
    Sujeira = FMath::Min(1.f, Sujeira + Sangue.SujarCorpo);
    SujarCorpo(ParametroDeSangue, Sujeira);
}

FVector UPDSComponenteSangue::PontoDoJato(const FVector& Direcao, FName Osso) const
{
    const FName Onde = Osso.IsNone() ? OssoDoPeito : Osso;
    const USkeletalMeshComponent* Malha = GetCorpo();
    if (Malha && !Onde.IsNone() && Malha->GetBoneIndex(Onde) != INDEX_NONE)
    {
        // No osso, segue a pose: ajoelhado, deitado, pisado no chão com a cápsula ainda de pé.
        return Malha->GetBoneLocation(Onde) - Direcao * AfastarDoOsso;
    }
    // Sem o osso: na altura do peito, do lado de onde veio o golpe.
    return GetOwner()->GetActorLocation() + FVector(0.f, 0.f, 40.f) - Direcao * 25.f;
}

void UPDSComponenteSangue::Queimar()
{
    AActor* Dono = GetOwner();
    if (!EfeitoDaQueima || !Dono)
    {
        return;
    }
    // Um efeito só por lutador: golpes de fogo seguidos mantêm a mesma queima acesa, em vez de empilhar.
    if (!Queima.IsValid() || !Queima->IsActive())
    {
        Queima = UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDaQueima,
            GetCorpo() ? static_cast<USceneComponent*>(GetCorpo()) : Dono->GetRootComponent(),
            NAME_None, FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true);
        UPDSInstanciaDoJogo::EscalarEfeito(Queima.Get());
    }
    // Apaga um tempo depois do último golpe de fogo (o efeito pode ser em laço).
    TWeakObjectPtr<UNiagaraComponent> Fraca = Queima;
    Dono->GetWorldTimerManager().SetTimer(RelogioDaQueima, FTimerDelegate::CreateWeakLambda(this, [Fraca]()
    {
        if (Fraca.IsValid()) { Fraca->Deactivate(); }
    }), TempoDaQueima, false);
}

void UPDSComponenteSangue::LimparDoCorpo()
{
    AActor* Dono = GetOwner();
    if (!Dono)
    {
        return;
    }
    Sujeira = 0.f;
    Queimado = 0.f;
    SujarCorpo(ParametroDeSangue, 0.f);
    SujarCorpo(ParametroDeQueimado, 0.f);
    Dono->GetWorldTimerManager().ClearTimer(RelogioDaQueima);
    if (Queima.IsValid())
    {
        Queima->DestroyComponent();
    }
    Queima.Reset();
    for (const TWeakObjectPtr<USceneComponent>& Cada : NoToco)
    {
        if (USceneComponent* Componente = Cada.Get())
        {
            Componente->DestroyComponent();
        }
    }
    NoToco.Reset();
    // As partes escondidas voltam (a que voou já sumiu com o LimparSangue do subsistema).
    TArray<USkeletalMeshComponent*> Malhas;
    Dono->GetComponents<USkeletalMeshComponent>(Malhas);
    for (int32 i = 0; i < static_cast<int32>(EParte::PernaDireita); ++i)
    {
        if (!Corpo.Arrancada[i])
        {
            continue;
        }
        const EPDSParte Parte = NaUnreal(static_cast<EParte>(i + 1));
        if (const FName* Osso = Ossos.Find(Parte))
        {
            for (USkeletalMeshComponent* Malha : Malhas)
            {
                if (Malha->GetBoneIndex(*Osso) != INDEX_NONE)
                {
                    Malha->UnHideBoneByName(*Osso);
                }
            }
        }
        if (Parte == EPDSParte::Cabeca && !EtiquetaDaCabeca.IsNone())
        {
            for (UActorComponent* Componente : Dono->GetComponentsByTag(USceneComponent::StaticClass(), EtiquetaDaCabeca))
            {
                if (USceneComponent* Cena = Cast<USceneComponent>(Componente))
                {
                    Cena->SetVisibility(true, true);
                }
            }
        }
    }
    Corpo = FCorpo();
}

void UPDSComponenteSangue::Manchar(UMaterialInterface* Material, float Tamanho, float Atraso, int32 EsperasPeloCorpo)
{
    AActor* Dono = GetOwner();
    if (!Material || !Dono)
    {
        return;
    }
    TWeakObjectPtr<UPDSComponenteSangue> Eu(this);
    TWeakObjectPtr<UMaterialInterface> Mat(Material);
    auto Pintar = [Eu, Mat, Tamanho, EsperasPeloCorpo]()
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
        USkeletalMeshComponent* MalhaSolta = Este->GetCorpo();
        const bool bSolto = MalhaSolta && MalhaSolta->IsSimulatingPhysics();
        // Ainda voando (o último golpe o jogou longe): espera ele parar, senão a poça nasce no meio do caminho.
        const FVector Velocidade = bSolto ? MalhaSolta->GetPhysicsLinearVelocity() : Ator->GetVelocity();
        if (EsperasPeloCorpo > 0 && Velocidade.SizeSquared() > FMath::Square(VelocidadeDoCorpoParado))
        {
            Este->Manchar(Mat.Get(), Tamanho, IntervaloDaEsperaDaPoca, EsperasPeloCorpo - 1);
            return;
        }
        const FVector De = bSolto ? MalhaSolta->Bounds.Origin : Ator->GetActorLocation();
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
    // Cada parte que sai espirra como um corte forte, no lugar do corte (antes de a parte sumir da malha).
    FAcertoEntrada Forte;
    Forte.Dano = DanoDeSangueCheio;
    Forte.Natureza = ENatureza::Corte;
    const FName* OssoDaParte = Ossos.Find(NaUnreal(Parte));
    Sangrar(SangueDoAcerto(Forte, EReacao::Atingido, true), Direcao, OssoDaParte ? *OssoDaParte : NAME_None);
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

    // Onde a parte estava, antes de sumir da malha; e onde ela começava, no espaço do osso pai (o toco).
    const FTransform NoOsso = Malha->GetSocketTransform(*Osso, RTS_World);
    const FTransform NoPai = Malha->GetSocketTransform(*Osso, RTS_ParentBoneSpace);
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
    // O cabelo do MetaHuman (Groom) não é malha com esqueleto: some pela etiqueta.
    if (Parte == EPDSParte::Cabeca && !EtiquetaDaCabeca.IsNone())
    {
        for (UActorComponent* Componente : GetOwner()->GetComponentsByTag(USceneComponent::StaticClass(), EtiquetaDaCabeca))
        {
            if (USceneComponent* Cena = Cast<USceneComponent>(Componente))
            {
                Cena->SetVisibility(false, true);
            }
        }
    }

    // A tampa do corte no toco.
    if (const TObjectPtr<UStaticMesh>* Tampa = Tampas.Find(Parte))
    {
        if (*Tampa && !Pai.IsNone())
        {
            UStaticMeshComponent* TampaNoToco = NewObject<UStaticMeshComponent>(GetOwner());
            TampaNoToco->SetStaticMesh(*Tampa);
            TampaNoToco->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            TampaNoToco->SetupAttachment(Malha, Pai);
            // Na junta do corte (no ombro, no quadril, no pescoço), não na origem do osso pai.
            TampaNoToco->SetRelativeTransform(NoPai);
            TampaNoToco->RegisterComponent();
            NoToco.Add(TampaNoToco);
        }
    }

    // O toco jorra por alguns segundos.
    if (EfeitoDoToco && !Pai.IsNone())
    {
        if (UNiagaraComponent* Jorro = UNiagaraFunctionLibrary::SpawnSystemAttached(EfeitoDoToco, Malha, Pai, NoPai.GetLocation(),
                                                                                    NoPai.Rotator(), EAttachLocation::KeepRelativeOffset, true))
        {
            UPDSInstanciaDoJogo::EscalarEfeito(Jorro);
            NoToco.Add(Jorro);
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
        // A parte nasce dentro da cápsula de quem a perdeu (de pé, mesmo morto): sem isto ela é cuspida para fora
        // ou ricocheteia num lugar invisível. Não bate em cápsula nenhuma; o chão, as paredes e os corpos seguem.
        TArray<UPrimitiveComponent*> Pecas;
        NoChao->GetComponents<UPrimitiveComponent>(Pecas);
        for (UPrimitiveComponent* Peca : Pecas)
        {
            Peca->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
        }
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

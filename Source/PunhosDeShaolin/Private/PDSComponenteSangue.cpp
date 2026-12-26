// PUNHOS DE SHAOLIN — o sangue e o desmembramento de um lutador. Ver PDSComponenteSangue.h.
#include "PDSComponenteSangue.h"

#include "Components/DecalComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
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
#include "PDSParteArrancada.h"
#include "PDSSubsistemaLuta.h"
#include "PunhosDeShaolin.h"
#include "Sound/SoundBase.h"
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
constexpr float CrescimentoDaPoca = 2.f;          // s
// O sangue do jato cai adiante, no sentido do golpe: mais longe quanto mais forte.
constexpr float AtrasoDoRespingo = 0.2f;          // s
constexpr float CrescimentoDoRespingo = 0.12f;    // s
constexpr float RespingoPerto = 50.f;             // cm
constexpr float RespingoAMais = 110.f;            // cm, na intensidade 1
// O jato sai um pouco para fora do osso, do lado de onde veio o golpe.
constexpr float AfastarDoOsso = 12.f;             // cm

// Para onde o membro segue, nos eixos do osso cortado (os dois lados do esqueleto são espelhados: ora é o +X, ora o -X). Vai até
// o filho mais longe; sem filho (a cabeça), segue reto de onde vem o pai.
FVector RumoDoMembro(const USkeletalMeshComponent& Malha, FName Osso, const FTransform& NoPai)
{
    FVector Rumo = FVector::ZeroVector;
    if (const USkeletalMesh* Modelo = Malha.GetSkeletalMeshAsset())
    {
        const FReferenceSkeleton& Esqueleto = Modelo->GetRefSkeleton();
        const int32 Cortado = Esqueleto.FindBoneIndex(Osso);
        for (int32 i = Cortado + 1; i < Esqueleto.GetNum(); ++i)
        {
            const FVector AteEle = Esqueleto.GetRefBonePose()[i].GetTranslation();
            if (Esqueleto.GetParentIndex(i) == Cortado && AteEle.SizeSquared() > Rumo.SizeSquared())
            {
                Rumo = AteEle;
            }
        }
    }
    return (Rumo.IsNearlyZero() ? NoPai.GetRotation().UnrotateVector(NoPai.GetLocation()) : Rumo).GetSafeNormal();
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
    // A mancha é do chão: não sobe pelas pernas de quem passa por cima dela.
    TArray<UMeshComponent*> Malhas;
    GetOwner()->GetComponents<UMeshComponent>(Malhas);
    for (UMeshComponent* Malha : Malhas)
    {
        Malha->SetReceivesDecals(false);
    }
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
    if (FazerCorte(DecidirCorte(Pedido, Corpo, Luta->GetAleatorio()), Direcao))
    {
        FazerCorte(DecidirOutroCorte(Pedido, Corpo, Luta->GetAleatorio()), Direcao);
    }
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
    SoltarPedacos(Sangue.Pedacos, Ponto, Direcao);
    if (Sangue.Respingo)
    {
        Respingar(Ponto, Direcao, Sangue.Intensidade);
    }
    if (Sangue.Poca)
    {
        // A poça vem depois que o corpo cai e para.
        FazerPoca(0.8f, EsperasDaPoca);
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

void UPDSComponenteSangue::SoltarPedacos(int32 Quantos, const FVector& Ponto, const FVector& Direcao)
{
    UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    for (int32 i = 0; i < Quantos && Pedacos.Num() > 0 && Luta; ++i)
    {
        // Só enfeite: o sorteio não muda a luta, e não gasta o do jogo.
        const TSubclassOf<AActor>& Classe = Pedacos[FMath::RandRange(0, Pedacos.Num() - 1)];
        FActorSpawnParameters Parametros;
        Parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AActor* Pedaco = Classe ? GetWorld()->SpawnActor<AActor>(Classe, FTransform(FMath::VRand().Rotation(), Ponto + FMath::VRand() * 8.f), Parametros) : nullptr;
        if (!Pedaco)
        {
            continue;
        }
        Pedaco->SetLifeSpan(TempoDosPedacos * FMath::FRandRange(0.7f, 1.f));
        if (UPrimitiveComponent* Raiz = Cast<UPrimitiveComponent>(Pedaco->GetRootComponent()))
        {
            const FVector Rumo = (Direcao + FMath::VRand() * 0.6f).GetSafeNormal();
            Raiz->SetPhysicsLinearVelocity(Rumo * FMath::FRandRange(250.f, 650.f) + FVector(0.f, 0.f, FMath::FRandRange(150.f, 450.f)));
            Raiz->SetPhysicsAngularVelocityInDegrees(FMath::VRand() * 720.f);
        }
        Luta->RegistrarPedaco(Pedaco);
    }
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
    Dono->GetWorldTimerManager().SetTimer(RelogioDaQueima, FTimerDelegate::CreateWeakLambda(this, [this, Fraca]()
    {
        if (Fraca.IsValid()) { Fraca->Deactivate(); }
        Esfriar();
    }), TempoDaQueima, false);
}

void UPDSComponenteSangue::Esfriar()
{
    constexpr float Passo = 0.05f;
    const float Depois = EsfriarQueimado(Queimado, Passo);
    if (!Combate || !Combate->EstaVivo() || Depois >= Queimado)
    {
        return;
    }
    Queimado = Depois;
    SujarCorpo(ParametroDeQueimado, Queimado);
    // O próximo golpe de fogo usa o mesmo relógio: reacende e recomeça a conta.
    GetOwner()->GetWorldTimerManager().SetTimer(RelogioDaQueima, this, &UPDSComponenteSangue::Esfriar, Passo, false);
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
    Dono->GetWorldTimerManager().ClearTimer(RelogioDaPoca);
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
    for (const TWeakObjectPtr<USceneComponent>& Cada : PecasEscondidas)
    {
        if (USceneComponent* Peca = Cada.Get())
        {
            Peca->SetVisibility(true, true);
        }
    }
    PecasEscondidas.Reset();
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

void UPDSComponenteSangue::Respingar(const FVector& Ponto, const FVector& Direcao, float Intensidade)
{
    UWorld* Mundo = GetWorld();
    if (!MaterialDoRespingo || !Mundo)
    {
        return;
    }
    const FVector Sentido = Direcao.GetSafeNormal2D();
    FVector Cai = Ponto + Sentido * (RespingoPerto + RespingoAMais * Intensidade);
    // Parede no caminho: cai ao pé dela, não do outro lado.
    FHitResult Parede;
    const FCollisionQueryParams Parametros(TEXT("ParedeDoRespingo"), false, GetOwner());
    if (Mundo->LineTraceSingleByChannel(Parede, Ponto, Cai, ECC_Visibility, Parametros))
    {
        Cai = Parede.ImpactPoint + Parede.ImpactNormal * 10.f;
    }
    FTimerHandle Timer;
    Mundo->GetTimerManager().SetTimer(Timer, FTimerDelegate::CreateWeakLambda(this, [this, Cai, Sentido, Intensidade]()
    {
        if (GetOwner() && MaterialDoRespingo && SangueLigado())
        {
            PintarChao(*GetOwner(), *MaterialDoRespingo, Cai, TamanhoDoRespingo * FMath::Max(0.4f, Intensidade), Sentido, CrescimentoDoRespingo);
        }
    }), AtrasoDoRespingo, false);
}

void UPDSComponenteSangue::FazerPoca(float Atraso, int32 Esperas)
{
    if (!MaterialDaPoca || !GetOwner())
    {
        return;
    }
    GetOwner()->GetWorldTimerManager().SetTimer(RelogioDaPoca, FTimerDelegate::CreateWeakLambda(this, [this, Esperas]()
    {
        AActor* Dono = GetOwner();
        if (!Dono || !MaterialDaPoca)
        {
            return;
        }
        // Solto (boneco de pano, PDSComponenteCorpo), o corpo já não está na cápsula, que ficou onde ele morreu:
        // procura o chão embaixo do corpo.
        const USkeletalMeshComponent* Malha = GetCorpo();
        const bool bSolto = Malha && Malha->IsSimulatingPhysics();
        // Ainda voando (o último golpe o jogou longe): espera ele parar, senão a poça nasce no meio do caminho.
        const FVector Velocidade = bSolto ? Malha->GetPhysicsLinearVelocity() : Dono->GetVelocity();
        if (Esperas > 0 && Velocidade.SizeSquared() > FMath::Square(VelocidadeDoCorpoParado))
        {
            FazerPoca(IntervaloDaEsperaDaPoca, Esperas - 1);
            return;
        }
        PintarChao(*Dono, *MaterialDaPoca, bSolto ? Malha->Bounds.Origin : Dono->GetActorLocation(), TamanhoDaPoca, FVector::ZeroVector, CrescimentoDaPoca);
    }), Atraso, false);
}

void UPDSComponenteSangue::PintarChao(AActor& Quem, UMaterialInterface& Material, const FVector& De, float Tamanho, const FVector& Direcao, float Cresce)
{
    FHitResult Chao;
    const FCollisionQueryParams Parametros(TEXT("ChaoDoSangue"), false, &Quem);
    if (!Quem.GetWorld()->LineTraceSingleByChannel(Chao, De, De - FVector(0.f, 0.f, 600.f), ECC_Visibility, Parametros))
    {
        return;
    }
    // O decal pinta no sentido do X dele; o Z é o "para cima" do desenho, que aponta para onde o sangue ia.
    const FVector Sentido = Direcao.IsNearlyZero() ? FMath::VRand() : Direcao;
    const FRotator Giro = FRotationMatrix::MakeFromXZ(-Chao.ImpactNormal, Sentido).Rotator();
    const float Vida = UPDSInstanciaDoJogo::LimitesDeEfeitos().TempoDasManchas;
    if (UDecalComponent* Mancha = UGameplayStatics::SpawnDecalAtLocation(&Quem, &Material, FVector(40.f, Tamanho, Tamanho), Chao.ImpactPoint, Giro, Vida))
    {
        // O material lê aqui o sorteio do desenho (nenhuma mancha igual à outra) e o tamanho, em metros.
        Mancha->SetDecalColor(FLinearColor(FMath::FRand(), Tamanho / 100.f, 0.f, 1.f));
        Mancha->SetFadeIn(0.f, Cresce);
        // false: o dono do decal criado assim não é a mancha (é o mundo); o tempo de vida já a apaga.
        Mancha->SetFadeOut(Vida - 5.f, 5.f, false);
        if (UPDSSubsistemaLuta* Luta = Quem.GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
        {
            Luta->RegistrarMancha(Mancha);
        }
    }
}

void UPDSComponenteSangue::SujarCorpo(FName Parametro, float Valor) const
{
    if (!GetOwner() || Parametro.IsNone())
    {
        return;
    }
    // O corpo e o que ele veste (o capuz e o manto são malhas à parte).
    TArray<UMeshComponent*> Malhas;
    GetOwner()->GetComponents<UMeshComponent>(Malhas);
    for (UMeshComponent* Malha : Malhas)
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

    // O que estava preso nela (o capuz na cabeça, a garra na mão) some do corpo e vai junto.
    TArray<UStaticMeshComponent*> Pecas;
    GetOwner()->GetComponents<UStaticMeshComponent>(Pecas);
    Pecas.RemoveAll([Osso](const UStaticMeshComponent* Peca)
    {
        const USkeletalMeshComponent* Onde = Cast<USkeletalMeshComponent>(Peca->GetAttachParent());
        const FName Preso = Onde ? Onde->GetSocketBoneName(Peca->GetAttachSocketName()) : NAME_None;
        return Preso.IsNone() || !Peca->IsVisible() || (Preso != *Osso && !Onde->BoneIsChildOf(Preso, *Osso));
    });
    for (UStaticMeshComponent* Peca : Pecas)
    {
        Peca->SetVisibility(false, true);
        PecasEscondidas.Add(Peca);
    }
    if (SomDoCorte)
    {
        UGameplayStatics::PlaySoundAtLocation(this, SomDoCorte, NoOsso.GetLocation());
    }

    // A tampa do corte no toco.
    if (const TObjectPtr<UStaticMesh>* Tampa = Tampas.Find(Parte))
    {
        if (*Tampa && !Pai.IsNone())
        {
            UStaticMeshComponent* TampaNoToco = NewObject<UStaticMeshComponent>(GetOwner());
            TampaNoToco->SetStaticMesh(*Tampa);
            // A manga que sobra em volta do corte é da roupa e da pele do corpo; só a carne e o osso são da tampa.
            APDSParteArrancada::CopiarPele(*TampaNoToco, *Malha);
            TampaNoToco->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            TampaNoToco->bReceivesDecals = false;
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
            Jorro->SetVariableVec3(TEXT("Direcao"), RumoDoMembro(*Malha, *Osso, NoPai));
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
        if (APDSParteArrancada* Arrancada = Cast<APDSParteArrancada>(NoChao))
        {
            Arrancada->Vestir(*Malha, *Osso, Pecas);
        }
        // A parte nasce dentro da cápsula de quem a perdeu (de pé, mesmo morto): sem isto ela é cuspida para fora
        // ou ricocheteia num lugar invisível. Não bate em cápsula nenhuma; o chão, as paredes e os corpos seguem.
        TArray<UPrimitiveComponent*> DaParte;
        NoChao->GetComponents<UPrimitiveComponent>(DaParte);
        for (UPrimitiveComponent* Peca : DaParte)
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

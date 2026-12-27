// PUNHOS DE SHAOLIN — o diretor da fase. Ver PDSDiretorDaFase.h.
#include "PDSDiretorDaFase.h"
#include "PDSCaminhoDoMestre.h"
#include "PDSComponenteTrilha.h"

#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/Level.h"
#include "Engine/LevelStreamingDynamic.h"
#include "Engine/Light.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/StaticMeshActor.h"
#include "PDSHudDaLuta.h"
#include "Sound/AmbientSound.h"
#include "Components/ArrowComponent.h"
#include "Components/SplineComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/App.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "PDSArmaNoChao.h"
#include "PDSCenarioVivo.h"
#include "PDSComponenteCombate.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSInimigo.h"
#include "PDSItem.h"
#include "PDSLutador.h"
#include "PDSSubsistemaLuta.h"
#include "PDSTabelas.h"
#include "PDSTrechoDaCamera.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/GameViewportClient.h"
#include "PunhosDeShaolin.h"
#include "TimerManager.h"

#include <algorithm>

using namespace PDS::Regras;

namespace
{
// Depois do aceite do Continuar, o Start de outro jogador nesta janela (tempo real, s) não pausa.
constexpr double JanelaDoStartDoContinuar = 0.75;
// De onde saltam os da emboscada (cm acima do chão): acima do quadro da câmera.
constexpr float AlturaDaEmboscada = 700.f;

bool LerArquivoDeDados(const TCHAR* Nome, std::string& Saida)
{
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), Nome);
    FString Texto;
    if (!PDSCarregarTabela(Texto, Caminho))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler %s."), *Caminho);
        return false;
    }
    Saida = TCHAR_TO_UTF8(*Texto);
    return true;
}

// Ninguém nasce a menos disto do começo ou do fim do mapa (cm).
constexpr float MargemDoMapa = 150.f;
// s entre fechar o resultado (ou o santuário) e abrir a próxima fase: as telas já foram a comemoração.
constexpr float EsperaDepoisDoResultado = 0.5f;
// s de espera, no máximo, pelo mapa que entra em segundo plano.
constexpr double EsperaDoLugarSeguinte = 12.0;
// O chão de quem nasce é procurado a partir desta altura acima do diretor (a arena pode estar num degrau) (cm).
constexpr float AlturaDaBuscaDoChao = 400.f;
// O item que cai procura o chão a partir de um pouco acima de onde nasceu (cm).
constexpr float BuscaDoChaoDoItem = 50.f;
// No golpe final do chefe e no Conjunto, a câmera chega a esta fração da distância do grupo, em 1/VelocidadeDoFoco s.
constexpr float AproximarNoFoco = 0.55f;
constexpr float VelocidadeDoFoco = 2.5f;
constexpr float RapidezDoChaoDoGrupo = 3.f;     // o olhar sobe a escada sem pular a cada degrau
// Na finalização o olhar acompanha a bacia dos dois: sobe com o salto do Shen e desce com quem cai.
constexpr float RapidezDoOlharNoPar = 9.f;

// O lugar da câmera que olha para Centro, parando antes da parede (nos interiores ela entrava). Os lutadores não contam.
FVector AntesDaParede(const AActor& Dono, const FVector& Centro, const FVector& Lugar)
{
    FHitResult Parede;
    const FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSCameraNaParede), false, &Dono);
    FCollisionResponseParams Respostas;
    Respostas.CollisionResponse.SetResponse(ECC_Pawn, ECR_Ignore);
    const bool bBateu = Dono.GetWorld()->SweepSingleByChannel(Parede, Centro, Lugar, FQuat::Identity, ECC_Camera,
        FCollisionShape::MakeSphere(12.f), Parametros, Respostas);
    return bBateu && !Parede.bStartPenetrating ? Parede.Location : Lugar;
}

// Só para ensaio e gravação (o console não existe no jogo de loja): força a chance de elite de cada inimigo comum.
TAutoConsoleVariable<float> CVarPDSChanceDeElite(
    TEXT("pds.ChanceDeElite"), -1.f,
    TEXT("Ensaio: chance (0 a 1) de cada inimigo comum vir elite, no lugar da conta da fase; -1 usa a conta. Continua com ")
    TEXT("no máximo duas por onda, a fase mínima de cada elite e nunca no chefe."),
    ECVF_Cheat);

float ChanceDeEliteComEnsaio(float DaConta)
{
    const float Forcada = CVarPDSChanceDeElite.GetValueOnGameThread();
    return Forcada >= 0.f ? FMath::Min(Forcada, 1.f) : DaConta;
}
} // namespace

APDSDiretorDaFase::APDSDiretorDaFase()
{
    PrimaryActorTick.bCanEverTick = true;
    Seta = CreateDefaultSubobject<UArrowComponent>(TEXT("Seta"));
    Seta->ArrowSize = 4.f;
    RootComponent = Seta;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Trilha = CreateDefaultSubobject<UPDSComponenteTrilha>(TEXT("Trilha"));
    Caminho = CreateDefaultSubobject<USplineComponent>(TEXT("Caminho"));
    Caminho->SetupAttachment(Seta);
    Camera->SetupAttachment(Seta);
    // Posição e giro no mundo, refeitos a cada quadro: a câmera não anda com o diretor.
    Camera->SetUsingAbsoluteLocation(true);
    Camera->SetUsingAbsoluteRotation(true);
    // O núcleo enquadra o grupo contando com este campo de visão (PDSCamera.h), que é o da largura. A engine, por padrão,
    // segura o da altura: em 16:10 a imagem mostraria 10% menos dos lados, e em ultrawide abriria duas vezes.
    Camera->SetFieldOfView(PDS::Regras::CampoDeVisaoDaCamera);
    Camera->bOverrideAspectRatioAxisConstraint = true;
    Camera->SetAspectRatioAxisConstraint(AspectRatio_MaintainXFOV);
}

void APDSDiretorDaFase::BeginPlay()
{
    Super::BeginPlay();
    const APDSDiretorDaFase* Outro = Acordado(this);
    if (Outro && Outro != this)
    {
        bDormindo = true;
        SetActorTickEnabled(false);
        Trilha->Calar(true);
        LigarAmbiente(false);
        // A parede que fecha o começo do mapa só serve quando ele abre sozinho: por ali chega o grupo.
        const TArray<TObjectPtr<AActor>> Copia(GetLevel()->Actors);
        for (AActor* Ator : Copia)
        {
            if (Ator && Ator->ActorHasTag(TEXT("ParedeDoComeco")))
            {
                Ator->Destroy();
            }
        }
        return;
    }
    Comecar();
}

APDSDiretorDaFase* APDSDiretorDaFase::QuemEspera(const UObject* Contexto, int32 DaFase, bool bSoAFase)
{
    const UWorld* Mundo = Contexto ? Contexto->GetWorld() : nullptr;
    if (!Mundo || DaFase <= 0)
    {
        return nullptr;
    }
    APDSDiretorDaFase* Achado = nullptr;
    for (TActorIterator<APDSDiretorDaFase> It(Mundo); It; ++It)
    {
        if (It->bDormindo && !It->bJaPassou && It->Fase == DaFase && !(bSoAFase && It->bPassagem) && It->GetLevel() && It->GetLevel()->bIsVisible)
        {
            Achado = *It;
            if (It->bPassagem)
            {
                break;
            }
        }
    }
    return Achado;
}

void APDSDiretorDaFase::CarregarLugarSeguinte()
{
    if (LugarSeguinte.IsNull() || LugarCarregando)
    {
        return;
    }
    const ULevelStreaming* Meu = ULevelStreaming::FindStreamingLevel(GetLevel());
    bool bDeuCerto = false;
    LugarCarregando = ULevelStreamingDynamic::LoadLevelInstanceBySoftObjectPtr(this, LugarSeguinte,
        OndeFicaOLugar * (Meu ? Meu->LevelTransform : FTransform::Identity), bDeuCerto);
    if (!bDeuCerto || !LugarCarregando)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: não consegui carregar %s; a próxima fase abre do jeito de sempre."), *GetName(), *LugarSeguinte.ToString());
        LugarCarregando = nullptr;
    }
}

void APDSDiretorDaFase::LimparOQuePassou()
{
    bLimpouOQuePassou = true;
    TArray<ULevel*> Passados;
    for (TActorIterator<APDSDiretorDaFase> It(GetWorld()); It; ++It)
    {
        if (It->bJaPassou && It->GetLevel() && It->GetLevel() != GetLevel())
        {
            Passados.Add(It->GetLevel());
        }
    }
    for (ULevel* Mapa : Passados)
    {
        if (ULevelStreaming* Entrou = ULevelStreaming::FindStreamingLevel(Mapa))
        {
            Entrou->SetIsRequestingUnloadAndRemoval(true);
            continue;
        }
        // O mapa que abriu a partida não sai do mundo: dele se tira o cenário.
        const TArray<TObjectPtr<AActor>> Copia(Mapa->Actors);
        for (AActor* Ator : Copia)
        {
            if (Ator && (Ator->IsA<AStaticMeshActor>() || Ator->IsA<ALight>() || Ator->IsA<AAmbientSound>()))
            {
                Ator->Destroy();
            }
        }
    }
    if (Passados.Num() > 0)
    {
        UE_LOG(LogPunhos, Log, TEXT("%s: saiu da memória o cenário de %d mapa(s) que ficaram para trás."), *GetName(), Passados.Num());
    }
}

void APDSDiretorDaFase::LigarAmbiente(bool bLigado) const
{
    const ULevel* Mapa = GetLevel();
    if (!Mapa)
    {
        return;
    }
    for (AActor* Ator : Mapa->Actors)
    {
        if (!Ator)
        {
            continue;
        }
        // O fundo pintado, marcado na montagem.
        if (Ator->ActorHasTag(TEXT("Ambiente")))
        {
            Ator->SetActorHiddenInGame(!bLigado);
        }
        if (APostProcessVolume* Imagem = Cast<APostProcessVolume>(Ator))
        {
            Imagem->bEnabled = bLigado;
        }
        for (UActorComponent* Componente : Ator->GetComponents())
        {
            if (UAudioComponent* Som = Ator->IsA<AAmbientSound>() ? Cast<UAudioComponent>(Componente) : nullptr)
            {
                bLigado ? Som->Play() : Som->Stop();
            }
            else if (Componente && (Componente->IsA<UDirectionalLightComponent>() || Componente->IsA<USkyLightComponent>()
                || Componente->IsA<USkyAtmosphereComponent>() || Componente->IsA<UExponentialHeightFogComponent>()))
            {
                CastChecked<USceneComponent>(Componente)->SetVisibility(bLigado);
            }
        }
    }
}

void APDSDiretorDaFase::PassarPara(APDSDiretorDaFase& Novo)
{
    // Quem vem da passagem já é desta fase: leva a vida, o chi e as vidas de agora. Quem vem da fase vencida começa pelo que
    // foi guardado na vitória, como em qualquer fase nova.
    if (bPassagem)
    {
        Novo.Registros = Registros;
    }
    const FVector Olhar = GetOlharDaCamera();
    Dormir();
    bJaPassou = true;
    LigarAmbiente(false);
    Novo.LigarAmbiente(true);
    Novo.Acordar();
    // A câmera segue de onde estava.
    FNoChao Ponto;
    Ponto.Eixo = Novo.NoEixo(Olhar);
    Ponto.Lado = Novo.NoLado(Olhar);
    Novo.Enquadramento = PassarEnquadramento(Enquadramento, Ponto, RumoNoEixo(Enquadramento.Eixo), Novo.RumoNoEixo(Ponto.Eixo),
        InclinacaoDaCamera, Novo.InclinacaoDaCamera);
    Novo.bCameraPronta = true;
    Novo.ChaoDoGrupo = GetChaoDoGrupo();
    Novo.bChaoDoGrupoPronto = true;
    Novo.PesoDoPasseio = PesoDoPasseio;
    Novo.FaltaDoPasseio = FaltaDoPasseio;
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (APDSHudDaLuta* Hud = It->Get() ? Cast<APDSHudDaLuta>(It->Get()->GetHUD()) : nullptr)
        {
            Hud->Refazer();
        }
    }
    UE_LOG(LogPunhos, Log, TEXT("%s passou a vez para %s (fase %d)."), *GetName(), *Novo.GetName(), Novo.Fase);
}

void APDSDiretorDaFase::Dormir()
{
    if (bDormindo)
    {
        return;
    }
    bDormindo = true;
    SetActorTickEnabled(false);
    GetWorldTimerManager().ClearAllTimersForObject(this);
    Trilha->Calar(true);
    // Nunca deixar o mundo lento para quem assume.
    if (bDilatandoOMundo)
    {
        bDilatandoOMundo = false;
        UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
    }
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->TerminouHistoria(this);
        Luta->AoInimigoMorrer.RemoveDynamic(this, &APDSDiretorDaFase::QuandoInimigoMorrer);
        Luta->AoChefeCair.RemoveDynamic(this, &APDSDiretorDaFase::QuandoChefeCair);
        Luta->AoGolpeConjunto.RemoveDynamic(this, &APDSDiretorDaFase::QuandoGolpeConjunto);
        Luta->AoVasoQuebrar.RemoveDynamic(this, &APDSDiretorDaFase::QuandoVasoQuebrar);
    }
}

void APDSDiretorDaFase::Acordar()
{
    if (!bDormindo)
    {
        return;
    }
    bDormindo = false;
    Trilha->Calar(false);
    Comecar();
    SetActorTickEnabled(true);
}

void APDSDiretorDaFase::Comecar()
{
    // A linha da Sobrevivência em Data/Fases.csv não tem ondas nem fim: com a caixa desmarcada no mapa, andar até o fim
    // da arena "venceria" a fase 10 como se fosse a última da história (final, placar, a volta terminada).
    if (Fase == PDS::Regras::FaseDaSobrevivencia && !bSobrevivencia)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: Fase = %d é a da Sobrevivência; ligando bSobrevivencia (marcar no BP_DiretorDaFase do mapa)."),
            *GetNameSafe(this), Fase);
        bSobrevivencia = true;
    }
    // Mapa aberto como outra fase (a cópia provisória do pátio sem trocar o Fase do diretor): sem o aviso, a fase não
    // traz o que os monges levaram, usa as ondas da outra e, vencida, reabre a mesma para sempre.
    if (const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        if (!bSobrevivencia && Instancia->GetFaseAtual() > 0 && Instancia->GetFaseAtual() != Fase)
        {
            UE_LOG(LogPunhos, Error, TEXT("%s: o diretor está com Fase = %d, mas o jogo abriu este mapa como a fase %d. Acertar o Fase no BP_DiretorDaFase do mapa."),
                *GetNameSafe(this), Fase, Instancia->GetFaseAtual());
        }
    }
    if (!bPassagem)
    {
        CarregarLugarSeguinte();
    }
    bTabelasOk = LerTabelas();
    // Antes dos trechos da câmera, que são medidos no eixo do caminho.
    LerCaminhoDoMapa();
    LerTrechosDaCamera();
    if (bTabelasOk && bSobrevivencia)
    {
        if (const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
        {
            if (const FEfeitoDoDia* DoDia = Instancia->GetEfeitoDoDia())
            {
                EfeitoDoDia = *DoDia;
                bComEfeitoDoDia = true;
            }
            bDesafioDosQuatro = Instancia->EhDesafioDosQuatro();
            EstadoDosQuatro = FDesafioDosQuatro();
        }
        std::string Texto;
        std::vector<std::string> Erros;
        if (LerArquivoDeDados(TEXT("Sobrevivencia.csv"), Texto))
        {
            TiposDaSobrevivencia = LerSobrevivencia(Texto, Erros);
        }
        for (const std::string& Erro : Erros)
        {
            UE_LOG(LogPunhos, Error, TEXT("Sobrevivencia: %s"), UTF8_TO_TCHAR(Erro.c_str()));
        }
        bTabelasOk = !TiposDaSobrevivencia.empty();
        // A arena fica no meio do mapa, trancada desde o começo; os lados de fora são por onde os inimigos entram.
        Estado.Travado = true;
        Estado.CentroDaArena = Comprimento * 0.5f;
    }
    if (bTocarCenas && !LerHistoria())
    {
        bTocarCenas = false;
    }
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->AoInimigoMorrer.AddDynamic(this, &APDSDiretorDaFase::QuandoInimigoMorrer);
        Luta->AoChefeCair.AddDynamic(this, &APDSDiretorDaFase::QuandoChefeCair);
        Luta->AoGolpeConjunto.AddDynamic(this, &APDSDiretorDaFase::QuandoGolpeConjunto);
        Luta->AoVasoQuebrar.AddDynamic(this, &APDSDiretorDaFase::QuandoVasoQuebrar);
    }
}

bool APDSDiretorDaFase::LerTabelas()
{
    std::string TextoFases, TextoOndas;
    if (!LerArquivoDeDados(TEXT("Fases.csv"), TextoFases) || !LerArquivoDeDados(TEXT("Ondas.csv"), TextoOndas))
    {
        return false;
    }
    std::vector<std::string> Erros;
    const std::vector<FFase> Fases = LerFases(TextoFases, Erros);
    const std::vector<FOnda> Todas = LerOndas(TextoOndas, Erros);
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Fases/Ondas: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    const FFase* Esta = AcharFase(Fases, Fase);
    if (!Esta)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: a fase %d não está em Data/Fases.csv."), *GetName(), Fase);
        return false;
    }
    // Na passagem ainda não se chegou: o nome aparece uma vez só, na entrada do lugar.
    NomeDaFase = bPassagem ? FText::GetEmpty() : FText::FromString(UTF8_TO_TCHAR(Esta->Nome.c_str()));
    Comprimento = bPassagem ? ComprimentoDaPassagem : Esta->Comprimento;
    Ondas = bPassagem ? std::vector<FOnda>() : OndasDaFase(Todas, Fase);
    bFaseViva = FaseViva(Ondas);
    UE_LOG(LogPunhos, Log, TEXT("Fase %d (%s): %d ondas, %.0f cm."), Fase, *NomeDaFase.ToString(), static_cast<int32>(Ondas.size()), Comprimento);
    // As elites são tempero: sem a tabela, a fase roda só com inimigos comuns.
    std::string TextoElites;
    if (LerArquivoDeDados(TEXT("Elites.csv"), TextoElites))
    {
        std::vector<std::string> ErrosDasElites;
        Elites = LerElites(TextoElites, ErrosDasElites);
        for (const std::string& Erro : ErrosDasElites)
        {
            UE_LOG(LogPunhos, Error, TEXT("Elites: %s"), UTF8_TO_TCHAR(Erro.c_str()));
        }
    }
    return true;
}

bool APDSDiretorDaFase::LerHistoria()
{
    std::string TextoCenas, TextoFalas;
    if (!LerArquivoDeDados(TEXT("Cenas.csv"), TextoCenas) || !LerArquivoDeDados(TEXT("Falas.csv"), TextoFalas))
    {
        return false;
    }
    std::vector<std::string> Erros;
    CenasDaHistoria = LerCenas(TextoCenas, Erros);
    Falas = LerFalas(TextoFalas, CenasDaHistoria, Erros);
    std::string TextoQuemFala;
    if (LerArquivoDeDados(TEXT("QuemFala.csv"), TextoQuemFala))
    {
        TabelaDeQuemFala = LerQuemFala(TextoQuemFala, Erros);
    }
    std::string TextoDestaques;
    if (LerArquivoDeDados(TEXT("Destaques.csv"), TextoDestaques))
    {
        Destaques = LerDestaques(TextoDestaques, Erros);
    }
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Cenas/Falas: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    return true;
}

FText APDSDiretorDaFase::GetNomeDeQuemFala(FName Quem) const
{
    // O FName não guarda a caixa de cada uso ("Long" e "long" são o mesmo nome); os ids da tabela são minúsculos.
    const std::string Nome = NomeDeQuemFala(TabelaDeQuemFala, std::string(TCHAR_TO_UTF8(*Quem.ToString().ToLower())));
    return FText::FromString(UTF8_TO_TCHAR(Nome.c_str()));
}

bool APDSDiretorDaFase::TocarMomento(EMomentoDaCena Momento, EDepoisDaHistoria Depois)
{
    if (!bTocarCenas || bNaHistoria || Continuar.Aberto)
    {
        return false;
    }
    // Sem tela de falas ligada (antes do PC-27), a cena pararia os monges por 20 s sem nada na tela: segue a luta.
    if (!AoFala.IsBound() && !AoComecarCena.IsBound())
    {
        return false;
    }
    EFinalDaCena Final = EFinalDaCena::Disciplina;
    bool bComPrologo = false;
    if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        // O Novo jogo abre com o prólogo, antes das cenas do começo da fase 1.
        bComPrologo = Fase == FaseDoPrologo + 1 && Momento == EMomentoDaCena::Comeco && Instancia->ConsumirPrologo();
        Final = Instancia->GetFinalDaHistoria() == EPDSFinal::Raiva ? EFinalDaCena::Raiva : EFinalDaCena::Disciplina;
        // Fase avulsa não decide a história: fora as cenas de um dos finais (a 4.5), que levam aos créditos.
        if (Instancia->EhFaseAvulsa())
        {
            Final = EFinalDaCena::Qualquer;
        }
    }
    FilaDeCenas = CenasParaTocar(CenasDaHistoria, Fase, Momento, Final, bComPrologo);
    if (FilaDeCenas.empty())
    {
        return false;
    }
    std::reverse(FilaDeCenas.begin(), FilaDeCenas.end());     // tira do fim: a primeira da tabela sai primeiro
    bNaHistoria = true;
    bHistoriaParaALuta = Momento != EMomentoDaCena::Transformacao;
    DepoisDaHistoria = Depois;
    if (bHistoriaParaALuta)
    {
        if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
        {
            Luta->ComecouHistoria(this);
        }
    }
    TocarProximaCena();
    return true;
}

void APDSDiretorDaFase::TocarProximaCena()
{
    if (FilaDeCenas.empty())
    {
        AcabarHistoria();
        return;
    }
    const std::string Id = FilaDeCenas.back();
    FilaDeCenas.pop_back();
    Tocador = ComecarCenaDaHistoria(Falas, Id);
    // Quem segurava o agarrar para levantar um companheiro não pula a cena com o mesmo aperto: para pular, solta e
    // segura de novo. (Quem segura antes da cena, longe de um caído, pula como sempre.)
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        if (It->Combate && It->Combate->TemCompanheiroCaidoPerto())
        {
            It->Combate->DefinirSegurandoAgarrar(false);
        }
        // A pose de estender a mão não fica congelada na cena (o CuidarDosJogadores não roda com a luta parada).
        if (It->Combate)
        {
            It->Combate->DefinirLevantandoCompanheiro(false);
        }
    }
    // Cada cena diz de novo se tem câmera própria (o Blueprint liga no AoComecarCena): a anterior não vale para esta.
    bCenaComCameraPropria = false;
    FText Titulo;
    for (const FCenaDaHistoria& Cena : CenasDaHistoria)
    {
        if (Cena.Id == Id)
        {
            Titulo = FText::FromString(UTF8_TO_TCHAR(Cena.Titulo.c_str()));
        }
    }
    AoComecarCena.Broadcast(FName(UTF8_TO_TCHAR(Id.c_str())), Titulo);
}

void APDSDiretorDaFase::RodarHistoria(float DeltaSeconds, const TArray<APDSLutador*>& Jogadores)
{
    // Só as cenas que param a luta se pulam (na da transformação o agarrar é da luta).
    bool bAlguemSegurando = false;
    if (bHistoriaParaALuta)
    {
        for (const APDSLutador* Jogador : Jogadores)
        {
            bAlguemSegurando |= Jogador && Jogador->Combate && Jogador->Combate->EstaSegurandoAgarrar();
        }
    }
    for (const FEventoDaHistoria& Evento : AvancarCenaDaHistoria(Tocador, DeltaSeconds, bAlguemSegurando))
    {
        if (Evento.Tipo == EEventoDaHistoria::Fala)
        {
            const FFala& Fala = Tocador.Falas[static_cast<size_t>(Evento.Fala)];
            AoFala.Broadcast(FName(UTF8_TO_TCHAR(Fala.Quem.c_str())), FText::FromString(UTF8_TO_TCHAR(Fala.Texto.c_str())),
                DuracaoDaFala(Fala));
            continue;
        }
        const FName Cena(UTF8_TO_TCHAR(Tocador.Cena.c_str()));
        AoFimDaCena.Broadcast(Cena, Tocador.Pulou);
        if (Tocador.Pulou)
        {
            FilaDeCenas.clear();     // pular leva as cenas seguintes do mesmo momento junto
        }
        TocarProximaCena();
        return;
    }
}

void APDSDiretorDaFase::AcabarHistoria()
{
    bNaHistoria = false;
    bCenaComCameraPropria = false;
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->TerminouHistoria(this);
    }
    const EDepoisDaHistoria Depois = DepoisDaHistoria;
    DepoisDaHistoria = EDepoisDaHistoria::Nada;
    switch (Depois)
    {
    case EDepoisDaHistoria::ComecarOnda:
        SoltarOnda();
        break;
    case EDepoisDaHistoria::Resultado:
        AbrirResultado();
        break;
    case EDepoisDaHistoria::Nada:
        break;
    }
}

void APDSDiretorDaFase::ApertouNaHistoria(APDSLutador* Monge, EPDSToqueNaHistoria Toque, FVector2D Direcao)
{
    // Andar só escolhe no santuário: na cena e no resultado, segurar o analógico não pula nada.
    if (Toque == EPDSToqueNaHistoria::Andar && !bNoSantuario)
    {
        return;
    }
    if (bNaHistoria)
    {
        AdiantarFala(Tocador);
        return;
    }
    const int32 Jogador = IndiceDoJogador(Monge);
    if (bNoSantuario)
    {
        if (Jogador < 0)
        {
            return;
        }
        if (Toque == EPDSToqueNaHistoria::SeguirOuVoltar)
        {
            if (AvisarAntesDeSeguir(TelaDoSantuario, Jogador, EscolheuNoSantuario(Jogador)))
            {
                AoAvisarNoSantuario.Broadcast(Jogador);
            }
            else if (!SeguirDoSantuario(Jogador))
            {
                VoltarAoSantuario(Jogador);
            }
        }
        else if (Toque == EPDSToqueNaHistoria::Confirmar && !JaSeguiuDoSantuario(Jogador))
        {
            AoConfirmarNoSantuario.Broadcast(Jogador);
        }
        else if ((Toque == EPDSToqueNaHistoria::Direcional || Toque == EPDSToqueNaHistoria::Andar) && !JaSeguiuDoSantuario(Jogador))
        {
            AoEscolherNoSantuario.Broadcast(Jogador, Direcao);
        }
        return;
    }
    if (bNoResultado && ConfirmarNoResultado(TelaDeResultado, Jogador))
    {
        AoMongePronto.Broadcast(Jogador);
    }
}

void APDSDiretorDaFase::AbrirResultado()
{
    // Sem tabela de destaques (ou desligado o resto da história), a tela abre do mesmo jeito: só sem destaques.
    std::vector<FFichaDaFase> Fichas;
    TArray<FPDSFichaDaFase> FichasDaTela;
    unsigned Presentes = 0;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        UPDSComponenteCombate* Combate = It->Combate;
        const int32 Jogador = IndiceDoJogador(*It);
        if (!Combate || Jogador < 0 || Jogador >= MaximoDeJogadores)
        {
            continue;
        }
        Combate->Ficha.Jogador = Jogador;
        const FPDSRegistroDoJogador* Registro = Registros.Find(*It);
        if (!Registro || !Registro->bEntrouDepoisDoFim)
        {
            Fichas.push_back(Combate->FichaComPontos());
        }
        FichasDaTela.Add(Combate->GetFichaDaFase());
        Presentes |= 1u << Jogador;
    }
    if (FichasDaTela.IsEmpty())
    {
        SairDaFase();
        return;
    }
    FichasDaTela.Sort([](const FPDSFichaDaFase& A, const FPDSFichaDaFase& B) { return A.Jogador < B.Jogador; });
    TArray<FPDSDestaque> DestaquesDaTela;
    for (const FDestaqueGanho& Ganho : DistribuirDestaques(Destaques, Fichas))
    {
        for (const FDestaque& Linha : Destaques)
        {
            if (Linha.Id != Ganho.Destaque)
            {
                continue;
            }
            FPDSDestaque Novo;
            Novo.Jogador = Ganho.Jogador;
            Novo.Id = FName(UTF8_TO_TCHAR(Linha.Id.c_str()));
            Novo.Nome = FText::FromString(UTF8_TO_TCHAR(Linha.Nome.c_str()));
            Novo.Descricao = FText::FromString(UTF8_TO_TCHAR(Linha.Descricao.c_str()));
            Novo.Valor = static_cast<float>(Ganho.Valor);
            DestaquesDaTela.Add(Novo);
        }
    }
    TelaDeResultado = ComecarResultado(Presentes);
    bNoResultado = true;
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->ComecouHistoria(this);
    }
    if (bTemTempoDaFase)
    {
        AoTempoDaFase.Broadcast(TempoDeLuta, MedalhaDaFase, bRecordeDeTempo);
    }
    AoResultado.Broadcast(FichasDaTela, DestaquesDaTela);
    // Sem tela ligada (antes do PC-28), a fase não fica 20 s parada esperando o resultado que ninguém vê.
    if (!AoResultado.IsBound())
    {
        FecharResultado();
    }
}

void APDSDiretorDaFase::FecharResultado()
{
    bNoResultado = false;
    AoFecharResultado.Broadcast();
    // A luta continua parada (o santuário, ou a espera da próxima fase): os monges não voltam a andar, a apanhar das
    // armadilhas e a cair no fim de jogo depois da fase vencida.
    if (!AbrirSantuario())
    {
        SairDaFase();
    }
}

bool APDSDiretorDaFase::AbrirSantuario()
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    // Sem tela ligada (antes do PC-50), não há santuário: os monges não ficam 2 min travados.
    if (!Instancia || bSobrevivencia || Instancia->EhFaseAvulsa() || !TemSantuario(Fase, Instancia->GetProximaFase())
        || TelaDeResultado.Presentes == 0 || !AoAbrirSantuario.IsBound())
    {
        return false;
    }
    // Os mesmos presentes do resultado; a luta continua parada (como numa cena).
    TelaDoSantuario = ComecarSantuario(TelaDeResultado.Presentes);
    bNoSantuario = true;
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->ComecouHistoria(this);
    }
    AoAbrirSantuario.Broadcast();
    // Com a tela do santuário por cima, a noite já vira a do lugar seguinte: a troca não se vê.
    if (APDSDiretorDaFase* Proximo = QuemEspera(this, Instancia->GetProximaFase(), false))
    {
        LigarAmbiente(false);
        Proximo->LigarAmbiente(true);
    }
    return true;
}

void APDSDiretorDaFase::FecharSantuario()
{
    bNoSantuario = false;
    AoFecharSantuario.Broadcast();
    SairDaFase();
}

void APDSDiretorDaFase::SairDaFase()
{
    bSaindoDaFase = true;
    if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
    {
        Luta->ComecouHistoria(this);
    }
    EsperarProximaFase();
}

bool APDSDiretorDaFase::SeguirDoSantuario(int32 Jogador)
{
    if (!bNoSantuario || !PDS::Regras::SeguirNoSantuario(TelaDoSantuario, Jogador))
    {
        return false;
    }
    AoSeguirNoSantuario.Broadcast(Jogador, true);
    return true;
}

bool APDSDiretorDaFase::VoltarAoSantuario(int32 Jogador)
{
    if (!bNoSantuario || !PDS::Regras::VoltarNoSantuario(TelaDoSantuario, Jogador))
    {
        return false;
    }
    AoSeguirNoSantuario.Broadcast(Jogador, false);
    return true;
}

bool APDSDiretorDaFase::EscolheuNoSantuario(int32 Jogador) const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    const int32 Aberto = Instancia ? Instancia->GetSantuariosAbertos() : 0;
    return Aberto < 1 || Instancia->GetHabilidadesDoSantuario(Jogador, Aberto).IsEmpty()
        || !Instancia->GetHabilidadeEscolhida(Jogador, Aberto).IsNone();
}

bool APDSDiretorDaFase::JaSeguiuDoSantuario(int32 Jogador) const
{
    return bNoSantuario && EstaPronto(TelaDoSantuario, Jogador);
}

bool APDSDiretorDaFase::EstaPresenteNoSantuario(int32 Jogador) const
{
    return Jogador >= 0 && Jogador < MaximoDeJogadores && (TelaDoSantuario.Presentes & (1u << Jogador)) != 0;
}

float APDSDiretorDaFase::GetTempoQueFaltaNoSantuario() const
{
    return bNoSantuario ? FMath::Max(0.f, MaximoNoSantuario - TelaDoSantuario.Tempo) : 0.f;
}

bool APDSDiretorDaFase::EstaProntoNoResultado(int32 Jogador) const
{
    return bNoResultado && EstaPronto(TelaDeResultado, Jogador);
}

float APDSDiretorDaFase::GetTempoQueFaltaNoResultado() const
{
    return bNoResultado ? FMath::Max(0.f, MaximoNoResultado - TelaDeResultado.Tempo) : 0.f;
}

float APDSDiretorDaFase::GetFracaoDoPular() const
{
    return bNaHistoria ? FracaoDoPular(Tocador) : 0.f;
}

void APDSDiretorDaFase::QuandoChefeMudarEtapa(EPDSEtapaDoChefe Etapa)
{
    if (Etapa == EPDSEtapaDoChefe::Gritando || Etapa == EPDSEtapaDoChefe::Furia)
    {
        DerrubarPecas(EPDSQuandoCai::FuriaDoChefe);
    }
    if (Etapa == EPDSEtapaDoChefe::Transformando && !bTransformacaoTocada)
    {
        bTransformacaoTocada = true;
        TocarMomento(EMomentoDaCena::Transformacao, EDepoisDaHistoria::Nada);
    }
}

void APDSDiretorDaFase::SoltarOnda()
{
    ComecarOnda();
    AoOndaComecar.Broadcast(Estado.Onda + 1, static_cast<int32>(Ondas.size()));
}

void APDSDiretorDaFase::RodarSobrevivencia(float DeltaSeconds, int32 InimigosVivos, int32 Monges)
{
    switch (AvancarSobrevivencia(EstadoDaSobrevivencia, DeltaSeconds, InimigosVivos, OndaDaSobrevivencia.Fila.empty()))
    {
    case EEventoDaSobrevivencia::OndaComecou:
    {
        UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
        if (!Luta)
        {
            return;
        }
        OndaDaSobrevivencia = GerarOnda(TiposDaSobrevivencia, EstadoDaSobrevivencia.Onda, Monges, Luta->GetAleatorio());
        ElitesNaOnda = 0;
        if (OndaDaSobrevivencia.ChaNoComeco && !(bComEfeitoDoDia && EfeitoDoDia.SemCha))
        {
            PorChaNoMeio();
        }
        const float Meia = LarguraDaArena * 0.5f;
        if (!OndaDaSobrevivencia.Chefe.empty())
        {
            APDSInimigo* Chefe = FazerNascer(UTF8_TO_TCHAR(OndaDaSobrevivencia.Chefe.c_str()),
                Estado.CentroDaArena + Meia + DistanciaDeEntrada + 150.f, 0.f,
                MultiplicadorDoChefe(Monges) * OndaDaSobrevivencia.VidaDoChefe, nullptr, false);
            InimigosVivos += Chefe ? 1 : 0;
            JogadoresDosChefes = Monges;
        }
        FazerEntrarDaFila(InimigosVivos);
        AoOndaComecar.Broadcast(EstadoDaSobrevivencia.Onda, 0);
        break;
    }
    case EEventoDaSobrevivencia::OndaVencida:
        AoOndaVencida.Broadcast(EstadoDaSobrevivencia.Vencidas, 0);
        break;
    case EEventoDaSobrevivencia::Nada:
        if (EstadoDaSobrevivencia.Etapa == EEtapaDaSobrevivencia::Lutando)
        {
            FazerEntrarDaFila(InimigosVivos);
        }
        break;
    }
}

void APDSDiretorDaFase::RodarDesafioDosQuatro(float DeltaSeconds, int32 InimigosVivos, const TArray<APDSLutador*>& Jogadores)
{
    if (bFimDeJogo)
    {
        return;
    }
    switch (AvancarDesafioDosQuatro(EstadoDosQuatro, DeltaSeconds, InimigosVivos))
    {
    case EEventoDoDesafio::ChefeEntra:
    {
        const FString Chefe = UTF8_TO_TCHAR(ChefeDoDesafio(EstadoDosQuatro.Chefe).c_str());
        if (APDSInimigo* Novo = FazerNascer(Chefe, Estado.CentroDaArena + LarguraDaArena * 0.5f + DistanciaDeEntrada + 150.f, 0.f,
            MultiplicadorDoChefe(Jogadores.Num()), nullptr, false))
        {
            Novo->AoMudarEtapa.AddDynamic(this, &APDSDiretorDaFase::QuandoChefeMudarEtapa);
            JogadoresDosChefes = Jogadores.Num();
        }
        AoChefeDoDesafio.Broadcast(EstadoDosQuatro.Chefe + 1, FName(*Chefe));
        break;
    }
    case EEventoDoDesafio::ChefeVencido:
        // O descanso devolve parte da vida a quem está de pé.
        for (APDSLutador* Jogador : Jogadores)
        {
            if (Jogador && Jogador->Combate && Jogador->Combate->EstaVivo())
            {
                Jogador->Combate->DefinirVida(CurarEntreChefes(Jogador->Combate->GetVida(), Jogador->Combate->VidaMaxima));
            }
        }
        // Total 0, como na Sobrevivência: a arena fica trancada, o HUD não mostra "SIGA" (a troca é o AoChefeDoDesafio).
        AoOndaVencida.Broadcast(ChefesVencidos(EstadoDosQuatro), 0);
        break;
    case EEventoDoDesafio::Venceu:
        // Acabou: quem cair depois (numa armadilha) não vira derrota.
        bFimDeJogo = true;
        GetWorldTimerManager().ClearTimer(TimerDaProximaFase);
        if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
        {
            const float Tempo = EstadoDosQuatro.TempoDeLuta;
            AoFimDosQuatro.Broadcast(true, ChefesDoDesafio, Tempo, Instancia->RegistrarDesafioDosQuatro(true, ChefesDoDesafio, Tempo));
        }
        break;
    case EEventoDoDesafio::Nada:
        break;
    }
}

float APDSDiretorDaFase::GetDescansoDosQuatro() const
{
    if (!bDesafioDosQuatro)
    {
        return 0.f;
    }
    switch (EstadoDosQuatro.Etapa)
    {
    case EEtapaDoDesafio::Entrada: return FMath::Max(0.f, EntradaDoChefe - EstadoDosQuatro.Tempo);
    case EEtapaDoDesafio::Descanso: return FMath::Max(0.f, DescansoEntreChefes - EstadoDosQuatro.Tempo);
    default: return 0.f;
    }
}

void APDSDiretorDaFase::FazerEntrarDaFila(int32 InimigosVivos)
{
    UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    const float Meia = LarguraDaArena * 0.5f;
    const float VidaDaOnda = VidaDosComuns(EstadoDaSobrevivencia.Onda);
    for (const std::string& Tipo : QuemEntraAgora(OndaDaSobrevivencia, InimigosVivos))
    {
        const float Extra = Luta ? Luta->GetAleatorio().Entre(0.f, 200.f) : 0.f;
        const float AoLado = Luta ? Luta->GetAleatorio().Entre(-0.5f, 0.5f) * ProfundidadeDaArena : 0.f;
        // Cada um que entra pode virar elite; no máximo duas por onda.
        const FElite* Elite = nullptr;
        if (Luta && ElitesNaOnda < MaximoDeElitesPorOnda)
        {
            const std::vector<std::string> Sorteada = SortearElites(Elites, 1, FaseDaSobrevivencia,
                ChanceDeEliteComEnsaio(FMath::Min(1.f, ChanceDeEliteNaSobrevivencia(EstadoDaSobrevivencia.Onda, DificuldadeEmNumero())
                    + (bComEfeitoDoDia ? EfeitoDoDia.ChanceDeElite : 0.f))), Luta->GetAleatorio());
            Elite = AcharElite(Elites, Sorteada[0]);
            ElitesNaOnda += Elite ? 1 : 0;
        }
        FazerNascer(UTF8_TO_TCHAR(Tipo.c_str()), Estado.CentroDaArena + LadoDaEntrada * (Meia + DistanciaDeEntrada + Extra), AoLado, VidaDaOnda, Elite);
        LadoDaEntrada = -LadoDaEntrada;
    }
}

void APDSDiretorDaFase::PorChaNoMeio()
{
    TSubclassOf<APDSItem> Classe = ClasseDoCha ? ClasseDoCha : TSubclassOf<APDSItem>(APDSItem::StaticClass());
    // Adiado: o Tipo vale antes do BeginPlay (que pega o item na hora se nasce em cima de alguém).
    const FTransform Lugar(NoChao(NoMundo(Estado.CentroDaArena, 0.f), 0.f, AlturaDaBuscaDoChao));
    if (APDSItem* Novo = GetWorld()->SpawnActorDeferred<APDSItem>(Classe, Lugar, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
    {
        Novo->Tipo = EPDSItem::Cha;
        Novo->FinishSpawning(Lugar);
    }
}

int64 APDSDiretorDaFase::PontosDoGrupo(const TArray<APDSLutador*>& Jogadores) const
{
    int64 Soma = 0;
    for (const APDSLutador* Jogador : Jogadores)
    {
        // Só os desta fase: o total do combate traz os pontos das fases anteriores (na Sobrevivência, ninguém traz).
        Soma += Jogador && Jogador->Combate ? Jogador->Combate->FichaComPontos().Pontos : 0;
    }
    return Soma;
}

float APDSDiretorDaFase::GetDescansoQueFalta() const
{
    return bSobrevivencia && !bDesafioDosQuatro && EstadoDaSobrevivencia.Etapa == EEtapaDaSobrevivencia::Descanso
        ? FMath::Max(0.f, DescansoEntreOndas - EstadoDaSobrevivencia.Tempo) : 0.f;
}

FTransform APDSDiretorDaFase::EspacoDoCaminho() const
{
    // Só o giro no plano: o eixo e o lado são medidos no chão, como na reta.
    return FTransform(FRotator(0.f, GetActorRotation().Yaw, 0.f), GetActorLocation());
}

void APDSDiretorDaFase::LerCaminhoDoMapa()
{
    CaminhoDaFase.Definir({});
    if (!bCaminhoComCurva || !Caminho || Caminho->GetNumberOfSplinePoints() < 2)
    {
        if (bCaminhoComCurva)
        {
            UE_LOG(LogPunhos, Warning, TEXT("%s: bCaminhoComCurva ligado sem pontos no Caminho; fica a reta."), *GetName());
        }
        return;
    }
    // Amostrada fino (a regra pede no máximo 15 graus de giro por ponto), no espaço do diretor.
    constexpr float PassoDaAmostra = 50.f;
    const float Total = Caminho->GetSplineLength();
    const int32 Amostras = FMath::Max(2, FMath::CeilToInt(Total / PassoDaAmostra) + 1);
    const FTransform Espaco = EspacoDoCaminho();
    std::vector<PDS::Regras::FPonto3> Pontos;
    Pontos.reserve(static_cast<size_t>(Amostras));
    for (int32 Indice = 0; Indice < Amostras; ++Indice)
    {
        const float Distancia = Total * static_cast<float>(Indice) / static_cast<float>(Amostras - 1);
        const FVector NoMapa = Caminho->GetLocationAtDistanceAlongSpline(Distancia, ESplineCoordinateSpace::World);
        const FVector Local = Espaco.InverseTransformPosition(NoMapa);
        PDS::Regras::FPonto3 Ponto;
        Ponto.X = static_cast<float>(Local.X);
        Ponto.Y = static_cast<float>(Local.Y);
        Ponto.Z = static_cast<float>(Local.Z);
        Pontos.push_back(Ponto);
    }
    CaminhoDaFase.Definir(Pontos);
    if (!CaminhoDaFase.TemCaminho())
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: o Caminho tem comprimento zero; fica a reta."), *GetName());
        return;
    }
    // O eixo 0 é o primeiro ponto: longe do diretor, as ondas e os trechos da câmera andam junto, sem aviso.
    if (FVector2D(Pontos.front().X, Pontos.front().Y).Size() > 50.f)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: o primeiro ponto do Caminho está a %.0f cm do diretor; o começo da fase vai com ele."),
            *GetName(), FVector2D(Pontos.front().X, Pontos.front().Y).Size());
    }
    if (Caminho->IsClosedLoop())
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: o Caminho está fechado em laço; a volta ao começo conta como parte da fase."), *GetName());
    }
    std::vector<float> Trancas;
    for (const FOnda& Onda : Ondas)
    {
        Trancas.push_back(Onda.Distancia);
    }
    for (const FProblemaDoCaminho& Problema : ConferirCaminho(CaminhoDaFase, Comprimento, Trancas,
                                                                  FMath::Max(MeiaLarguraDoCaminho, ProfundidadeDaArena * 0.5f)))
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: caminho em %.0f cm: %s (%.0f)."), *GetName(), Problema.Eixo,
            UTF8_TO_TCHAR(DescreverProblemaDoCaminho(Problema.Tipo)), Problema.Valor);
    }
    UE_LOG(LogPunhos, Log, TEXT("%s: caminho com curva, %.0f cm em %d pontos."), *GetName(), CaminhoDaFase.Comprimento(),
        static_cast<int32>(CaminhoDaFase.GetPontos().size()));
}

float APDSDiretorDaFase::NoEixo(const FVector& Lugar) const
{
    if (CaminhoDaFase.TemCaminho())
    {
        const FVector Local = EspacoDoCaminho().InverseTransformPosition(Lugar);
        return CaminhoDaFase.Projetar({static_cast<float>(Local.X), static_cast<float>(Local.Y), static_cast<float>(Local.Z)}).Eixo;
    }
    return static_cast<float>(FVector::DotProduct(Lugar - GetActorLocation(), GetActorForwardVector().GetSafeNormal2D()));
}

float APDSDiretorDaFase::NoLado(const FVector& Lugar) const
{
    if (CaminhoDaFase.TemCaminho())
    {
        const FVector Local = EspacoDoCaminho().InverseTransformPosition(Lugar);
        return CaminhoDaFase.Projetar({static_cast<float>(Local.X), static_cast<float>(Local.Y), static_cast<float>(Local.Z)}).Lado;
    }
    return static_cast<float>(FVector::DotProduct(Lugar - GetActorLocation(), GetActorRightVector().GetSafeNormal2D()));
}

float APDSDiretorDaFase::RumoNoEixo(float Eixo) const
{
    const float DaSeta = static_cast<float>(GetActorRotation().Yaw);
    return CaminhoDaFase.TemCaminho() ? DaSeta + CaminhoDaFase.Rumo(Eixo) : DaSeta;
}

FVector APDSDiretorDaFase::NoMundo(float Eixo, float Lado) const
{
    if (CaminhoDaFase.TemCaminho())
    {
        const PDS::Regras::FPonto3 Ponto = CaminhoDaFase.Ponto(Eixo, Lado);
        return EspacoDoCaminho().TransformPosition(FVector(Ponto.X, Ponto.Y, Ponto.Z));
    }
    return GetActorLocation() + GetActorForwardVector().GetSafeNormal2D() * Eixo + GetActorRightVector().GetSafeNormal2D() * Lado;
}

FVector APDSDiretorDaFase::NoChao(const FVector& Ponto, float Acima, float BuscaAcima) const
{
    FHitResult Chao;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSChaoDoDiretor), false, this);
    const FVector Inicio = Ponto + FVector(0.f, 0.f, BuscaAcima);
    // Pelo tipo do objeto, não pelo canal: a cápsula ou o corpo de um lutador embaixo não é chão.
    if (GetWorld()->LineTraceSingleByObjectType(Chao, Inicio, Inicio - FVector(0.f, 0.f, BuscaAcima + 1500.f),
        FCollisionObjectQueryParams(ECC_WorldStatic), Parametros))
    {
        return FVector(Ponto.X, Ponto.Y, Chao.ImpactPoint.Z + Acima);
    }
    return Ponto + FVector(0.f, 0.f, Acima);
}

float APDSDiretorDaFase::DentroDoMapa(float NaFase) const
{
    if (Comprimento <= 0.f)
    {
        return NaFase;
    }
    const float Margem = FMath::Min(MargemDoMapa, Comprimento * 0.5f);
    if (NaFase < Margem || NaFase > Comprimento - Margem)
    {
        NaFase = 2.f * Estado.CentroDaArena - NaFase;
    }
    return FMath::Clamp(NaFase, Margem, Comprimento - Margem);
}

float APDSDiretorDaFase::EixoParaVoltar(const APDSLutador* Jogador, bool bOndeCaiu) const
{
    std::vector<FNoChao> Vivos;
    for (const TPair<TWeakObjectPtr<APDSLutador>, FPDSRegistroDoJogador>& Par : Registros)
    {
        const APDSLutador* Outro = Par.Key.Get();
        if (Outro && Outro != Jogador && Outro->Combate && Outro->Combate->EstaVivo())
        {
            FNoChao Ponto;
            Ponto.Eixo = NoEixo(Outro->GetActorLocation());
            Vivos.push_back(Ponto);
        }
    }
    if (!Vivos.empty())
    {
        return EixoDeEntrada(Vivos, Estado, Comprimento);
    }
    // Ninguém de pé: onde ele caiu (ou onde a câmera olha), dentro da arena, longe das bordas.
    float Minimo = 0.f, Maximo = 0.f;
    LimitesDoJogador(Estado, Comprimento, Minimo, Maximo);
    const float Onde = NoEixo(bOndeCaiu && Jogador ? Jogador->GetActorLocation() : GetOlharDaCamera());
    return FMath::Clamp(Onde, FMath::Min(Minimo + 200.f, Maximo), FMath::Max(Maximo - 200.f, Minimo));
}

void APDSDiretorDaFase::TrazerDeVolta(APDSLutador* Jogador)
{
    if (!Jogador || !Jogador->Combate)
    {
        return;
    }
    if (UCharacterMovementComponent* Movimento = Jogador->GetCharacterMovement())
    {
        Movimento->StopMovementImmediately();
    }
    const float Onde = EixoParaVoltar(Jogador, false);
    Jogador->TeleportTo(NoChao(NoMundo(Onde, 0.f), AlturaDeNascimento, AlturaDaBuscaDoChao), Jogador->GetActorRotation());
    Jogador->Combate->FicarIntocavel(IntocavelAoEntrar);
}

FVector APDSDiretorDaFase::GetOlharDaCamera() const
{
    FVector Olhar = NoMundo(Enquadramento.Eixo, Enquadramento.Lado);
    Olhar.Z = GetChaoDoGrupo() + AlturaDoOlhar;
    return Olhar;
}

bool APDSDiretorDaFase::GiroDoTrilho(const UObject* Contexto, float& Yaw)
{
    const UWorld* Mundo = Contexto ? Contexto->GetWorld() : nullptr;
    if (!Mundo)
    {
        return false;
    }
    if (APDSDiretorDaFase* It = APDSDiretorDaFase::Acordado(Mundo))
    {
        if (It->bCameraDoGrupo && It->Camera)
        {
            // O mesmo giro do MoverCamera, antes da volta do chefe e do foco.
            Yaw = It->RumoNoEixo(It->Enquadramento.Eixo) - 90.f + It->Enquadramento.Giro;
            return true;
        }
    }
    return false;
}

FVector APDSDiretorDaFase::DentroDaArena(const UObject* Contexto, const FVector& Ponto)
{
    const UWorld* Mundo = Contexto ? Contexto->GetWorld() : nullptr;
    if (!Mundo)
    {
        return Ponto;
    }
    if (APDSDiretorDaFase* It = APDSDiretorDaFase::Acordado(Mundo))
    {
        if (It->EstaTrancada())
        {
            const float Eixo = It->NoEixo(Ponto);
            const float Dentro = EixoNaArena(It->Estado, Eixo);
            if (!FMath::IsNearlyEqual(Eixo, Dentro))
            {
                const FVector Trazido = It->NoMundo(Dentro, It->NoLado(Ponto));
                return FVector(Trazido.X, Trazido.Y, Ponto.Z);
            }
        }
    }
    return Ponto;
}

float APDSDiretorDaFase::GetChaoDoOlhar() const
{
    // O chão de verdade embaixo do ponto olhado (o cenário pode subir e descer); sem nada, a altura do diretor.
    const FVector Olhar = GetOlharDaCamera();
    FHitResult Chao;
    FCollisionObjectQueryParams Objetos(ECC_WorldStatic);
    if (GetWorld()->LineTraceSingleByObjectType(Chao, Olhar, Olhar - FVector(0.f, 0.f, 2000.f), Objetos))
    {
        return static_cast<float>(Chao.ImpactPoint.Z);
    }
    return static_cast<float>(NoMundo(Enquadramento.Eixo, 0.f).Z);
}

namespace
{
constexpr float RaioDoCercado = 350.f;     // cm
} // namespace

bool APDSDiretorDaFase::EstaComALutaParada() const
{
    return bNoSantuario || bNoResultado || bSaindoDaFase || Continuar.Aberto || (bNaHistoria && bHistoriaParaALuta);
}

void APDSDiretorDaFase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    TempoNaFase += DeltaSeconds;
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Instancia)
    {
        // As dicas só correm com a luta: numa cena que para a luta, no resultado, no santuário e no CONTINUAR?, a da
        // tela some e nenhuma aparece por cima (nem se gasta sem servir).
        const bool bLutaParada = EstaComALutaParada();
        if (bLutaParada && !bLutaParadaAntes)
        {
            Instancia->EsconderDicas();
        }
        bLutaParadaAntes = bLutaParada;
        if (!bLutaParada)
        {
            Instancia->PassarTempoDasDicas(DeltaSeconds);
        }
        // O tempo real: a câmera lenta da esquiva e da finalização não tira tempo da conta. A sala de treino conta
        // de propósito: é tempo jogado, como o do menu não é.
        Instancia->SomarTempoJogado(GetWorld()->DeltaRealTimeSeconds);
    }
    if (!bTabelasOk)
    {
        return;
    }
    if (!bComecoTocado)
    {
        bComecoTocado = true;
        TocarMomento(EMomentoDaCena::Comeco, EDepoisDaHistoria::Nada);
    }
    if (Instancia && !bAvisouComeco && !bNaHistoria && TempoNaFase > 1.5f)
    {
        bAvisouComeco = true;
        Instancia->AvisarDica(TEXT("comecouAFase"));
    }

    TArray<APDSLutador*> Jogadores;
    float Avanco = 0.f, Soma = 0.f;
    int32 Vivos = 0;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        APDSLutador* Jogador = *It;
        Jogadores.Add(Jogador);
        if (Jogador->Combate && Jogador->Combate->EstaVivo())
        {
            const float Onde = NoEixo(Jogador->GetActorLocation());
            Avanco = Vivos == 0 ? Onde : FMath::Max(Avanco, Onde);
            EixoDoUltimo = Vivos == 0 ? Onde : FMath::Min(EixoDoUltimo, Onde);
            Soma += Onde;
            ++Vivos;
        }
    }

    // Quem já está no mapa entra agora, mesmo que a cena do começo segure o resto do quadro: senão, ao fim da cena,
    // todos pareceriam ter chegado no meio da fase (teleporte e intocável).
    bool bAlguemEntrou = false;
    for (APDSLutador* Jogador : Jogadores)
    {
        if (Jogador->Combate && !Registros.Contains(Jogador))
        {
            ComecarJogador(Jogador, Registros.Add(Jogador));
            bAlguemEntrou = true;
        }
    }
    // Quem entra com um chefe já na luta: ele cresce com o grupo, como se tivesse nascido com todos.
    if (bAlguemEntrou)
    {
        CrescerChefesComOGrupo(Jogadores.Num());
    }

    // O relógio da câmera lenta do fim anda sempre, mesmo com uma cena, o resultado ou o santuário por cima (senão o
    // mundo ficaria lento neles).
    if (CameraLenta.Ativa)
    {
        RodarCameraLenta();
    }

    // Santuário: as compras são da interface; aqui só o relógio e a câmera.
    if (bNoSantuario)
    {
        if (AvancarSantuario(TelaDoSantuario, DeltaSeconds))
        {
            FecharSantuario();
        }
        MoverCamera(DeltaSeconds, Jogadores);
        return;
    }
    // Tela de resultado: a luta já acabou; só a câmera anda.
    if (bNoResultado)
    {
        if (AvancarResultado(TelaDeResultado, DeltaSeconds))
        {
            FecharResultado();
        }
        MoverCamera(DeltaSeconds, Jogadores);
        return;
    }
    // Resultado e santuário fechados, a próxima fase abrindo: a luta não volta.
    if (bSaindoDaFase)
    {
        MoverCamera(DeltaSeconds, Jogadores);
        return;
    }
    // Cena da história: a que para a luta só deixa a câmera andar.
    if (bNaHistoria)
    {
        RodarHistoria(DeltaSeconds, Jogadores);
        if (bNaHistoria && bHistoriaParaALuta)
        {
            // A cena com câmera própria manda na vista: a do diretor só volta quando a história acaba.
            if (!bCenaComCameraPropria)
            {
                MoverCamera(DeltaSeconds, Jogadores);
            }
            return;
        }
    }

    // A câmera lenta do chefe segura a fase: o resultado e a cena esperam a volta da câmera acabar. Os monges
    // continuam presos à arena e ao grupo (sem a lenta nas Opções, 2,4 s em ritmo normal: saíam dela e voltavam
    // num tranco).
    if (CameraLenta.Ativa && CameraLenta.Tipo == ECameraLenta::Chefe)
    {
        SegurarNaArena(Jogadores);
        MoverCamera(DeltaSeconds, Jogadores);
        return;
    }

    // O relógio das medalhas: só com alguém de pé e a luta correndo (a pausa nem chama o Tick).
    if (Vivos > 0 && !bRelogioParado)
    {
        TempoDeLuta += DeltaSeconds;
    }

    bool bNotaram = false;
    if (Vivos > 0 && !bSobrevivencia)
    {
        AvancoDoGrupo = Avanco;
        // atalho: quem entra na partida depois de um grupo já posto no lugar não soma mais um nele; a luta seguinte soma.
        for (int32 Luta = QuemPorNoLugar(Estado, Ondas, Avanco); Luta >= 0; Luta = QuemPorNoLugar(Estado, Ondas, Avanco))
        {
            PorNoLugar(Luta, Jogadores.Num());
        }
        bNotaram = CuidarDosQueJaEstavamAli(Jogadores);
        RodarConversa(DeltaSeconds);
    }
    CuidarDasBarreiras(DeltaSeconds);

    int32 InimigosVivos = 0;
    TArray<FVector, TInlineAllocator<16>> OndeEstaoOsInimigos;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        // Os de mais adiante, que nem viram o grupo, não são desta luta.
        if (It->EstaDistraido() && It->OndaDele > Estado.Onda)
        {
            continue;
        }
        // Quem está sendo finalizado ainda conta: a arena só abre (e a câmera lenta do último só vem) quando ele morre
        // no roteiro, não no começo da finalização.
        if (It->Combate && (It->Combate->EstaVivo() || It->Combate->EstaSendoFinalizado()))
        {
            ++InimigosVivos;
            OndeEstaoOsInimigos.Add(It->GetActorLocation());
        }
    }
    // Três inimigos ou mais em volta de um monge: a dica do golpe para todos os lados. Só quando o cerco começa (a
    // cada quadro, a dica voltava para a fila assim que sumia e gastava as vezes dela no mesmo cerco).
    int32 Cercado = -1;
    if (Instancia && InimigosVivos >= 3)
    {
        for (const APDSLutador* Jogador : Jogadores)
        {
            int32 EmVolta = 0;
            for (const FVector& Onde : OndeEstaoOsInimigos)
            {
                EmVolta += FVector::Dist2D(Onde, Jogador->GetActorLocation()) <= RaioDoCercado ? 1 : 0;
            }
            if (EmVolta >= 3)
            {
                Cercado = IndiceDoJogador(Jogador);
                break;
            }
        }
    }
    if (Cercado >= 0 && !bAlguemCercado)
    {
        Instancia->AvisarDica(TEXT("cercado"), Cercado);
    }
    bAlguemCercado = Cercado >= 0;

    if (Vivos > 0 && bSobrevivencia && bDesafioDosQuatro)
    {
        RodarDesafioDosQuatro(DeltaSeconds, InimigosVivos, Jogadores);
    }
    else if (Vivos > 0 && bSobrevivencia)
    {
        RodarSobrevivencia(DeltaSeconds, InimigosVivos, Jogadores.Num());
    }
    else if (Vivos > 0)
    {
        JogadoresNaOnda = Jogadores.Num();
        // Quem desistiu e sumiu não ganha a câmera lenta do último: ninguém caiu.
        const bool bCaiuAgora = !Estado.Solta || GetWorld()->GetTimeSeconds() - HoraDaUltimaMorte < 0.5;
        if (!bLimpouOQuePassou && !bPassagem && Estado.Onda >= 1)
        {
            LimparOQuePassou();
        }
        const float AteOnde = bPassagem ? AvancoNaPassagem(EixoDoUltimo, InimigosVivos) : Avanco;
        switch (AvancarFase(Estado, Ondas, Comprimento, AteOnde, Soma / Vivos, InimigosVivos, bNotaram))
        {
        case EEventoDaFase::Notaram:
            // Quem estava combinando a viagem das pedras parou de falar: a conversa que se ouvia escondido acaba.
            for (size_t i = static_cast<size_t>(FMath::Max(0, Conversa.Atual)); i < Conversa.Falas.size(); ++i)
            {
                if (Conversa.Falas[i].Quem == "cla")
                {
                    Conversa = FTocadorDeCena();
                    break;
                }
            }
            AoOndaComecar.Broadcast(Estado.Onda + 1, static_cast<int32>(Ondas.size()));
            break;
        case EEventoDaFase::OndaComecou:
            // A onda do chefe abre com a cena dele; os inimigos entram quando ela acaba.
            if (Ondas[static_cast<size_t>(Estado.Onda)].Chefe.empty() || !TocarMomento(EMomentoDaCena::Chefe, EDepoisDaHistoria::ComecarOnda))
            {
                SoltarOnda();
            }
            break;
        case EEventoDaFase::OndaVencida:
            AoOndaVencida.Broadcast(Estado.Onda, static_cast<int32>(Ondas.size()));
            if (bCaiuAgora)
            {
                LentaDoUltimoDaArena();
            }
            break;
        case EEventoDaFase::CaminhoLivre:
            AoOndaVencida.Broadcast(Estado.Onda, static_cast<int32>(Ondas.size()));
            AoCaminhoLivre.Broadcast();
            LentaDoUltimoDaArena();
            if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
            {
                Luta->AnunciarFixo(EPDSAnuncio::CaminhoLivre, nullptr);
            }
            break;
        case EEventoDaFase::FaseConcluida:
            if (bPassagem)
            {
                if (APDSDiretorDaFase* DaFase = QuemEspera(this, Fase, true))
                {
                    PassarPara(*DaFase);
                    return;
                }
                // O mapa ainda não está à vista (o portão só abre com ele): tenta de novo no quadro seguinte. Se não vier, a fase abre
                // do jeito de sempre: nunca a partida presa.
                const double Agora = GetWorld()->GetRealTimeSeconds();
                ComecouAEsperarOLugar = ComecouAEsperarOLugar < 0.0 ? Agora : ComecouAEsperarOLugar;
                if (Agora - ComecouAEsperarOLugar >= EsperaDoLugarSeguinte && Instancia && Instancia->AbrirFase(Fase))
                {
                    UE_LOG(LogPunhos, Error, TEXT("%s: a fase %d não entrou no mundo; abrindo o mapa dela."), *GetName(), Fase);
                    return;
                }
                Estado.Concluida = false;
                break;
            }
            // Antes do ConcluirFase, que já abre a cena do fim (ou o resultado): o "FASE CONCLUÍDA" vem primeiro.
            AoFaseConcluida.Broadcast();
            if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
            {
                Luta->Clarear(EPDSClarao::FaseConcluida);
            }
            ConcluirFase(Jogadores);
            break;
        case EEventoDaFase::Nada:
            break;
        }
        // A câmera lenta do chefe já passou e ainda há outros inimigos na arena: o último deles terá a sua. O chefe
        // vencido que ainda faz a cena ou foge não conta (a câmera lenta dele saiu no golpe, não sai outra na fuga).
        const bool bChefeAindaAli = ChefeQueCaiu.IsValid() && ChefeQueCaiu->Combate && ChefeQueCaiu->Combate->EstaVivo();
        if (bChefeCaiuNaArena && !CameraLenta.Ativa && InimigosVivos > (bChefeAindaAli ? 1 : 0))
        {
            bChefeCaiuNaArena = false;
        }
    }

    SegurarNaArena(Jogadores);
    CuidarDosJogadores(DeltaSeconds, Jogadores);
    MoverCamera(DeltaSeconds, Jogadores);

    if (bMostrarArena)
    {
        Desenhar();
    }
}

bool APDSDiretorDaFase::EstaNaCorrida() const
{
    return NaCorrida(Estado, Ondas, AvancoDoGrupo);
}

APDSInimigo* APDSDiretorDaFase::GetChefeMenor() const
{
    APDSInimigo* Dele = ChefeMenor.Get();
    return Dele && Dele->Combate && Dele->Combate->EstaVivo() ? Dele : nullptr;
}

void APDSDiretorDaFase::PorNoLugar(int32 Indice, int32 Jogadores)
{
    const FOnda& Onda = Ondas[static_cast<size_t>(Indice)];
    const std::vector<std::string> Quem = QuemNasce(Onda, Jogadores);
    if (Onda.Lugares.empty())
    {
        UE_LOG(LogPunhos, Error, TEXT("Ondas: a luta %d da fase %d não diz os Lugares."), Indice + 1, Fase);
        return;
    }
    // O meio de quem está ali com um jogador só: a carcaça, a fogueira.
    const size_t NoMeio = std::min(Onda.Lugares.size(), QuemNasce(Onda, 1).size());
    float MeioEixo = 0.f, MeioLado = 0.f;
    for (size_t i = 0; i < NoMeio; ++i)
    {
        MeioEixo += Onda.Lugares[i].Eixo / static_cast<float>(NoMeio);
        MeioLado += Onda.Lugares[i].Lado / static_cast<float>(NoMeio);
    }
    // Quem vai avisar olha para o lado de onde o grupo vem.
    const FVector Centro = NoMundo(Onda.Distancia + MeioEixo - (Onda.Tipo == ETipoDeLuta::Fuga ? 200.f : 0.f), MeioLado);
    for (size_t i = 0; i < Quem.size(); ++i)
    {
        const FLugarDaLuta& Lugar = Onda.Lugares[i % Onda.Lugares.size()];
        APDSInimigo* Novo = FazerNascer(UTF8_TO_TCHAR(Quem[i].c_str()), Onda.Distancia + Lugar.Eixo, Lugar.Lado, 1.f, nullptr, false);
        if (Novo)
        {
            Novo->OndaDele = Indice;
            Novo->bNoPosto = Onda.Tipo == ETipoDeLuta::Passagem && Novo->AtiraDeLonge();
            // Quem vai avisar fica parado olhando para cá: na ronda, de lado, ele não veria o grupo chegar.
            Novo->Ocupar(Onda.Tipo == ETipoDeLuta::Fuga ? NAME_None : FName(UTF8_TO_TCHAR(Onda.Fazendo.c_str())), Centro);
        }
    }
}

APDSDiretorDaFase* APDSDiretorDaFase::Acordado(const UObject* Contexto)
{
    const UWorld* Mundo = Contexto ? Contexto->GetWorld() : nullptr;
    if (!Mundo)
    {
        return nullptr;
    }
    for (TActorIterator<APDSDiretorDaFase> It(Mundo); It; ++It)
    {
        if (!It->bDormindo)
        {
            return *It;
        }
    }
    return nullptr;
}

bool APDSDiretorDaFase::EhDaFuga(const APDSInimigo* Inimigo) const
{
    return Inimigo && Inimigo->OndaDele >= 0 && Inimigo->OndaDele < static_cast<int32>(Ondas.size())
        && Ondas[static_cast<size_t>(Inimigo->OndaDele)].Tipo == ETipoDeLuta::Fuga;
}

bool APDSDiretorDaFase::CuidarDosQueJaEstavamAli(const TArray<APDSLutador*>& Jogadores)
{
    // Quais lutas já têm alguém que viu o grupo (o que caiu sem ver também conta: os outros viram).
    std::vector<bool> Viram(Ondas.size(), false);
    TArray<APDSInimigo*> Longe;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        if (!It->Combate)
        {
            continue;
        }
        const bool bVivo = It->Combate->EstaVivo();
        // Numa arena trancada, só a luta dela: os do acampamento não entram na do Bruto.
        const bool bOutraArena = Estado.Travado && It->OndaDele > Estado.Onda;
        if (bVivo && It->EstaDistraido() && !bOutraArena)
        {
            for (const APDSLutador* Jogador : Jogadores)
            {
                if (!Jogador->Combate || !Jogador->Combate->EstaVivo())
                {
                    continue;
                }
                const FVector Ate = Jogador->GetActorLocation() - It->GetActorLocation();
                if (NotaOMonge(static_cast<float>(Ate.Size2D()), static_cast<float>(It->GetActorForwardVector() | Ate.GetSafeNormal2D())))
                {
                    It->Notar(0.f);
                    break;
                }
            }
        }
        if (It->OndaDele >= 0 && It->OndaDele < static_cast<int32>(Viram.size()) && (!bVivo || !It->EstaDistraido()))
        {
            Viram[static_cast<size_t>(It->OndaDele)] = true;
        }
        if (bVivo && !It->EstaDistraido() && EhDaFuga(*It))
        {
            const float EixoDele = NoEixo(It->GetActorLocation());
            if (Estado.Travado)
            {
                It->PararDeFugir();     // alcançado pela luta que ele ia avisar: briga nela
            }
            else if (FugiuDeVez(EixoDele, AvancoDoGrupo))
            {
                Longe.Add(*It);
                continue;
            }
            else
            {
                It->FugirPara(NoMundo(FMath::Min(EixoDele + 600.f, Comprimento), NoLado(It->GetActorLocation())));
            }
        }
        if (bVivo && !It->Combate->EhChefe() && !It->EhChefeMenor() && It->Combate->GetEstado() == EPDSEstado::Livre
            && bFaseViva && DesisteDoGrupo(NoEixo(It->GetActorLocation()), EixoDoUltimo))
        {
            Longe.Add(*It);
        }
    }
    for (APDSInimigo* Quem : Longe)
    {
        Quem->Destroy();
    }
    int32 Vizinho = 0;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        // A arena que trancou com alguém ainda distraído de uma luta que ficou para trás: ele acorda.
        const bool bFicouParaTras = Estado.Travado && It->OndaDele <= Estado.Onda;
        if (It->EstaDistraido() && It->OndaDele >= 0 && (bFicouParaTras || Viram[static_cast<size_t>(It->OndaDele)]))
        {
            It->Notar(DemoraDoAviso * static_cast<float>(++Vizinho));
        }
        if (Estado.Travado)
        {
            It->bNoPosto = false;
        }
    }
    return Estado.Onda < static_cast<int32>(Viram.size()) && Viram[static_cast<size_t>(Estado.Onda)];
}

void APDSDiretorDaFase::PorBarreiras()
{
    TempoTrancada = 0.f;
    if (!ClasseDaBarreira || Ondas[static_cast<size_t>(Estado.Onda)].Barreira.empty())
    {
        return;
    }
    const float Meia = LarguraDaArena * 0.5f;
    for (const float Eixo : { Estado.CentroDaArena - Meia, Estado.CentroDaArena + Meia })
    {
        // Nas pontas da fase, o lugar já é fechado.
        if (Eixo > MargemDoMapa && Eixo < Comprimento - MargemDoMapa)
        {
            Barreiras.Add(GetWorld()->SpawnActor<APDSBarreira>(ClasseDaBarreira, NoChao(NoMundo(Eixo, 0.f), 0.f, AlturaDaBuscaDoChao),
                FRotator(0.f, RumoNoEixo(Eixo), 0.f)));
        }
    }
}

void APDSDiretorDaFase::CuidarDasBarreiras(float DeltaSeconds)
{
    if (Barreiras.IsEmpty())
    {
        return;
    }
    if (!Estado.Travado)
    {
        for (const TWeakObjectPtr<APDSBarreira>& Barreira : Barreiras)
        {
            if (Barreira.IsValid())
            {
                Barreira->Descer();
            }
        }
        Barreiras.Reset();
        return;
    }
    // Fecha atrás do clã, quando todos entraram; se alguém demora, fecha assim mesmo.
    constexpr float EsperaMaxima = 4.f;
    TempoTrancada += DeltaSeconds;
    bool bTodosDentro = TempoTrancada > 0.5f;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It && bTodosDentro; ++It)
    {
        bTodosDentro = !It->Combate || !It->Combate->EstaVivo() || It->OndaDele > Estado.Onda
            || FMath::Abs(NoEixo(It->GetActorLocation()) - Estado.CentroDaArena) < LarguraDaArena * 0.5f - 40.f;
    }
    if (bTodosDentro || TempoTrancada > EsperaMaxima)
    {
        for (const TWeakObjectPtr<APDSBarreira>& Barreira : Barreiras)
        {
            if (Barreira.IsValid())
            {
                Barreira->Subir();
            }
        }
        // Quem ainda vinha entrando não fica do outro lado. Sem varrer: um monge encostado na porta o pararia lá fora.
        constexpr float VelocidadeParaDentro = 700.f;
        for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
        {
            if (It->Combate && It->Combate->EstaVivo() && It->OndaDele <= Estado.Onda)
            {
                const float Eixo = NoEixo(It->GetActorLocation());
                LevarNoEixo(**It, Eixo, EixoComPortaFechada(Estado, Eixo, VelocidadeParaDentro * DeltaSeconds), false);
            }
        }
    }
}

void APDSDiretorDaFase::DerrubarPecas(EPDSQuandoCai Quando)
{
    for (TActorIterator<APDSPecaQueCai> It(GetWorld()); It; ++It)
    {
        if (It->Quando == Quando)
        {
            It->Cair();
        }
    }
}

void APDSDiretorDaFase::RodarConversa(float DeltaSeconds)
{
    if (!bTocarCenas || bNaHistoria || !AoFala.IsBound())
    {
        return;
    }
    // Numa arena trancada ninguém puxa conversa nova: a do acampamento começa quando a do Bruto abre.
    const std::string Daqui = Estado.Travado ? std::string() : ConversaDaqui(CenasDaHistoria, Fase, AvancoDoGrupo, ConversasOuvidas);
    if (!Daqui.empty())
    {
        ConversasOuvidas.push_back(Daqui);
        Conversa = ComecarCenaDaHistoria(Falas, Daqui);
    }
    if (Conversa.Falas.empty() || Conversa.Acabou)
    {
        return;
    }
    for (const FEventoDaHistoria& Evento : AvancarCenaDaHistoria(Conversa, DeltaSeconds, false))
    {
        if (Evento.Tipo == EEventoDaHistoria::Fala)
        {
            const FFala& Fala = Conversa.Falas[static_cast<size_t>(Evento.Fala)];
            AoFala.Broadcast(FName(UTF8_TO_TCHAR(Fala.Quem.c_str())), FText::FromString(UTF8_TO_TCHAR(Fala.Texto.c_str())), DuracaoDaFala(Fala));
        }
    }
}

void APDSDiretorDaFase::ComecarOnda()
{
    const FOnda& Onda = Ondas[static_cast<size_t>(Estado.Onda)];
    if (Estado.Travado)
    {
        PorBarreiras();
    }
    UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    const float Meia = LarguraDaArena * 0.5f;
    // Entram pelos dois lados, alternando, começando por um lado sorteado (como no protótipo).
    float Lado = (Luta && Luta->GetAleatorio().Chance(0.5f)) ? 1.f : -1.f;
    // Conta o grupo agora: a cena do chefe pode ter deixado alguém entrar depois de a onda começar.
    int32 NaOnda = 0;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        ++NaOnda;
    }
    JogadoresNaOnda = FMath::Max(1, NaOnda);
    // Quem ia avisar e ainda está aqui também não trouxe ninguém.
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        if (EhDaFuga(*It) && It->Combate && It->Combate->EstaVivo())
        {
            Calado = TCHAR_TO_UTF8(*It->IdDoLutador.ToString());
        }
    }
    const std::vector<std::string> Quem = SemQuemFoiCalado(QuemNasce(Onda, JogadoresNaOnda), Calado);
    Calado.clear();
    // Algumas viram elite (nunca o chefe, no máximo duas por onda).
    std::vector<std::string> DeElite(Quem.size());
    if (Luta)
    {
        const float ChanceDaOnda = ChanceDeEliteNoMestre(ChanceDeElite(Fase, Estado.Onda, DificuldadeEmNumero()), UPDSInstanciaDoJogo::MestreNestaFase(this));
        DeElite = SortearElites(Elites, Quem.size(), Fase, Fase > 0 ? ChanceDeEliteComEnsaio(ChanceDaOnda) : ChanceDaOnda, Luta->GetAleatorio());
    }
    for (size_t i = 0; i < Quem.size(); ++i)
    {
        const float Extra = Luta ? Luta->GetAleatorio().Entre(0.f, 200.f) : 0.f;
        const float AoLado = Luta ? Luta->GetAleatorio().Entre(-0.5f, 0.5f) * ProfundidadeDaArena : 0.f;
        if (Onda.Tipo == ETipoDeLuta::Emboscada)
        {
            // Saltam do alto do bambu, em volta do grupo.
            FazerNascer(UTF8_TO_TCHAR(Quem[i].c_str()), AvancoDoGrupo + Lado * (330.f + Extra), AoLado * 0.8f, 1.f, AcharElite(Elites, DeElite[i]), i == 0,
                AlturaDaEmboscada + 160.f * static_cast<float>(i));
            Lado = -Lado;
            continue;
        }
        if (Onda.Tipo == ETipoDeLuta::Correndo)
        {
            // Vêm todos de trás, um depois do outro.
            FazerNascer(UTF8_TO_TCHAR(Quem[i].c_str()), Enquadramento.Eixo - Meia - DistanciaDeEntrada - 170.f * static_cast<float>(i), AoLado * 0.8f, 1.f,
                AcharElite(Elites, DeElite[i]), i == 0);
            continue;
        }
        if (Onda.Tipo == ETipoDeLuta::ChefeMenor && i == 0)
        {
            ChefeMenor = FazerNascer(UTF8_TO_TCHAR(Quem[i].c_str()), Estado.CentroDaArena + Meia + DistanciaDeEntrada, 0.f, VidaDoChefeMenor(JogadoresNaOnda),
                nullptr, false, 0.f, FText::FromString(UTF8_TO_TCHAR(Onda.NomeDoChefe.c_str())));
            Lado = -1.f;
            continue;
        }
        FazerNascer(UTF8_TO_TCHAR(Quem[i].c_str()), Estado.CentroDaArena + Lado * (Meia + DistanciaDeEntrada + Extra), AoLado, 1.f,
            AcharElite(Elites, DeElite[i]));
        Lado = -Lado;
    }
    if (!Onda.Chefe.empty())
    {
        DerrubarPecas(EPDSQuandoCai::ChegadaDoChefe);
        // O chefe cresce com o grupo (os comuns já vêm em maior número).
        APDSInimigo* Chefe = FazerNascer(UTF8_TO_TCHAR(Onda.Chefe.c_str()), Estado.CentroDaArena + Meia + DistanciaDeEntrada + 150.f, 0.f,
            MultiplicadorDoChefe(JogadoresNaOnda), nullptr, false);
        JogadoresDosChefes = JogadoresNaOnda;
        if (Chefe)
        {
            Chefe->AoMudarEtapa.AddDynamic(this, &APDSDiretorDaFase::QuandoChefeMudarEtapa);
        }
    }
}

float APDSDiretorDaFase::GetProgressoParaLevantar(APDSLutador* Jogador) const
{
    const FPDSRegistroDoJogador* Registro = Registros.Find(Jogador);
    return Registro ? FracaoDoLevantar(Registro->Levantar) : 0.f;
}

int32 APDSDiretorDaFase::DificuldadeEmNumero() const
{
    switch (UPDSInstanciaDoJogo::DificuldadeAtual(this))
    {
    case EPDSDificuldade::Facil: return 0;
    case EPDSDificuldade::Dificil: return 2;
    default: return 1;
    }
}

void APDSDiretorDaFase::ChamarReforco(FName Tipo, int32 Quantos)
{
    const float Atras = Enquadramento.Eixo - LarguraDaArena * 0.5f - DistanciaDeEntrada;
    for (int32 Indice = 0; Indice < Quantos; ++Indice)
    {
        FazerNascer(Tipo.ToString(), FMath::Max(Atras, MargemDoMapa), 0.f, 1.f, nullptr, Indice == 0);
    }
}

void APDSDiretorDaFase::ChamarAqui(FName Tipo, const FVector& Onde)
{
    FazerNascer(Tipo.ToString(), NoEixo(Onde), NoLado(Onde), 1.f, nullptr, true);
}

void APDSDiretorDaFase::SoltarPremio(const FVector& Onde)
{
    SoltarItemNoChao(EItem::Pergaminho, Onde);
}

APDSInimigo* APDSDiretorDaFase::FazerNascer(const FString& Tipo, float NaFase, float AoLado, float MultiplicadorDeVida, const FElite* Elite,
    bool bLegendar, float Altura, const FText& NomeDeChefeMenor)
{
    UWorld* Mundo = GetWorld();
    const FName Id(*Tipo);
    TSubclassOf<APDSInimigo> Classe = APDSInimigo::StaticClass();
    if (const TSubclassOf<APDSInimigo>* Escolhida = Inimigos.Find(Id))
    {
        if (*Escolhida)
        {
            Classe = *Escolhida;
        }
    }
    else if (const TSubclassOf<APDSInimigo>* DoSombra = Inimigos.Find(FName(TEXT("sombra"))); DoSombra && *DoSombra)
    {
        // Com o corpo do Sombra (as regras e a vida são as do tipo, pela tabela): melhor que um inimigo invisível
        // trancando a arena.
        UE_LOG(LogPunhos, Warning, TEXT("%s: sem Blueprint para '%s' em Inimigos; nasce com o do Sombra."), *GetName(), *Tipo);
        Classe = *DoSombra;
    }
    else
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: sem Blueprint para '%s'; nasce o APDSInimigo puro."), *GetName(), *Tipo);
    }
    // Na onda 1 a arena fica perto do começo: quem nasceria antes dele (dentro da parede, ou no vazio) entra pelo
    // outro lado.
    NaFase = DentroDoMapa(NaFase);
    // Quem já está em campo, visto do ponto de entrada: dois no mesmo lugar, a Unreal punha um na cabeça do outro.
    const FVector Entrada = NoMundo(NaFase, 0.f);
    const FRotator Rumo(0.f, RumoNoEixo(NaFase), 0.f);
    std::vector<FPlano> Ocupados;
    for (TActorIterator<APawn> It(Mundo); It; ++It)
    {
        const UPDSComponenteCombate* Dele = It->FindComponentByClass<UPDSComponenteCombate>();
        if (Dele && Dele->EstaVivo())
        {
            const FVector Rel = Rumo.UnrotateVector(It->GetActorLocation() - Entrada);
            Ocupados.push_back(FPlano{ static_cast<float>(Rel.X), static_cast<float>(Rel.Y) });
        }
    }
    AoLado = LadoLivreNaEntrada(AoLado, Ocupados, ProfundidadeDaArena * 0.5f);
    // O Bruto e os chefes são mais altos que a altura de nascimento: nasciam enterrados, e a Unreal os jogava para cima.
    const float MeiaAltura = Classe->GetDefaultObject<APDSInimigo>()->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
    const FVector Onde = NoChao(NoMundo(NaFase, AoLado), FMath::Max(AlturaDeNascimento, MeiaAltura + 5.f), AlturaDaBuscaDoChao)
        + FVector(0.f, 0.f, Altura);
    // Olhando para dentro da arena (ou para o grupo, na luta que não tranca).
    const float Sentido = NaFase > (Estado.Travado || bSobrevivencia ? Estado.CentroDaArena : Enquadramento.Eixo) ? -1.f : 1.f;
    const FRotator Giro(0.f, RumoNoEixo(NaFase) + (Sentido < 0.f ? 180.f : 0.f), 0.f);
    const FTransform Transformada(Giro, Onde);
    // Adiado para pôr o IdDoLutador antes do BeginPlay (que lê a tabela).
    APDSInimigo* Novo = Mundo->SpawnActorDeferred<APDSInimigo>(Classe, Transformada, nullptr, nullptr,
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
    if (!Novo)
    {
        return nullptr;
    }
    Novo->IdDoLutador = Id;
    Novo->NomeDeChefeMenor = NomeDeChefeMenor;
    Novo->MultiplicadorDeVida = MultiplicadorDeVida;
    if (bComEfeitoDoDia)
    {
        Novo->MultiplicadorDeVida *= EfeitoDoDia.VidaDosInimigos;
        Novo->EscalaDaVelocidade *= EfeitoDoDia.VelocidadeDosInimigos;
        Novo->MultiplicadorDeDanoExtra = EfeitoDoDia.DanoDosInimigos;
        Novo->MultiplicadorDePontos = EfeitoDoDia.Pontos;
    }
    if (Elite)
    {
        Novo->DefinirElite(*Elite);
    }
    UGameplayStatics::FinishSpawningActor(Novo, Transformada);
    // Quem chega de fora da tela é ouvido antes de ser visto.
    if (bLegendar)
    {
        UPDSSubsistemaLuta::LegendarPor(this, TEXT("inimigosChegando"), Novo->GetActorLocation(), true);
    }
    return Novo;
}

void APDSDiretorDaFase::ManterNaArena(APDSLutador* Jogador, const TArray<APDSLutador*>& Jogadores, bool bSoAArena) const
{
    float Minimo = 0.f, Maximo = 0.f;
    LimitesDoJogador(Estado, Comprimento, Minimo, Maximo);
    // Ninguém se afasta do resto do grupo a ponto de sair da câmera.
    std::vector<float> Outros;
    for (const APDSLutador* Outro : Jogadores)
    {
        // O caído sem vidas conta: quem pode levantá-lo não se afasta a ponto de deixá-lo fora da tela.
        if (!bSoAArena && Outro != Jogador && FicaNoQuadro(Outro))
        {
            Outros.push_back(NoEixo(Outro->GetActorLocation()));
        }
    }
    LimitesNoGrupo(Outros, Minimo, Maximo);
    const float Onde = NoEixo(Jogador->GetActorLocation());
    const float Corrigido = FMath::Clamp(Onde, Minimo, Maximo);
    LevarNoEixo(*Jogador, Onde, Corrigido);
}

void APDSDiretorDaFase::LevarNoEixo(AActor& Quem, float De, float Para, bool bVarrer) const
{
    if (FMath::IsNearlyEqual(De, Para))
    {
        return;
    }
    // Ao longo do caminho, no mesmo lado (na curva, a reta da seta tiraria o monge do caminho).
    const float Lado = NoLado(Quem.GetActorLocation());
    // Na subida, o empurrão acompanha a rampa (na horizontal, a varredura pararia nela); na descida, a gravidade.
    FVector Ajuste = NoMundo(Para, Lado) - NoMundo(De, Lado);
    Ajuste.Z = FMath::Max(0.0, Ajuste.Z);
    Quem.SetActorLocation(Quem.GetActorLocation() + Ajuste, bVarrer);
}

void APDSDiretorDaFase::SegurarOsJogados() const
{
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        const EPDSEstado Como = It->Combate ? It->Combate->GetEstado() : EPDSEstado::Livre;
        const float Agora = NoEixo(It->GetActorLocation());
        if (It->EixoAnterior.IsSet() && (Como == EPDSEstado::Atingido || Como == EPDSEstado::Lancado || Como == EPDSEstado::Arremessado))
        {
            LevarNoEixo(**It, Agora, EixoDoJogado(Estado, It->EixoAnterior.GetValue(), Agora));
        }
        It->EixoAnterior = NoEixo(It->GetActorLocation());
    }
}

void APDSDiretorDaFase::CuidarDosJogadores(float DeltaSeconds, const TArray<APDSLutador*>& Jogadores)
{
    std::vector<FSituacaoDoJogador> Situacoes;
    // A pose de levantar o companheiro vale só no quadro em que a ajuda conta (marcada abaixo).
    for (APDSLutador* Jogador : Jogadores)
    {
        if (Jogador && Jogador->Combate)
        {
            Jogador->Combate->DefinirLevantandoCompanheiro(false);
        }
    }
    for (APDSLutador* Jogador : Jogadores)
    {
        UPDSComponenteCombate* Combate = Jogador->Combate;
        if (!Combate)
        {
            continue;
        }
        FPDSRegistroDoJogador* Achado = Registros.Find(Jogador);
        if (!Achado)
        {
            Achado = &Registros.Add(Jogador);
            ComecarJogador(Jogador, *Achado);
        }
        FPDSRegistroDoJogador& Registro = *Achado;
        FSituacaoDoJogador Situacao;
        Situacao.Vivo = Combate->EstaVivo();
        if (!Situacao.Vivo)
        {
            if (!Registro.bMorteContada)
            {
                Registro.bMorteContada = true;
                Registro.bDicaDoCaidoDada = false;
                Registro.TempoMorto = 0.f;
                Registro.Vidas = FMath::Max(0, Registro.Vidas - 1);
                ++Combate->Ficha.Quedas;
                // Caiu sem vidas com companheiros na luta: ele precisa ser levantado.
                if (Registro.Vidas == 0 && TemOutroDePe(Jogador, Jogadores))
                {
                    UPDSSubsistemaLuta::LegendarPor(this, TEXT("companheiroCaido"), Jogador->GetActorLocation());
                }
                UPDSInstanciaDoJogo::ContarQuedaPor(this);
                // Três quedas na fase sem o Aprendiz: a dica lembra que a pausa o liga (uma vez por fase). Fora da sala de
                // treino (as quedas lá não contam). No teclado dividido, o jogador do WASD não tem pausa própria (o Esc é
                // do jogador 1): a dica o levaria a ligar o Aprendiz do outro.
                const int32 QuemCaiu = IndiceDoJogador(Jogador);
                const UPDSInstanciaDoJogo* DaDica = UPDSInstanciaDoJogo::Obter(this);
                const bool bNoWasd = DaDica && DaDica->TecladoDividido() && QuemCaiu == 1;
                if (Fase > 0 && !bNoWasd && QuemCaiu >= 0 && QuemCaiu < 8
                    && PDS::Regras::ContarQuedaParaAjuda(OfertaDoAprendiz, QuemCaiu, Combate->EhAprendiz()))
                {
                    DicaDasQuedasPendente |= static_cast<uint8>(1u << QuemCaiu);
                }
            }
            Registro.TempoMorto += DeltaSeconds;
            if (DepoisDaMorte(Registro.TempoMorto, Registro.Vidas) == EDepoisDaMorte::Renascer)
            {
                // Volta perto de quem está de pé (o grupo andou enquanto ele estava caído); sozinho, onde caiu, dentro
                // da arena. No centro da largura do chão.
                const float Onde = EixoParaVoltar(Jogador, true);
                Jogador->TeleportTo(NoChao(NoMundo(Onde, 0.f), AlturaDeNascimento, AlturaDaBuscaDoChao), Jogador->GetActorRotation());
                Combate->Renascer();
                Registro.bMorteContada = false;
                Situacao.Vivo = true;
                AoJogadorRenascer.Broadcast(Jogador);
            }
            else if (DepoisDaMorte(Registro.TempoMorto, Registro.Vidas) == EDepoisDaMorte::Fora)
            {
                // Uma vez por queda (a cada quadro, a dica voltava à fila assim que sumia e se gastava no mesmo caído).
                // Só com alguém de pé para levantá-lo: com todos caídos vem o "Continuar?", e a dica ficava na fila
                // para depois dele.
                if (!Registro.bDicaDoCaidoDada && TemOutroDePe(Jogador, Jogadores))
                {
                    Registro.bDicaDoCaidoDada = true;
                    UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("companheiroCaido"));
                }
                // Sem vidas: os companheiros vivos ao lado, segurando o agarrar, o levantam.
                int32 Ajudando = 0;
                TArray<UPDSComponenteCombate*, TInlineAllocator<4>> QuemAjuda;
                for (APDSLutador* Outro : Jogadores)
                {
                    UPDSComponenteCombate* OutroCombate = Outro ? Outro->Combate.Get() : nullptr;
                    // Só ajuda quem está livre (sem golpear, defender, apanhar nem segurar alguém): segurar o agarrar
                    // não levanta ninguém no meio de um combo.
                    if (Outro != Jogador && OutroCombate && OutroCombate->GetEstado() == EPDSEstado::Livre
                        && OutroCombate->EstaSegurandoAgarrar()
                        && FVector::Dist2D(Outro->GetActorLocation(), Jogador->GetActorLocation()) <= DistanciaParaLevantar)
                    {
                        ++Ajudando;
                        QuemAjuda.Add(OutroCombate);
                        OutroCombate->DefinirLevantandoCompanheiro(true);
                    }
                }
                if (AvancarLevantar(Registro.Levantar, Ajudando, DeltaSeconds))
                {
                    Combate->Renascer();
                    Combate->DefinirVida(Combate->VidaMaxima * VidaAoLevantar);
                    Registro.bMorteContada = false;
                    Situacao.Vivo = true;
                    AoJogadorLevantado.Broadcast(Jogador);
                    for (UPDSComponenteCombate* Ajudou : QuemAjuda)
                    {
                        ++Ajudou->Ficha.Levantou;
                    }
                    UPDSInstanciaDoJogo::MedirPor(this, TEXT("levantou"));
                }
            }
        }
        Situacao.Vidas = Registro.Vidas;
        Situacoes.push_back(Situacao);
    }
    // Dois monges vivos de chi cheio: é a hora do Golpe Conjunto.
    int32 DeChiCheio = 0;
    for (const APDSLutador* Jogador : Jogadores)
    {
        const UPDSComponenteCombate* Combate = Jogador->Combate;
        DeChiCheio += (Combate && Combate->EstaVivo() && Combate->GetChi() >= ChiMaximo) ? 1 : 0;
    }
    // Quando o segundo enche (não a cada quadro: com a proteção do chefe o chi volta a cada 3 s e a dica se gastava).
    if (DeChiCheio >= 2 && !bDoisDeChiCheio)
    {
        UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("doisChiCheio"));
    }
    bDoisDeChiCheio = DeChiCheio >= 2;

    if (!bFimDeJogo && FimDeJogo(Situacoes))
    {
        // bFimDeJogo já fica ligado com a tela aberta: a luta não acaba duas vezes.
        bFimDeJogo = true;
        // Sem tela ligada (antes do PC-58), nada de 10 s parado: o fim de jogo vem direto.
        if (PodeContinuar(bSobrevivencia, bDesafioDosQuatro) && AoAbrirContinuar.IsBound())
        {
            AbrirContinuar(Continuar);
            AoAbrirContinuar.Broadcast();
        }
        else
        {
            EncerrarJogo(Jogadores);
        }
    }
    // A dica das quedas seguidas sai com a luta correndo (depois do "Continuar?", se a queda encerrou o jogo), para quem
    // ainda não ligou o Aprendiz.
    if (DicaDasQuedasPendente != 0 && !bFimDeJogo)
    {
        for (APDSLutador* Jogador : Jogadores)
        {
            const int32 Quem = Jogador ? IndiceDoJogador(Jogador) : -1;
            if (Quem >= 0 && Quem < 8 && (DicaDasQuedasPendente & (1u << Quem)) != 0)
            {
                if (Jogador->Combate && !Jogador->Combate->EhAprendiz())
                {
                    UPDSInstanciaDoJogo::AvisarDicaPor(Jogador, TEXT("quedasSeguidas"));
                }
            }
        }
        DicaDasQuedasPendente = 0;
    }
    // Alguém entrou na luta de pé durante a contagem (o Start de quem estava fora): a luta segue, sem continuar.
    if (Continuar.Aberto && !FimDeJogo(Situacoes))
    {
        Continuar.Aberto = false;
        Continuar.Restante = 0.f;
        bFimDeJogo = false;
        AoContinuar.Broadcast();
    }
    // A contagem anda no tempo real: a câmera lenta não a estica.
    if (Continuar.Aberto && AvancarContinuar(Continuar, GetWorld()->DeltaRealTimeSeconds))
    {
        EncerrarJogo(Jogadores);
    }
}

bool APDSDiretorDaFase::AceitarContinuar()
{
    if (!PDS::Regras::AceitarContinuar(Continuar))
    {
        return false;
    }
    bFimDeJogo = false;
    ContinuouEm = GetWorld()->GetRealTimeSeconds();
    float Minimo = 0.f, Maximo = 0.f;
    LimitesDoJogador(Estado, Comprimento, Minimo, Maximo);
    for (TPair<TWeakObjectPtr<APDSLutador>, FPDSRegistroDoJogador>& Par : Registros)
    {
        APDSLutador* Jogador = Par.Key.Get();
        UPDSComponenteCombate* Combate = Jogador ? Jogador->Combate.Get() : nullptr;
        if (!Combate)
        {
            continue;
        }
        FPDSRegistroDoJogador& Registro = Par.Value;
        Registro = FPDSRegistroDoJogador();
        // Volta onde caiu, dentro da arena, como no renascer de sempre.
        const float Onde = FMath::Clamp(NoEixo(Jogador->GetActorLocation()), Minimo + 200.f, Maximo - 200.f);
        Jogador->TeleportTo(NoChao(NoMundo(Onde, 0.f), AlturaDeNascimento, AlturaDaBuscaDoChao), Jogador->GetActorRotation());
        Combate->Renascer();
        // Os pontos voltam a zero, com o bônus de estilo guardado: o placar não premia quem comprou mais tempo.
        Combate->ColherBonusDeEstilo();
        Combate->CarregarEstado(Combate->VidaMaxima, Combate->GetChi(), 0);
        AoJogadorRenascer.Broadcast(Jogador);
    }
    UPDSInstanciaDoJogo::MedirPor(this, TEXT("continuou"));
    AoContinuar.Broadcast();
    return true;
}

bool APDSDiretorDaFase::ContinuouHaPouco() const
{
    return ContinuouEm >= 0.0 && GetWorld()->GetRealTimeSeconds() - ContinuouEm < JanelaDoStartDoContinuar;
}

void APDSDiretorDaFase::DesistirDoContinuar()
{
    if (!Continuar.Aberto)
    {
        return;
    }
    Continuar.Aberto = false;
    Continuar.Restante = 0.f;
    TArray<APDSLutador*> Jogadores;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        Jogadores.Add(*It);
    }
    EncerrarJogo(Jogadores);
}

void APDSDiretorDaFase::SairDaPartida()
{
    if (Continuar.Aberto)
    {
        DesistirDoContinuar();
        return;
    }
    // Saindo da arena pela pausa no meio da luta: a partida vale como um fim de jogo (recorde, placar, conquistas, o
    // dia do desafio), só sem as telas do fim (o mapa já vai trocar).
    if (!bSobrevivencia || bFimDeJogo || !bTabelasOk)
    {
        return;
    }
    bFimDeJogo = true;
    TArray<APDSLutador*> Jogadores;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        Jogadores.Add(*It);
    }
    for (const APDSLutador* Jogador : Jogadores)
    {
        if (Jogador && Jogador->Combate)
        {
            Jogador->Combate->PagarBonusDeEstilo();
        }
    }
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Instancia)
    {
        return;
    }
    if (bDesafioDosQuatro)
    {
        // O último chefe já caiu (na câmera lenta da queda, ou no meio segundo de folga do núcleo) e a arena está
        // vazia: sair agora ainda é a vitória, com o tempo de luta de até aqui.
        int32 InimigosDePe = 0;
        for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
        {
            InimigosDePe += It->Combate && (It->Combate->EstaVivo() || It->Combate->EstaSendoFinalizado()) ? 1 : 0;
        }
        const bool bUltimoCaiu = EstadoDosQuatro.Etapa == EEtapaDoDesafio::Lutando
            && EstadoDosQuatro.Chefe == ChefesDoDesafio - 1 && EstadoDosQuatro.Tempo >= 0.5f && InimigosDePe == 0;
        Instancia->RegistrarDesafioDosQuatro(bUltimoCaiu, bUltimoCaiu ? ChefesDoDesafio : ChefesVencidos(EstadoDosQuatro),
            EstadoDosQuatro.TempoDeLuta);
    }
    else
    {
        Instancia->RegistrarSobrevivencia(EstadoDaSobrevivencia.Vencidas, PontosDoGrupo(Jogadores));
    }
}

void APDSDiretorDaFase::EncerrarJogo(const TArray<APDSLutador*>& Jogadores)
{
    GetWorldTimerManager().ClearTimer(TimerDaProximaFase);
    // O estilo juntado até cair também paga: a Sobrevivência e a arena não têm fase concluída para pagar depois.
    for (const APDSLutador* Jogador : Jogadores)
    {
        if (Jogador && Jogador->Combate)
        {
            Jogador->Combate->PagarBonusDeEstilo();
        }
    }
    if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        int64 Melhor = 0;
        for (const APDSLutador* Jogador : Jogadores)
        {
            Melhor = Jogador->Combate ? FMath::Max(Melhor, Jogador->Combate->GetPontos()) : Melhor;
        }
        if (bDesafioDosQuatro)
        {
            const int32 Chefes = ChefesVencidos(EstadoDosQuatro);
            const float Tempo = EstadoDosQuatro.TempoDeLuta;
            AoFimDosQuatro.Broadcast(false, Chefes, Tempo, Instancia->RegistrarDesafioDosQuatro(false, Chefes, Tempo));
        }
        else if (bSobrevivencia)
        {
            const int64 DoGrupo = PontosDoGrupo(Jogadores);
            const int32 Vencidas = EstadoDaSobrevivencia.Vencidas;
            AoFimDaSobrevivencia.Broadcast(Vencidas, DoGrupo, Instancia->RegistrarSobrevivencia(Vencidas, DoGrupo));
        }
        else
        {
            // A fase avulsa e a sala de treino (fase 0) não entram no recorde de pontos nem no placar.
            if (Fase <= 0 || !RegrasDaPartida(Instancia->EhFaseAvulsa()).EntraNoPlacar)
            {
                Melhor = 0;
            }
            Instancia->RegistrarFimDeJogo(Melhor);
            // O placar é do grupo, com tudo o que juntou desde a fase 1; a fase em que caiu não conta como vencida.
            int64 Total = 0;
            for (const APDSLutador* Jogador : Jogadores)
            {
                Total += Jogador->Combate ? Jogador->Combate->GetPontos() : 0;
            }
            if (Fase > 0 && !Instancia->EhFaseAvulsa())
            {
                Instancia->AnotarNoPlacar(EPDSModoDoPlacar::Historia, Total, Fase - 1);
            }
        }
    }
    AoFimDeJogo.Broadcast();
}

void APDSDiretorDaFase::QuandoInimigoMorrer(APDSInimigo* Inimigo, AActor* Origem)
{
    if (!Inimigo || !Inimigo->Combate)
    {
        return;
    }
    // Pontos de quem derrubou (a finalização já pagou os dela) e a ficha da fase.
    UPDSComponenteCombate* QuemDerrubou = Origem ? Origem->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    // O Sopro do Dragão e a arma arremessada chegam como o próprio projétil: quem disparou é o instigador dele.
    if (!QuemDerrubou && Origem && Origem->GetInstigator())
    {
        QuemDerrubou = Origem->GetInstigator()->FindComponentByClass<UPDSComponenteCombate>();
    }
    // Morto pelo cenário (armadilha, raio, tronco): os pontos são de quem o empurrou até lá, se foi há pouco.
    if (!QuemDerrubou)
    {
        QuemDerrubou = Inimigo->Combate->GetQuemMeEmpurrou();
    }
    if (QuemDerrubou)
    {
        if (QuemDerrubou->Lado == EPDSLado::Jogador)
        {
            ++QuemDerrubou->Ficha.Inimigos;
            if (Inimigo->Combate->FoiFinalizado())
            {
                ++QuemDerrubou->Ficha.Finalizacoes;
            }
            else
            {
                QuemDerrubou->GanharPontos(Inimigo->Combate->Pontos);
            }
        }
    }

    HoraDaUltimaMorte = GetWorld()->GetTimeSeconds();
    if (EhDaFuga(Inimigo))
    {
        Calado = TCHAR_TO_UTF8(*Inimigo->IdDoLutador.ToString());
    }
    // As arenas contam nas estatísticas e nas conquistas, mas não mexem no final da história.
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Instancia)
    {
        Instancia->ContarInimigo(Inimigo->Combate->FoiFinalizado(), Inimigo->Combate->FicouTonto(), !bSobrevivencia);
    }
    // O chefe vai ao bestiário pelo subsistema da luta (que também vê o que foge).
    if (Instancia && !Inimigo->Combate->bChefe && !Inimigo->TemEtapas())
    {
        Instancia->AnotarNoBestiario(Inimigo->IdDoLutador);
    }

    // Item: chá se alguém está com menos de 60% de vida, senão pergaminho.
    UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    if (!Luta)
    {
        return;
    }
    // Nos modos sem fim, o chefe vem de novo a cada tantas ondas: o morto (ou o que se rendeu) sai como os outros.
    if (Inimigo->Combate->bChefe && (bSobrevivencia || bDesafioDosQuatro))
    {
        Luta->RegistrarMorto(Inimigo);
    }
    bool bAlguemPrecisa = false;
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        const UPDSComponenteCombate* Combate = It->Combate;
        bAlguemPrecisa = bAlguemPrecisa || (Combate && Combate->EstaVivo() && Combate->GetVida() < Combate->VidaMaxima * PrecisaDeVida);
    }
    // Arma: só de inimigo comum, e só as armas desta fase.
    if (!Inimigo->Combate->bChefe)
    {
        const std::string IdDaArma = ArmaQueCai(Luta->GetArmas(), Fase, Luta->GetAleatorio());
        if (!IdDaArma.empty())
        {
            const FName Id(UTF8_TO_TCHAR(IdDaArma.c_str()));
            const TSubclassOf<APDSArmaNoChao>* ClasseDaArma = Armas.Find(Id);
            if (ClasseDaArma && *ClasseDaArma)
            {
                const FTransform Lugar(Inimigo->GetActorLocation());
                if (APDSArmaNoChao* ArmaNoChao = GetWorld()->SpawnActorDeferred<APDSArmaNoChao>(*ClasseDaArma, Lugar, nullptr, nullptr,
                    ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
                {
                    ArmaNoChao->IdDaArma = Id;
                    ArmaNoChao->bCaida = true;
                    ArmaNoChao->FinishSpawning(Lugar);
                }
            }
            else
            {
                UE_LOG(LogPunhos, Warning, TEXT("Diretor: a arma '%s' não tem Blueprint em Armas; não cai."), *Id.ToString());
            }
        }
    }
    SoltarItemNoChao(SortearItem(Inimigo->Combate->bChefe, bAlguemPrecisa, Luta->GetAleatorio()), Inimigo->GetActorLocation());
}

void APDSDiretorDaFase::QuandoVasoQuebrar(AActor* Vaso, bool bComItem, EPDSItem Item)
{
    if (Vaso && bComItem)
    {
        SoltarItemNoChao(Item == EPDSItem::Cha ? EItem::Cha : EItem::Pergaminho, Vaso->GetActorLocation());
    }
}

void APDSDiretorDaFase::SoltarItemNoChao(EItem Item, const FVector& Onde)
{
    // O "Jejum" do desafio do dia: nenhum chá, nem o do descanso, nem o dos inimigos e dos vasos.
    if (Item == EItem::Nenhum || (Item == EItem::Cha && bComEfeitoDoDia && EfeitoDoDia.SemCha))
    {
        return;
    }
    TSubclassOf<APDSItem> Classe = Item == EItem::Cha ? ClasseDoCha : ClasseDoPergaminho;
    if (!Classe)
    {
        Classe = APDSItem::StaticClass();
    }
    // Adiado: o Tipo vale antes do BeginPlay (que pega o item na hora se nasce em cima de alguém; sem isto, o
    // pergaminho do vaso quebrado curava quem estava colado nele). No chão embaixo de onde caiu: o inimigo morre no
    // ar (malabarismo) e o ponto dele é o meio da cápsula; o item não cai sozinho.
    const FTransform Lugar(NoChao(Onde, 0.f, BuscaDoChaoDoItem));
    if (APDSItem* Novo = GetWorld()->SpawnActorDeferred<APDSItem>(Classe, Lugar, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn))
    {
        Novo->Tipo = Item == EItem::Cha ? EPDSItem::Cha : EPDSItem::Pergaminho;
        Novo->FinishSpawning(Lugar);
    }
}

bool APDSDiretorDaFase::FicaNoQuadro(const APDSLutador* Jogador) const
{
    if (!Jogador || !Jogador->Combate)
    {
        return false;
    }
    if (Jogador->Combate->EstaVivo())
    {
        return true;
    }
    const FPDSRegistroDoJogador* Registro = Registros.Find(TWeakObjectPtr<APDSLutador>(const_cast<APDSLutador*>(Jogador)));
    return Registro && Registro->bMorteContada && Registro->Vidas == 0;
}

int32 APDSDiretorDaFase::GetVidas(const APDSLutador* Jogador) const
{
    const FPDSRegistroDoJogador* Registro = Registros.Find(TWeakObjectPtr<APDSLutador>(const_cast<APDSLutador*>(Jogador)));
    return Registro ? Registro->Vidas : VidasIniciais;
}

void APDSDiretorDaFase::RecomecarFase()
{
    // Pela instância, como a pausa: fecha a tela de iniciais aberta no fim de jogo e mantém o modo da arena.
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Instancia && Instancia->GetFaseAtual() > 0 && Instancia->AbrirFase(Instancia->GetFaseAtual()))
    {
        return;
    }
    if (Instancia)
    {
        Instancia->FecharIniciais();
    }
    UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

void APDSDiretorDaFase::IrParaMenu()
{
    if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        Instancia->IrParaMenu();
    }
}

int32 APDSDiretorDaFase::IndiceDoJogador(const APDSLutador* Jogador)
{
    APlayerController* Controle = Jogador ? Cast<APlayerController>(Jogador->GetController()) : nullptr;
    return Controle ? UGameplayStatics::GetPlayerControllerID(Controle) : 0;
}

void APDSDiretorDaFase::SegurarNaArena(const TArray<APDSLutador*>& Jogadores) const
{
    for (APDSLutador* Jogador : Jogadores)
    {
        // O caído também fica na arena (o voo da morte não o joga além da parede, onde ninguém o levanta), mas não é
        // arrastado com o grupo.
        if (Jogador && Jogador->Combate)
        {
            ManterNaArena(Jogador, Jogadores, !Jogador->Combate->EstaVivo());
        }
    }
    SegurarOsJogados();
}

bool APDSDiretorDaFase::TemOutroDePe(const APDSLutador* Jogador, const TArray<APDSLutador*>& Jogadores)
{
    for (const APDSLutador* Outro : Jogadores)
    {
        if (Outro && Outro != Jogador && Outro->Combate && Outro->Combate->EstaVivo())
        {
            return true;
        }
    }
    return false;
}

void APDSDiretorDaFase::MoverCamera(float DeltaSeconds, const TArray<APDSLutador*>& Jogadores)
{
    if (!bCameraDoGrupo || !Camera)
    {
        return;
    }
    // O núcleo enquadra num chão reto. No caminho com curva, cada um conta pelo lugar no plano da imagem, a partir do ponto
    // olhado agora (e não pela distância ao longo da curva: quem ia na ponta da fila saía da borda).
    float Aqui = Enquadramento.Eixo;
    for (const APDSLutador* Jogador : Jogadores)
    {
        if (!bCameraPronta && FicaNoQuadro(Jogador))
        {
            Aqui = NoEixo(Jogador->GetActorLocation());
            break;
        }
    }
    const FVector Daqui = NoMundo(Aqui, 0.f);
    const FVector ParaALado = (NoMundo(Aqui, 100.f) - Daqui).GetSafeNormal2D();
    const FVector ParaAFrente = FRotator(0.f, RumoNoEixo(Aqui), 0.f).Vector();
    const auto NoPlano = [&](const FVector& Lugar)
    {
        FNoChao Ponto;
        Ponto.Eixo = Aqui + static_cast<float>(FVector::DotProduct(Lugar - Daqui, ParaAFrente));
        Ponto.Lado = static_cast<float>(FVector::DotProduct(Lugar - Daqui, ParaALado));
        return Ponto;
    };
    // Os vivos e o caído sem vidas (à espera da mão do companheiro: fora da tela, ninguém o acharia).
    std::vector<FNoChao> Vivos;
    float SomaDosPes = 0.f;
    int32 PesNoChao = 0;
    for (const APDSLutador* Jogador : Jogadores)
    {
        if (FicaNoQuadro(Jogador))
        {
            Vivos.push_back(NoPlano(Jogador->GetActorLocation()));
            // Quem pula não leva o olhar junto.
            const UCharacterMovementComponent* Movimento = Jogador->GetCharacterMovement();
            if (Movimento && !Movimento->IsFalling())
            {
                SomaDosPes += static_cast<float>(Jogador->GetActorLocation().Z)
                    - Jogador->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
                ++PesNoChao;
            }
        }
    }
    // O olhar segue o chão do grupo (escada, rampa, ponte): a altura do diretor no mapa é uma só.
    if (PesNoChao > 0)
    {
        const float Meta = SomaDosPes / static_cast<float>(PesNoChao);
        ChaoDoGrupo = bChaoDoGrupoPronto ? FMath::FInterpTo(ChaoDoGrupo, Meta, DeltaSeconds, RapidezDoChaoDoGrupo) : Meta;
        bChaoDoGrupoPronto = true;
    }
    // Na arena trancada, o cerco entra no quadro.
    std::vector<FNoChao> InimigosNaArena;
    if (Estado.Travado)
    {
        for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
        {
            if (It->Combate && It->Combate->EstaVivo())
            {
                InimigosNaArena.push_back(NoPlano(It->GetActorLocation()));
            }
        }
    }
    AvancarPasseio(PesoDoPasseio, FaltaDoPasseio, Estado.Travado ? 0.f : Estado.Solta ? PasseioNaLutaSolta : 1.f, DeltaSeconds);
    Enquadramento.Base = InclinacaoDaCamera;
    // Ninguém vivo: a câmera fica onde está (sem somar os trechos de novo a cada quadro, o que a faria fugir).
    FEnquadramento Alvo = Vivos.empty() ? Enquadramento
        : AplicarTrechos(EnquadrarGrupo(Vivos, Estado, Comprimento, Enquadramento, InimigosNaArena, PesoDoPasseio), TrechosDaCamera,
                         Estado.Travado, Vivos);
    if (!Vivos.empty())
    {
        const FVector Olhado = Daqui + ParaAFrente * (Alvo.Eixo - Aqui) + ParaALado * Alvo.Lado;
        Alvo.Eixo = NoEixo(Olhado);
        Alvo.Lado = NoLado(Olhado);
    }
    // No primeiro quadro a câmera já nasce no lugar (sem deslizar desde o começo do mapa).
    Enquadramento = bCameraPronta ? SuavizarCamera(Enquadramento, Alvo, DeltaSeconds) : Alvo;
    bCameraPronta = bCameraPronta || !Vivos.empty();

    const FRotator Giro(FMath::Clamp(InclinacaoDaCamera + Enquadramento.Inclinacao, -80.f, -5.f), RumoNoEixo(Enquadramento.Eixo) - 90.f + Enquadramento.Giro, 0.f);
    const FVector Olhar = GetOlharDaCamera();
    FVector Lugar = Olhar - Giro.Vector() * Enquadramento.Distancia;
    FRotator Rumo = Giro;
    // Câmera lenta do chefe: sai do grupo para perto dele, dando a volta, e volta, misturando pelo peso.
    const FDadosDaCameraLenta Lenta = DadosDaCameraLenta(CameraLenta.Tipo);
    const float PesoDaLenta = PesoDaCameraLenta(CameraLenta);
    if (Lenta.MoveCamera && PesoDaLenta > 0.f)
    {
        const FRotator GiroDaVolta(Lenta.Inclinacao, Giro.Yaw + GiroDaCameraLenta(CameraLenta), 0.f);
        const FVector Centro = CentroDaCameraLenta + FVector(0.f, 0.f, AlturaDoOlhar);
        const FVector LugarDaVolta = AntesDaParede(*this, Centro, Centro - GiroDaVolta.Vector() * Enquadramento.Distancia * Lenta.Aproximar);
        Lugar = FMath::Lerp(Lugar, LugarDaVolta, PesoDaLenta);
        Rumo = FQuat::Slerp(Giro.Quaternion(), GiroDaVolta.Quaternion(), PesoDaLenta).Rotator();
    }
    // Golpe final do chefe: fecha entre ele e os monges. Golpe Conjunto: fecha nos dois enquanto dura. Finalização: no par.
    bool bTemFoco = false;
    const UPDSSubsistemaLuta* LutaDaCena = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>();
    if (LutaDaCena && LutaDaCena->CenaFinalRodando())
    {
        for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
        {
            if (It->EstaNaCenaFinal())
            {
                FVector Soma = It->GetActorLocation();
                int32 Contados = 1;
                for (const APDSLutador* Jogador : Jogadores)
                {
                    if (Jogador->Combate && Jogador->Combate->EstaVivo())
                    {
                        Soma += Jogador->GetActorLocation();
                        ++Contados;
                    }
                }
                FocoDaCamera = Soma / Contados;
                bTemFoco = true;
                break;
            }
        }
    }
    TempoDoFocoNoConjunto = FMath::Max(0.f, TempoDoFocoNoConjunto - DeltaSeconds);
    if (bTemFoco || TempoDoFocoNoConjunto > 0.f)
    {
        bTemFoco = true;
        FocoDaCamera.Z = GetChaoDoOlhar() + AlturaDoOlhar;
        JeitoDoFoco.Distancia = Enquadramento.Distancia * AproximarNoFoco;
        JeitoDoFoco.Inclinacao = static_cast<float>(Rumo.Pitch);
        JeitoDoFoco.Giro = 0.f;
    }
    else
    {
        bTemFoco = FocarNaFinalizacao(Jogadores, Rumo, DeltaSeconds);
    }
    PesoDoFoco = FMath::FInterpConstantTo(PesoDoFoco, bTemFoco ? 1.f : 0.f, DeltaSeconds, VelocidadeDoFoco);
    if (PesoDoFoco > 0.f)
    {
        const FRotator RumoDoFoco(JeitoDoFoco.Inclinacao, Rumo.Yaw + JeitoDoFoco.Giro, 0.f);
        const FVector LugarDoFoco = AntesDaParede(*this, FocoDaCamera, FocoDaCamera - RumoDoFoco.Vector() * JeitoDoFoco.Distancia);
        const float Peso = FMath::SmoothStep(0.f, 1.f, PesoDoFoco);
        Lugar = FMath::Lerp(Lugar, LugarDoFoco, Peso);
        Rumo = FQuat::Slerp(Rumo.Quaternion(), RumoDoFoco.Quaternion(), Peso).Rotator();
    }
    Camera->SetWorldLocationAndRotation(Lugar, Rumo);
    // Tela mais larga que 16:9 (ultrawide): abre o horizontal para a altura vista ser a do 16:9.
    if (const UGameViewportClient* Tela = GetWorld()->GetGameViewport())
    {
        FVector2D Tamanho(0.0, 0.0);
        Tela->GetViewportSize(Tamanho);
        if (Tamanho.Y > 0.0)
        {
            const float Campo = PDS::Regras::CampoDeVisaoNaTela(static_cast<float>(Tamanho.X / Tamanho.Y));
            if (!FMath::IsNearlyEqual(Camera->FieldOfView, Campo, 0.01f))
            {
                Camera->SetFieldOfView(Campo);
            }
        }
    }

    // Todos olham por ela (também os jogadores que ainda não entraram).
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* Controle = It->Get();
        if (Controle && Controle->GetViewTarget() != this)
        {
            Controle->SetViewTarget(this);
        }
    }
}

bool APDSDiretorDaFase::FocarNaFinalizacao(const TArray<APDSLutador*>& Jogadores, const FRotator& Rumo, float DeltaSeconds)
{
    const auto Ponto = [this](const FVector& Onde)
    {
        FNoChao P;
        P.Eixo = NoEixo(Onde);
        P.Lado = NoLado(Onde);
        return P;
    };
    for (const APDSLutador* Jogador : Jogadores)
    {
        const APawn* Alvo = Jogador && Jogador->Combate ? Cast<APawn>(Jogador->Combate->GetAlvoDaFinalizacao()) : nullptr;
        const USkeletalMeshComponent* CorpoDoAlvo = Alvo ? Alvo->FindComponentByClass<USkeletalMeshComponent>() : nullptr;
        if (!CorpoDoAlvo)
        {
            continue;
        }
        std::vector<FNoChao> Outros;
        for (const APDSLutador* Outro : Jogadores)
        {
            if (Outro != Jogador && FicaNoQuadro(Outro))
            {
                Outros.push_back(Ponto(Outro->GetActorLocation()));
            }
        }
        const FVector DoMonge = Jogador->GetActorLocation();
        const float Linha = static_cast<float>((Alvo->GetActorLocation() - DoMonge).Rotation().Yaw - Rumo.Yaw);
        const FName Bacia(TEXT("pelvis"));
        const FVector BaciaDoMonge = Jogador->GetMesh()->GetSocketLocation(Bacia);
        // De pé, a bacia fica na altura do centro do corpo: o que passar disso é salto (A Montanha que Cai).
        const FFocoNoPar Jeito = FocarNoPar(Ponto((DoMonge + Alvo->GetActorLocation()) * 0.5), Linha, Outros,
            Enquadramento.Distancia, static_cast<float>(Rumo.Pitch), static_cast<float>(BaciaDoMonge.Z - DoMonge.Z));
        if (Jeito.Vale)
        {
            const FVector Meio = (BaciaDoMonge + CorpoDoAlvo->GetSocketLocation(Bacia)) * 0.5;
            // Do nada, já nasce no par; focando, acompanha sem tranco.
            FocoDaCamera = PesoDoFoco > 0.f ? FMath::VInterpTo(FocoDaCamera, Meio, DeltaSeconds, RapidezDoOlharNoPar) : Meio;
            JeitoDoFoco = Jeito;
            return true;
        }
    }
    return false;
}

void APDSDiretorDaFase::QuandoChefeCair(APDSInimigo* Chefe)
{
    if (Chefe)
    {
        // O centro é o pé do chefe (a altura do olhar entra na câmera): o chão embaixo dele, não o do grupo (num
        // degrau ou plataforma, a volta mirava acima ou abaixo dele). A busca sai do meio da cápsula dele, para baixo:
        // de mais alto, num interior, acharia o telhado.
        ComecarCameraLentaDoFim(ECameraLenta::Chefe, NoChao(Chefe->GetActorLocation(), 0.f, 0.f));
        bChefeCaiuNaArena = true;
        ChefeQueCaiu = Chefe;
    }
}

void APDSDiretorDaFase::QuandoGolpeConjunto(AActor* MongeA, AActor* MongeB, bool bSolo, FVector OndeFoi)
{
    FocoDaCamera = OndeFoi;
    TempoDoFocoNoConjunto = DuracaoDoConjunto;
}

void APDSDiretorDaFase::LentaDoUltimoDaArena()
{
    // O último da arena caiu: a câmera lenta curta (sem mexer a câmera, então o centro não importa). Se foi o chefe,
    // a dele acabou de passar: não vem outra em seguida.
    if (!bChefeCaiuNaArena)
    {
        ComecarCameraLentaDoFim(ECameraLenta::UltimoDaArena, FVector::ZeroVector);
    }
    bChefeCaiuNaArena = false;
}

void APDSDiretorDaFase::ComecarCameraLentaDoFim(ECameraLenta Tipo, const FVector& Centro)
{
    if (!bCameraLentaNoFim || !ComecarCameraLenta(CameraLenta, Tipo))
    {
        return;
    }
    if (Tipo == ECameraLenta::Chefe)
    {
        CentroDaCameraLenta = Centro;
    }
    // Só deixa o mundo lento se a opção deixa e se outra câmera lenta não está no comando; senão, só a câmera anda.
    if (!bDilatandoOMundo)
    {
        bDilatandoOMundo = UPDSInstanciaDoJogo::CameraLentaPermitida(this) && UGameplayStatics::GetGlobalTimeDilation(this) >= 0.99f;
    }
    if (bDilatandoOMundo)
    {
        UGameplayStatics::SetGlobalTimeDilation(this, DilatacaoDaCameraLenta(CameraLenta));
    }
}

void APDSDiretorDaFase::RodarCameraLenta()
{
    // O relógio dela é o de verdade: o tempo do mundo está lento justamente por causa dela.
    const bool bAcabou = AvancarCameraLenta(CameraLenta, static_cast<float>(FApp::GetDeltaTime()));
    // Uma finalização ou uma esquiva ligou a lenta dela no meio da nossa: ela manda no mundo e o devolve ao ritmo
    // quando acabar. Daqui em diante, só a câmera anda.
    const bool bLentaDeLutador = UPDSComponenteCombate::AlgumaCameraLentaDeLutador(GetWorld());
    if (bDilatandoOMundo && bLentaDeLutador)
    {
        bDilatandoOMundo = false;
    }
    // A dela acabou e devolveu o ritmo antes da nossa: o resto da volta segue lento (o aparo ou a Sombra finalizada
    // no golpe que derrubou o chefe deixavam o resto dos 2,4 s em ritmo normal).
    else if (!bDilatandoOMundo && !bAcabou && !bLentaDeLutador && UPDSInstanciaDoJogo::CameraLentaPermitida(this)
        && UGameplayStatics::GetGlobalTimeDilation(this) >= 0.99f)
    {
        bDilatandoOMundo = true;
    }
    if (bDilatandoOMundo)
    {
        UGameplayStatics::SetGlobalTimeDilation(this, bAcabou ? 1.f : DilatacaoDaCameraLenta(CameraLenta));
        bDilatandoOMundo = !bAcabou;
    }
}

void APDSDiretorDaFase::EndPlay(const EEndPlayReason::Type Motivo)
{
    // Nunca deixar o mundo lento para trás (a fase pode acabar no meio dela, pela pausa).
    if (bDilatandoOMundo)
    {
        bDilatandoOMundo = false;
        UGameplayStatics::SetGlobalTimeDilation(this, 1.f);
    }
    Super::EndPlay(Motivo);
}

void APDSDiretorDaFase::LerTrechosDaCamera()
{
    TrechosDaCamera.clear();
    for (TActorIterator<APDSTrechoDaCamera> It(GetWorld()); It; ++It)
    {
        const APDSTrechoDaCamera* Trecho = *It;
        // Os do mapa vizinho são do diretor dele.
        if (!Trecho->Caixa || Trecho->GetLevel() != GetLevel())
        {
            continue;
        }
        // A extensão no eixo da fase: os quatro cantos de baixo da caixa, girada como estiver.
        const FVector Meia = Trecho->Caixa->GetScaledBoxExtent();
        const FTransform Lugar = Trecho->Caixa->GetComponentTransform();
        float Minimo = TNumericLimits<float>::Max();
        float Maximo = TNumericLimits<float>::Lowest();
        for (const FVector2D Canto : { FVector2D(1.0, 1.0), FVector2D(1.0, -1.0), FVector2D(-1.0, 1.0), FVector2D(-1.0, -1.0) })
        {
            const FVector NoMapa = Lugar.TransformPositionNoScale(FVector(Meia.X * Canto.X, Meia.Y * Canto.Y, 0.f));
            Minimo = FMath::Min(Minimo, NoEixo(NoMapa));
            Maximo = FMath::Max(Maximo, NoEixo(NoMapa));
        }
        FTrechoDaCamera Novo;
        const bool bEscrito = Trecho->FimNoEixo > Trecho->InicioNoEixo;
        Novo.Inicio = bEscrito ? Trecho->InicioNoEixo : Minimo;
        Novo.Fim = bEscrito ? Trecho->FimNoEixo : Maximo;
        Novo.DistanciaExtra = Trecho->DistanciaExtra;
        Novo.InclinacaoExtra = Trecho->InclinacaoExtra;
        Novo.LadoExtra = Trecho->LadoExtra;
        Novo.GiroExtra = Trecho->GiroExtra;
        Novo.GiroMaximo = Trecho->GiroMaximo;
        TrechosDaCamera.push_back(Novo);
    }
}

void APDSDiretorDaFase::CrescerChefesComOGrupo(int32 Jogadores)
{
    if (Jogadores <= JogadoresDosChefes)
    {
        return;
    }
    const float Razao = MultiplicadorDoChefe(Jogadores) / MultiplicadorDoChefe(JogadoresDosChefes);
    JogadoresDosChefes = Jogadores;
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        if (It->Combate && It->Combate->EhChefe())
        {
            It->CrescerComOGrupo(Razao);
        }
    }
}

void APDSDiretorDaFase::ComecarJogador(APDSLutador* Jogador, FPDSRegistroDoJogador& Registro) const
{
    // Quem aperta Start na cena do fim aparece no resultado, mas sem lutar não ganha destaque ("Intocável" com 0 de
    // dano levado).
    Registro.bEntrouDepoisDoFim = bRelogioParado;
    if (Jogador->Combate)
    {
        Jogador->Combate->ZerarFichaDaFase();
        // O índice vale desde o começo: o ataque em dupla distingue os monges por ele.
        Jogador->Combate->Ficha.Jogador = FMath::Max(0, IndiceDoJogador(Jogador));
        const UPDSInstanciaDoJogo* QuemEscolheu = UPDSInstanciaDoJogo::Obter(this);
        Jogador->Combate->DefinirAprendiz(QuemEscolheu && QuemEscolheu->EhAprendiz(IndiceDoJogador(Jogador)));
        if (QuemEscolheu)
        {
            Jogador->VestirTraje(QuemEscolheu->GetTrajeDoJogador(IndiceDoJogador(Jogador)));
        }
    }
    // Entrou no meio da fase (Start com o grupo já andando): nasce perto do grupo, intocável por um instante.
    if (TempoNaFase > 1.f && Jogador->Combate)
    {
        // Sem ninguém de pé (todos caídos, arena aberta): onde a câmera olha, não o começo do mapa.
        const float Onde = EixoParaVoltar(Jogador, false);
        Jogador->TeleportTo(NoChao(NoMundo(Onde, 0.f), AlturaDeNascimento, AlturaDaBuscaDoChao), FRotator(0.f, RumoNoEixo(Onde), 0.f));
        Jogador->Combate->FicarIntocavel(IntocavelAoEntrar);
    }

    // As melhorias compradas no santuário valem para este monge (antes do estado trazido: a vida máxima muda). Nas
    // arenas não: o recorde mede a mão de quem joga, igual para todos, e não o quanto a história já andou.
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Instancia && Jogador->Combate && !bSobrevivencia)
    {
        Jogador->Combate->AplicarMelhorias(Instancia->BonusDoMonge(Jogador->Combate->Lutador));
    }

    // Quem vem da fase anterior traz vidas, chi, pontos e pelo menos metade da vida (regra do núcleo).
    FJogadorSalvo Salvo;
    if (Fase <= 0 || bSobrevivencia || !Instancia || Instancia->GetFaseAtual() != Fase || !Jogador->Combate
        || !Instancia->PegarJogadorSalvo(IndiceDoJogador(Jogador), Salvo))
    {
        return;
    }
    Registro.Vidas = Salvo.Vidas;
    UPDSComponenteCombate* Combate = Jogador->Combate;
    Combate->CarregarEstado(VidaAoEntrarNaFase(Salvo, Combate->VidaMaxima), Salvo.Chi, Salvo.Pontos);
}

void APDSDiretorDaFase::ConcluirFase(const TArray<APDSLutador*>& Jogadores)
{
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Instancia || Fase <= 0)
    {
        // O treino não conta para o progresso, mas a cena do fim (os sinos param) toca.
        TocarMomento(EMomentoDaCena::Fim, EDepoisDaHistoria::Nada);
        return;
    }
    TArray<APDSLutador*> PorIndice;
    TArray<int32> Vidas;
    PorIndice.Init(nullptr, MaximoDeJogadores);
    Vidas.Init(VidasIniciais, MaximoDeJogadores);
    for (APDSLutador* Jogador : Jogadores)
    {
        const int32 Indice = IndiceDoJogador(Jogador);
        if (PorIndice.IsValidIndex(Indice))
        {
            PorIndice[Indice] = Jogador;
            Vidas[Indice] = GetVidas(Jogador);
            // Os pontos de estilo juntados na fase entram agora (e viram experiência com o resto).
            if (Jogador && Jogador->Combate)
            {
                Jogador->Combate->PagarBonusDeEstilo();
            }
        }
    }
    // O tempo antes do registro: a conquista do ouro confere junto com o resto.
    bRelogioParado = true;
    // Na avulsa vale o tempo e a medalha; os pontos não entram no recorde da fase.
    MedalhaDaFase = Instancia->RegistrarTempoDaFase(Fase, TempoDeLuta,
        Instancia->EhFaseAvulsa() ? 0 : PontosDoGrupo(Jogadores), bRecordeDeTempo);
    bTemTempoDaFase = true;
    Instancia->RegistrarFaseConcluida(Fase, PorIndice, Vidas, Continuar.Usados > 0);
    if (Trilha)
    {
        Trilha->TocarVitoria();
    }
    // O registro vem antes: o final da 4.5 já sai do placar com os inimigos desta fase.
    if (!TocarMomento(EMomentoDaCena::Fim, EDepoisDaHistoria::Resultado))
    {
        AbrirResultado();
    }
}

void APDSDiretorDaFase::EsperarProximaFase()
{
    // Com a tela de resultado ligada, ela já foi o tempo da vitória: a próxima fase abre logo. Sem ela (antes do
    // PC-28), o "FASE CONCLUÍDA" fica os segundos de sempre.
    const float Espera = AoResultado.IsBound() ? FMath::Min(TempoAteAProximaFase, EsperaDepoisDoResultado) : TempoAteAProximaFase;
    GetWorldTimerManager().SetTimer(TimerDaProximaFase, this, &APDSDiretorDaFase::AbrirProximaFase, FMath::Max(0.01f, Espera));
}

void APDSDiretorDaFase::AbrirProximaFase()
{
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Instancia)
    {
        return;
    }
    // As iniciais do placar (a última fase entra no placar ao ser vencida): sair para o menu agora fecharia a edição
    // e gravaria as letras de antes. Espera quem está escrevendo.
    if (Instancia->EstaEscrevendoIniciais())
    {
        GetWorldTimerManager().SetTimer(TimerDaProximaFase, this, &APDSDiretorDaFase::AbrirProximaFase, 0.5f);
        return;
    }
    if (LugarCarregando)
    {
        if (APDSDiretorDaFase* Proximo = QuemEspera(this, Instancia->GetProximaFase(), false))
        {
            if (Instancia->EntrarNaProximaFase())
            {
                PassarPara(*Proximo);
                return;
            }
        }
        // Ainda entrando: espera um pouco. Passou disso, abre do jeito de sempre: nunca a partida presa.
        const double Agora = GetWorld()->GetRealTimeSeconds();
        ComecouAEsperarOLugar = ComecouAEsperarOLugar < 0.0 ? Agora : ComecouAEsperarOLugar;
        if (Agora - ComecouAEsperarOLugar < EsperaDoLugarSeguinte)
        {
            GetWorldTimerManager().SetTimer(TimerDaProximaFase, this, &APDSDiretorDaFase::AbrirProximaFase, 0.1f);
            return;
        }
        UE_LOG(LogPunhos, Error, TEXT("%s: %s não ficou pronto em %.0f s."), *GetName(), *LugarSeguinte.ToString(), EsperaDoLugarSeguinte);
    }
    Instancia->IrParaProximaFase();
}

void APDSDiretorDaFase::Desenhar() const
{
    UWorld* Mundo = GetWorld();
    const float Meia = ProfundidadeDaArena * 0.5f;
    float Minimo = 0.f, Maximo = 0.f;
    LimitesDoJogador(Estado, Comprimento, Minimo, Maximo);
    const FColor Cor = Estado.Travado ? FColor::Red : FColor::Green;
    for (const float Borda : { Minimo, Maximo })
    {
        DrawDebugLine(Mundo, NoMundo(Borda, -Meia), NoMundo(Borda, Meia), Cor, false, 0.f, 0, 6.f);
    }
    for (const FOnda& Onda : Ondas)
    {
        DrawDebugLine(Mundo, NoMundo(Onda.Distancia, -Meia), NoMundo(Onda.Distancia, Meia), FColor::Yellow, false, 0.f, 0, 2.f);
    }
    DrawDebugLine(Mundo, NoMundo(Comprimento - FolgaDoFim, -Meia), NoMundo(Comprimento - FolgaDoFim, Meia), FColor::Blue, false, 0.f, 0, 4.f);
}

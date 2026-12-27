// PUNHOS DE SHAOLIN — componente de combate. Ver PDSComponenteCombate.h.
#include "PDSComponenteCombate.h"
#include "PDSCaminhoDoMestre.h"

#include "PunhosDeShaolin.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Camera/CameraShakeBase.h"
#include "CollisionQueryParams.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/HitResult.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "PDSBonecoDeTreino.h"
#include "PDSCisterna.h"
#include "PDSPortaDosSelos.h"
#include "PDSDiretorDaFase.h"
#include "EngineUtils.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSProjetil.h"
#include "PDSComponenteSangue.h"
#include "PDSSubsistemaLuta.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "PDSTabelas.h"
#include "PDSPortaoDosSinos.h"
#include "PDSVaso.h"
#include "TimerManager.h"

#include <string>
#include <vector>

using namespace PDS::Regras;

namespace
{
// Tempos das reações (s), os mesmos do protótipo.
constexpr float DuracaoAtingido = 0.3f;
constexpr float DuracaoCaido = 0.7f;
// O pisão que pega o caído o segura no chão ao menos isto (s): o segundo pisão de um monge só chega uns 0,4 s depois
// do primeiro, e sem isso caía no Levantando (saía no vazio).
constexpr float ChaoDepoisDoPisao = 0.35f;
constexpr float DuracaoLevantando = 0.45f;
// Golpe do cenário em quem voa a mais que isto (cm/s, no plano): empurra no rumo do voo (ReceberGolpe).
constexpr float VooQueSegueNoCenario = 100.f;
constexpr float DuracaoTonto = 3.f;
// Um lançado só conta como "pousou" depois disso, senão o primeiro quadro (ainda no chão) já o derruba.
constexpr float TempoMinimoNoAr = 0.1f;
// cm entre a cápsula e o chão abaixo dos quais quem está "caindo" ainda conta como no chão (rente, empurrado).
constexpr float AlturaParaEstarNoAr = 10.f;

} // namespace

EPDSReacao PDSParaReacao(EReacao Reacao)
{
    switch (Reacao)
    {
    case EReacao::Bloqueou: return EPDSReacao::Bloqueou;
    case EReacao::Atingido: return EPDSReacao::Atingido;
    case EReacao::Lancado: return EPDSReacao::Lancado;
    case EReacao::Malabarismo: return EPDSReacao::Malabarismo;
    case EReacao::Derrubado: return EPDSReacao::Derrubado;
    case EReacao::Aguentou: return EPDSReacao::Aguentou;
    case EReacao::Morto: return EPDSReacao::Morto;
    }
    return EPDSReacao::Atingido;
}

namespace
{
FName ChaveDoGolpe(FName Lutador, FName Golpe)
{
    return FName(*FString::Printf(TEXT("%s.%s"), *Lutador.ToString(), *Golpe.ToString()));
}

// "long.soco2" → "soco2"
FName IdDaChave(const std::string& Chave)
{
    const size_t Ponto = Chave.find('.');
    const std::string Id = Ponto == std::string::npos ? Chave : Chave.substr(Ponto + 1);
    return FName(UTF8_TO_TCHAR(Id.c_str()));
}
} // namespace

UPDSComponenteCombate::UPDSComponenteCombate()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UPDSComponenteCombate::BeginPlay()
{
    Super::BeginPlay();
    // A dificuldade do menu (a do salvo) vale para todos e passa por cima da posta no Blueprint, também no Play do
    // editor; a do Blueprint só fica se não houver instância do jogo.
    if (UPDSInstanciaDoJogo::Obter(this))
    {
        Dificuldade = UPDSInstanciaDoJogo::DificuldadeAtual(this);
        bCaminhoDoMestre = UPDSInstanciaDoJogo::MestreNestaFase(this);
    }
    Vida = VidaMaxima;
    if (const UCharacterMovementComponent* Movimento = GetMovimento())
    {
        GravidadeNormal = Movimento->GravityScale;
    }
    RecarregarGolpes();
    RecarregarFinalizacoes();
}

bool UPDSComponenteCombate::RecarregarGolpes()
{
    const FString Caminho = FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Golpes.csv"));
    FString Texto;
    if (!PDSCarregarTabela(Texto, Caminho))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler %s: %s fica sem golpes."), *Caminho, *GetNameSafe(GetOwner()));
        return false;
    }

    std::vector<std::string> Erros;
    std::vector<FGolpe> Lidos = LerGolpes(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("Golpes.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    // Os golpes novos do jogo 3D ficam em tabelas à parte (a Golpes.csv ainda sai do protótipo): a fúria dos chefes
    // e os poderes que os monges liberam nos capítulos.
    for (const TCHAR* Tabela : { TEXT("GolpesDosChefes.csv"), TEXT("GolpesDosPoderes.csv") })
    {
        FString TextoExtra;
        if (!PDSCarregarTabela(TextoExtra, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), Tabela)))
        {
            UE_LOG(LogPunhos, Error, TEXT("Não consegui ler Data/%s."), Tabela);
            continue;
        }
        std::vector<std::string> ErrosExtra;
        const std::vector<FGolpe> Extras = LerGolpes(std::string(TCHAR_TO_UTF8(*TextoExtra)), ErrosExtra);
        for (const std::string& Erro : ErrosExtra)
        {
            UE_LOG(LogPunhos, Error, TEXT("%s: %s"), Tabela, UTF8_TO_TCHAR(Erro.c_str()));
        }
        Lidos.insert(Lidos.end(), Extras.begin(), Extras.end());
    }

    // Os três poderes de cada monge (qual sai em cada direção, e em que capítulo libera).
    Poderes.clear();
    FString TextoDosPoderes;
    if (PDSCarregarTabela(TextoDosPoderes, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("Poderes.csv"))))
    {
        std::vector<std::string> ErrosDosPoderes;
        Poderes = LerPoderes(std::string(TCHAR_TO_UTF8(*TextoDosPoderes)), ErrosDosPoderes);
        for (const std::string& Erro : ErrosDosPoderes)
        {
            UE_LOG(LogPunhos, Error, TEXT("Poderes.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
        }
    }

    Golpes.clear();
    const std::string MeuLutador = TCHAR_TO_UTF8(*Lutador.ToString());
    for (const FGolpe& Lido : Lidos)
    {
        if (Lido.Lutador == MeuLutador)
        {
            Golpes.push_back(Lido);
        }
    }
    if (Golpes.empty())
    {
        UE_LOG(LogPunhos, Error, TEXT("Golpes.csv não tem nenhum golpe do lutador '%s' (%s)."), *Lutador.ToString(), *GetNameSafe(GetOwner()));
        return false;
    }
    UE_LOG(LogPunhos, Log, TEXT("%s: %d golpes de '%s'."), *GetNameSafe(GetOwner()), static_cast<int32>(Golpes.size()), *Lutador.ToString());
    return true;
}

const FGolpe* UPDSComponenteCombate::AcharGolpe(FName Golpe) const
{
    return PDS::Regras::AcharGolpe(Golpes, std::string(TCHAR_TO_UTF8(*ChaveDoGolpe(Lutador, Golpe).ToString())));
}

ACharacter* UPDSComponenteCombate::GetPersonagem() const
{
    return Cast<ACharacter>(GetOwner());
}

UCharacterMovementComponent* UPDSComponenteCombate::GetMovimento() const
{
    const ACharacter* Personagem = GetPersonagem();
    return Personagem ? Personagem->GetCharacterMovement() : nullptr;
}

bool UPDSComponenteCombate::EstaNoAr() const
{
    const UCharacterMovementComponent* Movimento = GetMovimento();
    if (!Movimento || !Movimento->IsFalling() || !Movimento->UpdatedComponent)
    {
        return false;
    }
    if (Movimento->Velocity.Z > 0.f)
    {
        return true;
    }
    FFindFloorResult Chao;
    Movimento->FindFloor(Movimento->UpdatedComponent->GetComponentLocation(), Chao, false, nullptr);
    return !(Chao.IsWalkableFloor() && Chao.FloorDist <= AlturaParaEstarNoAr);
}

FDificuldade UPDSComponenteCombate::DificuldadeDasRegras() const
{
    FDificuldade DoJogo = FDificuldade::Normal();
    switch (Dificuldade)
    {
    case EPDSDificuldade::Facil: DoJogo = FDificuldade::Facil(); break;
    case EPDSDificuldade::Dificil: DoJogo = FDificuldade::Dificil(); break;
    default: break;
    }
    // O aprendiz apanha menos, por cima da dificuldade do jogo (e do Caminho do Mestre).
    return DificuldadeDoMonge(DificuldadeNoMestre(DoJogo, bCaminhoDoMestre), bAprendiz);
}

void UPDSComponenteCombate::MudarEstado(EPDSEstado Novo)
{
    if (Novo == EPDSEstado::Caido)
    {
        PisoesNestaQueda = 0;
    }
    // Acabou o voo: os quiques voltam a valer no próximo.
    if (Novo == EPDSEstado::Caido || Novo == EPDSEstado::Livre || Novo == EPDSEstado::Morto)
    {
        NovoVoo(Quique);
        VelocidadeDoVoo = FVector::ZeroVector;
    }
    // Quem morre ou é finalizado sai da Fúria (sem a aura no corpo nem a Fúria guardada para depois de renascer).
    if (Novo == EPDSEstado::Morto || Novo == EPDSEstado::Finalizado)
    {
        PararFuria();
    }
    // Quem cai, é agarrado ou morre larga a arma.
    if (TemArma() && (Novo == EPDSEstado::Caido || Novo == EPDSEstado::Agarrado || Novo == EPDSEstado::Morto
        || Novo == EPDSEstado::Lancado || Novo == EPDSEstado::Finalizado))
    {
        SoltarArma();
    }
    // Saiu da provocação antes do fim (apanhou, foi agarrado, caiu): sem chi. O fim certo já a terminou antes.
    if (Estado == EPDSEstado::Provocando && Novo != EPDSEstado::Provocando)
    {
        TerminarProvocacao(Provocacao, false);
        // O gesto não é golpe (InterromperGolpe não o para): cortado, ele sai já, senão continua no voo e na queda.
        ACharacter* Quem = GetPersonagem();
        if (Quem && MontagemDaProvocacao)
        {
            Quem->StopAnimMontage(MontagemDaProvocacao);
        }
    }
    // A reação acabou e ele está livre: a montagem de atingido ou de bloqueio sai junto, senão ele anda deslizando na
    // pose até ela terminar (o estado manda: Atingido dura 0,3 s; a montagem toca no comprimento dela).
    if ((Estado == EPDSEstado::Atingido || Estado == EPDSEstado::Defendendo) && Novo == EPDSEstado::Livre)
    {
        if (ACharacter* Quem = GetPersonagem())
        {
            if (MontagemAtingido) { Quem->StopAnimMontage(MontagemAtingido); }
            if (TrancoAtual) { Quem->StopAnimMontage(TrancoAtual); }
            if (MontagemBloqueio) { Quem->StopAnimMontage(MontagemBloqueio); }
        }
    }
    Estado = Novo;
    TempoNoEstado = 0.f;
    DuracaoForcada = 0.f;
    bFicouTonto = bFicouTonto || Novo == EPDSEstado::Tonto;
    bPoseDepoisDaPausa = false;
    TocarPose();
    // Levantar o companheiro é de quem segura o agarrar parado: golpear, apanhar ou defender larga o botão.
    if (Novo != EPDSEstado::Livre)
    {
        bSegurandoAgarrar = false;
        bLevantandoCompanheiro = false;
    }
    // As dicas que ensinam jogando: o monge levou o primeiro golpe ou esquivou; um inimigo ficou tonto.
    if (Lado == EPDSLado::Jogador)
    {
        if (Novo == EPDSEstado::Atingido) { UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("primeiroGolpeLevado")); }
        else if (Novo == EPDSEstado::Esquivando) { UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("primeiraEsquiva")); }
    }
    else if (Novo == EPDSEstado::Tonto)
    {
        UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("inimigoTonto"));
        if (TemLugarParaFinalizar())
        {
            UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("tontoPertoDoCenario"));
        }
        if (UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr)
        {
            Luta->AnunciarFixo(EPDSAnuncio::Finalize, GetOwner());
        }
    }
}

// ── Comandos ─────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCombate::Soco()
{
    if (Estado == EPDSEstado::Agarrando)
    {
        Arremessar();
        return;
    }
    if (Estado == EPDSEstado::Atacando && bTemGolpe)
    {
        // Emendar a sequência: só na recuperação de um golpe que acertou (regra do núcleo).
        if (PodeEmendar(GolpeAtual, TempoNoGolpe, bAcertouNoGolpe))
        {
            IniciarGolpe(IdDaChave(GolpeAtual.Proximo));
        }
        else if (Lado == EPDSLado::Jogador && GuardaOSoco(GolpeAtual, TempoNoGolpe))
        {
            bSocoGuardado = true;     // um pouco cedo: AtualizarGolpe emenda na recuperação, se acertar
        }
        return;
    }
    IniciarGolpe(GolpeDoBotao(false, EstaNoAr()));
}

void UPDSComponenteCombate::Chute()
{
    if (Estado == EPDSEstado::Agarrando)
    {
        Joelhada();
        return;
    }
    // Golpeando, o chute não cancela o golpe (como no protótipo: só o soco emenda e só o especial cancela). A única
    // saída é o segundo pisão, na recuperação do primeiro; quem martela o botão não perde o pisão que ainda não desceu.
    if (Estado == EPDSEstado::Atacando)
    {
        if (!bTemGolpe || GolpeAtual.Id != IdDoPisao || FaseNoTempo(GolpeAtual, TempoNoGolpe) != EFaseDoGolpe::Recuperacao)
        {
            return;
        }
        const FName SegundoPisao = GolpeDoBotao(true, false);
        if (SegundoPisao == FName(UTF8_TO_TCHAR(IdDoPisao)))
        {
            IniciarGolpe(SegundoPisao);
        }
        return;
    }
    IniciarGolpe(GolpeDoBotao(true, EstaNoAr()));
}

FName UPDSComponenteCombate::GolpeDoBotao(bool bChute, bool bNoAr)
{
    bool bCorrendo = Corrida.Correndo && Estado == EPDSEstado::Livre;
    if (bCorrendo && !AcharGolpe(FName(TEXT("investida"))))
    {
        bCorrendo = false;
    }
    if (bCorrendo && PararCorrida(Corrida))
    {
        AoMudarCorrida.Broadcast(false);
    }
    // O chute do monge parado com um caído à frente vira pisão (se este lutador tem o golpe na tabela).
    // Também saindo de um golpe (o segundo pisão, na recuperação do primeiro): o IniciarGolpe decide se pode.
    const bool bPodePisar = bChute && Lado == EPDSLado::Jogador
        && (Estado == EPDSEstado::Livre || Estado == EPDSEstado::Atacando)
        && AcharGolpe(FName(UTF8_TO_TCHAR(IdDoPisao)));
    const std::string Golpe = bPodePisar
        ? GolpeDoChuteOuPisao(bNoAr, bCorrendo, CaidosPerto(), FPlano{ 1.f, 0.f })
        : (bChute ? GolpeDoChute(bNoAr, bCorrendo) : GolpeDoSoco(bNoAr, bCorrendo));
    return FName(UTF8_TO_TCHAR(Golpe.c_str()));
}

std::vector<FPlano> UPDSComponenteCombate::CaidosPerto() const
{
    std::vector<FPlano> Saida;
    const AActor* Dono = GetOwner();
    UWorld* Mundo = GetWorld();
    if (!Dono || !Mundo)
    {
        return Saida;
    }
    TArray<FOverlapResult> Sobrepostos;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSPisao), false, Dono);
    Mundo->OverlapMultiByObjectType(Sobrepostos, Dono->GetActorLocation(), FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn),
        FCollisionShape::MakeSphere(AlcanceDoPisao), Parametros);
    // Relativo ao monge, no referencial dele: X para a frente, Y para a direita.
    const FVector Frente = Dono->GetActorForwardVector().GetSafeNormal2D();
    const FVector Direita = Dono->GetActorRightVector().GetSafeNormal2D();
    for (const FOverlapResult& Sobreposto : Sobrepostos)
    {
        const AActor* Outro = Sobreposto.GetActor();
        const UPDSComponenteCombate* Combate = Outro ? Outro->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!Combate || Combate->Lado == Lado || !Combate->EstaVivo() || Combate->Estado != EPDSEstado::Caido
            || !AguentaPisao(Combate->PisoesNestaQueda))
        {
            continue;
        }
        const FVector Rumo = Outro->GetActorLocation() - Dono->GetActorLocation();
        Saida.push_back(FPlano{ static_cast<float>(FVector::DotProduct(Rumo, Frente)),
                                static_cast<float>(FVector::DotProduct(Rumo, Direita)) });
    }
    return Saida;
}

void UPDSComponenteCombate::AtualizarCorrida(float DeltaTime)
{
    UCharacterMovementComponent* Movimento = GetMovimento();
    if (Lado != EPDSLado::Jogador || !Movimento)
    {
        return;
    }
    if (VelocidadeDeAndar < 0.f)
    {
        VelocidadeDeAndar = Movimento->MaxWalkSpeed;
    }
    // O monge pode ser trocado depois do BeginPlay (a escolha): a razão segue a linha dele.
    if (LutadorDaCorrida != Lutador)
    {
        LutadorDaCorrida = Lutador;
        RazaoDeCorrida = 1.f;
        const UWorld* Mundo = GetWorld();
        const UPDSSubsistemaLuta* Luta = Mundo ? Mundo->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
        if (const FLutador* Linha = Luta ? Luta->AcharLutador(Lutador) : nullptr)
        {
            RazaoDeCorrida = RazaoDaCorrida(*Linha);
        }
    }
    // Encostado no limite da arena ou do grupo, o analógico cheio não anda: o diretor devolve o monge com
    // SetActorLocation a cada quadro e a Velocity do movimento fica. Mais de 0,15 s empurrando sem andar de verdade
    // (um quarto do andar) e ele não corre: sem poeira, sem ciclo de correr no lugar, sem investida saindo parada. A
    // folga deixa a arrancada (a aceleração do movimento) começar a corrida no tempo de sempre.
    bool bAndando = true;
    if (const AActor* DonoDaCorrida = GetOwner())
    {
        const FVector Agora = DonoDaCorrida->GetActorLocation();
        const bool bMoveu = !bTemPosicaoDaCorrida || DeltaTime <= 0.f
            || FVector::Dist2D(Agora, PosicaoDaCorrida) >= 0.25f * VelocidadeDeAndar * DeltaTime;
        TempoSemAndar = (bMoveu || ForcaDoEmpurrao < PDS::Regras::ForcaParaCorrer) ? 0.f : TempoSemAndar + DeltaTime;
        PosicaoDaCorrida = Agora;
        bTemPosicaoDaCorrida = true;
        bAndando = TempoSemAndar <= 0.15f;
    }
    if (AvancarCorrida(Corrida, ForcaDoEmpurrao, PodeAndar() && !EstaNoAr() && bAndando, DeltaTime))
    {
        AoMudarCorrida.Broadcast(Corrida.Correndo);
    }
    Movimento->MaxWalkSpeed = VelocidadeDoMonge(VelocidadeDeAndar, RazaoDeCorrida, Corrida.Correndo,
        PDS::Regras::EstaNaFuria(Furia));
}

void UPDSComponenteCombate::Especial()
{
    // LT + RT: a Fúria (chi cheio), de qualquer jeito que o monge esteja de pé e livre.
    if (bSegurandoFuria && Lado == EPDSLado::Jogador)
    {
        if (Estado == EPDSEstado::Livre && ComecarFuria(Furia, Combo, bChiInfinito, FuriaExtra))
        {
            // A rapidez da Fúria entra na velocidade pelo AtualizarCorrida, a cada quadro.
            AoMudarFuria.Broadcast(true);
        }
        else if (Estado == EPDSEstado::Livre && !PDS::Regras::EstaNaFuria(Furia))
        {
            NegarEspecial();     // sem o chi cheio: o jogador ouve por que não saiu
        }
        return;
    }

    // A direção escolhe qual dos três poderes (o que ainda está trancado sai como o primeiro).
    FName IdDoPoder(TEXT("especial"));
    // Para onde o poder sai: "frente" vai para a mira; "trás" volta para onde o monge olhava antes de virar (o golpe
    // sai no inimigo que estava à frente, não de costas para ele); parado, para onde ele olha.
    FVector RumoDoPoder = FVector::ZeroVector;
    if (!Poderes.empty() && GetOwner())
    {
        // O olhar de antes de o monge virar para a mira (ele vira rápido demais para o "trás" sair de outro jeito).
        const FVector Agora = GetOwner()->GetActorForwardVector();
        float OlharX = 0.f;
        float OlharY = 0.f;
        OlharParaOComando(OlharDaMira, static_cast<float>(Agora.X), static_cast<float>(Agora.Y), OlharX, OlharY);
        const FVector Olhar = FVector(OlharX, OlharY, 0.f).GetSafeNormal2D();
        const float Forca = FMath::Min(1.f, static_cast<float>(Mira.Size2D()));
        const float Cosseno = Forca > 0.f ? static_cast<float>(FVector::DotProduct(Mira.GetSafeNormal2D(), Olhar)) : 0.f;
        const EComandoDoPoder Comando = ComandoDoPoder(Cosseno, Forca);
        const std::string Escolhido = EscolherPoder(Poderes, TCHAR_TO_UTF8(*Lutador.ToString()), Comando, FaseDaPartida());
        if (!Escolhido.empty())
        {
            IdDoPoder = FName(UTF8_TO_TCHAR(Escolhido.c_str()));
        }
        RumoDoPoder = Comando == EComandoDoPoder::Frente ? FVector(Mira.GetSafeNormal2D())
            : Comando == EComandoDoPoder::Tras ? Olhar : FVector::ZeroVector;
    }
    const FGolpe* GolpeEspecial = AcharGolpe(IdDoPoder);
    if (!GolpeEspecial)
    {
        return;
    }
    const bool bCancelando = Estado == EPDSEstado::Atacando && bTemGolpe
        && PodeCancelarEmEspecial(GolpeAtual, TempoNoGolpe, bAcertouNoGolpe, bChiInfinito ? ChiMaximo : Combo.Chi, *GolpeEspecial);
    if (Estado != EPDSEstado::Livre && !bCancelando)
    {
        return;
    }
    // Chi cheio: guarda o pedido e tenta o Golpe Conjunto com os outros monges (ou sozinho contra a proteção).
    if (Lado == EPDSLado::Jogador)
    {
        PediuOPoderEm = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;
        bChiCheioAoPedir = bChiInfinito || Combo.Chi >= ChiMaximo;
        UPDSSubsistemaLuta* Luta = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
        if (bChiCheioAoPedir && Luta && Luta->TentarGolpeConjunto())
        {
            return;
        }
    }
    // Perto de um tonto, com chi bastante, o especial vira a finalização de chi.
    if (Estado == EPDSEstado::Livre && TentarFinalizacaoDeChi())
    {
        return;
    }
    // Um Bastão Eco por vez: com o outro no ar, o monge está sem o bastão na mão.
    if (GolpeEspecial->Volta && BastaoNoAr.IsValid())
    {
        NegarEspecial();
        return;
    }
    if (!bChiInfinito && !GastarChi(Combo, GolpeEspecial->Chi))
    {
        NegarEspecial();
        return;
    }
    if (bCancelando)
    {
        InterromperGolpe();
        MudarEstado(EPDSEstado::Livre);
    }
    if (!RumoDoPoder.IsNearlyZero() && GetOwner())
    {
        GetOwner()->SetActorRotation(FRotator(0.f, RumoDoPoder.Rotation().Yaw, 0.f));
    }
    IniciarGolpe(IdDoPoder);
}

void UPDSComponenteCombate::NegarEspecial()
{
    if (Lado != EPDSLado::Jogador)
    {
        return;
    }
    AoEspecialNegado.Broadcast();
    if (SomDoNegado)
    {
        UGameplayStatics::PlaySound2D(this, SomDoNegado);
    }
}

bool UPDSComponenteCombate::EstaComOBastaoNoAr() const
{
    return BastaoNoAr.IsValid();
}

int32 UPDSComponenteCombate::FaseDaPartida() const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    int32 Jogada = Instancia ? Instancia->GetFaseAtual() : 0;
    int32 Alcancada = Instancia ? Instancia->GetFaseAlcancada() : 0;
    // Mapa aberto direto no editor (a instância fica na fase 0): vale a fase do diretor do mapa, sozinha (a sala de
    // treino tem a fase 0: todos os poderes).
    if (Jogada <= 0 && GetWorld())
    {
        if (APDSDiretorDaFase* It = APDSDiretorDaFase::Acordado(GetWorld()))
        {
            Jogada = It->Fase;
            Alcancada = 0;
        }
    }
    return FaseQueLiberaPoderes(Jogada, Alcancada);
}

bool UPDSComponenteCombate::NaSalaDeTreino() const
{
    const UWorld* Mundo = GetWorld();
    if (!Mundo)
    {
        return false;
    }
    const APDSDiretorDaFase* Primeiro = APDSDiretorDaFase::Acordado(Mundo);
    return Primeiro && Primeiro->Fase == 0;
}

TArray<FPDSGolpeDaLista> UPDSComponenteCombate::GetListaDeGolpes() const
{
    TArray<FPDSGolpeDaLista> Saida;
    FString Texto;
    if (!PDSCarregarTabela(Texto, FPaths::Combine(FPaths::ProjectDir(), TEXT("Data"), TEXT("ListaDeGolpes.csv"))))
    {
        UE_LOG(LogPunhos, Error, TEXT("Não consegui ler Data/ListaDeGolpes.csv: a lista sai só com poderes e finalizações."));
    }
    std::vector<std::string> Erros;
    const std::vector<FLinhaDaLista> Linhas = LerListaDeGolpes(std::string(TCHAR_TO_UTF8(*Texto)), Erros);
    for (const std::string& Erro : Erros)
    {
        UE_LOG(LogPunhos, Error, TEXT("ListaDeGolpes.csv: %s"), UTF8_TO_TCHAR(Erro.c_str()));
    }
    // Golpes já vem só deste lutador, com os da tabela dos poderes; as finalizações vêm todas e o núcleo filtra.
    const std::vector<FEntradaDaLista> Lista = MontarListaDeGolpes(Linhas, Poderes, Golpes, Finalizacoes,
        std::string(TCHAR_TO_UTF8(*Lutador.ToString())), FaseDaPartida());
    // O desenho dos botões é o do jogador dono deste monge (o índice do jogador, como no resto do jogo); 0 sem jogador.
    const UPDSInstanciaDoJogo* InstanciaDaLista = UPDSInstanciaDoJogo::Obter(this);
    const APawn* Peao = Cast<APawn>(GetOwner());
    APlayerController* ControleDoDono = Peao ? Cast<APlayerController>(Peao->GetController()) : nullptr;
    const int32 JogadorDaLista = ControleDoDono ? FMath::Max(UGameplayStatics::GetPlayerControllerID(ControleDoDono), 0) : 0;
    const bool bTemDirecional = !InstanciaDaLista || InstanciaDaLista->TemGolpeDirecional(JogadorDaLista);
    for (const FEntradaDaLista& Entrada : Lista)
    {
        std::vector<std::vector<std::string>> PassosLidos;
        PassosDoComando(Entrada.Comando, PassosLidos);
        // O golpe direcional (a peça "mira", o analógico direito) só aparece para quem o tem no aparelho: no teclado
        // a linha mostraria "[direcional]", um golpe que ele não consegue dar.
        bool bPedeDirecional = false;
        for (const std::vector<std::string>& PassoLido : PassosLidos)
        {
            for (const std::string& Peca : PassoLido)
            {
                bPedeDirecional = bPedeDirecional || Peca == "mira";
            }
        }
        if (bPedeDirecional && !bTemDirecional)
        {
            continue;
        }
        FPDSGolpeDaLista Novo;
        Novo.Grupo = static_cast<EPDSGrupoDaLista>(Entrada.Grupo);
        Novo.Nome = FText::FromString(UTF8_TO_TCHAR(Entrada.Nome.c_str()));
        // A descrição e o comando vêm da tabela (já traduzida) ou são montados no núcleo (já no idioma do jogo).
        Novo.Descricao = FText::FromString(UTF8_TO_TCHAR(Entrada.Descricao.c_str()));
        Novo.bLiberado = Entrada.Liberado;
        Novo.Capitulo = Entrada.Capitulo;
        const FText ComMarcas = FText::FromString(UTF8_TO_TCHAR(ComandoComMarcas(Entrada.Comando).c_str()));
        Novo.ComandoNoAparelho = InstanciaDaLista ? InstanciaDaLista->TrocarMarcasDeBotao(ComMarcas, JogadorDaLista) : ComMarcas;
        for (const std::vector<std::string>& PassoLido : PassosLidos)
        {
            FPDSPassoDoComando Passo;
            for (const std::string& Peca : PassoLido)
            {
                Passo.Pecas.Add(FName(UTF8_TO_TCHAR(Peca.c_str())));
            }
            Novo.Passos.Add(Passo);
        }
        Saida.Add(Novo);
    }
    return Saida;
}

TArray<FName> UPDSComponenteCombate::GetPoderesLiberados() const
{
    TArray<FName> Saida;
    for (const std::string& Golpe : PoderesLiberados(Poderes, TCHAR_TO_UTF8(*Lutador.ToString()), FaseDaPartida()))
    {
        Saida.Add(FName(UTF8_TO_TCHAR(Golpe.c_str())));
    }
    return Saida;
}

bool UPDSComponenteCombate::TemOQuePrecisa(FName Poder) const
{
    const FGolpe* Golpe = AcharGolpe(Poder);
    return Golpe && (bChiInfinito || GetChi() >= Golpe->Chi) && !(Golpe->Volta && EstaComOBastaoNoAr());
}

void UPDSComponenteCombate::AtualizarFuria(float DeltaTime)
{
    // O chi não enche na Fúria, venha de onde vier (esquiva, aparar, finalização, pergaminho, armadilha).
    SegurarChiNaFuria(Combo, Furia);
    if (AvancarFuria(Furia, DeltaTime))
    {
        AoMudarFuria.Broadcast(false);
    }
}

void UPDSComponenteCombate::PararFuria()
{
    if (EncerrarFuria(Furia))
    {
        AoMudarFuria.Broadcast(false);
    }
}

// Golpe que atravessa (Garra Flamejante): a cápsula deixa de bater nos outros lutadores enquanto ele dura.
void UPDSComponenteCombate::AtualizarAtravessar()
{
    // Golpe que atravessa, preso (colado no captor), voando arremessado (passa por cima de quem atropela) e o par da
    // finalização (o contato da animação fica mais perto que as duas cápsulas deixam).
    const bool bDeve = (Estado == EPDSEstado::Atacando && bTemGolpe && GolpeAtual.Atravessa)
        || Estado == EPDSEstado::Agarrado || Estado == EPDSEstado::Arremessado
        || (Estado == EPDSEstado::Finalizando && !bNoConjunto) || Estado == EPDSEstado::Finalizado;
    if (bDeve == bAtravessando)
    {
        return;
    }
    bAtravessando = bDeve;
    if (ACharacter* Personagem = GetPersonagem())
    {
        if (UCapsuleComponent* Capsula = Personagem->GetCapsuleComponent())
        {
            // O inimigo morto deixa os lutadores passarem (APDSInimigo::QuandoMorrer); o monge renasce e volta a bater.
            const ECollisionResponse SemAtravessar = Lado == EPDSLado::Inimigo && !EstaVivo() ? ECR_Ignore : ECR_Block;
            Capsula->SetCollisionResponseToChannel(ECC_Pawn, bDeve ? ECR_Overlap : SemAtravessar);
        }
    }
}

void UPDSComponenteCombate::DefinirDefesa(bool bDefender)
{
    bDefesaSegura = bDefender && Lado == EPDSLado::Jogador;
    // RB com direção: esquiva em vez de defesa.
    if (bDefender && Lado == EPDSLado::Jogador && Mira.SizeSquared() >= FMath::Square(LimiarDoDirecional) && Esquivar(Mira))
    {
        return;
    }
    if (bDefender && Estado == EPDSEstado::Livre)
    {
        MudarEstado(EPDSEstado::Defendendo);
        // Só o monge apara: o instante em que a defesa começa abre a janela (se não está apertando sem parar).
        if (Lado == EPDSLado::Jogador)
        {
            ApertouDefesa(EstadoDoAparar);
        }
    }
    else if (!bDefender && Estado == EPDSEstado::Defendendo)
    {
        MudarEstado(EPDSEstado::Livre);
    }
}

bool UPDSComponenteCombate::IniciarGolpe(FName Golpe)
{
    const bool bEmendando = Estado == EPDSEstado::Atacando;
    if (Estado != EPDSEstado::Livre && !bEmendando)
    {
        return false;
    }
    const FGolpe* Dados = AcharGolpe(Golpe);
    if (!Dados)
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: o lutador '%s' não tem o golpe '%s' em Data/Golpes.csv."),
            *GetNameSafe(GetOwner()), *Lutador.ToString(), *Golpe.ToString());
        return false;
    }

    GolpeAtual = *Dados;
    bTemGolpe = true;
    TempoNoGolpe = 0.f;
    bAcertouNoGolpe = false;
    bSocoGuardado = false;
    ++NumeroDoGolpe;
    bArmaGastaNoGolpe = false;
    bDisparouNoGolpe = false;
    ProximoTique = GolpeAtual.Inicio;
    AtingidosNoTique.Reset();
    VasosNoGolpe.Reset();
    bTextoDoGolpeDado = false;
    MudarEstado(EPDSEstado::Atacando);

    const TObjectPtr<UAnimMontage>* Montagem = Montagens.Find(Golpe);
    if (Montagem && *Montagem)
    {
        TocarMontagem(*Montagem, GolpeAtual.Total);
        MontagemDoGolpe = *Montagem;
        InstanteDoGolpe = InstanteDoAcerto.FindRef(Golpe);
        bRitmoDoPreparo = InstanteDoGolpe > 0.f;
        if (bRitmoDoPreparo) { AjustarRitmoDoGolpe(true); }
    }
    else
    {
        UE_LOG(LogPunhos, Verbose, TEXT("%s: golpe '%s' sem montagem."), *GetNameSafe(GetOwner()), *Golpe.ToString());
    }
    const ACharacter* Corpo = Cast<ACharacter>(GetOwner());
    if (const TObjectPtr<UNiagaraSystem>* Carga = CargaDoGolpe.Find(Golpe); Carga && *Carga && Corpo && Corpo->GetMesh())
    {
        UPDSInstanciaDoJogo::EscalarEfeito(UNiagaraFunctionLibrary::SpawnSystemAttached(*Carga, Corpo->GetMesh(), OssoDoProjetil,
            FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true));
    }
    if (const TObjectPtr<USoundBase>* Som = SomDaCarga.Find(Golpe); Som && *Som && Corpo)
    {
        UGameplayStatics::PlaySoundAtLocation(this, *Som, Corpo->GetActorLocation());
    }
    AoIniciarGolpe.Broadcast(Golpe, GolpeAtual.Chi > 0);
    // O especial do monge anuncia o nome (o "Sopro do Dragão" salta em cima dele).
    if (GolpeAtual.Chi > 0 && Lado == EPDSLado::Jogador && !GolpeAtual.Nome.empty())
    {
        if (UPDSSubsistemaLuta* Luta = GetWorld()->GetSubsystem<UPDSSubsistemaLuta>())
        {
            Luta->Anunciar(EPDSAnuncio::Especial, FText::FromString(UTF8_TO_TCHAR(GolpeAtual.Nome.c_str())).ToUpper(), GetOwner());
        }
    }
    return true;
}

void UPDSComponenteCombate::Restaurar()
{
    InterromperGolpe();
    PararFuria();
    Vida = VidaMaxima;
    Combo = FCombo();
    ZerarPostura(Postura);
    Intocavel = 0.f;
    bFoiFinalizado = false;
    bMorteNoRoteiro = false;
    MudarEstado(EPDSEstado::Livre);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->GravityScale = GravidadeNormal;
    }
}

void UPDSComponenteCombate::CarregarEstado(float NovaVida, int32 NovoChi, int64 NovosPontos)
{
    Vida = FMath::Clamp(NovaVida, 1.f, VidaMaxima);
    Combo.Chi = FMath::Clamp(NovoChi, 0, ChiMaximo);
    Combo.Pontos = FMath::Max<int64>(0, NovosPontos);
    PontosNoComecoDaFase = Combo.Pontos;     // os pontos trazidos não contam para a ficha desta fase
}

void UPDSComponenteCombate::ZerarFichaDaFase()
{
    // O índice do jogador fica: a dupla usa durante a luta.
    const int IndiceDoJogador = Ficha.Jogador;
    Ficha = PDS::Regras::FFichaDaFase();
    Ficha.Jogador = IndiceDoJogador;
    PontosNoComecoDaFase = Combo.Pontos;
}

PDS::Regras::FFichaDaFase UPDSComponenteCombate::FichaComPontos() const
{
    PDS::Regras::FFichaDaFase Saida = Ficha;
    Saida.Pontos = FMath::Max<int64>(0, Combo.Pontos - PontosNoComecoDaFase);
    return Saida;
}

FPDSFichaDaFase UPDSComponenteCombate::GetFichaDaFase() const
{
    const PDS::Regras::FFichaDaFase Dela = FichaComPontos();
    FPDSFichaDaFase Saida;
    Saida.Jogador = Dela.Jogador;
    Saida.Pontos = Dela.Pontos;
    Saida.Inimigos = Dela.Inimigos;
    Saida.Finalizacoes = Dela.Finalizacoes;
    Saida.MaiorCombo = Dela.MaiorCombo;
    Saida.NotaMaxima = static_cast<EPDSNotaDeEstilo>(FMath::Clamp(Dela.NotaMaxima, 0, PDS::Regras::NumeroDeNotas - 1));
    Saida.DanoLevado = Dela.DanoLevado;
    Saida.Quedas = Dela.Quedas;
    Saida.Levantou = Dela.Levantou;
    Saida.EsquivasPerfeitas = Dela.EsquivasPerfeitas;
    Saida.Armadilhas = Dela.Armadilhas;
    Saida.Duplas = Dela.Duplas;
    Saida.Aparos = Dela.Aparos;
    Saida.BonusDeEstilo = Dela.BonusDeEstilo;
    return Saida;
}

void UPDSComponenteCombate::Renascer()
{
    InterromperGolpe();
    PararFuria();
    SoltarPreso();
    Captor.Reset();
    Vida = VidaMaxima;
    Combo.Chi = FMath::Max(Combo.Chi, ChiAoRenascer);
    Combo.Contagem = 0;
    Combo.Tempo = 0.f;
    Intocavel = InvulneravelAoRenascer;
    ZerarPostura(Postura);
    bFoiFinalizado = false;
    bMorteNoRoteiro = false;
    MudarEstado(EPDSEstado::Livre);
    // Volta limpo: sem o sangue e a queima da vida de antes.
    if (UPDSComponenteSangue* Sangue = GetOwner() ? GetOwner()->FindComponentByClass<UPDSComponenteSangue>() : nullptr)
    {
        Sangue->LimparDoCorpo();
    }
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->GravityScale = GravidadeNormal;
        Movimento->StopMovementImmediately();
    }
}

void UPDSComponenteCombate::GanharPontos(int32 Quantos)
{
    Combo.Pontos += FMath::Max(0, Quantos);
}

void UPDSComponenteCombate::PegarItem(EItem Item)
{
    PDS::Regras::PegarItem(Item, Vida, VidaMaxima, Combo);
}

void UPDSComponenteCombate::Recompor()
{
    InterromperGolpe();
    SoltarPreso();
    MudarEstado(EPDSEstado::Livre);
    if (UCharacterMovementComponent* Movimento = GetMovimento())
    {
        Movimento->GravityScale = GravidadeNormal;
        Movimento->StopMovementImmediately();
    }
}

void UPDSComponenteCombate::InterromperGolpe()
{
    if (bTemGolpe)
    {
        if (ACharacter* Personagem = GetPersonagem())
        {
            Personagem->StopAnimMontage();
        }
    }
    bTemGolpe = false;
    bSocoGuardado = false;
    bRitmoDoPreparo = false;
    TempoNoGolpe = 0.f;
    AtingidosNoTique.Reset();
    VasosNoGolpe.Reset();
}

void UPDSComponenteCombate::TocarMontagem(UAnimMontage* Montagem, float Duracao)
{
    ACharacter* Personagem = GetPersonagem();
    if (!Personagem || !Montagem)
    {
        return;
    }
    // A tabela manda no tempo: a montagem acelera ou desacelera para durar o "Total" do golpe.
    const float Comprimento = Montagem->GetPlayLength();
    const float Velocidade = (Duracao > UE_KINDA_SMALL_NUMBER && Comprimento > UE_KINDA_SMALL_NUMBER) ? Comprimento / Duracao : 1.f;
    Personagem->PlayAnimMontage(Montagem, Velocidade);
}

void UPDSComponenteCombate::TocarTranco(EReacaoDoCorpo Qual)
{
    const TArray<TObjectPtr<UAnimMontage>>& Lista = Qual == EReacaoDoCorpo::Costas ? TrancosNasCostas
        : Qual == EReacaoDoCorpo::Forte ? TrancosFortes : TrancosLeves;
    UltimoTranco = ProximaReacao(UltimoTranco, Lista.Num());
    TrancoAtual = UltimoTranco >= 0 ? Lista[UltimoTranco] : MontagemAtingido;
    const ACharacter* Personagem = GetPersonagem();
    UAnimInstance* Animacao = Personagem && Personagem->GetMesh() ? Personagem->GetMesh()->GetAnimInstance() : nullptr;
    if (Animacao && TrancoAtual)
    {
        Animacao->Montage_PlayWithBlendIn(TrancoAtual, FAlphaBlendArgs(0.f), 1.f, EMontagePlayReturnType::MontageLength, EntradaDaReacao);
    }
}

void UPDSComponenteCombate::Tremer()
{
    ACharacter* Personagem = GetPersonagem();
    if (QuadroDaTremida < 0 || !Personagem || !Personagem->GetMesh() || !GetWorld())
    {
        return;
    }
    const float Resta = FMath::Max(0.f, GetWorld()->GetTimerManager().GetTimerRemaining(TimerCongelamento));
    const float Fora = TremidaDoImpacto(QuadroDaTremida, Resta, PausaDaTremida, DanoDaTremida);
    const FVector NoCorpo = Personagem->GetActorTransform().InverseTransformVectorNoScale(DirecaoDoUltimoAcerto * Fora);
    Personagem->GetMesh()->SetRelativeLocation(Personagem->GetBaseTranslationOffset() + NoCorpo);
    QuadroDaTremida = Resta > 0.f ? QuadroDaTremida + 1 : -1;
}

void UPDSComponenteCombate::AjustarRitmoDoGolpe(bool bAntesDoAcerto)
{
    const ACharacter* Personagem = GetPersonagem();
    UAnimInstance* Animacao = Personagem && Personagem->GetMesh() ? Personagem->GetMesh()->GetAnimInstance() : nullptr;
    if (Animacao && MontagemDoGolpe)
    {
        Animacao->Montage_SetPlayRate(MontagemDoGolpe,
            RitmoDaMontagem(GolpeAtual, MontagemDoGolpe->GetPlayLength(), InstanteDoGolpe, bAntesDoAcerto));
    }
}

void UPDSComponenteCombate::TocarPose()
{
    const FPDSPose* Pose = Poses.Find(Estado);
    if (!PoseAtual && !(Pose && Pose->Montagem))
    {
        return;
    }
    const ACharacter* Personagem = GetPersonagem();
    UAnimInstance* Animacao = Personagem && Personagem->GetMesh() ? Personagem->GetMesh()->GetAnimInstance() : nullptr;
    if (!Animacao)
    {
        return;
    }
    if (Pose && Pose->Montagem)
    {
        PoseAtual = Pose->Montagem;
        Animacao->Montage_Play(PoseAtual, Pose->Ritmo);
        return;
    }
    Animacao->Montage_Stop(PoseAtual->BlendOut.GetBlendTime(), PoseAtual);
    PoseAtual = nullptr;
}

// ── Tique ────────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCombate::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    Tremer();
    if (bPoseDepoisDaPausa && !GetWorld()->GetTimerManager().IsTimerActive(TimerCongelamento))
    {
        bPoseDepoisDaPausa = false;
        TocarPose();
    }

    // DeltaTime já vem multiplicado pelo CustomTimeDilation do dono: no congelamento de acerto, tudo aqui
    // anda devagar junto com a animação.
    TempoNoEstado += DeltaTime;
    AvancarCombo(Combo, DeltaTime);
    Intocavel = FMath::Max(0.f, Intocavel - DeltaTime);
    AvancarDupla(Dupla, DeltaTime);
    const UPDSSubsistemaLuta* LutaDoTique = GetWorld() ? GetWorld()->GetSubsystem<UPDSSubsistemaLuta>() : nullptr;
    // A Fúria não se gasta numa cena da história (nem no resultado): ligada antes da cena, volta inteira com a luta.
    if (!LutaDoTique || !LutaDoTique->HistoriaRodando())
    {
        AtualizarFuria(DeltaTime);
    }
    AtualizarCorrida(DeltaTime);
    AtualizarEsquiva(DeltaTime);
    AvancarAparar(EstadoDoAparar, DeltaTime);
    AvancarPostura(Postura, DeltaTime);
    AvancarAperto(Aperto, DeltaTime);
    if (bDefesaSegura && Estado == EPDSEstado::Livre)
    {
        MudarEstado(EPDSEstado::Defendendo);
    }
    AtualizarProvocacao(DeltaTime);
    if (Lado == EPDSLado::Jogador && GetOwner())
    {
        const FVector Olhar = GetOwner()->GetActorForwardVector();
        AnotarOlharDaMira(OlharDaMira, static_cast<float>(Mira.X), static_cast<float>(Mira.Y), static_cast<float>(Olhar.X),
                          static_cast<float>(Olhar.Y), DeltaTime);
    }
    // O estilo para nas cenas da história e na cena final do chefe: nem cai parado nem junta bônus sem luta.
    if (Lado == EPDSLado::Jogador)
    {
        const bool bEmCena = LutaDoTique && (LutaDoTique->HistoriaRodando() || LutaDoTique->CenaFinalRodando());
        if (!bEmCena && AvancarEstilo(Estilo, DeltaTime))
        {
            AoMudarNota.Broadcast(GetNotaDeEstilo());
        }
    }

    if (Estado == EPDSEstado::Atacando)
    {
        AtualizarGolpe(DeltaTime);
    }
    else if (Estado == EPDSEstado::Agarrando)
    {
        AtualizarAgarrao(DeltaTime);
    }
    else if (Estado == EPDSEstado::Finalizando && bComRoteiro)
    {
        AvancarFinalizacao(DeltaTime);
    }
    AtualizarCorpo();
    AtualizarAtravessar();
}

void UPDSComponenteCombate::AtualizarGolpe(float DeltaTime)
{
    if (!bTemGolpe)
    {
        MudarEstado(EPDSEstado::Livre);
        return;
    }
    TempoNoGolpe += DeltaTime;
    const EFaseDoGolpe Fase = FaseNoTempo(GolpeAtual, TempoNoGolpe);
    if (bRitmoDoPreparo && Fase != EFaseDoGolpe::Preparo)
    {
        bRitmoDoPreparo = false;
        AjustarRitmoDoGolpe(false);
    }

    // Projétil: sai uma vez, na hora do "Inicio". O projétil não tem fase ativa (Ativo = 0 na tabela).
    if (GolpeAtual.Tipo == ETipoGolpe::Projetil && !bDisparouNoGolpe && TempoNoGolpe >= GolpeAtual.Inicio)
    {
        bDisparouNoGolpe = true;
        Disparar();
    }

    if (Fase == EFaseDoGolpe::Ativo)
    {
        // Avanço (investida): o lutador anda para a frente enquanto o golpe está ativo.
        if (GolpeAtual.Avanco > 0.f)
        {
            if (UCharacterMovementComponent* Movimento = GetMovimento())
            {
                const FVector Frente = GetOwner()->GetActorForwardVector();
                Movimento->Velocity.X = Frente.X * GolpeAtual.Avanco;
                Movimento->Velocity.Y = Frente.Y * GolpeAtual.Avanco;
            }
        }
        // Golpe que repete (o giro do Shen) reabre a lista de atingidos a cada tique.
        if (GolpeAtual.Repete > 0.f && TempoNoGolpe >= ProximoTique)
        {
            AtingidosNoTique.Reset();
            ProximoTique += GolpeAtual.Repete;
        }
        if (GolpeAtual.Tipo != ETipoGolpe::Projetil)
        {
            ProcurarAcertos();
        }
    }
    else if (bSocoGuardado && PodeEmendar(GolpeAtual, TempoNoGolpe, bAcertouNoGolpe))
    {
        IniciarGolpe(IdDaChave(GolpeAtual.Proximo));
    }
    else if (Fase == EFaseDoGolpe::Terminado)
    {
        bTemGolpe = false;
        MudarEstado(EPDSEstado::Livre);
    }
}

void UPDSComponenteCombate::ProcurarAcertos()
{
    ACharacter* Atacante = GetPersonagem();
    UWorld* Mundo = GetWorld();
    if (!Atacante || !Mundo)
    {
        return;
    }

    // Caixa do golpe, como no protótipo: do pé (menos 30 cm) até a "Altura", e do corpo até o "Alcance" na frente
    // (ou dos dois lados). O centro do ator é o meio da cápsula.
    const float MeiaAlturaDaCapsula = Atacante->GetCapsuleComponent() ? Atacante->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 90.f;
    const FVector Frente = Atacante->GetActorForwardVector().GetSafeNormal2D();
    const float Pe = static_cast<float>(Atacante->GetActorLocation().Z) - MeiaAlturaDaCapsula;
    const float Fundo = Pe - 30.f;
    const float Topo = Pe + GolpeAtual.Altura;
    const bool bComArma = BateComArma();
    // Os golpes de frente crescem com o tamanho do lutador; os de em volta (a pisada) ficam com o raio da tabela.
    const float Tamanho = GolpeAtual.DosDoisLados ? 1.f : FMath::Max(1.f, EscalaDoAlcance);
    const float Alcance = GolpeAtual.Alcance * Tamanho + (bComArma ? ArmaSegurada.Alcance : 0.f);
    const float MeioComprimento = GolpeAtual.DosDoisLados ? Alcance : Alcance * 0.5f;
    FVector Centro = Atacante->GetActorLocation() + (GolpeAtual.DosDoisLados ? FVector::ZeroVector : Frente * MeioComprimento);
    Centro.Z = (Fundo + Topo) * 0.5f;
    const FVector MeiaCaixa(MeioComprimento, LarguraDoAcerto * 0.5f, (Topo - Fundo) * 0.5f);
    const FQuat Giro = FRotator(0.f, Atacante->GetActorRotation().Yaw, 0.f).Quaternion();

    TArray<FOverlapResult> Sobrepostos;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSAcerto), false, Atacante);
    // Pawn (lutadores) e WorldDynamic (os vasos quebráveis).
    FCollisionObjectQueryParams Tipos(ECC_Pawn);
    Tipos.AddObjectTypesToQuery(ECC_WorldDynamic);
    Mundo->OverlapMultiByObjectType(Sobrepostos, Centro, Giro, Tipos, FCollisionShape::MakeBox(MeiaCaixa), Parametros);

    bool bAcertouAlguem = false;
    for (const FOverlapResult& Sobreposto : Sobrepostos)
    {
        AActor* AlvoAtor = Sobreposto.GetActor();
        if (!AlvoAtor || AtingidosNoTique.Contains(AlvoAtor))
        {
            continue;
        }
        // Vaso: só o golpe do monge quebra; não conta como acerto (nem congela, nem enche chi). Um golpe conta uma vez
        // na urna, mesmo o giro que pega em vários tiques (a urna pede três golpes, não três tiques).
        if (APDSVaso* Vaso = Cast<APDSVaso>(AlvoAtor))
        {
            AtingidosNoTique.Add(AlvoAtor);
            if (!VasosNoGolpe.Contains(AlvoAtor))
            {
                VasosNoGolpe.Add(AlvoAtor);
                Vaso->Acertar(Atacante, Lado == EPDSLado::Jogador);
            }
            continue;
        }
        // O sino do portão: como o vaso, não conta como acerto, e um golpe é um toque.
        if (APDSSinoDoPortao* Sino = Cast<APDSSinoDoPortao>(AlvoAtor))
        {
            AtingidosNoTique.Add(AlvoAtor);
            if (!VasosNoGolpe.Contains(AlvoAtor))
            {
                VasosNoGolpe.Add(AlvoAtor);
                Sino->Bater(Lado == EPDSLado::Jogador);
            }
            continue;
        }
        // A roda da comporta, igual.
        if (APDSRodaDaComporta* Roda = Cast<APDSRodaDaComporta>(AlvoAtor))
        {
            AtingidosNoTique.Add(AlvoAtor);
            if (!VasosNoGolpe.Contains(AlvoAtor))
            {
                VasosNoGolpe.Add(AlvoAtor);
                Roda->Bater(Lado == EPDSLado::Jogador);
            }
            continue;
        }
        // O selo da porta da Torre quer saber que golpe foi.
        if (APDSSeloDaPorta* Selo = Cast<APDSSeloDaPorta>(AlvoAtor))
        {
            AtingidosNoTique.Add(AlvoAtor);
            if (!VasosNoGolpe.Contains(AlvoAtor))
            {
                VasosNoGolpe.Add(AlvoAtor);
                if (Lado == EPDSLado::Jogador)
                {
                    Selo->Bater(PDS::Regras::QueGolpeE(GolpeAtual), this);
                }
            }
            continue;
        }
        // Lutador: só a cápsula conta. A malha (perfil CharacterMesh, tipo Pawn) com Physics Asset também responde ao
        // overlap, e um braço fora do eixo dentro da caixa contaria como acerto.
        if (Sobreposto.GetComponent() != AlvoAtor->GetRootComponent())
        {
            continue;
        }
        UPDSComponenteCombate* AlvoCombate = AlvoAtor->FindComponentByClass<UPDSComponenteCombate>();
        if (!AlvoCombate || AlvoCombate == this || AlvoCombate->Lado == Lado || !AlvoCombate->EstaVivo())
        {
            continue;
        }
        // Caído no chão não apanha (como no protótipo), menos do pisão; quem está no ar apanha: é o malabarismo.
        // O pisão só pega o caído (não quem já levanta) e só até o limite de pisões da queda.
        const bool bPisao = GolpeAtual.Id == IdDoPisao;
        const bool bAlvoNoChao = AlvoCombate->GetEstado() == EPDSEstado::Caido || AlvoCombate->GetEstado() == EPDSEstado::Levantando;
        if (bPisao ? (AlvoCombate->GetEstado() != EPDSEstado::Caido || !AguentaPisao(AlvoCombate->PisoesNestaQueda)) : bAlvoNoChao)
        {
            continue;
        }
        // Quem eu seguro não apanha dos meus golpes (o soco segurando é arremesso); do parceiro, apanha e se solta.
        if (AlvoCombate->Captor.Get() == this)
        {
            continue;
        }
        AtingidosNoTique.Add(AlvoAtor);

        // O giro derruba só no último tique.
        const bool bUltimoTique = GolpeAtual.Repete <= 0.f || ProximoTique >= GolpeAtual.Inicio + GolpeAtual.Ativo - 0.01f;
        FAcertoEntrada Entrada = GolpeNaFuria(bComArma ? AcertoDaArma(ArmaSegurada) : AcertoDoGolpe(GolpeAtual), Furia);
        // A arma que derruba (o jarro) derruba com qualquer golpe; sem ela, vale o do golpe.
        Entrada.Derruba = (bComArma && Entrada.Derruba) || GolpeAtual.Derruba || (GolpeAtual.DerrubaNoFim && bUltimoTique);
        // Com a arma, o golpe que lança ainda lança: o terceiro soco abre o malabarismo como sem ela.
        if (bComArma)
        {
            Entrada.Lanca = GolpeAtual.Lanca;
        }
        Entrada.LadoDaOrigem = Lado == EPDSLado::Jogador ? ELado::Jogador : ELado::Inimigo;
        Entrada.Dano *= MultiplicadorDeDano;
        const bool bNoContra = Lado == EPDSLado::Jogador && EmContra(Esquiva);
        if (bNoContra)
        {
            Entrada = GolpeNoContra(Entrada, Esquiva);
        }

        // Ataque em dupla: a conta vai numa cópia e só fica se o golpe passou (defendido não conta). O parceiro é o
        // monge do golpe anterior (a faísca nas cores dos dois), lido antes de a conta trocar o último.
        FDupla DuplaDepois = AlvoCombate->Dupla;
        const int32 Parceiro = AlvoCombate->Dupla.UltimoJogador;
        FAcertoEmDupla EmDupla;
        const bool bAlvoNoAr = AlvoCombate->Estado == EPDSEstado::Lancado || AlvoCombate->EstaNoAr();
        // O lançamento da dupla só tira do chão: o chefe, a armadura, o firme e o pisão não voam, e quem já está no
        // ar segue o malabarismo e a cravada (senão o quarto golpe relançaria a 1300 em vez de cravar).
        const bool bDuplaSemLancar = AlvoCombate->bChefe || AlvoCombate->bArmadura || AlvoCombate->bFirme || bPisao
            || bAlvoNoAr;
        if (Lado == EPDSLado::Jogador)
        {
            EmDupla = AnotarGolpeNaDupla(DuplaDepois, Ficha.Jogador);
            Entrada = GolpeEmDupla(Entrada, EmDupla, bDuplaSemLancar);
        }

        Entrada.NoChao = bPisao;
        // O monge no ar que derruba um inimigo no ar o crava no chão (Nucleo/PDSQuique.h).
        if (Lado == EPDSLado::Jogador)
        {
            Entrada.Crava = CravaNoChao(AlvoCombate->Quique, EstaNoAr(),
                Entrada.Derruba && GolpeAtual.Id == GolpeQueCrava, bAlvoNoAr);
        }
        const FAcertoResultado Resultado = AlvoCombate->ReceberGolpe(Entrada, Atacante);
        if (bPisao)
        {
            ++AlvoCombate->PisoesNestaQueda;
            if (AlvoCombate->Estado == EPDSEstado::Caido)
            {
                AlvoCombate->TempoNoEstado = FMath::Min(AlvoCombate->TempoNoEstado, DuracaoCaido - ChaoDepoisDoPisao);
            }
        }
        // Aparado: este golpe acabou (quem bateu cambaleia) e não pega mais ninguém.
        if (Resultado.Aparado)
        {
            break;
        }
        // Esquivado, intocável ou chefe protegido: o golpe passa sem pegar (aguentou com dano 0). Não conta acerto,
        // combo, chi, estilo, emenda nem congela; o brilho da proteção já saiu no AoReceber de quem apanhou.
        if (Resultado.Reacao == EReacao::Aguentou && Resultado.DanoAplicado <= 0.f)
        {
            continue;
        }
        bAcertouNoGolpe = true;
        bAcertouAlguem = true;

        if (Lado == EPDSLado::Jogador && Resultado.Reacao != EReacao::Bloqueou)
        {
            SomarAcerto(Resultado.DanoAplicado, !PDS::Regras::EstaNaFuria(Furia));
            RegistrarEstilo(bNoContra ? EAcaoDeEstilo::Contra : AcaoDoAcerto(GolpeAtual, Resultado.Reacao));
        }
        // Só o golpe que tirou vida sobe a corrente (esquivado, intocável ou chefe protegido devolvem dano 0).
        if (Lado == EPDSLado::Jogador && Resultado.Reacao != EReacao::Bloqueou && Resultado.DanoAplicado > 0.f)
        {
            AlvoCombate->Dupla = DuplaDepois;
            if (EmDupla.EmDupla)
            {
                RegistrarEstilo(EAcaoDeEstilo::Dupla);
                // A dupla no boneco da sala de treino não conta para a conquista.
                if (!NaSalaDeTreino())
                {
                    UPDSInstanciaDoJogo::MedirPor(this, TEXT("duplas"));
                }
                ++Ficha.Duplas;
                // Lançou: a corrente completou e o inimigo subiu de verdade (morto, ele voa derrubado: sem o sino).
                const bool bLancou = EmDupla.Lanca && !bDuplaSemLancar && Resultado.Reacao == EReacao::Lancado;
                AoGolpeEmDupla.Broadcast(AlvoAtor, EmDupla.Corrente, bLancou, Parceiro);
            }
        }

        // Peso: os dois congelam juntos; o tremor é forte no golpe forte e leve no resto.
        const float Congelamento = Resultado.Forte ? FMath::Max(GolpeAtual.Congela, 0.09f) : GolpeAtual.Congela;
        Congelar(Congelamento);
        AlvoCombate->Congelar(Congelamento);
        if (Lado == EPDSLado::Jogador)
        {
            TremerCamera(Resultado.Forte ? FMath::Max(1.f, GolpeAtual.Tremor) : TremorLeve);
            if (UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>())
            {
                if (Resultado.Forte)
                {
                    Luta->Clarear(EPDSClarao::AcertoForte);
                }
                // O texto do golpe ("LANÇOU!", "VARRIDA") em cima de quem apanhou e ficou de pé para ler; uma vez por
                // golpe (o primeiro que pegou), e nunca em quem defendeu (a guarda segurou: não lançou nada).
                if (!GolpeAtual.Texto.empty() && AlvoCombate->EstaVivo() && Resultado.Reacao != EReacao::Bloqueou
                    && !bTextoDoGolpeDado)
                {
                    bTextoDoGolpeDado = true;
                    Luta->Anunciar(EPDSAnuncio::Golpe, FText::FromString(UTF8_TO_TCHAR(GolpeAtual.Texto.c_str())), AlvoAtor);
                }
            }
        }
        // O especial (custa chi) já foi anunciado ao sair; os tiques dele não contam de novo (o giro acerta 3 vezes).
        GolpeDoUltimoAcerto = GolpeAtual.Chi > 0 ? NAME_None : FName(UTF8_TO_TCHAR(GolpeAtual.Id.c_str()));
        AoAcertar.Broadcast(AlvoAtor, Resultado.DanoAplicado, PDSParaReacao(Resultado.Reacao), AlvoAtor->GetActorLocation());
    }

    // Um uso por golpe que acerta (o giro que acerta três vezes gasta um só).
    if (bComArma && bAcertouAlguem && !bArmaGastaNoGolpe)
    {
        bArmaGastaNoGolpe = true;
        const FName Id(UTF8_TO_TCHAR(ArmaNaMao.Id.c_str()));
        if (GastarArma(ArmaNaMao))
        {
            QuebrarArma();
        }
        else
        {
            AoMudarArma.Broadcast(Id, ArmaNaMao.Usos);
        }
    }

    if (bMostrarAcerto)
    {
        DrawDebugBox(Mundo, Centro, MeiaCaixa, Giro, bAcertouNoGolpe ? FColor::Red : FColor::Green, false, 0.f, 0, 1.5f);
    }
}

void UPDSComponenteCombate::Disparar()
{
    ACharacter* Atirador = GetPersonagem();
    UWorld* Mundo = GetWorld();
    if (!Atirador || !Mundo)
    {
        return;
    }
    const FName Tipo(UTF8_TO_TCHAR(GolpeAtual.Projetil.c_str()));
    TSubclassOf<APDSProjetil> Classe = APDSProjetil::StaticClass();
    if (const TSubclassOf<APDSProjetil>* Escolhida = Projeteis.Find(Tipo))
    {
        if (*Escolhida)
        {
            Classe = *Escolhida;
        }
    }
    else
    {
        UE_LOG(LogPunhos, Warning, TEXT("%s: sem Blueprint para o projétil '%s'; usando o APDSProjetil puro."),
            *GetNameSafe(Atirador), *Tipo.ToString());
    }

    const FVector Frente = Atirador->GetActorForwardVector().GetSafeNormal2D();
    FVector Saida = Atirador->GetActorTransform().TransformPosition(SaidaDoProjetil);
    if (!OssoDoProjetil.IsNone() && Atirador->GetMesh() && Atirador->GetMesh()->DoesSocketExist(OssoDoProjetil))
    {
        Saida = Atirador->GetMesh()->GetSocketLocation(OssoDoProjetil);
    }

    FActorSpawnParameters Parametros;
    Parametros.Owner = Atirador;
    Parametros.Instigator = Atirador;
    Parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    APDSProjetil* Projetil = Mundo->SpawnActor<APDSProjetil>(Classe, Saida, Frente.Rotation(), Parametros);
    if (!Projetil)
    {
        UE_LOG(LogPunhos, Error, TEXT("%s: o projétil '%s' não nasceu."), *GetNameSafe(Atirador), *Tipo.ToString());
        return;
    }
    const ELado LadoDasRegras = Lado == EPDSLado::Jogador ? ELado::Jogador : ELado::Inimigo;
    // O multiplicador de dano (dificuldade do inimigo, chefe na fúria) vale para o tiro também, como para a mão.
    FProjetil Dados = CriarProjetil(GolpeAtual, LadoDasRegras);
    Dados.Dano *= MultiplicadorDeDano;
    // O tiro do inimigo sai da mão dele, alta e de lado: converge para a frente dele, na altura do monge que está ali. Não persegue:
    // quem sai da frente escapa.
    FVector Rumo = Frente;
    if (Lado == EPDSLado::Inimigo && !Projetil->bRenteAoChao)
    {
        const UPDSSubsistemaLuta* Luta = Mundo->GetSubsystem<UPDSSubsistemaLuta>();
        float Perto = TNumericLimits<float>::Max();
        FVector Ponto = FVector::ZeroVector;
        for (const UPDSComponenteCombate* Monge : Luta ? Luta->GetMongesVivos() : TArray<UPDSComponenteCombate*>())
        {
            const FVector Ate = Monge->GetOwner()->GetActorLocation() - Atirador->GetActorLocation();
            const float NaFrente = static_cast<float>(FVector::DotProduct(Ate, Frente));
            if (NaFrente > 0.7f * Ate.Size2D() && NaFrente < Perto)
            {
                Perto = NaFrente;
                Ponto = Atirador->GetActorLocation() + Frente * NaFrente;
                Ponto.Z = Monge->GetOwner()->GetActorLocation().Z;
            }
        }
        const FVector NoChao = FVector(Ponto.X - Saida.X, Ponto.Y - Saida.Y, 0.f);
        if (Perto < TNumericLimits<float>::Max() && FVector::DotProduct(NoChao, Frente) > 100.f)
        {
            Rumo = NoChao.GetSafeNormal();
            Rumo.Z = SubidaDoTiro(static_cast<float>(Saida.Z), static_cast<float>(Ponto.Z), static_cast<float>(NoChao.Size()));
        }
    }
    Projetil->Iniciar(Dados, this, Rumo);
    if (Dados.Volta)
    {
        BastaoNoAr = Projetil;
    }
}

void UPDSComponenteCombate::RegistrarAcertoSemChi(AActor* Alvo, const FAcertoResultado& Resultado, bool bDoGolpeAtual,
    bool bEspecial)
{
    // Só o tiro do golpe que ainda corre libera emendar: o que chega depois não vale para o soco que errou.
    if (bDoGolpeAtual && Estado == EPDSEstado::Atacando)
    {
        bAcertouNoGolpe = true;
    }
    if (Lado == EPDSLado::Jogador && Resultado.Reacao != EReacao::Bloqueou)
    {
        SomarAcerto(Resultado.DanoAplicado, ProjetilEncheChi);
        if (bEspecial)
        {
            RegistrarEstilo(EAcaoDeEstilo::Especial);
        }
    }
    if (Lado == EPDSLado::Jogador)
    {
        TremerCamera(Resultado.Forte ? 1.f : TremorLeve);
    }
    GolpeDoUltimoAcerto = NAME_None;     // projétil ou alguém arremessado: não é o golpe da mão
    AoAcertar.Broadcast(Alvo, Resultado.DanoAplicado, PDSParaReacao(Resultado.Reacao), Alvo ? Alvo->GetActorLocation() : FVector::ZeroVector);
}

FAlvo UPDSComponenteCombate::RetratoComoAlvo(const AActor* Atacante) const
{
    FAlvo Retrato;
    Retrato.Lado = Lado == EPDSLado::Jogador ? ELado::Jogador : ELado::Inimigo;
    Retrato.Vida = Vida;
    Retrato.VidaMax = VidaMaxima;
    Retrato.Defendendo = Estado == EPDSEstado::Defendendo;
    Retrato.Atacando = Estado == EPDSEstado::Atacando;
    Retrato.Armadura = bArmadura;
    Retrato.Firme = bFirme;
    // Na Fúria nada interrompe o monge (bíblia, §3): não cai nem voa, só o dano entra.
    Retrato.Inabalavel = PDS::Regras::EstaNaFuria(Furia);
    Retrato.Chefe = bChefe;
    Retrato.NoAr = Estado == EPDSEstado::Lancado || EstaNoAr();
    // A defesa só segura o que vem pela frente: o atacante tem de estar no meio-espaço para onde o alvo olha.
    if (Atacante && GetOwner())
    {
        const FVector ParaAtacante = (Atacante->GetActorLocation() - GetOwner()->GetActorLocation()).GetSafeNormal2D();
        Retrato.GolpeVemDeFrente = FVector::DotProduct(GetOwner()->GetActorForwardVector().GetSafeNormal2D(), ParaAtacante) > 0.f;
    }
    return Retrato;
}

FAcertoResultado UPDSComponenteCombate::ReceberGolpe(const FAcertoEntrada& Entrada, AActor* Origem)
{
    // Esquiva: no meio do passo o golpe não pega (a primeira vez é a perfeita). Só o golpe de um lutador do outro lado
    // (ou o tiro dele) conta como esquivado: a armadilha só não pega, sem câmera lenta, chi nem contra-ataque.
    if (Estado == EPDSEstado::Esquivando)
    {
        const UPDSComponenteCombate* QuemBateu = Origem ? Origem->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        if (!QuemBateu && Origem && Origem->GetOwner())
        {
            QuemBateu = Origem->GetOwner()->FindComponentByClass<UPDSComponenteCombate>();
        }
        const float Folga = AjudaDoAprendiz(bAprendiz).FolgaDaEsquiva;
        if ((!QuemBateu || QuemBateu->Lado == Lado) && EstaInvulneravel(Esquiva, Folga))
        {
            FAcertoResultado Nada;
            Nada.Reacao = EReacao::Aguentou;
            Nada.VidaRestante = Vida;
            return Nada;
        }
        bool bPerfeita = false;
        if (EsquivouGolpe(Esquiva, Combo, bPerfeita, Folga))
        {
            if (bPerfeita)
            {
                RegistrarEstilo(EAcaoDeEstilo::EsquivaPerfeita);
                UPDSInstanciaDoJogo::MedirPor(this, TEXT("esquivasPerfeitas"));
                ++Ficha.EsquivasPerfeitas;
                CameraLentaDaEsquiva();
                AoEsquivar.Broadcast(true);
            }
            FAcertoResultado Nada;
            Nada.Reacao = EReacao::Aguentou;
            Nada.VidaRestante = Vida;
            return Nada;
        }
    }
    // Intocável: finalizando, sendo finalizado ou já morto.
    if (Intocavel > 0.f || Estado == EPDSEstado::Finalizando || Estado == EPDSEstado::Finalizado || Estado == EPDSEstado::Morto)
    {
        FAcertoResultado Nada;
        Nada.Reacao = EReacao::Aguentou;
        Nada.VidaRestante = Vida;
        return Nada;
    }
    // Proteção do chefe: o golpe bate e não tira nada (o AoReceber acende o brilho dela).
    if (bProtegido)
    {
        FAcertoResultado Nada;
        Nada.Reacao = EReacao::Aguentou;
        Nada.VidaRestante = Vida;
        // O sangue e o som leem o golpe deste acerto, não o do anterior.
        UltimoAcerto = Entrada;
        DirecaoDoUltimoAcerto = Origem && GetOwner()
            ? (GetOwner()->GetActorLocation() - Origem->GetActorLocation()).GetSafeNormal2D() : FVector::ZeroVector;
        AoReceber.Broadcast(Origem, 0.f, EPDSReacao::Aguentou, Vida);
        return Nada;
    }

    // Aparar: defendeu no instante em que o golpe chegou. Não tira nada e desequilibra quem bateu de perto.
    if (Lado == EPDSLado::Jogador)
    {
        const FAlvo Retrato = RetratoComoAlvo(Origem);
        if (ApararGolpe(EstadoDoAparar, Esquiva, Combo, Entrada, Retrato.Defendendo, Retrato.GolpeVemDeFrente,
                        AjudaDoAprendiz(bAprendiz).FolgaDoAparar))
        {
            RegistrarEstilo(EAcaoDeEstilo::Aparar);
            ZerarPostura(Postura);
            UPDSInstanciaDoJogo::MedirPor(this, TEXT("aparos"));
            ++Ficha.Aparos;
            UPDSComponenteCombate* QuemBateu = Origem ? Origem->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
            // O chefe protegido (só o Conjunto o quebra) ou intocável não perde o golpe.
            if (QuemBateu && QuemBateu->Lado != Lado && !QuemBateu->bProtegido && QuemBateu->Intocavel <= 0.f)
            {
                const float Desequilibrio = DesequilibrioDeQuemBateu(QuemBateu->bChefe);
                QuemBateu->Prender(Desequilibrio);
                // O Prender para o golpe e o movimento; a montagem de atingido mostra o desequilíbrio, no tempo dele (não
                // fica parado em pé depois de uma montagem curta). Só em quem ficou preso de fato (não num morto).
                if (QuemBateu->MontagemAtingido && QuemBateu->EstaVivo() && QuemBateu->Estado == EPDSEstado::Atingido)
                {
                    QuemBateu->TocarMontagem(QuemBateu->MontagemAtingido, Desequilibrio);
                }
            }
            CameraLentaDaEsquiva();
            AoAparar.Broadcast(Origem);
            FAcertoResultado Nada;
            Nada.Reacao = EReacao::Aguentou;
            Nada.VidaRestante = Vida;
            Nada.Aparado = true;
            return Nada;
        }
    }

    // O pisão no caído resolve à parte: não levanta, não empurra (Nucleo/PDSPisao.h).
    FAcertoResultado Resultado = Entrada.NoChao && Estado == EPDSEstado::Caido
        ? ResolverPisao(Entrada, RetratoComoAlvo(Origem))
        : ResolverAcerto(Entrada, RetratoComoAlvo(Origem), DificuldadeDasRegras());
    // Cada golpe defendido enche a postura; cheia, a guarda quebra (o efeito vem no switch, no lugar do bloqueio).
    // Vale o dano do golpe como sai de quem bate (elite, Fúria), sem a dificuldade: ela muda a vida, não a guarda.
    // Na Fúria nada interrompe (bíblia §3): a postura nem enche.
    const bool bQuebrouGuarda = Resultado.Reacao == EReacao::Bloqueou && !PDS::Regras::EstaNaFuria(Furia)
        && DefenderNaPostura(Postura, Entrada.Dano, Lado == EPDSLado::Jogador && bAprendiz ? PosturaNoAprendiz : 1.f);
    if (Lado == EPDSLado::Jogador && Resultado.Reacao == EReacao::Bloqueou && !bQuebrouGuarda)
    {
        UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("defendeuUmGolpe"));
    }
    // Piso de vida (chefe que não morre por golpe): o golpe que mataria derruba.
    if (PisoDeVida > 0.f && Resultado.VidaRestante < PisoDeVida)
    {
        Resultado.VidaRestante = FMath::Min(Vida, PisoDeVida);
        Resultado.DanoAplicado = FMath::Max(0.f, Vida - Resultado.VidaRestante);
        if (Resultado.Reacao == EReacao::Morto)
        {
            // Pisado no chão, fica no chão; de pé, é derrubado.
            const bool bNoChao = Entrada.NoChao && Estado == EPDSEstado::Caido;
            Resultado.Reacao = bNoChao ? EReacao::Aguentou : EReacao::Derrubado;
            Resultado.VelocidadeVertical = bNoChao ? 0.f : VelocidadeDerrubada;
            Resultado.VelocidadeHorizontal = bNoChao ? 0.f : RecuoDerrubadaPadrao;
        }
    }
    // Golpe demais em seguida: o monge cai, em vez de ficar preso cambaleando entre dois inimigos.
    if (Lado == EPDSLado::Jogador && Resultado.Reacao == EReacao::Atingido && ApanhouNoAperto(Aperto))
    {
        Resultado.Reacao = EReacao::Derrubado;
        Resultado.VelocidadeVertical = VelocidadeDerrubada;
        Resultado.VelocidadeHorizontal = RecuoDerrubadaPadrao;
        FicarIntocavel(RespiroNaQueda);
    }
    Vida = Resultado.VidaRestante;
    // Monge que apanha perde estilo. O golpe defendido (que tira um pouco de vida) não: defender é fazer certo.
    if (Lado == EPDSLado::Jogador && Resultado.DanoAplicado > 0.f)
    {
        Ficha.DanoLevado += Resultado.DanoAplicado;
        if (Resultado.Reacao != EReacao::Bloqueou)
        {
            const ENotaDeEstilo NotaAntes = NotaDoMedidor(Estilo);
            PerderEstilo(Estilo);
            AvisarSeANotaMudou(NotaAntes);
        }
    }
    // O sangue (UPDSComponenteSangue) lê isto no AoReceber.
    UltimoAcerto = Entrada;
    DirecaoDoUltimoAcerto = Origem && GetOwner()
        ? (GetOwner()->GetActorLocation() - Origem->GetActorLocation()).GetSafeNormal2D() : FVector::ZeroVector;
    // O tiro empurra no rumo em que voa: de raspão, o centro dele passa ao lado e jogava o alvo de lado.
    if (const APDSProjetil* Tiro = Cast<APDSProjetil>(Origem); Tiro && !Tiro->GetRumo().IsNearlyZero())
    {
        DirecaoDoUltimoAcerto = Tiro->GetRumo();
    }
    // O golpe do cenário (armadilha, raio, tronco: sem combate nem atirador) em quem chega voando segue o voo, em vez
    // de jogar para longe do centro da caixa: quem morre no abismo cai no vão, não volta voando para a beirada.
    if (Origem && GetOwner() && !Origem->GetInstigator() && !Origem->FindComponentByClass<UPDSComponenteCombate>()
        && (Estado == EPDSEstado::Lancado || Estado == EPDSEstado::Arremessado))
    {
        const FVector Voo = GetOwner()->GetVelocity();
        if (Voo.SizeSquared2D() > FMath::Square(VooQueSegueNoCenario))
        {
            DirecaoDoUltimoAcerto = Voo.GetSafeNormal2D();
        }
    }
    // O baque na parede vem "de quem lançou", mas empurra para fora dela (o sangue espirrava na parede e o morto no
    // baque era jogado contra ela).
    if (NoBaqueDaParede())
    {
        DirecaoDoUltimoAcerto = DirecaoDoBaque;
    }
    // Quem me empurrou (o lutador, ou quem disparou o projétil; o cenário não tem combate e não conta): se uma
    // armadilha me matar logo depois, os pontos são dele.
    {
        AActor* Autor = Origem && Origem->GetInstigator() ? Origem->GetInstigator() : Origem;
        LembrarEmpurrao(Autor ? Autor->FindComponentByClass<UPDSComponenteCombate>() : nullptr);
    }

    // Apanhar solta quem eu segurava. Preso, só a joelhada de quem me segura me mantém preso; outro golpe me solta.
    SoltarPreso();
    if (Captor.IsValid())
    {
        const bool bDoCaptor = Origem && Origem == Captor->GetOwner();
        if (bDoCaptor && Resultado.Reacao != EReacao::Morto)
        {
            TocarTranco(EReacaoDoCorpo::Leve);
            AoReceber.Broadcast(Origem, Resultado.DanoAplicado, PDSParaReacao(Resultado.Reacao), Vida);
            return Resultado;
        }
        UPDSComponenteCombate* QuemSegurava = Captor.Get();
        Captor.Reset();
        QuemSegurava->Preso.Reset();
        if (QuemSegurava->Estado == EPDSEstado::Agarrando) { QuemSegurava->MudarEstado(EPDSEstado::Livre); }
        MudarEstado(EPDSEstado::Livre);
    }

    // O corpo reage neste mesmo quadro, também o de quem aguenta (armadura, Fúria): esse só treme.
    const EReacaoDoCorpo Tranco = QualReacao(Entrada.Dano,
        !GetOwner() || FVector::DotProduct(GetOwner()->GetActorForwardVector(), DirecaoDoUltimoAcerto) <= 0.f);
    if (Resultado.DanoAplicado > 0.f && !Entrada.NoChao)
    {
        QuadroDaTremida = 0;
        PausaDaTremida = 0.f;
        DanoDaTremida = Entrada.Dano;
    }
    ACharacter* Personagem = GetPersonagem();
    UCharacterMovementComponent* Movimento = GetMovimento();
    // Para longe de quem bateu (ou no rumo do voo, no golpe do cenário: ver acima).
    const FVector Direcao = DirecaoDoUltimoAcerto;
    const FVector Empurrao = Direcao * Resultado.VelocidadeHorizontal;

    switch (Resultado.Reacao)
    {
    case EReacao::Bloqueou:
        if (Personagem) { Personagem->LaunchCharacter(Empurrao, true, false); }
        if (bQuebrouGuarda)
        {
            // Guarda quebrada: aberto, cambaleando, sem defender (Nucleo/PDSPostura.h).
            Prender(TempoDaGuardaQuebrada(bChefe));
            TocarTranco(EReacaoDoCorpo::Forte);
            // O projétil nasce com o atirador de Instigator: a quebra é de quem atirou.
            AActor* Autor = Origem && Origem->GetInstigator() ? Origem->GetInstigator() : Origem;
            AoQuebrarGuarda.Broadcast(Autor);
            if (Lado == EPDSLado::Jogador)
            {
                UPDSInstanciaDoJogo::AvisarDicaPor(this, TEXT("guardaQuebrada"));
            }
            else if (UPDSComponenteCombate* QuemQuebrou = Autor ? Autor->FindComponentByClass<UPDSComponenteCombate>() : nullptr)
            {
                // O monge que abriu a guarda do inimigo: conta para a conquista (o boneco da sala de treino não).
                if (QuemQuebrou->Lado == EPDSLado::Jogador && !GetOwner()->IsA<APDSBonecoDeTreino>())
                {
                    UPDSInstanciaDoJogo::MedirPor(QuemQuebrou, TEXT("guardasQuebradas"));
                }
            }
            break;
        }
        if (MontagemBloqueio) { TocarMontagem(MontagemBloqueio, MontagemBloqueio->GetPlayLength()); }
        break;
    case EReacao::Aguentou:
        // Armadura: machuca, empurra pouco e o golpe dele continua. Pisado no chão: nada de empurrão.
        if (Personagem && !Entrada.NoChao) { Personagem->LaunchCharacter(Empurrao, true, false); }
        // Mas apanhar no meio da provocação a corta, mesmo sem cambalear (na Fúria): sem chi.
        if (Estado == EPDSEstado::Provocando && Resultado.DanoAplicado > 0.f)
        {
            MudarEstado(EPDSEstado::Livre);
        }
        break;
    case EReacao::Atingido:
    {
        // Já preso (guarda quebrada, sino): o golpe novo não encurta o que falta (o MudarEstado zera o tempo forçado,
        // e 1,2 s de guarda quebrada viravam 0,3 s no primeiro soco).
        const float FaltavaPreso = Estado == EPDSEstado::Atingido ? DuracaoForcada - TempoNoEstado : 0.f;
        InterromperGolpe();
        MudarEstado(EPDSEstado::Atingido);
        DuracaoForcada = FMath::Max(0.f, FaltavaPreso);
        if (Personagem) { Personagem->LaunchCharacter(Empurrao, true, false); }
        TocarTranco(Tranco);
        break;
    }
    case EReacao::Lancado:
    case EReacao::Malabarismo:
    case EReacao::Derrubado:
    case EReacao::Morto:
        InterromperGolpe();
        // Morto pelo pisão: o corpo fica no chão, sem voo.
        if (Resultado.Reacao == EReacao::Morto && Entrada.NoChao && Estado == EPDSEstado::Caido)
        {
            MudarEstado(EPDSEstado::Morto);
            break;
        }
        MudarEstado(Resultado.Reacao == EReacao::Morto ? EPDSEstado::Morto : EPDSEstado::Lancado);
        // O tranco primeiro, visível durante a pausa do impacto; a pose de voo entra quando ela acaba.
        TocarTranco(Tranco == EReacaoDoCorpo::Costas ? Tranco : EReacaoDoCorpo::Forte);
        bPoseDepoisDaPausa = true;
        // Voo novo (um malabarismo o rebate para outro lado): a velocidade do voo de antes não vale para a parede.
        VelocidadeDoVoo = FVector::ZeroVector;
        // Lembra quem me lançou: se eu cair numa armadilha, o estilo é dele.
        // O projétil nasce com o atirador de Instigator: o lançamento é de quem atirou.
        {
            AActor* Autor = Origem && Origem->GetInstigator() ? Origem->GetInstigator() : Origem;
            QuemMeLancou = Autor ? Autor->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
        }
        if (Movimento) { Movimento->GravityScale = GravidadeNoAr; }
        if (Personagem)
        {
            // Morto voa como derrubado (o protótipo também jogava o corpo para longe).
            const float Subida = Resultado.Reacao == EReacao::Morto ? VelocidadeDerrubada : Resultado.VelocidadeVertical;
            const FVector Voo = Resultado.Reacao == EReacao::Morto ? Direcao * RecuoDerrubadaPadrao : Empurrao;
            Personagem->LaunchCharacter(FVector(Voo.X, Voo.Y, Subida), true, true);
        }
        break;
    }

    // Cravado: desce rápido e quica ao tocar o chão (AtualizarCorpo).
    // Outra reação de voo (um malabarismo para cima) desfaz o cravado.
    if (Resultado.Reacao == EReacao::Malabarismo || Resultado.Reacao == EReacao::Lancado)
    {
        Quique.VaiQuicarNoChao = Resultado.Cravado && Resultado.Reacao == EReacao::Malabarismo;
    }
    const EPDSReacao Reacao = PDSParaReacao(Resultado.Reacao);
    AoReceber.Broadcast(Origem, Resultado.DanoAplicado, Reacao, Vida);
    if (Resultado.Reacao == EReacao::Morto)
    {
        AoMorrer.Broadcast(Origem);
    }
    return Resultado;
}

void UPDSComponenteCombate::CreditarQuique(UPDSComponenteCombate* Lancador, float Dano)
{
    // O quique é golpe de quem lançou: pontos, combo e estilo (sem chi: o chi é dos punhos).
    if (Lancador && Lancador->Lado == EPDSLado::Jogador && Dano > 0.f)
    {
        Lancador->SomarAcerto(Dano, false);
        Lancador->RegistrarEstilo(EAcaoDeEstilo::Malabarismo);
    }
}

void UPDSComponenteCombate::QuicarNaParedeSePrecisar()
{
    ACharacter* Personagem = GetPersonagem();
    UCharacterMovementComponent* Movimento = GetMovimento();
    UWorld* Mundo = GetWorld();
    // Só o inimigo quica (o monge lançado só cai: o quique é recompensa de quem bate).
    if (!Personagem || !Movimento || !Mundo || Quique.ParedeNesteVoo || Lado != EPDSLado::Inimigo)
    {
        return;
    }
    // Intocável (o chefe gritando, fugindo, na cena) ou protegido não quica: o golpe não pegaria.
    if (Intocavel > 0.f || bProtegido)
    {
        return;
    }
    // Encostando, o movimento já tirou da velocidade a parte contra a parede: vale a maior entre a de agora e a do
    // quadro anterior.
    const FVector Agora = Movimento->Velocity;
    const FVector Velocidade = FVector(Agora.X, Agora.Y, 0.f).SizeSquared() >= FVector(VelocidadeDoVoo.X, VelocidadeDoVoo.Y, 0.f).SizeSquared()
        ? Agora : VelocidadeDoVoo;
    VelocidadeDoVoo = Agora;
    const FVector Horizontal(Velocidade.X, Velocidade.Y, 0.f);
    const float Rapidez = static_cast<float>(Horizontal.Size());
    if (Rapidez < VelocidadeParaQuicar)
    {
        return;
    }
    // Uma esfera do tamanho do lutador, varrida na direção do voo pelo que ele anda neste quadro (pega a batida de
    // lado também, não só a de frente).
    const float Raio = Personagem->GetCapsuleComponent() ? Personagem->GetCapsuleComponent()->GetScaledCapsuleRadius() : 35.f;
    const FVector Inicio = Personagem->GetActorLocation();
    const FVector Fim = Inicio + Horizontal / Rapidez * (Rapidez * Mundo->GetDeltaSeconds() + 15.f);
    FHitResult Batida;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(PDSQuique), false, Personagem);
    if (!Mundo->SweepSingleByObjectType(Batida, Inicio, Fim, FQuat::Identity, FCollisionObjectQueryParams(ECC_WorldStatic),
            FCollisionShape::MakeSphere(Raio), Parametros)
        || FMath::Abs(Batida.ImpactNormal.Z) > 0.5f)
    {
        return;
    }
    const FPlano NoPlano{ static_cast<float>(Velocidade.X), static_cast<float>(Velocidade.Y) };
    const FPlano Normal{ static_cast<float>(Batida.ImpactNormal.X), static_cast<float>(Batida.ImpactNormal.Y) };
    if (!QuicaNaParede(Quique, NoPlano, Normal))
    {
        return;
    }
    const FPlano Volta = VelocidadeDepoisDaParede(NoPlano, Normal);
    // O baque é de quem lançou: estilo, pontos e a morte contam para ele.
    UPDSComponenteCombate* Lancador = QuemMeLancou.Get();
    DirecaoDoBaque = FVector(Batida.ImpactNormal.X, Batida.ImpactNormal.Y, 0.f).GetSafeNormal();
    const FAcertoResultado Baque = ReceberGolpe(AcertoDaParede(Quique), Lancador ? Lancador->GetOwner() : nullptr);
    DirecaoDoBaque = FVector::ZeroVector;
    CreditarQuique(Lancador, Baque.DanoAplicado);
    if (Lancador && Lancador->Lado == EPDSLado::Jogador)
    {
        UPDSInstanciaDoJogo::MedirPor(Lancador, TEXT("quiquesNaParede"));
    }
    // Vivo, volta para o meio da luta, no ar; quem morreu no baque cai ali.
    if (EstaVivo())
    {
        Personagem->LaunchCharacter(FVector(Volta.X, Volta.Y, SubidaDaParede), true, true);
    }
    AoQuicar.Broadcast(true, FVector(Batida.ImpactPoint), FVector(Batida.ImpactNormal));
}

void UPDSComponenteCombate::AtualizarCorpo()
{
    UCharacterMovementComponent* Movimento = GetMovimento();
    switch (Estado)
    {
    case EPDSEstado::Atingido:
        if (TempoNoEstado >= FMath::Max(DuracaoAtingido, DuracaoForcada)) { MudarEstado(EPDSEstado::Livre); }
        break;
    case EPDSEstado::Lancado:
        if (TempoNoEstado >= TempoMinimoNoAr && Movimento && Movimento->IsMovingOnGround() && QuicarAoTocarOChao(Quique))
        {
            // Cravado bateu no chão: leva o baque e volta para o alto (o golpe é de quem o lançou).
            UPDSComponenteCombate* Lancador = QuemMeLancou.Get();
            const FAcertoResultado Baque = ReceberGolpe(AcertoDoQuiqueNoChao(), Lancador ? Lancador->GetOwner() : nullptr);
            if (Baque.DanoAplicado > 0.f)
            {
                CreditarQuique(Lancador, Baque.DanoAplicado);
                const ACharacter* Quicou = GetPersonagem();
                const FVector Pe = Quicou
                    ? Quicou->GetActorLocation() - FVector(0.f, 0.f, Quicou->GetSimpleCollisionHalfHeight())
                    : GetOwner()->GetActorLocation();
                AoQuicar.Broadcast(false, Pe, FVector::UpVector);
                break;
            }
        }
        if (TempoNoEstado < TempoMinimoNoAr || !Movimento || !Movimento->IsMovingOnGround())
        {
            QuicarNaParedeSePrecisar();
        }
        if (TempoNoEstado >= TempoMinimoNoAr && Movimento && Movimento->IsMovingOnGround())
        {
            Movimento->GravityScale = GravidadeNormal;
            MudarEstado(EPDSEstado::Caido);
        }
        break;
    case EPDSEstado::Caido:
        if (TempoNoEstado >= DuracaoCaido) { MudarEstado(EPDSEstado::Levantando); }
        break;
    case EPDSEstado::Levantando:
        if (TempoNoEstado >= DuracaoLevantando)
        {
            // Levantou com pouca vida: fica tonto e pode ser finalizado.
            const bool bTonto = Lado == EPDSLado::Inimigo && bPodeFicarTonto
                && (FicaTontoAoLevantar(Vida, VidaMaxima, bChefe) || (bSempreTontoAoLevantar && Vida > 0.f));
            if (Lado == EPDSLado::Jogador)
            {
                FicarIntocavel(RespiroAoLevantar);
            }
            MudarEstado(bTonto ? EPDSEstado::Tonto : EPDSEstado::Livre);
        }
        break;
    case EPDSEstado::Tonto:
        if (TempoNoEstado >= (DuracaoForcada > 0.f ? DuracaoForcada : DuracaoTonto)) { MudarEstado(EPDSEstado::Livre); }
        break;
    case EPDSEstado::Agarrado:
        // A posição quem dá é o captor; sem captor (ele apanhou ou sumiu), volta a agir.
        if (!Captor.IsValid() || Captor->Estado != EPDSEstado::Agarrando) { SerSolto(); }
        break;
    case EPDSEstado::Arremessando:
        if (TempoNoEstado >= DuracaoDoArremesso) { MudarEstado(EPDSEstado::Livre); }
        break;
    case EPDSEstado::Arremessado:
        AtualizarArremessado();
        break;
    case EPDSEstado::Finalizando:
        // Com roteiro, quem termina é o roteiro (AvancarFinalizacao).
        if (!bComRoteiro && TempoNoEstado >= (bNoConjunto ? DuracaoDoConjunto : DuracaoDaFinalizacao))
        {
            const bool bEraFinalizacao = !bNoConjunto;
            bNoConjunto = false;
            MudarEstado(EPDSEstado::Livre);
            if (bEraFinalizacao)
            {
                AoTerminarFinalizacao.Broadcast();
            }
        }
        break;
    case EPDSEstado::Finalizado:
        if (!bMorteNoRoteiro && TempoNoEstado >= MorteNaFinalizacao) { MorrerNaFinalizacao(); }
        break;
    case EPDSEstado::Morto:
        if (Movimento && Movimento->IsMovingOnGround() && TempoNoEstado >= TempoMinimoNoAr)
        {
            Movimento->GravityScale = GravidadeNormal;
        }
        break;
    default:
        break;
    }
}

// ── Peso ─────────────────────────────────────────────────────────────────────────────────
void UPDSComponenteCombate::Congelar(float Segundos)
{
    AActor* Dono = GetOwner();
    UWorld* Mundo = GetWorld();
    if (!Dono || !Mundo || Segundos <= 0.f)
    {
        return;
    }
    Dono->CustomTimeDilation = TempoNoCongelamento;
    PausaDaTremida = FMath::Max(PausaDaTremida, Segundos);
    // Dois congelamentos juntos: vale o que acaba depois (um golpe leve logo depois do forte não encurta o peso dele).
    FTimerManager& Relogio = Mundo->GetTimerManager();
    if (Relogio.IsTimerActive(TimerCongelamento) && Relogio.GetTimerRemaining(TimerCongelamento) >= Segundos)
    {
        return;
    }
    // O temporizador do mundo não sente o CustomTimeDilation do ator: conta tempo de jogo de verdade.
    Relogio.SetTimer(TimerCongelamento, this, &UPDSComponenteCombate::DescongelarTudo, Segundos, false);
    Tremer();
}

void UPDSComponenteCombate::DescongelarTudo()
{
    if (AActor* Dono = GetOwner())
    {
        Dono->CustomTimeDilation = 1.f;
    }
}

void UPDSComponenteCombate::TremerCamera(float Forca) const
{
    if (!TremorDeAcerto || Forca <= 0.f)
    {
        return;
    }
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Instancia && !Instancia->QuerTremor())
    {
        return;
    }
    // Só o golpe de um monge treme. A tela é uma só e a vista desenhada é a do jogador 1, então o tremor vai para o
    // controle dele, seja qual for o monge (o do jogador 3 não apareceria no controle do 3).
    const APawn* Peao = Cast<APawn>(GetOwner());
    APlayerController* Controle = Peao && Peao->IsPlayerControlled() ? UGameplayStatics::GetPlayerController(this, 0) : nullptr;
    if (Controle)
    {
        Controle->ClientStartCameraShake(TremorDeAcerto, Forca);
    }
}

bool UPDSComponenteCombate::LerPreparo(float& Restante, float& Total, float& Alcance) const
{
    if (!bTemGolpe || Estado != EPDSEstado::Atacando || GolpeAtual.Inicio <= 0.f || TempoNoGolpe >= GolpeAtual.Inicio)
    {
        return false;
    }
    Restante = GolpeAtual.Inicio - TempoNoGolpe;
    Total = GolpeAtual.Inicio;
    // O projétil vai até onde voa; a investida soma o quanto o golpe avança enquanto o acerto está ligado.
    Alcance = GolpeAtual.Tipo == ETipoGolpe::Projetil
        ? GolpeAtual.Velocidade * VidaDoProjetil
        : GolpeAtual.Alcance + FMath::Max(0.f, GolpeAtual.Avanco) * GolpeAtual.Ativo;
    return true;
}

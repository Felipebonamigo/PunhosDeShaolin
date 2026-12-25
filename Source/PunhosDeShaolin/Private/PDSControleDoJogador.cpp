// PUNHOS DE SHAOLIN — o controle de cada jogador. Ver PDSControleDoJogador.h.
#include "PDSControleDoJogador.h"

#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "EngineUtils.h"
#include "PDSAvisoDeGolpe.h"
#include "PDSComponenteCombate.h"
#include "PDSInimigo.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSProjetil.h"
#include "PDSModoDeLuta.h"

int32 APDSControleDoJogador::GetIndiceDoJogador() const
{
    return UGameplayStatics::GetPlayerControllerID(const_cast<APDSControleDoJogador*>(this));
}

void APDSControleDoJogador::BeginPlay()
{
    Super::BeginPlay();
    // O menu costuma deixar a entrada em "só interface", e a viewport passa de um mapa para o outro assim: a fase
    // abriria sem comando nenhum. Na luta a entrada é do jogo (a pausa e as telas mudam quando abrem e devolvem ao fechar).
    if (IsLocalController())
    {
        SetInputMode(FInputModeGameOnly());
        bShowMouseCursor = false;
    }
    LigarMapaDeQuemEstaFora(GetPawn() == nullptr);
}

void APDSControleDoJogador::ReceivedPlayer()
{
    Super::ReceivedPlayer();
    LigarMapaDeQuemEstaFora(GetPawn() == nullptr);
}

void APDSControleDoJogador::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (UEnhancedInputComponent* Entrada = Cast<UEnhancedInputComponent>(InputComponent))
    {
        if (AcaoEntrar)
        {
            Entrada->BindAction(AcaoEntrar, ETriggerEvent::Started, this, &APDSControleDoJogador::ApertouEntrar);
        }
        if (AcaoPausar)
        {
            Entrada->BindAction(AcaoPausar, ETriggerEvent::Started, this, &APDSControleDoJogador::ApertouPausar);
        }
        if (AcaoNavegarNaPausa)
        {
            Entrada->BindAction(AcaoNavegarNaPausa, ETriggerEvent::Started, this, &APDSControleDoJogador::NavegouNaPausa);
        }
        if (AcaoConfirmarNaPausa)
        {
            Entrada->BindAction(AcaoConfirmarNaPausa, ETriggerEvent::Started, this, &APDSControleDoJogador::ConfirmouNaPausa);
        }
        if (AcaoVoltarNaPausa)
        {
            Entrada->BindAction(AcaoVoltarNaPausa, ETriggerEvent::Started, this, &APDSControleDoJogador::VoltouNaPausa);
        }
        if (AcaoMudo)
        {
            Entrada->BindAction(AcaoMudo, ETriggerEvent::Started, this, &APDSControleDoJogador::ApertouMudo);
        }
        // O modo foto: os analógicos a cada quadro (Triggered), o ajuste a cada toque.
        if (AcaoMoverNaFoto)
        {
            Entrada->BindAction(AcaoMoverNaFoto, ETriggerEvent::Triggered, this, &APDSControleDoJogador::MoveuNaFoto);
        }
        if (AcaoGirarNaFoto)
        {
            Entrada->BindAction(AcaoGirarNaFoto, ETriggerEvent::Triggered, this, &APDSControleDoJogador::GirouNaFoto);
        }
        if (AcaoSubirNaFoto)
        {
            Entrada->BindAction(AcaoSubirNaFoto, ETriggerEvent::Triggered, this, &APDSControleDoJogador::SubiuNaFoto);
        }
        if (AcaoAjustarNaFoto)
        {
            Entrada->BindAction(AcaoAjustarNaFoto, ETriggerEvent::Started, this, &APDSControleDoJogador::AjustouNaFoto);
        }
    }
}

void APDSControleDoJogador::ApertouMudo()
{
    if (UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this))
    {
        Instancia->AlternarMudo();
    }
}

void APDSControleDoJogador::OnPossess(APawn* Peao)
{
    Super::OnPossess(Peao);
    LigarMapaDeQuemEstaFora(false);
    OuvirCombate(Peao);
}

void APDSControleDoJogador::OnUnPossess()
{
    Super::OnUnPossess();
    LigarMapaDeQuemEstaFora(true);
    OuvirCombate(nullptr);
}

void APDSControleDoJogador::OuvirCombate(APawn* Peao)
{
    if (UPDSComponenteCombate* Antigo = CombateOuvido.Get())
    {
        Antigo->AoAcertar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuAcerto);
        Antigo->AoReceber.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuGolpeRecebido);
        Antigo->AoFinalizar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMinhaFinalizacao);
        Antigo->AoGolpeDaFinalizacao.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuGolpeDaFinalizacao);
        Antigo->AoAgarrar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuAgarrao);
        Antigo->AoArremessar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuArremesso);
        Antigo->AoEsquivar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMinhaEsquiva);
        Antigo->AoAparar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuAparo);
        Antigo->AoMudarFuria.RemoveDynamic(this, &APDSControleDoJogador::QuandoMinhaFuria);
    }
    CombateOuvido.Reset();
    PDS::Regras::PararVibracao(Vibracao);
    UPDSComponenteCombate* Novo = Peao ? Peao->FindComponentByClass<UPDSComponenteCombate>() : nullptr;
    if (!Novo)
    {
        return;
    }
    CombateOuvido = Novo;
    Novo->AoAcertar.AddDynamic(this, &APDSControleDoJogador::QuandoMeuAcerto);
    Novo->AoReceber.AddDynamic(this, &APDSControleDoJogador::QuandoMeuGolpeRecebido);
    Novo->AoFinalizar.AddDynamic(this, &APDSControleDoJogador::QuandoMinhaFinalizacao);
    Novo->AoGolpeDaFinalizacao.AddDynamic(this, &APDSControleDoJogador::QuandoMeuGolpeDaFinalizacao);
    Novo->AoAgarrar.AddDynamic(this, &APDSControleDoJogador::QuandoMeuAgarrao);
    Novo->AoArremessar.AddDynamic(this, &APDSControleDoJogador::QuandoMeuArremesso);
    Novo->AoEsquivar.AddDynamic(this, &APDSControleDoJogador::QuandoMinhaEsquiva);
    Novo->AoAparar.AddDynamic(this, &APDSControleDoJogador::QuandoMeuAparo);
    Novo->AoMudarFuria.AddDynamic(this, &APDSControleDoJogador::QuandoMinhaFuria);
}

void APDSControleDoJogador::TocarVibracao(PDS::Regras::EVibracao Tipo)
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    PDS::Regras::Vibrar(Vibracao, Tipo, Instancia ? Instancia->GetVibracao() : 1.f);
}

namespace
{
// Derrubar, lançar ou matar é o golpe "forte" do controle.
bool ReacaoForte(EPDSReacao Reacao)
{
    return Reacao == EPDSReacao::Lancado || Reacao == EPDSReacao::Derrubado || Reacao == EPDSReacao::Morto
        || Reacao == EPDSReacao::Malabarismo;
}
}

void APDSControleDoJogador::QuandoMeuAcerto(AActor* Alvo, float Dano, EPDSReacao Reacao, FVector Local)
{
    // O golpe que o alvo aguentou sem perder nada (chefe protegido) não vibra.
    if (Reacao == EPDSReacao::Aguentou && Dano <= 0.f)
    {
        return;
    }
    TocarVibracao(PDS::Regras::VibracaoDeAcertar(Reacao == EPDSReacao::Bloqueou, ReacaoForte(Reacao)));
}

void APDSControleDoJogador::QuandoMeuGolpeRecebido(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante)
{
    TocarVibracao(PDS::Regras::VibracaoDeReceber(Reacao == EPDSReacao::Bloqueou, ReacaoForte(Reacao),
        Reacao == EPDSReacao::Morto || VidaRestante <= 0.f));
}

void APDSControleDoJogador::QuandoMinhaFinalizacao(AActor* Alvo, int32 Pontos)
{
    // A que tem roteiro vibra a cada golpe (abaixo), e não ao começar.
    const UPDSComponenteCombate* Combate = CombateOuvido.Get();
    if (!Combate || !Combate->GetAlvoDaFinalizacao())
    {
        TocarVibracao(PDS::Regras::EVibracao::Finalizacao);
    }
}

void APDSControleDoJogador::QuandoMeuGolpeDaFinalizacao(bool bFinal)
{
    TocarVibracao(bFinal ? PDS::Regras::EVibracao::Finalizacao : PDS::Regras::EVibracao::AcertouForte);
}

void APDSControleDoJogador::QuandoMeuAgarrao(AActor* Preso)
{
    TocarVibracao(PDS::Regras::EVibracao::Agarrou);
}

void APDSControleDoJogador::QuandoMeuArremesso(AActor* Preso)
{
    TocarVibracao(PDS::Regras::EVibracao::Arremessou);
}

void APDSControleDoJogador::QuandoMinhaEsquiva(bool bPerfeita)
{
    if (bPerfeita)
    {
        TocarVibracao(PDS::Regras::EVibracao::EsquivaPerfeita);
    }
}

void APDSControleDoJogador::QuandoMeuAparo(AActor* QuemBateu)
{
    // O mesmo toque seco da esquiva perfeita: é a mesma recompensa.
    TocarVibracao(PDS::Regras::EVibracao::EsquivaPerfeita);
}

void APDSControleDoJogador::QuandoMinhaFuria(bool bNaFuria)
{
    if (bNaFuria)
    {
        TocarVibracao(PDS::Regras::EVibracao::Furia);
    }
}

uint64 APDSControleDoJogador::MandarMotor(uint64 Puxador, float Forca, bool bGrande)
{
    if (Forca <= 0.01f)
    {
        if (Puxador != 0)
        {
            PlayDynamicForceFeedback(0.f, -1.f, bGrande, !bGrande, bGrande, !bGrande, EDynamicForceFeedbackAction::Stop, Puxador);
        }
        return 0;
    }
    // Duração negativa: toca até o Stop; o pulso é medido pelo núcleo. O puxador vem só do Start: no Update ele
    // fica o mesmo, seja qual for o retorno (um zero ali abriria outro motor a cada quadro, sem parar o primeiro).
    if (Puxador != 0)
    {
        PlayDynamicForceFeedback(Forca, -1.f, bGrande, !bGrande, bGrande, !bGrande, EDynamicForceFeedbackAction::Update, Puxador);
        return Puxador;
    }
    return PlayDynamicForceFeedback(Forca, -1.f, bGrande, !bGrande, bGrande, !bGrande, EDynamicForceFeedbackAction::Start, 0);
}

void APDSControleDoJogador::CalarVibracao()
{
    PDS::Regras::PararVibracao(Vibracao);
    PuxadorForte = MandarMotor(PuxadorForte, 0.f, true);
    PuxadorFraco = MandarMotor(PuxadorFraco, 0.f, false);
}

void APDSControleDoJogador::EndPlay(const EEndPlayReason::Type Motivo)
{
    // Os efeitos tocam até o Stop: sem isto, o último pulso ficaria no controle durante a troca de mapa.
    CalarVibracao();
    OuvirCombate(nullptr);
    Super::EndPlay(Motivo);
}

void APDSControleDoJogador::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);
    // Pausado, o controle fica quieto. O tempo é o real: a câmera lenta não estica o tremor.
    if (UGameplayStatics::IsGamePaused(this))
    {
        PDS::Regras::PararVibracao(Vibracao);
    }
    PDS::Regras::AvancarVibracao(Vibracao, GetWorld()->DeltaRealTimeSeconds);
    const PDS::Regras::FMotores Motores = PDS::Regras::MotoresDaVibracao(Vibracao);
    PuxadorForte = MandarMotor(PuxadorForte, Motores.Forte, true);
    PuxadorFraco = MandarMotor(PuxadorFraco, Motores.Fraco, false);
    OlharAsCostas();
}

void APDSControleDoJogador::OlharAsCostas()
{
    AvisosDeGolpe.Reset();
    APawn* Meu = GetPawn();
    const UPDSComponenteCombate* MeuCombate = CombateOuvido.Get();
    if (!Meu || !MeuCombate || !MeuCombate->EstaVivo() || UGameplayStatics::IsGamePaused(this))
    {
        return;
    }
    // A câmera é uma só (a do jogador 1): o "para cima" da tela é para onde ela olha no chão.
    const APlayerCameraManager* Camera = UGameplayStatics::GetPlayerCameraManager(this, 0);
    if (!Camera)
    {
        return;
    }
    const FVector OlharDaCamera = Camera->GetCameraRotation().Vector();
    const FVector Lugar = Meu->GetActorLocation();
    const FVector Frente = Meu->GetActorForwardVector();
    std::vector<PDS::Regras::FAmeaca> Ameacas;
    TArray<FVector, TInlineAllocator<8>> OndeEstao;
    const PDS::Regras::FPontoNoChao NoChao{static_cast<float>(Lugar.X), static_cast<float>(Lugar.Y)};
    for (TActorIterator<APDSInimigo> It(GetWorld()); It; ++It)
    {
        const UPDSComponenteCombate* Dele = It->Combate;
        PDS::Regras::FAmeaca Ameaca;
        if (!Dele || !Dele->LerPreparo(Ameaca.PreparoRestante, Ameaca.PreparoTotal, Ameaca.Alcance))
        {
            continue;
        }
        const FVector Onde = It->GetActorLocation();
        const FVector FrenteDele = It->GetActorForwardVector();
        const PDS::Regras::FGolpe& Golpe = Dele->GetGolpeAtual();
        // Quem está na faixa do golpe, alvo ou não: a pancada larga pega o monge colado no alvo, quem saiu de lado
        // no preparo não apanha, e a provocação no meio do preparo não muda para onde o golpe já está virado.
        Ameaca.Posicao = {static_cast<float>(Onde.X), static_cast<float>(Onde.Y)};
        Ameaca.ContraEsteMonge = PDS::Regras::MongeNaFaixaDoGolpe(Ameaca.Posicao,
            {static_cast<float>(FrenteDele.X), static_cast<float>(FrenteDele.Y)}, NoChao, Ameaca.Alcance,
            Dele->LarguraDoAcerto, Golpe.DosDoisLados);
        if (!Ameaca.ContraEsteMonge)
        {
            continue;
        }
        // O tiro: a marca enche até a flecha chegar, não até ela sair (o voo entra no preparo; depois do disparo,
        // o projétil em voo segue o aviso abaixo).
        if (Golpe.Tipo == PDS::Regras::ETipoGolpe::Projetil && Golpe.Velocidade > 0.f)
        {
            const float Voo = static_cast<float>(FVector::Dist2D(Onde, Lugar)) / Golpe.Velocidade;
            Ameaca.PreparoRestante += Voo;
            Ameaca.PreparoTotal += Voo;
        }
        Ameacas.push_back(Ameaca);
        OndeEstao.Add(Onde);
    }
    // Os tiros de inimigo ainda voando na direção do meu monge.
    for (TActorIterator<APDSProjetil> It(GetWorld()); It; ++It)
    {
        PDS::Regras::FAmeaca Ameaca;
        if (!It->LerAmeaca(Lugar, Ameaca.PreparoRestante, Ameaca.PreparoTotal))
        {
            continue;
        }
        const FVector Onde = It->GetActorLocation();
        Ameaca.Posicao = {static_cast<float>(Onde.X), static_cast<float>(Onde.Y)};
        // Já vem no monge: a distância de agora cabe no alcance.
        Ameaca.Alcance = static_cast<float>(FVector::Dist2D(Onde, Lugar));
        Ameaca.ContraEsteMonge = true;
        Ameacas.push_back(Ameaca);
        OndeEstao.Add(Onde);
    }
    if (Ameacas.empty())
    {
        return;
    }
    const std::vector<PDS::Regras::FAvisoDeGolpe> Avisos = PDS::Regras::AvisosDeGolpe(
        {static_cast<float>(Lugar.X), static_cast<float>(Lugar.Y)}, {static_cast<float>(Frente.X), static_cast<float>(Frente.Y)},
        {static_cast<float>(OlharDaCamera.X), static_cast<float>(OlharDaCamera.Y)}, Ameacas);
    for (const PDS::Regras::FAvisoDeGolpe& Aviso : Avisos)
    {
        FPDSAvisoDeGolpe& Novo = AvisosDeGolpe.AddDefaulted_GetRef();
        Novo.Angulo = Aviso.Angulo;
        Novo.Urgencia = Aviso.Urgencia;
        Novo.Direcao = (OndeEstao[Aviso.Ameaca] - Lugar).GetSafeNormal2D();
    }
}

void APDSControleDoJogador::ApertouEntrar()
{
    if (GetPawn())
    {
        return;
    }
    if (APDSModoDeLuta* Modo = GetWorld()->GetAuthGameMode<APDSModoDeLuta>())
    {
        Modo->EntrarNaLuta(GetIndiceDoJogador());
    }
}

APDSModoDeLuta* APDSControleDoJogador::GetModo() const
{
    const UWorld* Mundo = GetWorld();
    return Mundo ? Mundo->GetAuthGameMode<APDSModoDeLuta>() : nullptr;
}

void APDSControleDoJogador::ApertouPausar()
{
    // Só quem está na luta pausa (quem está fora usa o Start para entrar).
    APDSModoDeLuta* Modo = GetModo();
    // O jogador 1 sozinho, jogando no teclado, não aperta o Start do controle 0 (que chega a ele): é quem chegou e
    // pegou o controle, e entra como jogador 2.
    const bool bStartDoControle = IsInputKeyDown(EKeys::Gamepad_Special_Right) || WasInputKeyJustPressed(EKeys::Gamepad_Special_Right);
    if (Modo && GetIndiceDoJogador() == 0 && GetPawn() && !Modo->EstaPausado() && bStartDoControle && Modo->EntrarNoControleDoUm())
    {
        return;
    }
    if (Modo && (GetPawn() || Modo->EstaPausado()))
    {
        Modo->ApertouPausa(GetIndiceDoJogador());
    }
}

void APDSControleDoJogador::NavegouNaPausa(const FInputActionValue& Valor)
{
    const float Eixo = Valor.Get<float>();
    APDSModoDeLuta* Modo = GetModo();
    if (Modo && FMath::Abs(Eixo) > 0.5f)
    {
        // Para cima no analógico ou na seta é o item de cima.
        Modo->NavegouNaPausa(GetIndiceDoJogador(), Eixo > 0.f ? -1 : 1);
    }
}

void APDSControleDoJogador::ConfirmouNaPausa()
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->ConfirmouNaPausa(GetIndiceDoJogador());
    }
}

void APDSControleDoJogador::VoltouNaPausa()
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->VoltouNaPausa(GetIndiceDoJogador());
    }
}

void APDSControleDoJogador::MoveuNaFoto(const FInputActionValue& Valor)
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->MoverNaFoto(GetIndiceDoJogador(), Valor.Get<FVector2D>());
    }
}

void APDSControleDoJogador::GirouNaFoto(const FInputActionValue& Valor)
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->GirarNaFoto(GetIndiceDoJogador(), Valor.Get<FVector2D>());
    }
}

void APDSControleDoJogador::SubiuNaFoto(const FInputActionValue& Valor)
{
    if (APDSModoDeLuta* Modo = GetModo())
    {
        Modo->SubirNaFoto(GetIndiceDoJogador(), Valor.Get<float>());
    }
}

void APDSControleDoJogador::AjustouNaFoto(const FInputActionValue& Valor)
{
    const float Eixo = Valor.Get<float>();
    APDSModoDeLuta* Modo = GetModo();
    if (Modo && FMath::Abs(Eixo) > 0.5f)
    {
        Modo->AjustouNaFoto(GetIndiceDoJogador(), Eixo > 0.f ? 1 : -1);
    }
}

void APDSControleDoJogador::LigarMapaDeQuemEstaFora(bool bLigar)
{
    if (!MapaDeQuemEstaFora || !GetLocalPlayer())
    {
        return;
    }
    if (UEnhancedInputLocalPlayerSubsystem* Subsistema = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (bLigar)
        {
            Subsistema->AddMappingContext(MapaDeQuemEstaFora, 1);
        }
        else
        {
            Subsistema->RemoveMappingContext(MapaDeQuemEstaFora);
        }
    }
}

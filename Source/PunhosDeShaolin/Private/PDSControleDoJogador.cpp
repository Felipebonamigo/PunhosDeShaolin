// PUNHOS DE SHAOLIN — o controle de cada jogador. Ver PDSControleDoJogador.h.
#include "PDSControleDoJogador.h"

#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSModoDeLuta.h"

int32 APDSControleDoJogador::GetIndiceDoJogador() const
{
    return UGameplayStatics::GetPlayerControllerID(const_cast<APDSControleDoJogador*>(this));
}

void APDSControleDoJogador::BeginPlay()
{
    Super::BeginPlay();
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
        Antigo->AoAgarrar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuAgarrao);
        Antigo->AoArremessar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMeuArremesso);
        Antigo->AoEsquivar.RemoveDynamic(this, &APDSControleDoJogador::QuandoMinhaEsquiva);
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
    Novo->AoAgarrar.AddDynamic(this, &APDSControleDoJogador::QuandoMeuAgarrao);
    Novo->AoArremessar.AddDynamic(this, &APDSControleDoJogador::QuandoMeuArremesso);
    Novo->AoEsquivar.AddDynamic(this, &APDSControleDoJogador::QuandoMinhaEsquiva);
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
    TocarVibracao(PDS::Regras::VibracaoDeAcertar(Reacao == EPDSReacao::Bloqueou, ReacaoForte(Reacao)));
}

void APDSControleDoJogador::QuandoMeuGolpeRecebido(AActor* Origem, float Dano, EPDSReacao Reacao, float VidaRestante)
{
    TocarVibracao(PDS::Regras::VibracaoDeReceber(Reacao == EPDSReacao::Bloqueou, ReacaoForte(Reacao),
        Reacao == EPDSReacao::Morto || VidaRestante <= 0.f));
}

void APDSControleDoJogador::QuandoMinhaFinalizacao(AActor* Alvo, int32 Pontos)
{
    TocarVibracao(PDS::Regras::EVibracao::Finalizacao);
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
    // Duração negativa: toca até o Stop; o pulso é medido pelo núcleo.
    return PlayDynamicForceFeedback(Forca, -1.f, bGrande, !bGrande, bGrande, !bGrande,
        Puxador != 0 ? EDynamicForceFeedbackAction::Update : EDynamicForceFeedbackAction::Start, Puxador);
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

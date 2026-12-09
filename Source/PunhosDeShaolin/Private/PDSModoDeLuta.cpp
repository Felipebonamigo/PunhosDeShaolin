// PUNHOS DE SHAOLIN — o modo de jogo das fases. Ver PDSModoDeLuta.h.
#include "PDSModoDeLuta.h"

#include "Engine/World.h"
#include "HAL/PlatformApplicationMisc.h"
#include "TimerManager.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "PDSControleDoJogador.h"
#include "PDSFase.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLutador.h"
#include "PunhosDeShaolin.h"

APDSModoDeLuta::APDSModoDeLuta()
{
    PlayerControllerClass = APDSControleDoJogador::StaticClass();
}

void APDSModoDeLuta::StartPlay()
{
    Super::StartPlay();
    // Um controle que cai no meio da luta pausa o jogo.
    AvisoDeAparelho = IPlatformInputDeviceMapper::Get().GetOnInputDeviceConnectionChange().AddUObject(this, &APDSModoDeLuta::QuandoAparelhoMudar);
    // A janela que perde o foco pausa (fora do editor). Com o jogo pausado o relógio para, e tanto faz: já pausou.
    if (bPausarSemFoco && !GetWorld()->IsPlayInEditor())
    {
        FTimerManager& Relogios = GetWorldTimerManager();
        Relogios.SetTimer(RelogioDoFoco, this, &APDSModoDeLuta::ConferirFoco, 0.25f, true);
    }
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Instancia)
    {
        return;
    }
    Instancia->AplicarControles();
    // Os jogadores 2 a 4 existem desde já (para o Start de cada controle chegar a alguém), com ou sem lutador.
    for (int32 Indice = 1; Indice < PDS::Regras::MaximoDeJogadores; ++Indice)
    {
        if (!UGameplayStatics::GetPlayerControllerFromID(this, Indice))
        {
            UGameplayStatics::CreatePlayer(this, Indice, true);
        }
    }
}

UClass* APDSModoDeLuta::GetDefaultPawnClassForController_Implementation(AController* Controle)
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    APlayerController* Jogador = Cast<APlayerController>(Controle);
    if (Instancia && Jogador)
    {
        const FName Monge = Instancia->GetMonge(UGameplayStatics::GetPlayerControllerID(Jogador));
        if (const TSubclassOf<APDSLutador>* Classe = Monges.Find(Monge))
        {
            if (*Classe)
            {
                return *Classe;
            }
        }
        if (!Monge.IsNone())
        {
            UE_LOG(LogPunhos, Warning, TEXT("O monge '%s' não está na tabela Monges do modo de luta; nasce o padrão."), *Monge.ToString());
        }
    }
    return Super::GetDefaultPawnClassForController_Implementation(Controle);
}

bool APDSModoDeLuta::PlayerCanRestart_Implementation(APlayerController* Jogador)
{
    const int32 Indice = Jogador ? UGameplayStatics::GetPlayerControllerID(Jogador) : 0;
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    const bool bDentro = Instancia ? Instancia->JogadorEntrou(Indice) : Indice == 0;
    return bDentro && Super::PlayerCanRestart_Implementation(Jogador);
}

bool APDSModoDeLuta::EntrarNaLuta(int32 Jogador)
{
    APlayerController* Controle = UGameplayStatics::GetPlayerControllerFromID(this, Jogador);
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Controle || Controle->GetPawn() || !Instancia || !Instancia->EntrarNaLuta(Jogador))
    {
        return false;
    }
    // O diretor da fase põe o recém-chegado perto do grupo e intocável (APDSDiretorDaFase::ComecarJogador).
    RestartPlayer(Controle);
    // A divisão do teclado pode ter mudado com ele dentro: todos refazem os mapas.
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (APDSLutador* Lutador = It->IsValid() ? Cast<APDSLutador>((*It)->GetPawn()) : nullptr)
        {
            Lutador->LigarMapas();
        }
    }
    return Controle->GetPawn() != nullptr;
}

// ── Pausa ────────────────────────────────────────────────────────────────────────────────

void APDSModoDeLuta::EndPlay(const EEndPlayReason::Type Motivo)
{
    IPlatformInputDeviceMapper::Get().GetOnInputDeviceConnectionChange().Remove(AvisoDeAparelho);
    if (Pausa.Pausado)
    {
        UGameplayStatics::SetGamePaused(this, false);
    }
    Super::EndPlay(Motivo);
}

EPDSItemDaPausa APDSModoDeLuta::GetItemDaPausa() const
{
    switch (PDS::Regras::ItemSelecionado(Pausa))
    {
    case PDS::Regras::EItemDaPausa::Opcoes: return EPDSItemDaPausa::Opcoes;
    case PDS::Regras::EItemDaPausa::RecomecarFase: return EPDSItemDaPausa::RecomecarFase;
    case PDS::Regras::EItemDaPausa::VoltarAoMenu: return EPDSItemDaPausa::VoltarAoMenu;
    case PDS::Regras::EItemDaPausa::Continuar: break;
    }
    return EPDSItemDaPausa::Continuar;
}

void APDSModoDeLuta::AplicarPausa()
{
    UGameplayStatics::SetGamePaused(this, Pausa.Pausado);
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::ApertouPausa(int32 Jogador)
{
    const bool bEstava = Pausa.Pausado;
    const PDS::Regras::EAcaoDaPausa Acao = PDS::Regras::ApertarPausa(Pausa, Jogador);
    if (!bEstava && Pausa.Pausado)
    {
        AplicarPausa();
        return;
    }
    Executar(Acao);
}

void APDSModoDeLuta::NavegouNaPausa(int32 Jogador, int32 Passo)
{
    if (!Pausa.Pausado)
    {
        return;
    }
    PDS::Regras::MoverNaPausa(Pausa, Jogador, Passo);
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::ConfirmouNaPausa(int32 Jogador)
{
    if (!Pausa.Pausado)
    {
        return;
    }
    Executar(PDS::Regras::ConfirmarNaPausa(Pausa, Jogador));
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::VoltouNaPausa(int32 Jogador)
{
    if (!Pausa.Pausado)
    {
        return;
    }
    Executar(PDS::Regras::VoltarNaPausa(Pausa, Jogador));
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::FecharOpcoesDaPausa()
{
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::Executar(PDS::Regras::EAcaoDaPausa Acao)
{
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    switch (Acao)
    {
    case PDS::Regras::EAcaoDaPausa::Nada:
        return;
    case PDS::Regras::EAcaoDaPausa::AbrirOpcoes:
        AoAbrirOpcoesNaPausa.Broadcast();
        return;
    case PDS::Regras::EAcaoDaPausa::Continuar:
        PDS::Regras::Despausar(Pausa);
        AplicarPausa();
        return;
    case PDS::Regras::EAcaoDaPausa::RecomecarFase:
        PDS::Regras::Despausar(Pausa);
        AplicarPausa();
        // A fase recomeça com o que cada monge trouxe para ela (vida, chi, pontos e vidas guardados na entrada).
        if (Instancia && Instancia->GetFaseAtual() > 0 && Instancia->AbrirFase(Instancia->GetFaseAtual()))
        {
            return;
        }
        if (Instancia)
        {
            Instancia->FecharIniciais();
        }
        UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
        return;
    case PDS::Regras::EAcaoDaPausa::VoltarAoMenu:
        PDS::Regras::Despausar(Pausa);
        AplicarPausa();
        if (Instancia)
        {
            Instancia->IrParaMenu();
        }
        return;
    }
}

void APDSModoDeLuta::ConferirFoco()
{
    const bool bTemFoco = FPlatformApplicationMisc::IsThisApplicationForeground();
    // Só na hora que perde (voltar à janela não despausa: o jogador volta quando quiser).
    if (bTinhaFoco && !bTemFoco && !Pausa.Pausado)
    {
        PDS::Regras::PausarPorFoco(Pausa);
        AplicarPausa();
    }
    bTinhaFoco = bTemFoco;
}

void APDSModoDeLuta::QuandoAparelhoMudar(EInputDeviceConnectionState Estado, FPlatformUserId Usuario, FInputDeviceId Aparelho)
{
    if (Estado != EInputDeviceConnectionState::Disconnected)
    {
        return;
    }
    // Só pausa se quem caiu tinha um monge na luta.
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* Controle = It->Get();
        if (Controle && Controle->GetPlatformUserId() == Usuario && Controle->GetPawn())
        {
            PDS::Regras::PausarPorControle(Pausa, UGameplayStatics::GetPlayerControllerID(Controle));
            AplicarPausa();
            return;
        }
    }
}

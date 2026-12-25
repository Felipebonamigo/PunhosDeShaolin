// PUNHOS DE SHAOLIN — o modo de jogo das fases. Ver PDSModoDeLuta.h.
#include "PDSModoDeLuta.h"

#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "CollisionQueryParams.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "EnhancedInputSubsystems.h"
#include "Misc/App.h"
#include "HAL/IConsoleManager.h"
#include "HAL/PlatformApplicationMisc.h"
#include "TimerManager.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "PDSComponenteCombate.h"
#include "PDSControleDoJogador.h"
#include "PDSDiretorDaFase.h"
#include "PDSFase.h"
#include "PDSHudDaLuta.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLutador.h"
#include "PDSTabelas.h"
#include "Misc/CoreDelegates.h"
#include "PunhosDeShaolin.h"

namespace
{
// Só para ensaio e gravação (o console não existe no jogo de loja): a luta corre com outra janela na frente.
TAutoConsoleVariable<int32> CVarPDSPausarSemFoco(
    TEXT("pds.PausarSemFoco"), 1,
    TEXT("Ensaio: 0 não pausa quando a janela perde o foco; vale para os mapas abertos dali em diante."),
    ECVF_Cheat);
}

APDSModoDeLuta::APDSModoDeLuta()
{
    PlayerControllerClass = APDSControleDoJogador::StaticClass();
    HUDClass = APDSHudDaLuta::StaticClass();
}

void APDSModoDeLuta::StartPlay()
{
    Super::StartPlay();
    // Um controle que cai no meio da luta pausa o jogo.
    AvisoDeAparelho = IPlatformInputDeviceMapper::Get().GetOnInputDeviceConnectionChange().AddUObject(this, &APDSModoDeLuta::QuandoAparelhoMudar);
    // O console suspende o jogo (o aparelho dorme, o jogador vai ao menu do sistema): volta pausado.
    PDS_AVISO_DE_IR_PARA_O_FUNDO().AddUObject(this, &APDSModoDeLuta::QuandoForParaOFundo);
    // A janela que perde o foco pausa (fora do editor). Com o jogo pausado o relógio para, e tanto faz: já pausou.
    if (CVarPDSPausarSemFoco.GetValueOnGameThread() != 0 && !GetWorld()->IsPlayInEditor())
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
    // O lutador do jogador 1 ganhou o controle antes do StartPlay (no Play do editor e no jogo empacotado) e ligou os
    // mapas com a divisão do teclado de antes do AplicarControles: refaz agora, com a divisão certa.
    RefazerMapasDosLutadores();
}

void APDSModoDeLuta::RefazerMapasDosLutadores()
{
    for (TActorIterator<APDSLutador> It(GetWorld()); It; ++It)
    {
        // Sem controle de jogador local, o LigarMapas não faz nada.
        It->LigarMapas();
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
    return EntrarNaLutaCom(Jogador, false);
}

bool APDSModoDeLuta::EntrarNoControleDoUm()
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    return Instancia && Instancia->PodeEntrarNoControleDoUm() && EntrarNaLutaCom(1, true);
}

bool APDSModoDeLuta::EntrarNaLutaCom(int32 Jogador, bool bNoControleDoUm)
{
    APlayerController* Controle = UGameplayStatics::GetPlayerControllerFromID(this, Jogador);
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (!Controle || Controle->GetPawn() || !Instancia)
    {
        return false;
    }
    // O fim de jogo já fechou: ninguém entra numa fase que acabou (a tela de fim espera a volta ao menu).
    for (TActorIterator<APDSDiretorDaFase> It(GetWorld()); It; ++It)
    {
        if (It->JogoEncerrado())
        {
            return false;
        }
    }
    const bool bDivididoAntes = Instancia->TecladoDividido();
    if (!Instancia->EntrarNaLuta(Jogador, bNoControleDoUm))
    {
        return false;
    }
    // Com "CONTINUAR?" aberto, o Start de quem chega também é um Start: todos voltam (bíblia, seção 40).
    for (TActorIterator<APDSDiretorDaFase> It(GetWorld()); It; ++It)
    {
        if (It->EstaNoContinuar())
        {
            It->AceitarContinuar();
        }
    }
    // O diretor da fase põe o recém-chegado perto do grupo e intocável (APDSDiretorDaFase::ComecarJogador).
    RestartPlayer(Controle);
    // A divisão do teclado mudou com ele dentro: todos refazem os mapas. Sem mudança, ninguém perde a tecla que
    // segurava (o lutador novo liga os dele ao ganhar o controle).
    if (Instancia->TecladoDividido() != bDivididoAntes)
    {
        RefazerMapasDosLutadores();
    }
    return Controle->GetPawn() != nullptr;
}

AActor* APDSModoDeLuta::ChoosePlayerStart_Implementation(AController* Jogador)
{
    if (APlayerController* Controle = Cast<APlayerController>(Jogador))
    {
        const FName Marca(*FString::FromInt(UGameplayStatics::GetPlayerControllerID(Controle) + 1));
        for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
        {
            if (It->PlayerStartTag == Marca)
            {
                return *It;
            }
        }
    }
    return Super::ChoosePlayerStart_Implementation(Jogador);
}

// ── Pausa ────────────────────────────────────────────────────────────────────────────────

void APDSModoDeLuta::EndPlay(const EEndPlayReason::Type Motivo)
{
    IPlatformInputDeviceMapper::Get().GetOnInputDeviceConnectionChange().Remove(AvisoDeAparelho);
    PDS_AVISO_DE_IR_PARA_O_FUNDO().RemoveAll(this);
    if (Foto.Aberto)
    {
        DevolverCameraDaFoto();
    }
    if (Pausa.Pausado)
    {
        UGameplayStatics::SetGamePaused(this, false);
    }
    Super::EndPlay(Motivo);
}

bool APDSModoDeLuta::DonoDaPausaEhAprendiz() const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    return Pausa.Pausado && Instancia && Instancia->EhAprendiz(Pausa.Dono);
}

EPDSItemDaPausa APDSModoDeLuta::GetItemDaPausa() const
{
    switch (PDS::Regras::ItemSelecionado(Pausa))
    {
    case PDS::Regras::EItemDaPausa::Opcoes: return EPDSItemDaPausa::Opcoes;
    case PDS::Regras::EItemDaPausa::ModoFoto: return EPDSItemDaPausa::ModoFoto;
    case PDS::Regras::EItemDaPausa::RecomecarFase: return EPDSItemDaPausa::RecomecarFase;
    case PDS::Regras::EItemDaPausa::VoltarAoMenu: return EPDSItemDaPausa::VoltarAoMenu;
    case PDS::Regras::EItemDaPausa::ModoAprendiz: return EPDSItemDaPausa::ModoAprendiz;
    case PDS::Regras::EItemDaPausa::Continuar: break;
    }
    return EPDSItemDaPausa::Continuar;
}

void APDSModoDeLuta::AplicarPausa()
{
    // Toda saída da pausa (Continuar, Start do dono, Recomeçar, Menu) devolve antes a câmera ao grupo.
    if (!Pausa.Pausado && Foto.Aberto)
    {
        DevolverCameraDaFoto();
    }
    UGameplayStatics::SetGamePaused(this, Pausa.Pausado);
    if (!Pausa.Pausado)
    {
        bOpcoesAbertas = false;
        // O botão que fechou a pausa (o A do Continuar, o Start) não vira golpe ao voltar, e o agarrar segurado
        // antes da pausa não segue levantando ninguém: cada um aperta de novo. O empurrão do analógico também zera
        // (solto na pausa, o Completed pode não chegar e o monge ficaria "correndo" parado, com o soco virando
        // investida); se ele continua segurado, o Triggered o repõe e a corrida recomeça.
        for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            APlayerController* Controle = It->Get();
            if (!Controle)
            {
                continue;
            }
            Controle->FlushPressedKeys();
            if (APDSLutador* Monge = Cast<APDSLutador>(Controle->GetPawn()))
            {
                if (Monge->Combate)
                {
                    Monge->Combate->DefinirSegurandoAgarrar(false);
                    Monge->Combate->DefinirEmpurrao(0.f);
                }
            }
        }
    }
    // A pausa cala a vibração de todos e apaga as marcas de golpe pelas costas (o PlayerTick não roda pausado).
    if (Pausa.Pausado)
    {
        for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
        {
            if (APDSControleDoJogador* Controle = Cast<APDSControleDoJogador>(It->Get()))
            {
                Controle->CalarVibracao();
                Controle->LimparAvisosDeGolpe();
            }
        }
    }
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::ApertouPausa(int32 Jogador)
{
    if (bOpcoesAbertas)
    {
        return;
    }
    // Depois de vencer a história, o resultado e a cena final seguem sem pausa: recomeçar a última fase contaria a
    // vitória duas vezes (a linha do placar, as vitórias, o final).
    const UPDSInstanciaDoJogo* DaPartida = UPDSInstanciaDoJogo::Obter(this);
    if (!Pausa.Pausado && DaPartida && DaPartida->VenceuAHistoriaAgora())
    {
        return;
    }
    // Com a tela "CONTINUAR?" aberta, o Start de qualquer um continua em vez de pausar. Logo depois do aceite, o
    // Start de quem apertou junto não pausa (dois jogadores apertando ao mesmo tempo).
    if (!Pausa.Pausado)
    {
        for (TActorIterator<APDSDiretorDaFase> It(GetWorld()); It; ++It)
        {
            if (It->EstaNoContinuar())
            {
                It->AceitarContinuar();
                return;
            }
            if (It->ContinuouHaPouco())
            {
                return;
            }
        }
    }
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
    if (!Pausa.Pausado || bOpcoesAbertas)
    {
        return;
    }
    if (Foto.Aberto)
    {
        if (PDS::Regras::MoverNoPainelDaFoto(Foto, QuemMexeNaFoto(Jogador), Passo))
        {
            AoMudarModoFoto.Broadcast();
        }
        return;
    }
    PDS::Regras::MoverNaPausa(Pausa, Jogador, Passo);
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::ConfirmouNaPausa(int32 Jogador)
{
    if (!Pausa.Pausado || bOpcoesAbertas)
    {
        return;
    }
    if (Foto.Aberto)
    {
        if (PDS::Regras::AlternarPainelDaFoto(Foto, QuemMexeNaFoto(Jogador)))
        {
            AoMudarModoFoto.Broadcast();
        }
        return;
    }
    const PDS::Regras::EAcaoDaPausa Confirmada = PDS::Regras::ConfirmarNaPausa(Pausa, Jogador);
    Executar(Confirmada);
    // O Aprendiz já avisa a pausa no Executar (um som ou animação no AoMudarPausa tocava duas vezes).
    if (Confirmada != PDS::Regras::EAcaoDaPausa::AlternarAprendiz)
    {
        AoMudarPausa.Broadcast();
    }
}

void APDSModoDeLuta::VoltouNaPausa(int32 Jogador)
{
    if (!Pausa.Pausado || bOpcoesAbertas)
    {
        return;
    }
    if (Foto.Aberto)
    {
        // Voltar fecha a foto e devolve o menu da pausa (o jogo continua parado).
        if (QuemMexeNaFoto(Jogador) == Foto.Dono)
        {
            DevolverCameraDaFoto();
            AoMudarPausa.Broadcast();
        }
        return;
    }
    Executar(PDS::Regras::VoltarNaPausa(Pausa, Jogador));
    AoMudarPausa.Broadcast();
}

void APDSModoDeLuta::FecharOpcoesDaPausa()
{
    bOpcoesAbertas = false;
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
        // Sem ninguém ouvindo (antes do WBP_Opcoes), a pausa segue com os botões dela.
        bOpcoesAbertas = AoAbrirOpcoesNaPausa.IsBound();
        AoAbrirOpcoesNaPausa.Broadcast();
        return;
    case PDS::Regras::EAcaoDaPausa::AbrirModoFoto:
        SoltarCameraDaFoto();
        return;
    case PDS::Regras::EAcaoDaPausa::AlternarAprendiz:
    {
        // Vale já, no monge do dono da pausa, e nas fases seguintes (fica na escolha). A pausa continua aberta.
        // Sem instância (mapa aberto direto) ou dono fora da escolha: nada muda, nem no monge.
        if (Instancia && Instancia->JogadorEntrou(Pausa.Dono))
        {
            const bool bLigado = Instancia->AlternarAprendizNaLuta(Pausa.Dono);
            APlayerController* Controle = UGameplayStatics::GetPlayerControllerFromID(this, Pausa.Dono);
            if (APDSLutador* Monge = Controle ? Cast<APDSLutador>(Controle->GetPawn()) : nullptr)
            {
                if (Monge->Combate)
                {
                    Monge->Combate->DefinirAprendiz(bLigado);
                }
            }
        }
        AoMudarPausa.Broadcast();
        return;
    }
    case PDS::Regras::EAcaoDaPausa::Continuar:
        PDS::Regras::Despausar(Pausa);
        AplicarPausa();
        return;
    case PDS::Regras::EAcaoDaPausa::RecomecarFase:
        PDS::Regras::Despausar(Pausa);
        AplicarPausa();
        // Recomeçando no meio do "CONTINUAR?" ou da arena: como no menu, o fim de jogo vale antes (recorde e placar).
        // As iniciais de um recorde feito agora ficam com as últimas usadas (não há tela para escrevê-las).
        for (TActorIterator<APDSDiretorDaFase> It(GetWorld()); It; ++It)
        {
            It->SairDaPartida();
        }
        if (Instancia)
        {
            Instancia->FecharIniciais();
        }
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
        // Saindo no meio do "CONTINUAR?" ou da arena: o fim de jogo vale agora, com recorde e placar.
        for (TActorIterator<APDSDiretorDaFase> It(GetWorld()); It; ++It)
        {
            It->SairDaPartida();
        }
        if (Instancia)
        {
            Instancia->IrParaMenu();
        }
        return;
    }
}

namespace
{
// O dono da pausa automática: o primeiro que ainda tem monge na luta (o jogador 1 pode ter saído; só o dono despausa).
int32 PrimeiroComMonge(UWorld* Mundo)
{
    for (FConstPlayerControllerIterator It = Mundo->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* Controle = It->Get();
        if (Controle && Controle->GetPawn())
        {
            return UGameplayStatics::GetPlayerControllerID(Controle);
        }
    }
    return 0;
}

// Depois de vencer a história, nenhuma pausa (a do Start já não abre): "Recomeçar fase" contaria a vitória duas vezes.
bool VenceuHaPouco(const UObject* Contexto)
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(Contexto);
    return Instancia && Instancia->VenceuAHistoriaAgora();
}
} // namespace

void APDSModoDeLuta::ConferirFoco()
{
    const bool bTemFoco = FPlatformApplicationMisc::IsThisApplicationForeground();
    // Só na hora que perde (voltar à janela não despausa: o jogador volta quando quiser).
    if (bTinhaFoco && !bTemFoco && !Pausa.Pausado && !VenceuHaPouco(this))
    {
        PDS::Regras::PausarPorFoco(Pausa, PrimeiroComMonge(GetWorld()));
        AplicarPausa();
    }
    bTinhaFoco = bTemFoco;
}

void APDSModoDeLuta::QuandoForParaOFundo()
{
    if (Pausa.Pausado || VenceuHaPouco(this))
    {
        return;     // a instância grava o salvo na hora por conta própria
    }
    PDS::Regras::PausarPorFoco(Pausa, PrimeiroComMonge(GetWorld()));
    AplicarPausa();
}

void APDSModoDeLuta::QuandoAparelhoMudar(EInputDeviceConnectionState Estado, FPlatformUserId Usuario, FInputDeviceId Aparelho)
{
    UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Estado == EInputDeviceConnectionState::Connected)
    {
        // Controle ligado com o jogador 1 sozinho: o arranjo segue os controles (o controle 0 passa a ser dele, e
        // quem pegar esse controle com ele no teclado entra com Start). Com mais gente, nada muda até a partida acabar.
        if (Instancia && Instancia->GetJogadoresNaEscolha() <= 1)
        {
            const bool bDivididoAntes = Instancia->TecladoDividido();
            Instancia->AplicarControles();
            if (Instancia->TecladoDividido() != bDivididoAntes)
            {
                RefazerMapasDosLutadores();
            }
        }
        return;
    }
    if (Estado != EInputDeviceConnectionState::Disconnected)
    {
        return;
    }
    // No PC, o dono do controle sai da distribuição: com o teclado sozinho com o 1, o controle 0 é do 2, não do 1
    // (que tem o mesmo usuário da plataforma).
    const int32 DonoDoControle = Instancia ? Instancia->GetJogadorDoAparelhoQueCaiu(Usuario) : -1;
    if (DonoDoControle >= 0)
    {
        APlayerController* Controle = UGameplayStatics::GetPlayerControllerFromID(this, DonoDoControle);
        if (Controle && Controle->GetPawn())
        {
            PDS::Regras::PausarPorControle(Pausa, DonoDoControle);
            if (Foto.Aberto && Foto.Dono != Pausa.Dono)
            {
                DevolverCameraDaFoto();
            }
            AplicarPausa();
        }
        return;
    }
    // Só pausa se quem caiu tinha um monge na luta.
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* Controle = It->Get();
        if (Controle && Controle->GetPlatformUserId() == Usuario && Controle->GetPawn())
        {
            PDS::Regras::PausarPorControle(Pausa, UGameplayStatics::GetPlayerControllerID(Controle));
            // A pausa mudou de dono: a foto do dono antigo fecha, e o menu fica com quem caiu.
            if (Foto.Aberto && Foto.Dono != Pausa.Dono)
            {
                DevolverCameraDaFoto();
            }
            AplicarPausa();
            return;
        }
    }
}

// ── Modo foto ────────────────────────────────────────────────────────────────────────────

namespace
{
FVector NaUnreal(const PDS::Regras::FPonto3& Ponto)
{
    return FVector(Ponto.X, Ponto.Y, Ponto.Z);
}

PDS::Regras::FPonto3 NoNucleo(const FVector& Ponto)
{
    return PDS::Regras::FPonto3{static_cast<float>(Ponto.X), static_cast<float>(Ponto.Y), static_cast<float>(Ponto.Z)};
}
} // namespace

static_assert(static_cast<int>(EPDSAjusteDaFoto::Recentrar) + 1 == PDS::Regras::QuantosAjustesDaFoto,
    "EPDSAjusteDaFoto e EAjusteDaFoto precisam ter os mesmos itens");
static_assert(static_cast<int>(EPDSFiltroDaFoto::Inverno) + 1 == PDS::Regras::QuantosFiltrosDaFoto,
    "EPDSFiltroDaFoto e EFiltroDaFoto precisam ter os mesmos itens");

UCameraComponent* APDSModoDeLuta::CameraDaFase() const
{
    return DiretorDaFoto ? DiretorDaFoto->Camera.Get() : nullptr;
}

bool APDSModoDeLuta::PodeAbrirModoFoto() const
{
    TActorIterator<APDSDiretorDaFase> It(GetWorld());
    if (!It)
    {
        return false;
    }
    const APDSDiretorDaFase* Diretor = *It;
    const APlayerController* Primeiro = UGameplayStatics::GetPlayerController(this, 0);
    return Diretor->bCameraDoGrupo && Diretor->Camera && Primeiro && Primeiro->GetViewTarget() == Diretor
        && !Diretor->EstaComALutaParada() && !Diretor->JogoEncerrado();
}

void APDSModoDeLuta::SoltarCameraDaFoto()
{
    if (Foto.Aberto || !Pausa.Pausado)
    {
        return;
    }
    if (!PodeAbrirModoFoto())
    {
        // Sem diretor (um mapa de teste), com a câmera do grupo desligada, ou com a luta parada (santuário,
        // resultado, Continuar?, história, fim de jogo): nada para soltar.
        UE_LOG(LogPunhos, Warning, TEXT("Modo foto: a tela não está olhando pela câmera do grupo com a luta andando."));
        return;
    }
    DiretorDaFoto = *TActorIterator<APDSDiretorDaFase>(GetWorld());
    UCameraComponent* Camera = CameraDaFase();
    if (!Camera)
    {
        DiretorDaFoto = nullptr;
        return;
    }
    // O tremor que estava rodando (um golpe forte, a chegada do chefe) ficaria congelado na foto.
    for (FConstPlayerControllerIterator Controles = GetWorld()->GetPlayerControllerIterator(); Controles; ++Controles)
    {
        APlayerController* Controle = Controles->Get();
        if (Controle && Controle->PlayerCameraManager)
        {
            Controle->PlayerCameraManager->StopAllCameraShakes(true);
        }
    }
    LugarAntesDaFoto = Camera->GetComponentLocation();
    GiroAntesDaFoto = Camera->GetComponentRotation();
    CampoAntesDaFoto = Camera->FieldOfView;
    PosAntesDaFoto = Camera->PostProcessSettings;
    PesoDoPosAntesDaFoto = Camera->PostProcessBlendWeight;
    PDS::Regras::AbrirModoFoto(Foto, Pausa.Dono, NoNucleo(DiretorDaFoto->GetOlharDaCamera()), DiretorDaFoto->GetChaoDoOlhar(),
        NoNucleo(LugarAntesDaFoto), static_cast<float>(GiroAntesDaFoto.Yaw), static_cast<float>(GiroAntesDaFoto.Pitch), CampoAntesDaFoto);
    LigarMapaDaFoto(Foto.Dono, true);
    AplicarFoto(false);
    AoMudarPausa.Broadcast();
    AoMudarModoFoto.Broadcast();
}

void APDSModoDeLuta::DevolverCameraDaFoto()
{
    if (!Foto.Aberto)
    {
        return;
    }
    LigarMapaDaFoto(Foto.Dono, false);
    if (UCameraComponent* Camera = CameraDaFase())
    {
        Camera->SetWorldLocationAndRotation(LugarAntesDaFoto, GiroAntesDaFoto);
        Camera->SetFieldOfView(CampoAntesDaFoto);
        Camera->PostProcessSettings = PosAntesDaFoto;
        Camera->PostProcessBlendWeight = PesoDoPosAntesDaFoto;
    }
    PDS::Regras::FecharModoFoto(Foto);
    DiretorDaFoto = nullptr;
    // Voltando ao menu da pausa, a câmera do grupo já aparece (o jogo segue parado).
    AtualizarVistaPausado();
    AoMudarModoFoto.Broadcast();
}

void APDSModoDeLuta::AplicarFoto(bool bVarrer)
{
    UCameraComponent* Camera = CameraDaFase();
    if (!Foto.Aberto || !Camera)
    {
        return;
    }
    // A câmera não atravessa parede: anda até onde bate (o núcleo já a prendeu no raio e acima do chão).
    FVector Destino = NaUnreal(Foto.Posicao);
    const FVector Origem = Camera->GetComponentLocation();
    FHitResult Batida;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(ModoFoto), false, DiretorDaFoto.Get());
    const FCollisionShape Esfera = FCollisionShape::MakeSphere(12.f);
    if (bVarrer && !Origem.Equals(Destino, 0.1f)
        && GetWorld()->SweepSingleByChannel(Batida, Origem, Destino, FQuat::Identity, ECC_Camera, Esfera, Parametros))
    {
        // Começando já dentro de algo (a câmera do grupo pode estar num galho, ou rente à parede), varre de novo
        // de fora dele: sai do que a prendia, mas não atravessa a próxima parede.
        if (Batida.bStartPenetrating)
        {
            const FVector Fora = Origem + Batida.Normal * (Batida.PenetrationDepth + 1.f);
            if (!GetWorld()->SweepSingleByChannel(Batida, Fora, Destino, FQuat::Identity, ECC_Camera, Esfera, Parametros))
            {
                Batida.Location = Destino;
            }
            else if (Batida.bStartPenetrating)
            {
                Batida.Location = Fora;
            }
        }
        Destino = Batida.Location;
        Foto.Posicao = NoNucleo(Destino);
    }
    Camera->SetWorldLocationAndRotation(Destino, FRotator(Foto.Inclinacao, Foto.Guinada, Foto.Rolagem));
    Camera->SetFieldOfView(Foto.CampoDeVisao);

    // A pós-produção: parte da que a câmera tinha e soma a da foto por cima. No filtro Natural e na vinheta de
    // abertura, a cor e a vinheta da fase ficam como estão (o volume de pós-produção do mapa manda).
    FPostProcessSettings Pos = PosAntesDaFoto;
    if (Foto.Filtro != PDS::Regras::EFiltroDaFoto::Natural)
    {
        const PDS::Regras::FCorDoFiltro Cor = PDS::Regras::DadosDoFiltro(Foto.Filtro);
        Pos.bOverride_ColorSaturation = true;
        Pos.ColorSaturation = FVector4(1.f, 1.f, 1.f, Cor.Saturacao);
        Pos.bOverride_ColorGain = true;
        Pos.ColorGain = FVector4(Cor.R, Cor.G, Cor.B, 1.f);
        Pos.bOverride_ColorContrast = true;
        Pos.ColorContrast = FVector4(1.f, 1.f, 1.f, Cor.Contraste);
    }
    if (!FMath::IsNearlyEqual(Foto.Vinheta, PDS::Regras::VinhetaDaFoto))
    {
        Pos.bOverride_VignetteIntensity = true;
        Pos.VignetteIntensity = Foto.Vinheta;
    }
    if (Foto.Desfoque > 0.f)
    {
        Pos.bOverride_DepthOfFieldFstop = true;
        Pos.DepthOfFieldFstop = PDS::Regras::AberturaDaFoto(Foto.Desfoque);
        Pos.bOverride_DepthOfFieldFocalDistance = true;
        Pos.DepthOfFieldFocalDistance = Foto.Foco > 0.f ? Foto.Foco : FocoAutomatico(Destino, Camera->GetForwardVector());
    }
    Camera->PostProcessSettings = Pos;
    Camera->PostProcessBlendWeight = 1.f;
    AtualizarVistaPausado();
}

float APDSModoDeLuta::FocoAutomatico(const FVector& Lugar, const FVector& Frente) const
{
    // O que está bem na frente da câmera solta (girou para o cenário: o foco vai nele, não no grupo lá atrás).
    FHitResult Batida;
    FCollisionQueryParams Parametros(SCENE_QUERY_STAT(FocoDaFoto), false, DiretorDaFoto.Get());
    const FVector Fim = Lugar + Frente.GetSafeNormal() * PDS::Regras::FocoMaximoDaFoto;
    if (GetWorld()->LineTraceSingleByChannel(Batida, Lugar, Fim, ECC_Visibility, Parametros))
    {
        return FMath::Max(1.f, static_cast<float>(Batida.Distance));
    }
    return PDS::Regras::DistanciaDoFoco(Foto);
}

void APDSModoDeLuta::AtualizarVistaPausado()
{
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* Controle = It->Get();
        if (Controle && Controle->PlayerCameraManager)
        {
            Controle->PlayerCameraManager->UpdateCamera(static_cast<float>(FApp::GetDeltaTime()));
        }
    }
}

int32 APDSModoDeLuta::QuemMexeNaFoto(int32 Jogador) const
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    return Foto.Aberto && Jogador == 0 && Instancia && Instancia->TecladoDividido() ? Foto.Dono : Jogador;
}

void APDSModoDeLuta::LigarMapaDaFoto(int32 Jogador, bool bLigar)
{
    // No teclado dividido, o teclado do dono chega pelo jogador 0: o mapa liga lá também.
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    if (Jogador != 0 && Instancia && Instancia->TecladoDividido())
    {
        LigarMapaDaFoto(0, bLigar);
    }
    APDSControleDoJogador* Controle = Cast<APDSControleDoJogador>(UGameplayStatics::GetPlayerControllerFromID(this, Jogador));
    if (!Controle || !Controle->MapaDaFoto || !Controle->GetLocalPlayer())
    {
        return;
    }
    if (UEnhancedInputLocalPlayerSubsystem* Subsistema = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controle->GetLocalPlayer()))
    {
        // Prioridade alta: os analógicos e gatilhos do mapa da foto tapam os do mapa dos monges.
        if (bLigar)
        {
            Subsistema->AddMappingContext(Controle->MapaDaFoto, 10);
        }
        else
        {
            Subsistema->RemoveMappingContext(Controle->MapaDaFoto);
        }
    }
}

void APDSModoDeLuta::MoverNaFoto(int32 Jogador, FVector2D Analogico)
{
    // O jogo está pausado: o tempo que conta é o do quadro de verdade, não o do mundo.
    if (PDS::Regras::MoverFoto(Foto, QuemMexeNaFoto(Jogador), static_cast<float>(Analogico.Y), static_cast<float>(Analogico.X), 0.f, static_cast<float>(FApp::GetDeltaTime())))
    {
        AplicarFoto(true);
    }
}

void APDSModoDeLuta::GirarNaFoto(int32 Jogador, FVector2D Analogico)
{
    if (PDS::Regras::GirarFoto(Foto, QuemMexeNaFoto(Jogador), static_cast<float>(Analogico.X), static_cast<float>(Analogico.Y), static_cast<float>(FApp::GetDeltaTime())))
    {
        AplicarFoto(true);
    }
}

void APDSModoDeLuta::SubirNaFoto(int32 Jogador, float Valor)
{
    if (PDS::Regras::MoverFoto(Foto, QuemMexeNaFoto(Jogador), 0.f, 0.f, Valor, static_cast<float>(FApp::GetDeltaTime())))
    {
        AplicarFoto(true);
    }
}

void APDSModoDeLuta::AjustouNaFoto(int32 Jogador, int32 Passo)
{
    if (PDS::Regras::AjustarFoto(Foto, QuemMexeNaFoto(Jogador), Passo))
    {
        AplicarFoto(false);
        AoMudarModoFoto.Broadcast();
    }
}

EPDSAjusteDaFoto APDSModoDeLuta::GetAjusteDaFoto() const
{
    return static_cast<EPDSAjusteDaFoto>(static_cast<uint8>(PDS::Regras::AjusteMarcado(Foto)));
}

EPDSFiltroDaFoto APDSModoDeLuta::GetFiltroDaFoto() const
{
    return static_cast<EPDSFiltroDaFoto>(static_cast<uint8>(Foto.Filtro));
}

FText APDSModoDeLuta::GetNomeDoAjusteDaFoto(EPDSAjusteDaFoto Ajuste) const
{
    const std::string Nome = PDS::Regras::NomeDoAjusteDaFoto(static_cast<PDS::Regras::EAjusteDaFoto>(static_cast<uint8>(Ajuste)));
    return FText::FromString(PDSTextoDaTela(Nome));
}

FText APDSModoDeLuta::GetValorDoAjusteDaFoto(EPDSAjusteDaFoto Ajuste) const
{
    // Montado no núcleo (número, "Automático", nome do filtro): já vem no idioma do jogo.
    const std::string Valor = PDS::Regras::ValorDoAjusteDaFoto(Foto, static_cast<PDS::Regras::EAjusteDaFoto>(static_cast<uint8>(Ajuste)));
    return FText::FromString(UTF8_TO_TCHAR(Valor.c_str()));
}

// PUNHOS DE SHAOLIN — o modo de jogo das fases. Ver PDSModoDeLuta.h.
#include "PDSModoDeLuta.h"

#include "Engine/World.h"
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

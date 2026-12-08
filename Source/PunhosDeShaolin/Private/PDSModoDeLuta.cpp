// PUNHOS DE SHAOLIN — o modo de jogo das fases. Ver PDSModoDeLuta.h.
#include "PDSModoDeLuta.h"

#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "PDSInstanciaDoJogo.h"
#include "PDSLutador.h"
#include "PunhosDeShaolin.h"

UClass* APDSModoDeLuta::GetDefaultPawnClassForController_Implementation(AController* Controle)
{
    const UPDSInstanciaDoJogo* Instancia = UPDSInstanciaDoJogo::Obter(this);
    APlayerController* Jogador = Cast<APlayerController>(Controle);
    if (Instancia && Jogador)
    {
        const int32 Indice = UGameplayStatics::GetPlayerControllerID(Jogador);
        const FName Monge = Instancia->GetMonge(Indice);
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

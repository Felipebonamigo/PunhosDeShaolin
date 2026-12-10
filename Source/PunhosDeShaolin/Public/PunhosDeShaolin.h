// PUNHOS DE SHAOLIN — módulo principal do jogo.
#pragma once

#include "CoreMinimal.h"

#include "Misc/CoreDelegates.h"
#include "Misc/EngineVersionComparison.h"

DECLARE_LOG_CATEGORY_EXTERN(LogPunhos, Log, All);

// O aviso de que o jogo vai para o fundo (o console suspende, o jogador abre o menu do sistema). Desde a 5.5 a
// Unreal o dá por uma função (o membro estático ficou obsoleto); se a 5.8 não compilar aqui, trocar pela outra forma.
#if UE_VERSION_NEWER_THAN(5, 4, 99)
#define PDS_AVISO_DE_IR_PARA_O_FUNDO() FCoreDelegates::GetApplicationWillEnterBackgroundDelegate()
#else
#define PDS_AVISO_DE_IR_PARA_O_FUNDO() FCoreDelegates::ApplicationWillEnterBackgroundDelegate
#endif

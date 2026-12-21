// PUNHOS DE SHAOLIN — módulo principal do jogo.
#pragma once

#include "CoreMinimal.h"

#include "Misc/CoreDelegates.h"
#include "Misc/EngineVersionComparison.h"

DECLARE_LOG_CATEGORY_EXTERN(LogPunhos, Log, All);

// O aviso de que o jogo vai para o fundo (o console suspende, o jogador abre o menu do sistema). Na 5.8 ainda é o
// membro estático de FCoreDelegates (conferido na compilação do PC-01, 21/12/2026).
#define PDS_AVISO_DE_IR_PARA_O_FUNDO() FCoreDelegates::ApplicationWillEnterBackgroundDelegate

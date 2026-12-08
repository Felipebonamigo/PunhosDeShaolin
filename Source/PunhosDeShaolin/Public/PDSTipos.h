// PUNHOS DE SHAOLIN — tipos que a Unreal e o Blueprint enxergam. Espelham os do núcleo (Nucleo/PDSRegras.h).
#pragma once

#include "CoreMinimal.h"
#include "PDSTipos.generated.h"

UENUM(BlueprintType)
enum class EPDSLado : uint8
{
    Jogador,
    Inimigo,
};

UENUM(BlueprintType)
enum class EPDSEstado : uint8
{
    Livre,          // pode andar e atacar
    Atacando,
    Defendendo,
    Atingido,       // cambaleando
    Lancado,        // no ar depois de um golpe
    Caido,
    Levantando,
    Tonto,          // pode ser finalizado
    Morto,
};

UENUM(BlueprintType)
enum class EPDSReacao : uint8
{
    Bloqueou,
    Atingido,
    Lancado,
    Malabarismo,
    Derrubado,
    Aguentou,
    Morto,
};

UENUM(BlueprintType)
enum class EPDSDificuldade : uint8
{
    Facil,
    Normal,
    Dificil,
};

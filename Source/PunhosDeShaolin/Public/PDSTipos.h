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
    Agarrando,      // segurando alguém pela frente
    Agarrado,       // preso, sem agir
    Arremessando,   // acabou de jogar o preso
    Arremessado,    // voando, atropela quem estiver no caminho
    Finalizando,    // intocável até o fim da finalização
    Finalizado,     // morre no meio da finalização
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
enum class EPDSItem : uint8
{
    Cha,            // cura 35
    Pergaminho,     // enche 60 de chi
};

UENUM(BlueprintType)
enum class EPDSDificuldade : uint8
{
    Facil,
    Normal,
    Dificil,
};

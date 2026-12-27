// PUNHOS DE SHAOLIN — o puzzle do Bambuzal, o caminho da névoa (docs/historia-longa.md, seção 9). Regras puras, sem Unreal.
//
// Uma clareira com três trilhas iguais. Só numa as lanternas balançam contra o vento: é a certa.
//   - A errada devolve o grupo ao começo da clareira; as duas primeiras vezes, com um bando de lobos.
//   - Ninguém fica preso: a dica e a abertura sem prêmio vêm nas mesmas horas do puzzle dos sinos.
#pragma once

#include "PDSIa.h"
#include "PDSSinos.h"

namespace PDS
{
namespace Regras
{

constexpr int TrilhasDaNevoa = 3;               // da esquerda para a direita
constexpr int BandosDaNevoa = 2;                // do terceiro erro em diante, só devolve
constexpr float InclinacaoMinima = 14.f;         // graus: nunca param de pé, senão não se vê para onde vão
constexpr float InclinacaoMaxima = 32.f;

struct FPuzzleDaNevoa
{
    int Certa = 0;
    bool Acordado = false;      // alguém chegou à clareira
    bool Aberto = false;
    bool ComPremio = false;     // achou a trilha, não foi pelo tempo
    int Erros = 0;
    float Tempo = 0.f;          // s desde que acordou
};

enum class EEventoDaNevoa { Nada, ErradaComLobos, Errada, Resolvido };

struct FAvancoDaNevoa
{
    bool AcendeuDica = false;
    bool AbriuSozinho = false;
};

FPuzzleDaNevoa ComecarNevoa(FAleatorio& Sorte);
void AcordarNevoa(FPuzzleDaNevoa& Puzzle);
EEventoDaNevoa EntrarNaTrilha(FPuzzleDaNevoa& Puzzle, int Trilha);
FAvancoDaNevoa AvancarNevoa(FPuzzleDaNevoa& Puzzle, float Dt);
// A trilha cujas lanternas acendem mais forte como dica, ou -1.
int TrilhaDaDica(const FPuzzleDaNevoa& Puzzle);
// Graus: positivo, para onde o vento vai. Todas no mesmo ritmo: a diferença é só o lado.
float InclinacaoDaLanterna(const FPuzzleDaNevoa& Puzzle, int Trilha, float Segundos);

} // namespace Regras
} // namespace PDS

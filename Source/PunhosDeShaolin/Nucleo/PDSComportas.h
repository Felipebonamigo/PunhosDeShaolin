// PUNHOS DE SHAOLIN — o puzzle da Cisterna, as quatro comportas (docs/historia-longa.md, seção 9). Regras puras, sem Unreal.
//
// Quatro câmaras em fila, cada uma cheia ou vazia, e uma comporta em cada. Bater numa comporta vira a câmara dela e a seguinte: a água sai de um
// lado e entra no outro. A última só vira a dela. A água do caminho baixa um andar por câmara vazia: com as quatro vazias, passa-se.
//   - Sempre tem saída, em duas ou três batidas, em qualquer ordem: a mesma comporta duas vezes volta ao que era.
//   - A sequência de socos na mesma comporta conta como uma batida só.
//   - Ninguém fica preso: a dica e a abertura sem prêmio vêm nas mesmas horas do puzzle dos sinos.
#pragma once

#include "PDSIa.h"
#include "PDSSinos.h"

namespace PDS
{
namespace Regras
{

constexpr int QuantasComportas = 4;             // na ordem do caminho
constexpr float TempoDaAgua = 1.6f;             // s para a água do caminho mudar um andar

struct FPuzzleDasComportas
{
    bool Cheia[QuantasComportas] = { true, true, true, true };
    bool Acordado = false;      // alguém chegou à cisterna
    bool Aberto = false;
    bool ComPremio = false;     // esvaziou batendo, não pelo tempo
    int Batidas = 0;
    float Tempo = 0.f;          // s desde que acordou
    int Ultima = -1;            // a última comporta batida, e há quanto tempo
    float DesdeAUltima = 1e9f;
    float Altura = 1.f;         // a água do caminho: 1 cheia, 0 vazia; segue as câmaras devagar
};

enum class EEventoDasComportas { Nada, Virou, Resolvido };

struct FAvancoDasComportas
{
    bool AcendeuDica = false;
    bool AbriuSozinho = false;
};

FPuzzleDasComportas ComecarComportas(FAleatorio& Sorte);
void AcordarComportas(FPuzzleDasComportas& Puzzle);
EEventoDasComportas BaterNaComporta(FPuzzleDasComportas& Puzzle, int Comporta);
FAvancoDasComportas AvancarComportas(FPuzzleDasComportas& Puzzle, float Dt);
int CamarasCheias(const FPuzzleDasComportas& Puzzle);
// Quantas batidas faltam, no caminho mais curto.
int BatidasQueFaltam(const FPuzzleDasComportas& Puzzle);
// A comporta que acende como dica, ou -1.
int ComportaDaDica(const FPuzzleDasComportas& Puzzle);

} // namespace Regras
} // namespace PDS

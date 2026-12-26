// PUNHOS DE SHAOLIN — o puzzle dos três sinos do portão (docs/historia-longa.md, seção 9). Regras puras, sem Unreal.
//
// O portão repete três toques, do grave ao agudo; os sinos estão fora de ordem no pátio. Tocam-se na mesma ordem, no
// soco ou jogando alguém neles.
//   - A sequência de socos no mesmo sino conta como um toque só.
//   - Errar recomeça a melodia (e a ponte chama inimigos).
//   - Ninguém fica preso: aos 40 s o sino da vez acende; aos 90 s o portão abre sozinho, sem o prêmio.
#pragma once

namespace PDS
{
namespace Regras
{

constexpr int QuantosSinos = 3;                 // 0 grave, 1 médio, 2 agudo: a ordem da melodia
constexpr float IntervaloDaMelodia = 0.8f;      // s entre as notas do portão
constexpr float DescansoDaMelodia = 5.f;        // s entre uma repetição e outra
constexpr float SilencioDoPortao = 3.f;         // s calado depois de alguém tocar um sino
constexpr float JanelaDoMesmoToque = 1.2f;      // s: bater de novo no mesmo sino é o mesmo toque
constexpr float TempoDaDica = 40.f;             // s desde que alguém chegou ao portão
constexpr float TempoDeAbrir = 90.f;

struct FPuzzleDosSinos
{
    bool Acordado = false;      // alguém chegou perto do portão
    bool Aberto = false;
    bool ComPremio = false;     // abriu tocando, não pelo tempo
    int Passo = 0;              // quantos já tocaram certo: o sino da vez
    int Erros = 0;
    float Tempo = 0.f;          // s desde que acordou
    int Ultimo = -1;            // o último sino tocado, e há quanto tempo
    float DesdeOUltimo = 1e9f;
    int ProximaNota = 0;        // a melodia do portão
    float AteANota = 0.5f;
};

enum class EEventoDosSinos { Nada, Certo, Errado, Resolvido };

struct FAvancoDosSinos
{
    int Nota = -1;              // o portão toca esta nota agora (-1: nenhuma)
    bool AcendeuDica = false;
    bool AbriuSozinho = false;
};

void AcordarSinos(FPuzzleDosSinos& Puzzle);
EEventoDosSinos BaterNoSino(FPuzzleDosSinos& Puzzle, int Sino);
FAvancoDosSinos AvancarSinos(FPuzzleDosSinos& Puzzle, float Dt);
// O sino que acende como dica, ou -1.
int SinoDaDica(const FPuzzleDosSinos& Puzzle);

} // namespace Regras
} // namespace PDS

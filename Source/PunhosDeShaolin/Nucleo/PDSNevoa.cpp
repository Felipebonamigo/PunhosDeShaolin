// PUNHOS DE SHAOLIN — o caminho da névoa. Ver PDSNevoa.h.
#include "PDSNevoa.h"

#include <algorithm>
#include <cmath>

namespace PDS
{
namespace Regras
{

FPuzzleDaNevoa ComecarNevoa(FAleatorio& Sorte)
{
    FPuzzleDaNevoa Puzzle;
    Puzzle.Certa = std::min(TrilhasDaNevoa - 1, static_cast<int>(Sorte.Entre(0.f, static_cast<float>(TrilhasDaNevoa))));
    return Puzzle;
}

void AcordarNevoa(FPuzzleDaNevoa& Puzzle)
{
    Puzzle.Acordado = true;
}

EEventoDaNevoa EntrarNaTrilha(FPuzzleDaNevoa& Puzzle, int Trilha)
{
    if (!Puzzle.Acordado || Puzzle.Aberto || Trilha < 0 || Trilha >= TrilhasDaNevoa) return EEventoDaNevoa::Nada;
    if (Trilha == Puzzle.Certa)
    {
        Puzzle.Aberto = true;
        Puzzle.ComPremio = true;
        return EEventoDaNevoa::Resolvido;
    }
    return ++Puzzle.Erros <= BandosDaNevoa ? EEventoDaNevoa::ErradaComLobos : EEventoDaNevoa::Errada;
}

FAvancoDaNevoa AvancarNevoa(FPuzzleDaNevoa& Puzzle, float Dt)
{
    FAvancoDaNevoa Avanco;
    if (!Puzzle.Acordado || Puzzle.Aberto) return Avanco;
    const float Antes = Puzzle.Tempo;
    Puzzle.Tempo += Dt;
    if (Puzzle.Tempo >= TempoDeAbrir)
    {
        Puzzle.Aberto = true;
        Avanco.AbriuSozinho = true;
        return Avanco;
    }
    Avanco.AcendeuDica = Antes < TempoDaDica && Puzzle.Tempo >= TempoDaDica;
    return Avanco;
}

int TrilhaDaDica(const FPuzzleDaNevoa& Puzzle)
{
    return Puzzle.Acordado && !Puzzle.Aberto && Puzzle.Tempo >= TempoDaDica ? Puzzle.Certa : -1;
}

float InclinacaoDaLanterna(const FPuzzleDaNevoa& Puzzle, int Trilha, float Segundos)
{
    // A rajada: duas ondas de ritmos diferentes, para o balanço não parecer de relógio.
    const float Rajada = 0.5f + 0.3f * std::sin(Segundos * 1.7f) + 0.2f * std::sin(Segundos * 2.9f + 1.f);
    const float Graus = InclinacaoMinima + (InclinacaoMaxima - InclinacaoMinima) * Rajada;
    return Trilha == Puzzle.Certa ? -Graus : Graus;
}

} // namespace Regras
} // namespace PDS

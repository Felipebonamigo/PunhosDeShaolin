// PUNHOS DE SHAOLIN — o puzzle dos três sinos. Ver PDSSinos.h.
#include "PDSSinos.h"

namespace PDS
{
namespace Regras
{

void AcordarSinos(FPuzzleDosSinos& Puzzle)
{
    Puzzle.Acordado = true;
}

EEventoDosSinos BaterNoSino(FPuzzleDosSinos& Puzzle, int Sino)
{
    if (!Puzzle.Acordado || Puzzle.Aberto || Sino < 0 || Sino >= QuantosSinos)
    {
        return EEventoDosSinos::Nada;
    }
    const bool MesmoToque = Sino == Puzzle.Ultimo && Puzzle.DesdeOUltimo < JanelaDoMesmoToque;
    Puzzle.Ultimo = Sino;
    Puzzle.DesdeOUltimo = 0.f;
    if (MesmoToque)
    {
        return EEventoDosSinos::Nada;
    }
    if (Sino == Puzzle.Passo)
    {
        if (++Puzzle.Passo < QuantosSinos)
        {
            return EEventoDosSinos::Certo;
        }
        Puzzle.Aberto = true;
        Puzzle.ComPremio = true;
        return EEventoDosSinos::Resolvido;
    }
    if (Sino == Puzzle.Passo - 1)
    {
        return EEventoDosSinos::Nada;       // de novo o que acabou de acertar: não ajuda nem atrapalha
    }
    Puzzle.Passo = 0;
    ++Puzzle.Erros;
    return EEventoDosSinos::Errado;
}

FAvancoDosSinos AvancarSinos(FPuzzleDosSinos& Puzzle, float Dt)
{
    FAvancoDosSinos Avanco;
    if (!Puzzle.Acordado || Puzzle.Aberto || Dt <= 0.f)
    {
        return Avanco;
    }
    const float Antes = Puzzle.Tempo;
    Puzzle.Tempo += Dt;
    Puzzle.DesdeOUltimo += Dt;
    if (Puzzle.Tempo >= TempoDeAbrir)
    {
        Puzzle.Aberto = true;
        Avanco.AbriuSozinho = true;
        return Avanco;
    }
    Avanco.AcendeuDica = Antes < TempoDaDica && Puzzle.Tempo >= TempoDaDica;
    if (Puzzle.DesdeOUltimo < SilencioDoPortao)
    {
        // Cala-se enquanto se toca, e depois recomeça do grave.
        Puzzle.ProximaNota = 0;
        Puzzle.AteANota = 0.f;
        return Avanco;
    }
    Puzzle.AteANota -= Dt;
    if (Puzzle.AteANota <= 0.f)
    {
        Avanco.Nota = Puzzle.ProximaNota;
        Puzzle.ProximaNota = (Puzzle.ProximaNota + 1) % QuantosSinos;
        Puzzle.AteANota = Puzzle.ProximaNota == 0 ? DescansoDaMelodia : IntervaloDaMelodia;
    }
    return Avanco;
}

int SinoDaDica(const FPuzzleDosSinos& Puzzle)
{
    return Puzzle.Acordado && !Puzzle.Aberto && Puzzle.Tempo >= TempoDaDica ? Puzzle.Passo : -1;
}

} // namespace Regras
} // namespace PDS

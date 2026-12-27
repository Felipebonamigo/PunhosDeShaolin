// PUNHOS DE SHAOLIN — o puzzle dos quatro selos. Ver PDSSelos.h.
#include "PDSSelos.h"

namespace PDS
{
namespace Regras
{

EGolpeDoSelo GolpeDoSelo(int Selo)
{
    constexpr EGolpeDoSelo Ordem[QuantosSelos] = { EGolpeDoSelo::Fraco, EGolpeDoSelo::Forte, EGolpeDoSelo::Arremesso, EGolpeDoSelo::Poder };
    return Selo >= 0 && Selo < QuantosSelos ? Ordem[Selo] : EGolpeDoSelo::Fraco;
}

void AcordarSelos(FPuzzleDosSelos& Puzzle)
{
    Puzzle.Acordado = true;
}

int SeloAceso(const FPuzzleDosSelos& Puzzle)
{
    return Puzzle.Acordado && !Puzzle.Aberto ? Puzzle.Passo : -1;
}

EGolpeDoSelo QueGolpeE(const FGolpe& Golpe)
{
    if (Golpe.Chi > 0 || Golpe.Tipo == ETipoGolpe::Projetil)
    {
        return EGolpeDoSelo::Poder;
    }
    return Golpe.Derruba || Golpe.Lanca > 0.f ? EGolpeDoSelo::Forte : EGolpeDoSelo::Fraco;
}

EEventoDosSelos BaterNoSelo(FPuzzleDosSelos& Puzzle, int Selo, EGolpeDoSelo Golpe, bool LutandoAli)
{
    if (Selo < 0 || Selo != SeloAceso(Puzzle))
    {
        return EEventoDosSelos::Nada;
    }
    if (Golpe != GolpeDoSelo(Selo))
    {
        if (LutandoAli)
        {
            return EEventoDosSelos::Nada;
        }
        const bool MesmaSequencia = Puzzle.DesdeOErro < JanelaDoMesmoToque;
        Puzzle.DesdeOErro = 0.f;
        if (MesmaSequencia)
        {
            return EEventoDosSelos::Nada;
        }
        ++Puzzle.Erros;
        return EEventoDosSelos::Errado;
    }
    if (++Puzzle.Passo < QuantosSelos)
    {
        return EEventoDosSelos::Quebrou;
    }
    Puzzle.Aberto = true;
    Puzzle.ComPremio = true;
    return EEventoDosSelos::Resolvido;
}

FAvancoDosSelos AvancarSelos(FPuzzleDosSelos& Puzzle, float Dt)
{
    FAvancoDosSelos Avanco;
    if (!Puzzle.Acordado || Puzzle.Aberto || Dt <= 0.f)
    {
        return Avanco;
    }
    const float Antes = Puzzle.Tempo;
    Puzzle.Tempo += Dt;
    Puzzle.DesdeOErro += Dt;
    if (Puzzle.Tempo >= TempoDeAbrir)
    {
        Puzzle.Aberto = true;
        Avanco.AbriuSozinho = true;
        return Avanco;
    }
    Avanco.AcendeuDica = Antes < TempoDaDica && Puzzle.Tempo >= TempoDaDica;
    return Avanco;
}

bool PedeAlguemParaArremessar(const FPuzzleDosSelos& Puzzle)
{
    const int Selo = SeloAceso(Puzzle);
    return Selo >= 0 && GolpeDoSelo(Selo) == EGolpeDoSelo::Arremesso;
}

bool PedeChi(const FPuzzleDosSelos& Puzzle)
{
    const int Selo = SeloAceso(Puzzle);
    return Selo >= 0 && GolpeDoSelo(Selo) == EGolpeDoSelo::Poder;
}

bool MostraODesenho(const FPuzzleDosSelos& Puzzle)
{
    return SeloAceso(Puzzle) >= 0 && Puzzle.Tempo >= TempoDaDica;
}

} // namespace Regras
} // namespace PDS

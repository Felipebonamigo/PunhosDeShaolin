// PUNHOS DE SHAOLIN — as quatro comportas. Ver PDSComportas.h.
#include "PDSComportas.h"

#include <algorithm>
#include <utility>

namespace PDS
{
namespace Regras
{
namespace
{
void Virar(FPuzzleDasComportas& Puzzle, int Comporta)
{
    Puzzle.Cheia[Comporta] = !Puzzle.Cheia[Comporta];
    if (Comporta + 1 < QuantasComportas) Puzzle.Cheia[Comporta + 1] = !Puzzle.Cheia[Comporta + 1];
}

// As comportas a bater: só a própria (ou a anterior) muda uma câmara, então da primeira para a última a escolha é uma só.
void Saida(const FPuzzleDasComportas& Puzzle, bool (&Bate)[QuantasComportas])
{
    bool Anterior = false;
    for (int k = 0; k < QuantasComportas; ++k)
    {
        Bate[k] = Puzzle.Cheia[k] != Anterior;
        Anterior = Bate[k];
    }
}
} // namespace

FPuzzleDasComportas ComecarComportas(FAleatorio& Sorte)
{
    FPuzzleDasComportas Puzzle;
    for (bool& Cheia : Puzzle.Cheia) Cheia = false;
    // De tudo vazio, bate em duas ou três comportas diferentes: a saída é bater nas mesmas.
    const auto Sortear = [&Sorte](int Quantos) { return std::min(Quantos - 1, static_cast<int>(Sorte.Entre(0.f, static_cast<float>(Quantos)))); };
    int Restam[QuantasComportas] = { 0, 1, 2, 3 };
    const int Batidas = 2 + Sortear(2);
    for (int i = 0; i < Batidas; ++i)
    {
        std::swap(Restam[i], Restam[i + Sortear(QuantasComportas - i)]);
        Virar(Puzzle, Restam[i]);
    }
    Puzzle.Altura = static_cast<float>(CamarasCheias(Puzzle)) / QuantasComportas;
    return Puzzle;
}

void AcordarComportas(FPuzzleDasComportas& Puzzle)
{
    Puzzle.Acordado = true;
}

EEventoDasComportas BaterNaComporta(FPuzzleDasComportas& Puzzle, int Comporta)
{
    if (!Puzzle.Acordado || Puzzle.Aberto || Comporta < 0 || Comporta >= QuantasComportas) return EEventoDasComportas::Nada;
    if (Comporta == Puzzle.Ultima && Puzzle.DesdeAUltima < JanelaDoMesmoToque) return EEventoDasComportas::Nada;
    Puzzle.Ultima = Comporta;
    Puzzle.DesdeAUltima = 0.f;
    ++Puzzle.Batidas;
    Virar(Puzzle, Comporta);
    if (CamarasCheias(Puzzle) > 0) return EEventoDasComportas::Virou;
    Puzzle.Aberto = true;
    Puzzle.ComPremio = true;
    return EEventoDasComportas::Resolvido;
}

FAvancoDasComportas AvancarComportas(FPuzzleDasComportas& Puzzle, float Dt)
{
    FAvancoDasComportas Avanco;
    Puzzle.DesdeAUltima += Dt;
    if (Puzzle.Acordado && !Puzzle.Aberto)
    {
        const float Antes = Puzzle.Tempo;
        Puzzle.Tempo += Dt;
        if (Puzzle.Tempo >= TempoDeAbrir)
        {
            Puzzle.Aberto = true;
            for (bool& Cheia : Puzzle.Cheia) Cheia = false;
            Avanco.AbriuSozinho = true;
        }
        Avanco.AcendeuDica = !Puzzle.Aberto && Antes < TempoDaDica && Puzzle.Tempo >= TempoDaDica;
    }
    const float Meta = static_cast<float>(CamarasCheias(Puzzle)) / QuantasComportas;
    const float Passo = Dt / (QuantasComportas * TempoDaAgua);
    Puzzle.Altura = Puzzle.Altura < Meta ? std::min(Meta, Puzzle.Altura + Passo) : std::max(Meta, Puzzle.Altura - Passo);
    return Avanco;
}

int CamarasCheias(const FPuzzleDasComportas& Puzzle)
{
    return static_cast<int>(std::count(Puzzle.Cheia, Puzzle.Cheia + QuantasComportas, true));
}

int BatidasQueFaltam(const FPuzzleDasComportas& Puzzle)
{
    bool Bate[QuantasComportas];
    Saida(Puzzle, Bate);
    return static_cast<int>(std::count(Bate, Bate + QuantasComportas, true));
}

int ComportaDaDica(const FPuzzleDasComportas& Puzzle)
{
    if (!Puzzle.Acordado || Puzzle.Aberto || Puzzle.Tempo < TempoDaDica) return -1;
    bool Bate[QuantasComportas];
    Saida(Puzzle, Bate);
    return static_cast<int>(std::find(Bate, Bate + QuantasComportas, true) - Bate);
}

} // namespace Regras
} // namespace PDS

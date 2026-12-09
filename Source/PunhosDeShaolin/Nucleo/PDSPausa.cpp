// PUNHOS DE SHAOLIN — a pausa (ver PDSPausa.h).
#include "PDSPausa.h"

namespace PDS
{
namespace Regras
{

const std::vector<EItemDaPausa>& ItensDaPausa()
{
    static const std::vector<EItemDaPausa> Itens = {
        EItemDaPausa::Continuar, EItemDaPausa::Opcoes, EItemDaPausa::ModoAprendiz, EItemDaPausa::ModoFoto,
        EItemDaPausa::RecomecarFase, EItemDaPausa::VoltarAoMenu,
    };
    return Itens;
}

EItemDaPausa ItemSelecionado(const FPausa& Pausa)
{
    const std::vector<EItemDaPausa>& Itens = ItensDaPausa();
    const int N = static_cast<int>(Itens.size());
    const int I = Pausa.Selecionado < 0 ? 0 : (Pausa.Selecionado >= N ? N - 1 : Pausa.Selecionado);
    return Itens[static_cast<size_t>(I)];
}

namespace
{
void AbrirPausa(FPausa& Pausa, int Jogador)
{
    Pausa = FPausa();
    Pausa.Pausado = true;
    Pausa.Dono = Jogador;
}

bool EDoDono(const FPausa& Pausa, int Jogador)
{
    return Pausa.Pausado && Pausa.Dono == Jogador;
}
} // namespace

EAcaoDaPausa ApertarPausa(FPausa& Pausa, int Jogador)
{
    if (Jogador < 0) return EAcaoDaPausa::Nada;
    if (!Pausa.Pausado)
    {
        AbrirPausa(Pausa, Jogador);
        return EAcaoDaPausa::Nada;
    }
    return EDoDono(Pausa, Jogador) ? EAcaoDaPausa::Continuar : EAcaoDaPausa::Nada;
}

void PausarPorControle(FPausa& Pausa, int Jogador)
{
    if (Jogador < 0) return;
    if (!Pausa.Pausado)
    {
        AbrirPausa(Pausa, Jogador);
        return;
    }
    Pausa.Dono = Jogador;
}

void PausarPorFoco(FPausa& Pausa, int Dono)
{
    if (!Pausa.Pausado) AbrirPausa(Pausa, Dono < 0 ? 0 : Dono);
}

void MoverNaPausa(FPausa& Pausa, int Jogador, int Passo)
{
    if (!EDoDono(Pausa, Jogador) || Passo == 0) return;
    if (Pausa.Confirmando)
    {
        Pausa.SimMarcado = !Pausa.SimMarcado;
        return;
    }
    const int N = static_cast<int>(ItensDaPausa().size());
    Pausa.Selecionado = ((Pausa.Selecionado + (Passo > 0 ? 1 : -1)) % N + N) % N;
}

EAcaoDaPausa ConfirmarNaPausa(FPausa& Pausa, int Jogador)
{
    if (!EDoDono(Pausa, Jogador)) return EAcaoDaPausa::Nada;
    const EItemDaPausa Item = ItemSelecionado(Pausa);
    if (Pausa.Confirmando)
    {
        const bool Sim = Pausa.SimMarcado;
        Pausa.Confirmando = false;
        Pausa.SimMarcado = false;
        if (!Sim) return EAcaoDaPausa::Nada;
        return Item == EItemDaPausa::RecomecarFase ? EAcaoDaPausa::RecomecarFase : EAcaoDaPausa::VoltarAoMenu;
    }
    switch (Item)
    {
    case EItemDaPausa::Continuar: return EAcaoDaPausa::Continuar;
    case EItemDaPausa::Opcoes: return EAcaoDaPausa::AbrirOpcoes;
    case EItemDaPausa::ModoFoto: return EAcaoDaPausa::AbrirModoFoto;
    case EItemDaPausa::ModoAprendiz: return EAcaoDaPausa::AlternarAprendiz;
    case EItemDaPausa::RecomecarFase:
    case EItemDaPausa::VoltarAoMenu:
        Pausa.Confirmando = true;
        Pausa.SimMarcado = false;
        return EAcaoDaPausa::Nada;
    }
    return EAcaoDaPausa::Nada;
}

EAcaoDaPausa VoltarNaPausa(FPausa& Pausa, int Jogador)
{
    if (!EDoDono(Pausa, Jogador)) return EAcaoDaPausa::Nada;
    if (Pausa.Confirmando)
    {
        Pausa.Confirmando = false;
        Pausa.SimMarcado = false;
        return EAcaoDaPausa::Nada;
    }
    return EAcaoDaPausa::Continuar;
}

void Despausar(FPausa& Pausa)
{
    Pausa = FPausa();
}

} // namespace Regras
} // namespace PDS

// PUNHOS DE SHAOLIN — o ataque em dupla (ver PDSDupla.h).
#include "PDSDupla.h"

#include <algorithm>

namespace PDS
{
namespace Regras
{

void AvancarDupla(FDupla& Dupla, float Dt)
{
    if (Dupla.UltimoJogador < 0)
    {
        return;
    }
    Dupla.Desde += std::max(0.f, Dt);
    if (Dupla.Desde > JanelaDaDupla)
    {
        Dupla = FDupla();
    }
}

FAcertoEmDupla AnotarGolpeNaDupla(FDupla& Dupla, int Jogador)
{
    FAcertoEmDupla Saida;
    if (Jogador < 0)
    {
        Saida.Corrente = Dupla.Corrente;
        return Saida;
    }
    const bool bNaJanela = Dupla.UltimoJogador >= 0 && Dupla.Desde <= JanelaDaDupla;
    if (!bNaJanela)
    {
        Dupla.Corrente = 1;
    }
    else if (Dupla.UltimoJogador != Jogador)
    {
        Dupla.Corrente = std::max(1, Dupla.Corrente) + 1;
        Saida.EmDupla = true;
    }
    Dupla.UltimoJogador = Jogador;
    Dupla.Desde = 0.f;
    Saida.Corrente = Dupla.Corrente;
    if (Saida.EmDupla && Dupla.Corrente >= CorrenteQueLanca)
    {
        Saida.Lanca = true;
        Dupla.Corrente = 1;                    // recomeça com quem lançou
    }
    return Saida;
}

FAcertoEntrada GolpeEmDupla(FAcertoEntrada Entrada, const FAcertoEmDupla& Dupla, bool AlvoPesado)
{
    if (!Dupla.EmDupla)
    {
        return Entrada;
    }
    Entrada.Dano *= BonusDaDupla;
    if (Dupla.Lanca && !AlvoPesado)
    {
        Entrada.Lanca = std::max(Entrada.Lanca, LancamentoDaDupla);
        Entrada.Derruba = false;
    }
    return Entrada;
}

} // namespace Regras
} // namespace PDS

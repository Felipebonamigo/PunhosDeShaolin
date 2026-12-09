// PUNHOS DE SHAOLIN — os vasos quebráveis do cenário. Regras puras, sem Unreal (ver PDSRegras.h).
//
// Como no protótipo: cada fase tem alguns vasos postos no caminho; um golpe do monge quebra e o vaso solta o que
// guarda (chá ou pergaminho). Golpe de inimigo não quebra vaso: o prêmio é dos monges. No 3D o vaso pode ser mais
// forte (uma urna grande aguenta mais golpes) e pode guardar um item sorteado na hora: chá se alguém precisa de vida,
// senão pergaminho (o mesmo critério do item que cai de inimigo, mas o vaso sempre solta).
#pragma once

#include "PDSFase.h"

namespace PDS
{
namespace Regras
{

enum class EConteudoDoVaso { Nada, Cha, Pergaminho, Sorteado };

constexpr int ResistenciaMaximaDoVaso = 5;

struct FVaso
{
    int Resistencia = 1;    // golpes para quebrar
    int Golpes = 0;
    bool Quebrado = false;
};

// Resistência fora de 1 a 5 vira o limite mais perto.
FVaso NovoVaso(int Resistencia);

// Um golpe no vaso. Devolve verdadeiro só no golpe que quebra. Golpe de inimigo e vaso já quebrado: nada.
bool AcertarVaso(FVaso& Vaso, bool DoJogador);

// Quantos golpes faltam (0 quebrado).
int GolpesQueFaltam(const FVaso& Vaso);

// O item que sai do vaso quebrado.
EItem ItemDoVaso(EConteudoDoVaso Conteudo, bool AlguemPrecisaDeVida);

} // namespace Regras
} // namespace PDS
